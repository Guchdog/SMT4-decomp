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

extern "C" u32 __h18_call_002b761c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b761c"); // 0x002b761c
extern "C" u32 __h18_call_002bc0b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc0b4"); // 0x002bc0b4
extern "C" u32 __h18_call_002b7aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b7aa8"); // 0x002b7aa8
extern "C" u32 __h18_call_002b7584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7584"); // 0x002b7584
extern "C" u32 __h18_call_002c5188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5188"); // 0x002c5188
extern "C" u32 __h18_call_00288310(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00288310"); // 0x00288310
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_0034c584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Filter4Poly_func_0034c584"); // 0x0034c584
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_00348548(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FilterXPoly_func_00348548"); // 0x00348548


extern "C" u32 __h18_call_00259454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259454"); // 0x00259454
extern "C" u32 __h18_call_00259490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259490"); // 0x00259490
extern "C" u32 __h18_call_002bd1b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd1b0"); // 0x002bd1b0
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c


extern "C" u32 __h18_call_002a803c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a803c"); // 0x002a803c
extern "C" u32 __h18_call_003740f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003740f0"); // 0x003740f0


extern "C" u32 __h18_call_002409dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002409dc"); // 0x002409dc
extern "C" u32 __h18_call_00240ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00240ac0"); // 0x00240ac0
extern "C" u32 __h18_call_0024a9d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024a9d4"); // 0x0024a9d4
extern "C" u32 __h18_call_00262b60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00262b60"); // 0x00262b60
extern "C" u32 __h18_call_0027e964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e964"); // 0x0027e964
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b45f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b45f8"); // 0x002b45f8
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c


extern "C" u32 __h18_call_00245330(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00245330"); // 0x00245330
extern "C" u32 __h18_call_002691f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effGeometry_func_002691f0"); // 0x002691f0
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4


extern "C" u32 __h18_call_0024c4bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024c4bc"); // 0x0024c4bc
extern "C" u32 __h18_call_0024c500(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024c500"); // 0x0024c500
extern "C" u32 __h18_call_00294568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00294568"); // 0x00294568
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c


extern "C" u32 __h18_call_0023eb7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023eb7c"); // 0x0023eb7c
extern "C" u32 __h18_call_00254c6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00254c6c"); // 0x00254c6c
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002d5780(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d5780"); // 0x002d5780


extern "C" u32 __h18_call_002ad784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ad784"); // 0x002ad784


extern "C" u32 __h18_call_00237a94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00237a94"); // 0x00237a94
extern "C" u32 __h18_call_002390dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002390dc"); // 0x002390dc
extern "C" u32 __h18_call_00263534(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00263534"); // 0x00263534
extern "C" u32 __h18_call_002b73a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b73a4"); // 0x002b73a4
extern "C" u32 __h18_call_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b740c"); // 0x002b740c
extern "C" u32 __h18_call_00358874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00358874"); // 0x00358874


extern "C" u32 __h18_call_00269cb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00269cb8"); // 0x00269cb8


extern "C" u32 __h18_call_00138fc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00138fc0"); // 0x00138fc0
extern "C" u32 __h18_call_001464f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001464f8"); // 0x001464f8
extern "C" u32 __h18_call_002356ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002356ec"); // 0x002356ec
extern "C" u32 __h18_call_00235744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00235744"); // 0x00235744
extern "C" u32 __h18_call_00259490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259490"); // 0x00259490
extern "C" u32 __h18_call_00263978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_ShowMessage"); // 0x00263978
extern "C" u32 __h18_call_002a8898(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a8898"); // 0x002a8898
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_003491c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003491c8"); // 0x003491c8
extern "C" u32 __h18_call_003492a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003492a4"); // 0x003492a4
extern "C" u32 __h18_call_00385d34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00385d34"); // 0x00385d34


extern "C" u32 __h18_call_0022a5d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a5d8"); // 0x0022a5d8
extern "C" u32 __h18_call_0022a5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a5f8"); // 0x0022a5f8
extern "C" u32 __h18_call_00254ac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00254ac4"); // 0x00254ac4
extern "C" u32 __h18_call_002564cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002564cc"); // 0x002564cc
extern "C" u32 __h18_call_002820a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002820a4"); // 0x002820a4
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0"); // 0x002b93f0
extern "C" u32 __h18_call_002bb8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb8e4"); // 0x002bb8e4
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002c3714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c3714"); // 0x002c3714
extern "C" u32 __h18_call_002e0dd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e0dd0"); // 0x002e0dd0
extern "C" u32 __h18_call_002eba94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002eba94"); // 0x002eba94
extern "C" u32 __h18_call_00310448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00310448"); // 0x00310448
extern "C" u32 __h18_call_00357a28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00357a28"); // 0x00357a28


extern "C" u32 __h18_call_0023e48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023e48c"); // 0x0023e48c
extern "C" u32 __h18_call_0027054c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027054c"); // 0x0027054c
extern "C" u32 __h18_call_00277f9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_InitRuntimeMemory"); // 0x00277f9c
extern "C" u32 __h18_call_0027af3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027af3c"); // 0x0027af3c
extern "C" u32 __h18_call_0027b100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027b100"); // 0x0027b100
extern "C" u32 __h18_call_0027b424(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027b424"); // 0x0027b424
extern "C" u32 __h18_call_0027b4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027b4ec"); // 0x0027b4ec
extern "C" u32 __h18_call_0027b524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("02d_func_0027b524"); // 0x0027b524
extern "C" u32 __h18_call_00286604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00286604"); // 0x00286604
extern "C" u32 __h18_call_002a5078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a5078"); // 0x002a5078
extern "C" u32 __h18_call_002a84ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a84ec"); // 0x002a84ec
extern "C" u32 __h18_call_002b7b34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7b34"); // 0x002b7b34
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c3c18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3c18"); // 0x002c3c18
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_0034359c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0034359c"); // 0x0034359c
extern "C" u32 __h18_call_00387c18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00387c18"); // 0x00387c18



extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_00249950(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00249950
extern "C" u32 battle_func_00250800(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00250800
extern "C" u32 battle_func_0025779c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025779c
extern "C" u32 battle_func_002934d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002934d4
extern "C" u32 battle_func_0029abc0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029abc0
extern "C" u32 battle_func_0029ac70(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029ac70
extern "C" u32 battle_func_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae3f0
extern "C" u32 battle_func_002ae464(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae464
extern "C" u32 battle_func_002b8d24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b8d24
extern "C" u32 battle_func_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf41c
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 camp_func_002840b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002840b8
extern "C" u32 camp_func_0029c56c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029c56c
extern "C" u32 camp_func_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a89e4
extern "C" u32 camp_func_002b9008(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b9008
extern "C" u32 camp_func_002bc26c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bc26c
extern "C" u32 camp_func_002c3b44(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3b44
extern "C" u32 camp_func_00385f98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00385f98
extern "C" u32 camp_func_00387a70(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00387a70
extern "C" u32 camp_func_003894b0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003894b0
extern "C" u32 effParts_func_001e1970(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001e1970
extern "C" u32 engine_func_00120e14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00120e14
extern "C" u32 engine_func_00128258(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00128258
extern "C" u32 engine_func_001284a8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001284a8
extern "C" u32 engine_func_002469c0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002469c0
extern "C" u32 engine_func_00246a4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00246a4c
extern "C" u32 engine_func_0024bd24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024bd24
extern "C" u32 engine_func_0025c110(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025c110
extern "C" u32 engine_func_00262c1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00262c1c
extern "C" u32 engine_func_0026e8fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026e8fc
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aa7f4
extern "C" u32 engine_func_002abdb0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002abdb0
extern "C" u32 engine_func_002abe74(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002abe74
extern "C" u32 engine_func_002ae074(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae074
extern "C" u32 engine_func_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aea7c
extern "C" u32 engine_func_002bce48(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bce48
extern "C" u32 engine_func_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf86c
extern "C" u32 engine_func_002c028c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c028c
extern "C" u32 engine_func_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0bcc
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c583c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c583c
extern "C" u32 engine_func_002f3210(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002f3210
extern "C" u32 engine_func_00335414(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00335414
extern "C" u32 func_0024c740(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024c740
extern "C" u32 func_00250614(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00250614
extern "C" u32 func_002c14b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c14b8
extern "C" u32 func_002c14e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c14e4
extern "C" u32 nn_sdk_func_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bbd10
extern "C" u32 script_vm_func_001a15a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001a15a0
extern "C" u32 script_vm_func_001dbaa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001dbaa0
extern "C" u32 script_vm_func_00264670(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00264670
extern "C" u32 script_vm_func_00266704(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00266704
extern "C" u32 script_vm_func_002668cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002668cc
extern "C" u32 script_vm_func_0026fbd0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026fbd0
extern "C" u32 script_vm_func_00270298(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00270298
extern "C" u32 script_vm_func_002711e0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002711e0
extern "C" u32 script_vm_func_00273ec4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00273ec4
extern "C" u32 script_vm_func_00273fa4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00273fa4
extern "C" u32 script_vm_func_0027605c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027605c
extern "C" u32 script_vm_func_002760bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002760bc
extern "C" u32 script_vm_func_00287afc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00287afc
extern "C" u32 script_vm_func_00290694(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00290694
extern "C" u32 script_vm_func_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291a5c
extern "C" u32 script_vm_func_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7aa0
extern "C" u32 script_vm_func_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aeb2c
extern "C" u32 script_vm_func_002b6700(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6700
extern "C" u32 script_vm_func_002b91c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b91c4
extern "C" u32 script_vm_func_002bc210(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bc210
extern "C" u32 script_vm_func_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf9e8
extern "C" u32 ui_func_0012954c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0012954c
extern "C" u32 ui_func_001d03a4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001d03a4
extern "C" u32 ui_func_00243234(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00243234
extern "C" u32 ui_func_002637b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002637b4
extern "C" u32 ui_func_002891c8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002891c8
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002940ac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002940ac
extern "C" u32 ui_func_0029411c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029411c
extern "C" u32 ui_func_002a5058(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a5058
extern "C" u32 ui_func_002a5a48(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a5a48
extern "C" u32 ui_func_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a63f8
extern "C" u32 ui_func_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bcf58
extern "C" u32 ui_func_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002be7fc
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1d3c
extern "C" u32 ui_func_00335db4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00335db4


// Batch 37 C: smallest safe ARM TODOs; exact raw halfword encodings with bounded trailing regions.

// DECOMP_FUNC(0x002d1840, 44)
extern "C" u32 __h18_lift_002d1840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d1840");
extern "C" u32 __h18_lift_002d1840(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002d1864; }
    r1 = _cfg_rd32((r0 + 0x2cu));
    r2 = 0x4727a8u;
    r1 = (r1) + ((r1 << 1u));
    r1 = (r2) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x10u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002d1864:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c153c, 52)
extern "C" u32 nn_sdk_func_002c153c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x471b90u;
    r12 = _cfg_rd32(r12);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0xd8a067f8u; }
    if (Z || (N != V)) { goto L_002c1560; }
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0xd9006405u; }
    if (!Z && (N == V)) { goto L_002c1560; }
    return ui_func_0012954c(r0, r1, r2, r3);
L_002c1560:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c57c4, 56)
extern "C" u32 engine_func_002c57c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x44e3b0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = 0x0u;
    if (!Z) { r4 = 0x0u; }
    _cfg_wr8(r0, r1);
    if (Z) { goto L_002c57f4; }
    r0 = 0x3u;
    r0 = func_002c14e4(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return func_002c14b8(r0, r1, r2, r3);
L_002c57f4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c5fbc, 56)
extern "C" u32 engine_func_002c5fbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_00128258(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (!N) { goto L_002c5fe0; }
    r1 = 0x2c5fd4u;
    r2 = (((r0 >> 31u)) >= 32u ? 0u : ((r2) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_002c5fe0; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return nn_sdk_func_002bbd10(r0, r1, r2, r3);
L_002c5fe0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    r0 = (r0) + (0x3400u);
    r2 = (((r2 << 1u)) >= 32u ? 0u : ((r2) << (((r2 << 1u)) & 31u)));
    r0 = (r0) + (0xf8u);
    r0 = r0;
    return r0;
}

// DECOMP_FUNC(0x002e1ac8, 56)
extern "C" u32 func_002e1ac8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (C) { goto L_002e1af8; }
    r2 = 0x43e2a8u;
    r1 = (r0) + ((r0 << 1u));
    r1 = (r1) + ((r0 << 4u));
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = (r2) + (0x88u);
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0x24400u);
    r0 = (r0) + (0x38cu);
    r1 = 0x4cu;
    return camp_func_002c3b44(r0, r1, r2, r3);
L_002e1af8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002db990, 64)
extern "C" u32 ui_func_002db990(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x432fe0u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002db9c8; }
    r0 = _cfg_rd32(r0);
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002db9c8; }
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return battle_func_002c45b8(r0, r1, r2, r3);
L_002db9c8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f5988, 64)
extern "C" u32 script_vm_func_002f5988(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x43dfc0u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f59c0; }
    r0 = _cfg_rd32(r0);
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f59c0; }
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return battle_func_002c45b8(r0, r1, r2, r3);
L_002f59c0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fe318, 64)
extern "C" u32 camp_func_002fe318(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x43dc88u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fe350; }
    r0 = _cfg_rd32(r0);
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fe350; }
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return battle_func_002c45b8(r0, r1, r2, r3);
L_002fe350:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c14f4, 72)
extern "C" u32 __h18_lift_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4");
extern "C" u32 __h18_lift_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_logic_f((r0) & (0x80000000u), N, Z);
    r2 = (r0 >> 27u);
    if (!Z) { r2 = (r2) - (0x20u); }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_add_f(r2, 0x7u, N, Z, C, V); }
    if (Z) { goto L_002c1530; }
    r2 = 0x4d4200u;
    r12 = 0xbca3u;
    r3 = 0x0u;
    _cfg_wr8((r2 + 0x1u), r3);
    _cfg_wr16((r2 + 0x2u), r12);
    _cfg_wr8(r2, r3);
    { u32 _a = (r2 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = r2;
    return __h18_call_002ad784(r0, r1, r2, r3);
L_002c1530:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d1a9c, 76)
extern "C" u32 script_vm_func_002d1a9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447060u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d1ae0; }
    r0 = script_vm_func_00273fa4(r0, r1, r2, r3);
    r0 = script_vm_func_00273ec4(r0, r1, r2, r3);
    r0 = (r4) + (0xecu);
    r0 = script_vm_func_00264670(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r2 = _cfg_rd32((r4 + 0x48u));
    r1 = (r0) - (0x64u);
    r0 = (r4) + (0xecu);
    r0 = script_vm_func_002668cc(r0, r1, r2, r3);
    r0 = (r4) + (0xecu);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return script_vm_func_00266704(r0, r1, r2, r3);
L_002d1ae0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fc120, 76)
extern "C" u32 ui_func_002fc120(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x432ce0u;
    r2 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_002fc15c; }
    (void)_cfg_sub_f(r0, 0x3du, N, Z, C, V);
    if (Z) { goto L_002fc160; }
    r1 = r0;
    r0 = r2;
    r0 = ui_func_001d03a4(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = (r1) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x594u));
    r0 = (r0) + (0x6u);
L_002fc15c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002fc160:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return ui_func_002891c8(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002c8a28, 80)
extern "C" u32 func_002c8a28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447a78u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c8a68; }
    r0 = 0x49f91cu;
    r1 = 0x447a78u;
    r2 = _cfg_rd32(r0);
    r0 = 0x44ea00u;
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r2, 0x64u, N, Z, C, V);
    r0 = _cfg_rd32(r0);
    if (N != V) { goto L_002c8a60; }
    r1 = _cfg_rd32((r1 + 0x88u));
    return ui_func_002c1d3c(r0, r1, r2, r3);
L_002c8a60:;
    r1 = _cfg_rd32((r1 + 0x68u));
    return ui_func_002c1d3c(r0, r1, r2, r3);
L_002c8a68:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0032fef4, 88)
extern "C" u32 camp_func_0032fef4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43e158u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r1 = (0x32ff04u) + (0x28u);
    r4 = _cfg_rd32(r0);
    r0 = (r4) + (0xc4u);
    r0 = ui_func_002be7fc(r0, r1, r2, r3);
    r5 = 0x1u;
    _cfg_wr8((r4 + 0x14u), r5);
    r0 = 0x10001fdu;
    _cfg_wr32((r4 + 0x8u), r5);
    r0 = script_vm_func_002bf9e8(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fad88, 92)
extern "C" u32 __h18_lift_002fad88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002fad88");
extern "C" u32 __h18_lift_002fad88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x38u));
    r5 = 0x472840u;
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x34u));
    r1 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = r4;
    _cfg_wr32((r4 + 0x34u), r1);
    if (Z || (N != V)) { goto L_002faddc; }
    r1 = _cfg_rd32((r0 + 0x38u));
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x14u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002faddc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f9860, 96)
extern "C" u32 __h18_lift_002f9860(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f9860");
extern "C" u32 __h18_lift_002f9860(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x38u));
    r5 = 0x472718u;
    r0 = (r0) + ((r0 << 1u));
    r0 = (r5) + ((r0 << 3u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = __h18_call_00269cb8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x34u));
    r1 = (r1) + (r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = r4;
    _cfg_wr32((r4 + 0x34u), r1);
    if (Z || (N != V)) { goto L_002f98b8; }
    r1 = _cfg_rd32((r0 + 0x38u));
    r1 = (r1) + ((r1 << 1u));
    r1 = (r5) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x10u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002f98b8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036f2d8, 96)
extern "C" u32 func_0036f2d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r3 = _cfg_rd32(r2);
    r4 = r1;
    r1 = 0x44e8e8u;
    r0 = 0x0u;
    r2 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r2, 0x80000000u, N, Z, C, V);
    if (Z) { goto L_0036f320; }
    (void)_cfg_sub_f(r2, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_0036f31c; }
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = r4;
    r0 = r3;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036f314:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x4u), r4); }
L_0036f31c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0036f320:;
    r2 = _cfg_rd32(r1);
    r1 = r4;
    r0 = r3;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    goto L_0036f314;
    return r0;
}

// DECOMP_FUNC(0x002f25d0, 100)
extern "C" u32 func_002f25d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r5 = r1;
    r0 = battle_func_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x63u; }
    if (!Z) { goto L_002f25fc; }
    r0 = _cfg_rd32(r4);
    r0 = func_00250614(r0, r1, r2, r3);
    r6 = r0;
L_002f25fc:;
    r0 = _cfg_rd32(r5);
    r0 = battle_func_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32(r5); }
    if (!Z) { r0 = 0x63u; }
    if (Z) { r0 = func_00250614(r0, r1, r2, r3); }
    r0 = _cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002f2630; }
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return battle_func_00249950(r0, r1, r2, r3);
L_002f2630:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e6bec, 104)
extern "C" u32 __h18_lift_003e6bec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6bec");
extern "C" u32 __h18_lift_003e6bec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r3 = _cfg_rd16((r0 + 0x10u));
    r12 = 0x5001u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r2 = (r0) + (0x14u);
    r1 = r5;
    if (Z || (N != V)) { goto L_003e6c34; }
L_003e6c0c:;
    r4 = (r1) + ((r1 << 1u));
    r4 = (r2) + ((r4 << 2u));
    r4 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r4, r12, N, Z, C, V);
    if (!Z) { goto L_003e6c40; }
    r1 = (r1) + ((r1 << 1u));
    r1 = _cfg_add_f(r2, (r1 << 2u), N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r5 = (r1) + (r0); }
L_003e6c34:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_003e6c40:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003e6c0c; }
    goto L_003e6c34;
    return r0;
}

// DECOMP_FUNC(0x003e876c, 104)
extern "C" u32 __h18_lift_003e876c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e876c");
extern "C" u32 __h18_lift_003e876c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r3 = _cfg_rd16((r0 + 0x10u));
    r12 = 0x7001u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r2 = (r0) + (0x14u);
    r1 = r5;
    if (Z || (N != V)) { goto L_003e87b4; }
L_003e878c:;
    r4 = (r1) + ((r1 << 1u));
    r4 = (r2) + ((r4 << 2u));
    r4 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r4, r12, N, Z, C, V);
    if (!Z) { goto L_003e87c0; }
    r1 = (r1) + ((r1 << 1u));
    r1 = _cfg_add_f(r2, (r1 << 2u), N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r5 = (r1) + (r0); }
L_003e87b4:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
L_003e87c0:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003e878c; }
    goto L_003e87b4;
    return r0;
}

