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

extern "C" u32 __h18_call_00150048(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00150048"); // 0x00150048
extern "C" u32 __h18_call_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c"); // 0x002b777c
extern "C" u32 __h18_call_0016cbb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cbb4"); // 0x0016cbb4
extern "C" u32 __h18_call_001731b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001731b4"); // 0x001731b4
extern "C" u32 __h18_call_001797b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001797b4"); // 0x001797b4
extern "C" u32 __h18_call_0016d8b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d8b8"); // 0x0016d8b8
extern "C" u32 __h18_call_0016c490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c490"); // 0x0016c490
extern "C" u32 __h18_call_0016d448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d448"); // 0x0016d448
extern "C" u32 __h18_call_0016c744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c744"); // 0x0016c744
extern "C" u32 __h18_call_0016d7ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d7ac"); // 0x0016d7ac
extern "C" u32 __h18_call_0016c98c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c98c"); // 0x0016c98c
extern "C" u32 __h18_call_0016dab0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016dab0"); // 0x0016dab0
extern "C" u32 __h18_call_0016d9c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d9c4"); // 0x0016d9c4
extern "C" u32 __h18_call_00173eb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173eb8"); // 0x00173eb8
extern "C" u32 __h18_call_00172a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172a90"); // 0x00172a90
extern "C" u32 __h18_call_00173a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173a48"); // 0x00173a48
extern "C" u32 __h18_call_00172d44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172d44"); // 0x00172d44
extern "C" u32 __h18_call_00173dac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173dac"); // 0x00173dac
extern "C" u32 __h18_call_00172f8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00172f8c"); // 0x00172f8c
extern "C" u32 __h18_call_001740b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001740b0"); // 0x001740b0
extern "C" u32 __h18_call_00173fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173fc4"); // 0x00173fc4
extern "C" u32 __h18_call_0017a4b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a4b8"); // 0x0017a4b8
extern "C" u32 __h18_call_00179090(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179090"); // 0x00179090
extern "C" u32 __h18_call_0017a048(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a048"); // 0x0017a048
extern "C" u32 __h18_call_00179344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179344"); // 0x00179344
extern "C" u32 __h18_call_0017a3ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a3ac"); // 0x0017a3ac
extern "C" u32 __h18_call_0017958c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017958c"); // 0x0017958c
extern "C" u32 __h18_call_0017a6b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a6b0"); // 0x0017a6b0
extern "C" u32 __h18_call_0017a5c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a5c4"); // 0x0017a5c4
extern "C" u32 __h18_call_0016d208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d208"); // 0x0016d208
extern "C" u32 __h18_call_0016cb70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cb70"); // 0x0016cb70
extern "C" u32 __h18_call_0016d57c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d57c"); // 0x0016d57c
extern "C" u32 __h18_call_0016cd80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cd80"); // 0x0016cd80
extern "C" u32 __h18_call_0016cfd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cfd8"); // 0x0016cfd8
extern "C" u32 __h18_call_0016d0e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d0e4"); // 0x0016d0e4
extern "C" u32 __h18_call_0016d33c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d33c"); // 0x0016d33c
extern "C" u32 __h18_call_0016d6a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d6a0"); // 0x0016d6a0


extern "C" u32 __h18_call_00146e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00146e08"); // 0x00146e08
extern "C" u32 __h18_call_0014f9a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0014f9a4"); // 0x0014f9a4
extern "C" u32 __h18_call_0014faf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014faf0"); // 0x0014faf0
extern "C" u32 __h18_call_002aca14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aca14"); // 0x002aca14
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10


extern "C" u32 __h18_call_002a4588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4588"); // 0x002a4588
extern "C" u32 __h18_call_002b4ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4ddc"); // 0x002b4ddc
extern "C" u32 __h18_call_002b4e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4e44"); // 0x002b4e44
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10"); // 0x002c6c10


extern "C" u32 __h18_call_00138f34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00138f34"); // 0x00138f34



extern "C" u32 CommonBg_func_002d7b48(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002d7b48
extern "C" u32 SmokeFade_func_002cf0a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002cf0a0
extern "C" u32 battle_func_0029abc0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029abc0
extern "C" u32 battle_func_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae3f0
extern "C" u32 battle_func_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf41c
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 camp_func_00148388(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00148388
extern "C" u32 camp_func_0026a96c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026a96c
extern "C" u32 camp_func_0027ebe4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027ebe4
extern "C" u32 camp_func_00288380(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00288380
extern "C" u32 camp_func_002ed564(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ed564
extern "C" u32 engine_func_0011bc90(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011bc90
extern "C" u32 engine_func_0011bd08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011bd08
extern "C" u32 engine_func_00128258(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00128258
extern "C" u32 engine_func_00132cc8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00132cc8
extern "C" u32 engine_func_00137b38(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00137b38
extern "C" u32 engine_func_0014d9ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014d9ec
extern "C" u32 engine_func_001ca620(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001ca620
extern "C" u32 engine_func_00289640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289640
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002a49fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a49fc
extern "C" u32 engine_func_002a7ebc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7ebc
extern "C" u32 engine_func_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aa7f4
extern "C" u32 engine_func_002af648(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002af648
extern "C" u32 engine_func_002b2520(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2520
extern "C" u32 engine_func_002bb7b0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb7b0
extern "C" u32 engine_func_002bb8e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb8e4
extern "C" u32 engine_func_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1f28
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 engine_func_002c3290(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3290
extern "C" u32 engine_func_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3a24
extern "C" u32 engine_func_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3aa8
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b30
extern "C" u32 engine_func_002efd18(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002efd18
extern "C" u32 eventCommand_func_0025955c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025955c
extern "C" u32 func_001399e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001399e4
extern "C" u32 func_00139a60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00139a60
extern "C" u32 func_0015616c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015616c
extern "C" u32 func_00156208(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00156208
extern "C" u32 func_0015cfe4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015cfe4
extern "C" u32 func_002a22a8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a22a8
extern "C" u32 func_002a4588(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a4588
extern "C" u32 func_002b4ddc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b4ddc
extern "C" u32 func_002b4eb8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b4eb8
extern "C" u32 func_002c00e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c00e8
extern "C" u32 nn_sdk_func_0011b8d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011b8d0
extern "C" u32 nn_sdk_func_002c153c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c153c
extern "C" u32 nn_sdk_func_002c1570(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1570
extern "C" u32 script_vm_func_0028df0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df0c
extern "C" u32 script_vm_func_002919d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002919d4
extern "C" u32 titleDbgBg_func_00117ca4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00117ca4
extern "C" u32 ui_func_00126220(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00126220
extern "C" u32 ui_func_00126230(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00126230
extern "C" u32 ui_func_00126330(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00126330
extern "C" u32 ui_func_002122e0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002122e0
extern "C" u32 ui_func_00254ac4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00254ac4
extern "C" u32 ui_func_0025a318(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025a318
extern "C" u32 ui_func_0028df3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df3c
extern "C" u32 ui_func_002b2530(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2530
extern "C" u32 ui_func_002b755c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b755c
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3ba8
extern "C" u32 ui_func_002c58f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c58f0
extern "C" u32 ui_func_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c6c10


extern "C" u32 engine_func_001419bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001419bc
extern "C" u32 engine_func_002a2414(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a2414
extern "C" u32 func_002a23fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a23fc
extern "C" u32 script_vm_func_002a6fa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a6fa0
extern "C" u32 script_vm_func_002a704c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a704c
extern "C" u32 ui_func_002879c0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002879c0
extern "C" u32 ui_func_0039f238(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0039f238


// Batch 29 A exact ARM/Thumb encodings with bounded post-return data preserved.

// DECOMP_FUNC(0x0015c6e8, 64)
extern "C" u32 func_0015c6e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V); }
    r4 = r2;
    r5 = 0x0u;
    if (Z) { goto L_0015c714; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { _cfg_wr32((r2 + 0x30u), r5); }
    if (Z) { goto L_0015c710; }
L_0015c710:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0015c714:;
    /* nop */
    r0 = func_002b4ddc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00192554, 64)
extern "C" u32 script_vm_func_00192554(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4d9758u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r1) + ((r0 << 2u));
    r1 = _cfg_rd8((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00192580; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00192588; }
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N != V) { goto L_00192588; }
L_00192580:;
    r0 = 0x0u;
    return r0;
L_00192588:;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ed520, 64)
extern "C" u32 func_001ed520() {
    return *reinterpret_cast<const u32*>(0x43e2a8u + 0x8u);
}

// DECOMP_FUNC(0x0011bc4c, 68)
extern "C" u32 __h18_lift_0011bc4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011bc4c");
extern "C" u32 __h18_lift_0011bc4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
L_0011bc4c:;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0011bc70; }
    r1 = (0x0u) - (r1);
    _cfg_wr32(r0, r1); r2 = 0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0011bc4c; }
    r0 = 0x1u;
    return r0;
L_0011bc70:;
    /* nop/hint */
    r0 = 0x0u;
    return r0;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3);
    r1 = 0x44e7acu;
    _cfg_wr32(r1, r0);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001483f4, 68)
extern "C" u32 __h18_lift_001483f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001483f4");
extern "C" u32 __h18_lift_001483f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x4ef9c0u;
    r1 = r0;
    r0 = (r5) + (0x0u);
    r0 = __h18_call_00150048(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r0) + (0x18u); }
    r0 = r5;
    r1 = (r4) + (0x4u);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x14u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00155540, 68)
extern "C" u32 func_00155540(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002a2414(a0, a1, a2, a3);
    u32 t1 = (a0 + 0x80u);
    u32 t2 = func_002a23fc(t0, t1, 0u, 0u);
    return a0;
}

// DECOMP_FUNC(0x00199a50, 68)
extern "C" u32 func_00199a50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44de28u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00199a80; }
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00199a88; }
    r0 = _cfg_rd8((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00199a88; }
L_00199a80:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00199a88:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001d1b74, 68)
extern "C" u32 func_001d1b74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x435d90u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d1ba4; }
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d1bac; }
    r0 = _cfg_rd8((r4 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d1bac; }
L_001d1ba4:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001d1bac:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f5dd4, 68)
extern "C" u32 func_001f5dd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43de80u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f5e04; }
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001f5e0c; }
    r0 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f5e0c; }
L_001f5e04:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001f5e0c:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f7b84, 68)
extern "C" u32 func_001f7b84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e0d0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f7bb4; }
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001f7bbc; }
    r0 = _cfg_rd8((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f7bbc; }
L_001f7bb4:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001f7bbc:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001fe3d0, 68)
extern "C" u32 func_001fe3d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e110u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fe400; }
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001fe408; }
    r0 = _cfg_rd8((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fe408; }
L_001fe400:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001fe408:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00100bfc, 72)
extern "C" __attribute__((naked)) void crt_func_00100bfc() {
    asm volatile(
        ".thumb\n"
        ".hword 0xbd10 @ pop {r4, pc}\n"
        ".hword 0xb5fe @ push {r1, r2, r3, r4, r5, r6, r7, lr}\n"
        ".hword 0x0005 @ movs r5, r0\n"
        ".hword 0x2000 @ movs r0, #0\n"
        ".hword 0x000e @ movs r6, r1\n"
        ".hword 0x2d00 @ cmp r5, #0\n"
        ".hword 0x9000 @ str r0, [sp]\n"
        ".hword 0x9001 @ str r0, [sp, #4]\n"
        ".hword 0xd008 @ beq #0x100c20\n"
        ".hword 0x7828 @ ldrb r0, [r5]\n"
        ".hword 0x2800 @ cmp r0, #0\n"
        ".hword 0xd006 @ beq #0x100c22\n"
        ".hword 0x2700 @ movs r7, #0\n"
        ".hword 0x43ff @ mvns r7, r7\n"
        ".hword 0x2e00 @ cmp r6, #0\n"
        ".hword 0xd00f @ beq #0x100c3c\n"
        ".hword 0x2400 @ movs r4, #0\n"
        ".hword 0xe00b @ b #0x100c38\n"
        ".hword 0x2000 @ movs r0, #0\n"
        ".hword 0xbdfe @ pop {r1, r2, r3, r4, r5, r6, r7, pc}\n"
        ".hword 0x5d29 @ ldrb r1, [r5, r4]\n"
        ".hword 0x466a @ mov r2, sp\n"
        ".hword 0x1c64 @ adds r4, r4, #1\n"
        ".hword 0xa802 @ add r0, sp, #8\n"
        ".hword 0xf7ff @ bl #0x1008c8\n"
        ".hword 0xfe4c @ bl #0x1008c8\n"
        ".hword 0x1c41 @ adds r1, r0, #1\n"
        ".hword 0xd003 @ beq #0x100c3c\n"
        ".hword 0x2801 @ cmp r0, #1\n"
        ".hword 0xd003 @ beq #0x100c40\n"
        ".hword 0x42b4 @ cmp r4, r6\n"
        ".hword 0xd3f3 @ blo #0x100c24\n"
        ".hword 0x0038 @ movs r0, r7\n"
        ".hword 0xbdfe @ pop {r1, r2, r3, r4, r5, r6, r7, pc}\n"
        ".hword 0x0020 @ movs r0, r4\n"
        ".hword 0xbdfe @ pop {r1, r2, r3, r4, r5, r6, r7, pc}\n"
        ".arm\n"
    );
}

// DECOMP_FUNC(0x001531ac, 72)
extern "C" u32 func_001531ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd8((r0 + 0xeu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001531e8; }
    r1 = 0x4e8264u;
    r2 = _cfg_rd8((r1 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001531e0; }
    r1 = _cfg_rd8((r1 + 0x19u));
    r0 = _cfg_rd8((r0 + 0xfu));
    r0 = (r1) - (r0);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001531e8; }
L_001531e0:;
    r0 = 0x0u;
    return r0;
L_001531e8:;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00126648, 76)
extern "C" u32 __h18_lift_00126648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00126648");
extern "C" u32 __h18_lift_00126648(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (r0) + ((r0 << 1u));
    r0 = 0x44ea28u;
    r3 = _cfg_rd32(r0);
    r0 = 0x0u;
    r2 = (r3) + ((r2 << 3u));
    r2 = _cfg_rd32((r2 + 0x4u));
    r2 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012667c; }
L_0012666c:;
    r3 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_00126680; }
    r0 = r2;
L_0012667c:;
    return r0;
L_00126680:;
    r2 = _cfg_rd32((r2 + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0012666c; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011bebc, 80)
extern "C" u32 func_0011bebc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4c6464u;
    r1 = 0x0u;
L_0011bec4:;
    r3 = _cfg_rd32((r2 + (r1 << 2u)));
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z) { goto L_0011bef0; }
    r0 = 0x0u;
    _cfg_wr32((r2 + (r1 << 2u)), r0);
    r2 = 0x4c6484u;
    _cfg_wr32((r2 + (r1 << 2u)), r0);
    r2 = (r2) + (0x20u);
    _cfg_wr32((r2 + (r1 << 2u)), r0);
    r0 = 0x1u;
    return r0;
L_0011bef0:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0011bec4; }
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00140dac, 80)
extern "C" u32 func_00140dac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x432fc8u));
    u32 t1 = script_vm_func_002a704c(t0, a1, a2, a3);
    if (t1 == 0x0u) return t1;
    u32 t2 = script_vm_func_002a6fa0(a0, 0x19u, a1, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x00150ecc, 80)
