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

extern "C" u32 __h18_call_003c0a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003c0a90"); // 0x003c0a90
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450


extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4


extern "C" u32 __h18_call_0024ec64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024ec64"); // 0x0024ec64
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30


extern "C" u32 __h18_call_002487e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002487e4"); // 0x002487e4
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002b06a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b06a0"); // 0x002b06a0
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_0038a184(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038a184"); // 0x0038a184


extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_00288ad4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00288ad4"); // 0x00288ad4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc


extern "C" u32 __h18_call_00202950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("saveLoadUI_Calc"); // 0x00202950
extern "C" u32 __h18_call_00276580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276580"); // 0x00276580
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002c8b0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c8b0c"); // 0x002c8b0c
extern "C" u32 __h18_call_002d3e14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d3e14"); // 0x002d3e14
extern "C" u32 __h18_call_002dfcf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002dfcf4"); // 0x002dfcf4
extern "C" u32 __h18_call_002f3aac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f3aac"); // 0x002f3aac



extern "C" u32 __h18_call_001db718(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001db718"); // 0x001db718
extern "C" u32 __h18_call_00201040(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00201040"); // 0x00201040
extern "C" u32 __h18_call_00219ec8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00219ec8"); // 0x00219ec8
extern "C" u32 __h18_call_00220458(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00220458"); // 0x00220458
extern "C" u32 __h18_call_00245318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245318"); // 0x00245318
extern "C" u32 __h18_call_00245908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245908"); // 0x00245908
extern "C" u32 __h18_call_002459c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002459c0"); // 0x002459c0
extern "C" u32 __h18_call_002461ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002461ec"); // 0x002461ec
extern "C" u32 __h18_call_002462a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002462a0"); // 0x002462a0
extern "C" u32 __h18_call_00246554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00246554"); // 0x00246554
extern "C" u32 __h18_call_00246ea4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00246ea4"); // 0x00246ea4
extern "C" u32 __h18_call_00246f90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00246f90"); // 0x00246f90
extern "C" u32 __h18_call_0024c828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024c828"); // 0x0024c828
extern "C" u32 __h18_call_00250800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250800"); // 0x00250800
extern "C" u32 __h18_call_00250960(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250960"); // 0x00250960
extern "C" u32 __h18_call_002553ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002553ec"); // 0x002553ec
extern "C" u32 __h18_call_0025cc14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParts_func_0025cc14"); // 0x0025cc14
extern "C" u32 __h18_call_002631c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002631c0"); // 0x002631c0
extern "C" u32 __h18_call_00270298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270298"); // 0x00270298
extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_0028686c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0028686c"); // 0x0028686c
extern "C" u32 __h18_call_00286928(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00286928"); // 0x00286928
extern "C" u32 __h18_call_00289640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00289640"); // 0x00289640
extern "C" u32 __h18_call_002897fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002897fc"); // 0x002897fc
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002954cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002954cc"); // 0x002954cc
extern "C" u32 __h18_call_00296020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296020"); // 0x00296020
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee4c"); // 0x0029ee4c
extern "C" u32 __h18_call_002a65a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a65a8"); // 0x002a65a8
extern "C" u32 __h18_call_002a671c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a671c"); // 0x002a671c
extern "C" u32 __h18_call_002a691c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a691c"); // 0x002a691c
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002adb40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002adb40"); // 0x002adb40
extern "C" u32 __h18_call_002b8574(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b8574"); // 0x002b8574
extern "C" u32 __h18_call_002b91c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b91c4"); // 0x002b91c4
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002bf8d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf8d4"); // 0x002bf8d4
extern "C" u32 __h18_call_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0a6c"); // 0x002c0a6c
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c17d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c17d4"); // 0x002c17d4
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c2cf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2cf0"); // 0x002c2cf0
extern "C" u32 __h18_call_002c31bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31bc"); // 0x002c31bc
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c3714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c3714"); // 0x002c3714
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_0031dc4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdModel_func_0031dc4c"); // 0x0031dc4c
extern "C" u32 __h18_call_0031ec60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0031ec60"); // 0x0031ec60
extern "C" u32 __h18_call_00326bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00326bcc"); // 0x00326bcc
extern "C" u32 __h18_call_00326e04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00326e04"); // 0x00326e04
extern "C" u32 __h18_call_0032814c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0032814c"); // 0x0032814c
extern "C" u32 __h18_call_003550f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_003550f0"); // 0x003550f0


extern "C" u32 AsdList_func_002b2814(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2814
extern "C" u32 AsdMdlManager_func_002a135c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a135c
extern "C" u32 AsdMdlManager_func_002b2928(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2928
extern "C" u32 AsdModel_func_002a94e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a94e8
extern "C" u32 AsdModel_func_002b2b78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2b78
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 camp_func_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdac0
extern "C" u32 engine_func_00328bd4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00328bd4
extern "C" u32 engine_func_00328c0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00328c0c


extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_002465c0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002465c0
extern "C" u32 battle_func_00267f68(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00267f68
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 battle_func_003de7fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003de7fc
extern "C" u32 camp_func_0029c468(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029c468
extern "C" u32 camp_func_0029c49c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029c49c
extern "C" u32 camp_func_0029c68c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029c68c
extern "C" u32 camp_func_002a0640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0640
extern "C" u32 engine_func_0024736c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024736c
extern "C" u32 engine_func_00259510(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00259510
extern "C" u32 engine_func_0025c110(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025c110
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 func_00338294(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00338294
extern "C" u32 func_003946ac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003946ac
extern "C" u32 func_003af2d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003af2d0
extern "C" u32 script_vm_func_00242a80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00242a80
extern "C" u32 script_vm_func_0024c828(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024c828
extern "C" u32 script_vm_func_00255198(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00255198
extern "C" u32 script_vm_func_0026ca8c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026ca8c
extern "C" u32 script_vm_func_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027eb98
extern "C" u32 script_vm_func_00289924(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289924
extern "C" u32 script_vm_func_00295eac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00295eac
extern "C" u32 script_vm_func_002a755c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a755c
extern "C" u32 ui_func_002473ac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002473ac
extern "C" u32 ui_func_00282b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00282b94
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002d18c8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002d18c8


extern "C" void AsdMemory_func_002c23f8();
extern "C" void AsdModel_func_0031dc4c();
extern "C" void Tbb_GetPayloadData();
extern "C" void battle_func_00201040();
extern "C" void battle_func_00220458();
extern "C" void battle_func_002459c0();
extern "C" void battle_func_002461ec();
extern "C" void battle_func_00246ea4();
extern "C" void battle_func_00246f90();
extern "C" void battle_func_00250800();
extern "C" void battle_func_002553ec();
extern "C" void battle_func_002b087c();
extern "C" u32 battle_func_002bf41c(void* task);
extern "C" void battle_func_002bf8d4();
extern "C" void camp_func_0024ec64();
extern "C" void camp_func_002631c0();
extern "C" void camp_func_0029ee4c();
extern "C" void camp_func_002a89e4();
extern "C" void camp_func_002a8a08();
extern "C" void camp_func_002b9364();
extern "C" void camp_func_002bf030();
extern "C" void camp_func_002bf6d0();
extern "C" void camp_func_002c4450();
extern "C" void effParts_func_0025cc14();
extern "C" void engine_func_001db718();
extern "C" void engine_func_00219ec8();
extern "C" void engine_func_002487e4();
extern "C" uint32_t engine_func_00286928(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
extern "C" void engine_func_00289640();
extern "C" void engine_func_002a65a8();
extern "C" void engine_func_002a671c();
extern "C" void engine_func_002a691c();
extern "C" void engine_func_002b47cc();
extern "C" void engine_func_002c0bcc();
extern "C" void engine_func_002c2cf0();
extern "C" void engine_func_002c31bc();
extern "C" void engine_func_002c34a4();
extern "C" void engine_func_002c4b30();
extern "C" void engine_func_002c583c();
extern "C" void engine_func_002d3e14();
extern "C" void engine_func_00326bcc();
extern "C" void engine_func_00326e04();
extern "C" void engine_func_0032814c();
extern "C" void engine_func_0038a184();
extern "C" void func_00245318();
extern "C" void func_00245908();
extern "C" void func_00246554();
extern "C" void func_00250960();
extern "C" void func_0028686c();
extern "C" void func_00288ad4();
extern "C" void func_002b06a0();
extern "C" void func_002b8574();
extern "C" void func_002c3714();
extern "C" void func_002c8b0c();
extern "C" void func_002f3aac();
extern "C" void func_003c0a90();
extern "C" void nn_sdk_func_003550f0();
extern "C" void saveLoadUI_Calc();
extern "C" void script_vm_func_00270298();
extern "C" void script_vm_func_00276580();
extern "C" void script_vm_func_002897fc();
extern "C" void script_vm_func_002954cc();
extern "C" void script_vm_func_00296020();
extern "C" void script_vm_func_002b91c4();
extern "C" void script_vm_func_002c0ba8();
extern "C" void script_vm_func_002dfcf4();
extern "C" void ui_func_002462a0();
extern "C" u32 ui_func_002a63f8(u32 group, u32 subindex);
extern "C" u32 ui_func_002adb40(void* destination, const void* source);
extern "C" void ui_func_002c0a6c();
extern "C" u32 ui_func_002c17d4(u32 id);
extern "C" u64 ui_func_002c615c(u32 numerator, u32 denominator);

// DECOMP_FUNC(0x00300014, 280)
extern "C" u32 __h18_lift_00300014(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00300014");
extern "C" u32 __h18_lift_00300014(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0x54u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = __h18_call_00250960(r0, r1, r2, r3);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r4 + 0x8u));
    r1 = (r0) + (0x1c00u);
    r1 = (r1) + (0x298u);
    r0 = 0x1u;
    r1 = _cfg_rd32(r1);
    r3 = (r2) + ((r2 << 2u));
    r2 = (r3) + ((r2 << 6u));
    r7 = 0x0u;
    r2 = (r1) + ((r2 << 2u));
    r1 = (sp) + (0x48u);
    _cfg_wr32((sp + 0x44u), r0);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = (sp) + (0x3cu);
    _cfg_wr32((sp + 0x50u), r0);
    _cfg_wr32((sp + 0x34u), r7);
    _cfg_wr32((sp + 0x38u), r7);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = (sp) + (0x24u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = (r4) + (0x100u);
    _cfg_wr32((sp + 0x2cu), r7);
    _cfg_wr32((sp + 0x30u), r7);
    _cfg_wr32((sp + 0x14u), r7);
    _cfg_wr32((sp + 0x18u), r7);
    _cfg_wr32((sp + 0x1cu), r7);
    _cfg_wr32((sp + 0x20u), r7);
    r3 = _cfg_rd16s((r0 + 0xb6u));
    r0 = _cfg_rd16s((r0 + 0xb4u));
    r1 = (~(0x0u));
    r4 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32(sp, r5);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = 0x0u;
    r1 = r6;
    r0 = r3;
    r0 = __h18_call_002553ec(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = 0x1000185u;
    r1 = r6;
    r0 = r3;
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32((sp + 0x8u), r7);
    r0 = __h18_call_00250800(r0, r1, r2, r3);
    sp = (sp) + (0x54u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00300310, 100)
extern "C" u32 ui_func_00300310(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t3 = script_vm_func_0027eb98(t2, 0u, 0u, 0u);
    u32 t4 = ui_func_00282b94(t1, t0, 0u, 0u);
    u32 t5 = battle_func_002465c0(0x0u, t3, t4, 0u);
    u32 t6 = (t1 + 0x4000u);
    u32 t7 = (t6 + 0x4a0u);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u32*>(t7));
    u32 t9 = (t8 | 0x10000u);
    *reinterpret_cast<u32*>(t7) = static_cast<u32>(t9);
    return 0x1u;
}

// DECOMP_FUNC(0x00300374, 328)
extern "C" u32 __h18_lift_00300374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00300374");
extern "C" u32 __h18_lift_00300374(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    sp = (sp) - (0xcu);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x2u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r8 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r4 = r0;
    r9 = 0x1u;
    if (Z) { goto L_0030043c; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (Z) { goto L_00300460; }
    r0 = r5;
    r0 = __h18_call_00246554(r0, r1, r2, r3);
    r1 = r0;
    r3 = (~(0x0u));
    r2 = 0x2u;
    r0 = 0x0u;
    r0 = __h18_call_002462a0(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x10000u), N, Z);
    if (Z) { goto L_00300460; }
    r0 = 0x4u;
    r4 = (r4) + (0x1c00u);
    r4 = (r4) + (0x298u);
    _cfg_wr32(sp, r0);
    r1 = 0x0u;
    r3 = _cfg_rd32(r4);
    r2 = r8;
    r0 = r1;
    r0 = __h18_call_002461ec(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = 0x10001eau;
    r1 = r8;
    r0 = r3;
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r9);
    _cfg_wr32((sp + 0x8u), r6);
    r0 = __h18_call_00250800(r0, r1, r2, r3);
    goto L_003004a0;
L_0030043c:;
    r4 = 0x1e98u;
    r3 = ((r5) >= 32u ? 0u : ((r9) << ((r5) & 31u)));
    r1 = r8;
    r2 = _cfg_rd32((r4 + r0));
    r0 = 0x0u;
    r0 = __h18_call_00246ea4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003004a0;
L_00300460:;
    r4 = (r4) + (0x1c00u);
    r4 = (r4) + (0x298u);
    r3 = ((r5) >= 32u ? 0u : ((r9) << ((r5) & 31u)));
    _cfg_wr32(sp, r9);
    r2 = _cfg_rd32(r4);
    r1 = r8;
    r0 = 0x0u;
    r0 = __h18_call_00246f90(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = 0x10001bdu;
    r1 = r8;
    r0 = r3;
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32((sp + 0x8u), r6);
    r0 = __h18_call_00250800(r0, r1, r2, r3);
L_003004a0:;
    sp = (sp) + (0xcu);
    r0 = 0x1u;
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

// DECOMP_FUNC(0x00302458, 60)
extern "C" u32 engine_func_00302458(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (0x4ea7d4u + 0x14u);
    *reinterpret_cast<u32*>(0x4ea7d4u) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>(t0) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((0x4ea7d4u + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t0 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((0x4ea7d4u + 0x8u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t0 + 0x8u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((0x4ea7d4u + 0xcu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t0 + 0xcu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((0x4ea7d4u + 0x10u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t0 + 0x10u)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00303aac, 28)
extern "C" u32 func_00303aac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x3cu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x472560u));
    *reinterpret_cast<u32*>((t1 + 0x50u)) = static_cast<u32>(t2);
    return t1;
}

// DECOMP_FUNC(0x00304128, 28)
extern "C" u32 func_00304128(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x3cu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x472560u));
    *reinterpret_cast<u32*>((t1 + 0x50u)) = static_cast<u32>(t2);
    return t1;
}

// DECOMP_FUNC(0x00306500, 160)
extern "C" u32 __h18_lift_00306500(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonWind_func_00306500");
extern "C" u32 __h18_lift_00306500(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0xcu;
    r6 = _cfg_rd32((r0 + 0x3cu));
    r0 = (r0 + 0x3cu);
    sp = (sp) - (0x8u);
    r4 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x38u));
    r2 = (r0) + ((r0 << 1u));
    r0 = (r2) + ((r0 << 3u));
    r5 = (r1) + ((r0 << 2u));
    r1 = 0x411u;
    r0 = 0x4102fcu;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0xcu);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x8u), r0);
    r1 = _cfg_rd32((r4 + 0x8cu));
    r5 = r0;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!C || Z) { r1 = 0x3u; }
    _cfg_wr32((r4 + 0x8cu), r1);
    r0 = _cfg_rd32((r6 + 0x4u));
    r0 = __h18_call_00219ec8(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r5 + 0x4u), r1);
    r0 = r5;
    r1 = r4;
    r0 = __h18_call_00326bcc(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00307340, 152)
extern "C" u32 __h18_lift_00307340(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonWind_func_00307340");
extern "C" u32 __h18_lift_00307340(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0xcu;
    r6 = _cfg_rd32((r0 + 0x3cu));
    r0 = (r0 + 0x3cu);
    sp = (sp) - (0x8u);
    r4 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x38u));
    r0 = (r0) + ((r0 << 1u));
    r5 = (r1) + ((r0 << 4u));
    r0 = 0x4102fcu;
    r1 = 0x5au;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0xcu);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x8u), r0);
    r1 = _cfg_rd32((r4 + 0x8cu));
    r5 = r0;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!C || Z) { r1 = 0x3u; }
    _cfg_wr32((r4 + 0x8cu), r1);
    r0 = _cfg_rd32((r6 + 0x4u));
    r0 = __h18_call_00219ec8(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r5 + 0x4u), r1);
    r0 = r5;
    r1 = r4;
    r0 = __h18_call_00326e04(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030947c, 252)
extern "C" u32 __h18_lift_0030947c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0030947c");
extern "C" u32 __h18_lift_0030947c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x1u;
    r6 = 0x432cc8u;
    r4 = _cfg_rd32(r6);
    s[0] = _cfg_rd32((r4 + 0x64u));
    s[1] = _cfg_rd32((r4 + 0x148u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { _cfg_wr8((r4 + 0x128u), r5); }
    if (!C) { _cfg_wr8((r4 + 0x75cu), r5); }
    if (!C) { goto L_003094ec; }
    r1 = _cfg_rd32((r4 + 0x758u));
    r0 = 0x0u;
    r2 = 0xcu;
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x758u), r1);
L_003094bc:;
    r1 = (r4) + ((r0 << 3u));
    s[1] = _cfg_rd32((r4 + 0x150u));
    s[0] = _cfg_rd32((r1 + 0xcu));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0xcu), s[0]);
    s[1] = _cfg_rd32((r4 + 0x150u));
    s[0] = _cfg_rd32((r1 + 0x6cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x6cu), s[0]);
    if (!Z) { goto L_003094bc; }
L_003094ec:;
    r0 = 0x9u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00309514; }
    r0 = 0x6u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00309530; }
L_00309514:;
    r0 = _cfg_rd8((r4 + 0x128u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00309530; }
    r0 = 0x565u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x128u), r5); }
L_00309530:;
    r0 = _cfg_rd8((r4 + 0x75cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8((r4 + 0x128u));
    if (Z) { goto L_00309558; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00309554; }
    r1 = _cfg_rd32(r6);
    r0 = 0x6u;
    _cfg_wr32((r1 + 0x14cu), r0);
L_00309554:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00309558:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00309554; }
    r1 = _cfg_rd32(r6);
    r0 = 0x3u;
    _cfg_wr32((r1 + 0x14cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00309a24, 320)
extern "C" u32 __h18_lift_00309a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00309a24");
extern "C" u32 __h18_lift_00309a24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r4 = r2;
    r5 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    r0 = (sp) + (0x28u);
    s[16] = _cfg_rd32((sp + 0x30u));
    { u32 _b = r0;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r0 = (r6) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_00309b4c; }
    r0 = (r6) & (0x3fc00u);
    r1 = (((r0 >> 10u)) >= 32u ? 0u : ((r1) >> (((r0 >> 10u)) & 31u)));
    r0 = (((r6 << 22u)) >= 32u ? 0u : ((r0) << (((r6 << 22u)) & 31u)));
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    r0 = (((r0 >> 22u)) >= 32u ? 0u : ((r0) >> (((r0 >> 22u)) & 31u)));
    if (!Z) { goto L_00309ab4; }
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N != V) { goto L_00309ab4; }
    (void)_cfg_sub_f(r0, 0xb3u, N, Z, C, V);
    r2 = r0;
    if (!Z && (N == V)) { goto L_00309ab4; }
    (void)_cfg_sub_f(r2, 0x82u, N, Z, C, V);
    if (N == V) { goto L_00309b4c; }
L_00309a84:;
    _cfg_wr32(sp, s[16]);
    r3 = r8;
    r2 = r7;
    r0 = r4;
    r1 = r5;
    r0 = __h18_call_001db718(r0, r1, r2, r3);
    r6 = r0;
    /* nop */
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00309b4c;
L_00309ab4:;
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_00309af4; }
    (void)_cfg_sub_f(r0, 0x154u, N, Z, C, V);
    if (N != V) { goto L_00309af4; }
    (void)_cfg_sub_f(r0, 0x168u, N, Z, C, V);
    if (N == V) { goto L_00309af4; }
    r0 = r4;
    r1 = r3;
    r0 = __h18_call_003550f0(r0, r1, r2, r3);
    r6 = r0;
    /* nop */
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    r0 = (r6) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    /* nop */
    if (N) { goto L_00309b4c; }
    goto L_00309a84;
L_00309af4:;
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_00309b10; }
    (void)_cfg_sub_f(r0, 0x168u, N, Z, C, V);
    if (N != V) { goto L_00309b10; }
    r3 = 0x185u;
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (Z || (N != V)) { goto L_00309b4c; }
L_00309b10:;
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_00309b4c; }
    r2 = 0x186u;
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x190u, N, Z, C, V); }
    if (N == V) { goto L_00309b4c; }
    r0 = r4;
    r1 = r5;
    r0 = __h18_call_003550f0(r0, r1, r2, r3);
    r6 = r0;
    /* nop */
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    r0 = (r6) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    /* nop */
    if (!N) { goto L_00309a84; }
L_00309b4c:;
    sp = (sp) + (0x8u);
    r0 = r6;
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

// DECOMP_FUNC(0x00309b64, 40)
extern "C" u32 engine_func_00309b64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dfc0u));
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x5ecu)));
    u32 t2 = (t1 == 0x5u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x5u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x0030a09c, 28)
