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
static inline u32 _cfg_ssub8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = (((a >> (i * 8u)) & 0xFFu) - ((b >> (i * 8u)) & 0xFFu)) & 0xFFu;
        r |= (s << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uqsub16(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 2u; ++i) {
        u32 x = (a >> (i * 16u)) & 0xFFFFu;
        u32 y = (b >> (i * 16u)) & 0xFFFFu;
        r |= ((x > y ? (x - y) : 0u) << (i * 16u));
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

extern "C" u32 __h18_call_00248418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00248418"); // 0x00248418
extern "C" u32 __h18_call_002483b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002483b8"); // 0x002483b8
extern "C" u32 __h18_call_0039b054(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039b054"); // 0x0039b054
extern "C" u32 __h18_call_0025c110(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c110"); // 0x0025c110
extern "C" u32 __h18_call_00389d04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00389d04"); // 0x00389d04
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450
extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_002673e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002673e8"); // 0x002673e8
extern "C" u32 __h18_call_00267370(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00267370"); // 0x00267370
extern "C" u32 __h18_call_0027dbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbd8"); // 0x0027dbd8
extern "C" u32 __h18_call_003880c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003880c4"); // 0x003880c4


extern "C" u32 __h18_call_001ad8d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001ad8d4"); // 0x001ad8d4
extern "C" u32 __h18_call_002a497c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a497c"); // 0x002a497c
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aea7c"); // 0x002aea7c
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8


extern "C" u32 __h18_call_0022a018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022a018"); // 0x0022a018
extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_0028ec78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028ec78"); // 0x0028ec78
extern "C" u32 __h18_call_00295cbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295cbc"); // 0x00295cbc
extern "C" u32 __h18_call_0029ed08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ed08"); // 0x0029ed08
extern "C" u32 __h18_call_002a704c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a704c"); // 0x002a704c
extern "C" u32 __h18_call_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4"); // 0x002aa7f4
extern "C" u32 __h18_call_002ac2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetSubTable"); // 0x002ac2f4
extern "C" u32 __h18_call_002ac350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac350"); // 0x002ac350
extern "C" u32 __h18_call_002ac384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac384"); // 0x002ac384
extern "C" u32 __h18_call_002ac3b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac3b8"); // 0x002ac3b8
extern "C" u32 __h18_call_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b94"); // 0x002c0b94
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c


extern "C" u32 __h18_call_0026ce10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ce10"); // 0x0026ce10
extern "C" u32 __h18_call_0028cd9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028cd9c"); // 0x0028cd9c
extern "C" u32 __h18_call_00292e88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00292e88"); // 0x00292e88
extern "C" u32 __h18_call_00298fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298fc4"); // 0x00298fc4
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08


extern "C" u32 __h18_call_00226a60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00226a60"); // 0x00226a60
extern "C" u32 __h18_call_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlActionReflect_func_00226b2c"); // 0x00226b2c
extern "C" u32 __h18_call_00250800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250800"); // 0x00250800
extern "C" u32 __h18_call_00255318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255318"); // 0x00255318
extern "C" u32 __h18_call_002623ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002623ec"); // 0x002623ec
extern "C" u32 __h18_call_0026adcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026adcc"); // 0x0026adcc
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_00282ea0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282ea0"); // 0x00282ea0
extern "C" u32 __h18_call_0028d260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d260"); // 0x0028d260
extern "C" u32 __h18_call_0028de84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028de84"); // 0x0028de84
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002960c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002960c8"); // 0x002960c8
extern "C" u32 __h18_call_002961cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002961cc"); // 0x002961cc
extern "C" u32 __h18_call_00298fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298fc4"); // 0x00298fc4
extern "C" u32 __h18_call_00299558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00299558"); // 0x00299558
extern "C" u32 __h18_call_0029abc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029abc0"); // 0x0029abc0
extern "C" u32 __h18_call_0029ac70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029ac70"); // 0x0029ac70
extern "C" u32 __h18_call_0029af4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetSelectedActorPtr"); // 0x0029af4c
extern "C" u32 __h18_call_0029d8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8c0"); // 0x0029d8c0
extern "C" u32 __h18_call_0029d8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8e4"); // 0x0029d8e4
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_0029ebdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ebdc"); // 0x0029ebdc
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b91c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b91c4"); // 0x002b91c4
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_0033c69c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033c69c"); // 0x0033c69c


extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98


extern "C" u32 __h18_call_002487e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002487e4"); // 0x002487e4
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002aec80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aec80"); // 0x002aec80
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_003890c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003890c4"); // 0x003890c4


extern "C" u32 __h18_call_002b1c8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b1c8c"); // 0x002b1c8c
extern "C" u32 __h18_call_002b1dfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b1dfc"); // 0x002b1dfc
extern "C" u32 __h18_call_002b1fc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b1fc0"); // 0x002b1fc0


extern "C" u32 __h18_call_0029d8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8e4"); // 0x0029d8e4
extern "C" u32 __h18_call_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0f4"); // 0x0029f0f4
extern "C" u32 __h18_call_002b88c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b88c4"); // 0x002b88c4
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4


extern "C" u32 __h18_call_001596b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001596b0"); // 0x001596b0


extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_0033f90c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EventSaveData_func_0033f90c"); // 0x0033f90c
extern "C" u32 __h18_call_0033f99c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033f99c"); // 0x0033f99c



extern "C" u32 __h18_call_00199700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00199700"); // 0x00199700
extern "C" u32 __h18_call_001e034c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001e034c"); // 0x001e034c
extern "C" u32 __h18_call_0022add0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022add0"); // 0x0022add0
extern "C" u32 __h18_call_0023de14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023de14"); // 0x0023de14
extern "C" u32 __h18_call_0023df18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023df18"); // 0x0023df18
extern "C" u32 __h18_call_0023ebc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023ebc8"); // 0x0023ebc8
extern "C" u32 __h18_call_0023ec74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023ec74"); // 0x0023ec74
extern "C" u32 __h18_call_00240b9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00240b9c"); // 0x00240b9c
extern "C" u32 __h18_call_00240e04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00240e04"); // 0x00240e04
extern "C" u32 __h18_call_00241d70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00241d70"); // 0x00241d70
extern "C" u32 __h18_call_00248fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00248fa4"); // 0x00248fa4
extern "C" u32 __h18_call_00248ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00248ffc"); // 0x00248ffc
extern "C" u32 __h18_call_0024be90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024be90"); // 0x0024be90
extern "C" u32 __h18_call_0024c7b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024c7b4"); // 0x0024c7b4
extern "C" u32 __h18_call_00250614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250614"); // 0x00250614
extern "C" u32 __h18_call_002526fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002526fc"); // 0x002526fc
extern "C" u32 __h18_call_00253394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253394"); // 0x00253394
extern "C" u32 __h18_call_00259018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00259018"); // 0x00259018
extern "C" u32 __h18_call_00266e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00266e10"); // 0x00266e10
extern "C" u32 __h18_call_002711e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002711e0"); // 0x002711e0
extern "C" u32 __h18_call_00275a38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275a38"); // 0x00275a38
extern "C" u32 __h18_call_00276c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276c24"); // 0x00276c24
extern "C" u32 __h18_call_002831f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002831f0"); // 0x002831f0
extern "C" u32 __h18_call_0028412c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0028412c"); // 0x0028412c
extern "C" u32 __h18_call_002841a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002841a0"); // 0x002841a0
extern "C" u32 __h18_call_002857e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002857e4"); // 0x002857e4
extern "C" u32 __h18_call_002883bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002883bc"); // 0x002883bc
extern "C" u32 __h18_call_00289770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289770"); // 0x00289770
extern "C" u32 __h18_call_002897dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002897dc"); // 0x002897dc
extern "C" u32 __h18_call_002897fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002897fc"); // 0x002897fc
extern "C" u32 __h18_call_002904d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002904d0"); // 0x002904d0
extern "C" u32 __h18_call_00290694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290694"); // 0x00290694
extern "C" u32 __h18_call_00292bb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00292bb8"); // 0x00292bb8
extern "C" u32 __h18_call_00292c04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00292c04"); // 0x00292c04
extern "C" u32 __h18_call_00292e70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00292e70"); // 0x00292e70
extern "C" u32 __h18_call_00292e88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00292e88"); // 0x00292e88
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_0029350c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029350c"); // 0x0029350c
extern "C" u32 __h18_call_0029357c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029357c"); // 0x0029357c
extern "C" u32 __h18_call_00293a84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00293a84"); // 0x00293a84
extern "C" u32 __h18_call_00293c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00293c2c"); // 0x00293c2c
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00297004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297004"); // 0x00297004
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_00298fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298fc4"); // 0x00298fc4
extern "C" u32 __h18_call_00299064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299064"); // 0x00299064
extern "C" u32 __h18_call_00299084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299084"); // 0x00299084
extern "C" u32 __h18_call_002990bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002990bc"); // 0x002990bc
extern "C" u32 __h18_call_0029960c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029960c"); // 0x0029960c
extern "C" u32 __h18_call_0029a368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a368"); // 0x0029a368
extern "C" u32 __h18_call_0029abc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029abc0"); // 0x0029abc0
extern "C" u32 __h18_call_0029ac70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029ac70"); // 0x0029ac70
extern "C" u32 __h18_call_0029c74c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c74c"); // 0x0029c74c
extern "C" u32 __h18_call_0029c7c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c7c8"); // 0x0029c7c8
extern "C" u32 __h18_call_0029c950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c950"); // 0x0029c950
extern "C" u32 __h18_call_0029cb94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029cb94"); // 0x0029cb94
extern "C" u32 __h18_call_0029d080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d080"); // 0x0029d080
extern "C" u32 __h18_call_0029df14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029df14"); // 0x0029df14
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_0029ebf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029ebf8"); // 0x0029ebf8
extern "C" u32 __h18_call_0029edfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029edfc"); // 0x0029edfc
extern "C" u32 __h18_call_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0f4"); // 0x0029f0f4
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_0029fae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fae8"); // 0x0029fae8
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0fac"); // 0x002a0fac
extern "C" u32 __h18_call_002a6214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a6214"); // 0x002a6214
extern "C" u32 __h18_call_002a6228(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6228"); // 0x002a6228
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002a6410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6410"); // 0x002a6410
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002adf14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adf14"); // 0x002adf14
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002ae464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae464"); // 0x002ae464
extern "C" u32 __h18_call_002ae818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ae818"); // 0x002ae818
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002aeb78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aeb78"); // 0x002aeb78
extern "C" u32 __h18_call_002aec20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002aec20"); // 0x002aec20
extern "C" u32 __h18_call_002b0824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b0824"); // 0x002b0824
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b1c8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b1c8c"); // 0x002b1c8c
extern "C" u32 __h18_call_002b1dfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b1dfc"); // 0x002b1dfc
extern "C" u32 __h18_call_002b1fc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b1fc0"); // 0x002b1fc0
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e60"); // 0x002b6e60
extern "C" u32 __h18_call_002b88c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b88c4"); // 0x002b88c4
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002baaa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002baaa4"); // 0x002baaa4
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c0c74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0c74"); // 0x002c0c74
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c1830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1830"); // 0x002c1830
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ab8"); // 0x002c5ab8
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_002cbfdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002cbfdc"); // 0x002cbfdc
extern "C" u32 __h18_call_002cc110(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002cc110"); // 0x002cc110
extern "C" u32 __h18_call_002dad3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002dad3c"); // 0x002dad3c
extern "C" u32 __h18_call_002df7f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002df7f8"); // 0x002df7f8
extern "C" u32 __h18_call_002ebbdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ebbdc"); // 0x002ebbdc
extern "C" u32 __h18_call_002ebc10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ebc10"); // 0x002ebc10
extern "C" u32 __h18_call_002fc214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002fc214"); // 0x002fc214
extern "C" u32 __h18_call_0032c630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0032c630"); // 0x0032c630
extern "C" u32 __h18_call_00389378(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00389378"); // 0x00389378
extern "C" u32 __h18_call_003bc204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003bc204"); // 0x003bc204
extern "C" u32 __h18_call_003bc35c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bc35c"); // 0x003bc35c
extern "C" u32 __h18_call_003bc470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bc470"); // 0x003bc470
extern "C" u32 __h18_call_003bc8b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bc8b0"); // 0x003bc8b0
extern "C" u32 __h18_call_003c1cdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003c1cdc"); // 0x003c1cdc
extern "C" u32 __h18_call_003c1f24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c1f24"); // 0x003c1f24


extern "C" void AsdSequence_func_002c59b8();
extern "C" void EventSaveData_func_0033f90c();
extern "C" void Status_GetSelectedActorPtr();
extern "C" void Tbb_GetGlobalSubTable();
extern "C" void Tbb_GetPayloadData();
extern "C" void Tbb_GetRowCount();
extern "C" void Tbb_GetSubTable();
extern "C" void battle_func_00226a60();
extern "C" void battle_func_0023de14();
extern "C" void battle_func_00250800();
extern "C" void battle_func_002623ec();
extern "C" void battle_func_0028ec78();
extern "C" void battle_func_002931cc();
extern "C" void battle_func_002934d4();
extern "C" void battle_func_0029abc0();
extern "C" void battle_func_0029ac70();
extern "C" void battle_func_002ae3f0();
extern "C" void battle_func_002ae464();
extern "C" void battle_func_002b087c();
extern "C" void battle_func_002b6e60();
extern "C" void battle_func_002b8d24();
extern "C" void battle_func_002c45b8();
extern "C" void battle_func_003bc204();
extern "C" void btlActionReflect_func_00226b2c();
extern "C" void camp_func_00199700();
extern "C" void camp_func_001e034c();
extern "C" void camp_func_0022a018();
extern "C" void camp_func_0022a094();
extern "C" void camp_func_0022add0();
extern "C" void camp_func_0023ec74();
extern "C" void camp_func_002483b8();
extern "C" void camp_func_00248418();
extern "C" void camp_func_00248ffc();
extern "C" void camp_func_0024be90();
extern "C" void camp_func_00259018();
extern "C" void camp_func_00267370();
extern "C" void camp_func_0026adcc();
extern "C" void camp_func_0027edf8();
extern "C" void camp_func_002831f0();
extern "C" void camp_func_002883bc();
extern "C" void camp_func_0028cd9c();
extern "C" void camp_func_0028cde4();
extern "C" void camp_func_0028d260();
extern "C" void camp_func_00292bb8();
extern "C" void camp_func_00292c04();
extern "C" void camp_func_00293a84();
extern "C" void camp_func_00293c2c();
extern "C" void camp_func_00298fc4();
extern "C" void camp_func_0029c74c();
extern "C" void camp_func_0029c7c8();
extern "C" void camp_func_0029d080();
extern "C" void camp_func_0029d8c0();
extern "C" void camp_func_0029d8e4();
extern "C" void camp_func_0029df14();
extern "C" void camp_func_0029e2f4();
extern "C" void camp_func_0029ebdc();
extern "C" void camp_func_0029ed08();
extern "C" u32 camp_func_0029edfc(void* object, u32 index);
extern "C" void camp_func_0029ee4c();
extern "C" void camp_func_0029f0f4();
extern "C" s32 camp_func_0029f248(void* slot);
extern "C" s32 camp_func_0029f260(void* slot);
extern "C" void camp_func_0029fa74();
extern "C" void camp_func_0029fae8();
extern "C" void camp_func_002a0f68();
extern "C" void camp_func_002a0fac();
extern "C" void camp_func_002a6214();
extern "C" void camp_func_002a89e4();
extern "C" void camp_func_002a8a08();
extern "C" void camp_func_002a8a1c();
extern "C" void camp_func_002ae818();
extern "C" void camp_func_002b0824();
extern "C" void camp_func_002b88c4();
extern "C" void camp_func_002b9008();
extern "C" void camp_func_002b9364();
extern "C" void* camp_func_002bdac0(void* object, u32 mode, u32 selector);
extern "C" void camp_func_002bf030();
extern "C" void camp_func_002bf6d0();
extern "C" u32 camp_func_002c1830(u32 id, u32 mode);
extern "C" void camp_func_002c4450();
extern "C" void camp_func_002dad3c();
extern "C" void camp_func_00389378();
extern "C" void camp_func_003bc35c();
extern "C" void camp_func_003bc470();
extern "C" void camp_func_003bc8b0();
extern "C" void camp_func_003c1f24();
extern "C" void camp_func_003eb280();
extern "C" void engine_func_002487e4();
extern "C" void engine_func_00253394();
extern "C" void engine_func_0025c110();
extern "C" void engine_func_002673e8();
extern "C" void engine_func_00299558();
extern "C" void engine_func_0029960c();
extern "C" void engine_func_0029a368();
extern "C" void engine_func_0029eba8();
extern "C" void engine_func_0029ebf8();
extern "C" void engine_func_002a6228();
extern "C" void engine_func_002a6410();
extern "C" void engine_func_002aa7f4();
extern "C" void engine_func_002ac350();
extern "C" void engine_func_002ac384();
extern "C" void engine_func_002ac3b8();
extern "C" void engine_func_002adf14();
extern "C" void engine_func_002aea7c();
extern "C" void engine_func_002aeb78();
extern "C" void engine_func_002c0bcc();
extern "C" void engine_func_002c0c74();
extern "C" void engine_func_002c1f28();
extern "C" void engine_func_002c2b1c();
extern "C" void engine_func_002c4360();
extern "C" void engine_func_002c4b30();
extern "C" void engine_func_002c583c();
extern "C" void engine_func_002c5ab8();
extern "C" void engine_func_002c5ff4();
extern "C" void engine_func_002ebc10();
extern "C" void engine_func_002fc214();
extern "C" void engine_func_0033f99c();
extern "C" void engine_func_003890c4();
extern "C" void engine_func_003c1cdc();
extern "C" void func_001596b0();
extern "C" void func_0024c7b4();
extern "C" void func_00250614();
extern "C" void func_0028412c();
extern "C" void func_002baaa4();
extern "C" void func_0039b054();
extern "C" void scrScriptProcess_func_002972f8();
extern "C" void script_vm_func_001ad8d4();
extern "C" void script_vm_func_0023df18();
extern "C" void script_vm_func_0023ebc8();
extern "C" void script_vm_func_00240b9c();
extern "C" void script_vm_func_00240e04();
extern "C" void script_vm_func_00241d70();
extern "C" void script_vm_func_00248fa4();
extern "C" void script_vm_func_0024c538();
extern "C" void script_vm_func_002526fc();
extern "C" void script_vm_func_00255318();
extern "C" void script_vm_func_00266e10();
extern "C" void script_vm_func_0026ce10();
extern "C" void script_vm_func_0026dd68();
extern "C" void script_vm_func_002711e0();
extern "C" void script_vm_func_00275a38();
extern "C" void script_vm_func_00276c24();
extern "C" void script_vm_func_0027d9b8();
extern "C" void script_vm_func_0027dbd8();
extern "C" void script_vm_func_0027eb98();
extern "C" void script_vm_func_00282ea0();
extern "C" void script_vm_func_002841a0();
extern "C" void script_vm_func_002857e4();
extern "C" void script_vm_func_00287afc();
extern "C" void script_vm_func_00289770();
extern "C" void script_vm_func_002897dc();
extern "C" void script_vm_func_002897fc();
extern "C" void script_vm_func_002899c4();
extern "C" void script_vm_func_0028de84();
extern "C" void script_vm_func_002904d0();
extern "C" void script_vm_func_00290694();
extern "C" void script_vm_func_00292e70();
extern "C" void script_vm_func_00292e88();
extern "C" void script_vm_func_0029350c();
extern "C" void script_vm_func_0029357c();
extern "C" void script_vm_func_00295cbc();
extern "C" void script_vm_func_002960c8();
extern "C" void script_vm_func_002961cc();
extern "C" void script_vm_func_00299064();
extern "C" void script_vm_func_00299084();
extern "C" void script_vm_func_002990bc();
extern "C" void script_vm_func_00299224();
extern "C" void script_vm_func_0029c950();
extern "C" void script_vm_func_0029cb94();
extern "C" void script_vm_func_002a497c();
extern "C" void script_vm_func_002a704c();
extern "C" void script_vm_func_002a755c();
extern "C" void script_vm_func_002a7aa0();
extern "C" void script_vm_func_002aeb2c();
extern "C" void script_vm_func_002aec80();
extern "C" void script_vm_func_002b66ec();
extern "C" void script_vm_func_002b6700();
extern "C" void script_vm_func_002b91c4();
extern "C" void script_vm_func_002c0ba8();
extern "C" void script_vm_func_002cbfdc();
extern "C" void script_vm_func_002cc110();
extern "C" void script_vm_func_002df7f8();
extern "C" void script_vm_func_002ebbdc();
extern "C" void script_vm_func_0032c630();
extern "C" void script_vm_func_0033c69c();
extern "C" void script_vm_func_003880c4();
extern "C" void ui_func_0027dca0();
extern "C" void ui_func_00282b94();
extern "C" void ui_func_00293c98();
extern "C" void ui_func_00297004();
extern "C" void ui_func_0029d8fc();
extern "C" u32 ui_func_002a63f8(u32 group, u32 subindex);
extern "C" void ui_func_002aec20();
extern "C" void ui_func_002b0788();
extern "C" void ui_func_002b1c8c();
extern "C" void ui_func_002b1dfc();
extern "C" void ui_func_002b1fc0();
extern "C" void ui_func_002bcf58();
extern "C" void ui_func_002c0b94();
extern "C" u64 ui_func_002c615c(u32 numerator, u32 denominator);

// DECOMP_FUNC(0x00253634, 480)
extern "C" u32 __h18_lift_00253634(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00253634");
extern "C" u32 __h18_lift_00253634(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x0u;
    r11 = r2;
    _cfg_wr32(sp, r0);
    r6 = r1;
    r0 = r5;
    r0 = __h18_call_002baaa4(r0, r1, r2, r3);
    r4 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00253684; }
    r2 = 0x1u;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_002c0c74(r0, r1, r2, r3);
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_002baaa4(r0, r1, r2, r3);
    r4 = _cfg_rd16(r0);
L_00253684:;
    r1 = 0x1u;
    r0 = 0x2u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = 0x433158u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r7 = r0;
    if (N != V) { goto L_002536dc; }
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop */
    if (!C || Z) { goto L_002536dc; }
    r0 = _cfg_rd32(r5);
    r1 = r4;
    r0 = __h18_call_00389378(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = r0; }
    if (Z) { r0 = ((r4 << 4u)) - (r4); }
    if (Z) { r7 = (r7) + ((r0 << 2u)); }
L_002536dc:;
    r10 = 0x0u;
    r8 = 0xfu;
    r6 = r10;
L_002536e8:;
    r9 = (r7) + ((r6 << 2u));
    r4 = _cfg_rd16(r9);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002537a8; }
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_002537a0; }
    r1 = 0x2u;
    r0 = r1;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r5 = r0;
    if (N != V) { goto L_00253758; }
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop */
    if (!C || Z) { goto L_00253758; }
    r0 = 0x433158u;
    r1 = r4;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0022add0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = r0; }
    if (Z) { r0 = ((r4 << 3u)) - (r4); }
    if (Z) { r5 = (r5) + ((r0 << 2u)); }
L_00253758:;
    r4 = 0x0u;
L_0025375c:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00253794; }
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00253794; }
    r1 = _cfg_rd8((r0 + 0x9eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002537a8; }
    r0 = _cfg_rd8((r0 + 0x9fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002537a8; }
L_00253794:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0025375c; }
L_002537a0:;
    r0 = _cfg_rd16((r9 + 0x2u));
    r10 = (r10) + (r0);
L_002537a8:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    if (N != V) { goto L_002536e8; }
    r0 = (r10) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0x0u;
L_002537c8:;
    r1 = (r7) + ((r0 << 2u));
    r3 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_002537f8; }
    r1 = _cfg_rd16((r1 + 0x2u));
    r2 = _cfg_sub_f(r2, r1, N, Z, C, V);
    if (!N) { goto L_002537f8; }
    r0 = (r7) + ((r0 << 2u));
    r0 = _cfg_rd16(r0);
    _cfg_wr32(sp, r0);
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
L_002537f8:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (N != V) { goto L_002537c8; }
    r0 = _cfg_rd32(sp);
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

// Direct calls made by 0x002565B8.  The untyped declarations at the top of
// this translation unit cannot describe their arguments or return values.
extern "C" u8* ScriptVm_GetSharedRecord()
    __asm__("script_vm_func_002b66ec");                            // 0x002B66EC
extern "C" u8* Camp_GetIndexedRecord(s32 index)
    __asm__("camp_func_002a89e4");                                 // 0x002A89E4
extern "C" u8* Camp_GetRecordListBase()
    __asm__("camp_func_002a8a08");                                 // 0x002A8A08
extern "C" s32 Camp_GetRecordListCount()
    __asm__("camp_func_002a8a1c");                                 // 0x002A8A1C

namespace {

// Record offsets and list offsets recovered from the ARM listing.  The names
// only describe the observed use; no wider object model is implied.
constexpr u32 kSharedRecordMaskOffset = 0x72u;  // u16 mask on 0x002B66EC
constexpr u32 kRecordFlagsOffset = 0x44u;       // u16 mask on 0x002A89E4
constexpr u32 kRecordLimitOffset = 0x0Eu;       // s16 upper bound
constexpr u32 kRecordTopOffset = 0x1Cu;         // s16 top value
constexpr u32 kRecordValueOffset = 0x2Au;       // s16 current value / store

constexpr u32 kRejectFlagOne = 2u;
constexpr u32 kRejectFlagWide = 0x400u;
constexpr u32 kRejectFlagTwo = 4u;

// Mode 0/1 walks the counted entries at +0x90F0; modes 2/3 walk the three
// fixed entries at +0x9108, which follow that counted array.
constexpr u32 kCountedListOffset = 0x90F0u;
constexpr u32 kFixedListOffset = 0x9108u;
constexpr s32 kFixedListCount = 3;

constexpr s32 kPercentDivisor = 100;

inline u8* BytePointer(u8* base, u32 offset) {
    return reinterpret_cast<u8*>(
        reinterpret_cast<uintptr_t>(base) + offset);
}

inline u16 LoadRecordHalf(u8* base, u32 offset) {
    u16 value;
    __builtin_memcpy(&value, BytePointer(base, offset), sizeof(value));
    return value;
}

inline s16 LoadRecordSignedHalf(u8* base, u32 offset) {
    s16 value;
    __builtin_memcpy(&value, BytePointer(base, offset), sizeof(value));
    return value;
}

inline void StoreRecordHalf(u8* base, u32 offset, u16 value) {
    __builtin_memcpy(BytePointer(base, offset), &value, sizeof(value));
}

// The original multiplies with `mul` and then feeds the low 32-bit product to
// the signed divide-by-100 sequence, so the product is modular.
inline s32 WrapMultiply(s32 left, s32 right) {
    return static_cast<s32>(
        static_cast<u32>(left) * static_cast<u32>(right));
}

// The ARM register-shift form of `lsl` uses the low byte of the shift count;
// counts of 32 or more produce zero.
inline u32 BitMaskFor(u32 index) {
    const u32 shift = index & 0xFFu;
    return shift < 32u ? (1u << shift) : 0u;
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x002565B8 -- decay two families of signed s16 values toward a floor of 1.
//
// `mode` selects which passes run, `bit` is a register-shift mask index and
// `scale` is the signed percentage multiplier.  The first pass runs for modes
// 0, 2 and 3: it fetches 0x002B66EC six times, rejects a record whose u16 mask
// at +0x72 has bit 1 (0x2) or bit 10 (0x400) set or lacks the
// `1 << (bit & 0xFF)` bit, then lowers the s16 at +0x2A by
// trunc((s16[+0x1C] * scale) / 100), saturating the decrement at 1, the result
// at 1 and the result at the re-read +0x1C, with a final 16-bit truncation
// before those comparisons.
//
// The second pass runs for modes 0/1 (counted list at +0x90F0, length from
// 0x002A8A1C) or modes 2/3 (three fixed entries at +0x9108).  Each signed-byte
// entry below zero is skipped; otherwise the indexed record from 0x002A89E4
// is rejected when its u16 mask at +0x44 has bit 1 (0x2), bit 10 (0x400) or
// bit 2 (0x4) set, or lacks the shift bit.  Accepted records lower the s16 at
// +0x2A by trunc((s16[+0x0E] * scale) / 100), saturating the decrement at 1 and
// the result at 1, then at the +0x0E bound, again after a 16-bit truncation.
// The helper's null result skips the store.
//
// Both masks are read as u16, so a shift bit at index 16..31 (already excluded
// by the ARM register-shift rule for counts >= 32) can never match.
//
// All modes other than 0..3 return without touching the second pass.  The
// original leaves no defined return value; `r0` on exit is incidental and is
// not consumed by any recovered caller.
// ---------------------------------------------------------------------------
// DECOMP_FUNC(0x002565b8, 408)
extern "C" void script_vm_func_002565b8(u32 mode, u32 bit, s32 scale) {
    const u32 mask_bit = BitMaskFor(bit);

    if (mode == 0u || mode == 2u || mode == 3u) {
        u8* record = ScriptVm_GetSharedRecord();
        const u16 first_mask =
            LoadRecordHalf(record, kSharedRecordMaskOffset);
        if ((first_mask & kRejectFlagOne) == 0) {
            record = ScriptVm_GetSharedRecord();
            const u16 second_mask =
                LoadRecordHalf(record, kSharedRecordMaskOffset);
            if ((second_mask & kRejectFlagWide) == 0) {
                record = ScriptVm_GetSharedRecord();
                const u16 third_mask =
                    LoadRecordHalf(record, kSharedRecordMaskOffset);
                if ((third_mask & mask_bit) != 0) {
                    record = ScriptVm_GetSharedRecord();
                    const s32 top = static_cast<s32>(LoadRecordSignedHalf(
                        record, kRecordTopOffset));
                    s32 amount = WrapMultiply(top, scale) / kPercentDivisor;

                    record = ScriptVm_GetSharedRecord();
                    const s32 current = static_cast<s32>(LoadRecordSignedHalf(
                        record, kRecordValueOffset));

                    if (amount <= 0) {
                        amount = 1;
                    }
                    s32 value = current - amount;
                    if (value <= 0) {
                        value = 1;
                    }
                    value = static_cast<s16>(value);

                    record = ScriptVm_GetSharedRecord();
                    const s32 limit = static_cast<s32>(LoadRecordSignedHalf(
                        record, kRecordTopOffset));
                    if (value > limit) {
                        value = limit;
                    } else if (value < 1) {
                        value = 1;
                    }
                    StoreRecordHalf(record, kRecordValueOffset,
                                    static_cast<u16>(value));
                }
            }
        }
    }

    u8* list;
    s32 list_count;
    if (mode == 0u || mode == 1u) {
        list_count = Camp_GetRecordListCount();
        list = BytePointer(Camp_GetRecordListBase(), kCountedListOffset);
    } else if (mode == 2u || mode == 3u) {
        list_count = kFixedListCount;
        list = BytePointer(Camp_GetRecordListBase(), kFixedListOffset);
    } else {
        return;
    }

    for (s32 index = 0; index < list_count; ++index) {
        const s32 category =
            static_cast<s32>(static_cast<s8>(list[index]));
        if (category < 0) {
            continue;
        }

        u8* const record = Camp_GetIndexedRecord(category);
        if (record == nullptr) {
            continue;
        }

        const u16 flags = LoadRecordHalf(record, kRecordFlagsOffset);
        if ((flags & kRejectFlagOne) != 0 ||
            (flags & kRejectFlagWide) != 0 ||
            (flags & kRejectFlagTwo) != 0) {
            continue;
        }
        if ((flags & mask_bit) == 0) {
            continue;
        }

        const s32 limit = static_cast<s32>(
            LoadRecordSignedHalf(record, kRecordLimitOffset));
        s32 amount = WrapMultiply(limit, scale) / kPercentDivisor;
        const s32 current = static_cast<s32>(
            LoadRecordSignedHalf(record, kRecordValueOffset));

        if (amount <= 0) {
            amount = 1;
        }
        s32 value = current - amount;
        if (value <= 0) {
            value = 1;
        }
        value = static_cast<s16>(value);

        if (value > limit) {
            value = limit;
        } else if (value < 1) {
            value = 1;
        }
        StoreRecordHalf(record, kRecordValueOffset,
                        static_cast<u16>(value));
    }
}

// DECOMP_FUNC(0x00256b80, 108)
extern "C" u32 __h18_lift_00256b80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256b80");
extern "C" u32 __h18_lift_00256b80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x44a8u;
    r0 = (r3) - (0x8u);
    r3 = _cfg_rd32((r3 + r1));
    r0 = _cfg_rd32((r0 + r1));
    _cfg_logic_f((r3) & (0x40000000u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x4000000u), N, Z); }
    if (Z) { _cfg_logic_f((r0) & (0x4u), N, Z); }
    if (!Z) { goto L_00256bd4; }
    r1 = _cfg_rd32((r1 + 0xe4u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x200u), N, Z); }
    if (!Z) { goto L_00256bd4; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00256bdc; }
    r0 = 0x4342c8u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00256bdc; }
    r0 = _cfg_rd32((r0 + 0x634u));
    _cfg_logic_f((r0) & (0x2000000u), N, Z);
    if (Z) { goto L_00256bdc; }
L_00256bd4:;
    r0 = 0x0u;
    return r0;
L_00256bdc:;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025779c, 244)
extern "C" u32 __h18_lift_0025779c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025779c");
extern "C" u32 __h18_lift_0025779c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r1;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002577c8; }
    r8 = 0x63u;
    r10 = r8;
    r6 = 0x0u;
    goto L_002577ec;
L_002577c8:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0024c7b4(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00250614(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0x2cu));
L_002577ec:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00257810; }
    r7 = 0x63u;
    r9 = r7;
    r1 = 0x0u;
    goto L_00257834;