// DECOMP_FUNC(0x002c3568, 108)
extern "C" u32 script_vm_func_002c3568(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32(r0);
    r1 = 0x44e8c4u;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x20000009u, N, Z, C, V);
    if (Z) { goto L_002c35bc; }
    if (!Z && (N == V)) { goto L_002c3598; }
    (void)_cfg_sub_f(r2, 0x20000002u, N, Z, C, V);
    if (Z) { goto L_002c35c4; }
    (void)_cfg_sub_f(r2, 0x20000004u, N, Z, C, V);
    if (!Z) { goto L_002c35cc; }
    r1 = _cfg_rd32((r1 + 0x8u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002c3598:;
    r2 = (r2) - (0x10u);
    r2 = _cfg_sub_f(r2, 0x20000001u, N, Z, C, V);
    if (Z) { goto L_002c35b4; }
    (void)_cfg_sub_f(r2, 0x10u, N, Z, C, V);
    if (!Z) { goto L_002c35cc; }
    r1 = _cfg_rd32((r1 + 0x10u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002c35b4:;
    r1 = _cfg_rd32(r1);
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002c35bc:;
    r1 = _cfg_rd32((r1 + 0x4u));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002c35c4:;
    r1 = _cfg_rd32((r1 + 0xcu));
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002c35cc:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c9fdc, 108)
extern "C" u32 ui_func_002c9fdc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x435d60u;
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_002ca008; }
    r1 = r0;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r2;
    return ui_func_00335db4(r0, r1, r2, r3);
L_002ca008:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cc110, 108)
extern "C" u32 script_vm_func_002cc110(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x4e1f68u;
    r2 = (r3) + (0x400u);
    r3 = (r3) + (0x1000u);
    r3 = (r3) + (0x184u);
    r2 = (r2) + (0x384u);
    r3 = _cfg_rd8((r3 + 0x48u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cc174; }
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (C) { goto L_002cc174; }
    r3 = (r0) + ((r0 << 1u));
    s[0] = _cfg_rd32(r1);
    r12 = (r2) + ((r3 << 2u));
    r3 = (r12) + (0x800u);
    r0 = (r0) + ((r0 << 5u));
    _cfg_wr32((r3 + 0xbcu), s[0]);
    s[0] = _cfg_rd32((r1 + 0x4u));
    r0 = (r2) + ((r0 << 2u));
    _cfg_wr32((r3 + 0xc0u), s[0]);
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = (r0) + (0x3cu);
    _cfg_wr32((r12 + 0x8c4u), r1);
    r1 = (r12) + (0x800u);
    r1 = (r1) + (0xbcu);
    return engine_func_00120e14(r0, r1, r2, r3);
L_002cc174:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e0cc0, 108)
extern "C" u32 func_002e0cc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0xc8u, N, Z, C, V);
    if (Z || (N != V)) { r2 = 0x432cf8u; }
    if (Z || (N != V)) { r1 = 0x0u; }
    if (Z || (N != V)) { goto L_002e0cd4; }
    return ui_func_002891c8(r0, r1, r2, r3);
L_002e0cd4:;
    r3 = (r1) + ((r1 << 3u));
    r3 = (r2) + ((r3 << 2u));
    r12 = _cfg_rd16s(r3);
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z) { goto L_002e0cf8; }
    r0 = (r1) + ((r1 << 3u));
    r0 = (r2) + ((r0 << 2u));
    r0 = (r0) + (0x6u);
    return r0;
L_002e0cf8:;
    r3 = _cfg_rd16s((r3 + 0x24u));
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z) { goto L_002e0d14; }
    r0 = (r1) + ((r1 << 3u));
    r0 = (r2) + ((r0 << 2u));
    r0 = (r0) + (0x2au);
    return r0;
L_002e0d14:;
    r1 = (r1) + (0x2u);
    (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V);
    if (N != V) { goto L_002e0cd4; }
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c5468, 112)
extern "C" u32 engine_func_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x1ff80000u;
    r3 = 0x44e7a8u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    _cfg_logic_f((r0) & (0x80000000u), N, Z);
    r2 = _cfg_rd8((r2 + 0x14u));
    r3 = _cfg_rd8s(r3);
    r1 = (((r0 >> 27u)) >= 32u ? 0u : ((r1) >> (((r0 >> 27u)) & 31u)));
    if (!Z) { r1 = (r1) - (0x20u); }
    r2 = (r2) & (0x1u);
    r2 = (r2) | (r3); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_002c54b0; }
    (void)_cfg_add_f(r1, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V); }
    if (Z) { goto L_002c54cc; }
    r2 = _cfg_rd32((sp + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x0u;
    return engine_func_001284a8(r0, r1, r2, r3);
L_002c54b0:;
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002c54c4; }
    r2 = _cfg_rd32((sp + 0x4u));
    r1 = 0x0u;
    r0 = engine_func_001284a8(r0, r1, r2, r3);
L_002c54c4:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return engine_func_002bce48(r0, r1, r2, r3);
L_002c54cc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cda4c, 116)
extern "C" u32 engine_func_002cda4c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = (r0) - (0x1600u);
    r1 = _cfg_sub_f(r1, 0x4fu, N, Z, C, V);
    if (!Z) { goto L_002cdaa4; }
    r0 = script_vm_func_002760bc(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r2 = 0x65u;
    r3 = 0x5u;
    r4 = (r0) + (0x31cu);
    s[0] = 0x43340000u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    }
    r2 = (r0) + (0x324u);
    _cfg_wr32((r0 + 0x330u), s[0]);
    s[1] = 0xc63b8000u;
    s[2] = 0x42d60000u;
    s[3] = 0x4538e000u;
    _cfg_wr32((r0 + 0x334u), s[0]);
    r1 = 0x1u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    _cfg_wr8((r0 + 0x284u), r1);
L_002cdaa4:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dc6c4, 116)
extern "C" u32 func_002dc6c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x4u));
    r4 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r5);
    if (N == V) { goto L_002dc6ec; }
    r1 = 0x1u;
    r0 = battle_func_0029ac70(r0, r1, r2, r3);
    goto L_002dc6f4;
L_002dc6ec:;
    /* nop */
    r0 = battle_func_0029abc0(r0, r1, r2, r3);
L_002dc6f4:;
    r6 = r0;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    if (N == V) { goto L_002dc714; }
    r1 = 0x1u;
    r0 = battle_func_0029ac70(r0, r1, r2, r3);
    goto L_002dc71c;
L_002dc714:;
    /* nop */
    r0 = battle_func_0029abc0(r0, r1, r2, r3);
L_002dc71c:;
    r0 = _cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_002dc734; }
    r1 = r4;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return battle_func_00249950(r0, r1, r2, r3);
L_002dc734:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c9ba4, 120)
extern "C" u32 engine_func_002c9ba4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x3u;
    r0 = 0x2du;
    r0 = Tbb_GetGlobalSubTable(r0, r1, r2, r3);
    r5 = r0;
    r0 = Tbb_GetPayloadData(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = Tbb_GetRowCount(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 1u)); }
    if (!C) { r0 = (r6) + ((r0 << 3u)); }
    if (!C) { goto L_002c9c14; }
    r6 = 0x433158u;
    r2 = 0x3u;
    r1 = 0x25u;
    r0 = _cfg_rd32(r6);
    r0 = engine_func_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r0 = 0x0u; }
    if (!C || Z) { goto L_002c9c14; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return camp_func_00385f98(r0, r1, r2, r3);
L_002c9c14:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e0078, 120)
extern "C" u32 camp_func_002e0078(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x1u;
    r0 = 0x2du;
    r0 = Tbb_GetGlobalSubTable(r0, r1, r2, r3);
    r5 = r0;
    r0 = Tbb_GetPayloadData(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = Tbb_GetRowCount(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 1u)); }
    if (!C) { r0 = (r6) + ((r0 << 2u)); }
    if (!C) { goto L_002e00e8; }
    r6 = 0x433158u;
    r2 = 0x1u;
    r1 = 0x25u;
    r0 = _cfg_rd32(r6);
    r0 = engine_func_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r0 = 0x0u; }
    if (!C || Z) { goto L_002e00e8; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return camp_func_00387a70(r0, r1, r2, r3);
L_002e00e8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f4754, 120)
extern "C" u32 engine_func_002f4754(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x1u;
    r0 = 0x2au;
    r0 = Tbb_GetGlobalSubTable(r0, r1, r2, r3);
    r5 = r0;
    r0 = Tbb_GetPayloadData(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = Tbb_GetRowCount(r0, r1, r2, r3);
    r5 = r0;
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C) { r0 = (r4) + ((r4 << 1u)); }
    if (!C) { r0 = (r6) + ((r0 << 2u)); }
    if (!C) { goto L_002f47c4; }
    r6 = 0x433158u;
    r2 = 0x0u;
    r1 = 0x24u;
    r0 = _cfg_rd32(r6);
    r0 = engine_func_0025c110(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r0 = 0x0u; }
    if (!C || Z) { goto L_002f47c4; }
    r0 = _cfg_rd32(r6);
    r1 = (r4) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return camp_func_003894b0(r0, r1, r2, r3);
L_002f47c4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036f420, 124)
extern "C" u32 __h18_lift_0036f420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036f420");
extern "C" u32 __h18_lift_0036f420(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0036f468; }
    r2 = 0x44e334u;
    r1 = 0x102u;
    _cfg_logic_f((r0) & (0x2u), N, Z);
    r6 = 0x0u;
    r12 = _cfg_rd32(r2);
    r2 = _cfg_rd32((r4 + 0xcu));
    if (Z) { goto L_0036f46c; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036f468; }
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0036f480; }
L_0036f464:;
    _cfg_wr32((r4 + 0xcu), r6);
L_0036f468:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0036f46c:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036f468; }
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036f464; }
L_0036f480:;
    r3 = _cfg_rd32((r4 + 0x1cu));
    r5 = (r4) + (0x1cu);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
    goto L_0036f464;
    return r0;
}

// DECOMP_FUNC(0x002f6a3c, 132)
extern "C" u32 ui_func_002f6a3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = ui_func_002a5058(r0, r1, r2, r3);
    r0 = r4;
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((r0 + 0x5e8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r6 + 0x5ecu)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V); }
    if (Z) { goto L_002f6a74; }
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = camp_func_0029c56c(r0, r1, r2, r3); }
L_002f6a74:;
    r7 = 0x0u;
    _cfg_wr32((r6 + 0x5e8u), r7);
    r4 = r7;
    _cfg_wr32((r6 + 0x5e4u), r7);
L_002f6a84:;
    r5 = (r6) + ((r4 << 2u));
    r0 = _cfg_rd32((r5 + 0x6c8u));
    r0 = ui_func_002637b4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x658u));
    /* nop */
    r0 = script_vm_func_002a7aa0(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x1cu, N, Z, C, V);
    if (!C) { goto L_002f6a84; }
    r4 = 0x43dfc0u;
    r0 = _cfg_rd32(r4);
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c5ff4, 136)
extern "C" u32 engine_func_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (!C || Z) { goto L_002c605c; }
    r12 = (r0) & (0x3u); _cfg_logic_f(r12, N, Z);
    if (Z) { goto L_002c6028; }
    r3 = _cfg_rd8(r1);
    r1 = (r1 + 0x1u);
    (void)_cfg_sub_f(r12, 0x2u, N, Z, C, V);
    r2 = (r2) + (r12);
    if (!C || Z) { r12 = _cfg_rd8(r1); r1 = (r1 + 0x1u); }
    _cfg_wr8(r0, r3);
    r0 = (r0 + 0x1u);
    if (!C) { r3 = _cfg_rd8(r1); r1 = (r1 + 0x1u); }
    if (!C || Z) { _cfg_wr8(r0, r12); r0 = (r0 + 0x1u); }
    r2 = (r2) - (0x4u);
    if (!C) { _cfg_wr8(r0, r3); r0 = (r0 + 0x1u); }