extern "C" u32 func_0030a09c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x3u));
    u32 t1 = (t0 + (a0 << 0x5u));
    u32 t2 = (0x478000u + (t1 << 0x3u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x28u)));
    return t3;
}

// DECOMP_FUNC(0x0030a428, 112)
extern "C" u32 __h18_lift_0030a428(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030a428");
extern "C" u32 __h18_lift_0030a428(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r0);
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = (~(0x0u));
    r3 = 0x1u;
    _cfg_wr32(sp, r0);
    r2 = r3;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_002bf8d4(r0, r1, r2, r3);
    r0 = 0x522u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030a488; }
    r0 = 0x43e068u;
    r1 = 0x1u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r5);
    _cfg_wr32((r0 + 0x8u), r1);
L_0030a488:;
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030a6f4, 292)
extern "C" u32 __h18_lift_0030a6f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0030a6f4");
extern "C" u32 __h18_lift_0030a6f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = r0;
    r0 = 0x3e8u;
    r4 = _cfg_rd8s((r2 + 0x4u));
    r6 = _cfg_rd8s((r2 + 0x5u));
    r12 = (r0) + (0x12cu);
    r8 = (r4) - (0x30u);
    r7 = _cfg_rd8s((r2 + 0x6u));
    r0 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r8))) * (static_cast<s32>(static_cast<s16>(r0))));
    r8 = (r6) + ((r6 << 3u));
    r6 = (r8) + ((r6 << 4u));
    r7 = (r7) + ((r7 << 2u));
    r0 = (r0) + ((r6 << 2u));
    r5 = _cfg_rd8s((r2 + 0x7u));
    r4 = _cfg_rd8((r2 + 0xau));
    r0 = (r0) - (0x12c0u);
    r0 = (r0) + ((r7 << 1u));
    r0 = (r0) - (0x210u);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r0 = (r0) + (r5);
    if (Z) { goto L_0030a7f0; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0030a7e8; }
    r4 = _cfg_rd16((r2 + 0x8u));
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    r12 = (r4) + (r2);
    r2 = _cfg_rd32((r2 + 0xcu));
    if (N == V) { r5 = (r12) + (0xf0u); }
    if (N != V) { r5 = (r12) + (0xd8u); }
    r12 = 0x44cu;
    if (N == V) { r2 = (r2) - (0xf0u); }
    if (N != V) { r2 = (r2) - (0xd8u); }
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    if (N != V) { goto L_0030a78c; }
    (void)_cfg_sub_f(r0, 0x4b0u, N, Z, C, V);
    r5 = (r5) + (0x4u);
    if (N == V) { r2 = (r2) - (0x4u); }