L_00257810:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0024c7b4(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_00250614(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2cu));
L_00257834:;
    r0 = _cfg_sub_f(r8, r7, N, Z, C, V);
    if (Z) { r0 = _cfg_sub_f(r10, r9, N, Z, C, V); }
    if (!Z) { goto L_0025788c; }
    r0 = _cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { goto L_0025788c; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r5);
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0025788c; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r4 = 0x0u; }
    if (N != V) { goto L_00257870; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x46u));
L_00257870:;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_00257888; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
L_00257888:;
    r0 = (r4) - (r0);
L_0025788c:;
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

// DECOMP_FUNC(0x00257c84, 476)
extern "C" u32 __h18_lift_00257c84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00257c84");
extern "C" u32 __h18_lift_00257c84(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    r0 = 0x43dd68u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + ((r1 << 3u));
    r1 = 0x43dd68u;
    r7 = (r0) + (0x9400u);
    r7 = (r7) + (0x38u);
    r6 = _cfg_rd32(r1);
    if (Z) { goto L_00257ccc; }
    r6 = 0x604u;
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_00257dfc; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_00257e1c; }
    goto L_00257e4c;
L_00257ccc:;
    r0 = (r0) + (0x9400u);
    r0 = (r0) + (0x3cu);
    r2 = 0x1fffcu;
    r0 = _cfg_rd32(r0);
    r0 = (r0) & (r2);
    r0 = r0; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00257e4c; }
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = _cfg_rd32(r7);
    r0 = (((r0 << 15u)) >= 32u ? 0u : ((r0) << (((r0 << 15u)) & 31u)));
    r0 = (r0) | ((r1 >> 17u));
    r1 = r4;
    r0 = (((r0 >> 17u)) >= 32u ? 0u : ((r0) >> (((r0 >> 17u)) & 31u)));
    r0 = __h18_call_0029df14(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (((r0 << 17u)) >= 32u ? 0u : ((r0) << (((r0 << 17u)) & 31u)));
    r0 = (((r0 >> 17u)) >= 32u ? 0u : ((r0) >> (((r0 >> 17u)) & 31u)));
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32(r7);
    r0 = (((r0 << 2u)) >= 32u ? 0u : ((r0) << (((r0 << 2u)) & 31u)));
    r0 = (((r0 >> 17u)) >= 32u ? 0u : ((r0) >> (((r0 >> 17u)) & 31u)));
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r8 = r0;
    if (!Z) { (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00257e4c; }
    _cfg_wr32(sp, r4);
    r0 = _cfg_rd32(r6);
    r3 = 0x0u;
    r2 = r8;
    r1 = r9;
    r0 = __h18_call_0029c7c8(r0, r1, r2, r3);
    { u32 _a = r7; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = r8;
    r1 = (((r1 << 15u)) >= 32u ? 0u : ((r1) << (((r1 << 15u)) & 31u)));
    r0 = (r1) | ((r0 >> 17u));
    r1 = r9;
    r0 = (((r0 >> 17u)) >= 32u ? 0u : ((r0) >> (((r0 >> 17u)) & 31u)));
    r0 = __h18_call_001e034c(r0, r1, r2, r3);
    r5 = 0x0u;
L_00257d70:;
    r0 = (r6) + ((r5 << 1u));
    r7 = (r0) + (0x9000u);
    r2 = _cfg_rd16((r7 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00257dcc; }
    r1 = 0x8u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00257dcc; }
    r0 = r4;
    r0 = __h18_call_0029cb94(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_00257dcc; }
L_00257db0:;
    r2 = (r4) + ((r0 << 1u));
    r2 = _cfg_rd16((r2 + 0x34u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00257dec; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00257db0; }
L_00257dcc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00257d70; }
    r0 = r4;
    r0 = __h18_call_0029c950(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00257e48;
L_00257dec:;
    r1 = _cfg_rd16((r7 + 0x20u));
    r0 = (r4) + ((r0 << 1u));
    _cfg_wr16((r0 + 0x34u), r1);
    goto L_00257dcc;
L_00257dfc:;
    r0 = _cfg_rd32(r7);
    r0 = (((r0 << 17u)) >= 32u ? 0u : ((r0) << (((r0 << 17u)) & 31u)));
    r0 = (((r0 >> 17u)) >= 32u ? 0u : ((r0) >> (((r0 >> 17u)) & 31u)));
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00257e38; }
    goto L_00257e4c;
L_00257e1c:;
    r0 = _cfg_rd32(r7);
    r0 = (((r0 << 2u)) >= 32u ? 0u : ((r0) << (((r0 << 2u)) & 31u)));
    r0 = (((r0 >> 17u)) >= 32u ? 0u : ((r0) >> (((r0 >> 17u)) & 31u)));
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00257e4c; }
L_00257e38:;
    r1 = r0;
    r2 = r6;
    r0 = r4;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
L_00257e48:;
    r5 = 0x1u;
L_00257e4c:;
    r0 = r5;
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

// Direct calls made by 0x0025a0d0.  The untyped declarations at the top of
// this translation unit cannot describe their arguments or return values.
extern "C" void UiConfig_FillPair(u8* dst, u32 value)
    __asm__("camp_func_0027edf8");                                  // 0x0027EDF8
extern "C" s16 UiTouch_RegisterRectRegion(s32 x, s32 y, s32 w, s32 h)
    __asm__("camp_func_0029e2f4");                                  // 0x0029E2F4
extern "C" u8* UiLayout_ResolveNode(u32 group, u32 node_id)
    __asm__("camp_func_002bf6d0");                                  // 0x002BF6D0

namespace {

// `g_TitleConfigWork`, 0x0044E2D0: pointer to the title-config workspace.
constexpr uintptr_t kTitleConfigWorkGlobal = 0x0044E2D0u;
constexpr u32 kNodeGroup = 0x2Fu;
constexpr u32 kListCursorOffset = 0xE8u;
constexpr u32 kRegionHandleOffset = 0x1Cu;   // +0x1C, +0x1E, +0x20, +0x22
constexpr u32 kRegionCountOffset = 0x24u;
constexpr u32 kCoordinateOffset = 8u;
constexpr u32 kSecondCoordinateOffset = 0x0Au;
constexpr u32 kExtentOffset = 4u;
constexpr u32 kSecondExtentOffset = 6u;
constexpr u16 kExtentSizeBit = 0x8000u;

inline u16 LoadHalfword(const u8* base, u32 offset) {
    u16 value;
    __builtin_memcpy(&value, base + offset, sizeof(value));
    return value;
}

inline s16 LoadSignedHalfword(const u8* base, u32 offset) {
    s16 value;
    __builtin_memcpy(&value, base + offset, sizeof(value));
    return value;
}

inline u32 LoadWord(const u8* base, u32 offset) {
    u32 value;
    __builtin_memcpy(&value, base + offset, sizeof(value));
    return value;
}

inline void StoreHalfword(u8* base, u32 offset, u16 value) {
    __builtin_memcpy(base + offset, &value, sizeof(value));
}

// 0x0029E2F4 call shared by the first three records: the coordinates are the
// signed 16-bit sums of both records' +8/+0xA halfwords; the extents come from
// the second record's +4/+6 halfwords with bit 15 removed.
inline s16 RegisterAnchorRect(const u8* anchor, const u8* node) {
    const u16 x = static_cast<u16>(
        LoadHalfword(anchor, kCoordinateOffset) +
        LoadHalfword(node, kCoordinateOffset));
    const u16 y = static_cast<u16>(
        LoadHalfword(anchor, kSecondCoordinateOffset) +
        LoadHalfword(node, kSecondCoordinateOffset));
    const u16 width = static_cast<u16>(
        LoadHalfword(node, kExtentOffset) & ~kExtentSizeBit);
    const u16 height = static_cast<u16>(
        LoadHalfword(node, kSecondExtentOffset) & ~kExtentSizeBit);
    return UiTouch_RegisterRectRegion(
        static_cast<s16>(x), static_cast<s16>(y), width, height);
}

// The fourth record stores the signed extents indirectly through [node+0xC].
inline s16 RegisterTailRect(const u8* anchor, const u8* node) {
    auto* const extents = reinterpret_cast<const u8*>(
        static_cast<uintptr_t>(LoadWord(node, 0x0Cu)));
    const u16 x = static_cast<u16>(
        LoadHalfword(anchor, kCoordinateOffset) +
        LoadHalfword(node, kCoordinateOffset));
    const u16 y = static_cast<u16>(
        LoadHalfword(anchor, kSecondCoordinateOffset) +
        LoadHalfword(node, kSecondCoordinateOffset));
    return UiTouch_RegisterRectRegion(
        static_cast<s16>(x), static_cast<s16>(y),
        LoadSignedHalfword(extents, 0u),
        LoadSignedHalfword(extents, 2u));
}

}  // namespace

// DECOMP_FUNC(0x0025a0d0, 408)
extern "C" s32 camp_func_0025a0d0() {
    auto* const work = *reinterpret_cast<u8**>(
        static_cast<uintptr_t>(kTitleConfigWorkGlobal));

    // Release the regions recorded by the previous invocation.  The bound is
    // the signed halfword at +0x24; the helper ignores its incoming argument.
    const s16 previous_count = LoadSignedHalfword(work, kRegionCountOffset);
    for (s32 index = 0; index < previous_count; ++index) {
        camp_func_002b9008();
    }

    UiConfig_FillPair(work + kRegionHandleOffset, 0xFFFFFFFFu);
    StoreHalfword(work, kRegionCountOffset, 0);

    // The selected settings row chooses one of the three 0x2F-group records at
    // node ids 0x1F..0x21; the other records are fixed.
    const s32 selected_row = camp_func_0029f248(work + kListCursorOffset);
    u8* const anchor = UiLayout_ResolveNode(
        kNodeGroup, static_cast<u32>(selected_row) + 0x1Fu);

    u8* const base_node = UiLayout_ResolveNode(kNodeGroup, 0x1Bu);
    StoreHalfword(work, kRegionHandleOffset,
                  static_cast<u16>(RegisterAnchorRect(anchor, base_node)));

    StoreHalfword(work, kRegionCountOffset,
                  static_cast<u16>(LoadHalfword(work, kRegionCountOffset) + 1u));

    u8* const node_34 = UiLayout_ResolveNode(kNodeGroup, 0x34u);
    StoreHalfword(work, kRegionHandleOffset + 2u,
                  static_cast<u16>(RegisterAnchorRect(anchor, node_34)));

    u8* const node_38 = UiLayout_ResolveNode(kNodeGroup, 0x38u);
    StoreHalfword(work, kRegionHandleOffset + 4u,
                  static_cast<u16>(RegisterAnchorRect(anchor, node_38)));

    u8* const node_33 = UiLayout_ResolveNode(kNodeGroup, 0x33u);
    StoreHalfword(work, kRegionHandleOffset + 6u,
                  static_cast<u16>(RegisterTailRect(anchor, node_33)));

    // The original leaves the post-update count in r0; callers ignore it.
    const u16 region_count =
        static_cast<u16>(LoadHalfword(work, kRegionCountOffset) + 3u);
    StoreHalfword(work, kRegionCountOffset, region_count);
    return region_count;
}

// DECOMP_FUNC(0x0025c110, 204)
extern "C" u32 __h18_lift_0025c110(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c110");
extern "C" u32 __h18_lift_0025c110(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 48u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r4);
    _cfg_wr32(sp + 16u, r5);
    _cfg_wr32(sp + 20u, r6);
    _cfg_wr32(sp + 24u, r7);
    _cfg_wr32(sp + 28u, r8);
    _cfg_wr32(sp + 32u, r9);
    _cfg_wr32(sp + 36u, r10);
    _cfg_wr32(sp + 40u, r11);
    _cfg_wr32(sp + 44u, lr);
    r6 = r1;
    r11 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    r10 = 0x0u;
    r9 = r10;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0025c1d0; }
L_0025c130:;
    r0 = _cfg_rd32((r11 + 0x318u));
    r1 = (r9) + ((r9 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0025c1c0; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r7 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r5 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_0025c1c0; }
L_0025c170:;
    r0 = (r7) + ((r4 << 6u));
    r0 = _cfg_rd8s(r0);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_0025c1b4; }
    r0 = _cfg_rd32((r8 + 0x4cu));
    r1 = 0xcu;
    r1 = (r1) + ((r4 << 4u));
    r1 = _cfg_rd8((r0 + r1));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025c1b4; }
    r0 = _cfg_rd32((r0 + (r4 << 4u)));
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r10 = (r10) + (r0);
L_0025c1b4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { goto L_0025c170; }
L_0025c1c0:;
    r0 = _cfg_rd32((r11 + 0x310u));
    r9 = (r9) + (0x1u);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0025c130; }
L_0025c1d0:;
    sp = (sp) + (0xcu);
    r0 = r10;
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

// DECOMP_FUNC(0x0025c294, 224)
extern "C" u32 __h18_lift_0025c294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0025c294");
extern "C" u32 __h18_lift_0025c294(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x2u;
    r0 = r1;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r6 = r0;
    if (N != V) { goto L_0025c2ec; }
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { goto L_0025c2ec; }
    r0 = 0x433158u;
    r1 = r4;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0022add0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = r0; }
    if (Z) { r0 = ((r4 << 3u)) - (r4); }
    if (Z) { r6 = (r6) + ((r0 << 2u)); }
L_0025c2ec:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r8 = 0x0u; }
    if (Z) { r0 = 0x0u; }
    if (!Z) { r4 = r8; }
    if (Z) { goto L_0025c334; }
L_0025c300:;
    r0 = (r6) + ((r4 << 1u));
    r5 = _cfg_rd16((r0 + 0xcu));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025c35c; }
    r0 = r5;
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    /* nop */
    if (Z) { goto L_0025c35c; }
    r0 = _cfg_rd8((r7 + 0x3u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0025c338; }
    r0 = r5;
L_0025c334:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0025c338:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025c358; }
    r0 = r8;
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x2u));
    r1 = _cfg_rd8((r7 + 0x2u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C || Z) { goto L_0025c35c; }
L_0025c358:;
    r8 = r5;
L_0025c35c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0025c300; }
    r0 = r8;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025c374, 252)
extern "C" u32 __h18_lift_0025c374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c374");
extern "C" u32 __h18_lift_0025c374(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r6 = r1;
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r7 = 0x0u;
    _cfg_wr32((r4 + 0x18u), r7);
    _cfg_wr32((r4 + 0x1cu), r7);
    _cfg_wr8((r4 + 0x20u), r7);
    _cfg_wr32((r4 + 0x24u), r7);
    _cfg_wr32((r4 + 0x28u), r7);
    _cfg_wr8((r4 + 0x2cu), r7);
    _cfg_wr8((r4 + 0x2du), r7);
    _cfg_wr32((r4 + 0x30u), r7);
    _cfg_wr8((r4 + 0x34u), r7);
    r8 = 0x49f91cu;
    _cfg_wr32((r4 + 0x38u), r7);
    _cfg_wr8((r4 + 0x3cu), r7);
    r5 = r0;
    _cfg_wr32((r4 + 0x40u), r7);
    r0 = (r8) + (0x94u);
    _cfg_wr32((r4 + 0x44u), r7);
    r0 = __h18_call_002711e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025c44c; }
    s[0] = _cfg_rd32((r8 + 0x90u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r5 + 0x2cu), r0);
    r0 = _cfg_rd32(r8);
    _cfg_wr16((r5 + 0x2eu), r0);
    r0 = _cfg_rd32((r8 + 0x4u));
    _cfg_wr16((r5 + 0x30u), r0);
    r0 = _cfg_rd32((r8 + 0x8u));
    _cfg_wr32((r5 + 0xddcu), r0);
    s[0] = _cfg_rd32((r8 + 0x94u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r5 + 0x32u), r0);
    s[0] = _cfg_rd32((r8 + 0x98u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r5 + 0x34u), r0);
    s[0] = _cfg_rd32((r8 + 0x9cu));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r5 + 0x36u), r0);
    s[0] = _cfg_rd32((r8 + 0xa0u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r5 + 0x38u), r0);
    r0 = _cfg_rd32((r8 + 0xa4u));
    _cfg_wr16((r5 + 0x28u), r0);
    r0 = _cfg_rd32((r8 + 0xa8u));
    _cfg_wr16((r5 + 0x2au), r0);
L_0025c44c:;
    /* nop */
    r0 = __h18_call_002df7f8(r0, r1, r2, r3);
    r0 = 0x49fd38u;
    _cfg_wr32((r0 + 0x50u), r7);
    _cfg_wr16((r0 + 0xa4u), r7);
    _cfg_wr16((r0 + 0xa6u), r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025ccf8, 256)
extern "C" u32 __h18_lift_0025ccf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0025ccf8");
extern "C" u32 __h18_lift_0025ccf8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r1);
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0025cd24; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
L_0025cd20:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0025cd24:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (~(0x0u)); }
    if (N != V) { goto L_0025cd20; }
    r0 = r2;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r6 + 0xeu));
    r0 = _cfg_rd16s((r0 + 0xeu));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0025cd20; }
    r1 = r4;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    r2 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r1;
    r2 = _cfg_rd32(r2);
    r1 = _cfg_rd32(r1);
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0025cd90; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
L_0025cd8c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0025cd90:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (~(0x0u)); }
    if (N != V) { goto L_0025cd8c; }
    r0 = r2;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = r0;
    r1 = _cfg_rd8((r5 + 0x48u));
    r0 = _cfg_rd8((r0 + 0x48u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0025cd8c; }
    r0 = _cfg_rd16((r5 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r4 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x2u));
    r1 = _cfg_rd8((r6 + 0x2u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0025cd8c; }
    r0 = _cfg_rd16((r4 + 0x46u));
    r1 = _cfg_rd16((r5 + 0x46u));
    r0 = (r0) - (r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00262f6c, 468)
extern "C" u32 __h18_lift_00262f6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00262f6c");
extern "C" u32 __h18_lift_00262f6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43da90u;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    sp = (sp) - (0x1cu);
    r5 = _cfg_rd32(r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r8 = r0;
    r0 = (r5) + (0xc00u);
    r4 = 0x0u;
    r1 = 0x640u;
    r0 = (r0) + (0x23cu);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002841a0(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x8u));
    r6 = (~(0x0u));
    r1 = (sp) + (0x6u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00262fc8; }
    r2 = (r5) + (0xc00u);
    r2 = (r2) + (0x23cu);
    r4 = 0x1u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
L_00262fc8:;
    r1 = (r1) + (0x2u);
    r3 = 0x3u;
    r2 = _cfg_rd16((r1 + 0x2u));
L_00262fd4:;
    r0 = _cfg_rd16((r1 + 0x4u));
    r1 = (r1 + 0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00262ff4; }
    r12 = (r5) + ((r4 << 3u));
    r12 = (r12) + (0xc00u);
    r12 = (r12) + (0x23cu);
    r4 = (r4) + (0x1u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r6);
    }
L_00262ff4:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = _cfg_rd16((r1 + 0x2u));
    if (Z) { goto L_00263014; }
    r12 = (r5) + ((r4 << 3u));
    r12 = (r12) + (0xc00u);
    r12 = (r12) + (0x23cu);
    r4 = (r4) + (0x1u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
L_00263014:;
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00262fd4; }
    r0 = _cfg_rd16((sp + 0x16u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026303c; }
    r1 = (r5) + ((r4 << 3u));
    r1 = (r1) + (0xc00u);
    r1 = (r1) + (0x23cu);
    r4 = (r4) + (0x1u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
L_0026303c:;
    r7 = 0x0u;
L_00263040:;
    r0 = (r8) + (r7);
    r6 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r6 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002630fc; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r12 = r0; _cfg_logic_f(r12, N, Z);
    /* nop */
    if (Z) { goto L_002630fc; }
    r1 = _cfg_rd16((r12 + 0x34u));
    r0 = (r12) + (0x32u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00263088; }
    r2 = (r5) + ((r4 << 3u));
    r4 = (r4) + (0x1u);
    _cfg_wr32((r2 + 0xe3cu), r1);
    r1 = _cfg_rd8s((r6 + 0xf0u));
    _cfg_wr32((r2 + 0xe40u), r1);
L_00263088:;
    r0 = (r0) + (0x2u);
    r2 = 0x3u;
    r1 = _cfg_rd16((r0 + 0x2u));
L_00263094:;
    r3 = _cfg_rd16((r0 + 0x4u));
    r0 = (r0 + 0x4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002630b4; }
    r9 = (r5) + ((r4 << 3u));
    r4 = (r4) + (0x1u);
    _cfg_wr32((r9 + 0xe3cu), r1);
    r1 = _cfg_rd8s((r6 + 0xf0u));
    _cfg_wr32((r9 + 0xe40u), r1);
L_002630b4:;
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_002630d4; }
    r9 = (r5) + ((r4 << 3u));
    r4 = (r4) + (0x1u);
    _cfg_wr32((r9 + 0xe3cu), r3);
    r3 = _cfg_rd8s((r6 + 0xf0u));
    _cfg_wr32((r9 + 0xe40u), r3);
L_002630d4:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00263094; }
    r0 = _cfg_rd16((r12 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002630fc; }
    r1 = (r5) + ((r4 << 3u));
    r4 = (r4) + (0x1u);
    _cfg_wr32((r1 + 0xe3cu), r0);
    r0 = _cfg_rd8s((r6 + 0xf0u));
    _cfg_wr32((r1 + 0xe40u), r0);
L_002630fc:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x18u, N, Z, C, V);
    if (N != V) { goto L_00263040; }
    r0 = 0x1u;
    r3 = r0;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r2 = 0xbu;
    r1 = r4;
    r0 = (r5) + (0x1dcu);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = 0x9u;
    /* nop */
    r0 = __h18_call_002831f0(r0, r1, r2, r3);
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002631c0, 148)
extern "C" u32 __h18_lift_002631c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002631c0");
extern "C" u32 __h18_lift_002631c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43e2a8u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r0 = 0x0u;
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = 0x24bacu;
    r4 = (r2) + (0x8cu);
    r12 = _cfg_rd16s((r1 + r2));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_00263230; }
L_002631e8:;
    r3 = (r4) + (r1);
    r3 = (r3) + (0x9000u);
    r3 = _cfg_rd8s((r3 + 0xf0u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00263238; }
    r5 = (r3) + ((r3 << 7u));
    r5 = (r5) + ((r3 << 8u));
    r3 = (r4) + ((r5 << 2u));
    r3 = _cfg_rd16((r3 + 0xd6u));
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (!Z) { goto L_00263238; }
    r0 = (r4) + (r1);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    r3 = (r0) + ((r0 << 7u));
    r0 = (r3) + ((r0 << 8u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x90u);
L_00263230:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_00263238:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x18u, N, Z, C, V);
    if (N != V) { goto L_002631e8; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00263eac, 56)
extern "C" u32 __h18_lift_00263eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00263eac");
extern "C" u32 __h18_lift_00263eac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x44ea58u;
    r1 = 0x0u;
    r2 = _cfg_rd32((r2 + 0x4u));
L_00263eb8:;
    r3 = _cfg_rd32((r2 + (r1 << 2u)));
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z) { goto L_00263ed0; }
    r0 = 0x0u;
    _cfg_wr32((r2 + (r1 << 2u)), r0);
    return r0;
L_00263ed0:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x20u, N, Z, C, V);
    if (N != V) { goto L_00263eb8; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00264a50, 196)
extern "C" u32 __h18_lift_00264a50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00264a50");
extern "C" u32 __h18_lift_00264a50(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r4 = 0x0u;
    r0 = __h18_call_00248418(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r7 = 0x1u; }
    if (Z || (N != V)) { goto L_00264b10; }
L_00264a70:;
    r0 = r4;
    r0 = __h18_call_002483b8(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00264b10; }
    r1 = _cfg_rd8((r0 + 0xbu));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_00264a9c; }
    r1 = _cfg_rd8((r0 + 0xcu));
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (Z) { goto L_00264ac4; }
L_00264a9c:;
    r1 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { r1 = _cfg_rd8((r0 + 0xeu)); }
    if (Z) { (void)_cfg_sub_f(r1, r6, N, Z, C, V); }
    if (Z) { goto L_00264ac4; }
    r1 = _cfg_rd8((r0 + 0xfu));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r0 + 0x10u)); }
    if (Z) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (!Z) { goto L_00264afc; }
L_00264ac4:;
    /* nop/hint */
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = r0;
    if (N != V) { goto L_00264afc; }
    r2 = _cfg_asr32(r4, 31u);
    r0 = (r4) + ((r2 >> 27u));
    r3 = (r0) & ~(0x1fu);
    r2 = _cfg_asr32(r0, 5u);
    r3 = (r4) - (r3);
    r0 = (r1) + ((r2 << 2u));
    r1 = _cfg_rd32((r0 + 0x7d4u));
    r1 = (r1) | ((((r3 & 0xFFu) >= 32u) ? 0u : (r7 << (r3 & 31u))));
    _cfg_wr32((r0 + 0x7d4u), r1);
L_00264afc:;
    r4 = (r4) + (0x1u);
    r0 = __h18_call_00248418(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_00264a70; }
L_00264b10:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00265da4, 128)
extern "C" u32 __h18_lift_00265da4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00265da4");
extern "C" u32 __h18_lift_00265da4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x447060u;
    r3 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00265dfc; }
    r2 = _cfg_rd32(r2);
    r12 = (r0) + ((r0 << 4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = (r2) + ((r12 << 3u));
    r2 = (r1) + (0xb00u);
    r12 = _cfg_rd8((r1 + 0xb31u));
    if (Z) { goto L_00265e00; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00265dfc; }
    r12 = 0x1u;
    _cfg_wr8((r1 + 0xb31u), r12);
    r1 = _cfg_rd8((r2 + 0x30u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00265dfc; }
L_00265dec:;
    r1 = _cfg_rd32((r3 + 0xa9cu));
    r1 = _cfg_rd32(r1);
    r0 = _cfg_rd32((r1 + (r0 << 2u)));
    _cfg_wr8((r0 + 0x1f6u), r12);
L_00265dfc:;
    return r0;
L_00265e00:;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00265dfc; }
    r12 = 0x0u;
    _cfg_wr8((r1 + 0xb31u), r12);
    r1 = _cfg_rd8((r2 + 0x30u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00265dec; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002672b0, 72)
extern "C" u32 __h18_lift_002672b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_002672b0");
extern "C" u32 __h18_lift_002672b0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x14u);
    s[0] = _cfg_rd32((sp + 0x18u));
    s[2] = _cfg_rd32((sp + 0x1cu));
    s[1] = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((sp + 0x4u), r3);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0xcu), s[2]);
    _cfg_wr32((sp + 0x10u), s[1]);
    r3 = r1;
    r1 = r0;
    _cfg_wr32(sp, r2);
    r2 = 0x1u;
    r0 = (r12) + (0x40u);
    r0 = __h18_call_0039b054(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    sp += 4u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    if (Z) { { u32 _a = r4; _cfg_wr32(_a, r12); _cfg_wr32(_a + 4u, sp); } r4 = (r4 - 0xd0u); }
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r1 = 0x1u;
    r0 = 0x32u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { r0 = ((r4 << 4u)) - (r4); }
    if (!C) { r0 = (r6) + ((r0 << 2u)); }
    if (!C) { goto L_00267368; }
    r6 = 0x433158u;
    r2 = 0x1u;
    r1 = 0x28u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r0 = 0x0u; }
    if (!C || Z) { goto L_00267368; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00389d04(r0, r1, r2, r3);
L_00267368:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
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

// DECOMP_FUNC(0x0026aac0, 256)
extern "C" u32 __h18_lift_0026aac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026aac0");
extern "C" u32 __h18_lift_0026aac0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x604u;
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x46u), r6);
    r0 = _cfg_rd8((r5 + 0x2u));
    r2 = 0xeu;
    r1 = r4;
    _cfg_wr8((r4 + 0x48u), r0);
    r0 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr16(r4, r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr16((r4 + 0x2u), r0);
    r0 = _cfg_rd16((r5 + 0xcu));
    _cfg_wr16((r4 + 0x4u), r0);
    r0 = _cfg_rd16((r5 + 0x10u));
    _cfg_wr16((r4 + 0x8u), r0);
    r0 = _cfg_rd16((r5 + 0x12u));
    _cfg_wr16((r4 + 0xau), r0);
    r0 = _cfg_rd16((r5 + 0x14u));
    _cfg_wr16((r4 + 0xcu), r0);
    r0 = _cfg_rd16((r5 + 0xeu));
    _cfg_wr16((r4 + 0x6u), r0);
    r0 = (r4) + (0x1cu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r4 + 0xeu), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r4 + 0x12u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r4 + 0x16u), r0);
    r0 = _cfg_rd16((r4 + 0xcu));
    _cfg_wr16((r4 + 0x1au), r0);
    r0 = _cfg_rd16((r5 + 0x48u));
    _cfg_wr16((r4 + 0x34u), r0);
    r0 = _cfg_rd16((r5 + 0x4au));
    _cfg_wr16((r4 + 0x36u), r0);
    r0 = _cfg_rd16((r5 + 0x4cu));
    _cfg_wr16((r4 + 0x38u), r0);
    r0 = _cfg_rd16((r5 + 0x4eu));
    _cfg_wr16((r4 + 0x3au), r0);
    r0 = _cfg_rd16((r5 + 0x50u));
    _cfg_wr16((r4 + 0x3cu), r0);
    r0 = _cfg_rd16((r5 + 0x52u));
    _cfg_wr16((r4 + 0x3eu), r0);
    r0 = _cfg_rd16((r5 + 0x54u));
    _cfg_wr16((r4 + 0x40u), r0);
    r0 = _cfg_rd16((r5 + 0x56u));
    _cfg_wr16((r4 + 0x42u), r0);
    r0 = r6;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x38u));
    r0 = r4;
    r0 = __h18_call_0024be90(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0xeu));
    _cfg_wr16((r4 + 0x2au), r0);
    r0 = _cfg_rd16((r4 + 0x10u));
    _cfg_wr16((r4 + 0x2cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026ba2c, 508)
extern "C" u32 __h18_lift_0026ba2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026ba2c");
extern "C" u32 __h18_lift_0026ba2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r5 = 0x0u; }
    if (N == V) { goto L_0026ba74; }
    r0 = _cfg_rd16((r4 + 0x36u));
    r1 = 0x1u;
    r0 = __h18_call_0029ac70(r0, r1, r2, r3);
    r1 = (0x0u) - (r0);
    r0 = _cfg_rd32((r4 + 0x6c8u));
    _cfg_wr32((r0 + 0x44u), r1);
    goto L_0026baec;
L_0026ba74:;
    r0 = (r6) + (r5);
    r0 = (r0) + (0x9100u);
    r1 = _cfg_rd16s((r4 + 0x38u));
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0026baa4; }
    r0 = _cfg_rd16((r4 + 0x36u));
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r1 = (0x0u) - (r0);
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6ccu));
    _cfg_wr32((r0 + 0x44u), r1);
L_0026baa4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0026ba74; }
    r5 = 0x0u;
L_0026bab4:;
    r0 = _cfg_rd16s((r4 + 0x38u));
    r1 = (r4) + ((r5 << 3u));
    r1 = _cfg_rd32((r1 + 0x738u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0026bae0; }
    r0 = _cfg_rd16((r4 + 0x36u));
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r1 = (0x0u) - (r0);
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    _cfg_wr32((r0 + 0x44u), r1);
L_0026bae0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0026bab4; }
L_0026baec:;
    r0 = _cfg_rd8((r4 + 0x678u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026bb18; }
    r2 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r3 = sp;
    r1 = (~(0x0u));
    r0 = __h18_call_002623ec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x6c8u));
    r1 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x40u), r1);
L_0026bb18:;
    r5 = 0x0u;
L_0026bb1c:;
    r1 = 0x9108u;
    r0 = (r6) + (r5);
    r1 = _cfg_rd8s((r0 + r1));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0026bb50; }
    r2 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r3 = sp;
    r0 = __h18_call_002623ec(r0, r1, r2, r3);
    r0 = (r4) + ((r5 << 2u));
    r1 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r0 + 0x6ccu));
    _cfg_wr32((r0 + 0x40u), r1);
L_0026bb50:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0026bb1c; }
    r5 = 0x0u;
L_0026bb60:;
    r0 = (r4) + ((r5 << 3u));
    r1 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0026bb90; }
    r2 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r3 = sp;
    r0 = __h18_call_002623ec(r0, r1, r2, r3);
    r0 = (r4) + ((r5 << 2u));
    r1 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r0 + 0x6d8u));
    _cfg_wr32((r0 + 0x40u), r1);
L_0026bb90:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0026bb60; }
    r0 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r5 = 0x0u; }
    if (N == V) { goto L_0026bbd8; }
    r5 = (r4) + (0x400u);
    r0 = _cfg_rd32((r4 + 0x6c8u));
    r5 = (r5) + (0x2c8u);
    r0 = _cfg_rd32((r0 + 0x44u));
    r4 = r0;
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x40u));
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00298fc4(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0026bbd8:;
    r0 = (r4) + ((r5 << 3u));
    r1 = _cfg_rd16s((r4 + 0x38u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0026bc10; }
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = _cfg_rd32((r0 + 0x44u));
    r7 = r0;
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = _cfg_rd32((r0 + 0x40u));
    r1 = r7;
    /* nop/hint */
    r0 = __h18_call_00298fc4(r0, r1, r2, r3);
L_0026bc10:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0026bbd8; }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026c6d0, 280)
extern "C" u32 __h18_lift_0026c6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026c6d0");
extern "C" u32 __h18_lift_0026c6d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r6 = 0x0u;
    r8 = r0;
    r0 = r1;
    r10 = r2;
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    if (Z) { goto L_0026c7dc; }
    r9 = 0x0u;
    r2 = r0;
    r3 = r10;
    r1 = (~(0x0u));
    r0 = r8;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_00259018(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r6 = 0x1u; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = r0;
    r4 = 0x0u;
L_0026c720:;
    r1 = 0x90f0u;
    r0 = (r5) + (r4);
    r1 = _cfg_rd8s((r0 + r1));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0026c750; }
    r3 = r10;
    r2 = r7;
    r0 = r8;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_00259018(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r6 = 0x1u; }