L_002c6028:;
    r3 = (r1) & (0x3u); _cfg_logic_f(r3, N, Z);
    if (Z) { return ui_func_002bcf58(r0, r1, r2, r3); }
    r2 = _cfg_sub_f(r2, 0x8u, N, Z, C, V);
L_002c6034:;
    if (!C) { goto L_002c604c; }
    r3 = _cfg_rd32(r1);
    r1 = (r1 + 0x4u);
    r2 = _cfg_sub_f(r2, 0x8u, N, Z, C, V);
    r12 = _cfg_rd32(r1);
    r1 = (r1 + 0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    r0 = _b + 8u;
    }
    goto L_002c6034;
L_002c604c:;
    r2 = _cfg_add_f(r2, 0x4u, N, Z, C, V);
    if (!N) { r3 = _cfg_rd32(r1); r1 = (r1 + 0x4u); }
    if (!N) { _cfg_wr32(r0, r3); r0 = (r0 + 0x4u); }
    r0 = r0;
L_002c605c:;
    r2 = (((r2 << 31u)) >= 32u ? 0u : ((r2) << (((r2 << 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (C) { r3 = _cfg_rd8(r1); r1 = (r1 + 0x1u); }
    if (C) { r12 = _cfg_rd8(r1); r1 = (r1 + 0x1u); }
    if (N) { r2 = _cfg_rd8(r1); r1 = (r1 + 0x1u); }
    if (C) { _cfg_wr8(r0, r3); r0 = (r0 + 0x1u); }
    if (C) { _cfg_wr8(r0, r12); r0 = (r0 + 0x1u); }
    if (N) { _cfg_wr8(r0, r2); r0 = (r0 + 0x1u); }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c163c, 136)
extern "C" u32 engine_func_003c163c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = 0x5u;
    _cfg_wr32((r4 + 0xa0u), r0);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r0 = (r4) + (0x48u);
    if (!Z) { (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V); }
    r5 = 0x0u;
    r2 = 0x1u;
    if (Z) { s[0] = 0x3fd9999au; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    if (Z) { goto L_003c16a8; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { s[0] = 0x3fb33333u; }
    if (!Z) { _cfg_wr32((r4 + 0xa4u), s[0]); }
    if (Z) { s[0] = 0x3f000000u; }
    if (Z) { goto L_003c16a8; }
L_003c1680:;
    r0 = 0x1u;
    r0 = engine_func_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = 0x3f800000u; }
    if (!Z) { s[0] = 0xbf800000u; }
    _cfg_wr32((r4 + 0xb8u), s[0]);
    r0 = _cfg_rd32((r4 + 0xa4u));
    _cfg_wr32((r4 + 0xb0u), r5);
    r4 = (r4 + 0xb0u);
    _cfg_wr32((r4 + 0x2cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c16a8:;
    _cfg_wr32((r4 + 0xa4u), s[0]);
    goto L_003c1680;
    return r0;
}

// DECOMP_FUNC(0x003c1c54, 136)
extern "C" u32 engine_func_003c1c54(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = 0xfu;
    _cfg_wr32((r4 + 0xa0u), r0);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r0 = (r4) + (0x48u);
    if (!Z) { (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V); }
    r5 = 0x0u;
    r2 = 0x1u;
    if (Z) { s[0] = 0x3fd9999au; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    if (Z) { goto L_003c1cc0; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { s[0] = 0x3fb33333u; }
    if (!Z) { _cfg_wr32((r4 + 0xa4u), s[0]); }
    if (Z) { s[0] = 0x3f000000u; }
    if (Z) { goto L_003c1cc0; }
L_003c1c98:;
    r0 = 0x1u;
    r0 = engine_func_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = 0x3f800000u; }
    if (!Z) { s[0] = 0xbf800000u; }
    _cfg_wr32((r4 + 0xb8u), s[0]);
    r0 = _cfg_rd32((r4 + 0xa4u));
    _cfg_wr32((r4 + 0xb0u), r5);
    r4 = (r4 + 0xb0u);
    _cfg_wr32((r4 + 0x2cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c1cc0:;
    _cfg_wr32((r4 + 0xa4u), s[0]);
    goto L_003c1c98;
    return r0;
}

// DECOMP_FUNC(0x002c6ca4, 140)
extern "C" u32 battle_func_002c6ca4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r1;
    r0 = _cfg_rd32(r0);
    r0 = battle_func_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = 0x63u; }
    if (!Z) { r6 = 0x0u; }
    if (!Z) { goto L_002c6ce0; }
    r0 = _cfg_rd32(r4);
    r0 = func_0024c740(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32(r4);
    r0 = battle_func_002ae3f0(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0x2cu));
L_002c6ce0:;
    r0 = _cfg_rd32(r5);
    r0 = battle_func_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x63u; }
    if (!Z) { r1 = 0x0u; }
    if (!Z) { goto L_002c6d10; }
    r0 = _cfg_rd32(r5);
    r0 = func_0024c740(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32(r5);
    r0 = battle_func_002ae3f0(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2cu));
L_002c6d10:;
    r0 = _cfg_sub_f(r8, r7, N, Z, C, V);
    if (Z) { r0 = _cfg_sub_f(r1, r6, N, Z, C, V); }
    if (!Z) { goto L_002c6d2c; }
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return battle_func_0025779c(r0, r1, r2, r3);
L_002c6d2c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e1fb4, 140)
extern "C" u32 script_vm_func_002e1fb4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x43ded0u;
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e2034; }
    r0 = _cfg_rd32(r0);
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e2034; }
    r5 = 0x493790u;
    r4 = 0x0u;
    r7 = r4;
L_002e1fe4:;
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002e2010; }
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    r1 = 0x0u;
    r0 = engine_func_0026e8fc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + (r4 << 2u)));
    /* nop */
    r0 = script_vm_func_001dbaa0(r0, r1, r2, r3);
L_002e2010:;
    _cfg_wr32((r5 + (r4 << 2u)), r7);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002e1fe4; }
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return battle_func_002c45b8(r0, r1, r2, r3);
L_002e2034:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f80e4, 140)
extern "C" u32 battle_func_002f80e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r1;
    r0 = _cfg_rd32(r0);
    r0 = battle_func_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = 0x63u; }
    if (!Z) { r6 = 0x0u; }
    if (!Z) { goto L_002f8120; }
    r0 = _cfg_rd32(r4);
    r0 = func_0024c740(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32(r4);
    r0 = battle_func_002ae3f0(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0x2cu));
L_002f8120:;
    r0 = _cfg_rd32(r5);
    r0 = battle_func_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x63u; }
    if (!Z) { r1 = 0x0u; }
    if (!Z) { goto L_002f8150; }
    r0 = _cfg_rd32(r5);
    r0 = func_0024c740(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32(r5);
    r0 = battle_func_002ae3f0(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2cu));
L_002f8150:;
    r0 = _cfg_sub_f(r7, r8, N, Z, C, V);
    if (Z) { r0 = _cfg_sub_f(r6, r1, N, Z, C, V); }
    if (!Z) { goto L_002f816c; }
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return battle_func_00249950(r0, r1, r2, r3);
L_002f816c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00394c9c, 140)
extern "C" u32 engine_func_00394c9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r6 = r1;
    r5 = r2;
    r0 = 0x1u;
    r0 = engine_func_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x43988cu; }
    if (Z) { r3 = 0x0u; }
    if (!Z) { goto L_00394d08; }
L_00394cc8:;
    r1 = (r2) + ((r0 << 4u));
    r12 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!Z) { goto L_00394d14; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd32((r1 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00394d08; }
    _cfg_wr32(sp, r3);
    _cfg_wr32((sp + 0x4u), r3);
    _cfg_wr32((sp + 0x8u), r3);
    r0 = _cfg_rd16((r1 + 0xcu));
    r3 = 0x1u;
    r1 = r6;
    r0 = (r0) + (r5);
    r0 = battle_func_00250800(r0, r1, r2, r3);
L_00394d08:;
    sp = (sp) + (0x10u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00394d14:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00394cc8; }
    goto L_00394d08;
    return r0;
}

// DECOMP_FUNC(0x002c7938, 144)
extern "C" u32 __h18_lift_002c7938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c7938");
extern "C" u32 __h18_lift_002c7938(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (~(0x0u));
    r4 = _cfg_rd32((r0 + 0x8cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x464110u; }
    if (!Z) { r8 = (~(0x0u)); }
    if (Z) { goto L_002c79ac; }
L_002c7958:;
    r0 = _cfg_rd32((r4 + 0x90u));
    r1 = _cfg_rd16((r0 + 0x4u));
    r1 = (r1) + ((r1 << 4u));
    r1 = (r7) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x40u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r8; }
    if (Z) { goto L_002c7988; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c79bc; }
L_002c7988:;
    r1 = _cfg_rd32((r4 + 0x80u));
    r4 = _cfg_rd32((r4 + 0xacu));
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (N != V) { r5 = r0; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002c7958; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c79bc; }
L_002c79ac:;
    r0 = _cfg_rd32((r6 + 0x84u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
    if (N == V) { goto L_002c79c0; }
L_002c79bc:;
    r0 = 0x0u;
L_002c79c0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00323ac8, 144)
extern "C" u32 engine_func_00323ac8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x108u);
    r4 = 0x400001u;
    r2 = sp;
    r1 = 0x20u;
    r0 = (0x323ae4u) + (0x58u);
    r0 = ui_func_00243234(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x100u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r4 = 0x400000u; }
    if (Z) { goto L_00323b2c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00323b2c; }
    r0 = 0x44ea80u;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00323b28; }
    r1 = sp;
    r0 = engine_func_002f3210(r0, r1, r2, r3);
    r4 = r0;
    r0 = engine_func_002469c0(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    r0 = (r4) + (0x9cu);
    r0 = engine_func_002bf86c(r0, r1, r2, r3);
L_00323b28:;
    r4 = 0x400002u;
L_00323b2c:;
    sp = (sp) + (0x108u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f302c, 148)
extern "C" u32 __h18_lift_002f302c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f302c");
extern "C" u32 __h18_lift_002f302c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (~(0x0u));
    r4 = _cfg_rd32((r0 + 0x8cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x464110u; }
    if (!Z) { r8 = (~(0x0u)); }
    if (Z) { goto L_002f30a0; }
L_002f304c:;
    r0 = _cfg_rd32((r4 + 0x90u));
    r1 = _cfg_rd16((r0 + 0x4u));
    r1 = (r1) + ((r1 << 4u));
    r1 = (r7) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x40u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r8; }
    if (Z) { goto L_002f307c; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f30b4; }
L_002f307c:;
    r1 = _cfg_rd32((r4 + 0x80u));
    r4 = _cfg_rd32((r4 + 0xacu));
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (N != V) { r5 = r0; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002f304c; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f30b4; }
L_002f30a0:;
    r0 = _cfg_rd32((r6 + 0x84u));
    r1 = (r5) + (0x2u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
    if (N == V) { goto L_002f30b8; }
L_002f30b4:;
    r0 = 0x0u;
L_002f30b8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003dd160, 148)
extern "C" u32 ui_func_003dd160(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = battle_func_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x0u)); }
    if (!Z) { goto L_003dd1d4; }
    r5 = (r5) + (0x1c00u);
    r5 = (r5) + (0xfcu);
    r6 = (~(0x0u));
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x435d00u; }
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_003dd1d0; }
L_003dd19c:;
    r1 = _cfg_rd32(r5);
    r0 = (r4) + ((r4 << 1u));
    r0 = (r0) + ((r4 << 3u));
    r0 = _cfg_add_f(r1, (r0 << 1u), N, Z, C, V);
    if (Z) { goto L_003dd1c4; }
    r1 = _cfg_rd32((r7 + 0x14u));
    r0 = engine_func_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dd1d8; }
L_003dd1c4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003dd19c; }
L_003dd1d0:;
    r0 = r6;
L_003dd1d4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003dd1d8:;
    r0 = _cfg_rd32(r5);
    r1 = (r4) + ((r4 << 1u));
    r1 = (r1) + ((r4 << 3u));
    r0 = _cfg_add_f(r0, (r1 << 1u), N, Z, C, V);
    if (!Z) { r6 = _cfg_rd16s((r0 + 0x10u)); }
    goto L_003dd1d0;
    return r0;
}

// DECOMP_FUNC(0x00361074, 152)
extern "C" u32 __h18_lift_00361074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00361074");
extern "C" u32 __h18_lift_00361074(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_003610b8; }
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003610b0; }
    s[2] = 0x3f800000u;
    s[1] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    s[0] = s[1];
    r0 = __h18_call_00237a94(r0, r1, r2, r3);
    s[1] = 0x42800000u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003610b0:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00237a94(r0, r1, r2, r3);
L_003610b8:;
    r1 = 0xbf800000u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { goto L_003610e4; }
    s[2] = 0xbf800000u;
    s[1] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    s[0] = s[1];
    r0 = __h18_call_00237a94(r0, r1, r2, r3);
    s[1] = 0xc2800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003610e4:;
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    r0 = __h18_call_00237a94(r0, r1, r2, r3);
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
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