extern "C" u32 ui_func_00150ecc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_002a7ebc(r0, r1, r2, r3);
    r2 = 0x421974u;
    r1 = r0;
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x48u);
    r2 = 0x0u;
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a08bc, 80)
extern "C" u32 engine_func_001a08bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a08e4; }
    r0 = engine_func_001ca620(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a08e0; }
    r0 = engine_func_002efd18(r0, r1, r2, r3);
    r0 = 0x1u;
L_001a08e0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001a08e4:;
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r1 = r0;
    r0 = r4;
    r0 = SmokeFade_func_002cf0a0(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a6c38, 80)
extern "C" u32 ui_func_001a6c38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e140u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x2dcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00127e7c, 84)
extern "C" u32 ui_func_00127e7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r2 = (~(0x0u));
    r1 = 0x3u;
    _cfg_wr32((r4 + 0x4u), r2);
    _cfg_wr8((r4 + 0x298u), r1);
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
    _cfg_wr8((r4 + 0x8u), r0);
    _cfg_wr32((r4 + 0x90u), r0);
    _cfg_wr32((r4 + 0x294u), r0);
    _cfg_wr32((r4 + 0x29cu), r0);
    _cfg_wr32((r4 + 0x2a0u), r0);
    _cfg_wr32((r4 + 0x364u), r0);
    r0 = (r4) + (0x12800u);
    r1 = 0x80u;
    r0 = (r0) + (0x68u);
    r0 = engine_func_002c4b30(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00128c2c, 84)