L_0026c750:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0026c720; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026c7dc; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026c7d4; }
    r0 = _cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0026c7a8; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16((r7 + 0x20u));
    r1 = 0x1u;
    r0 = __h18_call_0029ac70(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x2cu));
    r0 = (r1) - (r0);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr16((r4 + 0x2cu), r1);
    if (N == V) { goto L_0026c7d4; }
L_0026c7a0:;
    _cfg_wr16((r4 + 0x2cu), r9);
    goto L_0026c7d4;
L_0026c7a8:;
    /* nop */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16((r7 + 0x20u));
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x2cu));
    r0 = (r1) - (r0);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr16((r4 + 0x2cu), r1);
    if (N != V) { goto L_0026c7a0; }
L_0026c7d4:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_0026c7dc:;
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026cc2c, 484)
extern "C" u32 __h18_lift_0026cc2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026cc2c");
extern "C" u32 __h18_lift_0026cc2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r5 = _cfg_rd32(r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r8 = r0;
    r0 = (r5) + (0x400u);
    r2 = 0x1u;
    r1 = 0x4u;
    r0 = (r0) + (0x278u);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r4 = 0x0u;
L_0026cc58:;
    r1 = 0x0u;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x6ccu));
    _cfg_wr8((r0 + 0x27u), r1);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0026cc58; }
    r4 = 0x0u;
    r6 = 0x1u;
L_0026cc7c:;
    r0 = (r5) + ((r4 << 3u));
    r0 = (r0) + (0x700u);
    r1 = 0x0u;
    _cfg_wr16((r0 + 0x3cu), r6);
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    _cfg_wr8((r0 + 0x27u), r1);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0026cc7c; }
    r10 = 0x0u;
    r0 = (r8) + (0x9100u);
    _cfg_wr8((r5 + 0x678u), r10);
    r1 = _cfg_rd8s((r0 + 0x8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr8((r5 + 0x679u), r10); }
    r1 = _cfg_rd8s((r0 + 0x9u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr8((r5 + 0x67au), r10); }
    r0 = _cfg_rd8s((r0 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr8((r5 + 0x67bu), r10); }
L_0026ccd8:;
    r6 = (r5) + ((r4 << 3u));
    r0 = _cfg_rd32((r6 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0026ccfc; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x44u));
    r0 = (r0) & ~(0xfb00u);
    r0 = (r0) & ~(0xfbu); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0026cd04; }
L_0026ccfc:;
    r0 = 0x73cu;
    _cfg_wr16((r0 + r6), r10);
L_0026cd04:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0026ccd8; }
    r0 = _cfg_rd32((r5 + 0xb3cu));
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0026ce04; }
L_0026cd20:;
    r0 = (r5) + ((r9 << 2u));
    r0 = _cfg_rd32((r0 + 0xb34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0026cdf4; }
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_0026cdf4; }
L_0026cd44:;
    r0 = (r8) + (r4);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0026cd90; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = _cfg_rd16((r7 + 0x46u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0026cd90; }
    r0 = (r5) + (r4);
    r6 = (r5) + ((r4 << 2u));
    _cfg_wr8((r0 + 0x679u), r10);
    r0 = _cfg_rd32((r6 + 0x6ccu));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x28u), r1);
    r0 = _cfg_rd32((r6 + 0x6ccu));
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x27u), r1);
L_0026cd90:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0026cd44; }
    r4 = 0x0u;
L_0026cda0:;
    r6 = (r5) + ((r4 << 3u));
    r0 = _cfg_rd32((r6 + 0x738u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0026cde8; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x46u));
    r0 = _cfg_rd16((r7 + 0x46u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0026cde8; }
    r0 = 0x73cu;
    r1 = 0x0u;
    _cfg_wr16((r0 + r6), r10);
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r6 + 0x6d8u));
    _cfg_wr8((r0 + 0x28u), r1);
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x27u), r1);
L_0026cde8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0026cda0; }
L_0026cdf4:;
    r0 = _cfg_rd32((r5 + 0xb3cu));
    r9 = (r9) + (0x1u);
    (void)_cfg_sub_f(r9, r0, N, Z, C, V);
    if (N != V) { goto L_0026cd20; }
L_0026ce04:;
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

// DECOMP_FUNC(0x0026d080, 312)
extern "C" u32 __h18_lift_0026d080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026d080");
extern "C" u32 __h18_lift_0026d080(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0; _cfg_logic_f(r4, N, Z);
    r8 = r1;
    r5 = 0x0u;
    r0 = 0x43dcf0u;
    r6 = _cfg_rd32(r0);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0026d1b0; }
    r7 = 0x3u;
    r0 = r4;
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x50u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026d100; }
    r0 = r4;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r9 = r0;
    r0 = r4;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r9, r0, N, Z, C, V);
    if (!Z) { goto L_0026d100; }
    r0 = r4;
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x50u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r7 = (r1) - (0x1u);
L_0026d100:;
    r0 = _cfg_rd8((r6 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026d1ac; }
    r0 = _cfg_rd32((r6 + 0x30u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0026d1ac; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026d134; }
    r0 = r4;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0026d16c; }
L_0026d134:;
    r1 = 0x1u;
    r0 = 0x4u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0026d164; }
    r5 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0029357c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0026d1a4;
L_0026d164:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026d180; }
L_0026d16c:;
    r0 = r4;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0026d1ac; }
L_0026d180:;
    r1 = 0x1u;
    r0 = 0x3u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0026d1ac; }
    r5 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0029350c(r0, r1, r2, r3);
L_0026d1a4:;
    /* nop */
    r0 = __h18_call_00293a84(r0, r1, r2, r3);
L_0026d1ac:;
    r0 = r5;
L_0026d1b0:;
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

// DECOMP_FUNC(0x0026d3b0, 668)
extern "C" u32 __h18_lift_0026d3b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026d3b0");
extern "C" u32 __h18_lift_0026d3b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r8 = r0;
    r0 = 0x43dcf0u;
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd16((r4 + 0x36u));
    (void)_cfg_sub_f(r0, 0x7du, N, Z, C, V);
    if (!Z) { goto L_0026d41c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026d41c; }
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026d41c; }
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026d41c; }
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_0026d4c8; }
L_0026d41c:;
    r0 = _cfg_rd16s((r4 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r5 = 0x0u; }
    if (N == V) { goto L_0026d450; }
    r0 = _cfg_rd16((r4 + 0x36u));
    r1 = 0x1u;
    r0 = __h18_call_0029ac70(r0, r1, r2, r3);
    r1 = (0x0u) - (r0);
    r0 = _cfg_rd32((r4 + 0x6c8u));
    _cfg_wr32((r0 + 0x44u), r1);
    /* nop/hint */
    /* nop/hint */
    goto L_0026d4c8;
L_0026d450:;
    r1 = (r6) + (r5);
    r1 = (r1) + (0x9100u);
    r0 = _cfg_rd16s((r4 + 0x38u));
    r1 = _cfg_rd8s((r1 + 0x8u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0026d480; }
    r0 = _cfg_rd16((r4 + 0x36u));
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r1 = (0x0u) - (r0);
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6ccu));
    _cfg_wr32((r0 + 0x44u), r1);
L_0026d480:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0026d450; }
    r5 = 0x0u;
L_0026d490:;
    r1 = _cfg_rd16s((r4 + 0x38u));
    r0 = (r4) + ((r5 << 3u));
    r0 = _cfg_rd32((r0 + 0x738u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0026d4bc; }
    r0 = _cfg_rd16((r4 + 0x36u));
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r1 = (0x0u) - (r0);
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    _cfg_wr32((r0 + 0x44u), r1);
L_0026d4bc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0026d490; }
L_0026d4c8:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026d4fc; }
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r8;
    if (Z) { goto L_0026d5a8; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r8;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r5 = (r5) + ((r0 << 2u));
    /* nop/hint */
    goto L_0026d5fc;
L_0026d4fc:;
    r0 = r8;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0026d57c; }
    r0 = r8;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_0026d568; }
    r1 = 0x9107u;
    r0 = (r6) + (r5);
    r2 = _cfg_rd16((r4 + 0x36u));
    r3 = sp;
    r1 = _cfg_rd8s((r0 + r1));
    r0 = _cfg_rd16s((r4 + 0x38u));
L_0026d53c:;
    r0 = __h18_call_002623ec(r0, r1, r2, r3);
    r4 = (r4) + ((r5 << 2u));
    r1 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r4 + 0x6c8u));
    _cfg_wr32((r0 + 0x40u), r1);
    r0 = _cfg_rd32((r4 + 0x6c8u));
    r0 = _cfg_rd32((r0 + 0x44u));
    r1 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_00298fc4(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0026d568:;
    r2 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r3 = sp;
    r1 = (~(0x0u));
    goto L_0026d53c;
L_0026d57c:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r8;
    if (Z) { goto L_0026d5d4; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r8;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 2u));
    /* nop/hint */
    goto L_0026d5f8;
L_0026d5a8:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0 << 2u);
    r1 = (r1) + ((r1 << 1u));
    r5 = (r0) + ((r1 << 2u));
    r0 = r8;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = (r5) + (r0);
    /* nop/hint */
    goto L_0026d5fc;
L_0026d5d4:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0 << 2u);
    r1 = (r1) + ((r1 << 1u));
    r5 = (r0) + ((r1 << 2u));
    r0 = r8;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r5);
L_0026d5f8:;
    r5 = (r0) - (0x4u);
L_0026d5fc:;
    r2 = _cfg_rd16((r4 + 0x36u));
    r0 = (r4) + ((r5 << 3u));
    r3 = sp;
    r1 = _cfg_rd32((r0 + 0x738u));
    r0 = _cfg_rd16s((r4 + 0x38u));
    r0 = __h18_call_002623ec(r0, r1, r2, r3);
    r4 = (r4) + ((r5 << 2u));
    r1 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r4 + 0x6d8u));
    _cfg_wr32((r0 + 0x40u), r1);
    r0 = _cfg_rd32((r4 + 0x6d8u));
    /* nop/hint */
    r0 = _cfg_rd32((r0 + 0x44u));
    r1 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_00298fc4(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x0026d64c, 452)
extern "C" u32 __h18_lift_0026d64c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026d64c");
extern "C" u32 __h18_lift_0026d64c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r8 = r0;
    r0 = 0x43dcf0u;
    r5 = r1;
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r6 = r0;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    if (Z) { goto L_0026d6ac; }
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r8;
    if (Z) { goto L_0026d76c; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r8;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r5 = (r5) + ((r0 << 2u));
    goto L_0026d7c0;
L_0026d6ac:;
    r0 = r8;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0026d740; }
    r0 = r8;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_0026d720; }
    r0 = (r7) + (r5);
    r6 = (r0) + (0x9100u);
    r1 = _cfg_rd16((r4 + 0x36u));
    r0 = _cfg_rd8s((r6 + 0x7u));
    r3 = (sp) + (0x4u);
    r2 = sp;
    r0 = __h18_call_0028cd9c(r0, r1, r2, r3);
    r6 = _cfg_rd8s((r6 + 0x7u));
L_0026d6f4:;
    r0 = (r4) + ((r5 << 2u));
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x6c8u));
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_00298fc4(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r5;
    r0 = r6;
    goto L_0026d800;
L_0026d720:;
    r1 = _cfg_rd16((r4 + 0x36u));
    r3 = (sp) + (0x4u);
    r2 = sp;
    r0 = (~(0x0u));
    r0 = __h18_call_0028cd9c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0026d6f4;
L_0026d740:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r8;
    if (Z) { goto L_0026d798; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r8;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 2u));
    /* nop/hint */
    goto L_0026d7bc;
L_0026d76c:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0 << 2u);
    r1 = (r1) + ((r1 << 1u));
    r5 = (r0) + ((r1 << 2u));
    r0 = r8;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = (r5) + (r0);
    /* nop/hint */
    goto L_0026d7c0;
L_0026d798:;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0 << 2u);
    r1 = (r1) + ((r1 << 1u));
    r5 = (r0) + ((r1 << 2u));
    r0 = r8;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r5);
L_0026d7bc:;
    r5 = (r0) - (0x4u);
L_0026d7c0:;
    r1 = _cfg_rd16((r4 + 0x36u));
    r6 = (r4) + ((r5 << 3u));
    r3 = (sp) + (0x4u);
    r0 = _cfg_rd32((r6 + 0x738u));
    r2 = sp;
    r0 = __h18_call_0028cd9c(r0, r1, r2, r3);
    r0 = (r4) + ((r5 << 2u));
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_00298fc4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x738u));
    r2 = 0x1u;
    r1 = r5;
L_0026d800:;
    r0 = __h18_call_0026ce10(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026ddc4, 380)
extern "C" u32 __h18_lift_0026ddc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ddc4");
extern "C" u32 __h18_lift_0026ddc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dcf0u;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r4 = 0x0u;
    r9 = (~(0x0u));
    r6 = _cfg_rd32(r0);
L_0026ddd8:;
    r5 = (r6) + ((r4 << 2u));
    r7 = (r5) + (0x400u);
    r0 = _cfg_rd32((r5 + 0x6c8u));
    r7 = (r7) + (0x2c8u);
    r0 = __h18_call_0033c69c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029af4c(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r0 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0026de34; }
    r0 = _cfg_rd16s(r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0026de78; }
    r0 = _cfg_rd32((r5 + 0x6c8u));
    r0 = __h18_call_0028de84(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0026de78; }
    goto L_0026de6c;
L_0026de34:;
    r0 = _cfg_rd32((r5 + 0x6c8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16s(r8);
    r0 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0026de78; }
    r0 = _cfg_rd32((r5 + 0x6c8u));
    r0 = __h18_call_0028de84(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0026de78; }
L_0026de6c:;
    r0 = _cfg_rd32((r5 + 0x6c8u));
    r0 = __h18_call_0028de84(r0, r1, r2, r3);
    r9 = r0;
L_0026de78:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0026ddd8; }
    r4 = 0x0u;
L_0026de88:;
    r5 = (r6) + ((r4 << 2u));
    r7 = (r5) + (0x400u);
    r0 = _cfg_rd32((r5 + 0x6d8u));
    r7 = (r7) + (0x2d8u);
    r0 = __h18_call_0033c69c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029af4c(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r0 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0026dee4; }
    r0 = _cfg_rd16s(r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0026df28; }
    r0 = _cfg_rd32((r5 + 0x6d8u));
    r0 = __h18_call_0028de84(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0026df28; }
    goto L_0026df1c;
L_0026dee4:;
    r0 = _cfg_rd32((r5 + 0x6d8u));
    r0 = _cfg_rd32((r0 + 0x34u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16s(r8);
    r0 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0026df28; }
    r0 = _cfg_rd32((r5 + 0x6d8u));
    r0 = __h18_call_0028de84(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0026df28; }
L_0026df1c:;
    r0 = _cfg_rd32((r5 + 0x6d8u));
    r0 = __h18_call_0028de84(r0, r1, r2, r3);
    r9 = r0;
L_0026df28:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0026de88; }
    r0 = r9;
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

// DECOMP_FUNC(0x0026e594, 252)
extern "C" u32 __h18_lift_0026e594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026e594");
extern "C" u32 __h18_lift_0026e594(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x0u;
    r9 = r0;
    r0 = _cfg_rd32((r0 + 0x310u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0026e68c; }
L_0026e5ac:;
    r0 = _cfg_rd32((r9 + 0x318u));
    r1 = (r8) + ((r8 << 2u));
    r4 = (r0) + ((r1 << 4u));
    r0 = r4;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0026e67c; }
    r0 = r4;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_0026e67c; }
L_0026e5ec:;
    r5 = (r6) + ((r4 << 6u));
    r0 = _cfg_rd8s(r5);
    (void)_cfg_sub_f(r0, 0x30u, N, Z, C, V);
    if (Z) { goto L_0026e640; }
    (void)_cfg_sub_f(r0, 0x31u, N, Z, C, V);
    if (!Z) { goto L_0026e670; }
    r0 = _cfg_rd32((r5 + 0x3cu));
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0026e67c; }
    r2 = 0x1u;
    r0 = _cfg_rd32((r5 + 0x3cu));
    r1 = r2;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0026e670;
L_0026e640:;
    r5 = _cfg_rd32((r5 + 0x3cu));
    r0 = r5;
    r0 = __h18_call_0028ec78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0026e670; }
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_00295cbc(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
L_0026e670:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_0026e5ec; }
L_0026e67c:;
    r0 = _cfg_rd32((r9 + 0x310u));
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0026e5ac; }
L_0026e68c:;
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

// DECOMP_FUNC(0x0026f0d8, 156)
extern "C" u32 __h18_lift_0026f0d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026f0d8");
extern "C" u32 __h18_lift_0026f0d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43da28u;
    r2 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_0026f168; }
L_0026f0ec:;
    r3 = (r2) + ((r1 << 2u));
    r3 = _cfg_rd8((r3 + 0x494u));
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z) { goto L_0026f10c; }
    r12 = (r2) + (r1);
    r12 = _cfg_rd8((r12 + 0x4beu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026f154; }
L_0026f10c:;
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (Z) { goto L_0026f120; }
    (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V);
    if (Z) { goto L_0026f13c; }
    goto L_0026f15c;
L_0026f120:;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_0026f15c; }
    r3 = (r2) + (r1);
    r3 = _cfg_rd8((r3 + 0x4beu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026f154; }
    goto L_0026f15c;
L_0026f13c:;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0026f15c; }
    r3 = (r2) + (r1);
    r3 = _cfg_rd8((r3 + 0x4beu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026f15c; }
L_0026f154:;
    r0 = 0x1u;
    return r0;
L_0026f15c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0026f0ec; }
L_0026f168:;
    r0 = 0x0u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_0024c538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024c538"); // 0x0024c538
extern "C" u32 __h18_call_0027d9b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d9b8"); // 0x0027d9b8
// DECOMP_FUNC(0x0027007c, 328)
extern "C" u32 __h18_lift_0027007c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027007c");
extern "C" u32 __h18_lift_0027007c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = _cfg_rd8(r0);
    r8 = 0x49fd14u;
    r9 = (~(0x0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002700c8; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00270140; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_00270188; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_002700c4; }
    r1 = _cfg_rd8((r0 + 0x1u));
    _cfg_wr32(r8, r1);
    r0 = _cfg_rd8((r0 + 0x2u));
    _cfg_wr32((r8 + 0x4u), r0);
    r8 = (r8 + 0x4u);
    _cfg_wr32((r8 + 0x8u), r9);
L_002700c4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_002700c8:;
    r7 = 0x0u;
    r5 = 0x1u;
    r6 = 0x2u;
    r4 = r7;
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    }
    r0 = __h18_call_0024c538(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00270134; }
L_002700ec:;
    r0 = r4;
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r1 = _cfg_rd8s(r0);
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { r1 = _cfg_rd8s((r0 + 0x1u)); }
    if (Z) { (void)_cfg_sub_f(r1, r6, N, Z, C, V); }
    if (Z) { r1 = _cfg_rd8((r0 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r1, r7, N, Z, C, V); }
    if (!Z) { goto L_00270120; }
    r0 = _cfg_rd8((r0 + 0x3u));
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (!Z) { r9 = r0; }
    goto L_00270138;
L_00270120:;
    r4 = (r4) + (0x1u);
    r0 = __h18_call_0024c538(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_002700ec; }
L_00270134:;
    r9 = (~(0x0u));
L_00270138:;
    _cfg_wr32((r8 + 0xcu), r9);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00270140:;
    r1 = _cfg_rd8((r0 + 0x1u));
    r2 = (r8) + (0x4u);
    _cfg_wr32(r8, r1);
    r1 = _cfg_rd8((r0 + 0x2u));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd32((r0 + 0xdd8u));
    _cfg_wr32((r8 + 0xcu), r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r8 + 0x10u), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r8 + 0x14u), r1);
    r1 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r8 + 0x18u), r1);
    r1 = _cfg_rd32((r0 + 0x10u));
    _cfg_wr32((r8 + 0x1cu), r1);
    r0 = _cfg_rd32((r0 + 0x14u));
    _cfg_wr32((r8 + 0x20u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00270188:;
    r1 = _cfg_rd8((r0 + 0x1u));
    r2 = (r8) + (0x4u);
    _cfg_wr32(r8, r1);
    r1 = _cfg_rd8((r0 + 0x2u));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd32((r0 + 0xdd8u));
    _cfg_wr32((r8 + 0xcu), r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r8 + 0x10u), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r8 + 0x14u), r1);
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r8 + 0x18u), r0);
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


// DECOMP_FUNC(0x00270298, 168)
extern "C" u32 __h18_lift_00270298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270298");
extern "C" u32 __h18_lift_00270298(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43e278u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    r1 = _cfg_rd32(r1);
    if (Z) { goto L_002702e4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r3 = 0x1u;
    if (Z) { goto L_0027030c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0027031c; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { _cfg_wr8((r1 + 0xcu), r3); }
    if (Z) { goto L_0027032c; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_002702e0; }
    _cfg_wr8((r1 + 0xcu), r3);
    _cfg_wr32((r1 + 0x10u), r3);
    _cfg_wr8((r1 + 0xf98u), r3);
L_002702e0:;
    return r0;
L_002702e4:;
    _cfg_wr8((r1 + 0xcu), r2);
    _cfg_wr32((r1 + 0x10u), r2);
    _cfg_wr32((r1 + 0x14u), r2);
    _cfg_wr32((r1 + 0x18u), r2);
    _cfg_wr8((r1 + 0xf60u), r2);
    _cfg_wr8((r1 + 0xf63u), r2);
    _cfg_wr8((r1 + 0xf64u), r2);
    _cfg_wr8((r1 + 0xf65u), r2);
    _cfg_wr8((r1 + 0xf98u), r2);
    return r0;
L_0027030c:;
    _cfg_wr8((r1 + 0xcu), r3);
    _cfg_wr8((r1 + 0xf98u), r2);
    _cfg_wr32((r1 + 0x10u), r3);
    return r0;
L_0027031c:;
    r0 = _cfg_rd8((r1 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x14u), r3); }
    if (!Z) { goto L_002702e0; }
L_0027032c:;
    _cfg_wr32((r1 + 0x10u), r2);
    _cfg_wr32((r1 + 0x14u), r2);
    _cfg_wr32((r1 + 0x18u), r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00270340, 196)
extern "C" u32 __h18_lift_00270340(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270340");
extern "C" u32 __h18_lift_00270340(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r4;
    r6 = 0x44cd88u;
L_00270350:;
    r1 = (r4) + ((r4 << 1u));
    r1 = (r1) + ((r4 << 4u));
    r0 = _cfg_rd32(r6);
    r5 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd8((r5 + 0x9d8u));
    r5 = (r5 + 0x9d8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00270378; }
    r0 = _cfg_rd32((r5 + 0x30u));
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x30u), r7);
L_00270378:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00270350; }
    r4 = 0x0u;
L_00270388:;
    r0 = _cfg_rd32(r6);
    r1 = (r4) + ((r4 << 1u));
    r1 = (r1) + ((r4 << 4u));
    r5 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd8((r5 + 0x58u));
    r5 = (r5 + 0x58u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r5 + 0x2cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = _cfg_rd32((r5 + 0x30u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002703bc; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x30u), r7);
L_002703bc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V);
    if (N != V) { goto L_00270388; }
    r4 = 0x0u;
L_002703cc:;
    r0 = _cfg_rd32(r6);
    r0 = (r0) + ((r4 << 3u));
    r0 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002703f0; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + ((r4 << 3u));
    _cfg_wr32((r0 + 0x1cu), r7);
L_002703f0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002703cc; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00273ec4, 224)
extern "C" u32 __h18_lift_00273ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273ec4");
extern "C" u32 __h18_lift_00273ec4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r6 = 0x0u;
    r9 = r0;
    r4 = r6;
    r0 = __h18_call_002673e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00273fa0; }
L_00273ee4:;
    r0 = r4;
    r0 = __h18_call_00267370(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd8s(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r5 + 0x12u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00273f8c; }
    r0 = __h18_call_0027dbd8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0x12u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00273f8c; }
    r0 = (r6) + ((r6 << 2u));
    r7 = (r9) + ((r0 << 2u));
    r8 = (r7) + (0xf20u);
    r0 = _cfg_rd8((r7 + 0xf20u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00273f88; }
    r0 = (r6) + (0x310u);
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r7 + 0xf20u)); }
    if (!Z) { r0 = (r0) & ~(0x4u); }
    if (!Z) { goto L_00273f84; }
    r0 = _cfg_rd16s((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00273f60; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00273f88; }
L_00273f60:;
    r0 = _cfg_rd16s((r5 + 0x16u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00273f7c; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00273f88; }
L_00273f7c:;
    r0 = _cfg_rd8((r7 + 0xf20u));
    r0 = (r0) | (0x4u);
L_00273f84:;
    _cfg_wr8(r8, r0);
L_00273f88:;
    r6 = (r6) + (0x1u);
L_00273f8c:;
    r4 = (r4) + (0x1u);
    r0 = __h18_call_002673e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_00273ee4; }
L_00273fa0:;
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

// DECOMP_FUNC(0x00275a38, 84)
extern "C" u32 __h18_lift_00275a38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275a38");
extern "C" u32 __h18_lift_00275a38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x447600u;
    r0 = 0x0u;
    r2 = _cfg_rd32(r1);
L_00275a44:;
    r1 = (r0) + ((r0 << 1u));
    r1 = (r2) + ((r1 << 7u));
    r3 = _cfg_rd8((r1 + 0x34u));
    r1 = (r1 + 0x34u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00275a74; }
    r1 = _cfg_rd32((r1 + 0x174u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00275a6c; }
    (void)_cfg_sub_f(r1, 0xbu, N, Z, C, V);
    if (N != V) { goto L_00275a74; }
L_00275a6c:;
    r0 = 0x1u;
    return r0;
L_00275a74:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x20u, N, Z, C, V);
    if (N != V) { goto L_00275a44; }
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00275b48, 228)
extern "C" u32 __h18_lift_00275b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275b48");
extern "C" u32 __h18_lift_00275b48(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = 0x49f91cu;
    r3 = 0x447e88u;
    r2 = _cfg_rd32((r1 + 0x14u));
    r2 = (r2) & (0xffu);
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr8(r0, r2);
    if (Z) { goto L_00275b98; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_00275be8; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00275b94; }
    r2 = _cfg_rd32(r1);
    r3 = (~(0x0u));
    _cfg_wr8((r0 + 0x1u), r2);
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr8((r0 + 0x2u), r1);
    _cfg_wr32((r0 + 0xdd8u), r3);
L_00275b94:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00275b98:;
    r2 = _cfg_rd32(r1);
    _cfg_wr8((r0 + 0x1u), r2);
    r2 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr8((r0 + 0x2u), r2);
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r0 + 0xdd8u), r1);
    r1 = _cfg_rd32(r3);
    r2 = _cfg_rd32((r1 + 0x1cu));
    _cfg_wr32((r0 + 0x4u), r2);
    r2 = _cfg_rd32((r1 + 0x20u));
    _cfg_wr32((r0 + 0x8u), r2);
    r2 = _cfg_rd32((r1 + 0x24u));
    _cfg_wr32((r0 + 0xcu), r2);
    r1 = _cfg_rd32((r1 + 0x50u));
    _cfg_wr32((r0 + 0x10u), r1);
    r1 = 0x4474f4u;
    r1 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r1 + 0x18u));
    _cfg_wr32((r0 + 0x14u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00275be8:;
    r2 = _cfg_rd32(r1);
    _cfg_wr8((r0 + 0x1u), r2);
    r2 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr8((r0 + 0x2u), r2);
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r0 + 0xdd8u), r1);
    r1 = _cfg_rd32(r3);
    r2 = _cfg_rd32((r1 + 0x1cu));
    _cfg_wr32((r0 + 0x4u), r2);
    r2 = _cfg_rd32((r1 + 0x20u));
    _cfg_wr32((r0 + 0x8u), r2);
    r1 = _cfg_rd32((r1 + 0x24u));
    _cfg_wr32((r0 + 0xcu), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002761fc, 212)
extern "C" u32 __h18_lift_002761fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002761fc");
extern "C" u32 __h18_lift_002761fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x1u;
    r5 = 0x49f91cu;
    r0 = _cfg_rd32((r5 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00276260; }
    r0 = __h18_call_00248ffc(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00276260; }
    r4 = r0;
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = r0;
    if (N != V) { goto L_00276258; }
    r0 = _cfg_asr32(r0, (_cfg_asr32(r4, 31u)) >= 32u ? 31u : (_cfg_asr32(r4, 31u)));
    r2 = (r4) + ((r0 >> 27u));
    r0 = _cfg_asr32(r0, (_cfg_asr32(r2, 5u)) >= 32u ? 31u : (_cfg_asr32(r2, 5u)));
    r2 = (r2) & ~(0x1fu);
    r0 = (r1) + ((r0 << 2u));
    r2 = (r4) - (r2);
    r1 = _cfg_rd32((r0 + 0x7d4u));
    r1 = (r1) | (((r2 >= 32u) ? 0u : (r6 << (r2 & 31u))));
    _cfg_wr32((r0 + 0x7d4u), r1);
L_00276258:;
    r0 = _cfg_rd32((r5 + 0x3cu));
    r0 = __h18_call_00248fa4(r0, r1, r2, r3);
L_00276260:;
    r0 = _cfg_rd32((r5 + 0x40u));
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002762c4; }
    r0 = __h18_call_00248ffc(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002762c0; }
    r4 = r0;
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = r0;
    if (N != V) { goto L_002762b8; }
    r0 = _cfg_asr32(r0, (_cfg_asr32(r4, 31u)) >= 32u ? 31u : (_cfg_asr32(r4, 31u)));
    r2 = (r4) + ((r0 >> 27u));
    r0 = _cfg_asr32(r0, (_cfg_asr32(r2, 5u)) >= 32u ? 31u : (_cfg_asr32(r2, 5u)));
    r2 = (r2) & ~(0x1fu);
    r0 = (r1) + ((r0 << 2u));
    r2 = (r4) - (r2);
    r1 = _cfg_rd32((r0 + 0x7d4u));
    r1 = (r1) | (((r2 >= 32u) ? 0u : (r6 << (r2 & 31u))));
    _cfg_wr32((r0 + 0x7d4u), r1);
L_002762b8:;
    r0 = _cfg_rd32((r5 + 0x40u));
    r0 = __h18_call_00248fa4(r0, r1, r2, r3);
L_002762c0:;
    _cfg_wr32((r5 + 0x40u), r7);
L_002762c4:;
    _cfg_wr8((r5 + 0x22du), r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002763a8, 224)
extern "C" u32 __h18_lift_002763a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002763a8");
extern "C" u32 __h18_lift_002763a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447e28u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = _cfg_rd32(r0);
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x49f91cu;
    r6 = (r0) + (0x0u);
    r0 = _cfg_rd8((r0 + 0x284u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr8((r6 + 0x284u), r0); }
    if (!Z) { goto L_0027647c; }
    r0 = (r6) + (0x94u);
    r0 = __h18_call_002711e0(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r6 + 0x2f8u), r0);
    r0 = _cfg_rd16s((r4 + 0x2eu));
    r3 = (r6) + (0x324u);
    _cfg_wr32((r6 + 0x2fcu), r0);
    r0 = _cfg_rd16s((r4 + 0x30u));
    _cfg_wr32((r6 + 0x300u), r0);
    r0 = _cfg_rd32((r4 + 0xddcu));
    _cfg_wr32((r6 + 0x304u), r0);
    r0 = _cfg_rd16s((r4 + 0x32u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r6 + 0x308u), s[0]);
    r0 = _cfg_rd16s((r4 + 0x34u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r6 + 0x30cu), s[0]);
    r0 = _cfg_rd16s((r4 + 0x36u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r6 + 0x310u), s[0]);
    r0 = _cfg_rd16s((r4 + 0x38u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r6 + 0x314u), s[0]);
    r0 = _cfg_rd16s((r4 + 0x38u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r6 + 0x318u), s[0]);
    r0 = _cfg_rd32((r5 + 0x2cu));
    _cfg_wr32((r6 + 0x31cu), r0);
    r0 = _cfg_rd32((r5 + 0x30u));
    _cfg_wr32((r6 + 0x320u), r0);
    r0 = (r6) + (0x94u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32((r6 + 0x90u));
    _cfg_wr32((r6 + 0x330u), r0);
    _cfg_wr32((r6 + 0x334u), r0);
L_0027647c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002765b8, 276)
extern "C" u32 __h18_lift_002765b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002765b8");
extern "C" u32 __h18_lift_002765b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r4 = 0x0u;
    r0 = 0x30u;
    r1 = r4;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r8 = 0x433158u;
    r5 = r0;
    r2 = 0x0u;
    r1 = 0x27u;
    r3 = _cfg_rd32(r8);
    r0 = r3;
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x0u; }
    if (Z || (N != V)) { goto L_002766c0; }
L_00276600:;
    r1 = 0x0u;
    r0 = 0x30u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 2u)); }
    if (!C) { r0 = (r7) + ((r0 << 3u)); }
    if (!C) { goto L_00276664; }
    r0 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x27u;
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r1 = (r5) + (r0);
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!C || Z) { r0 = r9; }
    if (!C || Z) { goto L_00276664; }
    r0 = _cfg_rd32(r8);
    r1 = (r4) - (r5);
    r0 = __h18_call_003880c4(r0, r1, r2, r3);
L_00276664:;
    r0 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00276680; }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_00276680; }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00276680:;
    r4 = (r4) + (0x1u);
    r0 = 0x30u;
    r1 = 0x0u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r3 = _cfg_rd32(r8);
    r5 = r0;
    r2 = 0x0u;
    r1 = 0x27u;
    r0 = r3;
    r0 = __h18_call_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00276600; }