// DECOMP_FUNC(0x002c0014, 160)
extern "C" u32 __h18_lift_002c0014(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0014");
extern "C" u32 __h18_lift_002c0014(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    sp = (sp) - (0x94u);
    r4 = r0;
    r5 = r1;
    if (Z) { goto L_002c0050; }
    r1 = (r4) + (0x8cu);
    r0 = sp;
    r0 = __h18_call_00286604(r0, r1, r2, r3);
    r2 = sp;
    r1 = r5;
    r0 = (r4) + (0x1bcu);
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    sp = (sp) + (0x94u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_002c0050:;
    r1 = _cfg_rd32((r4 + 0xf8u));
    r0 = 0x200u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_002c00a0; }
    r1 = (r4) + (0x8cu);
    r0 = sp;
    r0 = __h18_call_002a84ec(r0, r1, r2, r3);
    r1 = sp;
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002b7b34(r0, r1, r2, r3);
    r2 = (sp) + (0x30u);
    r1 = sp;
    r0 = (sp) + (0x60u);
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    r2 = (sp) + (0x60u);
    r1 = r5;
    r0 = (r4) + (0x1bcu);
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    sp = (sp) + (0x94u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_002c00a0:;
    sp = (sp) + (0x94u);
    r1 = r5;
    r0 = (r4) + (0x1bcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = r0;
    return r0;
}

// DECOMP_FUNC(0x002e0d2c, 164)
extern "C" u32 __h18_lift_002e0d2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e0d2c");
extern "C" u32 __h18_lift_002e0d2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x28u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x464fa8u;
    r0 = _cfg_rd32((r4 + 0x4u));
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_00263534(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_002e0d7c; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = __h18_call_00358874(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x18u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002390dc(r0, r1, r2, r3);
L_002e0d7c:;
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

// DECOMP_FUNC(0x002feaa0, 164)
extern "C" u32 __h18_lift_002feaa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002feaa0");
extern "C" u32 __h18_lift_002feaa0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[648];
    _cfg_zero_sp(sp_buf, 648u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 648));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r0 = 0x44d198u;
    sp = (sp) - (0x204u);
    r6 = 0x0u;
    r4 = r6;
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r5 + 0xe4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r7 = sp; }
    if (Z || (N != V)) { goto L_002feb1c; }
L_002feac8:;
    r0 = (r5) + ((r4 << 4u));
    r0 = _cfg_rd16s((r0 + 0x64u));
    r0 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002feb0c; }
    r1 = (r0) + (0x54u);
    r0 = (sp) + (0x100u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = (sp) + (0x180u);
    r0 = (sp) + (0x100u);
    r0 = __h18_call_002bd1b0(r0, r1, r2, r3);
    r0 = (r7) + (r6);
    r2 = (sp) + (0x180u);
    r1 = (0x2feb08u) + (0x34u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r6 = (r6) + (r0);
L_002feb0c:;
    r0 = _cfg_rd32((r5 + 0xe4u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002feac8; }
L_002feb1c:;
    /* nop/hint */
    r0 = __h18_call_00259490(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x104u));
    r0 = sp;
    r0 = __h18_call_00259454(r0, r1, r2, r3);
    sp = (sp) + (0x204u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034faf8, 164)
extern "C" u32 func_0034faf8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = r1;
    r1 = _cfg_rd32((r2 + 0x4u));
    r4 = r2;
    r5 = r3;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0034fb80; }
    r1 = _cfg_rd32(r0);
    r2 = 0x4u;
    r3 = _cfg_rd32(r1);
    r1 = 0x8u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034fb48; }
    r2 = 0x420718u;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r2);
L_0034fb48:;
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V); }
    if (Z) { r1 = _cfg_rd8((r6 + 0x4u)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    r1 = _cfg_rd32(r0);
    r12 = _cfg_rd32((r1 + 0x8u));
    if (Z) { goto L_0034fb84; }
    r4 = (r4) + (0x14u);
    r3 = 0x6u;
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_0034fb7c:;
    r0 = 0x1u;
L_0034fb80:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0034fb84:;
    r4 = (r4) + (0x14u);
    r3 = 0xcu;
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    goto L_0034fb7c;
    return r0;
}

// DECOMP_FUNC(0x002c86a8, 168)
extern "C" u32 __h18_lift_002c86a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("script_vm_func_002c86a8");
extern "C" u32 __h18_lift_002c86a8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    r9 = r1;
    { u32 _a = (sp + 0x20u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r0 = (r0) | (r9); _cfg_logic_f(r0, N, Z);
    r7 = r3;
    if (Z) { goto L_002c86e8; }
    r0 = r8;
    r0 = __h18_call_0024c500(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002c86e8; }
    r2 = 0x1u;
    r1 = r9;
    r0 = r8;
    r0 = __h18_call_0024c4bc(r0, r1, r2, r3);
L_002c86e8:;
    r0 = (r6) | (r7); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_002c8718; }
    r1 = r7;
    r0 = r6;
    r0 = __h18_call_0024c500(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002c8718; }
    r2 = 0x1u;
    r1 = r7;
    r0 = r6;
    r0 = __h18_call_0024c4bc(r0, r1, r2, r3);
L_002c8718:;
    r0 = (r4) | (r5); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_002c874c; }
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_0024c500(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002c874c; }
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    r2 = 0x1u;
    return __h18_call_0024c4bc(r0, r1, r2, r3);
L_002c874c:;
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

// DECOMP_FUNC(0x002c1ffc, 172)
extern "C" u32 __h18_lift_002c1ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1ffc");
extern "C" u32 __h18_lift_002c1ffc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = (r0) + (0x28u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[4] = s[1];
    s[16] = 0x3c8efa35u;
    r5 = r1;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = (r4) + (0x30u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    s[1] = s[3];
    s[3] = s[2];
    s[2] = s[4];
    r0 = (r4) + (0xa8u);
    r0 = __h18_call_002b761c(r0, r1, r2, r3);
    r1 = r5;
    r0 = (r4) + (0xa8u);
    r0 = __h18_call_002bc0b4(r0, r1, r2, r3);
    r1 = (r4) + (0xa8u);
    r0 = (r4) + (0x158u);
    r0 = __h18_call_002b7aa8(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x28u));
    r1 = (r4) + (0x2cu);
    s[1] = _cfg_rd32((r4 + 0x34u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    { u32 _b = r1;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r0 = (r4) + (0xe8u);
    r0 = __h18_call_002b761c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r4) + (0xe8u);
    r0 = __h18_call_002bc0b4(r0, r1, r2, r3);
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c209c; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = (r4) + (0xe8u);
    r0 = (r4) + (0x4a0u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b7584(r0, r1, r2, r3);
L_002c209c:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x002dfa04, 176)
extern "C" u32 __h18_lift_002dfa04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002dfa04");
extern "C" u32 __h18_lift_002dfa04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447600u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r1 = 0x0u;
    r4 = r1;
    r2 = _cfg_rd32(r0);
    r5 = 0x9u;
    r12 = (r2) + (0x3000u);
L_002dfa20:;
    r0 = (r1) + ((r1 << 1u));
    r0 = (r2) + ((r0 << 7u));
    r3 = _cfg_rd8((r0 + 0x34u));
    r0 = (r0 + 0x34u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r0 + 0x174u)); }
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002dfa9c; }
    (void)_cfg_sub_f(r3, 0xbu, N, Z, C, V);
    if (N == V) { goto L_002dfa9c; }
    r3 = _cfg_rd8((r0 + 0x7du));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002dfa9c; }
    r3 = _cfg_rd32((r0 + 0x84u));
    r3 = (r3) - (0x7u);
    (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V);
    if (!C) { switch (r3) { case 0u: goto L_002dfa88; case 1u: goto L_002dfa88; case 2u: goto L_002dfa9c; case 3u: goto L_002dfa9c; case 4u: goto L_002dfa9c; case 5u: goto L_002dfa9c; case 6u: goto L_002dfa88; case 7u: goto L_002dfa88; case 8u: goto L_002dfa88; default: break; } }
    goto L_002dfa9c;
L_002dfa88:;
    r3 = _cfg_rd32((r12 + 0x3cu));
    r3 = (r3) - (0x1u);
    _cfg_wr32((r12 + 0x3cu), r3);
    _cfg_wr32((r0 + 0x84u), r5);
    r0 = (r0 + 0x84u);
    _cfg_wr32((r0 + 0x4u), r4);
L_002dfa9c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x20u, N, Z, C, V);
    if (N != V) { goto L_002dfa20; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00394dd8, 176)
extern "C" u32 battle_func_00394dd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[276];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 276));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r5 = r0;
    sp = (sp) - (0xcu);
    r6 = r1;
    r0 = 0x1u;
    r0 = engine_func_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x435ea0u; }
    if (Z) { r7 = 0x0u; }
    if (!Z) { goto L_00394e68; }
L_00394e00:;
    r2 = ((r0 << 3u)) - (r0);
    r4 = (r1) + ((r2 << 2u));
    r2 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!Z) { goto L_00394e74; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00394e68; }
    r2 = _cfg_rd32((r4 + 0xcu));
    r5 = 0x1u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00394e44; }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    _cfg_wr32((sp + 0x8u), r7);
    r0 = _cfg_rd16((r4 + 0x10u));
    r3 = 0x0u;
    r1 = r6;
    r0 = battle_func_00250800(r0, r1, r2, r3);
L_00394e44:;
    r2 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00394e68; }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    _cfg_wr32((sp + 0x8u), r7);
    r0 = _cfg_rd16((r4 + 0x18u));
    r3 = 0x1u;
    r1 = r6;
    r0 = battle_func_00250800(r0, r1, r2, r3);
L_00394e68:;
    sp = (sp) + (0xcu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_00394e74:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (N != V) { goto L_00394e00; }
    goto L_00394e68;
    return r0;
}

// DECOMP_FUNC(0x00339350, 180)
extern "C" u32 ui_func_00339350(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x4000u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x10u);
    r0 = _cfg_rd32((r4 + 0x394u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003393e0; }
    s[0] = 0x3dcccccdu;
    s[2] = s[0];
    s[1] = s[0];
    r0 = ui_func_002940ac(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x398u));
    s[16] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003393a0; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r2 = sp;
    r1 = (0x33939cu) + (0x58u);
    r0 = engine_func_002ae074(r0, r1, r2, r3);
    goto L_003393b0;
L_003393a0:;
    s[0] = 0x40c00000u;
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), s[16]);
    _cfg_wr32((sp + 0x8u), s[16]);
L_003393b0:;
    r0 = _cfg_rd32((r4 + 0x394u));
    r1 = sp;
    r0 = ui_func_0029411c(r0, r1, r2, r3);
    s[2] = s[16];
    s[1] = s[16];
    s[0] = s[16];
    r0 = _cfg_rd32((r4 + 0x394u));
    r0 = engine_func_00335414(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r4 + 0x394u));
    r1 = 0x19u;
    r0 = ui_func_002a5a48(r0, r1, r2, r3);
L_003393e0:;
    sp = (sp) + (0x10u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c4244, 184)
extern "C" u32 __h18_lift_002c4244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c4244");
extern "C" u32 __h18_lift_002c4244(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    sp = (sp) - (0x8u);
    r5 = 0x471b58u;
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_002c42c0; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_add_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_002c42f0; }
    r6 = (r4) + (0x4u);
    r0 = r6;
    r0 = __h18_call_001464f8(r0, r1, r2, r3);
    r0 = 0x1u;
L_002c4280:;
    r1 = _cfg_rd32(r4);
    _cfg_wr32(r4, r0); r3 = 0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002c4280; }
    r2 = 0x0u;
    r1 = r4;
    r0 = _cfg_rd32(r5);
    r4 = r2;
    r12 = r2;
    r3 = (~(0x0u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_002a8898(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00138fc0(r0, r1, r2, r3);
L_002c42c0:;
    r1 = _cfg_rd32(r4);
    _cfg_wr32(r4, r0); r3 = 0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002c42c0; }
    r2 = 0x0u;
    r1 = r4;
    r0 = _cfg_rd32(r5);
    r4 = r2;
    r12 = r2;
    r3 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_002a8898(r0, r1, r2, r3);
L_002c42f0:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e10c8, 184)
extern "C" u32 engine_func_002e10c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (Z) { goto L_002e116c; }
    r2 = 0x464ba4u;
    r6 = 0x464b84u;
    r7 = 0x464b7cu;
    r0 = r1; _cfg_logic_f(r0, N, Z);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    _cfg_wr32(r4, r1);
    if (Z) { goto L_002e1104; }
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002e111c; }
    goto L_002e1138;
L_002e1104:;
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r2 + (r0 << 2u)));
    r0 = engine_func_002c028c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002e112c;
L_002e111c:;
    r0 = _cfg_rd32((r2 + (r5 << 2u)));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (0x10u);
    r0 = engine_func_002abe74(r0, r1, r2, r3);
L_002e112c:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e1140; }
L_002e1138:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002e114c; }
L_002e1140:;
    r1 = _cfg_rd32(r6);
    r0 = _cfg_rd32(r7);
    r0 = engine_func_002abdb0(r0, r1, r2, r3);
L_002e114c:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_002e116c; }
    r1 = _cfg_rd32((r6 + 0x4u));
    r0 = _cfg_rd32((r7 + 0x4u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return engine_func_002abdb0(r0, r1, r2, r3);
L_002e116c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00312794, 184)
extern "C" u32 __h18_lift_00312794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00312794");
extern "C" u32 __h18_lift_00312794(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r4 = 0x0u;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r5 = (r0) + (0x1c00u);
    r7 = 0x0u;
    r8 = 0x14u;
    r5 = (r5) + (0x298u);
L_003127c0:;
    r1 = (r4) + ((r4 << 2u));
    r0 = _cfg_rd32(r5);
    r1 = (r1) + ((r4 << 6u));
    r2 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((r2 + 0x50u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x80u), N, Z); }
    if (!Z) { _cfg_logic_f((r0) & (0x400u), N, Z); }
    if (Z) { goto L_00312818; }
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003127f8; }
    r0 = _cfg_rd32((r2 + 0xf8u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_00312818; }
L_003127f8:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r8);
    if (Z) { goto L_00312830; }
    r1 = 0x0u;
    r3 = 0xffu;
    r0 = r1;
    r0 = __h18_call_00245330(r0, r1, r2, r3);
L_00312818:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003127c0; }
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00312830:;
    r3 = 0x0u;
    r1 = r3;
    r0 = r3;
    r0 = __h18_call_00245330(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00312818;
    return r0;
}

// DECOMP_FUNC(0x00324854, 184)
extern "C" u32 engine_func_00324854(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[396];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 396));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x10cu);
    r4 = 0x400001u;
    r2 = sp;
    r1 = 0x10u;
    r0 = (0x324870u) + (0x78u);
    r0 = ui_func_00243234(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x100u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r4 = 0x400000u; }
    if (Z) { goto L_003248d8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003248d8; }
    r5 = 0x44ea80u;
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x3u; }
    if (!Z) { r0 = engine_func_00262c1c(r0, r1, r2, r3); }
    r0 = 0x4d8bd0u;
    r1 = (sp) + (0xc8u);
    r0 = engine_func_002bf86c(r0, r1, r2, r3);
    r0 = sp;
    r0 = effParts_func_001e1970(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r5 + 0x14u), r0);
    r0 = 0x4d8c20u;
    r2 = 0x80u;
    r0 = ui_func_002bcf58(r0, r1, r2, r3);
    r1 = 0x44f858u;
    r4 = 0x400002u;
    r0 = 0x0u;
    _cfg_wr32((r5 + 0xcu), r0);
    _cfg_wr32((r1 + 0xcu), r0);
L_003248d8:;
    sp = (sp) + (0x10cu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00384a10, 184)
extern "C" u32 __h18_lift_00384a10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00384a10");
extern "C" u32 __h18_lift_00384a10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_003492a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { goto L_00384a58; }
    r0 = __h18_call_003491c8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00384a58; }
    r0 = 0x3cu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r1 = (0x384a44u) + (0x68u);
    r0 = r4;
    r0 = __h18_call_002356ec(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
    r0 = 0xdu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00384a58:;
    r0 = 0x24u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_00235744(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00259490(r0, r1, r2, r3);
    r1 = (0x384a80u) + (0x3cu);
    r0 = r4;
    r0 = __h18_call_002356ec(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r4 + 0x10u));
    r0 = (r4) + (0x20u);
    r0 = __h18_call_00385d34(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00263978(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
    r0 = 0x6u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c6ec0, 188)
extern "C" u32 __h18_lift_002c6ec0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6ec0");
extern "C" u32 __h18_lift_002c6ec0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x18u));
    r8 = 0x472480u;
    r0 = (r0) + ((r0 << 1u));
    r0 = (r8) + ((r0 << 3u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r7 = 0x44ea00u;
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = _cfg_rd32(r7);
    r5 = _cfg_rd8((r0 + 0x5f4u));
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_002c6f54; }
    r6 = _cfg_rd32((r0 + 0x6f8u));
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = r4;
    r1 = (r1) + ((r1 << 1u));
    r1 = (r8) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V); }
    if (Z) { goto L_002c6f48; }
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (!Z) { goto L_002c6f70; }
    r0 = _cfg_rd32(r7);
    r1 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c5188(r0, r1, r2, r3);
L_002c6f48:;
    r0 = _cfg_rd32(r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_00288310(r0, r1, r2, r3);
L_002c6f54:;
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = r4;
    r1 = (r1) + ((r1 << 1u));
    r1 = (r8) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002c6f70:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00306a70, 188)