extern "C" u32 func_00138f34();

extern "C" s32 func_00128c2c() {
    return func_00138f34() == 4 ? 1 : 0;
}

// The 84-byte ledger span also contains this independently branched-to SVC
// entry and its literal pool. Keep its original ARM stream at the same VMA.
extern "C" u32 __h18_lift_00128c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00128c48");
extern "C" u32 __h18_lift_00128c2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00138f34(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_get_tls();
    r1 = 0x60040u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x472ad8u;
    r0 = _cfg_rd32(r0);
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001d3abc, 84)
extern "C" u32 engine_func_001d3abc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d3b08; }
    r0 = engine_func_00289640(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d3b08; }
    r0 = engine_func_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d3b00; }
    r0 = engine_func_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N == V) { goto L_001d3b08; }
L_001d3b00:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001d3b08:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001fc480, 84)
extern "C" u32 func_001fc480(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002879c0(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cdf0u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x30u)));
    u32 t3 = (t2 != 0x0u) ? (0x0u) : (t1);
    if (t2 != 0x0u) return t3;
    u32 t4 = (t3 + 0x40u);
    u32 t5 = ui_func_0039f238(t4, t2, 0u, 0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00128450, 88)
extern "C" u32 __h18_lift_00128450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00128450");
extern "C" u32 __h18_lift_00128450(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x4c6464u;
    r3 = 0x0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_0012845c:;
    r4 = _cfg_rd32((r12 + (r3 << 2u)));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00128480; }
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0012845c; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x0u;
    return r0;
L_00128480:;
    _cfg_wr32((r12 + (r3 << 2u)), r0);
    r0 = 0x4c6484u;
    _cfg_wr32((r0 + (r3 << 2u)), r1);
    r0 = (r0) + (0x20u);
    _cfg_wr32((r0 + (r3 << 2u)), r2);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014d908, 88)
extern "C" u32 engine_func_0014d908(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014d93c; }
    r0 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014d93c; }
    r0 = 0x2dc834u;
    r0 = (0x14d92cu) + (r0);
    r0 = engine_func_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014d93c; }
    r0 = 0x0u; _cfg_logic_f(r0, N, Z);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0014d93c:;
    r0 = 0x2dc820u;
    r0 = (0x14d948u) + (r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00150048, 88)
extern "C" u32 __h18_lift_00150048(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00150048");
extern "C" u32 __h18_lift_00150048(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = (r0) + (0x4u);
    r2 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { goto L_00150098; }
L_0015005c:;
    r4 = r2;
    r2 = _cfg_rd32(r2);
    r5 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!C || Z) { r5 = _cfg_rd32((r4 + 0xcu)); }
    if (!C || Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (C) { goto L_0015008c; }
    r0 = (r4) + (0x14u);
    r0 = __h18_lift_00150048(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (r4) - (0x4u); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_0015008c:;
    r3 = (r0) + (0x4u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_0015005c; }
L_00150098:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00159960, 88)
extern "C" u32 func_00159960(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = _cfg_rd8((r0 + 0xcu));
    r4 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00159984; }
    r0 = _cfg_rd8s((r5 + 0xdu));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0015998c; }
L_00159984:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0015998c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_00159984; }
    r0 = engine_func_002bb7b0(r0, r1, r2, r3);
    r2 = r4;
    r1 = 0x1u;
    r0 = func_0015cfe4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r5 + 0xdu), r4); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00120ef4, 92)
extern "C" u32 engine_func_00120ef4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[32] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = sp_base;
    u32 t1 = engine_func_001419bc(a1, t0, a2, a3);
    if (t1 != 0x0u) {
        u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(sp_base));
        u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((sp_base + 0x8u)));
        u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((sp_base + 0x14u)));
        u32 t5 = (t2 + t3);
        u32 t6 = (t4 + t5);
    }
    u32 t7 = (0x0u * 0x2cu);
    return t7;
}

// DECOMP_FUNC(0x00128e64, 92)
extern "C" __attribute__((naked)) void func_00128e64() {
    asm volatile(
        ".arm\n"
        ".inst 0xe5d01000 @ ldrb r1, [r0]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x0a000003 @ beq #0x128e80\n"
        ".inst 0xe3e02000 @ mvn r2, #0\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe580203c @ str r2, [r0, #0x3c]\n"
        ".inst 0xe5c01000 @ strb r1, [r0]\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xe59f0030 @ ldr r0, [pc, #0x30]\n"
        ".inst 0xe1d010d0 @ ldrsb r1, [r0]\n"
        ".inst 0xe1d020d1 @ ldrsb r2, [r0, #1]\n"
        ".inst 0xe1110002 @ tst r1, r2\n"
        ".inst 0x0a000007 @ beq #0x128eb8\n"
        ".inst 0xe3a02001 @ mov r2, #1\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe5c02003 @ strb r2, [r0, #3]\n"
        ".inst 0xe5c01001 @ strb r1, [r0, #1]\n"
        ".inst 0xe5c01002 @ strb r1, [r0, #2]\n"
        ".inst 0xee071f9a @ mcr p15, #0, r1, c7, c10, #4\n"
        ".inst 0xe2800008 @ add r0, r0, #8\n"
        ".inst 0xea066ce2 @ b #0x2c4244\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x0044e7c0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001d2ab8, 92)
extern "C" u32 engine_func_001d2ab8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x446d78u;
    r4 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d2b00; }
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d2b08; }
    r0 = _cfg_rd8((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d2b08; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d2b00; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_001d2b00:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001d2b08:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e4504, 92)
extern "C" u32 engine_func_001e4504(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x44d180u;
    r4 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e454c; }
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e4554; }
    r0 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e4554; }
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e454c; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x4u), r0);
L_001e454c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001e4554:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e4560, 92)
extern "C" u32 engine_func_001e4560(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x44d1c8u;
    r4 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e45a8; }
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e45b0; }
    r0 = _cfg_rd8((r4 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e45b0; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e45a8; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_001e45a8:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001e45b0:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001eb250, 92)
extern "C" u32 battle_func_001eb250(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x432ce0u;
    r4 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001eb298; }
    r0 = _cfg_rd32(r4);
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001eb2a0; }
    r0 = _cfg_rd8((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001eb2a0; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001eb298; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_001eb298:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001eb2a0:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001fe414, 92)
extern "C" u32 engine_func_001fe414(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x44e300u;
    r4 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fe45c; }
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001fe464; }
    r0 = _cfg_rd8((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fe464; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fe45c; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_001fe45c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001fe464:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ff830, 92)
extern "C" u32 ui_func_001ff830(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    if (C) { goto L_001ff848; }
    r1 = 0x4099c0u;
    r0 = _cfg_rd32((r1 + (r0 << 3u)));
    r1 = (r1 + (r0 << 3u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ff850; }
L_001ff848:;
    r0 = 0x0u;
    return r0;
L_001ff850:;
    r0 = 0x4650a0u;
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = 0x4e3c48u; }
    if (Z) { r0 = 0x4e3c28u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    r0 = (r0) & (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001dcf20, 96)
extern "C" u32 battle_func_001dcf20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dcf60; }
    r0 = r4;
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_001dcf68; }
    r1 = 0x1u;
    s[0] = 0xbe800000u;
    _cfg_wr8((r0 + 0x30u), r1);
    _cfg_wr32((r0 + 0x28u), s[0]);
L_001dcf60:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001dcf68:;
    r1 = 0x0u;
    r0 = r4;
    r0 = battle_func_002c45b8(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f61a4, 96)
extern "C" u32 func_001f61a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r1;
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16((r4 + 0x2u));
    if (Z) { goto L_001f61e4; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    if (Z) { goto L_001f61e0; }
    r0 = _cfg_rd16(r0);
    r0 = camp_func_00288380(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16(r4);
    r0 = camp_func_00288380(r0, r1, r2, r3);
    r0 = (r5) - (r0);
L_001f61e0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001f61e4:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    r0 = _cfg_rd16s(r0);
    r1 = _cfg_rd16s(r1);
    r0 = (r0) - (r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00118f6c, 100)
extern "C" u32 battle_func_00118f6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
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
    r0 = 0x43ded0u;
    r7 = r2;
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00118fc4; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00118fc4; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = ui_func_002b755c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_00118fc4; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r2 = r7;
    r1 = r6;
    r0 = ui_func_00126230(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00118fc4:;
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

// DECOMP_FUNC(0x0016da4c, 100)
extern "C" u32 __h18_lift_0016da4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016da4c");
extern "C" u32 __h18_lift_0016da4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x2u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x2u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x2u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x2u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x2u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0017404c, 100)
extern "C" u32 __h18_lift_0017404c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017404c");
extern "C" u32 __h18_lift_0017404c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x2u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x2u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x2u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x2u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x2u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0017a64c, 100)
extern "C" u32 __h18_lift_0017a64c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a64c");
extern "C" u32 __h18_lift_0017a64c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x2u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x2u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x2u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x2u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x2u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ed470, 100)
extern "C" u32 engine_func_001ed470(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ed4a0; }
    r0 = 0x43e088u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001ed4a0:;
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0xau;
    if (Z) { r0 = 0xffu; }
    if (!Z) { r0 = (~(0x0u)); }
    s[0] = 0x3f800000u;
    r2 = 0x0u;
    r0 = eventCommand_func_0025955c(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001fc20c, 100)
extern "C" u32 script_vm_func_001fc20c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = engine_func_002c2b1c(r0, r1, r2, r3);
    r2 = (r0) + (0xd00u);
    r1 = r0;
    r2 = _cfg_rd8s((r2 + 0xe3u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001fc268; }
L_001fc230:;
    r3 = (r1) + (r0);
    r3 = _cfg_rd8((r3 + 0xde4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fc25c; }
    r3 = (r1) + ((r0 << 1u));
    r3 = (r3) + (0xe00u);
    r3 = _cfg_rd16s((r3 + 0x4u));
    (void)_cfg_sub_f(r3, r4, N, Z, C, V);
    if (!Z) { goto L_001fc25c; }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001fc25c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001fc230; }
L_001fc268:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001283a0, 104)
extern "C" u32 func_001283a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = engine_func_00128258(r0, r1, r2, r3);
    r1 = r0;
    r1 = (r1) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (N == V) { _cfg_wr8(r4, r0); }
    if (N == V) { goto L_001283dc; }
    r0 = func_001399e4(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_001283e0; }
    r0 = 0x1u;
    _cfg_wr8(r4, r0);
    r0 = 0x0u;
L_001283dc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001283e0:;
    /* nop */
    r0 = func_00139a60(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x2u; }
    if (N == V) { _cfg_wr8(r4, r0); }
    if (N != V) { r0 = 0xd90103eau; }
    if (N == V) { r0 = 0x0u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015bc0c, 104)
extern "C" u32 __h18_lift_0015bc0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015bc0c");
extern "C" u32 __h18_lift_0015bc0c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r1 = 0x472310u;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x10000001u, N, Z, C, V);
    if (Z) { goto L_0015bc50; }
    (void)_cfg_sub_f(r2, 0x10000002u, N, Z, C, V);
    if (!Z) { goto L_0015bc4c; }
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = (r0) & ~(0x1u);
    _cfg_wr32((r1 + 0x18u), r0);