L_002766c0:;
    r0 = (~(0x0u));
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

// DECOMP_FUNC(0x00276840, 820)
extern "C" u32 __h18_lift_00276840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276840");
extern "C" u32 __h18_lift_00276840(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_00275a38(r0, r1, r2, r3);
    r7 = 0x49f91cu;
    r11 = r0;
    r9 = 0x433158u;
    r8 = (~(0x0u));
    r0 = _cfg_rd8((r7 + 0x26u));
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002769d8; }
    r0 = __h18_call_002857e4(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    if (Z) { goto L_00276b60; }
    r4 = 0x0u;
    r0 = 0x23u;
    r1 = 0x7u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r9);
    r1 = _cfg_rd32((r1 + 0x41cu));
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00276b60; }
L_002768a4:;
    r1 = 0x7u;
    r0 = 0x23u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 1u)); }
    if (!C) { r5 = (r5) + ((r0 << 2u)); }
    if (!C) { goto L_00276900; }
    r1 = _cfg_rd32(r9);
    r2 = _cfg_rd32((r1 + 0x41cu));
    r1 = _cfg_rd32((r1 + 0x420u));
    r3 = (r0) + (r2);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!C || Z) { r5 = r10; }
    if (!C || Z) { goto L_00276900; }
    r0 = (r4) - (r0);
    r0 = (r0) + ((r0 << 1u));
    r5 = (r1) + ((r0 << 2u));
L_00276900:;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8s((r5 + 0x3u)); }
    if (Z) { (void)_cfg_sub_f(r0, r7, N, Z, C, V); }
    if (!Z) { goto L_002769a4; }
    r0 = _cfg_rd16s((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00276954; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002769a4; }
    r0 = _cfg_rd16((r5 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00276964; }
L_0027693c:;
    r0 = _cfg_rd16s((r5 + 0x6u));
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00276964; }
    goto L_002769a4;
L_00276954:;
    r0 = _cfg_rd16((r5 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027693c; }
    goto L_002769a4;
L_00276964:;
    r0 = _cfg_rd16((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00276984; }
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_00299064(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002769a4; }
L_00276984:;
    r0 = _cfg_rd16((r5 + 0xau));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002769a4; }
    r0 = _cfg_rd32((r6 + 0xe54u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z) { goto L_00276b1c; }
    goto L_00276b24;
L_002769a4:;
    r4 = (r4) + (0x1u);
    r0 = 0x23u;
    r1 = 0x7u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r9);
    r1 = _cfg_rd32((r1 + 0x41cu));
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002768a4; }
    goto L_00276b60;
L_002769d8:;
    r4 = 0x0u;
    r0 = 0x23u;
    r1 = 0x7u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r9);
    r1 = _cfg_rd32((r1 + 0x41cu));
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00276b60; }
L_00276a08:;
    r1 = 0x7u;
    r0 = 0x23u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 1u)); }
    if (!C) { r5 = (r5) + ((r0 << 2u)); }
    if (!C) { goto L_00276a64; }
    r1 = _cfg_rd32(r9);
    r2 = _cfg_rd32((r1 + 0x41cu));
    r1 = _cfg_rd32((r1 + 0x420u));
    r3 = (r0) + (r2);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!C || Z) { r5 = r10; }
    if (!C || Z) { goto L_00276a64; }
    r0 = (r4) - (r0);
    r0 = (r0) + ((r0 << 1u));
    r5 = (r1) + ((r0 << 2u));
L_00276a64:;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00276b30; }
    r0 = _cfg_rd8s((r5 + 0x1u));
    r1 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00276b30; }
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = _cfg_rd8s((r5 + 0x2u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00276b30; }
    r0 = _cfg_rd16s((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00276ad0; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00276b30; }
    r0 = _cfg_rd16((r5 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00276ae0; }
L_00276ab8:;
    r0 = _cfg_rd16s((r5 + 0x6u));
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00276b30; }
    goto L_00276ae0;
L_00276ad0:;
    r0 = _cfg_rd16((r5 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00276ab8; }
    goto L_00276b30;
L_00276ae0:;
    r0 = _cfg_rd16((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00276b00; }
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_00299064(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00276b30; }
L_00276b00:;
    r0 = _cfg_rd16((r5 + 0xau));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00276b30; }
    r0 = _cfg_rd32((r6 + 0xe54u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_00276b24; }
L_00276b1c:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00276b24:;
    r0 = r5;
    _cfg_wr32((r6 + 0xe54u), r4);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_00276b30:;
    r4 = (r4) + (0x1u);
    r0 = 0x23u;
    r1 = 0x7u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r9);
    r1 = _cfg_rd32((r1 + 0x41cu));
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00276a08; }
L_00276b60:;
    r0 = 0x0u;
    _cfg_wr32((r6 + 0xe54u), r8);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027d884, 308)
extern "C" u32 __h18_lift_0027d884(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d884");
extern "C" u32 __h18_lift_0027d884(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r7 = r1;
    r4 = 0x0u;
    r0 = 0x23u;
    r1 = 0x8u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r8 = 0x433158u;
    r1 = _cfg_rd32(r8);
    r1 = _cfg_rd32((r1 + 0x424u));
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x0u; }
    if (Z || (N != V)) { goto L_0027d9a4; }
L_0027d8c0:;
    r1 = 0x8u;
    r0 = 0x23u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r10;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 1u)); }
    if (!C) { r5 = (r5) + ((r0 << 3u)); }
    if (!C) { goto L_0027d91c; }
    r1 = _cfg_rd32(r8);
    r2 = _cfg_rd32((r1 + 0x424u));
    r1 = _cfg_rd32((r1 + 0x428u));
    r3 = (r0) + (r2);
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!C || Z) { r5 = r9; }
    if (!C || Z) { goto L_0027d91c; }
    r0 = (r4) - (r0);
    r0 = (r0) + ((r0 << 1u));
    r5 = (r1) + ((r0 << 3u));
L_0027d91c:;
    r0 = _cfg_rd8s(r5);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027d9a4; }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_0027d974; }
    r0 = _cfg_rd8s((r5 + 0x1u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_0027d974; }
    r0 = _cfg_rd16s((r5 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027d958; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027d974; }
L_0027d958:;
    r0 = _cfg_rd16s((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027d9ac; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027d9ac; }
L_0027d974:;
    r4 = (r4) + (0x1u);
    r0 = 0x23u;
    r1 = 0x8u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r8);
    r1 = _cfg_rd32((r1 + 0x424u));
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027d8c0; }
L_0027d9a4:;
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
L_0027d9ac:;
    r0 = r5;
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

// DECOMP_FUNC(0x0027da20, 224)
extern "C" u32 __h18_lift_0027da20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027da20");
extern "C" u32 __h18_lift_0027da20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r6 = r0;
    r8 = r1;
    r11 = r2;
    r0 = 0x23u;
    r1 = 0x1u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r9 = 0x433158u;
    r4 = 0x0u;
    r1 = _cfg_rd32(r9);
    r1 = _cfg_rd32((r1 + 0x3ecu));
    r5 = (r1) + (r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r10 = 0x0u; }
    if (Z || (N != V)) { goto L_0027daf4; }
L_0027da60:;
    r1 = 0x1u;
    r0 = 0x23u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 1u)); }
    if (!C) { r0 = (r7) + ((r0 << 2u)); }
    if (!C) { goto L_0027dab8; }
    r1 = _cfg_rd32(r9);
    r2 = _cfg_rd32((r1 + 0x3ecu));
    r1 = _cfg_rd32((r1 + 0x3f0u));
    r3 = (r0) + (r2);
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (!C) { r0 = (r4) - (r0); }
    if (!C) { r0 = (r0) + ((r0 << 1u)); }
    if (!C) { r0 = (r1) + ((r0 << 2u)); }
    if (C) { r0 = r10; }
L_0027dab8:;
    r1 = _cfg_rd8s(r0);
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027daf4; }
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { goto L_0027dae8; }
    r1 = _cfg_rd8s((r0 + 0x1u));
    (void)_cfg_sub_f(r1, r8, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r0 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r0, r11, N, Z, C, V); }
    if (!Z) { goto L_0027dae8; }
    r0 = r4;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_0027dae8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_0027da60; }
L_0027daf4:;
    r0 = (~(0x0u));
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027de94, 376)
extern "C" u32 __h18_lift_0027de94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027de94");
extern "C" u32 __h18_lift_0027de94(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x4000u);
    r0 = _cfg_rd32((r0 + 0xc0u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    sp = (sp) - (0x8u);
    r6 = r1;
    r5 = (r5) + (0x4a0u);
    if (Z) { goto L_0027df1c; }
    r1 = _cfg_rd32(r5);
    _cfg_logic_f((r1) & (0x200u), N, Z);
    if (Z) { goto L_0027df1c; }
    r1 = _cfg_rd32((r4 + 0x154u));
    r3 = _cfg_rd32((r4 + 0x150u));
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r3)));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = (r4) + (0x144u);
    r1 = r0;
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = r6;
    r0 = __h18_call_003bc8b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x158u));
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32((r4 + 0x15cu));
    _cfg_wr32((r6 + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x160u));
    _cfg_wr32((r6 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x164u));
    _cfg_wr32((r6 + 0xcu), r0);
    r0 = _cfg_rd32((r4 + 0x168u));
    _cfg_wr32((r6 + 0x10u), r0);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0027df1c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0027df84; }
    r2 = _cfg_rd32((r4 + 0x144u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { r3 = _cfg_rd32((r4 + 0x148u)); }
    if (N == V) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (N == V) { goto L_0027df54; }
    r0 = __h18_call_0023ec74(r0, r1, r2, r3);
    r1 = r0;
    r0 = r6;
    r0 = __h18_call_003bc204(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0027dfb0;
L_0027df54:;
    r12 = _cfg_rd32((r4 + 0x150u));
    r4 = (r4 + 0x150u);
    r1 = _cfg_rd32((r4 + 0x4u));
    r12 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r12)));
    _cfg_wr32(sp, r12);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    _cfg_wr32((sp + 0x4u), r1);
    r1 = r0;
    r0 = r6;
    r0 = __h18_call_003bc8b0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0027dfb0;
L_0027df84:;
    r0 = _cfg_rd32((r4 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0027dfb0; }
    r0 = __h18_call_003bc35c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xc4u));
    r4 = (r4 + 0xc4u);
    r4 = (r4) + (0x8cu);
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r2)));
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    r0 = r6;
    r0 = __h18_call_003bc470(r0, r1, r2, r3);
L_0027dfb0:;
    r0 = _cfg_rd32((r6 + 0x1cu));
    r1 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { r1 = (r1) | (0x40000u); }
    if (Z) { r1 = (r1) & ~(0x40000u); }
    _cfg_wr32(r5, r1);
    r0 = __h18_call_002904d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0027dff8; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00299084(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r5 + 0x4u)); }
    if (!Z) { r1 = (r1) | (0x4u); }
    if (!Z) { goto L_0027e000; }
L_0027dff8:;
    r1 = _cfg_rd32((r5 + 0x4u));
    r1 = (r1) & ~(0x4u);
L_0027e000:;
    _cfg_wr32((r5 + 0x4u), r1);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027e108, 152)
extern "C" u32 __h18_lift_0027e108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e108");
extern "C" u32 __h18_lift_0027e108(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = (r0) + (0x2000u);
    r12 = _cfg_rd32((r2 + 0x314u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0027e184; }
    r6 = 0x1c6u;
    r2 = _cfg_rd32((r2 + 0x310u));
    r3 = _cfg_rd32((r0 + 0x88u));
    r1 = 0x0u;
    r5 = 0x4u;
    r0 = (r0) + (0x1fc0u);
L_0027e134:;
    r4 = _cfg_rd32((r2 + (r1 << 4u)));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027e14c; }
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (!Z) { goto L_0027e178; }
    goto L_0027e190;
L_0027e14c:;
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (!Z) { goto L_0027e190; }
    r4 = (r5) + ((r1 << 4u));
    r8 = _cfg_rd32(r0);
    r4 = _cfg_rd32((r2 + r4));
    r7 = (r4) + ((r4 << 4u));
    r4 = (r7) + ((r4 << 6u));
    r4 = (r6) + ((r4 << 3u));
    r4 = _cfg_rd16((r8 + r4));
    _cfg_logic_f((r4) & (0x1c0u), N, Z);
    if (Z) { goto L_0027e190; }
L_0027e178:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027e134; }
L_0027e184:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = 0x0u;
    return r0;
L_0027e190:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027e1a0, 996)
extern "C" u32 __h18_lift_0027e1a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_0027e1a0");
extern "C" u32 __h18_lift_0027e1a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r4 = r2;
    r8 = 0x0u;
    r7 = r1;
    r11 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x1cu);
    r0 = (sp) + (0x48u);
    s[16] = _cfg_rd32((sp + 0x64u));
    { u32 _b = r0;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x5cu);
    { u32 _b = r0;
    r9 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd16s((r2 + 0x62u));
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N == V) { r8 = 0x1u; }
    if (N == V) { goto L_0027e1f0; }
    r2 = 0x1u;
    r3 = 0x0u;
    r1 = r2;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
L_0027e1f0:;
    r0 = _cfg_rd32((sp + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r0) + (r11);
    _cfg_wr32(sp, r0);
    if (N != V) { goto L_0027e264; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x62u));
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r1 = r0;
    if (!Z) { goto L_0027e264; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027e264; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0027e264; }
    r0 = _cfg_rd32(sp);
    _cfg_wr32(sp, r1);
    r3 = r7;
    r2 = 0x0u;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0x434290u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x6u;
    _cfg_wr8((r0 + 0x4u), r1);
    r1 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x18u), r1);
    r0 = (r0 + 0x18u);
    _cfg_wr32((r0 + 0x10u), r10);
L_0027e264:;
    r0 = (r11) + (r9);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r10 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = (r11) + (r9);
    _cfg_wr32((sp + 0x14u), r0);
    if (Z || (N != V)) { goto L_0027e33c; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0027e3dc; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027e2c4; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0027e2c4; }
    r1 = 0x5u;
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32((sp + 0xcu), s[16]);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32(sp, r5);
    r0 = _cfg_rd32((sp + 0x14u));
    r3 = r4;
    r2 = r7;
    r1 = 0x0u;
    r0 = __h18_call_00226a60(r0, r1, r2, r3);
L_0027e2c4:;
    r11 = 0x434290u;
    r8 = 0x0u;
    r3 = r7;
    r2 = r8;
    r0 = _cfg_rd32(r11);
    r1 = r10;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r9 = 0x1cu;
    _cfg_wr8((r0 + 0x4u), r9);
    _cfg_wr32((r0 + 0x14u), r4);
    r0 = (r0 + 0x14u);
    r3 = r7;
    _cfg_wr32((r0 + 0x14u), r8);
    r0 = (r0 + 0x14u);
    r2 = 0x0u;
    _cfg_wr32((r0 + 0x24u), r5);
    r0 = _cfg_rd32(r11);
    r5 = 0x1u;
    r1 = r10;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    _cfg_wr8((r0 + 0x4u), r9);
    _cfg_wr32((r0 + 0x14u), r4);
    r0 = (r0 + 0x14u);
    _cfg_wr32((r0 + 0x14u), r5);
    r0 = (r0 + 0x14u);
    _cfg_wr32((r0 + 0x24u), r6);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027e48c; }
    goto L_0027e468;
L_0027e33c:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0027e3d4; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027e384; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0027e384; }
    r3 = (sp) + (0x4u);
    r2 = 0x3u;
    r1 = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    _cfg_wr32((sp + 0xcu), s[16]);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32(sp, r6);
    r0 = _cfg_rd32((sp + 0x14u));
    r3 = r4;
    r2 = r7;
    r0 = __h18_call_00226a60(r0, r1, r2, r3);
L_0027e384:;
    r0 = 0x434290u;
    r3 = r7;
    r5 = 0x1u;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r1 = r10;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x1cu;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r4);
    r0 = (r0 + 0x14u);
    _cfg_wr32((r0 + 0x14u), r5);
    r0 = (r0 + 0x14u);
    _cfg_wr32((r0 + 0x24u), r6);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027e48c; }
    goto L_0027e468;
L_0027e3d4:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0027e48c; }
L_0027e3dc:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027e41c; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0027e41c; }
    r3 = (sp) + (0x4u);
    r2 = 0x2u;
    r1 = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    _cfg_wr32((sp + 0xcu), s[16]);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32(sp, r5);
    r0 = _cfg_rd32((sp + 0x14u));
    r3 = r4;
    r2 = r7;
    r0 = __h18_call_00226a60(r0, r1, r2, r3);
L_0027e41c:;
    r0 = 0x434290u;
    r6 = 0x0u;
    r3 = r7;
    r2 = r6;
    r0 = _cfg_rd32(r0);
    r1 = r10;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x1cu;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r4);
    r0 = (r0 + 0x14u);
    _cfg_wr32((r0 + 0x14u), r6);
    r0 = (r0 + 0x14u);
    _cfg_wr32((r0 + 0x24u), r5);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x68u));
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0027e48c; }
L_0027e468:;
    r0 = 0x0u;
    r1 = 0x1u;
    _cfg_wr32(sp, r1);
    r2 = 0x10001c1u;
    r3 = r0;
    r1 = r0;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = __h18_call_00250800(r0, r1, r2, r3);
L_0027e48c:;
    r0 = _cfg_rd32((sp + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027e568; }
    r11 = r0;
    r0 = _cfg_rd32((sp + 0x14u));
    r8 = 0x0u;
    r5 = 0x0u;
    r6 = (r0) + (0x1u);
    r0 = _cfg_rd16s((r4 + 0x62u));
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N == V) { r8 = 0x1u; }
    if (N == V) { goto L_0027e4d4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x62u));
    /* nop/hint */
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = _cfg_rd16((r0 + 0xfau)); }
L_0027e4d4:;
    r10 = 0x434290u;
    r9 = 0x0u;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r6)));
    r3 = r7;
    r0 = _cfg_rd32(r10);
    r2 = r9;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x1du;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r4);
    r0 = (r0 + 0x14u);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x14u), r9);
    r0 = (r0 + 0x14u);
    _cfg_wr32((r0 + 0x24u), r11);
    r0 = (r5) & ~(r11);
    if (!Z) { goto L_0027e568; }
    r1 = 0x586u;
    _cfg_logic_f((r0) & (r1), N, Z);
    if (!Z) { goto L_0027e568; }
    r0 = (r6) + (0x1u);
    r3 = r7;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = _cfg_rd32(r10);
    r2 = 0x0u;
    r5 = r1;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x14u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r4);
    r0 = _cfg_rd32(r10);
    r3 = r7;
    r2 = 0x0u;
    r1 = r5;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0xau;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), r4);
    r0 = (r0 + 0x14u);
    _cfg_wr32((r0 + 0x14u), r11);
L_0027e568:;
    sp = (sp) + (0x1cu);
    r0 = 0x1u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x0027e854, 216)
extern "C" u32 __h18_lift_0027e854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027e854");
extern "C" u32 __h18_lift_0027e854(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x62u));
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_0027e928; }
    r0 = _cfg_rd16((r5 + 0xfau));
    r6 = 0x0u;
    _cfg_logic_f((r0) & (0x180u), N, Z);
    if (Z) { goto L_0027e898; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = (r4) + (0x48u);
    r0 = 0x3u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    _cfg_wr32((r4 + 0xa0u), r6);
    goto L_0027e8e4;
L_0027e898:;
    r0 = _cfg_rd32((r4 + 0x50u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { goto L_0027e8e4; }
    r0 = _cfg_rd16s((r4 + 0x60u));
    _cfg_wr32((r4 + 0x48u), r6);
    _cfg_wr32((r4 + 0x4cu), r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0xa0u), r6);
    if (N != V) { goto L_0027e8e4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x60u));
    r0 = (r0) + (0x1fc0u);
    r0 = _cfg_rd32(r0);
    r2 = (r1) + ((r1 << 4u));
    r1 = (r2) + ((r1 << 6u));
    r1 = (r0) + ((r1 << 3u));
    r2 = _cfg_rd32(r1);
    r2 = (r2) & ~(0x80000u);
    _cfg_wr32(r1, r2);
L_0027e8e4:;
    r0 = _cfg_rd16s((r4 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0027e928; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x60u));
    r0 = (r0) + (0x1fc0u);
    r0 = _cfg_rd32(r0);
    r2 = (r1) + ((r1 << 4u));
    r1 = (r2) + ((r1 << 6u));
    r0 = _cfg_add_f(r0, (r1 << 3u), N, Z, C, V);
    if (Z) { goto L_0027e928; }
    r1 = _cfg_rd16((r5 + 0xfau));
    r2 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x3e8u), N, Z);
    if (Z) { r2 = (r2) & ~(0x80000u); }
    if (!Z) { r2 = (r2) | (0x80000u); }
    _cfg_wr32(r0, r2);
L_0027e928:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027eb98, 76)
extern "C" u32 __h18_lift_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98");
extern "C" u32 __h18_lift_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027ebbc; }
    r0 = _cfg_rd32((r0 + 0x84u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0027ebb8; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0027ebc0; }
L_0027ebb8:;
    r0 = 0x0u;
L_0027ebbc:;
    return r0;
L_0027ebc0:;
    r1 = 0x3c7u;
    r2 = 0x434278u;
    r0 = (r0) * (r1);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = (r2) + ((r0 << 2u));
    r0 = (r0) + (0x4u);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00282d98, 96)
extern "C" u32 __h18_lift_00282d98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282d98");
extern "C" u32 __h18_lift_00282d98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4d9758u;
    r1 = _cfg_rd8((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00282dbc; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00282de0; }
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N != V) { goto L_00282de0; }
L_00282dbc:;
    r0 = 0x4d976cu;
    r1 = _cfg_rd8((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00282de8; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00282de0; }
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N == V) { goto L_00282de8; }
L_00282de0:;
    r0 = 0x1u;
    return r0;
L_00282de8:;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00282f3c, 420)
extern "C" u32 __h18_lift_00282f3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00282f3c");
extern "C" u32 __h18_lift_00282f3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_rd32(r0);
    r0 = 0x0u;
    r1 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32((r4 + 0x1cu)); }
    if (!Z) { (void)_cfg_sub_f(r2, 0x6u, N, Z, C, V); }
    if (Z) { goto L_00282f8c; }
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V); }
    if (Z) { goto L_00282fec; }
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V); }
    if (Z) { goto L_00283008; }
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0xau, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd16s((r4 + 0x38u)); }
    if (Z) { goto L_002830bc; }
    goto L_002830c4;
L_00282f8c:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00282fc0; }
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x1a4u);
    r5 = r0;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 2u));
    /* nop */
    goto L_002830b4;
L_00282fc0:;
    r0 = (r4) + (0x940u);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (((r0 << 2u)) >= 32u ? 0u : ((r0) << (((r0 << 2u)) & 31u)));
    r1 = (r1) + ((r1 << 1u));
    r5 = (r0) + ((r1 << 2u));
    r0 = (r4) + (0x940u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    /* nop */
    goto L_002830b4;
L_00282fec:;
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0xdcu);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop */
    if (Z) { goto L_002830d4; }
    goto L_00283048;
L_00283008:;
    r0 = _cfg_rd8((r4 + 0x42u));
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x208u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r4) + (0x800u); }
    if (!Z) { r5 = (r5) + (0x26cu); }
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop */
    if (N == V) { goto L_00283060; }
    r0 = r5;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop */
    if (Z) { goto L_002830d4; }
L_00283048:;
    /* nop */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r4);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    goto L_002830bc;
L_00283060:;
    r0 = _cfg_rd8((r4 + 0x42u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r5;
    if (Z) { goto L_0028308c; }
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 2u));
    /* nop */
    goto L_002830b0;
L_0028308c:;
    /* nop */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r0 = (((r0 << 2u)) >= 32u ? 0u : ((r0) << (((r0 << 2u)) & 31u)));
    r1 = (r1) + ((r1 << 1u));
    r6 = (r0) + ((r1 << 2u));
    r0 = r5;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r6);
L_002830b0:;
    r0 = (r0) - (0x4u);
L_002830b4:;
    r0 = (r4) + ((r0 << 3u));
    r0 = _cfg_rd32((r0 + 0x738u));
L_002830bc:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002830d4; }
L_002830c4:;
    /* nop */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r0 + 0x46u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002830d4:;
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002830e0, 272)
extern "C" u32 __h18_lift_002830e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002830e0");
extern "C" u32 __h18_lift_002830e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32((r0 + 0x1cu)); }
    if (!Z) { (void)_cfg_sub_f(r2, 0x6u, N, Z, C, V); }
    if (Z) { goto L_002831e4; }
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V); }
    if (Z) { goto L_0028312c; }
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V); }
    if (Z) { goto L_00283160; }
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0xau, N, Z, C, V); }
    if (Z) { goto L_002831d4; }
    goto L_002831e4;
L_0028312c:;
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0xdcu);
    r5 = r0;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002831e4; }
    r0 = r5;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002831e4; }
    goto L_002831e0;
L_00283160:;
    r1 = _cfg_rd8((r0 + 0x42u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002831a0; }
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x26cu);
    r5 = r0;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002831e4; }
    r0 = r5;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002831e4; }
    goto L_002831e0;
L_002831a0:;
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x208u);
    r5 = r0;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002831e4; }
    r0 = r5;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002831e4; }
    goto L_002831e0;
L_002831d4:;
    r0 = _cfg_rd16s((r0 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_002831e4; }
L_002831e0:;
    r4 = 0x1u;
L_002831e4:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00284aa8, 364)
extern "C" u32 __h18_lift_00284aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00284aa8");
extern "C" u32 __h18_lift_00284aa8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r6 = 0x44cd88u;
L_00284ab4:;
    r0 = (r5) + ((r5 << 1u));
    r0 = (r0) + ((r5 << 4u));
    r1 = _cfg_rd32(r6);
    r4 = (r1) + ((r0 << 2u));
    r0 = _cfg_rd8((r4 + 0x58u));
    r4 = (r4 + 0x58u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00284c00; }
    r0 = _cfg_rd16s((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_00284afc; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (Z) { goto L_00284afc; }
    r2 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_00284b80; }
    goto L_00284c00;
L_00284afc:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_00253394(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00284c00; }
    r0 = _cfg_rd32(r6);
    r0 = _cfg_rd16s((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N == V) { goto L_00284b58; }
    r0 = _cfg_rd16((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { goto L_00284bbc; }
    r3 = _cfg_rd16s((r4 + 0x22u));
    r4 = (r4) + (0xcu);
    r2 = (~(0x0u));
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = 0x1fu;
    r0 = 0x0u;
    r0 = __h18_call_002526fc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00284c00;
L_00284b58:;
    r3 = _cfg_rd16s((r4 + 0x22u));
    r4 = (r4) + (0xcu);
    r2 = (~(0x0u));
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = 0x25u;
    r0 = 0x0u;
    r0 = __h18_call_002526fc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00284c00;
L_00284b80:;
    r1 = _cfg_rd16s((r1 + 0x4u));
    (void)_cfg_sub_f(r1, 0x64u, N, Z, C, V);
    if (N == V) { goto L_00284be4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00284bbc; }
    r3 = _cfg_rd16s((r4 + 0x22u));
    r4 = (r4) + (0xcu);
    r2 = (~(0x0u));
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = 0x1du;
    r0 = 0x0u;
    r0 = __h18_call_002526fc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00284c00;
L_00284bbc:;
    r3 = _cfg_rd16s((r4 + 0x22u));
    r4 = (r4) + (0xcu);
    r2 = (~(0x0u));
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = 0x1eu;
    r0 = 0x0u;
    r0 = __h18_call_002526fc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00284c00;
L_00284be4:;
    r3 = _cfg_rd16s((r4 + 0x22u));
    r4 = (r4) + (0xcu);
    r2 = (~(0x0u));
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = 0x26u;
    r0 = 0x0u;
    r0 = __h18_call_002526fc(r0, r1, r2, r3);
L_00284c00:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_00284ab4; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
// DECOMP_FUNC(0x00285560, 644)
extern "C" u32 __h18_lift_00285560(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00285560");
extern "C" u32 __h18_lift_00285560(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r5 = r0;
    if (!Z) { goto L_00285584; }
    r0 = 0xbu;
    _cfg_wr8((r5 + 0xdd0u), r0);
    _cfg_wr8((r5 + 0xdd1u), r0);
L_00285584:;
    r1 = 0x4bce8cu;
    r2 = 0x5u;
    _cfg_wr8((r5 + 0xdd2u), r2);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0xdd3u), r2);
    _cfg_wr32((r1 + 0x24cu), r0);
    _cfg_wr8((r1 + 0x250u), r0);
    _cfg_wr8((r5 + 0xdd4u), r0);
    _cfg_wr8((r5 + 0xdd5u), r0);
    _cfg_wr8((r5 + 0xdd6u), r0);
    _cfg_wr8((r5 + 0xdd7u), r0);
    _cfg_wr8(r1, r2);
    r7 = 0x1u;
    r4 = (r5) + (0xd00u);
    _cfg_wr8((r1 + 0x1u), r2);
    _cfg_wr32((r1 + 0x244u), r7);
    r1 = _cfg_rd8s((r4 + 0xd1u));
    r2 = r0;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00285664; }
L_002855d4:;
    r3 = _cfg_rd8s((r4 + 0xd0u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r3 = ((r2 << 4u)) - (r2); }
    if (!Z && (N == V)) { r6 = (r5) + ((r3 << 3u)); }
    if (Z || (N != V)) { goto L_00285654; }
L_002855ec:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r3 = 0x0u;
    if (Z) { goto L_00285628; }
    r12 = _cfg_rd8s((r4 + 0xd1u));
    r12 = (r12) - (0x1u);
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00285628; }
    r12 = _cfg_rd8s((r4 + 0xd0u));
    r12 = (r12) - (0x1u);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (Z) { goto L_00285628; }
    r12 = (r2) | (r1);
    _cfg_logic_f((r12) & (0x1u), N, Z);
    if (!Z) { goto L_0028562c; }
L_00285628:;
    r3 = 0x1u;
L_0028562c:;
    r12 = (r6) + ((r1 << 3u));
    r1 = (r1) + (0x1u);
    _cfg_wr8((r12 + 0x3cu), r3);
    _cfg_wr8((r12 + 0x3du), r0);
    _cfg_wr8((r12 + 0x3eu), r0);
    _cfg_wr8((r12 + 0x3fu), r0);
    _cfg_wr8((r12 + 0x41u), r0);
    r3 = _cfg_rd8s((r4 + 0xd0u));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002855ec; }
L_00285654:;
    r1 = _cfg_rd8s((r4 + 0xd1u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002855d4; }
L_00285664:;
    r0 = 0x64u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    r0 = _cfg_rd8s((r4 + 0xd0u));
    if (C) { goto L_0028572c; }
    r0 = (r0) - (0x4u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x2u);
    r0 = (r0) & ~(0x10000u);
    r0 = (r0) & ~(0x1u);
    r0 = (r5) + ((r0 << 3u));
    _cfg_wr8((r0 + 0xb4u), r7);
    r0 = _cfg_rd8s((r4 + 0xd0u));
    r0 = (r0) - (0x4u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r4 + 0xd1u));
    r1 = (r0) + (0x2u);
    r1 = (r1) & ~(0x10000u);
    r0 = (r2) - (0x2u);
    r1 = (r1) & ~(0x1u);
    r0 = ((r0 << 4u)) - (r0);
    r0 = (r5) + ((r0 << 3u));
    r0 = (r0) + ((r1 << 3u));
    _cfg_wr8((r0 + 0x3cu), r7);
    r0 = _cfg_rd8s((r4 + 0xd1u));
    r0 = (r0) - (0x8u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x4u);
    r0 = (r0) & ~(0x10000u);
    r0 = (r0) & ~(0x1u);
    r0 = ((r0 << 4u)) - (r0);
    r0 = (r5) + ((r0 << 3u));
    _cfg_wr8((r0 + 0x44u), r7);
    r0 = _cfg_rd8s((r4 + 0xd0u));
    r6 = (r0) - (0x2u);
    r0 = _cfg_rd8s((r4 + 0xd1u));
    r0 = (r0) - (0x8u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x4u);
    r0 = (r0) & ~(0x10000u);
    r0 = (r0) & ~(0x1u);
    r0 = ((r0 << 4u)) - (r0);
    r0 = (r5) + ((r0 << 3u));
    r0 = (r0) + ((r6 << 3u));
    _cfg_wr8((r0 + 0x3cu), r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0028572c:;
    r0 = (r0) - (0x8u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x4u);
    r0 = (r0) & ~(0x10000u);
    r0 = (r0) & ~(0x1u);
    r0 = (r5) + ((r0 << 3u));
    _cfg_wr8((r0 + 0xb4u), r7);
    r0 = _cfg_rd8s((r4 + 0xd0u));
    r0 = (r0) - (0x8u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r4 + 0xd1u));
    r1 = (r0) + (0x4u);
    r1 = (r1) & ~(0x10000u);
    r0 = (r2) - (0x2u);
    r1 = (r1) & ~(0x1u);
    r0 = ((r0 << 4u)) - (r0);
    r0 = (r5) + ((r0 << 3u));
    r0 = (r0) + ((r1 << 3u));
    _cfg_wr8((r0 + 0x3cu), r7);
    r0 = _cfg_rd8s((r4 + 0xd1u));
    r0 = (r0) - (0x4u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x2u);
    r0 = (r0) & ~(0x10000u);
    r0 = (r0) & ~(0x1u);
    r0 = ((r0 << 4u)) - (r0);
    r0 = (r5) + ((r0 << 3u));
    _cfg_wr8((r0 + 0x44u), r7);
    r0 = _cfg_rd8s((r4 + 0xd0u));
    r6 = (r0) - (0x2u);
    r0 = _cfg_rd8s((r4 + 0xd1u));
    r0 = (r0) - (0x4u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x2u);
    r0 = (r0) & ~(0x10000u);
    r0 = (r0) & ~(0x1u);
    r0 = ((r0 << 4u)) - (r0);
    r0 = (r5) + ((r0 << 3u));
    r0 = (r0) + ((r6 << 3u));
    _cfg_wr8((r0 + 0x3cu), r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x00285f14, 416)
extern "C" u32 __h18_lift_00285f14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00285f14");
extern "C" u32 __h18_lift_00285f14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r6 = r0;
    r11 = 0x43e2a8u;
    r0 = 0xfffdb4d7u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x4cu);
    r4 = _cfg_rd32((r11 + 0x4u));
    r5 = (r4) + (0x88u);
    r8 = (r5) - (r0);
    r0 = 0x556u;
    r7 = _cfg_rd8(r8);
    s[16] = _cfg_rd32((r4 + 0x8cu));
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x28u), r0);
    r0 = 0x557u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x2cu), r0);
    r0 = 0x421u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    r4 = (r4) + (0x1f400u);
    r4 = (r4) + (0xdcu);
    _cfg_wr32((sp + 0x30u), r0);
    s[17] = _cfg_rd32(r4);
    r0 = __h18_call_0033f90c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x20u), r0);
    r0 = 0x4042acu;
    r4 = 0x0u;
    r10 = (sp) + (0x38u);
    r9 = sp;
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r0 = _cfg_rd32((r0 + 0x10u));
    _cfg_wr32((sp + 0x10u), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
L_00285f98:;
    r0 = _cfg_rd32((r9 + (r4 << 2u)));
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    _cfg_wr8((r10 + r4), r0);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (!C) { goto L_00285f98; }
    r2 = 0x24d28u;
    r1 = _cfg_rd32((r11 + 0x8u));
    r0 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r5 = (r5) + (0x1f400u);
    r5 = (r5) + (0x54u);
    _cfg_wr32(r5, s[17]);
    r0 = _cfg_rd32((sp + 0x20u));
    r0 = __h18_call_0033f99c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00285ff0; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_0028605c; }
    goto L_00286084;