L_0030a78c:;
    r0 = 0x0u;
    r6 = (((r2 >> 5u)) >= 32u ? 0u : ((r6) >> (((r2 >> 5u)) & 31u)));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r4 = r0;
    if (Z || (N != V)) { goto L_0030a7e8; }
L_0030a7a0:;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_0030a7e8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = _cfg_rd32((r5 + (r4 << 5u))); }
    r2 = 0x0u;
    if (Z || (N != V)) { goto L_0030a7d0; }
L_0030a7b8:;
    r7 = _cfg_rd32((r3 + (r2 << 2u)));
    (void)_cfg_sub_f(r7, r12, N, Z, C, V);
    if (Z) { goto L_0030a7dc; }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0030a7b8; }
L_0030a7d0:;
    r2 = _cfg_rd32((r5 + (r4 << 5u)));
    _cfg_wr32((r3 + (r0 << 2u)), r2);
    r0 = (r0) + (0x1u);
L_0030a7dc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_0030a7a0; }
L_0030a7e8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 20u;
    return r0;
L_0030a7f0:;
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    r0 = _cfg_rd16((r2 + 0x8u));
    r0 = (r0) + (r2);
    if (N == V) { r0 = _cfg_rd32((r0 + 0x18u)); }
    if (N != V) { r0 = _cfg_rd32(r0); }
    _cfg_wr32(r3, r0);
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

// DECOMP_FUNC(0x0030a9a4, 120)
extern "C" u32 __h18_lift_0030a9a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0030a9a4");
extern "C" u32 __h18_lift_0030a9a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r0 = r1;
    r0 = __h18_call_00202950(r0, r1, r2, r3);
    r0 = 0x44de28u;
    r5 = 0x0u;
    r6 = 0x1u;
    r1 = 0x3u;
    r4 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0x14u), r5);
    _cfg_wr8(r0, r5);
    _cfg_wr8((r0 + 0x1u), r5);
    _cfg_wr8((r4 + 0x49u), r5);
    r0 = 0x36u;
    _cfg_wr8((r4 + 0x379u), r6);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x8u));
    r2 = 0x9u;
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x38u), s[0]);
    r0 = _cfg_rd16s((r0 + 0xau));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x3cu), s[0]);
    _cfg_wr8((r4 + 0x49u), r5);
    _cfg_wr32((r4 + 0x34u), r6);
    r4 = (r4 + 0x34u);
    _cfg_wr32((r4 + 0x1cu), r2);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030aa1c, 124)
extern "C" u32 __h18_lift_0030aa1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0030aa1c");
extern "C" u32 __h18_lift_0030aa1c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_00202950(r0, r1, r2, r3);
    r0 = 0x44de28u;
    r6 = 0x0u;
    r7 = 0x1u;
    r1 = 0x2u;
    r4 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0x14u), r6);
    _cfg_wr8(r0, r6);
    _cfg_wr8((r0 + 0x1u), r6);
    _cfg_wr8((r4 + 0x49u), r7);
    r0 = 0x36u;
    _cfg_wr8((r4 + 0x379u), r5);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x8u));
    r2 = 0x8u;
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x38u), s[0]);
    r0 = _cfg_rd16s((r0 + 0xau));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x3cu), s[0]);
    _cfg_wr8((r4 + 0x49u), r7);
    _cfg_wr32((r4 + 0x34u), r6);
    r4 = (r4 + 0x34u);
    _cfg_wr32((r4 + 0x1cu), r2);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030ade8, 68)
extern "C" u32 camp_func_0030ade8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = camp_func_0029c49c(t0, 0u, 0u, 0u);
    u32 t2 = camp_func_0029c468(t1, t0, 0x0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(0x439ca8u));
    u32 t4 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b254, 84)
extern "C" u32 __h18_lift_0030b254(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0030b254");
extern "C" u32 __h18_lift_0030b254(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x20u));
    r1 = r4;
    r0 = __h18_call_002459c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030b294; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0030b294:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030b2a8, 84)
extern "C" u32 __h18_lift_0030b2a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0030b2a8");
extern "C" u32 __h18_lift_0030b2a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x20u));
    r1 = r4;
    r0 = __h18_call_00245908(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030b2e8; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0030b2e8:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030b468, 40)
extern "C" u32 engine_func_0030b468(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>((0x49c0u + t1)) = static_cast<u32>(t0);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b490, 76)
extern "C" u32 __h18_lift_0030b490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030b490");
extern "C" u32 __h18_lift_0030b490(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { r2 = 0x7u; }
    if (Z) { goto L_0030b4c0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r2 = 0xau; }
    if (Z) { goto L_0030b4c0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r2 = 0xbu; }
L_0030b4c0:;
    r0 = 0x43427cu;
    r1 = 0x1au;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0024c828(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030b4dc, 44)
extern "C" u32 engine_func_0030b4dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x15u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b508, 44)
extern "C" u32 engine_func_0030b508(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x16u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b790, 88)
extern "C" u32 engine_func_0030b790(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0027eb98(t1, 0u, 0u, 0u);
    u32 t3 = ui_func_00293c98(t2, 0u, 0u, 0u);
    u32 t4 = (t0 + (t0 << 0x2u));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((0x1e98u + t3)));
    u32 t6 = (t4 + (t0 << 0x6u));
    u32 t7 = (t5 + (t6 << 0x2u));
    u32 t8 = battle_func_003de7fc(0x0u, t2, t7, 0x1u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b96c, 52)