L_0015bc4c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0015bc50:;
    r1 = _cfg_rd32(r1);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = (r0) & ~(0x1u);
    _cfg_wr32((r1 + 0x18u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0019dda4, 104)
extern "C" u32 engine_func_0019dda4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x44cdf0u;
    r4 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019ddf8; }
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0019de00; }
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019de00; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019ddf8; }
    r0 = (r0) + (0x40u);
    r0 = script_vm_func_002919d4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_0019ddf8:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0019de00:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00138208, 108)
extern "C" u32 engine_func_00138208(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013823c; }
    r0 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013823c; }
    r0 = 0x2f1e14u;
    r0 = (0x13822cu) + (r0);
    r0 = engine_func_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013823c; }
    r0 = 0x0u; _cfg_logic_f(r0, N, Z);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0013823c:;
    r0 = 0x2f1e04u;
    r0 = (0x138248u) + (r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e1708, 108)
extern "C" u32 battle_func_001e1708(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = _cfg_rd16(r0);
    r4 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e1768; }
    r1 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e176c; }
    r0 = battle_func_002ae3f0(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r4);
    r0 = battle_func_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e176c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e1768; }
    r0 = _cfg_rd16(r5);
    r0 = battle_func_0029abc0(r0, r1, r2, r3);
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = _cfg_rd16(r4);
    r0 = battle_func_0029abc0(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = (r5) - (r0);
L_001e1768:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001e176c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ecc10, 108)
extern "C" u32 camp_func_001ecc10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x1u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = ui_func_0028df3c(r0, r1, r2, r3);
    r0 = engine_func_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ecc50; }
    r0 = camp_func_002ed564(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ecc70; }
    r0 = ui_func_002122e0(r0, r1, r2, r3);
    r0 = (~(0x0u));
    r0 = ui_func_0028df3c(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = script_vm_func_0028df0c(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001ecc50:;
    /* nop */
    r0 = camp_func_0026a96c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = ui_func_0025a318(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = CommonBg_func_002d7b48(r0, r1, r2, r3);
L_001ecc70:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015e590, 112)
extern "C" u32 __h18_lift_0015e590(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e590");
extern "C" u32 __h18_lift_0015e590(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015e5b4; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r4 = (r0) - (0x58u);
    r0 = _cfg_rd32((r0 - 0x18u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015e5bc; }
L_0015e5b4:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0015e5bc:;
    r5 = (r4) + (0xcu);
    r7 = _cfg_rd32((r4 + 0x8u));
    { u32 _b = r5;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_002b4e44(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002b4ddc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0015e5f8; }
    r2 = r6;
    r1 = 0x2u;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r5)(r0, r1, r2, r3);
L_0015e5f8:;
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00122fdc, 116)
extern "C" u32 battle_func_00122fdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x4655f0u;
    r1 = 0x854u;
    _cfg_wr32(r4, r0);
    r0 = engine_func_002c4b30(r0, r1, r2, r3);
    r0 = engine_func_00137b38(r0, r1, r2, r3);
    r3 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r3 + 0x800u), r0);
    if (Z) { goto L_00123014; }
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00123014:;
    r0 = 0x44e334u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00123034; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00123034:;
    r1 = 0x0u;
    r0 = (~(0x0u));
    _cfg_wr32(r4, r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00128ec0, 116)
extern "C" u32 __h18_lift_00128ec0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00128ec0");
extern "C" u32 __h18_lift_00128ec0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0; _cfg_logic_f(r2, N, Z);
    r0 = 0x0u;
    if (Z) { r0 = r1; }
    if (Z) { goto L_00128eec; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { r0 = (r1 << 1u); }
    if (Z) { goto L_00128eec; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_00128ef0; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { r0 = (r1 >> 1u); }
L_00128eec:;
    return r0;
L_00128ef0:;
    r3 = 0x49249249u;
    r2 = 0x0u;
    r12 = 0x49249249u;
    r0 = r3;
    { u64 _p = ((static_cast<u64>(r2) << 32) | static_cast<u64>(r3)) + (static_cast<u64>(r1) * static_cast<u64>(r0)); r3 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r3 = 0x0u;
    { u64 _p = ((static_cast<u64>(r3) << 32) | static_cast<u64>(r12)) + (static_cast<u64>(r1) * static_cast<u64>(r0)); r12 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r2 = (r2 >> 2u);
    r2 = (r2) - ((r2 << 3u));
    r0 = (r3 >> 2u);
    r2 = _cfg_add_f(r1, (r2 << 1u), N, Z, C, V);
    r0 = (r0 << 4u);
    if (!Z) { r0 = (r0) + (r2); }
    if (!Z) { r0 = (r0) + (0x2u); }
    r0 = (r0 >> 1u);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014d174, 116)
extern "C" u32 func_0014d174(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    r6 = (r0) + (0x4u);
    r12 = 0x0u;
    r4 = _cfg_rd32(r6);
    r2 = 0x3u;
    r0 = r12;
    r1 = r12;
    r3 = 0x4u;
    r5 = 0x1u;
L_0014d198:;
    _cfg_logic_f((r4) & (((r1 >= 32u) ? 0u : (r5 << (r1 & 31u)))), N, Z);
    if (Z) { goto L_0014d1ac; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (0x1u);
    if (Z) { r12 = 0x1u; }
L_0014d1ac:;
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_0014d198; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014d1d8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014d1d8; }
    r0 = (r6) + ((r0 << 2u));
    s[0] = _cfg_rd32(r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
L_0014d1d8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[0] = 0x3f800000u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001575cc, 116)
extern "C" u32 func_001575cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r4 = (r0) + ((r1 << 4u));
    s[16] = 0x0u;
    if (Z) { goto L_00157608; }
    r0 = 0xcccccccdu;
    r1 = (r2) + (0x4u);
    s[0] = s[16];
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r1)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = (((r0 >> 2u)) >= 32u ? 0u : ((r1) >> (((r0 >> 2u)) & 31u)));
    r0 = (r4) + (0x24u);
    r0 = func_002a22a8(r0, r1, r2, r3);
L_00157600:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00157608:;
    /* nop */
    r0 = func_002b4eb8(r0, r1, r2, r3);
    r0 = (r4) + (0x24u);
    { u32 _a = (r0 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00157600; }
    s[0] = s[16];
    r0 = (r4) + (0x24u);
    r1 = 0x0u;
    r0 = func_002a22a8(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00138800, 120)
extern "C" u32 func_00138800(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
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
    r6 = r0;
    r5 = 0x4e1f68u;
    r0 = 0x0u;
    r1 = (r5) + (0x1000u);
    r4 = _cfg_rd32((r1 + 0x218u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd8((r4 + 0x3bu)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00138860; }
    r2 = (~(0x0u));
    r1 = r6;
    r0 = (r5) + (0x250u);
    r0 = engine_func_00132cc8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_00138860; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r3 = (~(0x0u));
    r2 = r4;
    r1 = r6;
    r0 = (r5) + (0x250u);
    r0 = engine_func_002af648(r0, r1, r2, r3);
L_00138860:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0019dfbc, 120)
extern "C" s32 script_vm_func_0019dfbc(void* work) {
    auto* const bytes = static_cast<u8*>(work);
    auto* const method_table = *reinterpret_cast<u32**>(bytes + 0xBCu);
    auto* const handler_table = reinterpret_cast<s32 (**)(void*)>(0x0044DED0u);

    for (;;) {
        const u32 instruction = *reinterpret_cast<u32*>(bytes + 0x18u);
        const u16 handler_id = *reinterpret_cast<u16*>(method_table + instruction);
        const s32 result = handler_table[handler_id](work);

        if (result == 0) {
            *reinterpret_cast<u32*>(bytes + 0xD0u) = 0;
            return 2;
        }
        if (result == 2) {
            ++*reinterpret_cast<u32*>(bytes + 0xCCu);
            ++*reinterpret_cast<u32*>(bytes + 0xD0u);
            return 1;
        }
        if (result == 1) {
            *reinterpret_cast<u32*>(bytes + 0xD0u) = 0;
        }
    }
}

// DECOMP_FUNC(0x0010f674, 124)
extern "C" u32 engine_func_0010f674(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0xcu);
    r3 = 0x0u;
    _cfg_wr32(sp, r3);
    _cfg_wr32((sp + 0x4u), r3);
    _cfg_wr32((sp + 0x8u), r3);
    r3 = sp;
    r0 = nn_sdk_func_0011b8d0(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_0011bd08(r0, r1, r2, r3);
    r0 = (r0) + ((r0 << 2u));
    r4 = 0x44e650u;
    r0 = (((r0 << 1u)) >= 32u ? 0u : ((r0) << (((r0 << 1u)) & 31u)));
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    { u32 _a = (r4 + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = engine_func_0011bc90(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x1u;
    if (!Z) { _cfg_wr8((r4 + 0x1u), r0); }
    r1 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010f6e4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r2 = _cfg_rd32((r4 + 0x18u));
    r1 = (r1) | (r2); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0010f6e8; }
L_0010f6e4:;
    _cfg_wr8(r4, r0);
L_0010f6e8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00130340, 124)
extern "C" u32 __h18_lift_00130340(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00130340");
extern "C" u32 __h18_lift_00130340(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r4 = r0;
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00130368; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_00130368; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
L_00130368:;
    r2 = _cfg_rd8((r4 + 0x1cu));
    r3 = _cfg_asr32(r1, 31u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00130398; }
    _cfg_wr32(sp, r0);
    r2 = r1;
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002aca14(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = _cfg_asr32(r0, 31u);
    r0 = (r0) + (0x1u);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00130398:;
    _cfg_wr32(sp, r0);
    r2 = r1;
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002aca14(r0, r1, r2, r3);
    r1 = 0x1303b0u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016cd04, 124)
extern "C" u32 __h18_lift_0016cd04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cd04");
extern "C" u32 __h18_lift_0016cd04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x10u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x10u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x10u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x10u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x10u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d8b8(r0, r1, r2, r3);
    r11 = (r11) + (0x2000u);
    r0 = __h18_call_0016d8b8(r0, r1, r2, r3);
    r11 = (r11) - (0x2000u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016d068, 124)
extern "C" u32 __h18_lift_0016d068(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d068");
extern "C" u32 __h18_lift_0016d068(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x2u;
    r0 = __h18_call_0016c490(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x2u;
    r0 = __h18_call_0016c490(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x2u;
    r0 = __h18_call_0016c490(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x2u;
    r0 = __h18_call_0016c490(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x2u;
    r0 = __h18_call_0016c490(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d448(r0, r1, r2, r3);
    r11 = (r11) + (0x8u);
    r0 = __h18_call_0016d448(r0, r1, r2, r3);
    r11 = (r11) - (0x8u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016d3cc, 124)
extern "C" u32 __h18_lift_0016d3cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d3cc");
extern "C" u32 __h18_lift_0016d3cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x2u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x2u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x2u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x2u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x2u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d7ac(r0, r1, r2, r3);
    r11 = (r11) + (0x4u);
    r0 = __h18_call_0016d7ac(r0, r1, r2, r3);
    r11 = (r11) - (0x4u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016d730, 124)
extern "C" u32 __h18_lift_0016d730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d730");
extern "C" u32 __h18_lift_0016d730(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x2u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x2u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x2u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x2u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x2u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016dab0(r0, r1, r2, r3);
    r11 = (r11) + (0x2u);
    r0 = __h18_call_0016dab0(r0, r1, r2, r3);
    r11 = (r11) - (0x2u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016d83c, 124)
extern "C" u32 __h18_lift_0016d83c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d83c");
extern "C" u32 __h18_lift_0016d83c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x8u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x8u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x8u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x8u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x8u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d9c4(r0, r1, r2, r3);
    r11 = (r11) + (0x1000u);
    r0 = __h18_call_0016d9c4(r0, r1, r2, r3);
    r11 = (r11) - (0x1000u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016d948, 124)
extern "C" u32 __h18_lift_0016d948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d948");
extern "C" u32 __h18_lift_0016d948(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x4u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x4u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x4u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x4u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x4u;
    r0 = __h18_call_0016cbb4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016dab0(r0, r1, r2, r3);
    r11 = (r11) + (0x800u);
    r0 = __h18_call_0016dab0(r0, r1, r2, r3);
    r11 = (r11) - (0x800u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00173304, 124)
extern "C" u32 __h18_lift_00173304(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173304");
extern "C" u32 __h18_lift_00173304(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x10u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x10u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x10u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x10u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x10u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00173eb8(r0, r1, r2, r3);
    r11 = (r11) + (0x800u);
    r0 = __h18_call_00173eb8(r0, r1, r2, r3);
    r11 = (r11) - (0x800u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00173668, 124)
extern "C" u32 __h18_lift_00173668(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173668");
extern "C" u32 __h18_lift_00173668(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x2u;
    r0 = __h18_call_00172a90(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x2u;
    r0 = __h18_call_00172a90(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x2u;
    r0 = __h18_call_00172a90(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x2u;
    r0 = __h18_call_00172a90(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x2u;
    r0 = __h18_call_00172a90(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00173a48(r0, r1, r2, r3);
    r11 = (r11) + (0x8u);
    r0 = __h18_call_00173a48(r0, r1, r2, r3);
    r11 = (r11) - (0x8u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001739cc, 124)
extern "C" u32 __h18_lift_001739cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001739cc");
extern "C" u32 __h18_lift_001739cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x2u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x2u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x2u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x2u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x2u;
    r0 = __h18_call_00172d44(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00173dac(r0, r1, r2, r3);
    r11 = (r11) + (0x4u);
    r0 = __h18_call_00173dac(r0, r1, r2, r3);
    r11 = (r11) - (0x4u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00173d30, 124)
extern "C" u32 __h18_lift_00173d30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173d30");
extern "C" u32 __h18_lift_00173d30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x2u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x2u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x2u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x2u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x2u;
    r0 = __h18_call_00172f8c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_001740b0(r0, r1, r2, r3);
    r11 = (r11) + (0x2u);
    r0 = __h18_call_001740b0(r0, r1, r2, r3);
    r11 = (r11) - (0x2u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00173e3c, 124)
extern "C" u32 __h18_lift_00173e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173e3c");
extern "C" u32 __h18_lift_00173e3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x8u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x8u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x8u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x8u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x8u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00173fc4(r0, r1, r2, r3);
    r11 = (r11) + (0x400u);
    r0 = __h18_call_00173fc4(r0, r1, r2, r3);
    r11 = (r11) - (0x400u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00173f48, 124)
extern "C" u32 __h18_lift_00173f48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00173f48");
extern "C" u32 __h18_lift_00173f48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x4u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x4u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x4u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x4u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x4u;
    r0 = __h18_call_001731b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_001740b0(r0, r1, r2, r3);
    r11 = (r11) + (0x200u);
    r0 = __h18_call_001740b0(r0, r1, r2, r3);
    r11 = (r11) - (0x200u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00179904, 124)
extern "C" u32 __h18_lift_00179904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179904");
extern "C" u32 __h18_lift_00179904(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x10u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x10u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x10u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x10u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x10u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0017a4b8(r0, r1, r2, r3);
    r11 = (r11) + (0x1000u);
    r0 = __h18_call_0017a4b8(r0, r1, r2, r3);
    r11 = (r11) - (0x1000u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00179c68, 124)
extern "C" u32 __h18_lift_00179c68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179c68");
extern "C" u32 __h18_lift_00179c68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x2u;
    r0 = __h18_call_00179090(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x2u;
    r0 = __h18_call_00179090(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x2u;
    r0 = __h18_call_00179090(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x2u;
    r0 = __h18_call_00179090(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x2u;
    r0 = __h18_call_00179090(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0017a048(r0, r1, r2, r3);
    r11 = (r11) + (0x8u);
    r0 = __h18_call_0017a048(r0, r1, r2, r3);
    r11 = (r11) - (0x8u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00179fcc, 124)
extern "C" u32 __h18_lift_00179fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00179fcc");
extern "C" u32 __h18_lift_00179fcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x2u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x2u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x2u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x2u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x2u;
    r0 = __h18_call_00179344(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0017a3ac(r0, r1, r2, r3);
    r11 = (r11) + (0x4u);
    r0 = __h18_call_0017a3ac(r0, r1, r2, r3);
    r11 = (r11) - (0x4u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0017a330, 124)
extern "C" u32 __h18_lift_0017a330(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a330");
extern "C" u32 __h18_lift_0017a330(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x2u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x2u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x2u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x2u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x2u;
    r0 = __h18_call_0017958c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0017a6b0(r0, r1, r2, r3);
    r11 = (r11) + (0x2u);
    r0 = __h18_call_0017a6b0(r0, r1, r2, r3);
    r11 = (r11) - (0x2u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0017a43c, 124)
extern "C" u32 __h18_lift_0017a43c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a43c");
extern "C" u32 __h18_lift_0017a43c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x8u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x8u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x8u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x8u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x8u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0017a5c4(r0, r1, r2, r3);
    r11 = (r11) + (0x800u);
    r0 = __h18_call_0017a5c4(r0, r1, r2, r3);
    r11 = (r11) - (0x800u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0017a548, 124)
extern "C" u32 __h18_lift_0017a548(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0017a548");
extern "C" u32 __h18_lift_0017a548(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x4u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x4u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x4u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x4u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x4u;
    r0 = __h18_call_001797b4(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0017a6b0(r0, r1, r2, r3);
    r11 = (r11) + (0x400u);
    r0 = __h18_call_0017a6b0(r0, r1, r2, r3);
    r11 = (r11) - (0x400u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010a620, 128)
extern "C" u32 __h18_lift_0010a620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0010a620");
extern "C" u32 __h18_lift_0010a620(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 8u, r6);
    r12 = 0x0u;
    r6 = 0x464da8u;
    r4 = 0xf890u;
L_0010a630:;
    r3 = (r6) + ((r12 << 4u));
    r5 = _cfg_rd16(r3);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (!Z) { goto L_0010a66c; }
    _cfg_wr16(r3, r0);
    _cfg_wr32((r3 + 0x4u), r1);
    r12 = 0x0u;
    _cfg_wr8((r3 + 0x8u), r2);
    _cfg_wr32((r3 + 0xcu), r12);
    _cfg_wr16((r3 + 0x10u), r4);
    _cfg_wr32((r3 + 0x14u), r12);
    _cfg_wr8((r3 + 0x18u), r12);
    _cfg_wr32((r3 + 0x1cu), r12);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
L_0010a66c:;
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z) { r12 = (r12) + (0x1u); }
    if (!Z) { goto L_0010a630; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00119ac8, 128)
extern "C" u32 battle_func_00119ac8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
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
    r0 = 0x43ded0u;
    r7 = r2;
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00119b18; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00119b18; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = ui_func_002b755c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_00119b18; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = ui_func_00126220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00119b20; }
L_00119b18:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00119b20:;
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = 0x1u;
    r0 = ui_func_00126330(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x30u));
    r2 = r7;
    r1 = r6;
    r0 = ui_func_00126230(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x0015250c, 128)
extern "C" u32 engine_func_0015250c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r5 = (r0) + (0x14u);
    r6 = r1;
    r0 = r5;
    r0 = engine_func_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C || Z) { goto L_0015257c; }
    r2 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + (r2);
    r0 = ui_func_002c6c10(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + (r1 << 2u)), r6);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015256c; }
    r1 = 0x1u;
    r0 = (r4) + (0x4u);
    r0 = func_002a4588(r0, r1, r2, r3);
L_0015256c:;
    r0 = r5;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0015257c:;
    r0 = r5;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ff988, 128)
extern "C" u32 engine_func_001ff988(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[628];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 628));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r0;
    sp = (sp) - (0x1f4u);
    r0 = r1;
    r5 = r2;
    r2 = 0x3u;
    r1 = sp;
    r0 = ui_func_00254ac4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    r0 = 0x0u;
    r1 = sp;
    if (Z) { goto L_001ff9e0; }
    _cfg_wr32((r4 + 0x14u), r0);
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0xcu), r0);
    r3 = (r4) + (0x8u);
    _cfg_wr32((r4 + 0x10u), r0);
    r2 = 0x1u;
    r0 = r3;
    r0 = engine_func_002bb8e4(r0, r1, r2, r3);
    sp = (sp) + (0x1f4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_001ff9e0:;
    _cfg_wr32((r4 + 0x14u), r0);
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0xcu), r0);
    r3 = (r4) + (0x8u);
    _cfg_wr32((r4 + 0x10u), r0);
    r2 = 0x2u;
    r0 = r3;
    r0 = engine_func_002bb8e4(r0, r1, r2, r3);
    sp = (sp) + (0x1f4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001081c0, 132)
extern "C" u32 ui_func_001081c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x0u;
    r0 = func_002c00e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00108218; }
    r1 = _cfg_rd8((r4 + 0xedcu));
    r0 = (r4) + (0xe00u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00108218; }
    r1 = _cfg_rd8((r0 + 0xddu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00108218; }
    r0 = _cfg_rd8((r0 + 0xe6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xfdcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0010821c; }
    r0 = _cfg_rd8((r4 + 0xfd8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00108220; }
L_00108218:;
    r0 = 0x0u;
L_0010821c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00108220:;
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = ui_func_002c3ba8(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop */
    r0 = titleDbgBg_func_00117ca4(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015a320, 132)
extern "C" u32 __h18_lift_0015a320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015a320");
extern "C" u32 __h18_lift_0015a320(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x70u);
    r5 = r0;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x3u; }
    if (Z) { goto L_0015a358; }
L_0015a344:;
    r2 = r0;
    r0 = _cfg_rd32((r0 + 0x14u));
    _cfg_wr8((r2 + 0x11u), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015a344; }
L_0015a358:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr16((r4 + 0x34u), r0);
    _cfg_wr16((r4 + 0x36u), r0);
    r0 = r5;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x6cu));
    r0 = _cfg_rd16((r4 + 0x4u));
    r1 = (r1) | (0x8000u);
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x6cu), r1);
    _cfg_wr16((r4 + 0x4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r0 + 0x10u), r1);
    r1 = _cfg_rd16((r0 + 0x6cu));
    r1 = (r1) | (0x8u);
    _cfg_wr16((r0 + 0x6cu), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ed32c, 132)
extern "C" u32 engine_func_001ed32c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = engine_func_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001ed3a0; }
    r0 = engine_func_00289640(r0, r1, r2, r3);
    s[16] = 0x3f4ccccdu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ed374; }
    r0 = engine_func_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_001ed388; }
    r0 = engine_func_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    if (Z) { goto L_001ed3a0; }
L_001ed368:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001ed374:;
    s[0] = s[16];
    r1 = 0xau;
    r0 = (~(0x0u));
    r2 = 0x1u;
    goto L_001ed398;
L_001ed388:;
    s[0] = s[16];
    r1 = 0xcu;
    r0 = (~(0x0u));
    r2 = 0x0u;
L_001ed398:;
    r0 = eventCommand_func_0025955c(r0, r1, r2, r3);
    goto L_001ed368;
L_001ed3a0:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001b42ec, 136)
extern "C" u32 func_001b42ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (Z) { r0 = 0x44cd58u; }
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    if (Z) { r0 = _cfg_rd32((r0 + (r1 << 2u))); }
    if (Z) { goto L_001b4348; }
    r3 = 0x448e18u;
    r5 = 0x3e7u;
    r2 = 0x0u;
L_001b430c:;
    r12 = ((r2 << 3u)) - (r2);
    r4 = (r12) + ((r2 << 4u));
    r12 = _cfg_rd32((r3 + (r4 << 2u)));
    (void)_cfg_add_f(r12, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b435c; }
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z) { goto L_001b4350; }
    r12 = (r3) + ((r4 << 2u));
    r12 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z) { goto L_001b4350; }
    r0 = ((r2 << 3u)) - (r2);
    r0 = (r0) + ((r2 << 4u));
    r0 = (r3) + ((r0 << 2u));
    r0 = (r0) + (0x1cu);
L_001b4348:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_001b4350:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (N != V) { goto L_001b430c; }
L_001b435c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011c754, 140)
extern "C" u32 engine_func_0011c754(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = 0x4e6cd0u;
    r0 = r4;
    r0 = engine_func_002c3aa8(r0, r1, r2, r3);
    r5 = 0x471b10u;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0011c7b0; }
    r0 = nn_sdk_func_002c1570(r0, r1, r2, r3);
    r0 = 0x40b5ccu;
    r0 = engine_func_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = 0x40b5ccu;
    r0 = 0x472ad8u;
    r3 = 0x0u;
    r0 = nn_sdk_func_002c153c(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0011c7b0; }
    r5 = r0;
    r0 = r4;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0011c7b0:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    r5 = 0x0u;
    r0 = r4;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014d960, 140)
extern "C" u32 __h18_lift_0014d960(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d960");
extern "C" u32 __h18_lift_0014d960(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x14u);
    r6 = r1;
    r0 = r5;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0014d9dc; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r4 + 0x24u));
    r0 = _cfg_rd32((r0 + (r1 << 2u)));
    _cfg_wr32(r6, r0);
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) + (0x1u);
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x24u), r1);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0014d9cc; }
    r1 = 0x1u;
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002a4588(r0, r1, r2, r3);
L_0014d9cc:;
    r0 = r5;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0014d9dc:;
    r0 = r5;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015976c, 140)
extern "C" u32 func_0015976c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd8s((r0 + 0xdu));
    sp = (sp) - (0x18u);
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_001597e8; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001597e8; }
    r0 = 0x1u;
    _cfg_wr16((sp + 0x2u), r5);
    _cfg_wr16(sp, r0);
    r6 = _cfg_rd8s((r4 + 0xdu));
    r0 = engine_func_002bb7b0(r0, r1, r2, r3);
    r2 = sp;
    r1 = r6;
    r0 = func_0015616c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0xeu), r5); }
    r1 = _cfg_rd8((r4 + 0xeu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001597e0; }
    r1 = 0x4e8264u;
    r1 = _cfg_rd8((r1 + 0x19u));
    _cfg_wr8((r4 + 0xfu), r1);
L_001597e0:;
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001597e8:;
    sp = (sp) + (0x18u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001599b8, 140)
extern "C" u32 func_001599b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd8s((r0 + 0xdu));
    sp = (sp) - (0x38u);
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_00159a34; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00159a34; }
    r0 = 0x1u;
    _cfg_wr16((sp + 0x2u), r5);
    _cfg_wr16(sp, r0);
    r6 = _cfg_rd8s((r4 + 0xdu));
    r0 = engine_func_002bb7b0(r0, r1, r2, r3);
    r2 = sp;
    r1 = r6;
    r0 = func_00156208(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0xeu), r5); }
    r1 = _cfg_rd8((r4 + 0xeu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00159a2c; }
    r1 = 0x4e8264u;
    r1 = _cfg_rd8((r1 + 0x19u));
    _cfg_wr8((r4 + 0xfu), r1);
L_00159a2c:;
    sp = (sp) + (0x38u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00159a34:;
    sp = (sp) + (0x38u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00146d68, 144)
extern "C" u32 __h18_lift_00146d68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146d68");
extern "C" u32 __h18_lift_00146d68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r6 = r2;
    r2 = (sp) + (0x28u);
    r5 = r0;
    r0 = _cfg_rd32((sp + 0x34u));
    { u32 _b = r2;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r7 = r3;
    r8 = _cfg_rd32((sp + 0x30u));
    { u32 _a = (r1 + 0x4u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((sp + 0x8u), r0);
    r0 = r5;
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = _cfg_rd32(r1);
    r2 = r8;
    r1 = r12;
    r0 = __h18_call_0014f9a4(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00146de4; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    { u32 _a = (r5 + 0x20u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    if (Z) { goto L_00146dec; }
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = r5;
    r0 = __h18_call_0014faf0(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_00146dec; }
    r0 = r5;
    r0 = __h18_call_00146e08(r0, r1, r2, r3);
    r0 = r4;
L_00146de4:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00146dec:;
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x001596dc, 144)
extern "C" u32 func_001596dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r5 = r0;
    r0 = _cfg_rd8((r0 + 0xcu));
    sp = (sp) - (0x14u);
    r4 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00159704; }
    r0 = _cfg_rd8s((r5 + 0xdu));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00159710; }
L_00159704:;
    r0 = 0x0u;
L_00159708:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_00159710:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_00159704; }
    r0 = engine_func_002bb7b0(r0, r1, r2, r3);
    r2 = r4;
    r1 = 0x0u;
    r0 = func_0015cfe4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00159708; }
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = 0x2u;
    _cfg_wr16(sp, r0);
    r1 = _cfg_ror32(r1, _cfg_ror32(r1, 16u));
    _cfg_wr32((sp + 0x8u), r1);
    r0 = engine_func_002bb7b0(r0, r1, r2, r3);
    r2 = sp;
    r1 = r4;
    r0 = func_0015616c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0xdu), r4); }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001d1a8c, 144)
extern "C" u32 engine_func_001d1a8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x433048u;
    r4 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d1b08; }
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d1b10; }
    r0 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d1b10; }
    r4 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d1b08; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x18u), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d1afc; }
    r0 = ui_func_002c58f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d1afc; }
    r0 = camp_func_0027ebe4(r0, r1, r2, r3);
    r0 = engine_func_002b2520(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x1cu), r6);
L_001d1afc:;
    r0 = _cfg_rd32(r5);
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_001d1b08:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001d1b10:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00128610, 148)
extern "C" s32 ui_func_0013b9fc(s16*, s16*, s32, s32, s32, s32);
extern "C" s32 ui_func_0013b8f8(s16*, s16*, s32, s32, s32, s32);
extern "C" s16* func_0013bae0(s16*, s16*, s32, s32, s32, s32);

extern "C" __attribute__((minsize)) u32 func_00128610(
    s16* calibration, s16* output_x, s16* output_y,
    s32 sample_x, s32 sample_y) {
    register s32 sample_x_in_r2 asm("r2") = sample_x;
    register s32 sample_y_in_r3 asm("r3") = sample_y;
    asm volatile("" : "+r"(sample_x_in_r2), "+r"(sample_y_in_r3));
    switch (reinterpret_cast<const u8*>(calibration)[0x0C]) {
    case 0:
        return ui_func_0013b9fc(output_x, output_y, sample_x_in_r2, sample_y_in_r3,
                                calibration[0], calibration[3]);
    case 1:
        return ui_func_0013b8f8(output_x, output_y, sample_x_in_r2, sample_y_in_r3,
                                calibration[1], calibration[4]);
    case 2:
        return reinterpret_cast<u32>(func_0013bae0(
            output_x, output_y, sample_x_in_r2, sample_y_in_r3,
            calibration[2], calibration[5]));
    default:
        return static_cast<u32>(reinterpret_cast<std::uintptr_t>(calibration));
    }
}

// DECOMP_FUNC(0x0013c05c, 148)
extern "C" u32 func_0013c05c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (r1) + (r0);
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r0 = (r0) + (0x3u);
    r3 = (r1) & ~(0x3u);
    r4 = (r0) & ~(0x3u);
    r0 = (r4) - (r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0013c088; }
    r0 = (r3) - (r4);
    (void)_cfg_sub_f(r0, 0x34u, N, Z, C, V);
    if (C) { goto L_0013c090; }
L_0013c088:;
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0013c090:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { goto L_0013c0bc; }
    _cfg_wr32((r4 + 0x4u), r5);
    r0 = 0x420c2cu;
    r1 = (r4) + (0x1cu);
    _cfg_wr32((r4 + 0x8u), r5);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x18u), r5);
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x20u), r1);
L_0013c0bc:;
    r0 = (r4) + (0x34u);
    _cfg_wr32(sp, r2);
    r2 = r0;
    r1 = 0x46524d48u;
    r0 = r4;
    r0 = camp_func_00148388(r0, r1, r2, r3);
    { u32 _a = (r4 + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r12 = (r4) + (0x28u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r5);
    }
    r0 = r4;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014c0d4, 148)