L_00285ff0:;
    r1 = _cfg_rd32((r11 + 0x4u));
    r0 = _cfg_rd32((sp + 0x28u));
    _cfg_wr32((r1 + 0x8cu), s[16]);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8(r8, r7);
    if (Z) { goto L_00286018; }
    r2 = 0x1u;
    r0 = 0x556u;
    r1 = r2;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_00286018:;
    r0 = _cfg_rd32((sp + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00286034; }
    r2 = 0x1u;
    r0 = 0x557u;
    r1 = r2;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_00286034:;
    r0 = _cfg_rd32((sp + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00286084; }
    r2 = 0x1u;
    r1 = r2;
    r0 = (r2) + (0x420u);
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00286084;
L_0028605c:;
    r0 = _cfg_rd8((r10 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00286078; }
    r2 = 0x1u;
    r0 = _cfg_rd32((r9 + (r4 << 2u)));
    r1 = r2;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_00286078:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (!C) { goto L_0028605c; }
L_00286084:;
    r0 = _cfg_rd32((sp + 0x20u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    sp = (sp) + (0x4cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x00287c44, 156)
extern "C" u32 __h18_lift_00287c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287c44");
extern "C" u32 __h18_lift_00287c44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x4474f0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r3 = _cfg_rd32((r3 + 0x4u));
    if (Z) { goto L_00287cc0; }
    r12 = _cfg_rd32((r3 + 0x2a0u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32((r3 + 0x2a4u)); }
    if (!Z) { (void)_cfg_sub_f(r12, r2, N, Z, C, V); }
    if (!Z && (N == V)) { goto L_00287cb8; }
    r12 = 0x1u;
    _cfg_wr32((r3 + 0x2a0u), r12);
    r12 = 0x4474f0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    r4 = (r1) + ((r1 << 2u));
    r12 = _cfg_rd32((r12 + 0x4u));
    r1 = 0xcccccccdu;
    r12 = (r12) + (0x200u);
    _cfg_wr16((r12 + 0xa8u), r0);
    r0 = 0xffffu;
    _cfg_wr32((r3 + 0x2a4u), r2);
    r0 = (r0) & ((r4 << 1u));
    _cfg_wr16((r12 + 0xacu), r0);
    r2 = (((r0 << 2u)) >= 32u ? 0u : ((r2) << (((r0 << 2u)) & 31u)));
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r2)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r0 = (((r0 >> 3u)) >= 32u ? 0u : ((r0) >> (((r0 >> 3u)) & 31u)));
    _cfg_wr16((r12 + 0xaau), r0);
    _cfg_wr16((r12 + 0xaeu), r0);
L_00287cb8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_00287cc0:;
    r0 = 0x0u;
    _cfg_wr32((r3 + 0x2a0u), r0);
    _cfg_wr32((r3 + 0x2a4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00289654, 284)
extern "C" u32 __h18_lift_00289654(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289654");
extern "C" u32 __h18_lift_00289654(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r5 = r1;
    r0 = __h18_call_002897fc(r0, r1, r2, r3);
    r1 = _cfg_rd8(r0);
    r7 = 0x49f91cu;
    r6 = 0x0u;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r4 = r6;
    if (Z) { goto L_0028968c; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_002896d0; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0028975c; }
    goto L_0028971c;
L_0028968c:;
    r1 = (r0) + (0x4u);
    r2 = _cfg_rd8((r0 + 0x3u));
    r4 = 0x1u;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    }
    r1 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_rd8((r0 + 0x1u));
    r0 = __h18_call_002897dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028975c; }
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x6u;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    _cfg_wr8((r7 + 0x2f8u), r6);
    /* nop */
    goto L_0028975c;
L_002896d0:;
    r1 = (r0) + (0x4u);
    r2 = _cfg_rd8((r0 + 0x1u));
    r4 = 0x1u;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    }
    r1 = _cfg_rd8((r0 + 0x2u));
    r0 = (r2) + (0x64u);
    r2 = (~(0x0u));
    r0 = __h18_call_002897dc(r0, r1, r2, r3);
    r0 = (~(0x0u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32((r7 + 0x8u), r0);
    if (Z) { goto L_0028975c; }
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x8u;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    _cfg_wr8((r7 + 0x2f8u), r6);
    /* nop */
    goto L_0028975c;
L_0028971c:;
    r0 = _cfg_rd8((r0 + 0x1u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = 0x1u;
    if (Z) { goto L_0028974c; }
    _cfg_wr32(sp, r0);
    r2 = 0x4u;
    r1 = sp;
    r0 = 0xeu;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    _cfg_wr8((r7 + 0x2f8u), r6);
    /* nop */
    goto L_0028975c;
L_0028974c:;
    r2 = 0x0u;
    r0 = (r0) + (0xc8u);
    r1 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
L_0028975c:;
    /* nop */
    r0 = __h18_call_00289770(r0, r1, r2, r3);
    r0 = r4;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00289924, 96)
extern "C" u32 __h18_lift_00289924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289924");
extern "C" u32 __h18_lift_00289924(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4d9758u;
    r1 = _cfg_rd8((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00289948; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00289974; }
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N != V) { goto L_00289974; }
L_00289948:;
    r0 = 0x4d976cu;
    r1 = _cfg_rd8((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028996c; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00289974; }
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N != V) { goto L_00289974; }
L_0028996c:;
    r0 = 0x1u;
    return r0;
L_00289974:;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028a0bc, 196)
extern "C" u32 __h18_lift_0028a0bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028a0bc");
extern "C" u32 __h18_lift_0028a0bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r7 = r0;
    r5 = r1;
    if (Z) { goto L_0028a0e4; }
    r0 = 0x432fc8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002a704c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028a154; }
L_0028a0e4:;
    r0 = _cfg_rd32((r7 + 0x310u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0028a174; }
L_0028a0f4:;
    r0 = _cfg_rd32((r7 + 0x318u));
    r1 = (r6) + ((r6 << 2u));
    r8 = (r0) + ((r1 << 4u));
    r0 = r8;
    r0 = __h18_call_002ac3b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0028a164; }
    r0 = r8;
    r0 = __h18_call_002ac384(r0, r1, r2, r3);
    r4 = r0;
    r0 = r8;
    r0 = __h18_call_002ac350(r0, r1, r2, r3);
    r3 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (!C || Z) { goto L_0028a164; }
L_0028a134:;
    r1 = (r4) + ((r0 << 6u));
    r2 = _cfg_rd8s(r1);
    (void)_cfg_sub_f(r2, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V); }
    if (Z) { r1 = _cfg_rd32((r1 + 0x3cu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_0028a158; }
    r0 = 0x1u;
L_0028a154:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0028a158:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (!C) { goto L_0028a134; }
L_0028a164:;
    r0 = _cfg_rd32((r7 + 0x310u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0028a0f4; }
L_0028a174:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028a180, 144)
extern "C" u32 __h18_lift_0028a180(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("camp_func_0028a180");
extern "C" u32 __h18_lift_0028a180(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    r12 = (r0) + ((r2 << 2u));
    r0 = (r0) + (r2);
    r5 = (r0) + (0x3400u);
    r4 = _cfg_rd32((sp + 0x14u));
    r6 = (r0) + (0x3800u);
    r5 = (r5) + (0x3bcu);
    r2 = 0x37f0u;
    r8 = 0x1u;
    r6 = (r6) + (0x9u);
    r0 = (r0) + (0x3800u);
    r0 = (r0) + (0x4u);
    _cfg_wr8(r5, r8);
    _cfg_wr8(r6, r4);
    r7 = 0x0u;
    _cfg_wr8(r0, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    _cfg_wr32((r2 + r12), r7);
    if (Z) { goto L_0028a1f0; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0028a1e8; }
    r12 = (r12) + (0x3400u);
    r12 = (r12) + (0x3dcu);
    r0 = _cfg_rd32(r12);
    r0 = (r0) + (r1);
    _cfg_wr32(r12, r0);
L_0028a1e8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
L_0028a1f0:;
    r12 = (r12) + (0x3400u);
    r12 = (r12) + (0x3c8u);
    r0 = _cfg_rd32(r12);
    r0 = (r0) + (r1);
    _cfg_wr32(r12, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x0028a210, 296)
extern "C" u32 __h18_lift_0028a210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a210");
extern "C" u32 __h18_lift_0028a210(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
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
    r3 = 0x439c88u;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    r0 = (~(0x0u));
    r12 = _cfg_rd32((r3 + 0x20u));
    r3 = 0x0u;
L_0028a224:;
    r4 = (r12) + (r3);
    r4 = (r4) + (0xe000u);
    r4 = _cfg_rd8s((r4 + 0x1cu));
    r5 = (r4) - (0x1u);
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (C) { goto L_0028a284; }
    r5 = (r3) + ((r3 << 2u));
    r4 = (r4) + ((r4 << 2u));
    r5 = (r12) + ((r5 << 5u));
    r4 = (r5) + ((r4 << 2u));
    r4 = (r4) + (0xd400u);
    s[3] = _cfg_rd32((r4 + 0x1f8u));
    _cfg_vcmp_f(s[3], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[3] = _cfg_rd32((r4 + 0x1fcu)); }
    if (Z) { _cfg_vcmp_f(s[3], s[1], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { s[3] = _cfg_rd32((r4 + 0x200u)); }
    if (Z) { _cfg_vcmp_f(s[3], s[2], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_0028a284; }
    r0 = _cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0028a290; }
    goto L_0028a2bc;
L_0028a284:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0028a224; }
L_0028a290:;
    r3 = 0x0u;
L_0028a294:;
    r4 = (r12) + (r3);
    r4 = (r4) + (0xe000u);
    r4 = _cfg_rd8s((r4 + 0x1cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0028a2b0; }
    r0 = r3;
    goto L_0028a2bc;
L_0028a2b0:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0028a294; }
L_0028a2bc:;
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (C) { goto L_0028a2d8; }
    r3 = (r12) + (r0);
    r4 = (r3) + (0xe000u);
    r3 = _cfg_rd8s((r4 + 0x1cu));
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0028a2e4; }
L_0028a2d8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    r0 = (~(0x0u));
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0028a2e4:;
    r5 = (r0) + ((r0 << 2u));
    r3 = (r3) + ((r3 << 2u));
    r7 = 0xd618u;
    r12 = (r12) + ((r5 << 5u));
    r3 = (r12) + ((r3 << 2u));
    r6 = 0x1u;
    r8 = (r7) | (r6);
    r12 = (r3) + (0xd400u);
    _cfg_wr8((r7 + r3), r6);
    r12 = (r12) + (0x20cu);
    _cfg_wr8((r8 + r3), r2);
    r5 = (r8) + (r6);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    _cfg_wr8((r5 + r3), r1);
    r1 = _cfg_rd8((r4 + 0x1cu));
    r1 = (r1) + (0x1u);
    _cfg_wr8((r4 + 0x1cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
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

// DECOMP_FUNC(0x0028a338, 348)
extern "C" u32 __h18_lift_0028a338(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("camp_func_0028a338");
extern "C" u32 __h18_lift_0028a338(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    r4 = (sp) + (0x1cu);
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028a410; }
    r12 = 0x439c88u;
    r0 = (~(0x0u));
    r4 = _cfg_rd32((r12 + 0x20u));
    r12 = 0x0u;
L_0028a35c:;
    r6 = (r4) + (r12);
    r6 = (r6) + (0xd500u);
    r6 = _cfg_rd8s((r6 + 0xfcu));
    r7 = (r6) - (0x1u);
    (void)_cfg_sub_f(r7, 0x7u, N, Z, C, V);
    if (C) { goto L_0028a3bc; }
    r7 = (r12) + ((r12 << 1u));
    r6 = (r6) + ((r6 << 1u));
    r7 = (r4) + ((r7 << 6u));
    r6 = (r7) + ((r6 << 3u));
    r6 = (r6) + (0xc800u);
    s[3] = _cfg_rd32((r6 + 0x1d4u));
    _cfg_vcmp_f(s[3], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[3] = _cfg_rd32((r6 + 0x1d8u)); }
    if (Z) { _cfg_vcmp_f(s[3], s[1], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { s[3] = _cfg_rd32((r6 + 0x1dcu)); }
    if (Z) { _cfg_vcmp_f(s[3], s[2], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_0028a3bc; }
    r0 = _cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0028a3c8; }
    goto L_0028a3f4;
L_0028a3bc:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0028a35c; }
L_0028a3c8:;
    r12 = 0x0u;
L_0028a3cc:;
    r6 = (r4) + (r12);
    r6 = (r6) + (0xd500u);
    r6 = _cfg_rd8s((r6 + 0xfcu));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0028a3e8; }
    r0 = r12;
    goto L_0028a3f4;
L_0028a3e8:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0028a3cc; }
L_0028a3f4:;
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (C) { goto L_0028a410; }
    r6 = (r4) + (r0);
    r7 = (r6) + (0xd500u);
    r12 = _cfg_rd8s((r7 + 0xfcu));
    (void)_cfg_sub_f(r12, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0028a41c; }
L_0028a410:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 28u;
    r0 = (~(0x0u));
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0028a41c:;
    r8 = (r0) + ((r0 << 1u));
    r12 = (r12) + ((r12 << 1u));
    r4 = (r4) + ((r8 << 6u));
    r10 = 0xc9f8u;
    r12 = (r4) + ((r12 << 3u));
    r9 = 0x1u;
    r4 = (r10) | (r9);
    _cfg_wr8((r10 + r12), r9);
    r8 = (r12) + (0xc800u);
    r9 = (r12) + (0xca00u);
    r10 = (r12) + (0xca00u);
    _cfg_wr8((r4 + r12), r5);
    r12 = (r12) + (0xc800u);
    r12 = (r12) + (0x1ecu);
    r8 = (r8) + (0x1fcu);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r9 = (r9) + (0x2u);
    r10 = (r10) + (0x3u);
    _cfg_wr32(r8, r1);
    _cfg_wr8(r9, r2);
    _cfg_wr8(r10, r3);
    r1 = _cfg_rd8((r7 + 0xfcu));
    r6 = (r6) + (0xd400u);
    r6 = (r6) + (0x1fcu);
    r1 = (r1) + (0x1u);
    _cfg_wr8(r6, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 28u;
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

extern "C" u32 __h18_call_0028cde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028cde4"); // 0x0028cde4
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002623ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002623ec"); // 0x002623ec
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
// DECOMP_FUNC(0x0028d090, 324)
extern "C" u32 __h18_lift_0028d090(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d090");
extern "C" u32 __h18_lift_0028d090(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r4 = r0;
    r0 = 0x0u;
    _cfg_wr16((sp + 0x4u), r0);
    _cfg_wr16(sp, r0);
    r2 = sp;
    r1 = (sp) + (0x4u);
    r0 = r4;
    r0 = __h18_call_0028cde4(r0, r1, r2, r3);
    r0 = (r4) + (0x3000u);
    r0 = (r0) + (0x3a8u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    r6 = (r4) + (0x3000u);
    if (Z) { goto L_0028d164; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = 0x9107u;
    r0 = (r0) + (r5);
    r2 = (r4) + ((r5 << 2u));
    r3 = (r2) + (0x3000u);
    r1 = _cfg_rd8s((r0 + r1));
    r0 = _cfg_rd32((r6 + 0x5cu));
    r2 = _cfg_rd16s(sp);
    r3 = (r3) + (0x460u);
    r0 = (r0) - (0x1u);
    r0 = __h18_call_002623ec(r0, r1, r2, r3);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0028d180; }
    r0 = _cfg_rd16s(sp);
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028d144; }
    r2 = _cfg_rd32((r0 + 0x28u));
    r1 = 0x2u;
    r2 = (r2 << 23u);
    (void)_cfg_sub_f(r1, (r2 >> 28u), N, Z, C, V);
    if (!Z) { goto L_0028d144; }
    r1 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_0028d158; }
L_0028d144:;
    r0 = _cfg_rd16((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x8bu, N, Z, C, V);
    if (!Z) { r1 = (r0) - (0x100u); }
    if (!Z) { r1 = _cfg_sub_f(r1, 0x36u, N, Z, C, V); }
    if (!Z) { goto L_0028d180; }
L_0028d158:;
    sp = (sp) + (0x8u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0028d164:;
    r0 = _cfg_rd32((r6 + 0x5cu));
    r3 = (r4) + (0x3000u);
    r2 = _cfg_rd16s(sp);
    r0 = (r0) - (0x1u);
    r3 = (r3) + (0x460u);
    r1 = (~(0x0u));
    r0 = __h18_call_002623ec(r0, r1, r2, r3);
L_0028d180:;
    r0 = _cfg_rd16s(sp);
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x38u));
    _cfg_logic_f((r0) & (0x600u), N, Z);
    if (Z) { goto L_0028d1c0; }
    r0 = _cfg_rd32((r6 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (C) { goto L_0028d1c0; }
    r1 = 0x3504u;
    r1 = _cfg_rd32((r1 + r4));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0028d1c0; }
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x460u);
    _cfg_wr32(r0, r1);
L_0028d1c0:;
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x0028dce4, 360)
extern "C" u32 __h18_lift_0028dce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028dce4");
extern "C" u32 __h18_lift_0028dce4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, r12);
    _cfg_wr32(sp + 36u, lr);
    r5 = r1;
    r6 = r0;
    r0 = (r0) + ((r5 << 1u));
    r4 = (r0) + (0x3800u);
    r9 = (~(0x0u));
    _cfg_wr16((r4 + 0xe0u), r9);
    _cfg_wr16((r4 + 0xeau), r9);
    r7 = r2; _cfg_logic_f(r7, N, Z);
    _cfg_wr16((r4 + 0xd6u), r9);
    if (!Z) { _cfg_wr16((r4 + 0xf4u), r9); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r11 = 0x0u;
    r10 = 0x1u;
    if (Z) { goto L_0028dda0; }
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (Z) { goto L_0028dde4; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r8 = r0;
    r0 = (r6) + ((r5 << 2u));
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0xcu);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0028dd9c; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028dd60; }
    r0 = (r8) + (r5);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x7u));
    _cfg_wr16((r4 + 0xf4u), r0);
L_0028dd60:;
    r1 = _cfg_rd16s((r4 + 0xf4u));
    r0 = (r6) + (r5);
    r6 = (r0) + (0x3800u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r6 = (r6) + (0xd1u);
    if (N != V) { goto L_0028de24; }
    r0 = r1;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (Z) { goto L_0028de04; }
    r0 = (r8) + (r5);
    r0 = (r0) + (0x9000u);
    _cfg_wr8((r0 + 0x107u), r9);
    _cfg_wr8(r6, r10);
L_0028dd9c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_0028dda0:;
    /* nop */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r3 = _cfg_rd16((r0 + 0x2au));
    r1 = (r6) + (0x3800u);
    r2 = (r6) + (0x3800u);
    _cfg_wr16((r1 + 0xd6u), r3);
    r3 = _cfg_rd16((r0 + 0x2cu));
    r2 = (r2) + (0xd1u);
    _cfg_wr16((r1 + 0xe0u), r3);
    r3 = _cfg_rd8((r0 + 0x76u));
    _cfg_wr16((r1 + 0xeau), r3);
    _cfg_wr16((r1 + 0xf4u), r9);
    r0 = _cfg_rd16((r0 + 0x72u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { _cfg_wr8(r2, r10); }
    if (Z) { _cfg_wr8(r2, r11); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_0028dde4:;
    /* nop */
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2au));
    r0 = (r6) + (0x3800u);
    r0 = (r0) + (0x8u);
    _cfg_wr16((r0 + 0xd6u), r1);
    _cfg_wr16((r0 + 0xf4u), r9);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_0028de04:;
    r1 = _cfg_rd16((r0 + 0x2au));
    _cfg_wr16((r4 + 0xd6u), r1);
    r1 = _cfg_rd16((r0 + 0x2cu));
    _cfg_wr16((r4 + 0xe0u), r1);
    r0 = _cfg_rd8((r0 + 0x48u));
    _cfg_wr16((r4 + 0xeau), r0);
    _cfg_wr8(r6, r11);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
L_0028de24:;
    r1 = 0x37bcu;
    r1 = _cfg_rd8((r1 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028dd9c; }
    r0 = (r0) + (0x3800u);
    r0 = _cfg_rd8((r0 + 0xccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8(r6, r10); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028de4c, 56)
extern "C" u32 __h18_lift_0028de4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028de4c");
extern "C" u32 __h18_lift_0028de4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44a0u;
    r1 = _cfg_rd32((r1 + r0));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_0028de70; }
    _cfg_logic_f((r1) & (0x2000000u), N, Z);
    if (!Z) { goto L_0028de78; }
    r0 = _cfg_rd32((r0 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0028de78; }
L_0028de70:;
    r0 = 0x0u;
    return r0;
L_0028de78:;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028df0c, 48)
extern "C" u32 __h18_lift_0028df0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028df0c");
extern "C" u32 __h18_lift_0028df0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43e0b8u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028df28; }
    r2 = _cfg_rd8((r1 + 0x1u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8(r1, r0); }
    return r0;
L_0028df28:;
    r0 = 0x0u;
    _cfg_wr8(r1, r0);
    _cfg_wr8((r1 + 0x1u), r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028ec90, 632)
extern "C" u32 __h18_lift_0028ec90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028ec90");
extern "C" u32 __h18_lift_0028ec90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    sp = (sp) - (0xcu);
    r8 = r0;
    r4 = r6;
L_0028eca4:;
    r0 = (r4) & (0xffu);
    r1 = 0x1u;
    r0 = __h18_call_00292c04(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop */
    if (Z) { goto L_0028ed88; }
    r0 = _cfg_rd8((r5 + 0x1u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0028ed88; }
    r0 = _cfg_rd16((r5 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028ece4; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028ed88; }
L_0028ece4:;
    r0 = _cfg_rd16((r5 + 0x5eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028ed00; }
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028ed88; }
L_0028ed00:;
    r0 = _cfg_rd8((r5 + 0x5bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028ed24; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { goto L_0028ed88; }
L_0028ed24:;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0028ed64; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00293c2c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028ed88; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { goto L_0028ed88; }
L_0028ed64:;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (Z) { goto L_0028ed84; }
    r0 = __h18_call_0023de14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0028ed88; }
L_0028ed84:;
    r6 = (r6) + (0x1u);
L_0028ed88:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N != V) { goto L_0028eca4; }
    r11 = 0x1u;
    r3 = r6;
    r0 = (r8) + (0x3000u);
    r2 = r11;
    r1 = r3;
    r0 = (r0) + (0x88u);
    _cfg_wr32(sp, r11);
    _cfg_wr32((sp + 0x4u), r11);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r6 = 0x0u;
    r10 = (r8) + (0x3800u);
L_0028edc0:;
    r7 = 0x0u;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0028eec8; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) + (0x9100u);
    r0 = _cfg_rd8s((r0 + 0x8u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_0028eec8; }
L_0028edfc:;
    r0 = (r4) & (0xffu);
    r1 = 0x0u;
    r0 = __h18_call_00292c04(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop */
    if (Z) { goto L_0028eebc; }
    r0 = _cfg_rd8((r5 + 0x1u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0028eebc; }
    r0 = _cfg_rd16((r5 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028ee3c; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028eebc; }
L_0028ee3c:;
    r0 = _cfg_rd16((r5 + 0x5eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028ee58; }
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028eebc; }
L_0028ee58:;
    r0 = _cfg_rd8((r5 + 0x5bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028ee7c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { goto L_0028eebc; }
L_0028ee7c:;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_0028ee94; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0028eeb8; }
    goto L_0028eea4;
L_0028ee94:;
    r0 = _cfg_rd8((r10 + 0xd1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028eebc; }
    goto L_0028eeb8;
L_0028eea4:;
    r0 = r9;
    r0 = __h18_call_00292bb8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028eebc; }
L_0028eeb8:;
    r7 = (r7) + (0x1u);
L_0028eebc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N != V) { goto L_0028edfc; }
L_0028eec8:;
    r0 = (r6) + ((r6 << 3u));
    r0 = (r0) + ((r6 << 4u));
    r3 = r7;
    r0 = (r8) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0xecu);
    r2 = 0x1u;
    r1 = r3;
    _cfg_wr32(sp, r11);
    _cfg_wr32((sp + 0x4u), r11);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0028edc0; }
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

// ---------------------------------------------------------------------------
// 0x0028F15C -- release a script-VM actor from the battle actor tables.
//
// `id` indexes a four-byte flag record at [work_a + 0x200 + id*4], where
// work_a and work_b are two consecutive results of the work-block getter
// 0x002ADF14.  The early gate loads flag byte 0 and, when bit 0 is clear,
// returns 0 for every id below the literal limit 0x15E (the literal is the
// pool word at 0x0028F2E8).  It then reads the actor kind (0x00287AFC returns
// entity byte +6) and entity flag bit 0 (0x00299224 returns entity byte +7
// bit 0) twice; when the first flag read is clear, the kind is non-zero and
// the shared active-id halfword at work_b+0x840 is non-zero, it returns 0.
//
// Otherwise it rewrites the flag record (bit 1 set, bit 2 cleared, bit 6
// copied from flag byte 1, bit 7 cleared, byte 2 bits 0 and 2 cleared) and:
//   * second entity-flag read set, kind == 1: claims the first free 14-byte
//     slot of the four-entry table at work_b+0x842, stores the id in the
//     slot's leading halfword and zeroes the 12-byte payload (0x003EB280);
//   * second entity-flag read clear, kind != 0: stores the id as the active
//     id (work_b+0x840), zeroes the 14-byte tail record at work_b+0x87A
//     (three words, then a halfword at +0x0C) and clears command bits
//     0x500..0x51F of the work block, refetching the work block and calling
//     0x0023DF18(bit, 0) for every bit.
// Returns 1 once the gate has been passed.  `id` is the only argument and
// nothing is read from the stack.
// ---------------------------------------------------------------------------
extern "C" u8* EngineWorkBlock() __asm__("engine_func_002adf14");  // 0x002ADF14
extern "C" s32 ScriptVmActorKind(u32 id)
    __asm__("script_vm_func_00287afc");                            // 0x00287AFC
extern "C" u32 ScriptVmActorGate(u32 id)
    __asm__("script_vm_func_00299224");                            // 0x00299224
extern "C" void CampClearSlot(u8* payload)
    __asm__("camp_func_003eb280");                                 // 0x003EB280
extern "C" void ScriptVmCommand(u32 bit, u32 clear)
    __asm__("script_vm_func_0023df18");                            // 0x0023DF18

namespace {

constexpr u32 kActorRecordBase = 0x200;  // flag record: work_a + id*4 + 0x200
constexpr u32 kActorIdLimit = 0x15e;     // pool literal at 0x0028F2E8
constexpr u32 kActiveId = 0x840;         // halfword owner id
constexpr u32 kSlotTable = 0x842;        // four 14-byte slots
constexpr u32 kSlotStride = 14;
constexpr u32 kSlotCount = 4;
constexpr u32 kSlotPayload = 2;          // 12-byte payload after the halfword
constexpr u32 kTailRecord = 0x87a;       // three words at +0x87A..+0x885
constexpr u32 kTailField = 0x886;        // trailing halfword
constexpr u32 kCommandFirstBit = 0x500;  // bit indices 0x500..0x51F
constexpr u32 kCommandBitCount = 0x20;

inline u16 LoadHalf(const u8* base, u32 offset) {
    u16 value;
    __builtin_memcpy(&value, base + offset, sizeof(value));
    return value;
}

inline void StoreHalf(u8* base, u32 offset, u16 value) {
    __builtin_memcpy(base + offset, &value, sizeof(value));
}

inline void StoreWord(u8* base, u32 offset, u32 value) {
    __builtin_memcpy(base + offset, &value, sizeof(value));
}

}  // namespace

// DECOMP_FUNC(0x0028f15c, 400)
extern "C" s32 script_vm_func_0028f15c(u32 id) {
    u8* const actor_work = EngineWorkBlock();
    u8* const flags = actor_work + kActorRecordBase + id * 4u;
    u8* const work = EngineWorkBlock();

    if ((flags[0] & 1u) == 0 && id < kActorIdLimit) {
        return 0;
    }

    const s32 kind = ScriptVmActorKind(id);
    const u32 gate = ScriptVmActorGate(id);
    if (gate == 0 && kind != 0 && LoadHalf(work, kActiveId) != 0) {
        return 0;
    }

    const u8 follow = flags[1];
    u8 value = static_cast<u8>((flags[0] & ~4u) | 2u);
    flags[0] = value;
    value = static_cast<u8>(follow != 0 ? (value | 0x40u) : (value & ~0x40u));
    flags[0] = value;
    flags[0] = static_cast<u8>(flags[0] & ~0x80u);
    flags[2] = static_cast<u8>(flags[2] & ~5u);

    if (ScriptVmActorGate(id) != 0) {
        if (kind != 1) {
            return 1;
        }
        for (u32 index = 0; index < kSlotCount; ++index) {
            u8* const slot = work + kSlotTable + index * kSlotStride;
            if (LoadHalf(slot, 0) == 0) {
                StoreHalf(slot, 0, static_cast<u16>(id));
                CampClearSlot(slot + kSlotPayload);
                return 1;
            }
        }
        return 1;
    }

    if (kind == 0) {
        return 1;
    }

    StoreHalf(work, kActiveId, static_cast<u16>(id));
    StoreWord(work, kTailRecord + 0, 0);
    StoreWord(work, kTailRecord + 4, 0);
    StoreWord(work, kTailRecord + 8, 0);
    StoreHalf(work, kTailField, 0);

    for (u32 bit = kCommandFirstBit;
         bit < kCommandFirstBit + kCommandBitCount; ++bit) {
        u8* const block = EngineWorkBlock();
        ScriptVmCommand(bit, 0);
        block[bit >> 3] =
            static_cast<u8>(block[bit >> 3] & ~(1u << (bit & 7u)));
    }
    return 1;
}

// DECOMP_FUNC(0x0028f2ec, 372)
extern "C" u32 __h18_lift_0028f2ec(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("camp_func_0028f2ec");
extern "C" u32 __h18_lift_0028f2ec(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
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
    sp = (sp) - (0xcu);
    r4 = r0;
    r5 = r0;
    r7 = r2;
    r8 = r3;
    r10 = 0x17u;
    r6 = _cfg_rd32((sp + 0x40u));
    r11 = 0x266u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028f36c; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r4 = 0x0u; }
    if (N != V) { goto L_0028f36c; }
    r0 = ((r5) & 0xFFFFu);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_0028f424; }
    r0 = ((r5) & 0xFFFFu);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0028f35c; }
    r4 = _cfg_rd16s((r0 + 0x88u));
    r10 = 0x23u;
    (void)_cfg_sub_f(r4, 0x81u, N, Z, C, V);
    if (N == V) { goto L_0028f424; }
    goto L_0028f36c;
L_0028f35c:;
    r0 = _cfg_rd16((r4 + 0x90u));
    r4 = (r0) + (0x1u);
    (void)_cfg_sub_f(r4, r11, N, Z, C, V);
    if (N == V) { goto L_0028f424; }
L_0028f36c:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = r5;
    r9 = 0x17u;
    if (Z) { goto L_0028f3d4; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x0u; }
    if (N != V) { goto L_0028f3d4; }
    r0 = ((r5) & 0xFFFFu);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { goto L_0028f424; }
    r0 = ((r5) & 0xFFFFu);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0028f3c4; }
    r1 = _cfg_rd16s((r0 + 0x88u));
    r9 = 0x23u;
    (void)_cfg_sub_f(r1, 0x81u, N, Z, C, V);
    if (N == V) { goto L_0028f424; }
    goto L_0028f3d4;
L_0028f3c4:;
    r0 = _cfg_rd16((r6 + 0x90u));
    r1 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r11, N, Z, C, V);
    if (N == V) { goto L_0028f424; }
L_0028f3d4:;
    r0 = r9;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0028f424; }
    r6 = 0x433158u;
    r2 = r4;
    r1 = r10;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002487e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0028f42c; }
    r0 = _cfg_rd32((sp + 0x10u));
    r3 = r4;
    r2 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r8);
    }
    r1 = r5;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_003890c4(r0, r1, r2, r3);
L_0028f424:;
    sp = (sp) + (0x1cu);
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
L_0028f42c:;
    r1 = (r4) + ((r4 << 1u));
    r1 = ((r4 << 7u)) - (r1);
    r0 = 0x1u;
    r2 = (r0) + ((r1 << 3u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = _cfg_rd32((sp + 0x10u));
    r1 = r10;
    r0 = 0x2u;
    r0 = __h18_call_002aec80(r0, r1, r2, r3);
    sp = (sp) + (0x1cu);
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

// DECOMP_FUNC(0x0028f460, 328)
extern "C" u32 __h18_lift_0028f460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028f460");
extern "C" u32 __h18_lift_0028f460(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_0028f540; }
    r0 = r5;
    r0 = __h18_call_00240b9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028f540; }
    r4 = (r4) + (0x100u);
    r0 = _cfg_rd16((r4 + 0xaau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028f4a0; }
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028f598; }
L_0028f4a0:;
    r0 = _cfg_rd16((r4 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028f4bc; }
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0028f598; }
L_0028f4bc:;
    r0 = 0x15eu;
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (C) { goto L_0028f558; }
    r1 = _cfg_rd16((r4 + 0xaeu));
    r0 = (r0) + (0xc5u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028f4ec; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0028f52c; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0028f558; }
    goto L_0028f544;
L_0028f4ec:;
    /* nop */
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0028f598; }
    r0 = 0x224u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0028f598; }
    r0 = 0x295u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0028f598; }
    goto L_0028f558;
L_0028f52c:;
    /* nop */
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0028f558; }
L_0028f540:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0028f544:;
    r0 = 0x224u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028f540; }
L_0028f558:;
    r0 = _cfg_rd16((r4 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028f590; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028f590; }
    r0 = _cfg_rd16((r4 + 0xb2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028f598; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028f598; }
L_0028f590:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0028f598:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028f5a8, 432)
extern "C" u32 __h18_lift_0028f5a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028f5a8");
extern "C" u32 __h18_lift_0028f5a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00240b9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028f6dc; }
    r0 = r5;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r4 = (r0) + (0x100u);
    r6 = r0;
    r0 = _cfg_rd16((r4 + 0xaau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028f5e4; }
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0028f740; }
L_0028f5e4:;
    r0 = _cfg_rd16((r4 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028f600; }
    r0 = __h18_call_002990bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0028f740; }
L_0028f600:;
    r0 = r5;
    r0 = __h18_call_00240e04(r0, r1, r2, r3);
    r0 = _cfg_rd8(r0);
    r0 = (r0) & (0x8u);
    r0 = (((r0 >> 3u)) >= 32u ? 0u : ((r0) >> (((r0 >> 3u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0028f624; }
    r0 = _cfg_rd8((r6 + 0x7u));
    r0 = (r0) & (0x2u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0028f6dc; }
L_0028f624:;
    r0 = 0x15eu;
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!C || Z) { r0 = r5; }
    if (C && !Z) { goto L_0028f664; }
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028f6f4; }
    r0 = _cfg_rd8((r0 + 0x6u));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { goto L_0028f6f4; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (!Z) { goto L_0028f6f4; }
    goto L_0028f740;
L_0028f664:;
    r1 = _cfg_rd16((r4 + 0xaeu));
    r0 = 0x223u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028f688; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0028f6c8; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0028f6f4; }
    goto L_0028f6e0;
L_0028f688:;
    /* nop */
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0028f740; }
    r0 = 0x224u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0028f740; }
    r0 = 0x295u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0028f740; }
    goto L_0028f6f4;
L_0028f6c8:;
    /* nop */
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0028f6f4; }
L_0028f6dc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0028f6e0:;
    r0 = 0x224u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028f6dc; }
L_0028f6f4:;
    r0 = _cfg_rd16((r4 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028f72c; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028f72c; }
    r0 = _cfg_rd16((r4 + 0xb2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028f740; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0028f740; }
L_0028f72c:;
    r0 = 0x560u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_0028f6dc; }
L_0028f740:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029025c, 280)
extern "C" u32 __h18_lift_0029025c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029025c");
extern "C" u32 __h18_lift_0029025c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0; _cfg_logic_f(r7, N, Z);
    r0 = 0x43dd50u;
    r4 = _cfg_rd32(r0);
    if (Z) { goto L_0029036c; }
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x5d0u), r0);
    r0 = _cfg_rd8((r4 + 0x5c4u));
    r5 = (r4) + (0x5d0u);
    r6 = (r4) + (0x500u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002902d8; }
    r0 = r7;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x7u));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_002902ac; }
    r0 = _cfg_rd32((r4 + 0x5d0u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
L_002902ac:;
    r0 = r7;
    r0 = __h18_call_00241d70(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z || (N != V)) { goto L_002902cc; }
    r0 = _cfg_rd32((r4 + 0x5d0u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
L_002902cc:;
    r0 = _cfg_rd8((r6 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00290358; }
L_002902d8:;
    r6 = 0x0u;
    r0 = r7;
    r0 = __h18_call_00299084(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00290304; }
    r0 = r7;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r6 = 0x1u; }
L_00290304:;
    r0 = r7;
    r0 = __h18_call_00299064(r0, r1, r2, r3);
    r0 = (r0) | (r6); _cfg_logic_f(r0, N, Z);
    /* nop */
    if (Z) { goto L_00290358; }
    r0 = r7;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x7u));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_00290338; }
    r0 = _cfg_rd32((r4 + 0x5d0u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
L_00290338:;
    r0 = r7;
    r0 = __h18_call_00241d70(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z || (N != V)) { goto L_00290358; }
    r0 = _cfg_rd32((r4 + 0x5d0u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
L_00290358:;
    r0 = _cfg_rd32((r4 + 0x5c8u));
    r1 = _cfg_rd32((r4 + 0x5d0u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { _cfg_wr32((r4 + 0x5c8u), r0); }
L_0029036c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00290410, 192)
extern "C" u32 __h18_lift_00290410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290410");
extern "C" u32 __h18_lift_00290410(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r4 = (r0) + ((r5 << 2u));
    r0 = _cfg_rd8((r4 + 0x200u));
    r4 = (r4 + 0x200u);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_002904c8; }
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r0 = (r0) + (0x800u);
    r0 = _cfg_rd16((r0 + 0x40u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_002904ac; }
    r0 = _cfg_rd8(r4);
    r0 = (r0) & ~(0x46u);
    _cfg_wr8(r4, r0);
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r0 = (r0) + (0x800u);
    r1 = 0x0u;
    r4 = 0x500u;
    r7 = 0x1u;
    _cfg_wr16((r0 + 0x40u), r1);
L_00290468:;
    r6 = 0x0u;
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r5 = r0;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_0023df18(r0, r1, r2, r3);
    r1 = (r4) & (0x7u);
    r0 = (((r4 >> 3u)) >= 32u ? 0u : ((r0) >> (((r4 >> 3u)) & 31u)));
    r1 = (~(((r1 >= 32u) ? 0u : (r7 << (r1 & 31u)))));
    r2 = _cfg_rd8((r5 + r0));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x520u, N, Z, C, V);
    r1 = (r1) & (r2);
    _cfg_wr8((r5 + r0), r1);
    if (!C) { goto L_00290468; }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002904ac:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002904c8; }
    r0 = _cfg_rd8(r4);
    r0 = (r0) & ~(0x6u);
    _cfg_wr8(r4, r0);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002904c8:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00291018, 260)
extern "C" u32 __h18_lift_00291018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291018");
extern "C" u32 __h18_lift_00291018(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = r1;
    if (Z) { goto L_00291104; }
    r3 = _cfg_rd32((r0 + 0x10u));
    r1 = 0x0u;
    r2 = (r0) + (0x20u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00291104; }
L_0029103c:;
    r7 = (r2) + ((r1 << 4u));
    r12 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029105c; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0029103c; }
    goto L_00291104;
L_0029105c:;
    r1 = (r2) + ((r1 << 4u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r5 = _cfg_add_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_00291104; }
    r0 = _cfg_rd32((r7 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r6 = 0x0u; }
    if (Z || (N != V)) { goto L_002910b0; }
    r6 = (r0) & (0x1u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_002910b0; }
L_0029108c:;
    r0 = (r5) + ((r4 << 5u));
    r1 = r8;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029110c; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0029108c; }
L_002910b0:;
    r0 = _cfg_rd32((r7 + 0x8u));
    r4 = r6;
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_00291104; }
L_002910c0:;
    r0 = (r5) + ((r4 << 5u));
    r6 = r0;
    r1 = r8;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029110c; }
    r0 = (r6) + (0x20u);
    r1 = r8;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00291114; }
    r0 = _cfg_rd32((r7 + 0x8u));
    r4 = (r4) + (0x2u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002910c0; }
L_00291104:;
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0029110c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00291114:;
    r0 = (r4) + (0x1u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00291484, 84)
extern "C" u32 __h18_lift_00291484(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00291484");
extern "C" u32 __h18_lift_00291484(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r5 = r2;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r4;
    s[1] = r5;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002914c0; }
    s[2] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002914c0:;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32((-_cfg_f32(s[2])));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    if (Z) { r0 = (r0) & (r0); }
    return r0;
}

// DECOMP_FUNC(0x002920e4, 284)
extern "C" u32 __h18_lift_002920e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002920e4");
extern "C" u32 __h18_lift_002920e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r6 = (~(0x0u));
    r8 = 0x0u;
    r11 = r0;
    r5 = r6;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[0]); _cfg_wr32(sp + 4u, s[1]);
    _cfg_wr32(sp + 8u, s[2]); _cfg_wr32(sp + 12u, s[3]);
    r7 = r6;
    r0 = 0x1u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002921f4; }
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002921f4; }
    r9 = (r11) + (0xff000000u);
    r10 = (r11) + (0xff000000u);
    r4 = 0x0u;
    r9 = (r9) - (0x6cu);
    r10 = (r10) - (0x16cu);