extern "C" u32 camp_func_0030b96c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_0029c68c(a0, a1, a2, a3);
    if (t0 == 0x1u) {
        u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434228u));
        u32 t2 = script_vm_func_00295eac(t1, 0u, 0u, 0u);
        *reinterpret_cast<u32*>(0x434228u) = static_cast<u32>(0x0u);
    }
    return t0;
}

// DECOMP_FUNC(0x0030b9a0, 448)
extern "C" u32 __h18_lift_0030b9a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0030b9a0");
extern "C" u32 __h18_lift_0030b9a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x1cu);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r8 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x14u), r0);
    r0 = 0x2u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x18u), r0);
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r10 = 0x1u;
    r1 = ((r8) >= 32u ? 0u : ((r10) << ((r8) & 31u)));
    r4 = 0x0u;
    r7 = (r0) + (0x1c00u);
    r11 = 0x4u;
    r9 = r4;
    r6 = (r0) + (0x1fc0u);
    r7 = (r7) + (0x298u);
    _cfg_wr32((sp + 0x10u), r1);
L_0030ba04:;
    r0 = _cfg_rd32(r6);
    r1 = (r4) + ((r4 << 4u));
    r1 = (r1) + ((r4 << 6u));
    r5 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0030bb3c; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_0030bb3c; }
    r0 = _cfg_rd16s((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0030bb3c; }
    r1 = _cfg_rd32((sp + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030bac8; }
    r0 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030baf4; }
    r0 = r8;
    r0 = __h18_call_00246554(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = (~(0x0u));
    r2 = 0x2u;
    r0 = __h18_call_002462a0(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x10000u), N, Z);
    /* nop */
    if (Z) { goto L_0030baf4; }
    _cfg_wr32(sp, r11);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd32(r7);
    r2 = (r0) + ((r0 << 2u));
    r0 = (r2) + ((r0 << 6u));
    r2 = _cfg_rd32((sp + 0xcu));
    r3 = (r1) + ((r0 << 2u));
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002461ec(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = 0x10001eau;
    r1 = _cfg_rd32((sp + 0xcu));
    r0 = r3;
    _cfg_wr32((sp + 0x4u), r9);
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x8u), r9);
    r0 = __h18_call_00250800(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0030bb3c;
L_0030bac8:;
    r1 = _cfg_rd32(r7);
    r2 = (r0) + ((r0 << 2u));
    r0 = (r2) + ((r0 << 6u));
    r5 = (sp) + (0xcu);
    r2 = (r1) + ((r0 << 2u));
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x0u;
    r0 = __h18_call_00246ea4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0030bb3c;
L_0030baf4:;
    _cfg_wr32(sp, r10);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd32(r7);
    r12 = (sp) + (0xcu);
    r2 = (r0) + ((r0 << 2u));
    r0 = (r2) + ((r0 << 6u));
    r2 = (r1) + ((r0 << 2u));
    { u32 _b = r12;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x0u;
    r0 = __h18_call_00246f90(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = 0x10001bdu;
    r1 = _cfg_rd32((sp + 0xcu));
    r0 = r3;
    _cfg_wr32(sp, r9);
    _cfg_wr32((sp + 0x4u), r9);
    _cfg_wr32((sp + 0x8u), r9);
    r0 = __h18_call_00250800(r0, r1, r2, r3);
L_0030bb3c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0030ba04; }
    sp = (sp) + (0x1cu);
    r0 = 0x1u;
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

// DECOMP_FUNC(0x0030bc5c, 88)
extern "C" u32 __h18_lift_0030bc5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0030bc5c");
extern "C" u32 __h18_lift_0030bc5c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x43daa8u;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0030bca0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030bc94; }
    r0 = 0x126u;
    r0 = _cfg_rd16((r0 + r1));
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    goto L_0030bca4;
L_0030bc94:;
    /* nop */
    r0 = __h18_call_002631c0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
L_0030bca0:;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
L_0030bca4:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030bf38, 240)
extern "C" u32 __h18_lift_0030bf38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030bf38");
extern "C" u32 __h18_lift_0030bf38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, r5);
    _cfg_wr32(sp + 16u, r6);
    _cfg_wr32(sp + 20u, r7);
    _cfg_wr32(sp + 24u, r8);
    _cfg_wr32(sp + 28u, r9);
    _cfg_wr32(sp + 32u, r10);
    _cfg_wr32(sp + 36u, r11);
    _cfg_wr32(sp + 40u, r12);
    _cfg_wr32(sp + 44u, lr);
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r9 = r0;
    r0 = 0x402688u;
    r5 = 0x0u;
    r6 = r5;
    r4 = r5;
    { u32 _a = (r0 + 0x8u); r10 = _cfg_rd32(_a); r11 = _cfg_rd32(_a + 4u); }
L_0030bf70:;
    r7 = (r8) + ((r4 << 1u));
    r0 = r5;
    r1 = _cfg_rd16s((r7 + 0x74u));
    r1 = _cfg_asr32(r1, 10u);
    r0 = __h18_call_00288ad4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0030bf9c; }
    r0 = _cfg_rd16s((r7 + 0x74u));
    r10 = r4;
    r5 = _cfg_asr32(r0, 10u);
L_0030bf9c:;
    r7 = (r9) + ((r4 << 1u));
    r0 = r6;
    r1 = _cfg_rd16s((r7 + 0x74u));
    r1 = _cfg_asr32(r1, 10u);
    r0 = __h18_call_00288ad4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0030bfc8; }
    r0 = _cfg_rd16s((r7 + 0x74u));
    r11 = r4;
    r6 = _cfg_asr32(r0, 10u);
L_0030bfc8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0030bf70; }
    r0 = _cfg_sub_f(r11, r10, N, Z, C, V);
    if (!Z) { goto L_0030c01c; }
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_00288ad4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0030c01c; }
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x98u));
    r1 = _cfg_rd16((r4 + 0x98u));
    r0 = (r0) - (r1);
L_0030c01c:;
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x0030ed48, 16)
extern "C" s32 func_0030ed48() {
    return *reinterpret_cast<const s8*>(0x4724c8u);
}

// DECOMP_FUNC(0x0030ee2c, 24)
extern "C" u32 __h18_lift_0030ee2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030ee2c");
extern "C" u32 __h18_lift_0030ee2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4724c8u;
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x4u), s[0]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030ee44, 24)
extern "C" u32 __h18_lift_0030ee44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030ee44");
extern "C" u32 __h18_lift_0030ee44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4724c8u;
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030f534, 36)
extern "C" u32 __h18_lift_0030f534(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0030f534");
extern "C" u32 __h18_lift_0030f534(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447600u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030f6fc, 44)
extern "C" u32 camp_func_0030f6fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x23u, 0x5u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x40cu)));
    u32 t4 = (t1 + t3);
    return t4;
}

// DECOMP_FUNC(0x0030f728, 56)
extern "C" u32 engine_func_0030f728(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2du, 0x2u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = engine_func_0025c110(t2, 0x25u, 0x2u, 0u);
    u32 t4 = (t3 + t1);
    return t4;
}

// DECOMP_FUNC(0x003100e4, 64)
extern "C" u32 __h18_lift_003100e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003100e4");
extern "C" u32 __h18_lift_003100e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = __h18_call_002897fc(r0, r1, r2, r3);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_00310118; }
    r0 = 0x432fc8u;
    r1 = 0x1u;
    r0 = _cfg_rd32(r0);
    _cfg_wr8((r0 + 0xc0u), r1);
L_00310118:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003106dc, 72)
extern "C" u32 engine_func_003106dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43daf8u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    u32 t2 = engine_func_002c4360(t1, a1, a2, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xcu)));
    u32 t4 = engine_func_002c4360(t3, 0u, 0u, 0u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t6 = script_vm_func_002a755c(t5, 0u, 0u, 0u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t8 = battle_func_002c45b8(t7, 0x0u, 0u, 0u);
    u32 t9 = engine_func_002c4360(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x43daf8u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00310768, 44)
extern "C" u32 __h18_lift_00310768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00310768");
extern "C" u32 __h18_lift_00310768(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    r1 = (~(0x1u));
    r2 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r2 + 0xa38u), r1);
    r2 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r2 + 0xa38u), r1);
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r0 + 0xa38u), r1);
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00310840, 32)
extern "C" u32 __h18_lift_00310840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00310840");
extern "C" u32 __h18_lift_00310840(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd8((r0 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003108e8, 44)
extern "C" u32 __h18_lift_003108e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003108e8");
extern "C" u32 __h18_lift_003108e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    _cfg_wr8((r4 + 0x34u), r0);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00310b24, 76)
extern "C" u32 __h18_lift_00310b24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00310b24");
extern "C" u32 __h18_lift_00310b24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x4332a0u;
L_00310b34:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r0) + ((r4 << 4u));
    r5 = (r6) + ((r0 << 2u));
    r0 = _cfg_rd8((r5 + 0x4au));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r5); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00310b5c; }
    r0 = __h18_call_002c0a6c(r0, r1, r2, r3);
    _cfg_wr32(r5, r7);
L_00310b5c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x1au, N, Z, C, V);
    if (!C) { goto L_00310b34; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003110ac, 172)