extern "C" u32 __h18_lift_00306a70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00306a70");
extern "C" u32 __h18_lift_00306a70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x3cu); u32 _wb = (r0 + 0x3cu); r3 = _cfg_rd32(_a); r0 = _wb; }
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r12 = _cfg_rd32((r2 + 0x38u));
    r2 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!C || Z) { { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    r6 = (~(0x0u));
    s[0] = 0x3b808081u;
L_00306a98:;
    r0 = 0x472560u;
    r4 = _cfg_rd32((r3 + 0x4u));
    r5 = ((r1) & 0xFFFFu);
    r1 = (r1) + (0x1u);
    r7 = _cfg_rd8(r0);
    r4 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    s[1] = r7;
    r4 = (r4) + ((r5 << 4u));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32(r4, s[1]);
    r5 = _cfg_rd8((r0 + 0x1u));
    s[1] = r5;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x4u), s[1]);
    r5 = _cfg_rd8((r0 + 0x2u));
    s[1] = r5;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x8u), s[1]);
    r0 = _cfg_rd8((r0 + 0x3u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0xcu), s[1]);
    _cfg_wr32(r2, r6);
    r2 = (r2 + 0x2cu);
    if (!C) { goto L_00306a98; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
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

// DECOMP_FUNC(0x003078a8, 188)
extern "C" u32 __h18_lift_003078a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003078a8");
extern "C" u32 __h18_lift_003078a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x3cu); u32 _wb = (r0 + 0x3cu); r3 = _cfg_rd32(_a); r0 = _wb; }
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r12 = _cfg_rd32((r2 + 0x38u));
    r2 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!C || Z) { { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    r6 = (~(0x0u));
    s[0] = 0x3b808081u;
L_003078d0:;
    r0 = 0x472560u;
    r4 = _cfg_rd32((r3 + 0x4u));
    r5 = ((r1) & 0xFFFFu);
    r1 = (r1) + (0x1u);
    r7 = _cfg_rd8(r0);
    r4 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    s[1] = r7;
    r4 = (r4) + ((r5 << 4u));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32(r4, s[1]);
    r5 = _cfg_rd8((r0 + 0x1u));
    s[1] = r5;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x4u), s[1]);
    r5 = _cfg_rd8((r0 + 0x2u));
    s[1] = r5;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x8u), s[1]);
    r0 = _cfg_rd8((r0 + 0x3u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0xcu), s[1]);
    _cfg_wr32(r2, r6);
    r2 = (r2 + 0x30u);
    if (!C) { goto L_003078d0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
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

// DECOMP_FUNC(0x00316b68, 188)
extern "C" u32 __h18_lift_00316b68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00316b68");
extern "C" u32 __h18_lift_00316b68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x3cu); u32 _wb = (r0 + 0x3cu); r3 = _cfg_rd32(_a); r0 = _wb; }
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r12 = _cfg_rd32((r2 + 0x38u));
    r2 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!C || Z) { { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; } }
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    r6 = (~(0x0u));
    s[0] = 0x3b808081u;
L_00316b90:;
    r0 = 0x472560u;
    r4 = _cfg_rd32((r3 + 0x4u));
    r5 = ((r1) & 0xFFFFu);
    r1 = (r1) + (0x1u);
    r7 = _cfg_rd8(r0);
    r4 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    s[1] = r7;
    r4 = (r4) + ((r5 << 4u));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32(r4, s[1]);
    r5 = _cfg_rd8((r0 + 0x1u));
    s[1] = r5;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x4u), s[1]);
    r5 = _cfg_rd8((r0 + 0x2u));
    s[1] = r5;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x8u), s[1]);
    r0 = _cfg_rd8((r0 + 0x3u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0xcu), s[1]);
    _cfg_wr32(r2, r6);
    r2 = (r2 + 0x30u);
    if (!C) { goto L_00316b90; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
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

// DECOMP_FUNC(0x002d7d1c, 192)
extern "C" u32 __h18_lift_002d7d1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002d7d1c");
extern "C" u32 __h18_lift_002d7d1c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x1u;
    r5 = 0x44ea00u;
    r0 = r1;
    r4 = _cfg_rd32(r5);
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r6 = 0x0u;
    r1 = _cfg_rd32(r4);
    r2 = (r1) + (0x1u);
    r3 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r4) + ((r2 << 2u));
    _cfg_wr32(r4, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_002d7d78; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002d7d78:;
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x3u;
    r0 = __h18_call_0024a9d4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r0 = _cfg_rd32(r4);
    r1 = (r4) + ((r0 << 2u));
    r0 = (r0) - (0x1u);
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32(r4, r0);
    r0 = (r4) + ((r0 << 2u));
    r2 = _cfg_rd8((r4 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_002d7dd4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002d7dd4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f2634, 192)
extern "C" u32 camp_func_002f2634(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r5 = r1;
    r0 = battle_func_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    if (Z) { goto L_002f2660; }
    r0 = camp_func_002840b8(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0x22u));
    goto L_002f266c;
L_002f2660:;
    /* nop */
    r0 = battle_func_002ae3f0(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0x24u));
L_002f266c:;
    r0 = _cfg_rd32(r5);
    r0 = battle_func_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r5);
    if (Z) { goto L_002f2690; }
    r0 = camp_func_002840b8(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x22u));
    /* nop */
    goto L_002f269c;
L_002f2690:;
    /* nop */
    r0 = battle_func_002ae3f0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x24u));
L_002f269c:;
    r0 = _cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_002f26f0; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r6 = r4;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r4 = 0x0u; }
    if (N != V) { goto L_002f26c0; }
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x46u));
L_002f26c0:;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_002f26d8; }
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
L_002f26d8:;
    r0 = _cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_002f26f0; }
    r1 = r5;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return battle_func_00249950(r0, r1, r2, r3);
L_002f26f0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0032708c, 192)
extern "C" u32 ui_func_0032708c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x44ea80u;
    r1 = 0x44f858u;
    r2 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = _cfg_rd32((r0 + 0x14u));
    r1 = (r1) + (r2);
    r0 = engine_func_00246a4c(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x4d8b40u;
    r2 = 0x90u;
    r0 = ui_func_002bcf58(r0, r1, r2, r3);
    r1 = 0x4d8ca0u;
    r2 = 0x80u;
    r0 = (r1) - (0x160u);
    r0 = ui_func_002bcf58(r0, r1, r2, r3);
    r0 = 0x4d8b40u;
    r0 = _cfg_rd32((r0 + 0x68u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    r0 = 0x44f708u;
    if (Z) { goto L_00327110; }
    r3 = (r0) + (0x14u);
    r2 = 0x3u;
    r1 = (r0) - (0x120u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x0u; }
    if (Z || (N != V)) { goto L_00327108; }
L_00327104:;
    _cfg_wr32((r0 + 0xcu), r1);
L_00327108:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00327110:;
    r1 = 0x44f630u;
    r3 = (r0) + (0x14u);
    r2 = 0x9u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (!Z) { goto L_00327108; }
    goto L_00327104;
    return r0;
}

// DECOMP_FUNC(0x002eb238, 200)
extern "C" u32 func_002eb238(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x439c60u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r12 = _cfg_rd32(r1);
    r1 = _cfg_rd8((r12 + 0x8u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_002eb2e4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    s[1] = 0x42200000u;
    s[0] = 0x0u;
    r4 = 0x0u;
    if (!Z) { goto L_002eb2b8; }
    r1 = _cfg_rd32(r12);
    r3 = 0x0u;
    r2 = r3;
    r5 = (r1) + (0x124u);
    _cfg_wr32((r1 + 0xf0u), s[0]);
    _cfg_wr32((r1 + 0xe8u), s[0]);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
L_002eb280:;
    r5 = (r1) + ((r3 << 2u));
    r3 = (r3) + (0x1u);
    r2 = (r2) + (0x2u);
    r6 = (r1) + ((r3 << 2u));
    _cfg_wr32((r5 + 0x100u), s[0]);
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    r3 = (r3) + (0x1u);
    _cfg_wr32((r6 + 0x100u), s[0]);
    if (N != V) { goto L_002eb280; }
    _cfg_wr32((r1 + 0xf8u), s[0]);
    s[2] = 0x40800000u;
    _cfg_wr32((r1 + 0xecu), s[2]);
    _cfg_wr32((r1 + 0xfcu), r4);
    _cfg_wr8((r1 + 0xe5u), r4);
L_002eb2b8:;
    r1 = _cfg_rd8((r12 + 0x8u));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_002eb2e4; }
    r1 = _cfg_rd32((r12 + 0x4u));
    _cfg_wr8((r1 + 0x13u), r4);
    _cfg_wr8((r1 + 0x23u), r4);
    _cfg_wr8((r1 + 0x33u), r4);
    _cfg_wr8((r1 + 0x43u), r4);
    _cfg_wr8((r1 + 0x53u), r4);
    r1 = (r1) + (0x58u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
L_002eb2e4:;
    _cfg_wr8((r12 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002efd18, 200)
extern "C" u32 engine_func_002efd18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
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
    r8 = 0x43df28u;
    r7 = _cfg_rd32(r8);
    r0 = _cfg_rd32((r7 + 0x8u));
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r4 = 0x0u;
    r10 = r4;
    r9 = (r8) + (0x18u);
L_002efd38:;
    r6 = (r4) + ((r4 << 1u));
    r5 = (r9) + ((r6 << 2u));
    r0 = _cfg_rd8((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002efd74; }
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32((r9 + (r6 << 2u)));
    r0 = ui_func_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002efd70; }
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32((r9 + (r6 << 2u)));
    r0 = script_vm_func_002aeb2c(r0, r1, r2, r3);
L_002efd70:;
    _cfg_wr8((r5 + 0x8u), r10);
L_002efd74:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_002efd38; }
    r4 = 0x0u;
L_002efd84:;
    r5 = (r4) + ((r4 << 1u));
    r6 = (r9) + ((r5 << 2u));
    r0 = _cfg_rd8((r6 + 0x9u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002efdb0; }
    r0 = _cfg_rd32((r9 + (r5 << 2u)));
    r0 = engine_func_0024bd24(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r9 + (r5 << 2u))); }
    if (!Z) { r0 = engine_func_002aea7c(r0, r1, r2, r3); }
    _cfg_wr8((r6 + 0x9u), r10);
L_002efdb0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_002efd84; }
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
    r0 = battle_func_002c45b8(r0, r1, r2, r3);
    r0 = r7;
    /* nop */
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r8, r10);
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

// DECOMP_FUNC(0x002f5174, 204)
extern "C" u32 __h18_lift_002f5174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f5174");
extern "C" u32 __h18_lift_002f5174(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r7 = 0x44ea00u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    s[16] = s[0]; s[17] = s[1];
    sp = (sp) - (0x14u);
    s[18] = s[2]; s[19] = s[3];
    s[0] = 0x3f800000u;
    s[20] = s[4];
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0xcu), s[0]);
    r0 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r0 + 0x528u));
    r6 = r0;
    r0 = 0x4e39e0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    _cfg_wr32(_b + 12u, s[19]);
    }
    r1 = _cfg_rd32((r0 + 0x16cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { goto L_002f51e0; }
    r0 = 0x4e3a0cu;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (!Z) { r1 = 0x2u; }
L_002f51e0:;
    r0 = _cfg_rd32(r7);
    _cfg_wr32((r0 + 0x528u), r1);
    r0 = _cfg_rd32(r7);
    /* nop */
    r0 = __h18_call_002c3c18(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    /* nop */
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    s[0] = s[20];
    r0 = _cfg_rd32(r7);
    r3 = r5;
    r2 = r4;
    r1 = sp;
    r0 = __h18_call_0034359c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = r6;
    _cfg_wr32((r0 + 0x528u), r1);
    sp = (sp) + (0x14u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f61c4, 208)
extern "C" u32 camp_func_002f61c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43e188u;
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd8((r0 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002f628c; }
    r6 = 0x0u;
    _cfg_wr8((r0 + 0x30u), r6);
    _cfg_wr8((r0 + 0x31u), r6);
    r0 = _cfg_rd32((r0 + 0x20u));
    r4 = r6;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002f6218; }
L_002f61fc:;
    /* nop */
    r0 = camp_func_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002f61fc; }
L_002f6218:;
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr8((r0 + 0x2fu), r6);
    r1 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    r0 = camp_func_002bc26c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { r0 = script_vm_func_002bc210(r0, r1, r2, r3); }
    r4 = _cfg_rd32((r5 + 0x8u));
    r7 = 0x3u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002f6264; }
    r1 = _cfg_rd8((r4 + 0x9u));
    r0 = r4;
    r0 = battle_func_002b8d24(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x8u), r7);
    _cfg_wr8((r4 + 0x35u), r6);
L_002f6264:;
    r4 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002f628c; }
    r1 = _cfg_rd8((r4 + 0x9u));
    r0 = r4;
    r0 = battle_func_002b8d24(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x8u), r7);
    _cfg_wr8((r4 + 0x35u), r6);
L_002f628c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c474c, 208)
extern "C" u32 __h18_lift_003c474c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c474c");
extern "C" u32 __h18_lift_003c474c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x10u));
    r6 = r1;
    r0 = __h18_call_002564cc(r0, r1, r2, r3);
    r4 = (r6) + (0x4400u);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    r1 = r0;
    r4 = (r4) + (0xa8u);
    if (!C) { switch (r0) { case 0u: goto L_003c478c; case 1u: goto L_003c47ac; case 2u: goto L_003c47c8; case 3u: goto L_003c47e0; case 4u: goto L_003c47fc; default: break; } }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c478c:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) | (0x1000u); }
    if (Z) { r1 = (r1) & ~(0x1000u); }
L_003c47a4:;
    _cfg_wr32(r4, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c47ac:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) | (0x2000u); }
    if (Z) { r1 = (r1) & ~(0x2000u); }
    goto L_003c47a4;
L_003c47c8:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r1 = 0x2268u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + r6), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c47e0:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) | (0x40000u); }
    if (Z) { r1 = (r1) & ~(0x40000u); }
    goto L_003c47a4;
L_003c47fc:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r0 = __h18_call_0022a5d8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) | (0x200000u); }
    if (Z) { r1 = (r1) & ~(0x200000u); }
    goto L_003c47a4;
    return r0;
}

// DECOMP_FUNC(0x003df470, 212)
extern "C" u32 __h18_lift_003df470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003df470");
extern "C" u32 __h18_lift_003df470(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r7 = 0x0u;
    r8 = r0;
    r4 = _cfg_rd32(r1);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32((sp + 0x8u), r7);
    _cfg_wr32((sp + 0xcu), r7);
    _cfg_wr32((sp + 0x10u), r7);
    _cfg_wr32((sp + 0x14u), r7);
    _cfg_wr32((sp + 0x18u), r7);
    _cfg_wr32((sp + 0x1cu), r7);
    _cfg_wr32((sp + 0x20u), r7);
    r0 = _cfg_rd32((r4 + 0x10u));
    r9 = (0x3df4b4u) + (0x80u);
    r5 = r7;
    r0 = _cfg_rd32(r0);
    _cfg_wr32(sp, r0);
    r6 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003df4f4; }
L_003df4c8:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r2 = 0x40u;
    r1 = r9;
    r0 = _cfg_rd32((r0 + (r5 << 3u)));
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003df520; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (C && !Z) { goto L_003df4c8; }
L_003df4f4:;
    r1 = r7;
L_003df4f8:;
    r2 = 0x20u;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00262b60(r0, r1, r2, r3);
    _cfg_wr8((sp + 0x23u), r7);
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r4);
    _cfg_wr32(_b + 20u, r5);
    _cfg_wr32(_b + 24u, r6);
    _cfg_wr32(_b + 28u, r12);
    }
    r0 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((r8 + 0x20u), r0);
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_003df520:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = 0x4u;
    r1 = (r1) + ((r5 << 3u));
    r1 = _cfg_rd32((r0 + r1));
    goto L_003df4f8;
    return r0;
}

// DECOMP_FUNC(0x003dfb10, 212)
extern "C" u32 __h18_lift_003dfb10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dfb10");
extern "C" u32 __h18_lift_003dfb10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r7 = 0x0u;
    r8 = r0;
    r4 = _cfg_rd32(r1);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32((sp + 0x8u), r7);
    _cfg_wr32((sp + 0xcu), r7);
    _cfg_wr32((sp + 0x10u), r7);
    _cfg_wr32((sp + 0x14u), r7);
    _cfg_wr32((sp + 0x18u), r7);
    _cfg_wr32((sp + 0x1cu), r7);
    _cfg_wr32((sp + 0x20u), r7);
    r0 = _cfg_rd32((r4 + 0x10u));
    r9 = (0x3dfb54u) + (0x80u);
    r5 = r7;
    r0 = _cfg_rd32(r0);
    _cfg_wr32(sp, r0);
    r6 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_003dfb94; }