L_00292130:;
    r0 = r4;
    r0 = __h18_call_00266e10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0029219c; }
    r6 = r4;
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_002cc110(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0xffu, N, Z, C, V);
    /* nop */
    if (C && !Z) { goto L_00292178; }
    r1 = r6;
    r0 = r11;
    r0 = __h18_call_002ebc10(r0, r1, r2, r3);
    r6 = (r6) + (0x18000u);
    r6 = (r6) + (0x6a0u);
    goto L_00292198;
L_00292178:;
    (void)_cfg_sub_f(r10, 0xfbu, N, Z, C, V);
    if (C && !Z) { goto L_00292198; }
    r1 = r6;
    r0 = r11;
    r0 = __h18_call_002cbfdc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002921a8;
L_00292198:;
    r8 = 0x1u;
L_0029219c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_00292130; }
L_002921a8:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_002921f4; }
L_002921b4:;
    r0 = r4;
    r0 = __h18_call_002ebbdc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002fc214(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (N != V) { r7 = r4; }
    if (N != V) { r5 = r0; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_002921b4; }
    (void)_cfg_add_f(r7, 0x1u, N, Z, C, V);
    if (Z) { goto L_002921f4; }
    r1 = r7;
    r0 = r11;
    r0 = __h18_call_002cbfdc(r0, r1, r2, r3);
L_002921f4:;
    sp = (sp) + (0x14u);
    r0 = r6;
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

// DECOMP_FUNC(0x00292200, 256)
extern "C" u32 __h18_lift_00292200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00292200");
extern "C" u32 __h18_lift_00292200(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r1);
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0029222c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
L_00292228:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0029222c:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (~(0x0u)); }
    if (N != V) { goto L_00292228; }
    r0 = r2;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r0 + 0xeu));
    r1 = _cfg_rd16s((r6 + 0xeu));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00292228; }
    r1 = r4;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    r2 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r1;
    r2 = _cfg_rd32(r2);
    r1 = _cfg_rd32(r1);
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00292298; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
L_00292294:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00292298:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (~(0x0u)); }
    if (N != V) { goto L_00292294; }
    r0 = r2;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd8((r0 + 0x48u));
    r1 = _cfg_rd8((r5 + 0x48u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00292294; }
    r0 = _cfg_rd16((r5 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r4 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r6 + 0x2u));
    r0 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00292294; }
    r0 = _cfg_rd16((r5 + 0x46u));
    r1 = _cfg_rd16((r4 + 0x46u));
    r0 = (r0) - (r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
// DECOMP_FUNC(0x00292ae8, 208)
extern "C" u32 __h18_lift_00292ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00292ae8");
extern "C" u32 __h18_lift_00292ae8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x0u;
    r0 = 0x15u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00292b54; }
    r0 = (r2) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_00292b54; }
L_00292b28:;
    r3 = (r1) + ((r1 << 3u));
    r3 = (r3) + ((r1 << 4u));
    r3 = _cfg_rd8((r4 + (r3 << 2u)));
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (!Z) { goto L_00292b48; }
    r0 = (r1) + ((r1 << 3u));
    r0 = (r0) + ((r1 << 4u));
    goto L_00292b78;
L_00292b48:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00292b28; }
L_00292b54:;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (C) { goto L_00292bb0; }
L_00292b5c:;
    r1 = (r0) + ((r0 << 3u));
    r1 = (r1) + ((r0 << 4u));
    r3 = _cfg_rd8((r4 + (r1 << 2u)));
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (!Z) { goto L_00292b80; }
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
L_00292b78:;
    r0 = (r4) + ((r0 << 2u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00292b80:;
    r1 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd8((r1 + 0x64u));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_00292ba4; }
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x64u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00292ba4:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C && !Z) { goto L_00292b5c; }
L_00292bb0:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x002935ec, 472)
extern "C" u32 __h18_lift_002935ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002935ec");
extern "C" u32 __h18_lift_002935ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = 0x43dcf0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = _cfg_rd32(r1);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x1cu)); }
    if (!Z) { _cfg_wr32((r4 + 0x24u), r1); }
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x1cu), r0);
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    _cfg_wr32((r4 + 0x18u), r1);
    if (!Z) { goto L_00293624; }
    r0 = 0x0u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
L_00293624:;
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (!Z) { goto L_002936b0; }
L_00293630:;
    r6 = (r4) + ((r5 << 2u));
    r2 = 0x0u;
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r1 = r2;
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x25u), r1);
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x27u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00293630; }
    r5 = 0x0u;
L_0029366c:;
    r2 = 0x0u;
    r6 = (r4) + ((r5 << 2u));
    r1 = r2;
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x25u), r1);
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x27u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0029366c; }
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_00298fc4(r0, r1, r2, r3);
L_002936b0:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (!Z) { goto L_002937bc; }
L_002936c0:;
    r6 = (r4) + ((r5 << 2u));
    r2 = 0x0u;
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r1 = r2;
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x25u), r1);
    r0 = _cfg_rd32((r6 + 0x6c8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x27u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002936c0; }
    r5 = 0x0u;
L_002936fc:;
    r2 = 0x0u;
    r6 = (r4) + ((r5 << 2u));
    r1 = r2;
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r0 = __h18_call_00292e88(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x25u), r1);
    r0 = _cfg_rd32((r6 + 0x6d8u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x27u), r1);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_002936fc; }
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_00298fc4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x678u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00293758; }
    r0 = _cfg_rd32((r4 + 0x6c8u));
    r1 = 0xffu;
    r0 = __h18_call_00292e70(r0, r1, r2, r3);
L_00293758:;
    r5 = 0x0u;
L_0029375c:;
    r0 = (r4) + (r5);
    r0 = _cfg_rd8((r0 + 0x679u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029377c; }
    r0 = (r4) + ((r5 << 2u));
    r1 = 0xffu;
    r0 = _cfg_rd32((r0 + 0x6ccu));
    r0 = __h18_call_00292e70(r0, r1, r2, r3);
L_0029377c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0029375c; }
    r5 = 0x0u;
L_0029378c:;
    r0 = (r4) + ((r5 << 3u));
    r0 = (r0) + (0x700u);
    r0 = _cfg_rd16((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002937b0; }
    r0 = (r4) + ((r5 << 2u));
    r1 = 0xffu;
    r0 = _cfg_rd32((r0 + 0x6d8u));
    r0 = __h18_call_00292e70(r0, r1, r2, r3);
L_002937b0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0029378c; }
L_002937bc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00294568, 336)
extern "C" u32 __h18_lift_00294568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00294568");
extern "C" u32 __h18_lift_00294568(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = r0;
    r7 = 0x44e158u;
    r6 = 0x17u;
    if (Z) { goto L_002945fc; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { r4 = 0x0u; }
    if (N != V) { goto L_002945fc; }
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_00294644; }
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_002945e8; }
    r4 = _cfg_rd16s((r0 + 0x88u));
    r5 = 0x23u;
    (void)_cfg_sub_f(r4, 0x81u, N, Z, C, V);
    if (N == V) { goto L_00294644; }
    r0 = _cfg_rd32((r7 + 0x8u));
    r0 = _cfg_rd8s((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00294634; }
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00294634; }
    goto L_00294628;
L_002945e8:;
    r1 = _cfg_rd16((r5 + 0x90u));
    r0 = 0x266u;
    r4 = (r1) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (N == V) { goto L_00294644; }
L_002945fc:;
    r0 = _cfg_rd32((r7 + 0x4u));
    r0 = _cfg_rd8s((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00294698; }
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00294698; }
    goto L_00294648;
L_00294628:;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002a6214(r0, r1, r2, r3);
L_00294634:;
    r0 = _cfg_rd32((r7 + 0x8u));
    r1 = _cfg_rd8((r0 + r4));
    r1 = (r1) + (0x1u);
    _cfg_wr8((r0 + r4), r1);
L_00294644:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00294648:;
    r5 = 0x433158u;
    r3 = 0x1u;
    r2 = r4;
    r1 = r6;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002aec20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0029468c; }
    r0 = _cfg_rd32(r5);
    r3 = 0x10000u;
    r2 = r4;
    r1 = r6;
    r0 = __h18_call_002a6228(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00294698;
L_0029468c:;
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_002a6214(r0, r1, r2, r3);
L_00294698:;
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = _cfg_rd8((r0 + r4));
    r1 = (r1) + (0x1u);
    _cfg_wr8((r0 + r4), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029538c, 300)
extern "C" u32 __h18_lift_0029538c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029538c");
extern "C" u32 __h18_lift_0029538c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x1u;
    r2 = _cfg_rd16s((r0 + 0x52u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002953bc; }
    r0 = 0x3c000u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r0);
    if (Z) { r0 = (r0) - (0x78000u); }
    if (Z) { _cfg_wr32((r4 + 0x10u), r0); }
    if (Z) { goto L_002953c8; }
L_002953bc:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = 0xbu;
    if (!Z) { goto L_002953cc; }
L_002953c8:;
    r0 = (~(0xau));
L_002953cc:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002953f8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002953e8; }
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!N) { goto L_002953f8; }
    goto L_002953f4;
L_002953e8:;
    r0 = (r0) + (r2);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002953f8; }
L_002953f4:;
    r0 = 0x0u;
L_002953f8:;
    r3 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    r0 = (r3) - ((r0 << 12u));
    _cfg_wr32((r4 + 0x10u), r0);
    r7 = 0x1u;
    r0 = _cfg_asr32(r0, 12u);
    if (Z) { goto L_00295424; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0029542c; }
    goto L_00295438;
L_00295424:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00295438; }
L_0029542c:;
    _cfg_wr32((r4 + 0x10u), r6);
    _cfg_wr8((r4 + 0x86u), r7);
    goto L_00295440;
L_00295438:;
    r5 = 0x0u;
    _cfg_wr8((r4 + 0x8au), r6);
L_00295440:;
    r0 = (r2) + (0x1u);
    _cfg_wr16((r4 + 0x52u), r0);
    r0 = r4;
    r0 = __h18_call_002b1fc0(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002b1dfc(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002b1c8c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x86u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x87u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00295498; }
    r0 = _cfg_rd8((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x89u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = r4; }
    if (!Z) { _cfg_wr8((r4 + 0x8au), r7); }
    if (!Z) { goto L_002954a0; }
L_00295498:;
    r0 = r4;
    _cfg_wr8((r4 + 0x8au), r6);
L_002954a0:;
    _cfg_wr8((r4 + 0x85u), r7);
    r0 = _cfg_rd8((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00295798, 264)
extern "C" u32 __h18_lift_00295798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295798");
extern "C" u32 __h18_lift_00295798(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r5 = r1;
    r0 = 0x434210u;
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00295830; }
    r0 = r6;
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0xa2u));
    _cfg_wr32((r4 + 0x2f0u), r0);
    r0 = r6;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r2 = _cfg_rd16((r0 + 0x90u));
    r7 = 0x433158u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x2f8u), r2);
    _cfg_wr32((r4 + 0x308u), r6);
    r0 = _cfg_rd32(r7);
    r8 = 0x0u;
    r3 = 0x1u;
    r1 = 0x18u;
    if (Z) { goto L_00295834; }
    r0 = __h18_call_002aec20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00295818; }
    r2 = _cfg_rd32((r4 + 0x2f8u));
    r0 = _cfg_rd32(r7);
    r3 = 0x10000u;
    r1 = 0x18u;
    r0 = __h18_call_002a6228(r0, r1, r2, r3);
    goto L_00295824;
L_00295818:;
    r1 = _cfg_rd32((r4 + 0x2f8u));
    r0 = 0x18u;
    r0 = __h18_call_002a6214(r0, r1, r2, r3);
L_00295824:;
    r4 = (r4) + (0x2e8u);
    r0 = 0x1u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
L_00295830:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00295834:;
    /* nop */
    r0 = __h18_call_002aec20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00295868; }
    r2 = _cfg_rd32((r4 + 0x2f8u));
    r0 = _cfg_rd32(r7);
    r3 = 0x10000u;
    r1 = 0x18u;
    r0 = __h18_call_002aeb78(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00295874;
L_00295868:;
    r1 = _cfg_rd32((r4 + 0x2f8u));
    r0 = 0x18u;
    r0 = __h18_call_002c5ab8(r0, r1, r2, r3);
L_00295874:;
    r0 = r4;
    r0 = __h18_call_0032c630(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = __h18_call_00199700(r0, r1, r2, r3);
    r4 = (r4) + (0x2e8u);
    r0 = 0x2u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00295b9c, 288)
extern "C" u32 __h18_lift_00295b9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295b9c");
extern "C" u32 __h18_lift_00295b9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = r0;
    r7 = 0x44e158u;
    r8 = 0x0u;
    r6 = 0x17u;
    if (Z) { goto L_00295c50; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { r4 = 0x0u; }
    if (N != V) { goto L_00295c50; }
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_00295cac; }
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_00295c3c; }
    r4 = _cfg_rd16s((r0 + 0x88u));
    r5 = 0x23u;
    (void)_cfg_sub_f(r4, 0x81u, N, Z, C, V);
    if (N == V) { goto L_00295cac; }
    r1 = _cfg_rd32((r7 + 0x8u));
    r0 = _cfg_rd8((r1 + r4));
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r1 + r4), r0);
    if (!Z && (N == V)) { goto L_00295cac; }
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00295c34; }
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
L_00295c34:;
    r0 = _cfg_rd32((r7 + 0x8u));
    goto L_00295ca8;
L_00295c3c:;
    r1 = _cfg_rd16((r5 + 0x90u));
    r0 = 0x266u;
    r4 = (r1) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (N == V) { goto L_00295cac; }
L_00295c50:;
    r1 = _cfg_rd32((r7 + 0x4u));
    r0 = _cfg_rd8((r1 + r4));
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r1 + r4), r0);
    if (!Z && (N == V)) { goto L_00295cac; }
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00295ca4; }
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r0 = 0x433158u;
    r2 = r4;
    r1 = r6;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002a6410(r0, r1, r2, r3);
L_00295ca4:;
    r0 = _cfg_rd32((r7 + 0x4u));
L_00295ca8:;
    _cfg_wr8((r0 + r4), r8);
L_00295cac:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00296528, 360)
extern "C" u32 __h18_lift_00296528(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00296528");
extern "C" u32 __h18_lift_00296528(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = _cfg_rd16s((r0 + 0x52u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00296578; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = 0x140000u;
    if (Z) { r6 = (r4) + (0xcu); }
    if (!Z) { _cfg_wr32((r4 + 0x10u), r0); }
    if (!Z) { _cfg_wr32((r4 + 0xcu), r5); }
    if (Z) { { u32 _b = r6; _cfg_wr32(_b + 0u, r0); _cfg_wr32(_b + 4u, r5); } }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00296578; }
    r0 = (r4) + (0xcu);
    r6 = (r4) + (0xcu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r0 = (0x0u) - (r0);
    r12 = (0x0u) - (r12);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
L_00296578:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = 0x4bu;
    if (Z || (N != V)) { goto L_00296598; }
    r0 = (0x0u) - (r3);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r0) + (0x4bu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
L_00296598:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (0x0u) - (r0); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r6 = 0x1u;
    if (Z) { goto L_002965d8; }
    r2 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r2) - ((r0 << 12u));
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_asr32(r0, (_cfg_asr32(r0, 12u)) >= 32u ? 31u : (_cfg_asr32(r0, 12u)));
    if (Z) { goto L_002965fc; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { _cfg_wr32((r4 + 0x10u), r5); }
    if (N == V) { _cfg_wr8((r4 + 0x86u), r6); }
    if (N == V) { goto L_00296624; }
    goto L_00296620;
L_002965d8:;
    r2 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r2) - ((r0 << 12u));
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_asr32(r0, (_cfg_asr32(r0, 12u)) >= 32u ? 31u : (_cfg_asr32(r0, 12u)));
    if (Z) { goto L_0029660c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00296614; }
    goto L_00296620;
L_002965fc:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { _cfg_wr32((r4 + 0x10u), r5); }
    if (Z || (N != V)) { goto L_00296618; }
    goto L_00296620;
L_0029660c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00296620; }
L_00296614:;
    _cfg_wr32((r4 + 0xcu), r5);
L_00296618:;
    _cfg_wr8((r4 + 0x86u), r6);
    goto L_00296624;
L_00296620:;
    _cfg_wr8((r4 + 0x8au), r5);
L_00296624:;
    r0 = (r3) + (0x1u);
    _cfg_wr16((r4 + 0x52u), r0);
    r0 = r4;
    r0 = __h18_call_002b1fc0(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = __h18_call_002b1dfc(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = __h18_call_002b1c8c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x86u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x87u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0029667c; }
    r0 = _cfg_rd8((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x89u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = r4; }
    if (!Z) { _cfg_wr8((r4 + 0x8au), r6); }
    if (!Z) { goto L_00296684; }
L_0029667c:;
    r0 = r4;
    _cfg_wr8((r4 + 0x8au), r5);
L_00296684:;
    _cfg_wr8((r4 + 0x85u), r6);
    r0 = _cfg_rd8s((r0 + 0x8au));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00296718, 768)
extern "C" u32 __h18_lift_00296718(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296718");
extern "C" u32 __h18_lift_00296718(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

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
    r7 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x4u);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x14u;
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r4 = (r7) + (0xd400u);
    r0 = _cfg_rd8((r0 + 0x76u));
    r1 = _cfg_rd16s((r4 + 0x9au));
    r0 = (r0) + (r1);
    r0 = __h18_call_002961cc(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0xfeu));
    r6 = r0;
    r9 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r8 + 0xcu)); }
    if (!Z) { r0 = _cfg_rd16(r0); }
    if (!Z) { goto L_002967c8; }
    r1 = (r7) + (0xd000u);
    r1 = (r1) + (0x3a0u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r2 = (r0 >> 12u);
    r0 = (r1 << 20u);
    r1 = (r1 >> 12u);
    r0 = (r0) | (r2);
    r0 = __h18_call_00282ea0(r0, r1, r2, r3);
    s[16] = r0;
    r0 = r6;
    r1 = r9;
    r0 = __h18_call_00282ea0(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32((r8 + 0xcu));
    r0 = _cfg_rd16s(r0);
    s[1] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[0]));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
L_002967c8:;
    _cfg_wr16((r4 + 0x68u), r0);
    r4 = 0x0u;
L_002967d0:;
    r6 = 0x9108u;
    r0 = (r5) + (r4);
    r6 = _cfg_rd8s((r0 + r6));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00296898; }
    r0 = r6;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00296898; }
    r2 = (r7) + ((r6 << 1u));
    r9 = (r2) + (0xd400u);
    r2 = 0xd531u;
    r1 = _cfg_rd8((r0 + 0x48u));
    r3 = _cfg_rd16s((r9 + 0x9cu));
    r10 = (r7) + (r6);
    r0 = _cfg_rd16((r0 + 0x46u));
    r2 = _cfg_rd8s((r2 + r10));
    r1 = (r1) + (r3);
    r0 = __h18_call_002960c8(r0, r1, r2, r3);
    r1 = 0xd4ffu;
    r11 = r0;
    r1 = _cfg_rd8((r1 + r10));
    r10 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r8 + 0xcu)); }
    if (!Z) { r0 = _cfg_rd16(r0); }
    if (!Z) { goto L_00296894; }
    r0 = (r7) + ((r6 << 3u));
    r0 = (r0) + (0xd000u);
    r1 = _cfg_rd32((r0 + 0x3a8u));
    r0 = _cfg_rd32((r0 + 0x3acu));
    r3 = (r1 >> 12u);
    r1 = (r0 >> 12u);
    r0 = (r3) | ((r0 << 20u));
    r0 = __h18_call_00282ea0(r0, r1, r2, r3);
    s[16] = r0;
    r0 = r11;
    r1 = r10;
    r0 = __h18_call_00282ea0(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32((r8 + 0xcu));
    r0 = _cfg_rd16s(r0);
    s[1] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[0]));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
L_00296894:;
    _cfg_wr16((r9 + 0x6au), r0);
L_00296898:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_002967d0; }
    r1 = 0x5fu;
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = 0x0u;
    r6 = (r5) + (0x9100u);
    _cfg_wr32(sp, r0);
L_002968bc:;
    r0 = _cfg_rd8s((r6 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002968dc; }
    r1 = (r5) + (r4);
    r1 = (r1) + (0x9000u);
    r1 = _cfg_rd8s((r1 + 0xf0u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002969f0; }
L_002968dc:;
    r0 = _cfg_rd8s((r6 + 0x9u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002968fc; }
    r1 = (r5) + (r4);
    r1 = (r1) + (0x9000u);
    r1 = _cfg_rd8s((r1 + 0xf0u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002969f0; }
L_002968fc:;
    r0 = _cfg_rd8s((r6 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0029691c; }
    r1 = (r5) + (r4);
    r1 = (r1) + (0x9000u);
    r1 = _cfg_rd8s((r1 + 0xf0u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002969f0; }
L_0029691c:;
    r8 = 0x90f0u;
    r0 = (r5) + (r4);
    r8 = _cfg_rd8s((r0 + r8));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002969f0; }
    r0 = r8;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002969f0; }
    r2 = (r7) + ((r8 << 1u));
    r9 = (r2) + (0xd400u);
    r2 = 0xd531u;
    r1 = _cfg_rd8((r0 + 0x48u));
    r3 = _cfg_rd16s((r9 + 0x9cu));
    r10 = (r7) + (r8);
    r0 = _cfg_rd16((r0 + 0x46u));
    r2 = _cfg_rd8s((r2 + r10));
    r1 = (r1) + (r3);
    r0 = __h18_call_002960c8(r0, r1, r2, r3);
    r1 = 0xd4ffu;
    r11 = r0;
    r1 = _cfg_rd8((r1 + r10));
    r10 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00296994; }
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd16(r0);
    goto L_002969ec;
L_00296994:;
    r0 = (r7) + ((r8 << 3u));
    r0 = (r0) + (0xd000u);
    r1 = _cfg_rd32((r0 + 0x3a8u));
    r0 = _cfg_rd32((r0 + 0x3acu));
    r3 = (r1 >> 12u);
    r1 = (r0 >> 12u);
    r0 = (r3) | ((r0 << 20u));
    r0 = __h18_call_00282ea0(r0, r1, r2, r3);
    s[16] = r0;
    r0 = r11;
    r1 = r10;
    r0 = __h18_call_00282ea0(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r0 + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[0]));
    r0 = _cfg_rd16s(r0);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
L_002969ec:;
    _cfg_wr16((r9 + 0x6au), r0);
L_002969f0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_002968bc; }
    sp = (sp) + (0x4u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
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

// DECOMP_FUNC(0x00296bd8, 228)
extern "C" u32 __h18_lift_00296bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296bd8");
extern "C" u32 __h18_lift_00296bd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x43dd50u;
    r7 = _cfg_rd32(r8);
    r5 = r7; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_00296cb4; }
    r6 = (r5) + (0x900u);
    r4 = 0x0u;
    r0 = _cfg_rd16((r6 + 0xf8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00296c18; }
L_00296c00:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16((r6 + 0xf8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00296c00; }
L_00296c18:;
    r0 = _cfg_rd32((r5 + 0x5b4u));
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x5b0u));
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x5acu));
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x5b8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00296c64; }
    r0 = _cfg_rd32((r5 + 0x5c0u));
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x5b8u));
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x5bcu));
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
L_00296c64:;
    r1 = 0x0u;
    r0 = 0x29u;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r0 = 0x29u;
    /* nop/hint */
    r0 = __h18_call_002aea7c(r0, r1, r2, r3);
    r0 = 0x34u;
    /* nop/hint */
    r0 = __h18_call_002a497c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_001ad8d4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r7;
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r8, r0);
L_00296cb4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00296cbc, 208)
extern "C" u32 __h18_lift_00296cbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296cbc");
extern "C" u32 __h18_lift_00296cbc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r8 = (r0) + (0x3400u);
    r8 = (r8) + (0x164u);
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00296d4c; }
    r7 = (r6) + (0x3400u);
    r7 = (r7) + (0x16cu);
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00296d4c; }
    r0 = 0x3570u;
    r0 = _cfg_rd32((r0 + r6));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00296d4c; }
    r0 = 0x14u;
    r0 = __h18_call_0023ebc8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00296d4c; }
    r0 = 0x25u;
    r0 = __h18_call_0023ebc8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (!Z) { r4 = r5; }
    if (Z) { goto L_00296d4c; }