extern "C" u32 __h18_lift_003110ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003110ac");
extern "C" u32 __h18_lift_003110ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x447518u;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003110dc; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003110fc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00311114; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0031114c; }
    goto L_00311128;
L_003110dc:;
    /* nop/hint */
    r0 = __h18_call_00276580(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002dfcf4(r0, r1, r2, r3);
    r0 = 0x1u;
L_003110f4:;
    _cfg_wr32((r4 + 0x8u), r0);
    goto L_0031114c;
L_003110fc:;
    /* nop/hint */
    r0 = __h18_call_002f3aac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (!Z) { goto L_003110f4; }
    goto L_0031114c;
L_00311114:;
    /* nop/hint */
    r0 = __h18_call_002c8b0c(r0, r1, r2, r3);
    r0 = 0x3u;
    _cfg_wr32((r4 + 0x8u), r0);
    goto L_0031114c;
L_00311128:;
    /* nop/hint */
    r0 = __h18_call_002d3e14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0031114c; }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0031114c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00311280, 36)
extern "C" u32 camp_func_00311280(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dcf0u));
    if (t0 == 0x0u) return t0;
    u32 t1 = (t0 + 0x600u);
    *reinterpret_cast<u16*>((t1 + 0xbcu)) = static_cast<u16>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x003115f8, 32)
extern "C" u32 script_vm_func_003115f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = (t1 == 0x0u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x0u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x00312148, 100)
extern "C" u32 __h18_lift_00312148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00312148");
extern "C" u32 __h18_lift_00312148(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z) { r4 = 0x7u; }
    if (Z) { goto L_00312178; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r4 = 0xau; }
    if (Z) { goto L_00312178; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r4 = 0xbu; }
L_00312178:;
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x20u));
    r0 = (r0) + ((r4 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
    if (N != V) { r0 = 0x0u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00312b8c, 76)
extern "C" u32 __h18_lift_00312b8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00312b8c");
extern "C" u32 __h18_lift_00312b8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x44a0u;
    r1 = _cfg_rd32((r1 + r0));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_00312bcc; }
    r4 = _cfg_rd16((r0 + 0xf2u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00312bcc; }
    r0 = r4;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00312bcc; }
    r1 = 0x3u;
    r0 = r4;
    r0 = __h18_call_002954cc(r0, r1, r2, r3);
L_00312bcc:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00312f78, 580)
extern "C" u32 __h18_lift_00312f78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00312f78");
extern "C" u32 __h18_lift_00312f78(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0x6u;
    r0 = __h18_call_00245318(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0x7u;
    r0 = __h18_call_00245318(r0, r1, r2, r3);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = (r0) + ((r5 << 3u));
    r0 = sp;
    r0 = __h18_call_002adb40(r0, r1, r2, r3);
    r0 = (r6) + ((r5 << 3u));
    r4 = 0x0u;
    r1 = _cfg_rd16(r0);
    r8 = r4;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16(sp, r8); }
    r1 = _cfg_rd16((r0 + 0x2u));
    if (!Z) { r4 = _cfg_rd16(sp); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16((sp + 0x2u)); }
    if (Z) { _cfg_wr16((sp + 0x2u), r8); }
    if (!Z) { r4 = (r4) + (r1); }
    r1 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16((sp + 0x4u)); }
    if (Z) { _cfg_wr16((sp + 0x4u), r8); }
    r0 = _cfg_rd16((r0 + 0x6u));
    if (!Z) { r4 = (r4) + (r1); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((sp + 0x6u)); }
    if (Z) { _cfg_wr16((sp + 0x6u), r8); }
    if (!Z) { r4 = (r4) + (r0); }
    r0 = _cfg_rd16(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = r8; }
    if (Z) { goto L_0031304c; }
    r1 = 0x64u;
    r0 = (r0) * (r1);
    r1 = r4;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r5 = r0;
L_0031304c:;
    r0 = _cfg_rd16((sp + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r6 = r8; }
    if (Z) { goto L_00313070; }
    r1 = 0x64u;
    r0 = (r0) * (r1);
    r1 = r4;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r6 = r0;
L_00313070:;
    r0 = _cfg_rd16((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = r8; }
    if (Z) { goto L_00313094; }
    r1 = 0x64u;
    r0 = (r0) * (r1);
    r1 = r4;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r7 = r0;
L_00313094:;
    r0 = _cfg_rd16((sp + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = r8; }
    if (Z) { goto L_003130b8; }
    r1 = 0x64u;
    r0 = (r0) * (r1);
    r1 = r4;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r4 = r0;
L_003130b8:;
    r8 = (r6) + (r5);
    r9 = (r7) + (r8);
    r10 = (r4) + (r9);
    r0 = (r10) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = r0;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { (void)_cfg_sub_f(r5, r1, N, Z, C, V); }
    r0 = (~(0x0u));
    if (!Z && (N == V)) { r0 = 0x1u; }
    if (!Z && (N == V)) { goto L_00313114; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { (void)_cfg_sub_f(r8, r1, N, Z, C, V); }
    if (!Z && (N == V)) { r0 = 0x2u; }
    if (!Z && (N == V)) { goto L_00313114; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { (void)_cfg_sub_f(r9, r1, N, Z, C, V); }
    if (!Z && (N == V)) { r0 = 0x3u; }
    if (!Z && (N == V)) { goto L_00313114; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { (void)_cfg_sub_f(r10, r1, N, Z, C, V); }
    if (!Z && (N == V)) { r0 = 0x4u; }
L_00313114:;
    /* nop */
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    r12 = (r0) + (0x5400u);
    r12 = (r12) + (0x358u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r4 = _cfg_rd32(r12);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003131b0; }
    r3 = 0x0u;
    r1 = (r4) & (0x1u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r2 = r3;
    if (!Z) { goto L_00313160; }
    r5 = 0x5778u;
    r3 = 0x1u;
    _cfg_wr8((r5 + r0), r2);
L_00313160:;
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_003131b0; }
L_00313168:;
    r5 = (r3) + ((r3 << 1u));
    r5 = (r5) + ((r3 << 3u));
    r4 = (r3) + (0x1u);
    r5 = (r0) + ((r5 << 2u));
    r3 = (r4) + ((r4 << 1u));
    r3 = (r3) + ((r4 << 3u));
    r5 = (r5) + (0x5400u);
    r3 = (r0) + ((r3 << 2u));
    r5 = (r5) + (0x378u);
    r3 = (r3) + (0x5400u);
    r3 = (r3) + (0x378u);
    _cfg_wr8(r5, r2);
    _cfg_wr8(r3, r2);
    r3 = (r4) + (0x1u);
    r4 = _cfg_rd32(r12);
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00313168; }
L_003131b0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003131bc, 44)
extern "C" u32 __h18_lift_003131bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003131bc");
extern "C" u32 __h18_lift_003131bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x434210u;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003131dc; }
    r1 = _cfg_rd32((r1 + 0x2f8u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_003131e0; }
L_003131dc:;
    r0 = 0x0u;
L_003131e0:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003165fc, 156)
extern "C" u32 __h18_lift_003165fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonWind_func_003165fc");
extern "C" u32 __h18_lift_003165fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0xcu;
    r6 = _cfg_rd32((r0 + 0x3cu));
    r0 = (r0 + 0x3cu);
    sp = (sp) - (0x8u);
    r4 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x38u));
    r0 = (r0) + ((r0 << 1u));
    r5 = (r1) + ((r0 << 4u));
    r1 = 0x22eu;
    r0 = 0x4102fcu;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0xcu);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x8u), r0);
    r1 = _cfg_rd32((r4 + 0x8cu));
    r5 = r0;
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!C || Z) { r1 = 0x3u; }
    _cfg_wr32((r4 + 0x8cu), r1);
    r0 = _cfg_rd32((r6 + 0x4u));
    r0 = __h18_call_00219ec8(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r5 + 0x4u), r1);
    r0 = r5;
    r1 = r4;
    r0 = __h18_call_0032814c(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00316ffc, 108)
extern "C" u32 __h18_lift_00316ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00316ffc");
extern "C" u32 __h18_lift_00316ffc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031702c; }
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00317048; }
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N == V) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0031702c:;
    /* nop */
    r0 = __h18_call_0031ec60(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop */
    r0 = __h18_call_00270298(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00317048:;
    r0 = 0x1000184u;
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    r0 = __h18_call_00270298(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00317068, 56)
extern "C" u32 script_vm_func_00317068(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_00289924(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = camp_func_002a0640(0x1000000u, 0x0u, 0x3cu, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x432cc8u));
    *reinterpret_cast<u32*>((t2 + 0x14cu)) = static_cast<u32>(0x2u);
    return t2;
}

// DECOMP_FUNC(0x003170b8, 232)
extern "C" u32 __h18_lift_003170b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003170b8");
extern "C" u32 __h18_lift_003170b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x4u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    r7 = 0x2020000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r6); }
    _cfg_logic_f((r4) & (0x8u), N, Z);
    r5 = r0;
    r8 = (r7) + (0x10000u);
    if (!Z) { r1 = r7; }
    if (Z) { goto L_00317110; }
L_003170ec:;
    r0 = __h18_call_002a691c(r0, r1, r2, r3);
L_003170f0:;
    _cfg_logic_f((r4) & (0x20u), N, Z);
    if (Z) { goto L_00317124; }
    r1 = r7;
    r0 = r5;
    r0 = __h18_call_002a671c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00317138;
L_00317110:;
    _cfg_logic_f((r4) & (0x40u), N, Z);
    if (!Z) { r1 = r8; }
    if (!Z) { r0 = r5; }
    if (!Z) { goto L_003170ec; }
    goto L_003170f0;