L_003dfb68:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r2 = 0x40u;
    r1 = r9;
    r0 = _cfg_rd32((r0 + (r5 << 3u)));
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dfbc0; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (C && !Z) { goto L_003dfb68; }
L_003dfb94:;
    r1 = r7;
L_003dfb98:;
    r2 = 0x20u;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00262b60(r0, r1, r2, r3);
    _cfg_wr8((sp + 0x23u), r7);
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r4);
    _cfg_wr32(_b + 20u, r5);
    _cfg_wr32(_b + 24u, r6);
    _cfg_wr32(_b + 28u, r12);
    }
    r0 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((r8 + 0x20u), r0);
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_003dfbc0:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = 0x4u;
    r1 = (r1) + ((r5 << 3u));
    r1 = _cfg_rd32((r0 + r1));
    goto L_003dfb98;
    return r0;
}

extern "C" u32 __h18_call_00289640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00289640"); // 0x00289640
extern "C" u32 __h18_call_002bfdfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bfdfc"); // 0x002bfdfc
// DECOMP_FUNC(0x002f4edc, 224)
extern "C" u32 __h18_lift_002f4edc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002f4edc");
extern "C" u32 __h18_lift_002f4edc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    r1 = 0x4c5634u;
    r6 = 0x44e128u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f4f1c; }
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!C) { r0 = ((r0 << 4u)) - (r0); }
    if (C) { r0 = 0x0u; }
    if (!C) { r0 = (r1) + ((r0 << 3u)); }
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_002f4fa4; }
    goto L_002f4f9c;
L_002f4f1c:;
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (C) { goto L_002f4fa4; }
    r0 = 0x4c5634u;
    r0 = _cfg_rd32((r0 + 0x1e0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f4fa4; }
    r2 = (r4) + ((r4 << 1u));
    r4 = _cfg_add_f(r0, (r2 << 2u), N, Z, C, V);
    if (Z) { goto L_002f4fa4; }
    r0 = _cfg_rd8((r1 + 0x1e4u));
    r5 = (r0) | (0x4u);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00100bd5u)(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16((r4 + 0x8u));
    s[1] = 0x3f34fdf4u;
    s[2] = 0x3dcccccdu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = s[1]; }
    if (Z) { s[1] = s[2]; }
    r2 = _cfg_rd16((r4 + 0xau));
    r2 = (r2) & (0xffu);
    if (Z) { goto L_002f4f84; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { s[0] = s[2]; }
    if (!Z) { s[0] = s[1]; }
L_002f4f84:;
    r3 = r5;
    r0 = 0x1u;
    r0 = __h18_call_002bfdfc(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32(r6, r0);
    if (Z) { goto L_002f4fa4; }
L_002f4f9c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002f4fa4:;
    r0 = 0x1u;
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


// DECOMP_FUNC(0x00363c68, 228)
extern "C" u32 __h18_lift_00363c68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00363c68");
extern "C" u32 __h18_lift_00363c68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd8((r0 + 0x59u));
    r4 = r0;
    r0 = 0x420d6cu;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r0);
    if (!Z) { goto L_00363ca0; }
    r1 = _cfg_rd32((r4 + 0x5cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00363ca0; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00363ca0:;
    r4 = (r4) + (0x64u);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r1);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00363cc8; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00363cc8:;
    r1 = 0x421ca0u;
    r0 = 0x4210b0u;
    _cfg_wr32((r4 - 0x34u), r1);
    r4 = (r4 - 0x34u);
    _cfg_wr32((r4 - 0x30u), r0);
    r4 = (r4 - 0x30u);
    r0 = (r4) + (0x20u);
    r1 = _cfg_rd32((r4 + 0x24u));
    _cfg_wr32((r4 + 0x28u), r1);
    r2 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00363d08; }
    r0 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r0 + 0xcu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00363d08:;
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32((r4 + 0x10u));
    r0 = (r4) + (0x10u);
    _cfg_wr32((r4 + 0x18u), r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00363d38; }
    r0 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r0 + 0xcu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00363d38:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00375b8c, 228)
extern "C" u32 __h18_lift_00375b8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00375b8c");
extern "C" u32 __h18_lift_00375b8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x421500u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = (r0) + (0x50u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x54u));
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00375bc4; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00375bc4:;
    r4 = (r4) - (0x10u);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r1);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00375bec; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00375bec:;
    r4 = (r4) - (0x10u);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r1);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00375c14; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00375c14:;
    r4 = (r4) - (0x10u);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r1);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00375c3c; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00375c3c:;
    r4 = (r4) - (0x14u);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r1);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00375c64; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00375c64:;
    r0 = (r4) - (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bbfb0, 228)
extern "C" u32 __h18_lift_003bbfb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bbfb0");
extern "C" u32 __h18_lift_003bbfb0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r7 = 0xe5cu;
    r0 = r7;
    r0 = __h18_call_00357a28(r0, r1, r2, r3);
    r3 = 0x43de3cu;
    r2 = 0xcu;
    r5 = 0x1200u;
    r1 = 0x63u;
    _cfg_wr32((sp + 0x8u), r2);
    r6 = (r3) - (0x84u);
    _cfg_wr32((sp + 0xcu), r1);
    _cfg_wr32((sp + 0x4u), r3);
    _cfg_wr32(sp, r5);
    r2 = (r3) - (0x6cu);
    r3 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r6);
    r0 = __h18_call_00310448(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003bc040; case 1u: goto L_003bc040; case 2u: goto L_003bc080; case 3u: goto L_003bc080; case 4u: goto L_003bc034; case 5u: goto L_003bc080; case 6u: goto L_003bc028; case 7u: goto L_003bc080; default: break; } }
    goto L_003bc040;
L_003bc028:;
    r0 = 0x81u;
L_003bc02c:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_003bc034:;
    sp = (sp) + (0x14u);
    r0 = 0x3u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_003bc040:;
    r3 = 0x0u;
    r2 = 0xffu;
    r1 = 0x3u;
    r0 = 0x2u;
    r0 = __h18_call_002eba94(r0, r1, r2, r3);
    r0 = r7;
    /* nop/hint */
    r0 = __h18_call_00357a28(r0, r1, r2, r3);
    _cfg_wr32(sp, r5);
    r2 = 0x43de3cu;
    r3 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r6);
    r0 = __h18_call_002e0dd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_003bc02c; }
L_003bc080:;
    sp = (sp) + (0x14u);
    r0 = 0x11u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00334374, 232)
extern "C" u32 __h18_lift_00334374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00334374");
extern "C" u32 __h18_lift_00334374(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x80u);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0027e964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0033443c; }
    r2 = (r4) + (0x4000u);
    r2 = (r2) + (0x4a0u);
    r1 = 0x1fc0u;
    r3 = _cfg_rd32(r2);
    r3 = (r3) | (0x4000000u);
    _cfg_wr32(r2, r3);
    r3 = (r0) + ((r0 << 4u));
    r1 = _cfg_rd32((r1 + r4));
    r0 = (r3) + ((r0 << 6u));
    r2 = 0xceu;
    r0 = (r2) + ((r0 << 3u));
    r0 = _cfg_rd16((r1 + r0));
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r3 = _cfg_rd8((r6 + 0x9fu));
    r2 = _cfg_rd8((r6 + 0x9eu));
    r1 = 0x400964u;
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = (r4) + (0x1c00u);
    r1 = (r1) + (0x288u);
    r2 = 0x0u;
    r6 = r1;
    r0 = sp;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = 0x3u;
    _cfg_wr32(r5, r0);
    r2 = _cfg_rd32(r6);
    r0 = r5;
    r1 = r4;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00334434; }
    r2 = 0x4u;
    _cfg_wr32(r0, r2);
    r0 = __h18_call_00240ac0(r0, r1, r2, r3);
L_00334434:;
    sp = (sp) + (0x80u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0033443c:;
    r0 = 0x7u;
    _cfg_wr32(r5, r0);
    sp = (sp) + (0x80u);
    r1 = r4;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002409dc(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0033f4ec, 232)
extern "C" u32 __h18_lift_0033f4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033f4ec");
extern "C" u32 __h18_lift_0033f4ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x40u);
    r4 = r0;
    r5 = r1;
    r2 = r1;
    r1 = 0x3ff7d0u;
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r6 = 0x433158u;
    r3 = (r4) + (0x8u);
    r0 = 0x4u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = 0x1u;
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r0 = __h18_call_0023e48c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033f548; }
    r0 = _cfg_rd32(r6);
    r2 = sp;
    r1 = r5;
    r0 = __h18_call_00387c18(r0, r1, r2, r3);
    goto L_0033f550;
L_0033f548:;
    r0 = sp;
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
L_0033f550:;
    r1 = (0x0u) - (r5);
    _cfg_wr32((r4 + 0x28u), r0);
    r3 = 0x1u;
    _cfg_wr32((r4 + 0x4u), r1);
    _cfg_wr8((r4 + 0x3cu), r3);
    _cfg_wr32((r4 + 0x10u), r0);
    r2 = 0x57444b4eu;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r4 + 0x10u), r0); }
    if (!Z) { goto L_0033f5c0; }
    r1 = (r0) + (0x28u);
    _cfg_wr32((r4 + 0x14u), r1);
    r2 = _cfg_rd16((r0 + 0x4u));
    r1 = (r1) + ((r2 << 5u));
    _cfg_wr32((r4 + 0x18u), r1);
    r2 = _cfg_rd32((r0 + 0x8u));
    r2 = (r2) + ((r2 << 2u));
    r1 = (r1) + ((r2 << 3u));
    _cfg_wr32((r4 + 0x1cu), r1);
    r2 = _cfg_rd16((r0 + 0x6u));
    r1 = (r1) + ((r2 << 2u));
    _cfg_wr32((r4 + 0x20u), r1);
    r0 = _cfg_rd16((r0 + 0xcu));
    r0 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 3u));
    _cfg_wr32((r4 + 0x24u), r0);
L_0033f5c0:;
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034fa10, 232)
extern "C" u32 func_0034fa10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r1 = _cfg_rd32((r2 + 0x4u));
    r5 = r2;
    r4 = r3;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (Z) { goto L_0034fa78; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0034fac4; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr32(r3, r6); }
    if (Z) { goto L_0034fabc; }
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0034fac0; }
    r1 = _cfg_rd32(r0);
    r2 = 0x4u;
    r3 = _cfg_rd32(r1);
    r1 = 0x8u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034fa9c; }
    r1 = 0x4206d0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_0034fa9c;
L_0034fa78:;
    r1 = _cfg_rd32(r0);
    r2 = 0x4u;
    r3 = _cfg_rd32(r1);
    r1 = 0x8u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034fa9c; }
    r1 = 0x42074cu;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
L_0034fa9c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r0);
    if (Z) { goto L_0034fabc; }
    r1 = _cfg_rd32(r0);
    r5 = (r5) + (0x8u);
    r3 = _cfg_rd32((r1 + 0x8u));
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_0034fabc:;
    r0 = 0x1u;
L_0034fac0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0034fac4:;
    r1 = _cfg_rd32(r0);
    r2 = 0x4u;
    r3 = _cfg_rd32(r1);
    r1 = 0x8u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034fa9c; }
    r1 = 0x4206f4u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_0034fa9c;
    return r0;
}