L_00296d24:;
    r1 = r4;
    r0 = 0x28u;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x1u); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00296d24; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (N == V) { goto L_00296d54; }
L_00296d4c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00296d54:;
    r6 = (r6) + (0x3400u);
    r6 = (r6) + (0x168u);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00296d80; }
    r1 = _cfg_rd32(r7);
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(r6, r0);
    _cfg_wr32((r0 + 0x108u), r1);
L_00296d80:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// Direct calls made by 0x00298bdc.  The untyped declarations at the top of
// this translation unit cannot describe their arguments or return values.
extern "C" s32 QuestList_GetRowCount(void* cursor)
    __asm__("camp_func_0029f0f4");                                  // 0x0029F0F4
extern "C" s32 QuestList_GetSelectedRow(void* cursor)
    __asm__("camp_func_0029f248");                                  // 0x0029F248
extern "C" s32 QuestList_GetScrollOffset(void* cursor)
    __asm__("camp_func_0029f260");                                  // 0x0029F260
extern "C" void QuestList_ZeroBytes(void* dst, u32 count)
    __asm__("engine_func_002c4b30");                                // 0x002C4B30
extern "C" u8* QuestCategory_GetFallbackRecord()
    __asm__("script_vm_func_002b66ec");                             // 0x002B66EC
extern "C" u8* QuestCategory_GetRecord(s32 category)
    __asm__("camp_func_002a89e4");                                  // 0x002A89E4
extern "C" u32 QuestCategory_GetBitWord(s16 bit)
    __asm__("ui_func_002b0788");                                    // 0x002B0788
// Quotient in r0 and remainder in r1 (0x002C615C; see the helper record).
extern "C" u64 QuestList_DivMod(u32 numerator, u32 denominator)
    __asm__("ui_func_002c615c");                                    // 0x002C615C
extern "C" u32 QuestList_CommitValue(u32 value)
    __asm__("script_vm_func_0026dd68");                             // 0x0026DD68

namespace {

// `g_QuestManagerWork`, 0x0043DA90: pointer to the camp work block.
constexpr uintptr_t kQuestWorkGlobal = 0x0043DA90u;
constexpr u32 kQuestListCursorOffset = 0x1DCu;

// Visible-row table: a signed category word per row, eight bytes apart.
constexpr u32 kVisibleCategoryBase = 0xE40u;
constexpr u32 kVisibleRowStride = 8u;

// Per-category words, four bytes apart.
constexpr u32 kFrameCounterBase = 0x2494u;
constexpr u32 kRollingIndexBase = 0x24F8u;
constexpr u32 kSelectedValueBase = 0x255Cu;
constexpr u32 kCategoryStride = 4u;

constexpr u32 kRecordMaskOffset = 0x44u;    // category record, u16
constexpr u32 kFallbackMaskOffset = 0x72u;  // 0x002B66EC record, u16
constexpr s32 kFrameWrapLimit = 0x18;       // signed 32-bit limit
constexpr s32 kFirstMaskBit = 1;            // tst mask, 1 << bit
constexpr s32 kMaskBitEnd = 0xBu;           // bit < 11

// Four bytes of leading marker space, then one word per category.
constexpr u32 kMarkerFirstWord = 4u;
constexpr u32 kMarkerWordCount = 25u;       // 0x64 bytes, as the original
constexpr u32 kMarkerBytes = kMarkerWordCount * 4u;

inline u32 QuestLoadWord(const void* address) {
    u32 value;
    __builtin_memcpy(&value, address, sizeof(value));
    return value;
}

inline u16 QuestLoadHalfword(const void* address) {
    u16 value;
    __builtin_memcpy(&value, address, sizeof(value));
    return value;
}

inline void QuestStoreWord(void* address, u32 value) {
    __builtin_memcpy(address, &value, sizeof(value));
}

// The original adds the 32-bit offset to the base register directly, so the
// arithmetic is modular even for negative indices.
inline u8* QuestPointer(u8* base, u32 offset) {
    return reinterpret_cast<u8*>(
        reinterpret_cast<uintptr_t>(base) + offset);
}

inline u8* QuestIndexed(u8* base, u32 base_offset, u32 index, u32 stride) {
    return QuestPointer(base,
                        static_cast<u32>(base_offset + index * stride));
}

}  // namespace

// ---------------------------------------------------------------------------
// 0x00298BDC -- advance the per-category quest-list animation state.
//
// `g_QuestManagerWork` (0x0043DA90) points at the camp work block.  The UI
// list cursor at work+0x1DC provides the row count; it is read three times and
// the first result is replaced by the third only when the second is smaller
// (signed).  A non-positive count skips the per-category pass.
//
// Every visible row stores a signed category at work+0xE40+row*8.  For the
// first row of each category (a 25-word stack marker array, indexed by the
// category, suppresses repeats) a 16-bit mask is taken from the category
// record at +0x44 (0x002A89E4) or, for a negative category, from the fallback
// record (0x002B66EC) at +0x72:
//   * mask == 0 writes 0xFFFFFFFF to work+0x255C+category*4;
//   * otherwise the loop walks bits 1..10 and accepts the first set bit whose
//     ordinal (number of earlier set bits that did not match) equals the word
//     at work+0x24F8+category*4; 0x002B0788(bit) supplies the word stored at
//     work+0x255C+category*4.  No match leaves that word untouched.
// The per-category frame counter at work+0x2494+category*4 then increments;
// when the signed result reaches 0x18 the unsigned remainder of
// (work+0x24F8 word + 1) / ordinal is stored back there and the counter is
// cleared.
//
// Finally the scroll offset and selected row read the work+0xE40 table, the
// selected category word at work+0x255C+category*4 goes to 0x0026DD68, and
// that helper's r0 is returned.  All three original callers ignore it.
// ---------------------------------------------------------------------------
// DECOMP_FUNC(0x00298bdc, 408)
extern "C" u32 camp_func_00298bdc(void) {
    u8* const work = reinterpret_cast<u8*>(
        static_cast<uintptr_t>(QuestLoadWord(reinterpret_cast<const void*>(
            static_cast<uintptr_t>(kQuestWorkGlobal)))));
    u8* const cursor = QuestPointer(work, kQuestListCursorOffset);

    s32 row_count = QuestList_GetRowCount(cursor);
    const s32 second_count = QuestList_GetRowCount(cursor);
    if (second_count < row_count) {
        row_count = QuestList_GetRowCount(cursor);
    }

    u32 marker_words[kMarkerWordCount];
    u8* const markers = reinterpret_cast<u8*>(marker_words);
    QuestList_ZeroBytes(markers, kMarkerBytes);

    for (s32 row = 0; row < row_count; ++row) {
        const s32 category = static_cast<s32>(QuestLoadWord(
            QuestIndexed(work, kVisibleCategoryBase, static_cast<u32>(row),
                         kVisibleRowStride)));

        u8* const marker = QuestIndexed(
            markers, kMarkerFirstWord, static_cast<u32>(category),
            kCategoryStride);
        if (QuestLoadWord(marker) != 0) {
            continue;
        }
        QuestStoreWord(marker, 1);

        u16 mask;
        if (category < 0) {
            mask = QuestLoadHalfword(QuestPointer(
                QuestCategory_GetFallbackRecord(), kFallbackMaskOffset));
        } else {
            mask = QuestLoadHalfword(QuestPointer(
                QuestCategory_GetRecord(category), kRecordMaskOffset));
        }

        u8* const index_field =
            QuestIndexed(work, kRollingIndexBase,
                         static_cast<u32>(category), kCategoryStride);
        u8* const value_field =
            QuestIndexed(work, kSelectedValueBase,
                         static_cast<u32>(category), kCategoryStride);

        u32 ordinal = 0;
        if (mask == 0) {
            QuestStoreWord(value_field, 0xFFFFFFFFu);
        } else {
            for (s32 bit = kFirstMaskBit; bit < kMaskBitEnd; ++bit) {
                if ((mask & (1u << bit)) == 0) {
                    continue;
                }
                if (QuestLoadWord(index_field) != ordinal) {
                    ++ordinal;
                    continue;
                }
                QuestStoreWord(
                    value_field,
                    QuestCategory_GetBitWord(static_cast<s16>(bit)));
                break;
            }
        }

        u8* const frame_field =
            QuestIndexed(work, kFrameCounterBase,
                         static_cast<u32>(category), kCategoryStride);
        const u32 next_frame = QuestLoadWord(frame_field) + 1u;
        QuestStoreWord(frame_field, next_frame);
        if (static_cast<s32>(next_frame) >= kFrameWrapLimit) {
            const u32 remainder = static_cast<u32>(
                QuestList_DivMod(QuestLoadWord(index_field) + 1u, ordinal) >>
                32);
            QuestStoreWord(index_field, remainder);
            QuestStoreWord(frame_field, 0u);
        }
    }

    const s32 scroll_offset = QuestList_GetScrollOffset(cursor);
    const s32 selected_row = QuestList_GetSelectedRow(cursor);
    const u32 selected_index =
        static_cast<u32>(scroll_offset + selected_row);
    const s32 selected_category = static_cast<s32>(QuestLoadWord(
        QuestIndexed(work, kVisibleCategoryBase, selected_index,
                     kVisibleRowStride)));
    const u32 selected_value = QuestLoadWord(
        QuestIndexed(work, kSelectedValueBase,
                     static_cast<u32>(selected_category), kCategoryStride));
    return QuestList_CommitValue(selected_value);
}

// DECOMP_FUNC(0x002999e8, 436)
extern "C" u32 __h18_lift_002999e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002999e8");
extern "C" u32 __h18_lift_002999e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    sp = (sp) - (0x90u);
    r0 = 0x43da90u;
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r7 = 0x0u;
    (void)_cfg_sub_f(r6, 0x11u, N, Z, C, V);
    r5 = r7;
    if (Z) { r5 = (r4) + (0x1c00u); }
    r8 = r0;
    if (Z) { r7 = (r4) + (0x2a4u); }
    if (Z) { r5 = (r5) + (0x27cu); }
    if (Z) { goto L_00299a9c; }
    (void)_cfg_sub_f(r6, 0x12u, N, Z, C, V);
    if (Z) { r5 = (r4) + (0x1c00u); }
    if (Z) { r7 = (r4) + (0x308u); }
    if (Z) { r5 = (r5) + (0x36cu); }
    if (Z) { goto L_00299a9c; }
    (void)_cfg_sub_f(r6, 0x13u, N, Z, C, V);
    if (Z) { r5 = (r4) + (0x2000u); }
    if (Z) { r7 = (r4) + (0x36cu); }
    if (Z) { r5 = (r5) + (0x5cu); }
    if (Z) { goto L_00299a9c; }
    (void)_cfg_sub_f(r6, 0x14u, N, Z, C, V);
    if (Z) { r7 = (r4) + (0x3d0u); }
    if (Z) { r5 = (r4) + (0x20c0u); }
    if (Z) { goto L_00299a9c; }
    (void)_cfg_sub_f(r6, 0x15u, N, Z, C, V);
    if (Z) { r7 = (r4) + (0x400u); }
    if (Z) { r5 = (r4) + (0x2000u); }
    if (Z) { r7 = (r7) + (0x34u); }
    if (Z) { r5 = (r5) + (0x1b0u); }
    if (Z) { goto L_00299a9c; }
    (void)_cfg_sub_f(r6, 0x16u, N, Z, C, V);
    if (Z) { r7 = (r4) + (0x400u); }
    if (Z) { r5 = (r4) + (0x2000u); }
    if (Z) { r7 = (r7) + (0x98u); }
    if (Z) { r5 = (r5) + (0x2a0u); }
    if (Z) { goto L_00299a9c; }
    (void)_cfg_sub_f(r6, 0x17u, N, Z, C, V);
    if (Z) { r7 = (r4) + (0x400u); }
    if (Z) { r5 = (r4) + (0x2000u); }
    if (Z) { r7 = (r7) + (0xfcu); }
    if (Z) { r5 = (r5) + (0x390u); }
L_00299a9c:;
    r0 = r7;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r4 = r0;
    r0 = r7;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r4 = (r4) + (r0);
    r2 = 0x8cu;
    r1 = r8;
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x11u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00299b04; }
    (void)_cfg_sub_f(r6, 0x12u, N, Z, C, V);
    if (Z) { goto L_00299b14; }
    (void)_cfg_sub_f(r6, 0x13u, N, Z, C, V);
    if (Z) { goto L_00299b24; }
    (void)_cfg_sub_f(r6, 0x14u, N, Z, C, V);
    if (Z) { goto L_00299b34; }
    (void)_cfg_sub_f(r6, 0x15u, N, Z, C, V);
    if (Z) { goto L_00299b44; }
    (void)_cfg_sub_f(r6, 0x16u, N, Z, C, V);
    if (Z) { goto L_00299b54; }
    (void)_cfg_sub_f(r6, 0x17u, N, Z, C, V);
    if (Z) { goto L_00299b64; }
    goto L_00299b70;
L_00299b04:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    _cfg_wr16(sp, r0);
    goto L_00299b70;
L_00299b14:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    _cfg_wr16((sp + 0x2u), r0);
    goto L_00299b70;
L_00299b24:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    _cfg_wr16((sp + 0x4u), r0);
    goto L_00299b70;
L_00299b34:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    _cfg_wr16((sp + 0x6u), r0);
    goto L_00299b70;
L_00299b44:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    _cfg_wr16((sp + 0x8u), r0);
    goto L_00299b70;
L_00299b54:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    _cfg_wr16((sp + 0xau), r0);
    goto L_00299b70;
L_00299b64:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    _cfg_wr16((sp + 0xcu), r0);
L_00299b70:;
    r0 = sp;
    r0 = __h18_call_0029960c(r0, r1, r2, r3);
    r0 = sp;
    /* nop */
    r0 = __h18_call_0029a368(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop */
    r0 = __h18_call_0029c74c(r0, r1, r2, r3);
    sp = (sp) + (0x90u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00299e60, 448)
extern "C" u32 __h18_lift_00299e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00299e60");
extern "C" u32 __h18_lift_00299e60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r4 = r1;
    r0 = 0x43da90u;
    r5 = _cfg_rd32(r0);
    r0 = r6;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r7 = r0;
    r0 = r6;
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_00299f0c; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00299ed0; }
    r1 = 0x56du;
    r0 = 0x1du;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r4 = (r5) + (0xe00u);
    r1 = 0x56eu;
    _cfg_wr16((r4 + 0x2u), r0);
    r0 = 0x1du;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x4u), r0);
    r1 = 0x56fu;
    r0 = 0x1du;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x6u), r0);
    goto L_00299f14;
L_00299ed0:;
    r1 = 0x572u;
    r0 = 0x1du;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r4 = (r5) + (0xe00u);
    r1 = 0x570u;
    _cfg_wr16((r4 + 0x2u), r0);
    r0 = 0x1du;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x4u), r0);
    r1 = 0x571u;
    r0 = 0x1du;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x6u), r0);
    /* nop/hint */
    goto L_00299f78;
L_00299f0c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00299f78; }
L_00299f14:;
    r4 = 0x0u;
    r0 = r6;
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00299f74; }
L_00299f2c:;
    r0 = r6;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00299f74; }
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0xdu);
    r0 = 0x1du;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r5) + ((r4 << 1u));
    r1 = (r1) + (0xe00u);
    r4 = (r4) + (0x1u);
    _cfg_wr16((r1 + 0xcu), r0);
    r0 = r6;
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_00299f2c; }
L_00299f74:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00299f78:;
    r4 = 0x0u;
    r0 = r6;
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00299fd8; }
L_00299f90:;
    r0 = r6;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00299fd8; }
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0xfu);
    r0 = 0x1du;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r5) + ((r4 << 1u));
    r1 = (r1) + (0xe00u);
    r4 = (r4) + (0x1u);
    _cfg_wr16((r1 + 0xcu), r0);
    r0 = r6;
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_00299f90; }
L_00299fd8:;
    r1 = 0x576u;
    r0 = 0x1du;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r4 = (r5) + (0xe00u);
    r1 = 0x577u;
    _cfg_wr16((r4 + 0x8u), r0);
    r0 = 0x1du;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0xau), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029ac70, 296)
extern "C" u32 __h18_lift_0029ac70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029ac70");
extern "C" u32 __h18_lift_0029ac70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_0029ad94; }
    r7 = _cfg_rd8((r6 + 0x22u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { goto L_0029acc0; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x0u;
L_0029aca4:;
    r2 = (r1) + ((r0 << 1u));
    r3 = _cfg_rd16((r2 + 0x34u));
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_0029ad50; }
    r0 = (r0) + (r1);
    r1 = _cfg_rd8((r0 + 0x44u));
    goto L_0029ad78;
L_0029acc0:;
    r0 = 0xcu;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0029ace0; }
    r0 = 0xcu;
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r5 = _cfg_rd32((r0 + 0x38u));
L_0029ace0:;
    r0 = 0xdu;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0029ad04; }
    r0 = 0xdu;
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x38u));
    r5 = (r5) + (r0);
L_0029ad04:;
    r0 = 0xeu;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0029ad28; }
    r0 = 0xeu;
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x38u));
    r5 = (r5) + (r0);
L_0029ad28:;
    r0 = 0xfu;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0029ad88; }
    r0 = 0xfu;
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x38u));
    /* nop */
    goto L_0029ad84;
L_0029ad50:;
    r2 = _cfg_rd16((r2 + 0x36u));
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (!Z) { goto L_0029ad68; }
    r0 = (r0) + (r1);
    r1 = _cfg_rd8((r0 + 0x45u));
    goto L_0029ad78;
L_0029ad68:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0029aca4; }
    r1 = 0x0u;
L_0029ad78:;
    r2 = 0x4u;
    r0 = r6;
    r0 = __h18_call_0028412c(r0, r1, r2, r3);
L_0029ad84:;
    r5 = (r5) + (r0);
L_0029ad88:;
    r0 = (r7) - (r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x1u; }
L_0029ad94:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029b18c, 388)
extern "C" u32 __h18_lift_0029b18c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029b18c");
extern "C" u32 __h18_lift_0029b18c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x68u);
    r0 = __h18_call_0022a018(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x8u));
    r0 = __h18_call_0022a018(r0, r1, r2, r3);
    r5 = _cfg_rd16((r0 + 0xau));
    r1 = 0x64u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    r6 = sp;
    if (!Z && (N == V)) { goto L_0029b214; }
L_0029b1bc:;
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_0029ed08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029b208; }
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r1 = (r4) + ((r4 << 2u));
    r1 = (r1) + ((r4 << 3u));
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0xc000u);
    r0 = (r0) + (0x170u);
    r0 = _cfg_rd16(r0);
    r1 = (r0) - (0x1u);
    (void)_cfg_sub_f(r1, 0x62u, N, Z, C, V);
    if (C && !Z) { goto L_0029b208; }
    r1 = _cfg_rd8((r6 + r0));
    (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V);
    if (!C) { r1 = (r1) + (0x1u); }
    if (!C) { _cfg_wr8((r6 + r0), r1); }
L_0029b208:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (Z || (N != V)) { goto L_0029b1bc; }
L_0029b214:;
    r0 = 0x63u;
L_0029b218:;
    r2 = _cfg_rd8((r6 + r0));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029b2f8; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    r1 = r2;
    if (N != V) { goto L_0029b23c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0029b308; }
    goto L_0029b304;
L_0029b23c:;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0029b260; }
    r3 = (r6) + (r0);
    r3 = _cfg_rd8((r3 - 0x1u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029b260; }
    r1 = (r2 << 1u);
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (N == V) { goto L_0029b2f0; }
L_0029b260:;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0029b284; }
    r3 = (r6) + (r0);
    r3 = _cfg_rd8((r3 - 0x2u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029b284; }
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (N == V) { goto L_0029b2f0; }
L_0029b284:;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0029b2a8; }
    r3 = (r6) + (r0);
    r3 = _cfg_rd8((r3 - 0x3u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029b2a8; }
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (N == V) { goto L_0029b2f0; }
L_0029b2a8:;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0029b2cc; }
    r3 = (r6) + (r0);
    r3 = _cfg_rd8((r3 - 0x4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029b2cc; }
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (N == V) { goto L_0029b2f0; }
L_0029b2cc:;
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0029b2f8; }
    r3 = (r6) + (r0);
    r3 = _cfg_rd8((r3 - 0x5u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029b2f8; }
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0029b2f8; }
L_0029b2f0:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0029b308; }
L_0029b2f8:;
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0029b218; }
L_0029b304:;
    r0 = 0x1u;
L_0029b308:;
    sp = (sp) + (0x68u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_0029fa74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fa74"); // 0x0029fa74
extern "C" u32 __h18_call_002a8a1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a1c"); // 0x002a8a1c
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee4c"); // 0x0029ee4c
extern "C" u32 __h18_call_0029ed08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ed08"); // 0x0029ed08
extern "C" u32 __h18_call_0029d080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d080"); // 0x0029d080
// DECOMP_FUNC(0x0029ba58, 308)
extern "C" u32 __h18_lift_0029ba58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ba58");
extern "C" u32 __h18_lift_0029ba58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, r11);
    _cfg_wr32(sp + 32u, r12);
    _cfg_wr32(sp + 36u, lr);
    r4 = r1;
    r8 = 0x0u;
    r11 = r2;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_0029fa74(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    if (Z) { goto L_0029bb88; }
    r0 = 0x0u;
    _cfg_wr32(r11, r0);
    _cfg_wr32((r11 + 0x4u), r0);
    _cfg_wr32((r11 + 0x8u), r0);
    _cfg_wr32((r11 + 0xcu), r0);
    _cfg_wr32((r11 + 0x10u), r0);
    r6 = r0;
    _cfg_wr32((r11 + 0x14u), r0);
L_0029baa0:;
    r7 = (r9) + ((r6 << 1u));
    r0 = _cfg_rd16((r7 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029bb68; }
    r4 = 0x0u;
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0029bb40; }
L_0029bac4:;
    r0 = (r5) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0029bb2c; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r10 = r0;
    r1 = 0xau;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0029bb2c; }
    r1 = 0x2u;
    r0 = r10;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0029bb2c; }
    r0 = _cfg_rd16((r10 + 0x46u));
    r1 = _cfg_rd16((r7 + 0x2u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0029bb2c; }
    r1 = (r11) + ((r6 << 1u));
    r0 = 0x1u;
    _cfg_wr16(r1, r0);
    goto L_0029bb64;
L_0029bb2c:;
    r4 = (r4) + (0x1u);
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_0029bac4; }
L_0029bb40:;
    r4 = (r11) + ((r6 << 1u));
    r0 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0029bb64; }
    r0 = _cfg_rd16((r7 + 0x2u));
    r0 = __h18_call_0029ed08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (!Z) { _cfg_wr16(r4, r0); }
L_0029bb64:;
    r8 = (r8) + (0x1u);
L_0029bb68:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0xcu, N, Z, C, V);
    if (N != V) { goto L_0029baa0; }
    r2 = 0x0u;
    r1 = r8;
    r0 = r11;
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    r0 = (r0) ^ (0x1u);
L_0029bb88:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    sp += 40u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x0029c178, 488)
extern "C" u32 __h18_lift_0029c178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c178");
extern "C" u32 __h18_lift_0029c178(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
#endif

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
    r5 = 0x0u;
    sp = (sp) - (0x40u);
    r1 = 0x43e2a8u;
    r12 = 0x9197u;
    r3 = _cfg_rd32((r1 + 0x4u));
    r1 = r5;
    r2 = (r3) + (0x8cu);
    r12 = _cfg_rd8((r12 + r3));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (C && !Z) { r4 = (r2) + (0x9000u); }
    if (!C || Z) { goto L_0029c1ec; }
L_0029c1a8:;
    r12 = (r2) + (r1);
    r12 = (r12) + (0x9000u);
    r12 = _cfg_rd8s((r12 + 0xf0u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0029c1d8; }
    r6 = (r12) + ((r12 << 7u));
    r12 = (r6) + ((r12 << 8u));
    r12 = (r2) + ((r12 << 2u));
    r12 = (r12) + (0x90u);
    r6 = _cfg_rd16((r12 + 0x46u));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (Z) { goto L_0029c1f0; }
L_0029c1d8:;
    r12 = _cfg_rd8((r4 + 0x10bu));
    r1 = (r1) + (0x1u);
    r1 = ((r1) & 0xFFFFu);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (C && !Z) { goto L_0029c1a8; }
L_0029c1ec:;
    r12 = r5;
L_0029c1f0:;
    (void)_cfg_sub_f(r0, 0x500u, N, Z, C, V);
    if (C && !Z) { goto L_0029c350; }
    r1 = (r0) + ((r0 << 2u));
    r0 = (r1) + ((r0 << 3u));
    lr = 0x3cu;
    r0 = (r3) + ((r0 << 2u));
    r0 = (r0) + (0xc000u);
    r0 = (r0) + (0x1f8u);
    _cfg_wr32((sp + 0x4u), r0);
    r2 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((sp + 0xcu), r2);
    r2 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0x10u), r2);
    r2 = _cfg_rd32((r0 + 0x14u));
    _cfg_wr32((sp + 0x8u), r2);
    s[5] = _cfg_rd32((r0 + 0x2cu));
    r0 = (r12) + (0x30u);
    r10 = _cfg_rd16(r12);
    r6 = _cfg_rd8((r12 + 0x48u));
    r8 = _cfg_rd16((r12 + 0x2u));
    r5 = _cfg_rd16((r12 + 0x20u));
    r9 = _cfg_rd16((r12 + 0x28u));
    r2 = _cfg_rd16((r12 + 0x4u));
    r3 = _cfg_rd16((r12 + 0x6u));
    r7 = _cfg_rd16((r12 + 0x24u));
    r1 = _cfg_rd32((sp + 0x8u));
    r5 = ((r5) & 0xFFFFu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    }
    r0 = (r12) + (0x500u);
    r1 = (r1 >> 16u);
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x18u), r7);
    r7 = _cfg_rd16((r12 + 0x22u));
    r6 = ((r10) & 0xFFFFu);
    r4 = _cfg_rd16((r12 + 0x8u));
    r6 = (r6) | ((r8 << 16u));
    _cfg_wr32((sp + 0x1cu), r6);
    r6 = _cfg_rd16((r12 + 0xau));
    r8 = _cfg_rd16((r12 + 0x26u));
    r5 = (r5) | ((r7 << 16u));
    _cfg_wr32((sp + 0x14u), r5);
    r1 = (r1 << 16u);
    r11 = _cfg_rd8((r12 + 0x601u));
    r1 = (r1) | (r9);
    r9 = _cfg_rd16((r12 + 0xcu));
    r12 = _cfg_rd16((r0 + 0x92u));
    r5 = _cfg_rd16((r0 + 0x94u));
    r7 = _cfg_rd16((r0 + 0x96u));
    r10 = _cfg_rd16((r0 + 0x98u));
    r0 = _cfg_rd16((r0 + 0x90u));
    r11 = (lr) & ((r11 << 2u));
    r0 = (r0) + (r2);
    r2 = (r3) + (r12);
    r12 = (r6) + (r7);
    r7 = _cfg_rd32((sp + 0x18u));
    r3 = (r4) + (r5);
    r5 = _cfg_rd32(sp);
    r2 = ((r2) & 0xFFFFu);
    r6 = ((r7) & 0xFFFFu);
    r7 = (r1 << 8u);
    r5 = ((r5) & 0xFFFFu);
    r0 = (r5) | ((r0 << 16u));
    r7 = (r7 >> 24u);
    r5 = (r7) & ~(0x3cu);
    r5 = (r5) | (r11);
    r2 = (r2) | ((r3 << 16u));
    r5 = (r5 << 16u);
    r1 = (r1) & ~(0xff0000u);
    r3 = (r5) & (0xff0000u);
    r1 = (r1) | (r3);
    r3 = _cfg_rd32((sp + 0x4u));
    r4 = (r9) + (r10);
    r12 = ((r12) & 0xFFFFu);
    r12 = (r12) | ((r4 << 16u));
    _cfg_wr32((r3 + 0x14u), r1);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r12);
    }
    r6 = (r6) | ((r8 << 16u));
    r0 = _cfg_rd8((r3 + 0x16u));
    r4 = (r3) + (0xcu);
    r0 = (r0) | (0x1u);
    _cfg_wr8((r3 + 0x16u), r0);
    r0 = _cfg_rd32((sp + 0x14u));
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r3 + 0x18u), r0);
    _cfg_wr32((r3 + 0x30u), s[0]);
    r3 = (r3) + (0x1cu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    _cfg_wr32(_b + 12u, s[4]);
    _cfg_wr32(_b + 16u, s[5]);
    }
L_0029c350:;
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 36u;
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

// DECOMP_FUNC(0x0029c958, 572)
extern "C" u32 __h18_lift_0029c958(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029c958");
extern "C" u32 __h18_lift_0029c958(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = _cfg_rd32(r0);
    sp = (sp) - (0x24u);
    r5 = (r4) + (0x500u);
    _cfg_wr32((r4 + 0xeu), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r4 + 0x12u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r4 + 0x16u), r0);
    r0 = _cfg_rd16((r4 + 0xcu));
    _cfg_wr16((r4 + 0x1au), r0);
    r2 = _cfg_rd16((r5 + 0x90u));
    r1 = _cfg_rd16s((r4 + 0x12u));
    r0 = 0x3e7u;
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { r1 = r0; }
    if (!Z && (N == V)) { goto L_0029c9ac; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (N != V) { r1 = 0x1u; }
L_0029c9ac:;
    _cfg_wr16((r4 + 0x12u), r1);
    r1 = _cfg_rd16s((r4 + 0x16u));
    r2 = _cfg_rd16((r5 + 0x94u));
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { r1 = r0; }
    if (!Z && (N == V)) { goto L_0029c9d0; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (N != V) { r1 = 0x1u; }
L_0029c9d0:;
    _cfg_wr16((r4 + 0x16u), r1);
    r2 = _cfg_rd16s((r4 + 0x18u));
    r1 = _cfg_rd16((r5 + 0x96u));
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { r1 = r0; }
    if (!Z && (N == V)) { goto L_0029c9f4; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (N != V) { r1 = 0x1u; }
L_0029c9f4:;
    _cfg_wr16((r4 + 0x18u), r1);
    r1 = _cfg_rd16s((r4 + 0x1au));
    r2 = _cfg_rd16((r5 + 0x98u));
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { r1 = r0; }
    if (!Z && (N == V)) { goto L_0029ca18; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (N != V) { r1 = 0x1u; }
L_0029ca18:;
    _cfg_wr16((r4 + 0x1au), r1);
    r1 = _cfg_rd16s((r4 + 0x14u));
    r2 = _cfg_rd16((r5 + 0x92u));
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0029ca3c; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (N != V) { r1 = 0x1u; }
    r0 = r1;
L_0029ca3c:;
    _cfg_wr16((r4 + 0x14u), r0);
    r1 = _cfg_rd16((r4 + 0x46u));
    r0 = (sp) + (0x10u);
    r0 = __h18_call_003c1f24(r0, r1, r2, r3);
    r12 = (sp) + (0x10u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r2 = sp;
    r0 = _cfg_rd8((r4 + 0x48u));
    r1 = (r4) + (0xeu);
    r0 = __h18_call_003c1cdc(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0xeu));
    r2 = _cfg_rd16((r5 + 0x8cu));
    r0 = 0x51eb851fu;
    r1 = (r1) + (r2);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    _cfg_wr16((r4 + 0xeu), r2);
    r1 = _cfg_rd16((r5 + 0x8eu));
    r3 = _cfg_rd16((r4 + 0x10u));
    r1 = (r1) + (r3);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    _cfg_wr16((r4 + 0x10u), r3);
    r1 = _cfg_rd8((r4 + 0x601u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0029cab4; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_0029cad8; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0029cb4c; }
    goto L_0029cafc;
L_0029cab4:;
    r12 = _cfg_rd16((sp + 0xcu));
    r1 = _cfg_rd16((sp + 0xeu));
    r12 = (r12) + ((r12 << 2u));
    lr = (r1) + ((r1 << 2u));
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r12)); r12 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(lr)); r12 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = (((r1 >> 5u)) >= 32u ? 0u : ((r1) >> (((r1 >> 5u)) & 31u)));
    r0 = (((r0 >> 5u)) >= 32u ? 0u : ((r0) >> (((r0 >> 5u)) & 31u)));
    goto L_0029cb24;
L_0029cad8:;
    r1 = _cfg_rd16((sp + 0xcu));
    r12 = _cfg_rd16((sp + 0xeu));
    r1 = (((r1 << 3u)) >= 32u ? 0u : ((r1) << (((r1 << 3u)) & 31u)));
    r12 = (((r12 << 3u)) >= 32u ? 0u : ((r12) << (((r12 << 3u)) & 31u)));
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r1)); lr = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r12)); r12 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = (((r1 >> 5u)) >= 32u ? 0u : ((r1) >> (((r1 >> 5u)) & 31u)));
    r0 = (((r0 >> 5u)) >= 32u ? 0u : ((r0) >> (((r0 >> 5u)) & 31u)));
    goto L_0029cb24;