L_00317124:;
    _cfg_logic_f((r4) & (0x100u), N, Z);
    if (Z) { goto L_00317138; }
    r1 = r8;
    r0 = r5;
    r0 = __h18_call_002a671c(r0, r1, r2, r3);
L_00317138:;
    _cfg_logic_f((r4) & (0x10u), N, Z);
    if (Z) { goto L_00317158; }
    r1 = r7;
    r0 = r5;
    r0 = __h18_call_002a65a8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0031716c;
L_00317158:;
    _cfg_logic_f((r4) & (0x80u), N, Z);
    if (Z) { goto L_0031716c; }
    r1 = r8;
    r0 = r5;
    r0 = __h18_call_002a65a8(r0, r1, r2, r3);
L_0031716c:;
    /* nop */
    r0 = __h18_call_002c31bc(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd32(r5);
    r0 = r5;
    r0 = __h18_call_002c2cf0(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_0031dc4c(r0, r1, r2, r3);
    r1 = (r0) + (0x20u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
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

// DECOMP_FUNC(0x00317ba8, 48)
extern "C" u32 __h18_lift_00317ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00317ba8");
extern "C" u32 __h18_lift_00317ba8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e188u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = 0x7u;
    r4 = _cfg_rd32((r0 + 0x8u));
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x184u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = 0x4u;
    _cfg_wr8((r4 + 0x88u), r0);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00317eb8, 32)
extern "C" u32 ui_func_00317eb8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = engine_func_002c4360(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x43e088u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00317fa4, 32)
extern "C" u32 func_00317fa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x1800u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? ((t1 + 0x98u)) : (t1);
    if (t0 != 0x0u) { *reinterpret_cast<u32*>(t2) = static_cast<u32>(a0); }
    return a0;
}

// DECOMP_FUNC(0x00318178, 180)
extern "C" u32 __h18_lift_00318178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00318178");
extern "C" u32 __h18_lift_00318178(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r7 = 0x43427cu;
    r4 = r0;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x28u));
    r1 = 0xcu;
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4cu), r1);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = (r4) | (0x20000u);
    r2 = (r0) + (0x1000u);
    r2 = (r2) + (0xfd0u);
    r0 = _cfg_asr32(r1, 31u);
    _cfg_wr32((r2 + 0x4u), r0);
    r6 = 0x1u;
    r5 = 0x0u;
    r4 = 0x4u;
    _cfg_wr32(r2, r1);
L_003181cc:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r0 = _cfg_rd32((r0 + (r1 << 3u)));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x40u), N, Z); }
    if (!Z) { goto L_00318214; }
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r1 = (r5) + (0x1u);
    r0 = (r0) + (r4);
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    _cfg_wr8((r0 + 0x38u), r4);
    if (N == V) { goto L_00318220; }
L_00318214:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x36u, N, Z, C, V);
    if (N != V) { goto L_003181cc; }
L_00318220:;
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

// DECOMP_FUNC(0x00318494, 100)
extern "C" u32 __h18_lift_00318494(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00318494");
extern "C" u32 __h18_lift_00318494(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z) { r4 = 0x7u; }
    if (Z) { goto L_003184c4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r4 = 0xau; }
    if (Z) { goto L_003184c4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r4 = 0xbu; }
L_003184c4:;
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x20u));
    r0 = (r0) + ((r4 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x1u; }
    if (!Z && (N == V)) { r0 = 0x0u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00318624, 52)
extern "C" u32 script_vm_func_00318624(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0027eb98(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x24u)));
    u32 t3 = ui_func_002d18c8(t2, 0x20000u, 0u, 0u);
    u32 t4 = (t3 != 0x0u) ? (0x1u) : (t3);
    u32 t5 = battle_func_0028df54(t4, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00318a34, 456)
extern "C" u32 __h18_lift_00318a34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00318a34");
extern "C" u32 __h18_lift_00318a34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x1cu);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r10 = r0;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r8 = (~(0x0u));
    r6 = r0;
    r7 = r0;
    r4 = r0;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8((r0 + 0x10bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r11 = sp; }
    if (Z || (N != V)) { goto L_00318be4; }
L_00318a8c:;
    /* nop */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r5 = 0x90f0u;
    r0 = (r0) + (r4);
    r5 = _cfg_rd8s((r0 + r5));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00318b24; }
    r0 = r5;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r9 = r0;
    r1 = 0x1u;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00318b24; }
    r1 = 0xau;
    r0 = r9;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00318b24; }
    r1 = 0x2u;
    r0 = r9;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00318b24; }
    r0 = _cfg_rd16((r9 + 0x46u));
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (Z) { goto L_00318b24; }
    r0 = r9;
    r0 = __h18_call_00296020(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (r6) + (0x1u); }
    if (Z) { _cfg_wr8((r11 + r6), r5); }
    if (Z) { r6 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0))); }
    if (!Z) { r0 = (r7) + (0x1u); }
    if (!Z) { r7 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0))); }
L_00318b24:;
    r4 = (r4) + (0x1u);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (0x9000u);
    r0 = _cfg_rd8((r0 + 0x10bu));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00318a8c; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00318b60; }
    r0 = (r6) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    r0 = _cfg_rd8s((r11 + r0));
    r8 = (r0) + (0x6du);
    goto L_00318be4;
L_00318b60:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00318be4; }
    r0 = (r7) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r5 = 0x0u;
    r4 = r5;
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
L_00318b80:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_00318bd8; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_00318bd8; }
    r2 = _cfg_rd16s((r0 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00318bd8; }
    _cfg_logic_f((r1) & (0x8u), N, Z);
    if (Z) { goto L_00318bd8; }
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (!Z) { r0 = (r5) + (0x1u); }
    if (!Z) { r5 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0))); }
    if (!Z) { goto L_00318bd8; }
    r8 = _cfg_rd16s((r0 + 0x8u));
    goto L_00318be4;
L_00318bd8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00318b80; }
L_00318be4:;
    r0 = r8;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x1cu);
    r0 = 0x1u;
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

// DECOMP_FUNC(0x00318c88, 288)
extern "C" u32 __h18_lift_00318c88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00318c88");
extern "C" u32 __h18_lift_00318c88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[408];
    _cfg_zero_sp(sp_buf, 408u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 408));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    sp = (sp) - (0x114u);
    r8 = 0x439b58u;
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_003c0a90(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r7 = r0;
    r5 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x80u;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!Z && (N == V)) { r9 = (sp) + (0x80u); }
    if (Z || (N != V)) { goto L_00318d1c; }
L_00318cd8:;
    r0 = ((r4 << 5u)) - (r4);
    r0 = (r7) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x74u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00318d10; }
    r0 = _cfg_rd32((r0 + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00318d08; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00318d0c; }
L_00318d08:;
    _cfg_wr32((r9 + (r5 << 2u)), r4);
L_00318d0c:;
    r5 = (r5) + (0x1u);
L_00318d10:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_00318cd8; }
L_00318d1c:;
    r4 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r3 = _cfg_rd32(r8);
    r0 = (sp) + (0x80u);
    r1 = 0x20u;
    r5 = sp;
L_00318d40:;
    r2 = _cfg_rd32(r0);
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_00318d60; }
    r12 = (r3) + ((r2 << 2u));
    r12 = _cfg_rd32((r12 + 0x34u));
    (void)_cfg_add_f(r12, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr32((r5 + (r4 << 2u)), r2); }
    if (Z) { r4 = (r4) + (0x1u); }
L_00318d60:;
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x4u);
    if (!Z) { goto L_00318d40; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x1u; }
    r0 = (r4) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + (r0 << 2u)));
    r2 = _cfg_rd32(r8);
    r1 = (~(0x0u));
    r2 = (r2) + ((r0 << 2u));
    _cfg_wr32((r2 + 0x34u), r1);
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x114u);
    r0 = 0x1u;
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

// DECOMP_FUNC(0x00318da8, 56)
extern "C" u32 camp_func_00318da8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x3048u + a0)));
    u32 t1 = (t0 == 0x27u) ? (0x0u) : (a0);
    if (t0 == 0x27u) return t1;
    u32 t2 = (t1 + 0x1000u);
    u32 t3 = (t2 + 0x2b8u);
    u32 t4 = camp_func_002bdac0(t3, 0x9u, 0x0u, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x0031b8fc, 44)
extern "C" u32 camp_func_0031b8fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x23u, 0x2u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x3f4u)));
    u32 t4 = (t1 + t3);
    return t4;
}

// DECOMP_FUNC(0x0031b928, 56)
extern "C" u32 engine_func_0031b928(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2au, 0x1u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = engine_func_0025c110(t2, 0x24u, 0x1u, 0u);
    u32 t4 = (t3 + t1);
    return t4;
}

// DECOMP_FUNC(0x0031bb60, 40)
extern "C" u32 func_0031bb60(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>((0x44ea80u + 0x7u)) = static_cast<u8>(0x1u);
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x34u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x34u)));
    if (t1 != 0x0u) { *reinterpret_cast<u32*>((0x44ea80u + 0x38u)) = static_cast<u32>(t1); }
    return 0x0u;
}

// DECOMP_FUNC(0x0031bbf4, 60)
extern "C" u32 func_0031bbf4(u32 a0, u32 a1, u32 a2, u32 a3) {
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

// DECOMP_FUNC(0x0031bdbc, 20)
extern "C" u32 func_0031bdbc() {
    return *reinterpret_cast<const u32*>(*reinterpret_cast<const u32*>(0x43ded0u) + 0x30u);
}

// DECOMP_FUNC(0x0031c3c4, 28)
extern "C" u32 func_0031c3c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dcf0u));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s16*>((t0 + 0x3cu)))) : (0x0u);
    return t1;
}