// DECOMP_FUNC(0x0038379c, 232)
extern "C" u32 script_vm_func_0038379c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003837fc; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00383844; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00383840; }
    r0 = script_vm_func_00290694(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_00383840; }
    r0 = script_vm_func_00287afc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_00383840; }
    r0 = 0x1u;
    r0 = script_vm_func_001a15a0(r0, r1, r2, r3);
    r0 = r4;
    r0 = script_vm_func_002b6700(r0, r1, r2, r3);
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0x48u));
    r0 = script_vm_func_0026fbd0(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return script_vm_func_00291a5c(r0, r1, r2, r3);
L_003837fc:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    _cfg_wr32((r4 + 0xcu), r0);
    if (!Z) { goto L_00383824; }
    r0 = 0x1000184u;
    r0 = script_vm_func_002b91c4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = script_vm_func_0027605c(r0, r1, r2, r3);
L_00383824:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_00383840; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x0u;
    r0 = (r0) + (0x1u);
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_00383840:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00383844:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = script_vm_func_00270298(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    _cfg_wr32((r4 + 0xcu), r0);
    if (Z || (N != V)) { goto L_00383840; }
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x8u), r1);
    r4 = (r4 + 0x8u);
    _cfg_wr32((r4 + 0x4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c2700, 236)
extern "C" u32 battle_func_002c2700(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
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
    r6 = r3;
    r8 = r0;
    r10 = r2;
    r0 = 0x4c6290u;
    r3 = 0x8057u;
    r9 = r1;
    r2 = _cfg_rd32((r0 + 0x124u));
    (void)_cfg_sub_f(r8, r3, N, Z, C, V);
    r1 = (r8) - (r3);
    r0 = (r0) + ((r2 << 2u));
    r4 = _cfg_rd32((r0 + 0x128u));
    if (Z) { goto L_002c276c; }
    if (!Z && (N == V)) { goto L_002c2754; }
    r0 = (r8) - (0x8000u);
    r0 = _cfg_sub_f(r0, 0x51u, N, Z, C, V);
    if (Z) { r5 = 0x3u; }
    if (Z) { goto L_002c2770; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { goto L_002c27dc; }
    goto L_002c276c;
L_002c2754:;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r5 = 0x4u; }
    if (Z) { goto L_002c2770; }
    r0 = (r1) - (0xd00u);
    r0 = _cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { goto L_002c27dc; }
L_002c276c:;
    r5 = 0x2u;
L_002c2770:;
    (void)_cfg_sub_f(r6, 0x10000u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r6, 0x20000u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r6, 0x30000u, N, Z, C, V); }
    if (!Z) { goto L_002c27dc; }
    r7 = 0x44e330u;
    r3 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32((r7 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002c27a8; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32(r4);
    r1 = 0x104u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_002c27a8:;
    r12 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_002c27d0; }
    r0 = (r5) * (r9);
    r2 = _cfg_rd32(r4);
    r1 = 0x104u;
    r3 = (r0) * (r10);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_002c27d0:;
    _cfg_wr32((r4 + 0x14u), r6);
    r4 = (r4) + (0x4u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    _cfg_wr32(_b + 12u, r10);
    }
L_002c27dc:;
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

// DECOMP_FUNC(0x0034c498, 236)
extern "C" u32 __h18_lift_0034c498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034c498");
extern "C" u32 __h18_lift_0034c498(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r5 = r0;
    r7 = r1;
    r8 = 0x0u;
    if (Z) { goto L_0034c4d4; }
    r0 = 0xcu;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034c4f8; }
    r1 = 0x4204d0u;
    s[0] = 0x3f800000u;
    _cfg_wr32((r0 + 0x8u), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    goto L_0034c4f8;
L_0034c4d4:;
    r0 = 0x20u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0034c4f8; }
    r1 = 0x420358u;
    s[0] = 0x0u;
    _cfg_wr32((r0 + 0x8u), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
L_0034c4f8:;
    r4 = r0;
    r1 = r5;
    r0 = 0x20u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0034c53c; }
    _cfg_wr32((r0 + 0x4u), r8);
    r1 = 0x4205dcu;
    s[0] = 0x3c23d70au;
    _cfg_wr32((r0 + 0x8u), r8);
    _cfg_wr32((r0 + 0xcu), r8);
    _cfg_wr32((r0 + 0x10u), s[0]);
    r2 = (r0) + (0x14u);
    _cfg_wr32(r0, r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32((r0 + 0x1cu), r8);
L_0034c53c:;
    r6 = r0;
    r2 = r7;
    r1 = r5;
    r0 = __h18_call_0034c584(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r5 = (r5) + (0x50u);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r12 = _cfg_rd32((r0 + 0x14u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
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

// DECOMP_FUNC(0x003d9fc8, 236)
extern "C" u32 __h18_lift_003d9fc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003d9fc8");
extern "C" u32 __h18_lift_003d9fc8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = 0x0u;
    r6 = r0;
    r7 = r5;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = 0x0u;
L_003d9fe0:;
    r0 = (r5) + ((r5 << 2u));
    r0 = (r6) + ((r0 << 3u));
    r4 = (r0) + (0x190u);
    r0 = _cfg_rd32((r0 + 0x1b4u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003da09c; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x1u; }
    if (N != V) { r0 = __h18_call_002a06c8(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    s[2] = s[16];
    s[1] = s[16];
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x0u;
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = __h18_call_0023eb7c(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002d5780(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_00254c6c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r7);
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003da09c; }
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r6) + ((r0 << 3u));
    r0 = (r0) + (0x1000u);
    _cfg_wr32((r0 + 0x30u), r1);
    r1 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr32((r0 + 0x34u), r1);
L_003da09c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003d9fe0; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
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

// DECOMP_FUNC(0x00310fa8, 240)
extern "C" u32 __h18_lift_00310fa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00310fa8");
extern "C" u32 __h18_lift_00310fa8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r1 = 0x49f91cu;
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00310fdc; case 1u: goto L_00310fec; case 2u: goto L_00311008; case 3u: goto L_00311024; case 4u: goto L_00311068; case 5u: goto L_00311074; default: break; } }
    goto L_00311084;
L_00310fdc:;
    s[0] = _cfg_rd32((r1 + 0xd0u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    goto L_0031106c;
L_00310fec:;
    s[0] = _cfg_rd32((r1 + 0xd4u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00311084;
L_00311008:;
    s[0] = _cfg_rd32((r1 + 0xd8u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00311084;
L_00311024:;
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_rd32((r0 + 0x70u));
    s[3] = _cfg_rd32((r0 + 0x64u));
    s[1] = _cfg_rd32((r0 + 0x78u));
    s[2] = _cfg_rd32((r0 + 0x6cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    r0 = __h18_call_002820a4(r0, r1, r2, r3);
    s[1] = 0x42654ca3u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00311084;
L_00311068:;
    r0 = 0x1f4u;
L_0031106c:;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    goto L_00311084;
L_00311074:;
    s[0] = _cfg_rd32((r1 + 0xdcu));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
L_00311084:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036b2b0, 244)
extern "C" u32 __h18_lift_0036b2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036b2b0");
extern "C" u32 __h18_lift_0036b2b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4211b8u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = (r0) + (0x60u);
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r0 + 0x64u));
    r2 = _cfg_rd32((r0 + 0x68u));
    r3 = 0x1u;
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    r2 = (r2) - (r1);
    if (C && !Z) { r0 = (r2 << 25u); }
    r12 = (r3) + (_cfg_asr32(r2, 6u));
    if (C && !Z) { r0 = (r0 >> 31u); }
    if (!C || Z) { r0 = 0x0u; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r3) + (_cfg_asr32(r2, 6u)); }
    if (Z || (N != V)) { goto L_0036b300; }
L_0036b2f4:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0036b2f4; }
L_0036b300:;
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036b320; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036b320:;
    r1 = 0x421ca0u;
    r0 = 0x4210b0u;
    _cfg_wr32((r4 - 0x30u), r1);
    r4 = (r4 - 0x30u);
    _cfg_wr32((r4 - 0x30u), r0);
    r4 = (r4 - 0x30u);
    r0 = (r4) + (0x20u);
    r1 = _cfg_rd32((r4 + 0x24u));
    _cfg_wr32((r4 + 0x28u), r1);
    r2 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036b360; }
    r0 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r0 + 0xcu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_0036b360:;
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32((r4 + 0x10u));
    r0 = (r4) + (0x10u);
    _cfg_wr32((r4 + 0x18u), r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036b390; }
    r0 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r0 + 0xcu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_0036b390:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ad13c, 244)
extern "C" u32 __h18_lift_003ad13c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ad13c");
extern "C" u32 __h18_lift_003ad13c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43d9e0u;
    r4 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_003ad214; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = (~(0x0u));
    if (!Z) { goto L_003ad1ec; }
    _cfg_wr32((r4 + 0x4u), r5);
    r0 = 0x0u;
    _cfg_wr16((r4 + 0x8u), r6);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r1 = 0x0u;
L_003ad178:;
    r3 = _cfg_rd16((r0 + 0xa0u));
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (!Z) { goto L_003ad190; }
    r0 = _cfg_rd16(r0);
    _cfg_wr16((r4 + 0x8u), r0);
    goto L_003ad1a0;
L_003ad190:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x4b0u, N, Z, C, V);
    r0 = (r0) + (0xa8u);
    if (Z || (N != V)) { goto L_003ad178; }
L_003ad1a0:;
    _cfg_wr32((r4 + 0x14u), r5);
    r0 = 0x0u;
    _cfg_wr16((r4 + 0x18u), r6);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r1 = 0x0u;
L_003ad1b4:;
    r3 = _cfg_rd16((r0 + 0xa0u));
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (!Z) { goto L_003ad1cc; }
    r0 = _cfg_rd16(r0);
    _cfg_wr16((r4 + 0x18u), r0);
    goto L_003ad1dc;
L_003ad1cc:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x4b0u, N, Z, C, V);
    r0 = (r0) + (0xa8u);
    if (Z || (N != V)) { goto L_003ad1b4; }
L_003ad1dc:;
    r0 = _cfg_rd16s((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r1 = 0x1u; }
    if (N == V) { r0 = __h18_call_00294568(r0, r1, r2, r3); }
L_003ad1ec:;
    _cfg_wr32((r4 + 0xcu), r5);
    r0 = 0x0u;
    _cfg_wr16((r4 + 0x10u), r6);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r1 = 0x0u;
L_003ad200:;
    r2 = _cfg_rd16((r0 + 0xa0u));
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!Z) { goto L_003ad218; }
    r0 = _cfg_rd16(r0);
    _cfg_wr16((r4 + 0x10u), r0);
L_003ad214:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003ad218:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x4b0u, N, Z, C, V);
    r0 = (r0) + (0xa8u);
    if (Z || (N != V)) { goto L_003ad200; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003f6db4, 244)
extern "C" u32 __h18_lift_003f6db4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003f6db4");
extern "C" u32 __h18_lift_003f6db4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    s[18] = s[1];
    s[21] = s[2];
    sp = (sp) - (0x14u);
    s[22] = 0xbf000000u;
    s[20] = 0x4222f983u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[22]));
    s[17] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[0] = s[17];
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[16] = s[0];
    s[0] = s[17];
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[17] = s[0];
    s[0] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[22]));
    s[19] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[0] = s[19];
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[18] = s[0];
    s[0] = s[19];
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[19] = s[0];
    s[0] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[22]));
    s[21] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[0] = s[21];
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[2] = s[0];
    s[0] = s[21];
    s[20] = s[2];
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[1] = s[0];
    s[4] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[19]));
    s[2] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[18]));
    r0 = 0x4ea81cu;
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[19]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[18]));
    s[6] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[16]));
    s[7] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    s[5] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) - (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) - (_cfg_f32(s[3]) * _cfg_f32(s[17])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[17])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[17])));
    _cfg_wr32(sp, s[5]);
    _cfg_wr32((sp + 0x4u), s[6]);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0xcu), s[7]);
    r1 = _cfg_rd32(sp);
    r2 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_rd32((sp + 0x8u));
    r12 = _cfg_rd32((sp + 0xcu));
    r0 = (r0) + (0x100u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    sp = (sp) + (0x14u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
    sp += 4u;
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

// DECOMP_FUNC(0x002e8130, 248)
extern "C" u32 __h18_lift_002e8130(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonThunder_func_002e8130");
extern "C" u32 __h18_lift_002e8130(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    { u32 _a = (r0 + 0x2cu); u32 _wb = (r0 + 0x2cu); r2 = _cfg_rd32(_a); r0 = _wb; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = ((r2) & 0xFFFFu);
    r0 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r8 = r1;
    r0 = 0x4727a8u;
    r1 = (r6) + ((r6 << 1u));
    sp = (sp) - (0x8u);
    r5 = (r0) + ((r1 << 3u));
    r1 = 0x6a9u;
    r7 = _cfg_rd32((r5 + 0x14u));
    r0 = 0x410284u;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (r7) + (0x40u);
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r3 = (r0) + (0x40u);
    r12 = (r0) + (0x28u);
    _cfg_wr32((r0 + 0x24u), r2);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x34u), r3);
    s[0] = 0x3f800000u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r4 = r0;
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = (r0 + 0x10u);
    r2 = r7;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0xcu), s[0]);
    r1 = r8;
    r0 = r3;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r4 + 0x30u), r1);
    r1 = _cfg_rd32(r5);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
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

// DECOMP_FUNC(0x002eb634, 248)
extern "C" u32 script_vm_func_002eb634(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x49f91cu;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r1 = 0x447e28u;
    r0 = _cfg_rd8((r0 + 0x284u));
    r5 = 0x49f91cu;
    r4 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr8((r5 + 0x284u), r0); }
    if (!Z) { goto L_002eb6e0; }
    r0 = (r5) + (0x94u);
    r0 = script_vm_func_002711e0(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x2f8u), r0);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r6 = (r5) + (0x308u);
    _cfg_wr32((r5 + 0x2fcu), r0);
    r0 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((r5 + 0x300u), r0);
    r0 = 0x447e88u;
    r1 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r5 + 0x304u), r1);
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x1cu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r3 = (r5) + (0x324u);
    r0 = _cfg_rd32((r0 + 0x4cu));
    _cfg_wr32((r5 + 0x314u), r0);
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r5 + 0x318u), r0);
    r0 = _cfg_rd32((r4 + 0x2cu));
    _cfg_wr32((r5 + 0x31cu), r0);
    r0 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((r5 + 0x320u), r0);
    r0 = (r5) + (0x94u);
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
    r0 = _cfg_rd32((r5 + 0x90u));
    _cfg_wr32((r5 + 0x330u), r0);
    _cfg_wr32((r5 + 0x334u), r0);
L_002eb6e0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_002c55e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c55e4"); // 0x002c55e4
// DECOMP_FUNC(0x002ebf64, 248)
extern "C" u32 __h18_lift_002ebf64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ebf64");
extern "C" u32 __h18_lift_002ebf64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    s[0] = 0x3f800000u;
    s[2] = 0x3ecccccdu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r6 = _cfg_rd32((r0 + 0xcu));
    r0 = 0xfu;
    (void)_cfg_sub_f(r6, 0xfu, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002ebfc0; }
    s[16] = s[2];
    r5 = 0x0u;
    r1 = r6;
    s[1] = s[16];
    r0 = __h18_call_002c55e4(r0, r1, r2, r3);
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    (void)_cfg_sub_f(r6, 0xfu, N, Z, C, V);
    if (Z) { r5 = 0x1u; }
    _cfg_wr32(r4, s[0]);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { goto L_002ebffc; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ec000; }
    goto L_002ebffc;
L_002ebfc0:;
    s[16] = s[0];
    s[0] = s[2];
    r6 = (r6) - (0xfu);
    r5 = 0x0u;
    r1 = r6;
    s[1] = s[16];
    r0 = __h18_call_002c55e4(r0, r1, r2, r3);
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    (void)_cfg_sub_f(r6, 0xfu, N, Z, C, V);
    if (Z) { r5 = 0x1u; }
    _cfg_wr32(r4, s[0]);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { goto L_002ebffc; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ec000; }
L_002ebffc:;
    _cfg_wr32(r4, s[16]);
L_002ec000:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ec01c; }
    r2 = (r0) + (0x13u);
    (void)_cfg_sub_f(r2, 0x27u, N, Z, C, V);
    if (C) { goto L_002ec038; }
L_002ec01c:;
    _cfg_wr32((r4 + 0x4u), r1);
L_002ec020:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    _cfg_wr32((r4 + 0xcu), r0);
    if (!Z && (N == V)) { _cfg_wr32((r4 + 0xcu), r1); }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002ec038:;
    r2 = (r0) + (0x1du);
    (void)_cfg_sub_f(r2, 0x3bu, N, Z, C, V);
    if (C) { r2 = (r0) + (0x9u); }
    if (C) { (void)_cfg_sub_f(r2, 0x13u, N, Z, C, V); }
    if (!C) { r2 = 0x2u; }
    if (!C) { _cfg_wr32((r4 + 0x4u), r2); }
    goto L_002ec020;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}


// DECOMP_FUNC(0x00348450, 248)
extern "C" u32 __h18_lift_00348450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00348450");
extern "C" u32 __h18_lift_00348450(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r5 = r0;
    r7 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r8 = 0x0u;
    s[16] = 0x3f800000u;
    s[17] = 0x0u;
    if (Z) { goto L_00348490; }
    r0 = 0xcu;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003484b0; }
    r1 = 0x4204d0u;
    _cfg_wr32((r0 + 0x8u), s[16]);
    goto L_003484ac;
L_00348490:;
    r0 = 0x20u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003484b0; }
    r1 = 0x420358u;
    _cfg_wr32((r0 + 0x8u), s[17]);
L_003484ac:;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
L_003484b0:;
    r4 = r0;
    r1 = r5;
    r0 = 0x68u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003484fc; }
    _cfg_wr32((r0 + 0x4u), r8);
    r1 = 0x420488u;
    s[0] = 0x3c23d70au;
    _cfg_wr32((r0 + 0x8u), r8);
    _cfg_wr32((r0 + 0xcu), r8);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x14u), r4);
    _cfg_wr32((r0 + 0x58u), s[17]);
    _cfg_wr32((r0 + 0x5cu), s[16]);
    _cfg_wr32((r0 + 0x60u), r8);
    _cfg_wr32((r0 + 0x64u), r8);