L_0029cafc:;
    r12 = _cfg_rd16((sp + 0xcu));
    r1 = _cfg_rd16((sp + 0xeu));
    r12 = (r12) + ((r12 << 2u));
    lr = (r1) + ((r1 << 2u));
    r1 = (((r12 << 1u)) >= 32u ? 0u : ((r1) << (((r12 << 1u)) & 31u)));
    r12 = (((lr << 1u)) >= 32u ? 0u : ((r12) << (((lr << 1u)) & 31u)));
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r1)); lr = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r12)); r12 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = (((r1 >> 5u)) >= 32u ? 0u : ((r1) >> (((r1 >> 5u)) & 31u)));
    r0 = (((r0 >> 5u)) >= 32u ? 0u : ((r0) >> (((r0 >> 5u)) & 31u)));
L_0029cb24:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = (r1) + (r2); }
    if (!Z && (N == V)) { _cfg_wr16((r4 + 0xeu), r1); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r0) + (r3); }
    if (!Z && (N == V)) { _cfg_wr16((r4 + 0x10u), r0); }
L_0029cb4c:;
    r2 = 0x8u;
    r1 = (r4) + (0x34u);
    r0 = (r4) + (0xeu);
    r0 = __h18_call_002dad3c(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x2au));
    r1 = _cfg_rd16s((r4 + 0xeu));
    r2 = _cfg_rd16s((r4 + 0x10u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { r0 = r1; }
    r1 = _cfg_rd16s((r4 + 0x2cu));
    _cfg_wr16((r4 + 0x2au), r0);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z && (N == V)) { r1 = r2; }
    _cfg_wr16((r4 + 0x2cu), r1);
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// Direct calls made by 0x0029cee4.  The untyped declarations at the top of
// this translation unit cannot describe their arguments or return values.
extern "C" void CampPanel_SetWidgetMode(u8* widget, u32 mode)
    __asm__("camp_func_002bf030");                                  // 0x002BF030
extern "C" void BattleActor_ReleaseRow(u8* object, u32 row)
    __asm__("battle_func_002b8d24");                                // 0x002B8D24

namespace {

// 0x0043E188 is a table of camp-panel object pointers.  Slot +4 holds the
// default object shared by the panels and slot +8 the object that is currently
// presented; 0x0029CEE4 advances that object's animation and dismisses it.
constexpr uintptr_t kCampPanelObjectTable = 0x0043E188u;
constexpr u32 kDefaultObjectSlot = 4u;
constexpr u32 kPresentedObjectSlot = 8u;

// Presented-object layout, entirely from the loads and stores of 0x0029CEE4.
// Byte fields are read with `ldrb`/written with `strb`, word fields with
// `ldr`/`str`.
constexpr u32 kStateOffset = 8u;               // u8, 3 = dismissed
constexpr u32 kRowIndexOffset = 9u;            // u8, row passed to the release helper
constexpr u32 kHiddenFlagOffset = 0x35u;       // u8, cleared when dismissed
constexpr u32 kStepTimerOffset = 0x64u;        // u32, written with 10 per step
constexpr u32 kDisplayedValueOffset = 0x6Cu;   // u32, published value
constexpr u32 kStepOffset = 0x70u;             // u32, added to the accumulated value
constexpr u32 kStepResetOffset = 0x74u;        // u32, cleared per step
constexpr u32 kAccumulatedValueOffset = 0x78u; // u32, running total
constexpr u32 kPhaseOffset = 0x7Cu;            // u8, 3 = one animation step pending
constexpr u32 kWideStepFlagOffset = 0x7Du;     // u8, pending step uses the wide limit
constexpr u32 kNarrowStepFlagOffset = 0x7Eu;   // u8, pending step uses the narrow limit
constexpr u32 kWidgetModeFlagOffset = 0x7Fu;   // u8, chooses widget mode 2 or 7
constexpr u32 kWidgetOffset = 0x754u;          // sub-object handed to 0x002BF030

// Values observed at those fields.
constexpr u8 kPhaseAnimating = 3u;
constexpr u8 kPhaseRequested = 4u;
constexpr u8 kRowStateDismissed = 3u;
constexpr u32 kStepTimerValue = 10u;
constexpr u32 kClosingRowIndex = 0xBu;
constexpr s32 kWideValueLimit = 999999999;     // 0x3B9AC9FF
constexpr s32 kNarrowValueLimit = 99;          // 0x63
constexpr u32 kWidgetModeWhenFlagSet = 2u;
constexpr u32 kWidgetModeWhenFlagClear = 7u;

inline u8 LoadPanelByte(const u8* base, u32 offset) {
    return base[offset];
}

inline u32 LoadPanelWord(const u8* base, u32 offset) {
    u32 value;
    __builtin_memcpy(&value, base + offset, sizeof(value));
    return value;
}

// Reinterpret a 32-bit pattern as two's-complement `s32`.
inline s32 AsSignedPanelWord(u32 bits) {
    s32 value;
    __builtin_memcpy(&value, &bits, sizeof(value));
    return value;
}

inline void StorePanelWord(u8* base, u32 offset, u32 value) {
    __builtin_memcpy(base + offset, &value, sizeof(value));
}

inline u8* LoadPanelObject(u32 slot_offset) {
    u8* object;
    __builtin_memcpy(&object,
                     reinterpret_cast<const void*>(
                         static_cast<uintptr_t>(kCampPanelObjectTable) +
                         slot_offset),
                     sizeof(object));
    return object;
}

// One animation step of the presented value: the total at +0x78 gains the step
// at +0x70 and the sum is first published as-is, then clamped (signed compares,
// lower bound first) into +0x6C.  The timer at +0x64 becomes 10, +0x74 is
// cleared, and the phase returns to 0.  The addition is a 32-bit modular sum;
// the original compares the wrapped result against 0 and the limit.
inline void StepPanelAnimation(u8* object, s32 upper_bound) {
    const u32 sum = LoadPanelWord(object, kAccumulatedValueOffset) +
                    LoadPanelWord(object, kStepOffset);
    s32 value = AsSignedPanelWord(sum);
    StorePanelWord(object, kDisplayedValueOffset, sum);
    StorePanelWord(object, kStepTimerOffset, kStepTimerValue);
    StorePanelWord(object, kStepResetOffset, 0u);
    StorePanelWord(object, kAccumulatedValueOffset, sum);
    if (value <= 0) {
        value = 0;
    }
    StorePanelWord(object, kDisplayedValueOffset, static_cast<u32>(value));
    if (value > upper_bound) {
        value = upper_bound;
    }
    StorePanelWord(object, kDisplayedValueOffset, static_cast<u32>(value));
    object[kPhaseOffset] = 0;
}

// Both dismissal sites release the row recorded in `object[9]` and then mark the
// object dismissed: state 3 at +8 and a cleared flag at +0x35.
inline void DismissPanelObject(u8* object) {
    BattleActor_ReleaseRow(object, LoadPanelByte(object, kRowIndexOffset));
    object[kStateOffset] = kRowStateDismissed;
    object[kHiddenFlagOffset] = 0;
}

// Re-requests the widget mode when the phase is still idle, requested, or
// waiting (0, 2, or 1).  Phase 3 was handled above and 4 is already pending.
inline void RequestPanelWidgetMode(u8* widget, u8* object) {
    const u8 phase = LoadPanelByte(object, kPhaseOffset);
    if (phase == 0u || phase == 2u || phase == 1u) {
        object[kPhaseOffset] = kPhaseRequested;
        CampPanel_SetWidgetMode(
            widget, LoadPanelByte(object, kWidgetModeFlagOffset) != 0
                        ? kWidgetModeWhenFlagSet : kWidgetModeWhenFlagClear);
    }
}

}  // namespace

// DECOMP_FUNC(0x0029cee4, 412)
extern "C" s32 camp_func_0029cee4(u32 close_request) {
    u8* const presented = LoadPanelObject(kPresentedObjectSlot);

    // Phase 3 means one animation step is pending.  Two independent flags pick
    // the limit; each step clears the phase, so only the flags set on entry are
    // consumed, and the wide flag is always tested first.
    if (LoadPanelByte(presented, kPhaseOffset) == kPhaseAnimating) {
        if (LoadPanelByte(presented, kWideStepFlagOffset) != 0) {
            StepPanelAnimation(presented, kWideValueLimit);
        }
        if (LoadPanelByte(presented, kNarrowStepFlagOffset) != 0) {
            StepPanelAnimation(presented, kNarrowValueLimit);
        }
    }

    u8* const widget = presented + kWidgetOffset;

    // Dismissal only applies when the caller asks for it, the presented row is
    // the closing row (index 11), and the row is still live.
    if (close_request == 0 ||
        LoadPanelByte(presented, kRowIndexOffset) != kClosingRowIndex ||
        LoadPanelByte(presented, kStateOffset) == 0) {
        // Not a dismissal: request the widget mode when the phase is idle,
        // waiting, or requested, and report that no close happened.
        RequestPanelWidgetMode(widget, presented);
        return 1;
    }

    const u8 phase = LoadPanelByte(presented, kPhaseOffset);
    if (phase == 0u || phase == 2u) {
        presented[kPhaseOffset] = kPhaseRequested;
        CampPanel_SetWidgetMode(
            widget, LoadPanelByte(presented, kWidgetModeFlagOffset) != 0
                        ? kWidgetModeWhenFlagSet : kWidgetModeWhenFlagClear);

        // 0x002BF030 may publish the panel, so the default slot is read after
        // the call; the presented pointer comes from the entry-time fetch.
        u8* const default_object = LoadPanelObject(kDefaultObjectSlot);
        if (default_object != nullptr &&
            LoadPanelByte(default_object, kStateOffset) != 0) {
            DismissPanelObject(default_object);
        }
        if (presented != nullptr &&
            LoadPanelByte(presented, kStateOffset) != 0) {
            DismissPanelObject(presented);
        }
    }
    return 0;
}

// DECOMP_FUNC(0x0029da10, 304)
extern "C" u32 __h18_lift_0029da10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029da10");
extern "C" u32 __h18_lift_0029da10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x38u);
    r4 = r1;
    r5 = r0;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r1 = sp;
    r0 = r5;
    r0 = __h18_call_002883bc(r0, r1, r2, r3);
    r1 = 0x604u;
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x46u), r5);
    r1 = _cfg_rd16(sp);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x48u), r1);
    r1 = _cfg_rd16((sp + 0x18u));
    _cfg_wr16(r4, r1);
    r1 = _cfg_rd16((sp + 0x1au));
    _cfg_wr16((r4 + 0x2u), r1);
    r1 = _cfg_rd16((sp + 0x2u));
    _cfg_wr16((r4 + 0x4u), r1);
    r1 = _cfg_rd16((sp + 0x6u));
    _cfg_wr16((r4 + 0x8u), r1);
    r1 = _cfg_rd16((sp + 0x8u));
    _cfg_wr16((r4 + 0xau), r1);
    r1 = _cfg_rd16((sp + 0xau));
    _cfg_wr16((r4 + 0xcu), r1);
    r1 = _cfg_rd16((sp + 0x4u));
    _cfg_wr16((r4 + 0x6u), r1);
    _cfg_wr16((r4 + 0x1cu), r0);
    _cfg_wr16((r4 + 0x1eu), r0);
    r0 = _cfg_rd16((sp + 0xcu));
    _cfg_wr16((r4 + 0x20u), r0);
    r0 = _cfg_rd16((sp + 0x10u));
    _cfg_wr16((r4 + 0x24u), r0);
    r0 = _cfg_rd16((sp + 0x12u));
    _cfg_wr16((r4 + 0x26u), r0);
    r0 = _cfg_rd16((sp + 0x14u));
    _cfg_wr16((r4 + 0x28u), r0);
    r0 = _cfg_rd16((sp + 0xeu));
    _cfg_wr16((r4 + 0x22u), r0);
    r0 = _cfg_rd16((sp + 0x1cu));
    _cfg_wr16((r4 + 0x34u), r0);
    r0 = _cfg_rd16((sp + 0x1eu));
    _cfg_wr16((r4 + 0x36u), r0);
    r0 = _cfg_rd16((sp + 0x20u));
    _cfg_wr16((r4 + 0x38u), r0);
    r0 = _cfg_rd16((sp + 0x22u));
    _cfg_wr16((r4 + 0x3au), r0);
    r0 = _cfg_rd16((sp + 0x24u));
    _cfg_wr16((r4 + 0x3cu), r0);
    r0 = _cfg_rd16((sp + 0x26u));
    _cfg_wr16((r4 + 0x3eu), r0);
    r0 = _cfg_rd16((sp + 0x28u));
    _cfg_wr16((r4 + 0x40u), r0);
    r0 = _cfg_rd16((sp + 0x2au));
    _cfg_wr16((r4 + 0x42u), r0);
    r0 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((r4 + 0x30u), r0);
    r0 = _cfg_rd8((sp + 0x16u));
    r0 = (((r0 << 26u)) >= 32u ? 0u : ((r0) << (((r0 << 26u)) & 31u)));
    r0 = (((r0 >> 28u)) >= 32u ? 0u : ((r0) >> (((r0 >> 28u)) & 31u)));
    _cfg_wr8((r4 + 0x601u), r0);
    r1 = _cfg_rd16((r6 + 0x38u));
    r0 = r4;
    r0 = __h18_call_0024be90(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_0029c950(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0xeu));
    _cfg_wr16((r4 + 0x2au), r0);
    r0 = _cfg_rd16((r4 + 0x10u));
    _cfg_wr16((r4 + 0x2cu), r0);
    sp = (sp) + (0x38u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029df14, 264)
extern "C" u32 __h18_lift_0029df14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029df14");
extern "C" u32 __h18_lift_0029df14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x604u;
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x46u), r6);
    r0 = _cfg_rd8((r5 + 0x3u));
    r1 = 0x0u;
    _cfg_wr8((r4 + 0x48u), r0);
    r0 = _cfg_rd16((r5 + 0x14u));
    _cfg_wr16(r4, r0);
    r0 = _cfg_rd16((r5 + 0x16u));
    _cfg_wr16((r4 + 0x2u), r0);
    r0 = _cfg_rd16((r5 + 0x1au));
    _cfg_wr16((r4 + 0x4u), r0);
    r0 = _cfg_rd16((r5 + 0x1eu));
    _cfg_wr16((r4 + 0x8u), r0);
    r0 = _cfg_rd16((r5 + 0x20u));
    _cfg_wr16((r4 + 0xau), r0);
    r0 = _cfg_rd16((r5 + 0x22u));
    _cfg_wr16((r4 + 0xcu), r0);
    r0 = _cfg_rd16((r5 + 0x1cu));
    _cfg_wr16((r4 + 0x6u), r0);
    _cfg_wr16((r4 + 0x1cu), r1);
    _cfg_wr16((r4 + 0x1eu), r1);
    r0 = _cfg_rd16((r5 + 0x1au));
    _cfg_wr16((r4 + 0x20u), r0);
    r0 = _cfg_rd16((r5 + 0x1eu));
    _cfg_wr16((r4 + 0x24u), r0);
    r0 = _cfg_rd16((r5 + 0x20u));
    _cfg_wr16((r4 + 0x26u), r0);
    r0 = _cfg_rd16((r5 + 0x22u));
    _cfg_wr16((r4 + 0x28u), r0);
    r0 = _cfg_rd16((r5 + 0x1cu));
    _cfg_wr16((r4 + 0x22u), r0);
    r0 = _cfg_rd16((r5 + 0x3cu));
    _cfg_wr16((r4 + 0x34u), r0);
    r0 = _cfg_rd16((r5 + 0x3eu));
    _cfg_wr16((r4 + 0x36u), r0);
    r0 = _cfg_rd16((r5 + 0x40u));
    _cfg_wr16((r4 + 0x38u), r0);
    r0 = _cfg_rd16((r5 + 0x42u));
    _cfg_wr16((r4 + 0x3au), r0);
    r0 = _cfg_rd16((r5 + 0x44u));
    _cfg_wr16((r4 + 0x3cu), r0);
    r0 = _cfg_rd16((r5 + 0x46u));
    _cfg_wr16((r4 + 0x3eu), r0);
    r0 = _cfg_rd16((r5 + 0x48u));
    _cfg_wr16((r4 + 0x40u), r0);
    r0 = _cfg_rd16((r5 + 0x4au));
    _cfg_wr16((r4 + 0x42u), r0);
    _cfg_wr32((r4 + 0x30u), r1);
    r1 = _cfg_rd16((r5 + 0x38u));
    r0 = r4;
    r0 = __h18_call_0024be90(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_0029c950(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0xeu));
    _cfg_wr16((r4 + 0x2au), r0);
    r0 = _cfg_rd16((r4 + 0x10u));
    _cfg_wr16((r4 + 0x2cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029e080, 284)
extern "C" u32 __h18_lift_0029e080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e080");
extern "C" u32 __h18_lift_0029e080(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43e2a8u;
    r0 = _cfg_rd32((r5 + 0x4u));
    r4 = _cfg_rd8((r0 + 0x106u));
    r0 = 0x25u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029e0ac; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x106u));
    r4 = (r0) + (0x1u);
L_0029e0ac:;
    r0 = 0x26u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029e0cc; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x106u));
    r4 = (r0) + (0x2u);
L_0029e0cc:;
    r0 = 0x27u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029e0ec; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x106u));
    r4 = (r0) + (0x4u);
L_0029e0ec:;
    r0 = 0x28u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029e10c; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x106u));
    r4 = (r0) + (0x6u);
L_0029e10c:;
    r0 = 0x1u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029e12c; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x106u));
    r4 = (r0) + (0x9u);
L_0029e12c:;
    r0 = 0x2u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029e14c; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x106u));
    r4 = (r0) + (0xcu);
L_0029e14c:;
    r0 = 0x3u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029e16c; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x106u));
    r4 = (r0) + (0xfu);
L_0029e16c:;
    r0 = 0x29u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029e188; }
L_0029e180:;
    r4 = 0x63u;
    goto L_0029e190;
L_0029e188:;
    (void)_cfg_sub_f(r4, 0x63u, N, Z, C, V);
    if (C && !Z) { goto L_0029e180; }
L_0029e190:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029e344, 84)
extern "C" u32 __h18_lift_0029e344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e344");
extern "C" u32 __h18_lift_0029e344(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dd68u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd8((r0 + 0x430u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029e384; }
    r0 = _cfg_rd32((r0 + 0x434u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (Z) { goto L_0029e38c; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xau, N, Z, C, V); }
    if (Z) { goto L_0029e38c; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V); }
    if (Z) { goto L_0029e38c; }
L_0029e384:;
    r0 = 0x0u;
    return r0;
L_0029e38c:;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029ea28, 236)
extern "C" u32 __h18_lift_0029ea28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ea28");
extern "C" u32 __h18_lift_0029ea28(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x0u;
    r7 = 0x44e140u;
    r5 = _cfg_rd32((r7 + 0x4u));
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x18u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = (r5) + (0x400u);
    r1 = 0x1u;
    r0 = (r0) + (0xa4u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r5) + (0x530u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r4 = 0x0u;
L_0029ea64:;
    r2 = 0x0u;
    r0 = ((r4 << 3u)) - (r4);
    r1 = 0x4u;
    r0 = (r0) + ((r0 << 2u));
    r6 = (r5) + ((r0 << 2u));
    r0 = (r6) + (0x400u);
    r0 = (r0) + (0x3ecu);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = (r6) + (0xc00u);
    r0 = (r0) + (0x164u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xau, N, Z, C, V);
    if (N != V) { goto L_0029ea64; }
    r0 = _cfg_rd32((r7 + 0x4u));
    r2 = 0x1e60u;
    r1 = 0x0u;
    _cfg_wr8((r2 + r0), r1);
    r2 = (r2) | (_cfg_asr32(r2, 10u));
    r2 = _cfg_rd8((r2 + r0));
    (void)_cfg_sub_f(r2, 0x9u, N, Z, C, V);
    if (Z) { goto L_0029eadc; }
    r3 = (r0) + (0x1000u);
    r2 = _cfg_rd32((r3 + 0x2dcu));
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r2, 0x6u, N, Z, C, V); }
    if (Z) { _cfg_wr32((r3 + 0x2e0u), r1); }
L_0029eadc:;
    r2 = 0x12f0u;
    _cfg_wr32((r5 + 0x18u), r1);
    r3 = 0x12dcu;
    _cfg_wr8((r2 + r5), r1);
    _cfg_wr32((r5 + 0x1cu), r1);
    _cfg_wr8((r5 + 0x20u), r1);
    r2 = 0x1u;
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r3 + r0), r2);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029f10c, 316)
extern "C" u32 __h18_lift_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c");
extern "C" u32 __h18_lift_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x43da28u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    r8 = 0x0u;
    r7 = _cfg_rd32((r2 + 0x4u));
    r0 = 0xffu;
    _cfg_wr32((r7 + 0x4ccu), r1);
    _cfg_wr32((r7 + 0x550u), r8);
    _cfg_wr8((r7 + 0x554u), r0);
    if (Z) { _cfg_wr8((r7 + 0x4cbu), r8); }
    if (Z) { goto L_0029f240; }
    _cfg_wr32((r7 + 0x4d0u), r8);
    _cfg_wr32((r7 + 0x4d4u), r8);
    _cfg_wr32((r7 + 0x4d8u), r8);
    _cfg_wr32((r7 + 0x4dcu), r8);
    _cfg_wr32((r7 + 0x4e0u), r8);
    _cfg_wr32((r7 + 0x4e4u), r8);
    _cfg_wr32((r7 + 0x4e8u), r8);
    _cfg_wr32((r7 + 0x4ecu), r8);
    _cfg_wr32((r7 + 0x4f0u), r8);
    _cfg_wr32((r7 + 0x4f4u), r8);
    _cfg_wr32((r7 + 0x4f8u), r8);
    _cfg_wr32((r7 + 0x4fcu), r8);
    _cfg_wr32((r7 + 0x500u), r8);
    _cfg_wr32((r7 + 0x504u), r8);
    r1 = (r7) + (0x400u);
    _cfg_wr32((r7 + 0x508u), r8);
    _cfg_wr32((r7 + 0x50cu), r8);
    _cfg_wr32((r1 + 0x110u), r8);
    _cfg_wr32((r1 + 0x114u), r8);
    _cfg_wr32((r1 + 0x118u), r8);
    _cfg_wr32((r1 + 0x11cu), r8);
    _cfg_wr32((r1 + 0x120u), r8);
    _cfg_wr32((r1 + 0x124u), r8);
    _cfg_wr32((r1 + 0x128u), r8);
    _cfg_wr32((r1 + 0x12cu), r8);
    _cfg_wr32((r1 + 0x130u), r8);
    _cfg_wr32((r1 + 0x134u), r8);
    _cfg_wr32((r1 + 0x138u), r8);
    _cfg_wr32((r1 + 0x13cu), r8);
    _cfg_wr32((r1 + 0x140u), r8);
    _cfg_wr32((r1 + 0x144u), r8);
    r6 = 0x0u;
    _cfg_wr32((r1 + 0x148u), r8);
    r0 = 0x0u;
    r4 = r6;
    _cfg_wr32((r1 + 0x14cu), r8);
L_0029f1c8:;
    r1 = _cfg_rd8s((r5 + r4));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029f1e0; }
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (Z) { goto L_0029f204; }
    goto L_0029f224;
L_0029f1e0:;
    r1 = (r7) + ((r6 << 6u));
    r3 = (r1) + (0x4d0u);
    r2 = (r4) - (r0);
    r1 = (r5) + (r0);
    r0 = r3;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0029f234;
L_0029f204:;
    r1 = (r7) + ((r6 << 6u));
    r3 = (r1) + (0x4d0u);
    r1 = (r5) + (r0);
    r2 = (r4) - (r0);
    r0 = r3;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = (r4) + (0x1u);
    r6 = (r6) + (0x1u);
L_0029f224:;
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { r4 = (r4) + (0x1u); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r4, 0x80u, N, Z, C, V); }
    if (N != V) { goto L_0029f1c8; }
L_0029f234:;
    r0 = 0x1u;
    _cfg_wr8((r7 + 0x55cu), r8);
    _cfg_wr8((r7 + 0x4cbu), r0);
L_0029f240:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029f878, 508)
extern "C" u32 __h18_lift_0029f878(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("camp_func_0029f878");
extern "C" u32 __h18_lift_0029f878(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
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
    sp = (sp) - (0x14u);
    r6 = r1;
    r5 = r2;
    r9 = 0x0u;
    r11 = _cfg_rd32((sp + 0x48u));
    r7 = _cfg_rd32((sp + 0x54u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r11)));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4cu));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x20u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    r10 = 0x0u;
    r8 = (~(0x0u));
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (Z) { goto L_0029f924; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029f8e4; }
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_0028d260(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
L_0029f8e4:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_0029f924; }
L_0029f8f0:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16s(r0);
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029f97c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_0029f984; }
    r0 = _cfg_rd32(sp);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0029f8f0; }
L_0029f924:;
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = (r4) + (r0);
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r4 = (r4) + (r0);
    if (N != V) { goto L_0029f99c; }
    r0 = _cfg_rd32((sp + 0x14u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r1 = r8;
    if (Z) { goto L_0029f98c; }
    r0 = __h18_call_00299558(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0029f994;
L_0029f97c:;
    r10 = 0x1u;
    goto L_0029f924;
L_0029f984:;
    r8 = r4;
    goto L_0029f924;
L_0029f98c:;
    /* nop/hint */
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
L_0029f994:;
    r9 = 0x1u;
    goto L_0029f9fc;
L_0029f99c:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029f9fc; }
    r0 = _cfg_rd32((r6 + 0xcu));
    r12 = _cfg_rd16((r6 + 0xau));
    r1 = _cfg_rd16((r6 + 0x8u));
    r6 = 0x0u;
    r2 = _cfg_rd16(r0);
    r0 = _cfg_rd16((r0 + 0x2u));
    r1 = (r1) | (r6);
    r3 = (r12 << 16u);
    r2 = (r2) | (r6);
    r1 = ((r1) & 0xFFFFu);
    r2 = ((r2) & 0xFFFFu);
    r1 = (r1) | (r3);
    r3 = _cfg_rd32((sp + 0x4cu));
    r12 = _cfg_rd32((sp + 0x58u));
    r2 = (r2) | ((r0 << 16u));
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r11);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = _cfg_rd32((sp + 0x14u));
    r3 = _cfg_rd32((sp + 0x20u));
    r0 = __h18_call_0026adcc(r0, r1, r2, r3);
    r9 = r0;
L_0029f9fc:;
    r0 = _cfg_rd32((sp + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029fa50; }
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_0029fa48; }
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z) { goto L_0029fa50; }
L_0029fa48:;
    r0 = 0x100016cu;
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
L_0029fa50:;
    r0 = _cfg_rd32((sp + 0x50u));
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    _cfg_wr8(r0, r1);
    sp = (sp) + (0x24u);
    r0 = r9;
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

extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_0022a094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022a094"); // 0x0022a094
extern "C" u32 __h18_call_0029fa74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fa74"); // 0x0029fa74
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002883bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002883bc"); // 0x002883bc
extern "C" u32 __h18_call_002a8a1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a1c"); // 0x002a8a1c
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_0029ed08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ed08"); // 0x0029ed08
extern "C" u32 __h18_call_0029d080(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d080"); // 0x0029d080
// DECOMP_FUNC(0x0029fcac, 512)
extern "C" u32 __h18_lift_0029fcac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fcac");
extern "C" u32 __h18_lift_0029fcac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 44u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, r5);
    _cfg_wr32(sp + 16u, r6);
    _cfg_wr32(sp + 20u, r7);
    _cfg_wr32(sp + 24u, r8);
    _cfg_wr32(sp + 28u, r9);
    _cfg_wr32(sp + 32u, r10);
    _cfg_wr32(sp + 36u, r11);
    _cfg_wr32(sp + 40u, lr);
    sp = (sp) - (0x6cu);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x30u), r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = r0;
    r10 = 0x0u;
    r0 = __h18_call_0022a094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r11 = (sp) + (0x8u); }
    if (!C || Z) { goto L_0029fea0; }
L_0029fcd8:;
    r0 = r10;
    r0 = __h18_call_0029fa74(r0, r1, r2, r3);
    r8 = r0; _cfg_logic_f(r8, N, Z);
    /* nop/hint */
    if (Z) { goto L_0029fe88; }
    r0 = _cfg_rd16((r8 + 0x1au));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16((r0 + 0x36u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029fd14; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029fe88; }
L_0029fd14:;
    r0 = _cfg_rd16((r4 + 0x34u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0029fd74; }
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0029fd50; }
    r0 = (r0 >> 1u);
    r1 = (sp) + (0x34u);
    r0 = __h18_call_002883bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029fe88; }
    r0 = _cfg_rd16((sp + 0x62u));
    _cfg_logic_f((r0) & (0xfcu), N, Z);
    if (Z) { goto L_0029fe88; }
    goto L_0029fd74;
L_0029fd50:;
    r0 = _cfg_rd16(r4);
    r1 = (sp) + (0x34u);
    r0 = __h18_call_002883bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029fe88; }
    r0 = _cfg_rd16((sp + 0x62u));
    _cfg_logic_f((r0) & (0xfcu), N, Z);
    if (Z) { goto L_0029fe88; }
L_0029fd74:;
    r0 = _cfg_rd16((r4 + 0x6u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0029fe88; }
    r1 = 0x0u;
    _cfg_wr32((sp + 0x8u), r1);
    r9 = r1;
    r7 = r1;
    _cfg_wr32((sp + 0xcu), r1);
    _cfg_wr32((sp + 0x10u), r1);
    _cfg_wr32((sp + 0x14u), r1);
    _cfg_wr32((sp + 0x18u), r1);
    _cfg_wr32((sp + 0x1cu), r1);
L_0029fda4:;
    r6 = (r8) + ((r7 << 1u));
    r0 = _cfg_rd16((r6 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029fe40; }
    r4 = 0x0u;
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0029fe14; }
L_0029fdc8:;
    r0 = (r5) + (r4);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r0 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0029fe00; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = _cfg_rd16((r6 + 0x2u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0029fe00; }
    r1 = (r11) + ((r7 << 1u));
    r0 = 0x1u;
    _cfg_wr16(r1, r0);
    goto L_0029fe38;
L_0029fe00:;
    r4 = (r4) + (0x1u);
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_0029fdc8; }
L_0029fe14:;
    r4 = (r11) + ((r7 << 1u));
    r0 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0029fe38; }
    r0 = _cfg_rd16((r6 + 0x2u));
    r0 = __h18_call_0029ed08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr16(r4, r0); }
L_0029fe38:;
    r0 = (r9) + (0x1u);
    r9 = ((r0) & 0xFFFFu);
L_0029fe40:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0xcu, N, Z, C, V);
    if (N != V) { goto L_0029fda4; }
    r2 = 0x1u;
    r1 = r9;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0029d080(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029fe88; }
    r0 = _cfg_rd32((sp + 0x30u));
    r1 = _cfg_rd32((sp + 0x30u));
    r2 = (r0) + (0x1u);
    r0 = _cfg_rd32((sp + 0x70u));
    r1 = (r0) + ((r1 << 1u));
    r0 = ((r2) & 0xFFFFu);
    _cfg_wr32((sp + 0x30u), r0);
    _cfg_wr16(r1, r10);
L_0029fe88:;
    r0 = (r10) + (0x1u);
    r10 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0022a094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    /* nop/hint */
    if (C && !Z) { goto L_0029fcd8; }
L_0029fea0:;
    r0 = _cfg_rd32((sp + 0x30u));
    sp = (sp) + (0x74u);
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


// DECOMP_FUNC(0x002a02c8, 372)
extern "C" u32 __h18_lift_002a02c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a02c8");
extern "C" u32 __h18_lift_002a02c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r7 = r0;
    r0 = 0x43dd68u;
    r5 = _cfg_rd32(r0);
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r6 = (r0) + (0x1cu);
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0xe8u);
    r10 = r0;
    r8 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r9 = r0;
    r4 = 0x3u;
    r0 = r8;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd8((r6 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a0338; }
    r0 = _cfg_rd8((r6 + 0x11u));
    r4 = 0x6u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a0338; }
    r0 = _cfg_rd8((r6 + 0x12u));
    r4 = 0xcu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0xeu; }
L_002a0338:;
    r1 = 0x1u;
    r0 = 0x0u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r1;
    r2 = 0x8u;
    r1 = r4;
    r0 = r10;
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r1 = (r9) + (r8);
    r0 = r10;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (!Z) { r7 = (~(0x0u)); }
    if (Z) { goto L_002a0428; }
L_002a0374:;
    r0 = (r5) + ((r4 << 1u));
    r0 = (r0) + (0x400u);
    _cfg_wr16((r0 + 0x38u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002a0374; }
    r6 = (r5) + (0x400u);
    _cfg_wr16((r6 + 0x76u), r7);
    _cfg_wr16((r6 + 0x72u), r7);
    _cfg_wr16((r6 + 0x74u), r7);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r4 = 0x0u;
L_002a03c0:;
    r0 = r10;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    /* nop */
    if (N == V) { goto L_002a03f8; }
    r1 = (r4) + (0xa9u);
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r5) + ((r4 << 1u));
    r1 = (r1) + (0x400u);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    _cfg_wr16((r1 + 0x38u), r0);
    if (N != V) { goto L_002a03c0; }
L_002a03f8:;
    r1 = 0x1f0u;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x76u), r0);
    r1 = 0x1eeu;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x72u), r0);
    r1 = 0x1efu;
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0x74u), r0);
L_002a0428:;
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x002a3438, 92)
extern "C" u32 __h18_lift_002a3438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a3438");
extern "C" u32 __h18_lift_002a3438(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a3490; }
    r1 = _cfg_rd32((r4 + 0x8u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a347c; }
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x8u), r5); }
    if (Z) { _cfg_wr32((r4 + 0xcu), r5); }
    if (Z) { goto L_002a347c; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x20" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x20u, r0, r1, r2, r3);
#endif

    r0 = r4;
    r0 = __h18_call_001596b0(r0, r1, r2, r3);
L_002a347c:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r4 = (r4 + 0x14u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a3490; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r5);
L_002a3490:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// End of Batch33 C source