extern "C" u32 func_0014c0d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x28u), r0);
    goto L_0014c0fc;
L_0014c0e8:;
    r0 = (r4) + (0x38u);
    r0 = engine_func_0014d9ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0014c154; }
L_0014c0fc:;
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = r4;
    r0 = engine_func_002a49fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0014c154; }
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = r4;
    r0 = engine_func_002a49fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0014c154; }
    r2 = 0x0u;
    r1 = r2;
    r0 = r4;
    r0 = engine_func_002a49fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0x28u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0014c0e8; }
L_0014c154:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    r1 = (~(0x0u));
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016c8a4, 148)
extern "C" u32 __h18_lift_0016c8a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016c8a4");
extern "C" u32 __h18_lift_0016c8a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x10u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x10u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x10u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x10u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x10u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d208(r0, r1, r2, r3);
    r11 = (r11) + (0x2000u);
    r0 = __h18_call_0016d208(r0, r1, r2, r3);
    r11 = (r11) - (0x2000u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016cb70(r0, r1, r2, r3);
    r11 = (r11) + (0x4u);
    r0 = __h18_call_0016cb70(r0, r1, r2, r3);
    r11 = (r11) - (0x4u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016cadc, 148)
extern "C" u32 __h18_lift_0016cadc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cadc");
extern "C" u32 __h18_lift_0016cadc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x10u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x10u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x10u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x10u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x10u;
    r0 = __h18_call_0016c98c(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d57c(r0, r1, r2, r3);
    r11 = (r11) + (0x2000u);
    r0 = __h18_call_0016d57c(r0, r1, r2, r3);
    r11 = (r11) - (0x2000u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016cd80(r0, r1, r2, r3);
    r11 = (r11) + (0x2u);
    r0 = __h18_call_0016cd80(r0, r1, r2, r3);
    r11 = (r11) - (0x2u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016ce20, 148)
extern "C" u32 __h18_lift_0016ce20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016ce20");
extern "C" u32 __h18_lift_0016ce20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x8u;
    r0 = __h18_call_0016c490(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x8u;
    r0 = __h18_call_0016c490(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x8u;
    r0 = __h18_call_0016c490(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x8u;
    r0 = __h18_call_0016c490(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x8u;
    r0 = __h18_call_0016c490(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016cfd8(r0, r1, r2, r3);
    r11 = (r11) + (0x1000u);
    r0 = __h18_call_0016cfd8(r0, r1, r2, r3);
    r11 = (r11) - (0x1000u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d208(r0, r1, r2, r3);
    r11 = (r11) + (0x8u);
    r0 = __h18_call_0016d208(r0, r1, r2, r3);
    r11 = (r11) - (0x8u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016cf44, 148)
extern "C" u32 __h18_lift_0016cf44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016cf44");
extern "C" u32 __h18_lift_0016cf44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x4u;
    r0 = __h18_call_0016c490(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x4u;
    r0 = __h18_call_0016c490(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x4u;
    r0 = __h18_call_0016c490(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x4u;
    r0 = __h18_call_0016c490(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x4u;
    r0 = __h18_call_0016c490(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d0e4(r0, r1, r2, r3);
    r11 = (r11) + (0x800u);
    r0 = __h18_call_0016d0e4(r0, r1, r2, r3);
    r11 = (r11) - (0x800u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d33c(r0, r1, r2, r3);
    r11 = (r11) + (0x8u);
    r0 = __h18_call_0016d33c(r0, r1, r2, r3);
    r11 = (r11) - (0x8u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016d174, 148)
extern "C" u32 __h18_lift_0016d174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d174");
extern "C" u32 __h18_lift_0016d174(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x8u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x8u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x8u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x8u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x8u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d33c(r0, r1, r2, r3);
    r11 = (r11) + (0x1000u);
    r0 = __h18_call_0016d33c(r0, r1, r2, r3);
    r11 = (r11) - (0x1000u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d57c(r0, r1, r2, r3);
    r11 = (r11) + (0x4u);
    r0 = __h18_call_0016d57c(r0, r1, r2, r3);
    r11 = (r11) - (0x4u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0016d2a8, 148)
extern "C" u32 __h18_lift_0016d2a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016d2a8");
extern "C" u32 __h18_lift_0016d2a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x4u;
    r6 = 0x4u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x8u;
    r6 = 0x4u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0xcu;
    r6 = 0x4u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x10u;
    r6 = 0x4u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r5 = 0x14u;
    r6 = 0x4u;
    r0 = __h18_call_0016c744(r0, r1, r2, r3);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d448(r0, r1, r2, r3);
    r11 = (r11) + (0x800u);
    r0 = __h18_call_0016d448(r0, r1, r2, r3);
    r11 = (r11) - (0x800u);
    sp += 4u;
    return r0;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_0016d6a0(r0, r1, r2, r3);
    r11 = (r11) + (0x4u);
    r0 = __h18_call_0016d6a0(r0, r1, r2, r3);
    r11 = (r11) - (0x4u);
    sp += 4u;
    return r0;
    return r0;
}