// DECOMP_FUNC(0x0031c7ec, 180)
extern "C" u32 __h18_lift_0031c7ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0031c7ec");
extern "C" u32 __h18_lift_0031c7ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r7 = 0x43427cu;
    r4 = r0;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x28u));
    r1 = 0xcu;
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4cu), r1);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = (r4) | (0x40000u);
    r2 = (r0) + (0x1000u);
    r2 = (r2) + (0xfd0u);
    r0 = _cfg_asr32(r1, 31u);
    _cfg_wr32((r2 + 0x4u), r0);
    r6 = 0x1u;
    r5 = 0x0u;
    r4 = 0x4u;
    _cfg_wr32(r2, r1);
L_0031c840:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r0 = _cfg_rd32((r0 + (r1 << 3u)));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x40u), N, Z); }
    if (!Z) { goto L_0031c888; }
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r1 = (r5) + (0x1u);
    r0 = (r0) + (r4);
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    _cfg_wr8((r0 + 0x38u), r4);
    if (N == V) { goto L_0031c894; }
L_0031c888:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x36u, N, Z, C, V);
    if (N != V) { goto L_0031c840; }
L_0031c894:;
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

// DECOMP_FUNC(0x0031cc38, 52)
extern "C" u32 script_vm_func_0031cc38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0027eb98(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x24u)));
    u32 t3 = ui_func_002d18c8(t2, 0x40000u, 0u, 0u);
    u32 t4 = (t3 != 0x0u) ? (0x1u) : (t3);
    u32 t5 = battle_func_0028df54(t4, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0031e8e8, 156)
extern "C" u32 __h18_lift_0031e8e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0031e8e8");
extern "C" u32 __h18_lift_0031e8e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43e188u;
    r4 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_00220458(r0, r1, r2, r3);
    r0 = __h18_call_00201040(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r5 = 0x6u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x14u; }
    if (!Z) { _cfg_wr8((r0 + 0xa11u), r1); }
    r0 = __h18_call_0028686c(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    r8 = 0x0u;
    r2 = r0;
    r3 = r5;
    r1 = r6;
    r0 = r7;
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x4u), r8);
    r0 = __h18_call_00286928(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0031e974; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_002b8574(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr8((r4 + 0xa10u), r8);
    r0 = (r0) | (0x20u);
    _cfg_wr32((r4 + 0xcu), r0);
L_0031e974:;
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x0031ec60, 44)
extern "C" u32 func_0031ec60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e278u));
    *reinterpret_cast<u8*>((t0 + 0xf60u)) = static_cast<u8>(0x1u);
    *reinterpret_cast<u8*>((t0 + 0xf63u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0xf64u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0xf65u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0xf99u)) = static_cast<u8>(0x1u);
    return t0;
}

// DECOMP_FUNC(0x0031ed1c, 500)
extern "C" u32 __h18_lift_0031ed1c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("camp_func_0031ed1c");
extern "C" u32 __h18_lift_0031ed1c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    sp = (sp) - (0x24u);
    r4 = r0;
    r5 = r0;
    r0 = 0x17u;
    r11 = r1;
    r1 = (sp) + (0x60u);
    { u32 _b = r1;
    r6 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    r10 = _cfg_rd32(_b + 8u);
    }
    r1 = (sp) + (0x58u);
    { u32 _b = r1;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((sp + 0xcu), r0);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031edac; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r4 = 0x0u; }
    if (N != V) { goto L_0031edac; }
    r0 = ((r5) & 0xFFFFu);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_0031ee80; }
    r0 = ((r5) & 0xFFFFu);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0031ed98; }
    r4 = _cfg_rd16s((r0 + 0x88u));
    r0 = 0x23u;
    _cfg_wr32((sp + 0xcu), r0);
    (void)_cfg_sub_f(r4, 0x81u, N, Z, C, V);
    if (N == V) { goto L_0031ee80; }
    goto L_0031edac;
L_0031ed98:;
    r1 = _cfg_rd16((r4 + 0x90u));
    r0 = 0x266u;
    r4 = (r1) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (N == V) { goto L_0031ee80; }
L_0031edac:;
    r0 = 0x17u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r1 = r5;
    _cfg_wr32(sp, r0);
    if (Z) { goto L_0031ee20; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x0u; }
    if (N != V) { goto L_0031ee20; }
    r0 = ((r5) & 0xFFFFu);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    /* nop/hint */
    if (Z) { goto L_0031ee80; }
    r0 = ((r5) & 0xFFFFu);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0031ee0c; }
    r1 = _cfg_rd16s((r0 + 0x88u));
    r0 = 0x23u;
    _cfg_wr32(sp, r0);
    (void)_cfg_sub_f(r1, 0x81u, N, Z, C, V);
    if (N == V) { goto L_0031ee80; }
    goto L_0031ee20;
L_0031ee0c:;
    r1 = _cfg_rd16((r7 + 0x90u));
    r0 = 0x266u;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0031ee80; }
L_0031ee20:;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0031ee80; }
    r7 = 0x433158u;
    r1 = _cfg_rd32((sp + 0xcu));
    r2 = r4;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002487e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0031ee88; }
    r0 = (sp) + (0x10u);
    _cfg_wr32((sp + 0xcu), r8);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r10);
    }
    r3 = r4;
    { u32 _a = (sp + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32(sp, r11);
    r2 = 0x2u;
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32(r7);
    r1 = r5;
    r0 = __h18_call_0038a184(r0, r1, r2, r3);
L_0031ee80:;
    sp = (sp) + (0x34u);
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
L_0031ee88:;
    r1 = (r4) + ((r4 << 1u));
    r1 = ((r4 << 7u)) - (r1);
    r0 = 0x1u;
    r4 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = r4;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16(r0);
    r2 = (r8) - (r11);
    r3 = _cfg_rd32((sp + 0x2cu));
    r1 = (r1) + (r2);
    _cfg_wr32((sp + 0x18u), r1);
    r2 = _cfg_rd32((sp + 0x30u));
    r1 = (r1) + (r9);
    _cfg_wr32((sp + 0x1cu), r1);
    r0 = _cfg_rd16((r0 + 0x2u));
    r3 = (r6) - (r3);
    r1 = (sp) + (0x4u);
    r0 = (r0) + (r3);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = (r0) + (r10);
    _cfg_wr32((sp + 0x14u), r0);
    r12 = (sp) + (0x10u);
    _cfg_wr32(sp, r6);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = r8;
    r1 = _cfg_rd32((sp + 0xcu));
    r2 = r4;
    r0 = 0x2u;
    r0 = __h18_call_002b06a0(r0, r1, r2, r3);
    sp = (sp) + (0x34u);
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

// DECOMP_FUNC(0x0031f124, 76)
extern "C" u32 __h18_lift_0031f124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0031f124");
extern "C" u32 __h18_lift_0031f124(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x20u));
    r1 = _cfg_rd16s((r0 + 0x8eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0031f150; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    goto L_0031f164;
L_0031f150:;
    r0 = _cfg_rd16s((r0 + 0x92u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x1u; }
    if (Z || (N != V)) { r0 = 0x0u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
L_0031f164:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031f57c, 292)
extern "C" u32 __h18_lift_0031f57c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0031f57c");
extern "C" u32 __h18_lift_0031f57c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[568];
    _cfg_zero_sp(sp_buf, 568u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 568));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    sp = (sp) - (0x1b4u);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r4 = 0x225au;
    r4 = _cfg_rd16s((r0 + r4));
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0x1b4u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r6 = 0x0u;
    r4 = r6;
    r9 = sp;
    r8 = (r7) + (0x100u);
L_0031f5bc:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r5 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0031f660; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_0031f660; }
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_0031f660; }
    r0 = _cfg_rd16s((r5 + 0x6eu));
    r1 = _cfg_rd16s((r7 + 0x6eu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0031f660; }
    r0 = 0x1ccu;
    r1 = _cfg_rd16((r8 + 0xccu));
    r0 = _cfg_rd16((r0 + r5));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C && !Z) { goto L_0031f660; }
    r0 = _cfg_rd16((r5 + 0xceu));
    r0 = __h18_call_0024ec64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0031f660; }
    r0 = _cfg_rd32((r5 + 0x284u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031f660; }
    r0 = _cfg_rd16((r0 + 0x16u));
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { goto L_0031f660; }
    r0 = _cfg_rd16((r7 + 0xceu));
    r1 = _cfg_rd16((r5 + 0xceu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0031f660; }
    r0 = (r6) + (0x1u);
    _cfg_wr32((r9 + (r6 << 2u)), r5);
    r6 = (r0) & (0xffu);
L_0031f660:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_0031f5bc; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    if (Z) { goto L_0031f68c; }
    r0 = (r6) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + (r0 << 2u)));
    r0 = _cfg_rd16s((r0 + 0x8u));
L_0031f68c:;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x1b4u);
    r0 = 0x1u;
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

// DECOMP_FUNC(0x00321aa4, 44)
extern "C" u32 camp_func_00321aa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x23u, 0x4u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x404u)));
    u32 t4 = (t1 + t3);
    return t4;
}

// DECOMP_FUNC(0x00321b78, 40)
extern "C" u32 script_vm_func_00321b78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_00289924(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x432cc8u));
    *reinterpret_cast<u32*>((t1 + 0x14cu)) = static_cast<u32>(0x5u);
    return t1;
}

// DECOMP_FUNC(0x00321e54, 52)
extern "C" u32 __h18_lift_00321e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00321e54");
extern "C" u32 __h18_lift_00321e54(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x44ea80u;
    r3 = 0x4u;
    r2 = r3;
    r1 = sp;
    r0 = _cfg_rd32((r0 + 0x1cu));
    r0 = __h18_call_0025cc14(r0, r1, r2, r3);
    r0 = 0x400002u;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00322c98, 44)