L_003484fc:;
    r6 = r0;
    r2 = r7;
    r1 = r5;
    r0 = __h18_call_00348548(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r5 = (r5) + (0x40u);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r12 = _cfg_rd32((r0 + 0x14u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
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

// DECOMP_FUNC(0x0035c65c, 248)
extern "C" u32 __h18_lift_0035c65c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035c65c");
extern "C" u32 __h18_lift_0035c65c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r6 = 0x472b40u;
    r0 = 0x0u;
    r8 = r1;
    r5 = r2;
    r7 = (r6) + (0x98u);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
L_0035c684:;
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd8((r0 + 0x8u));
    r1 = (r6) + ((r0 << 3u));
    r0 = _cfg_rd32((r1 + 0x4u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { r3 = _cfg_rd32(r1); }
    r0 = (r4) + (_cfg_asr32(r0, 1u));
    if (Z) { goto L_0035c6b0; }
    r2 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    r3 = _cfg_rd32((r2 + r1));
L_0035c6b0:;
    r1 = _cfg_rd32(r5);
    r2 = sp;
    _cfg_wr32(sp, r1);
    r1 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0035c73c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035c734; }
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd8((r0 + 0x8u));
    r1 = (r7) + ((r0 << 3u));
    r0 = _cfg_rd32((r1 + 0x4u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { r12 = _cfg_rd32(r1); }
    r0 = (r4) + (_cfg_asr32(r0, 1u));
    if (Z) { goto L_0035c700; }
    r2 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    r12 = _cfg_rd32((r2 + r1));
L_0035c700:;
    r1 = _cfg_rd32(r5);
    r2 = sp;
    r3 = (sp) + (0xcu);
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((sp + 0xcu), r1);
    r1 = (sp) + (0x4u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd32((sp + 0x4u)); }
    if (Z) { _cfg_wr32(r5, r0); }
    if (Z) { goto L_0035c684; }
L_0035c734:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035c73c:;
    r0 = _cfg_rd32(r5);
    _cfg_wr32(r8, r0);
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

// DECOMP_FUNC(0x002cbde4, 252)
extern "C" u32 __h18_lift_002cbde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002cbde4");
extern "C" u32 __h18_lift_002cbde4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[632];
    _cfg_zero_sp(sp_buf, 632u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 632));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r0;
    sp = (sp) - (0x1f4u);
    r0 = r1;
    r5 = r2;
    r2 = 0x0u;
    r1 = sp;
    r0 = __h18_call_00254ac4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cbe50; }
    r7 = 0x0u;
    _cfg_wr32((r4 + 0x14u), r7);
    _cfg_wr32((r4 + 0x18u), r7);
    _cfg_wr32((r4 + 0xcu), r7);
    r1 = sp;
    r2 = 0x6u;
    r0 = (r4) + (0x8u);
    _cfg_wr32((r4 + 0x10u), r7);
    r0 = __h18_call_002bb8e4(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_002cbe68; }
    r0 = r6;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x1f4u);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_002cbe50:;
    r0 = 0xe0e046bcu;
    r4 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x1f4u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_002cbe68:;
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = r5;
    r1 = _cfg_rd32((r0 + 0x3cu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    r0 = (r5) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (!N) { goto L_002cbec4; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002cbeb8; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r7);
L_002cbeb8:;
    sp = (sp) + (0x1f4u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_002cbec4:;
    r0 = 0x0u;
    r4 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x1f4u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d16b8, 252)
extern "C" u32 __h18_lift_002d16b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonFlash_func_002d16b8");
extern "C" u32 __h18_lift_002d16b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r5 = r0;
    sp = (sp) - (0xcu);
    r7 = ((r5 << 3u)) - (r0);
    r9 = r1;
    r10 = 0x472608u;
    r1 = 0xd4au;
    r0 = 0x4101ccu;
    r8 = (r10) + ((r7 << 2u));
    r11 = r2;
    r6 = _cfg_rd32((r8 + 0x18u));
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (r6) + (0x50u);
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r4 = r0;
    r2 = (~(0x0u));
    r3 = (r0) + (0x50u);
    _cfg_wr32((r0 + 0x30u), r2);
    r0 = (r0 + 0x30u);
    r12 = (r4) + (0x34u);
    _cfg_wr32((r0 + 0x10u), r3);
    r0 = 0x472520u;
    r1 = 0x0u;
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = (r4) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = r3;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r2 = r6;
    _cfg_wr32(r4, r1);
    _cfg_wr32((r4 + 0x4u), r1);
    s[0] = 0x3f800000u;
    _cfg_wr32((r4 + 0x8u), r1);
    _cfg_wr32((r4 + 0xcu), r1);
    _cfg_wr32((r4 + 0xcu), s[0]);
    _cfg_wr32((r4 + 0x10u), r1);
    _cfg_wr32((r4 + 0x14u), r1);
    _cfg_wr32((r4 + 0x18u), r1);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x1cu), s[0]);
    r1 = r9;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r2 = _cfg_rd32((r8 + 0x4u));
    r1 = r11;
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3cu), r0);
    r1 = _cfg_rd32((r10 + (r7 << 2u)));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = r4;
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

// DECOMP_FUNC(0x002fb1f8, 252)
extern "C" u32 __h18_lift_002fb1f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002fb1f8");
extern "C" u32 __h18_lift_002fb1f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x447e28u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fb2e8; }
    r0 = __h18_call_0027054c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (!Z) { goto L_002fb248; }
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002fb290; }
    r0 = 0xc6u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fb248; }
    r0 = 0x108u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fb260; }
L_002fb248:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x30u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_002fb290; }
    goto L_002fb27c;
L_002fb260:;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = 0x63u;
    r2 = r0;
    r0 = __h18_call_0027b524(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002fb2a0;
L_002fb27c:;
    r0 = 0x719u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002fb2d8; }
L_002fb290:;
    r3 = 0x0u;
    r2 = r3;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
L_002fb29c:;
    r0 = __h18_call_0027b524(r0, r1, r2, r3);
L_002fb2a0:;
    /* nop */
    r0 = __h18_call_0027b4ec(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0027b424(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0027b100(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0027af3c(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00277f9c(r0, r1, r2, r3);
L_002fb2d8:;
    { u32 _a = (r4 + 0x2cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = 0x63u;
    r2 = r0;
    goto L_002fb29c;
L_002fb2e8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00321344, 252)
extern "C" u32 __h18_lift_00321344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonFlash_func_00321344");
extern "C" u32 __h18_lift_00321344(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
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
    r0 = (r0) + (0x3cu);
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x8u);
    { u32 _b = r0;
    r4 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r1 = 0xb4du;
    r0 = _cfg_rd32((r6 + 0x38u));
    r5 = (r0 << 5u);
    r0 = 0x4101ccu;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (r5) + (0x10u);
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, r1);
    r5 = r0;
    _cfg_wr32((r0 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_002691f0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r0);
    r2 = _cfg_rd32((r6 + 0x38u));
    r1 = r0;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00321420; }
    r0 = _cfg_rd32((r1 + 0x8u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x3cu));
    if (!C || Z) { goto L_00321420; }
    s[2] = 0x3f000000u;
    s[1] = 0x0u;
    s[0] = 0x3f800000u;
L_003213d0:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003213f8; }
    _cfg_wr32(r0, s[2]);
    _cfg_wr32((r0 + 0x4u), s[1]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    r3 = (r0) + (0xcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r3 = (r0) + (0x14u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    goto L_0032140c;
L_003213f8:;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[2]);
L_0032140c:;
    _cfg_wr32((r0 + 0x1cu), s[0]);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (0x20u);
    if (!C) { goto L_003213d0; }
L_00321420:;
    sp = (sp) + (0x8u);
    r0 = r5;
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

// DECOMP_FUNC(0x00368710, 252)
extern "C" u32 __h18_lift_00368710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00368710");
extern "C" u32 __h18_lift_00368710(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x421074u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4cu);
    r0 = __h18_call_002a803c(r0, r1, r2, r3);
    r0 = (r0) - (0x10u);
    r0 = __h18_call_002a803c(r0, r1, r2, r3);
    r1 = (r0) - (0xcu);
    r4 = (r0) - (0x10u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r5 = 0x1u;
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { r0 = (r2) - (r1); }
    r3 = (r2) - (r1);
    if (C && !Z) { r0 = (r0 << 25u); }
    r3 = (r5) + (_cfg_asr32(r3, 6u));
    if (C && !Z) { r0 = (r0 >> 31u); }
    if (!C || Z) { r0 = 0x0u; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r2) - (r1); }
    if (!Z && (N == V)) { r2 = (r5) + (_cfg_asr32(r2, 6u)); }
    if (Z || (N != V)) { goto L_00368774; }
L_00368768:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00368768; }
L_00368774:;
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00368794; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00368794:;
    r4 = (r4) - (0x10u);
    r1 = (r4) + (0x4u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { r0 = (r2) - (r1); }
    r3 = (r2) - (r1);
    if (C && !Z) { r0 = (r0 << 25u); }
    r3 = (r5) + (_cfg_asr32(r3, 6u));
    if (C && !Z) { r0 = (r0 >> 31u); }
    if (!C || Z) { r0 = 0x0u; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { r2 = (r2) - (r1); }
    if (!Z && (N == V)) { r2 = (r5) + (_cfg_asr32(r2, 6u)); }
    if (Z || (N != V)) { goto L_003687dc; }
L_003687d0:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003687d0; }
L_003687dc:;
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003687fc; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003687fc:;
    r0 = (r4) - (0x1cu);
    r0 = __h18_call_003740f0(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_0016b024(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0016b024"); // 0x0016b024
// DECOMP_FUNC(0x003f5e9c, 252)
extern "C" u32 __h18_lift_003f5e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f5e9c");
extern "C" u32 __h18_lift_003f5e9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r5 = r0;
    r1 = 0x66666667u;
    r3 = _cfg_rd32((r0 + 0x8u));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r2))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r0, 4u);
    r0 = (r1) - (_cfg_asr32(r0, 31u));
    r1 = (r0 << 9u);
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    _cfg_wr32((r5 + 0xcu), r1);
    if (Z || (N != V)) { goto L_003f5efc; }
    r4 = 0x44e930u;
    r0 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((r5 + 0x8u), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x4u), r0);
    if (Z) { goto L_003f5f8c; }
L_003f5efc:;
    r1 = _cfg_rd32((r5 + 0x14u));
    r0 = _cfg_rd32((r5 + 0xcu));
    r7 = _cfg_rd32((r5 + 0x4u));
    r8 = 0x0u;
    r0 = _cfg_asr32(r0, ((r1) & 0xFFu) >= 32u ? 31u : ((r1) & 0xFFu));
    r1 = _cfg_asr32(r0, 31u);
    r0 = (r0) + ((r1 >> 24u));
    r9 = _cfg_asr32(r0, 8u);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r10 = 0x4u; }
    if (Z || (N != V)) { goto L_003f5f88; }
L_003f5f28:;
    r0 = _cfg_rd32((r5 + 0x14u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003f5f78; }
L_003f5f38:;
    r1 = _cfg_rd32(r5);
    r0 = (r4) + ((r4 << 1u));
    r0 = ((r4 << 5u)) - (r0);
    r2 = (r7) + ((r4 << 1u));
    _cfg_wr32((r1 + (r0 << 4u)), r6);
    r1 = _cfg_rd32(r5);
    r3 = (r10) + ((r0 << 4u));
    _cfg_wr32((r1 + r3), r2);
    r1 = _cfg_rd32(r5);
    r0 = (r1) + ((r0 << 4u));
    r0 = __h18_call_0016b024(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x14u));
    r4 = (r4) + (0x1u);
    r6 = (r6) + (0x28u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003f5f38; }
L_003f5f78:;
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, r9, N, Z, C, V);
    r7 = (r7) + ((r0 << 9u));
    if (N != V) { goto L_003f5f28; }
L_003f5f88:;
    r0 = 0x1u;
L_003f5f8c:;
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


// DECOMP_FUNC(0x0030f418, 256)
extern "C" u32 __h18_lift_0030f418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0030f418");
extern "C" u32 __h18_lift_0030f418(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = 0x4222f983u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[17] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = s[17];
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[16] = s[0];
    s[0] = s[17];
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    r0 = 0x4ea81cu;
    s[11] = 0x3f800000u;
    s[10] = s[0];
    r1 = (r0) + (0x100u);
    s[3] = _cfg_rd32((r0 + 0x108u));
    s[4] = _cfg_u32(_cfg_f32(s[11]) - _cfg_f32(s[16]));
    { u32 _b = r1;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[9] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    r0 = (r0) + (0x140u);
    s[7] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[5]));
    s[13] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    s[8] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[6]));
    s[14] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[3]));
    s[15] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[0] = s[10];
    s[12] = s[2];
    s[19] = _cfg_u32(_cfg_f32(s[11]) - _cfg_f32(s[9]));
    s[1] = 0x0u;
    s[17] = _cfg_u32(_cfg_f32(s[11]) - _cfg_f32(s[7]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[13]) * _cfg_f32(s[4])));
    s[6] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[18] = _cfg_u32(_cfg_f32(s[11]) - _cfg_f32(s[8]));
    s[10] = s[3];
    s[3] = _cfg_u32((-_cfg_f32(s[3])) + (_cfg_f32(s[14]) * _cfg_f32(s[4])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[19]) * _cfg_f32(s[16])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[17]) * _cfg_f32(s[16])));
    s[11] = s[2];
    s[2] = s[12];
    s[5] = s[6];
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[18]) * _cfg_f32(s[16])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[14]) * _cfg_f32(s[4])));
    s[6] = _cfg_u32((-_cfg_f32(s[6])) + (_cfg_f32(s[15]) * _cfg_f32(s[4])));
    s[2] = _cfg_u32((-_cfg_f32(s[2])) + (_cfg_f32(s[13]) * _cfg_f32(s[4])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[15]) * _cfg_f32(s[4])));
    _cfg_wr32(r0, s[7]);
    _cfg_wr32((r0 + 0x4u), s[11]);
    _cfg_wr32((r0 + 0x8u), s[3]);
    _cfg_wr32((r0 + 0xcu), s[1]);
    s[12] = s[2];
    _cfg_wr32((r0 + 0x10u), s[12]);
    _cfg_wr32((r0 + 0x14u), s[8]);
    _cfg_wr32((r0 + 0x18u), s[5]);
    _cfg_wr32((r0 + 0x1cu), s[1]);
    _cfg_wr32((r0 + 0x20u), s[10]);
    _cfg_wr32((r0 + 0x24u), s[6]);
    _cfg_wr32((r0 + 0x28u), s[9]);
    _cfg_wr32((r0 + 0x2cu), s[1]);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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

// DECOMP_FUNC(0x003151ec, 256)
extern "C" u32 __h18_lift_003151ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonFlash_func_003151ec");
extern "C" u32 __h18_lift_003151ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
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
    r0 = (r0) + (0x3cu);
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x8u);
    { u32 _b = r0;
    r4 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x82au;
    r0 = _cfg_rd32((r6 + 0x38u));
    r0 = (r0) + ((r0 << 2u));
    r5 = (r0 << 3u);
    r0 = 0x4101ccu;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (r5) + (0x10u);
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, r1);
    r5 = r0;
    _cfg_wr32((r0 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_002691f0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r0);
    r2 = _cfg_rd32((r6 + 0x38u));
    r1 = r0;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003152cc; }
    r0 = _cfg_rd32((r1 + 0x8u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x3cu));
    if (!C || Z) { goto L_003152cc; }
    s[2] = 0x3f000000u;
    s[1] = 0x0u;
    s[0] = 0x3f800000u;
L_0031527c:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003152a4; }
    _cfg_wr32(r0, s[2]);
    _cfg_wr32((r0 + 0x4u), s[1]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    r3 = (r0) + (0xcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r3 = (r0) + (0x14u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    goto L_003152b8;
L_003152a4:;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[2]);
L_003152b8:;
    _cfg_wr32((r0 + 0x1cu), s[0]);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (0x20u);
    if (!C) { goto L_0031527c; }
L_003152cc:;
    sp = (sp) + (0x8u);
    r0 = r5;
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

// DECOMP_FUNC(0x0031a758, 256)
extern "C" u32 __h18_lift_0031a758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonFlash_func_0031a758");
extern "C" u32 __h18_lift_0031a758(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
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
    r0 = (r0) + (0x3cu);
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x8u);
    { u32 _b = r0;
    r4 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x666u;
    r0 = _cfg_rd32((r6 + 0x38u));
    r0 = (r0) + ((r0 << 1u));
    r5 = (r0 << 3u);
    r0 = 0x4101ccu;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (r5) + (0x10u);
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, r1);
    r5 = r0;
    _cfg_wr32((r0 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_002691f0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r0);
    r2 = _cfg_rd32((r6 + 0x38u));
    r1 = r0;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031a838; }
    r0 = _cfg_rd32((r1 + 0x8u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x3cu));
    if (!C || Z) { goto L_0031a838; }
    s[2] = 0x3f000000u;
    s[1] = 0x0u;
    s[0] = 0x3f800000u;
L_0031a7e8:;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0031a810; }
    _cfg_wr32(r0, s[2]);
    _cfg_wr32((r0 + 0x4u), s[1]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    r3 = (r0) + (0xcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r3 = (r0) + (0x14u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    goto L_0031a824;
L_0031a810:;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    _cfg_wr32((r0 + 0xcu), s[1]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[2]);
L_0031a824:;
    _cfg_wr32((r0 + 0x1cu), s[0]);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (0x20u);
    if (!C) { goto L_0031a7e8; }
L_0031a838:;
    sp = (sp) + (0x8u);
    r0 = r5;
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

// End of Batch 37 C.