extern "C" u32 func_00322c98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x3u));
    u32 t1 = (t0 + (a0 << 0x5u));
    u32 t2 = (a1 + (a1 << 0x2u));
    u32 t3 = (0x478000u + (t1 << 0x3u));
    u32 t4 = (0x8u + (t2 << 0x2u));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0x13cu)));
    u32 t6 = (t5 + t4);
    return t6;
}

// DECOMP_FUNC(0x00322cc4, 28)
extern "C" u32 func_00322cc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43ded0u));
    u32 t1 = (~(0x0u));
    u32 t2 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x30u)))) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00323574, 28)
extern "C" u32 func_00323574(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x439ca8u));
    u32 t1 = script_vm_func_0026ca8c(t0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x003236c0, 56)
extern "C" u32 camp_func_003236c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x29u, 0x1u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = engine_func_0025c110(t2, 0x23u, 0x1u, 0u);
    u32 t4 = (t3 + t1);
    return t4;
}

// DECOMP_FUNC(0x003236f8, 56)
extern "C" u32 camp_func_003236f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x29u, 0x2u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = engine_func_0025c110(t2, 0x23u, 0x2u, 0u);
    u32 t4 = (t3 + t1);
    return t4;
}

// DECOMP_FUNC(0x00323730, 56)
extern "C" u32 camp_func_00323730(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x29u, 0x3u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = engine_func_0025c110(t2, 0x23u, 0x3u, 0u);
    u32 t4 = (t3 + t1);
    return t4;
}

// DECOMP_FUNC(0x00323768, 56)
extern "C" u32 camp_func_00323768(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x29u, 0x4u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = engine_func_0025c110(t2, 0x23u, 0x4u, 0u);
    u32 t4 = (t3 + t1);
    return t4;
}

// DECOMP_FUNC(0x003237a0, 40)
extern "C" u32 battle_func_003237a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44dc20u));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0xd000u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x40u)))) : (t1);
    u32 t3 = battle_func_0028df54(t2, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x003237c8, 60)
extern "C" u32 engine_func_003237c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<s16>(t0));
    u32 t2 = engine_func_00259510(0x1u, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(0x432fc8u));
    u32 t4 = (t3 + 0xa8u);
    u32 t5 = func_003946ac(t4, t1, t2, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00324138, 28)
extern "C" u32 script_vm_func_00324138(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e188u + 0x8u)));
    u32 t1 = (t0 != 0x0u) ? (0x0u) : (a1);
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0x30u)) = static_cast<u8>(t1); }
    return t0;
}

// DECOMP_FUNC(0x00324318, 28)
extern "C" u32 battle_func_00324318(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x439ca8u));
    u32 t1 = battle_func_00267f68(t0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x00324738, 120)
extern "C" u32 __h18_lift_00324738(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00324738");
extern "C" u32 __h18_lift_00324738(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x44dc20u;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00324798; }
    r2 = 0xcf78u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r2 + r1));
    r2 = (r0) + ((r0 << 4u));
    r0 = (r2) + ((r0 << 5u));
    r0 = (r1) + ((r0 << 5u));
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x254u);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x4au)); }
    if (Z) { goto L_00324784; }
L_0032477c:;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    goto L_003247a0;
L_00324784:;
    r0 = _cfg_rd8s(r0);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    /* nop/hint */
    goto L_0032477c;
L_00324798:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
L_003247a0:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00324d1c, 44)
extern "C" u32 func_00324d1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x3u));
    u32 t1 = (t0 + (a0 << 0x5u));
    u32 t2 = (a1 + (a1 << 0x2u));
    u32 t3 = (0x478000u + (t1 << 0x3u));
    u32 t4 = (0x4u + (t2 << 0x2u));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0x13cu)));
    u32 t6 = static_cast<u32>(*reinterpret_cast<const s16*>((t5 + t4)));
    return t6;
}

// DECOMP_FUNC(0x003253d8, 56)
extern "C" u32 ui_func_003253d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x439ca8u));
    u32 t1 = script_vm_func_00242a80(t0, 0x1u, a2, a3);
    u32 t2 = ui_func_00293c98(t1, 0u, 0u, 0u);
    u32 t3 = (t2 + 0x4000u);
    u32 t4 = (t3 + 0x4a0u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(t4));
    u32 t6 = (t5 | 0x20000000u);
    *reinterpret_cast<u32*>(t4) = static_cast<u32>(t6);
    return 0x1u;
}

// DECOMP_FUNC(0x0032703c, 56)
extern "C" u32 camp_func_0032703c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x32u, 0x1u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = engine_func_0025c110(t2, 0x28u, 0x1u, 0u);
    u32 t4 = (t3 + t1);
    return t4;
}

// DECOMP_FUNC(0x003275f4, 64)
extern "C" u32 __h18_lift_003275f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003275f4");
extern "C" u32 __h18_lift_003275f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x493790u;
    r4 = 0x0u;
L_00327604:;
    r0 = _cfg_rd32((r6 + (r4 << 2u)));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00327628; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00327604; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00327628:;
    _cfg_wr32((r6 + (r4 << 2u)), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00327bd0, 76)
extern "C" u32 __h18_lift_00327bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00327bd0");
extern "C" u32 __h18_lift_00327bd0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x20u));
    r1 = _cfg_rd16s((r0 + 0x90u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00327bfc; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    goto L_00327c10;
L_00327bfc:;
    r0 = _cfg_rd16s((r0 + 0x94u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x1u; }
    if (Z || (N != V)) { r0 = 0x0u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
L_00327c10:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00327d24, 108)
extern "C" u32 ui_func_00327d24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x4900u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x70u)));
    *reinterpret_cast<u16*>((t1 + 0x68u)) = static_cast<u16>(t2);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x72u)));
    *reinterpret_cast<u16*>((t1 + 0x6au)) = static_cast<u16>(t3);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(0x439ca8u));
    u32 t5 = func_003af2d0(t4, t3, 0u, 0u);
    u32 t6 = (t0 + 0x4000u);
    u32 t7 = (t6 + 0x4a0u);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u32*>(t7));
    if ((t8 & 0x1000u) != 0u) {
        u32 t9 = static_cast<u32>(*reinterpret_cast<const u32*>(t7));
        u32 t10 = (t9 & ~(0x1000u));
        *reinterpret_cast<u32*>(t7) = static_cast<u32>(t10);
        u32 t11 = script_vm_func_00255198(t0, t8, t10, 0u);
    }
    u32 t12 = func_00338294(t0, 0x1u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00328578, 120)
extern "C" u32 engine_func_00328578(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = AsdMdlManager_func_002a135c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    *reinterpret_cast<u32*>((t1 + 0x8u)) = static_cast<u32>(a2);
    u32 t2 = AsdModel_func_002b2b78(a0, a1, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    *reinterpret_cast<u32*>((t3 + 0x4u)) = static_cast<u32>(t2);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((a3 + 0x8u)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    u32 t6 = engine_func_00328bd4(t5, a2, t4, 0u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    u32 t8 = AsdModel_func_002a94e8(t7, 0u, 0u, 0u);
    u32 t9 = AsdMdlManager_func_002b2928(t0, 0u, 0u, 0u);
    u32 t10 = AsdList_func_002b2814(0x4dad60u, t0, 0x0u, 0u);
    return t0;
}

// DECOMP_FUNC(0x003285f0, 104)
extern "C" u32 engine_func_003285f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = AsdMdlManager_func_002a135c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    *reinterpret_cast<u32*>((t1 + 0x8u)) = static_cast<u32>(a2);
    u32 t2 = AsdModel_func_002b2b78(a0, a1, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    *reinterpret_cast<u32*>((t3 + 0x4u)) = static_cast<u32>(t2);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    u32 t5 = engine_func_00328c0c(t4, a2, 0u, 0u);
    u32 t6 = AsdMdlManager_func_002b2928(t0, 0u, 0u, 0u);
    u32 t7 = AsdList_func_002b2814(0x4dad60u, t0, 0x0u, 0u);
    return t0;
}

// DECOMP_FUNC(0x003286a4, 32)
extern "C" u32 func_003286a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x34u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x34u)));
    if (t1 != 0x0u) { *reinterpret_cast<u32*>((0x44ea80u + 0x38u)) = static_cast<u32>(t1); }
    return 0x0u;
}

// DECOMP_FUNC(0x003286d4, 44)
extern "C" u32 func_003286d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((0x4d8b40u + 0x88u)));
    *reinterpret_cast<u8*>((0x44ea80u + 0x2u)) = static_cast<u8>(t0);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((0x4d8b40u + 0x89u)));
    *reinterpret_cast<u8*>((0x44ea80u + 0x3u)) = static_cast<u8>(t1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((0x4d8b40u + 0x8au)));
    *reinterpret_cast<u8*>((0x44ea80u + 0x4u)) = static_cast<u8>(t2);
    return 0x44ea80u;
}

// DECOMP_FUNC(0x00328700, 72)
extern "C" u32 battle_func_00328700(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44dc20u));
    if (t0 != 0x0u) {
        u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0xcf78u + t0)));
        u32 t2 = (t1 + (t1 << 0x4u));
        u32 t3 = (t2 + (t1 << 0x5u));
        u32 t4 = (t0 + (t3 << 0x5u));
        u32 t5 = (t4 + 0x3c00u);
        u32 t6 = (t5 + 0x54u);
        u32 t7 = static_cast<u32>(*reinterpret_cast<const u16*>((t6 + 0x8u)));
        u32 t8 = battle_func_0028df54(t7, t3, t2, a3);
    }
    return 0x1u;
}

// DECOMP_FUNC(0x00328a00, 40)
extern "C" u32 battle_func_00328a00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd68u));
    u32 t1 = (t0 + 0x6c00u);
    u32 t2 = (t1 + 0x78u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    u32 t4 = battle_func_0028df54(t3, a1, a2, a3);
    return 0x1u;
}
