#include "types.h"
#include "ui/tbb_table.h"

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

extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60


extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c


extern "C" u32 __h18_call_001b1a88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001b1a88"); // 0x001b1a88
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10"); // 0x002c6c10


extern "C" u32 __h18_call_0011bc4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011bc4c"); // 0x0011bc4c
extern "C" u32 __h18_call_001464f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001464f8"); // 0x001464f8



extern "C" u32 __h18_call_00119b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00119b48"); // 0x00119b48
extern "C" u32 __h18_call_00126edc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00126edc"); // 0x00126edc
extern "C" u32 __h18_call_0013bef4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013bef4"); // 0x0013bef4
extern "C" u32 __h18_call_0013bf64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013bf64"); // 0x0013bf64
extern "C" u32 __h18_call_0013bff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013bff4"); // 0x0013bff4
extern "C" u32 __h18_call_0013c024(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013c024"); // 0x0013c024
extern "C" u32 __h18_call_001472a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001472a8"); // 0x001472a8
extern "C" u32 __h18_call_0022a0c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022a0c4"); // 0x0022a0c4
extern "C" u32 __h18_call_00232cfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00232cfc"); // 0x00232cfc
extern "C" u32 __h18_call_0023d448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d448"); // 0x0023d448
extern "C" u32 __h18_call_0023e590(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023e590"); // 0x0023e590
extern "C" u32 __h18_call_00253fa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00253fa0"); // 0x00253fa0
extern "C" u32 __h18_call_0025506c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025506c"); // 0x0025506c
extern "C" u32 __h18_call_00257744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00257744"); // 0x00257744
extern "C" u32 __h18_call_00259018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00259018"); // 0x00259018
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_00286928(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00286928"); // 0x00286928
extern "C" u32 __h18_call_00289640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00289640"); // 0x00289640
extern "C" u32 __h18_call_0028df3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0028df3c"); // 0x0028df3c
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_0029e2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2f4"); // 0x0029e2f4
extern "C" u32 __h18_call_002a140c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a140c"); // 0x002a140c
extern "C" u32 __h18_call_002a14a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a14a0"); // 0x002a14a0
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002ad714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad714"); // 0x002ad714
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002ae54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ae54c"); // 0x002ae54c
extern "C" u32 __h18_call_002aec80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aec80"); // 0x002aec80
extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_002b49d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b49d8"); // 0x002b49d8
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e60"); // 0x002b6e60
extern "C" u32 __h18_call_002b6e78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e78"); // 0x002b6e78
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bb09c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb09c"); // 0x002bb09c
extern "C" u32 __h18_call_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0128"); // 0x002c0128
extern "C" u32 __h18_call_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0a6c"); // 0x002c0a6c
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_00366070(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00366070"); // 0x00366070
extern "C" u32 __h18_call_00375c70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00375c70"); // 0x00375c70


extern "C" u32 AsdTexture_func_002bd730(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd730
extern "C" u32 AsdTexture_func_002bd940(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd940
extern "C" u32 BustupTex_func_002f59c8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002f59c8
extern "C" u32 Npc2d_func_002523d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002523d0
extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_00249b0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00249b0c
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 camp_func_002544e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002544e4
extern "C" u32 camp_func_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a8a08
extern "C" u32 camp_func_002a8a1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a8a1c
extern "C" u32 engine_func_0019fb4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0019fb4c
extern "C" u32 engine_func_00259510(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00259510
extern "C" u32 engine_func_0028949c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028949c
extern "C" u32 engine_func_00289628(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289628
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002b45f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b45f8
extern "C" u32 script_vm_func_0024bd4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024bd4c
extern "C" u32 script_vm_func_00259544(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00259544
extern "C" u32 script_vm_func_0026fbd0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026fbd0
extern "C" u32 script_vm_func_0027db24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027db24
extern "C" u32 script_vm_func_0028550c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028550c
extern "C" u32 script_vm_func_002eb634(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002eb634
extern "C" u32 ui_func_002204a8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002204a8
extern "C" u32 ui_func_00249bac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00249bac
extern "C" u32 ui_func_00249da4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00249da4
extern "C" u32 ui_func_00249f1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00249f1c
extern "C" u32 ui_func_00282b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00282b94
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002c615c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c615c


// Batch 24 B exact ARM encodings; each complete ledger extent is emitted as raw words.

// DECOMP_FUNC(0x0023a2ec, 28)
extern "C" __attribute__((naked)) void ui_func_0023a2ec() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d000f\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe28d3014\n"
        ".inst 0xe59d2010\n"
        ".inst 0xeb06ff56\n"
        ".inst 0xe49d4004\n"
        ".inst 0xe49df014\n"
    );
}
// DECOMP_FUNC(0x0023a330, 32)
extern "C" __attribute__((naked)) void script_vm_func_0023a330() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d000f\n"
        ".inst 0xe3e01102\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe28d3010\n"
        ".inst 0xe59d200c\n"
        ".inst 0xeb06ff44\n"
        ".inst 0xe49d4004\n"
        ".inst 0xe49df014\n"
    );
}

// DECOMP_FUNC(0x00258040, 52)
extern "C" u32 __h18_lift_00258040(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00258040");
extern "C" u32 __h18_lift_00258040(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x28u);
    r4 = r0;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_00253fa0(r0, r1, r2, r3);
    r0 = sp;
    r0 = (r0) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    sp = (sp) + (0x28u);
    r0 = (r0) & ~(0xfc00u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002f14d8, 52)
extern "C" u32 __h18_lift_002f14d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f14d8");
extern "C" u32 __h18_lift_002f14d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4800u);
    r0 = (r0) + (0x1bcu);
    r1 = 0x1u;
    r2 = _cfg_rd32(r0);
    r1 = (r2) & ~((((r4 & 0xFFu) >= 32u) ? 0u : (r1 << (r4 & 31u))));
    _cfg_wr32(r0, r1);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x002277c4, 56)
extern "C" u32 __h18_lift_002277c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002277c4");
extern "C" u32 __h18_lift_002277c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x1c00u);
    r4 = (r4) + (0xfcu);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002277f8; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32(r4); }
    if (Z) { r0 = (r0) + (0x100u); }
    if (Z) { r0 = _cfg_rd16s((r0 + 0x96u)); }
    if (!Z) { r0 = 0x0u; }
L_002277f8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022ebcc, 56)
extern "C" u32 shop_func_0022ebcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x17u, 0x0u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a1 >= t2) ? (0x0u) : (t2);
    u32 t4 = (a1 < t2) ? ((t1 + (a1 << 0x7u))) : (t3);
    return t4;
}

// DECOMP_FUNC(0x00237a5c, 56)
extern "C" u32 __h18_lift_00237a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237a5c");
extern "C" u32 __h18_lift_00237a5c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00375c70(r0, r1, r2, r3);
    r0 = (r0) | (r4);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r4 = r0;
    if (N) { goto L_00237a90; }
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_00366070(r0, r1, r2, r3);
    r0 = (r0) | (r4);
L_00237a90:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023a358, 56)
extern "C" u32 __h18_lift_0023a358(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023a358");
extern "C" u32 __h18_lift_0023a358(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r4);
    _cfg_wr32(sp + 16u, r5);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002a14a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0023a380; }
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002a140c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023a388; }
L_0023a380:;
    r0 = r4;
    r0 = __h18_call_00126edc(r0, r1, r2, r3);
L_0023a388:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024c500, 56)
extern "C" u32 __h18_lift_0024c500(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024c500");
extern "C" u32 __h18_lift_0024c500(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0023d448(r0, r1, r2, r3);
    r0 = (r0) + ((r5 << 3u));
    r0 = (r0) + (0xcf0u);
    r1 = _cfg_rd8((r0 + (r4 >> 3u)));
    r3 = (r4) & (0x7u);
    r2 = 0x1u;
    r0 = ((r3) >= 32u ? 0u : ((r2) << ((r3) & 31u)));
    r0 = (r0) & (0xffu);
    r0 = (r0) & (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024ddf8, 56)
extern "C" u32 ui_func_0024ddf8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 * a3);
    u32 t1 = ui_func_002c615c(t0, a2, a2, a3);
    u32 t2 = (a0 - t1);
    u32 t3 = (a1 * a3);
    u32 t4 = ui_func_002c615c(t3, a2, 0u, 0u);
    u32 t5 = (t4 + t2);
    return t5;
}

// DECOMP_FUNC(0x0024df5c, 56)
extern "C" u32 __h18_lift_0024df5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024df5c");
extern "C" u32 __h18_lift_0024df5c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x1u;
    r0 = __h18_call_001b1a88(r0, r1, r2, r3);
    r4 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024df90; }
L_0024df78:;
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_001b1a88(r0, r1, r2, r3);
    r4 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0024df78; }
L_0024df90:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00253394, 56)
extern "C" u32 __h18_lift_00253394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253394");
extern "C" u32 __h18_lift_00253394(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = _cfg_asr32(r4, 31u);
    r2 = (r4) + ((r1 >> 27u));
    r1 = _cfg_asr32(r2, 5u);
    r2 = (r2) & ~(0x1fu);
    r0 = (r0) + ((r1 << 2u));
    r2 = (r4) - (r2);
    r0 = _cfg_rd32((r0 + 0x750u));
    r1 = 0x1u;
    r0 = (r0) & (((r2 >= 32u) ? 0u : (r1 << (r2 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025b6b0, 56)
extern "C" u32 __h18_lift_0025b6b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025b6b0");
extern "C" u32 __h18_lift_0025b6b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = _cfg_asr32(r4, 31u);
    r2 = (r4) + ((r1 >> 27u));
    r1 = _cfg_asr32(r2, 5u);
    r2 = (r2) & ~(0x1fu);
    r0 = (r0) + ((r1 << 2u));
    r2 = (r4) - (r2);
    r0 = _cfg_rd32((r0 + 0x7d4u));
    r1 = 0x1u;
    r0 = (r0) & (((r2 >= 32u) ? 0u : (r1 << (r2 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025c4d0, 56)
extern "C" u32 __h18_lift_0025c4d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025c4d0");
extern "C" u32 __h18_lift_0025c4d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[0]); _cfg_wr32(sp + 4u, s[1]);
    _cfg_wr32(sp + 8u, s[2]); _cfg_wr32(sp + 12u, s[3]);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[3];
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025c4fc; }
    s[0] = s[16];
    r0 = (sp) + (0x8u);
    r0 = __h18_call_00119b48(r0, r1, r2, r3);
L_0025c4fc:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025ce8c, 56)
extern "C" u32 __h18_lift_0025ce8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025ce8c");
extern "C" u32 __h18_lift_0025ce8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x410u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025cebc; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_0025cec0; }
L_0025cebc:;
    r0 = 0x0u;
L_0025cec0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00282c0c, 56)
extern "C" u32 __h18_lift_00282c0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282c0c");
extern "C" u32 __h18_lift_00282c0c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x1c00u);
    r4 = (r4) + (0xfcu);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00282c40; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32(r4); }
    if (Z) { r0 = (r0) + (0x100u); }
    if (Z) { r0 = _cfg_rd16s((r0 + 0x94u)); }
    if (!Z) { r0 = 0x0u; }
L_00282c40:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002aea28, 56)
extern "C" __attribute__((minsize)) u32 camp_func_002aea28(u32 profile_id) {
    const auto* const table = smt4::ui::Tbb_GetGlobalSubTable(0x0Eu, 0);
    const void* const payload = smt4::ui::Tbb_GetPayloadData(table);
    const u32 row_count = smt4::ui::Tbb_GetRowCount(table);
    // Keep the 56-byte ARM slot while returning through r0 with the original
    // unsigned HS/LO boundary; the table calls and payload computation stay typed.
    register u32 result asm("r0");
    asm volatile(
        "cmp %1, %2\n"
        "movhs %0, #0\n"
        "addlo %0, %3, %1, lsl #4\n"
        : "=r"(result)
        : "r"(profile_id), "r"(row_count), "r"(reinterpret_cast<u32>(payload))
        : "cc");
    return result;
}

// DECOMP_FUNC(0x002b5b94, 56)
extern "C" u32 __h18_lift_002b5b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5b94");
extern "C" u32 __h18_lift_002b5b94(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    { u32 _b = lr;
    r0 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r6 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002ad714(r0, r1, r2, r3);
    lr = (sp) + (0x10u);
    r0 = r4;
    { u32 _b = lr;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c3aa8, 56)
extern "C" u32 __h18_lift_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8");
extern "C" u32 __h18_lift_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_get_tls();
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002c3ad0; }
    r0 = r4;
    r0 = __h18_call_001464f8(r0, r1, r2, r3);
    r0 = _cfg_get_tls();
    _cfg_wr32((r4 + 0x4u), r0);
L_002c3ad0:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d2954, 56)
extern "C" u32 __h18_lift_002d2954(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d2954");
extern "C" u32 __h18_lift_002d2954(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = _cfg_asr32(r4, 31u);
    r2 = (r4) + ((r1 >> 27u));
    r1 = _cfg_asr32(r2, 5u);
    r2 = (r2) & ~(0x1fu);
    r0 = (r0) + ((r1 << 2u));
    r2 = (r4) - (r2);
    r0 = _cfg_rd32((r0 + 0xd18u));
    r1 = 0x1u;
    r0 = (r0) & (((r2 >= 32u) ? 0u : (r1 << (r2 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d4e48, 56)
extern "C" u32 camp_func_002d4e48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2eu, 0x1u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a0 >= t2) ? (0x0u) : (t2);
    u32 t4 = (a0 < t2) ? ((t1 + (a0 << 0x2u))) : (t3);
    return t4;
}

// DECOMP_FUNC(0x002d4e80, 56)
extern "C" u32 camp_func_002d4e80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2eu, 0x0u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a0 >= t2) ? (0x0u) : (t2);
    u32 t4 = (a0 < t2) ? ((t1 + (a0 << 0x2u))) : (t3);
    return t4;
}

// DECOMP_FUNC(0x002d87e0, 56)
extern "C" u32 ui_func_002d87e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = BustupTex_func_002f59c8(t0, 0u, 0u, 0u);
    u32 t2 = ui_func_00249f1c(t1, 0u, 0u, 0u);
    u32 t3 = ui_func_00249da4(t1, 0x0u, 0x0u, 0u);
    u32 t4 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002df760, 56)
extern "C" u32 __h18_lift_002df760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002df760");
extern "C" u32 __h18_lift_002df760(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = _cfg_asr32(r4, 31u);
    r2 = (r4) + ((r1 >> 27u));
    r1 = _cfg_asr32(r2, 5u);
    r2 = (r2) & ~(0x1fu);
    r0 = (r0) + ((r1 << 2u));
    r2 = (r4) - (r2);
    r0 = _cfg_rd32((r0 + 0x744u));
    r1 = 0x1u;
    r0 = (r0) & (((r2 >= 32u) ? 0u : (r1 << (r2 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f0fe0, 56)
extern "C" u32 engine_func_002f0fe0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    if (t0 < 0x10u) {
        u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
        u32 t2 = (t1 + (t0 << 0x2u));
        u32 t3 = (t2 + 0x4800u);
        u32 t4 = (t3 + 0x17cu);
        u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(t4));
        u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    }
    return 0x1u;
}

// DECOMP_FUNC(0x002f14a0, 56)
extern "C" u32 __h18_lift_002f14a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f14a0");
extern "C" u32 __h18_lift_002f14a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = (r0) + (0x4800u);
    r1 = (r1) + (0x1bcu);
    r0 = 0x1u;
    r1 = _cfg_rd32(r1);
    r0 = (r1) & ((((r4 & 0xFFu) >= 32u) ? 0u : (r0 << (r4 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f35cc, 56)
extern "C" u32 __h18_lift_002f35cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f35cc");
extern "C" u32 __h18_lift_002f35cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = _cfg_asr32(r4, 31u);
    r2 = (r4) + ((r1 >> 27u));
    r1 = _cfg_asr32(r2, 5u);
    r2 = (r2) & ~(0x1fu);
    r0 = (r0) + ((r1 << 2u));
    r2 = (r4) - (r2);
    r0 = _cfg_rd32((r0 + 0xc98u));
    r1 = 0x1u;
    r0 = (r0) & (((r2 >= 32u) ? 0u : (r1 << (r2 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fb058, 56)
extern "C" u32 __h18_lift_002fb058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002fb058");
extern "C" u32 __h18_lift_002fb058(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = _cfg_asr32(r4, 31u);
    r2 = (r4) + ((r1 >> 27u));
    r1 = _cfg_asr32(r2, 5u);
    r2 = (r2) & ~(0x1fu);
    r0 = (r0) + ((r1 << 2u));
    r2 = (r4) - (r2);
    r0 = _cfg_rd32((r0 + 0xe58u));
    r1 = 0x1u;
    r0 = (r0) & (((r2 >= 32u) ? 0u : (r1 << (r2 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00211e54, 60)
extern "C" u32 engine_func_00211e54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x2u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t3 = script_vm_func_00259544(t2, t1, 0u, 0u);
    u32 t4 = script_vm_func_0026fbd0(t0, 0u, 0u, 0u);
    return 0x2u;
}

// DECOMP_FUNC(0x00231628, 60)
extern "C" u32 camp_func_00231628(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2bu, 0x1u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a1 < t2) ? ((a1 + (a1 << 0x2u))) : (t2);
    u32 t4 = (a1 >= t2) ? (0x0u) : (t3);
    u32 t5 = (a1 < t2) ? ((t1 + (t4 << 0x2u))) : (t4);
    return t5;
}

// DECOMP_FUNC(0x00235510, 60)
extern "C" u32 script_vm_func_00235510(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x27u, 0x0u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a1 < t2) ? ((a1 + (a1 << 0x4u))) : (t2);
    u32 t4 = (a1 >= t2) ? (0x0u) : (t3);
    u32 t5 = (a1 < t2) ? ((t1 + (t4 << 0x3u))) : (t4);
    return t5;
}

// DECOMP_FUNC(0x00235758, 60)
extern "C" u32 camp_func_00235758(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (0x1u + (a1 << 0x1u));
    u32 t1 = Tbb_GetGlobalSubTable(0x26u, t0, a2, a3);
    u32 t2 = Tbb_GetPayloadData(t1, 0u, 0u, 0u);
    u32 t3 = Tbb_GetRowCount(t1, 0u, 0u, 0u);
    u32 t4 = (a2 >= t3) ? (0x0u) : (t3);
    u32 t5 = (a2 < t3) ? ((t2 + (a2 << 0x5u))) : (t4);
    return t5;
}

// DECOMP_FUNC(0x002473d8, 60)
extern "C" u32 camp_func_002473d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2bu, 0x0u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a1 < t2) ? ((a1 + (a1 << 0x2u))) : (t2);
    u32 t4 = (a1 >= t2) ? (0x0u) : (t3);
    u32 t5 = (a1 < t2) ? ((t1 + (t4 << 0x2u))) : (t4);
    return t5;
}

// DECOMP_FUNC(0x00253f64, 60)
extern "C" u32 __h18_lift_00253f64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253f64");
extern "C" u32 __h18_lift_00253f64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00253f9c; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x48u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00253f98; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x48u), r5);
L_00253f98:;
    _cfg_wr8(r4, r5);
L_00253f9c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00259454, 60)
extern "C" u32 __h18_lift_00259454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259454");
extern "C" u32 __h18_lift_00259454(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r4 = r1;
    r0 = 0x0u;
    r0 = __h18_call_0028df3c(r0, r1, r2, r3);
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    r1 = 0x0u;
    r2 = r0;
    r3 = 0xfu;
    r0 = r5;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = __h18_call_00286928(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00269ee0, 60)
extern "C" u32 __h18_lift_00269ee0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00269ee0");
extern "C" u32 __h18_lift_00269ee0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x8u);
    r4 = r0;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x38u), r1);
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_0023e590(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x2cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027636c, 60)
extern "C" u32 script_vm_func_0027636c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2fu, 0x0u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a0 < t2) ? ((a0 + (a0 << 0x3u))) : (t2);
    u32 t4 = (a0 >= t2) ? (0x0u) : (t3);
    u32 t5 = (a0 < t2) ? ((t1 + (t4 << 0x2u))) : (t4);
    return t5;
}

// DECOMP_FUNC(0x00287b10, 60)
extern "C" u32 script_vm_func_00287b10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2fu, 0x1u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a0 < t2) ? ((a0 + (a0 << 0x1u))) : (t2);
    u32 t4 = (a0 >= t2) ? (0x0u) : (t3);
    u32 t5 = (a0 < t2) ? ((t1 + (t4 << 0x3u))) : (t4);
    return t5;
}

// DECOMP_FUNC(0x00288380, 60)
extern "C" u32 camp_func_00288380(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x1u, 0x2u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (t2 > a0) ? ((t1 + (a0 << 0x2u))) : (t2);
    u32 t4 = (t2 > a0) ? (static_cast<u32>(*reinterpret_cast<const u16*>(t3))) : (t3);
    u32 t5 = (t2 <= a0) ? (static_cast<u32>(*reinterpret_cast<const u16*>(t1))) : (t4);
    return t5;
}

// DECOMP_FUNC(0x002888dc, 60)
extern "C" u32 camp_func_002888dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x24u, 0x0u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a0 < t2) ? ((a0 + (a0 << 0x3u))) : (t2);
    u32 t4 = (a0 >= t2) ? ((~(0x0u))) : (t3);
    u32 t5 = (a0 < t2) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t1 + (t4 << 0x4u))))) : (t4);
    return t5;
}

// DECOMP_FUNC(0x00293a30, 60)
extern "C" u32 __h18_lift_00293a30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00293a30");
extern "C" u32 __h18_lift_00293a30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x8u);
    r4 = r0;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x3cu), r1);
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_0023e590(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x2cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a13d0, 60)
extern "C" u32 __h18_lift_002a13d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a13d0");
extern "C" u32 __h18_lift_002a13d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x8u);
    _cfg_wr8(r0, r1);
    r0 = (r0 + 0x4u);
    r0 = __h18_call_002bb09c(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r1);
    r4 = (r0) - (0x4u);
    _cfg_wr32((r0 + 0xcu), r1);
    r0 = sp;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x8u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cd6e4, 60)
extern "C" u32 script_vm_func_002cd6e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00259510(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_0024bd4c(t0, 0u, 0u, 0u);
    u32 t2 = engine_func_002b45f8(t0, t1, 0x12u, 0u);
    u32 t3 = (t2 == 0x0u) ? (0x1u) : (t2);
    u32 t4 = (t2 != 0x0u) ? (0x0u) : (t3);
    u32 t5 = battle_func_0028df54(t4, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002cdce0, 60)
extern "C" u32 __h18_lift_002cdce0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002cdce0");
extern "C" u32 __h18_lift_002cdce0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = ((r0) & 0xFFFFu);
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r0 = (r0) + ((r5 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0x48u));
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d03c4, 60)
extern "C" u32 __h18_lift_002d03c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d03c4");
extern "C" u32 __h18_lift_002d03c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002d03fc; }
    r0 = _cfg_rd16((r0 + 0x4u));
    r1 = _cfg_rd16((r4 + 0x4u));
    r0 = (r0) - (r1);
L_002d03fc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d4eb8, 60)
extern "C" u32 camp_func_002d4eb8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2cu, 0x0u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a0 < t2) ? ((a0 + (a0 << 0x2u))) : (t2);
    u32 t4 = (a0 >= t2) ? (0x0u) : (t3);
    u32 t5 = (a0 < t2) ? ((t1 + (t4 << 0x2u))) : (t4);
    return t5;
}

// DECOMP_FUNC(0x002d8818, 60)
extern "C" u32 engine_func_002d8818(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x2u, 0u, 0u, 0u);
    u32 t3 = ui_func_002204a8(t0, t1, t2, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002dbe50, 60)
extern "C" u32 engine_func_002dbe50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = (t1 + 0x4400u);
    u32 t3 = (t2 + 0xb4u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u8*>(t3));
    u32 t5 = (t4 + 0x1u);
    u32 t6 = (static_cast<s32>(t5) <= static_cast<s32>(t0)) ? (0x1u) : (t5);
    u32 t7 = (static_cast<s32>(t5) > static_cast<s32>(t0)) ? (0x0u) : (t6);
    u32 t8 = battle_func_0028df54(t7, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e4058, 60)
extern "C" u32 ui_func_002e4058(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = ui_func_00282b94(t1, t0, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1b4u) : (0x0u);
    u32 t4 = (t2 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s16*>((t2 + t3)))) : (t3);
    u32 t5 = battle_func_0028df54(t4, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002ebf28, 60)
extern "C" u32 camp_func_002ebf28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0xeu, 0x1u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a0 < t2) ? ((t1 + (a0 << 0x2u))) : (t2);
    u32 t4 = (a0 >= t2) ? (0x0u) : (t3);
    u32 t5 = (a0 < t2) ? (static_cast<u32>(*reinterpret_cast<const u16*>(t4))) : (t4);
    return t5;
}

// DECOMP_FUNC(0x002f0fa4, 60)
extern "C" u32 engine_func_002f0fa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = (t1 + 0x4400u);
    u32 t3 = (t2 + 0xb4u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u8*>(t3));
    u32 t5 = (t4 + 0x1u);
    u32 t6 = (static_cast<s32>(t5) >= static_cast<s32>(t0)) ? (0x1u) : (t5);
    u32 t7 = (static_cast<s32>(t5) < static_cast<s32>(t0)) ? (0x0u) : (t6);
    u32 t8 = battle_func_0028df54(t7, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f6294, 60)
extern "C" u32 __h18_lift_002f6294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f6294");
extern "C" u32 __h18_lift_002f6294(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    _cfg_wr16(sp, r0);
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    _cfg_wr16((sp + 0x2u), r0);
    r2 = 0x4u;
    r1 = sp;
    r0 = 0xeu;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f73a0, 60)
extern "C" u32 engine_func_002f73a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = ui_func_00249bac(t1, 0u, 0u, 0u);
    u32 t3 = camp_func_002a8a08(t2, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(t3));
    u32 t5 = (static_cast<s32>(t4) <= static_cast<s32>(t0)) ? (0x1u) : (t4);
    u32 t6 = (static_cast<s32>(t4) > static_cast<s32>(t0)) ? (0x0u) : (t5);
    u32 t7 = battle_func_0028df54(t6, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002fb3f0, 60)
extern "C" u32 camp_func_002fb3f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2cu, 0x3u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a0 < t2) ? ((a0 + (a0 << 0x2u))) : (t2);
    u32 t4 = (a0 >= t2) ? (0x0u) : (t3);
    u32 t5 = (a0 < t2) ? ((t1 + (t4 << 0x2u))) : (t4);
    return t5;
}

// DECOMP_FUNC(0x002fb42c, 60)
extern "C" u32 engine_func_002fb42c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2cu, 0x1u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a0 < t2) ? ((a0 + (a0 << 0x2u))) : (t2);
    u32 t4 = (a0 >= t2) ? (0x0u) : (t3);
    u32 t5 = (a0 < t2) ? ((t1 + (t4 << 0x2u))) : (t4);
    return t5;
}

// DECOMP_FUNC(0x002ff2e0, 60)
extern "C" u32 engine_func_002ff2e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = battle_func_00249b0c(t1, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (0x0u);
    u32 t4 = (static_cast<s32>(t3) <= static_cast<s32>(t0)) ? (0x1u) : (t2);
    u32 t5 = (static_cast<s32>(t3) > static_cast<s32>(t0)) ? (0x0u) : (t4);
    u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002ffdc4, 60)
extern "C" u32 __h18_lift_002ffdc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ffdc4");
extern "C" u32 __h18_lift_002ffdc4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xb4u);
    r1 = r4;
    r0 = _cfg_rd8(r0);
    r0 = (r0) + (0x1u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r0 = r1;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002fff90, 60)
extern "C" u32 camp_func_002fff90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = camp_func_002a8a08(t0, 0u, 0u, 0u);
    u32 t2 = (t1 + 0x9000u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u8*>((t2 + 0x10bu)));
    u32 t4 = camp_func_002a8a1c(t2, 0u, 0u, 0u);
    u32 t5 = (t3 - t4);
    u32 t6 = (static_cast<s32>(t5) >= static_cast<s32>(t0)) ? (0x1u) : (t5);
    u32 t7 = (static_cast<s32>(t5) < static_cast<s32>(t0)) ? (0x0u) : (t6);
    u32 t8 = battle_func_0028df54(t7, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00206d8c, 64)
extern "C" u32 __h18_lift_00206d8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00206d8c");
extern "C" u32 __h18_lift_00206d8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r0 + 0x64u));
    r2 = _cfg_rd8s((r4 + 0x64u));
    r1 = _cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_00206dc4; }
    r1 = _cfg_rd16((r4 + 0x50u));
    r0 = _cfg_rd16((r0 + 0x50u));
    r1 = (r1) - (r0);
L_00206dc4:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00206e30, 64)
extern "C" u32 __h18_lift_00206e30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00206e30");
extern "C" u32 __h18_lift_00206e30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r0 + 0x62u));
    r2 = _cfg_rd8s((r4 + 0x62u));
    r1 = _cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_00206e68; }
    r1 = _cfg_rd16((r4 + 0x50u));
    r0 = _cfg_rd16((r0 + 0x50u));
    r1 = (r1) - (r0);
L_00206e68:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00206e70, 64)
extern "C" u32 __h18_lift_00206e70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00206e70");
extern "C" u32 __h18_lift_00206e70(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r0 + 0x65u));
    r2 = _cfg_rd8s((r4 + 0x65u));
    r1 = _cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_00206ea8; }
    r1 = _cfg_rd16((r4 + 0x50u));
    r0 = _cfg_rd16((r0 + 0x50u));
    r1 = (r1) - (r0);
L_00206ea8:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00206eb0, 64)
extern "C" u32 __h18_lift_00206eb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00206eb0");
extern "C" u32 __h18_lift_00206eb0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r0 + 0x63u));
    r2 = _cfg_rd8s((r4 + 0x63u));
    r1 = _cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_00206ee8; }
    r1 = _cfg_rd16((r4 + 0x50u));
    r0 = _cfg_rd16((r0 + 0x50u));
    r1 = (r1) - (r0);
L_00206ee8:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00206ef0, 64)
extern "C" u32 __h18_lift_00206ef0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00206ef0");
extern "C" u32 __h18_lift_00206ef0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r0 + 0x61u));
    r2 = _cfg_rd8s((r4 + 0x61u));
    r1 = _cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_00206f28; }
    r1 = _cfg_rd16((r4 + 0x50u));
    r0 = _cfg_rd16((r0 + 0x50u));
    r1 = (r1) - (r0);
L_00206f28:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00230aa8, 64)
extern "C" u32 camp_func_00230aa8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x17u, 0x1u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a1 < t2) ? ((a1 + (a1 << 0x2u))) : (t2);
    u32 t4 = (a1 < t2) ? ((t3 + (a1 << 0x3u))) : (t3);
    u32 t5 = (a1 >= t2) ? (0x0u) : (t4);
    u32 t6 = (a1 < t2) ? ((t1 + (t5 << 0x3u))) : (t5);
    return t6;
}

// DECOMP_FUNC(0x00234278, 64)
extern "C" u32 __h18_lift_00234278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234278");
extern "C" u32 __h18_lift_00234278(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x8u);
    r1 = 0x1u;
    _cfg_wr8(r0, r1);
    r0 = (r0 + 0x4u);
    r0 = __h18_call_002bb09c(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r1);
    r4 = (r0) - (0x4u);
    _cfg_wr32((r0 + 0xcu), r1);
    r0 = sp;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x8u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002348a0, 64)
extern "C" u32 __h18_lift_002348a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002348a0");
extern "C" u32 __h18_lift_002348a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r1 = r2;
    r2 = r3;
    r3 = _cfg_rd32((sp + 0x8u));
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x5au));
    _cfg_wr16((r4 + 0x56u), r0);
    r0 = (r1) + (0x1u);
    _cfg_wr16((r4 + 0x5au), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002348e0, 64)
extern "C" u32 __h18_lift_002348e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002348e0");
extern "C" u32 __h18_lift_002348e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r1 = r2;
    r2 = r3;
    r3 = _cfg_rd32((sp + 0x8u));
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x5au));
    _cfg_wr16((r4 + 0x54u), r0);
    r0 = (r1) + (0x1u);
    _cfg_wr16((r4 + 0x5au), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023de18, 64)
extern "C" u32 __h18_lift_0023de18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023de18");
extern "C" u32 __h18_lift_0023de18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b6e78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_0023de50; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0023de50; }
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r0 = __h18_call_0022a0c4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x4u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r4 = 0x1u; }
L_0023de50:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024f7a8, 64)
extern "C" u32 camp_func_0024f7a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2eu, 0x2u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a0 < t2) ? ((a0 + (a0 << 0x1u))) : (t2);
    u32 t4 = (a0 < t2) ? ((t3 + (a0 << 0x3u))) : (t3);
    u32 t5 = (a0 >= t2) ? (0x0u) : (t4);
    u32 t6 = (a0 < t2) ? ((t1 + (t5 << 0x2u))) : (t5);
    return t6;
}

// DECOMP_FUNC(0x00253f24, 64)
extern "C" u32 __h18_lift_00253f24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253f24");
extern "C" u32 __h18_lift_00253f24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00253f5c; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x48u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00253f58; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x48u), r5);
L_00253f58:;
    _cfg_wr8(r4, r5);
L_00253f5c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00262a04, 64)
extern "C" u32 camp_func_00262a04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x24u, 0x0u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a0 < t2) ? ((a0 + (a0 << 0x3u))) : (t2);
    u32 t4 = (a0 >= t2) ? ((~(0x0u))) : (t3);
    u32 t5 = (a0 < t2) ? ((t1 + (t4 << 0x4u))) : (t4);
    u32 t6 = (a0 < t2) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t5 + 0x1u)))) : (t5);
    return t6;
}

// DECOMP_FUNC(0x0027db78, 64)
extern "C" u32 __h18_lift_0027db78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027db78");
extern "C" u32 __h18_lift_0027db78(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x0u;
    r3 = 0x10u;
    r1 = r2;
L_0027db8c:;
    r12 = (r2) + ((r2 << 2u));
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r12 = (r0) + ((r12 << 2u));
    r4 = (r12) + (0xf00u);
    _cfg_wr8((r12 + 0xf20u), r1);
    _cfg_wr16((r4 + 0x24u), r1);
    _cfg_wr8((r12 + 0xf23u), r1);
    r2 = (r2) + (0x1u);
    _cfg_wr16((r4 + 0x28u), r1);
    if (!Z) { goto L_0027db8c; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028889c, 64)
extern "C" u32 camp_func_0028889c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x24u, 0x0u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a0 < t2) ? ((a0 + (a0 << 0x3u))) : (t2);
    u32 t4 = (a0 >= t2) ? (0x0u) : (t3);
    u32 t5 = (a0 < t2) ? ((t1 + (t4 << 0x4u))) : (t4);
    u32 t6 = (a0 < t2) ? ((t5 + 0x4u)) : (t5);
    return t6;
}

// DECOMP_FUNC(0x0028ca7c, 64)
extern "C" u32 engine_func_0028ca7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = AsdTexture_func_002bd940(0x0u, a1, a2, a3);
    *reinterpret_cast<u32*>((t0 + 0x3cu)) = static_cast<u32>(0x1u);
    *reinterpret_cast<u32*>((t0 + 0x40u)) = static_cast<u32>(0x1u);
    u32 t1 = engine_func_0019fb4c(t0, a0, 0x0u, 0x30000u);
    u32 t2 = AsdTexture_func_002bd730(t0, 0u, 0u, 0u);
    return t0;
}

// DECOMP_FUNC(0x002a2268, 64)
extern "C" u32 __h18_lift_002a2268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a2268");
extern "C" u32 __h18_lift_002a2268(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r0 = (r1) - (r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    r1 = (r4) + ((r0 >> 3u));
    r0 = (r0) & (0x7u);
    r3 = _cfg_rd8((r1 + 0x14u));
    r2 = 0x1u;
    r0 = (r3) & ~(((r0 >= 32u) ? 0u : (r2 << (r0 & 31u))));
    _cfg_wr8((r1 + 0x14u), r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dbfa8, 64)
extern "C" u32 __h18_lift_002dbfa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002dbfa8");
extern "C" u32 __h18_lift_002dbfa8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x2u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (Z || (N != V)) { (void)_cfg_sub_f(r4, r0, N, Z, C, V); }
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (Z || (N != V)) { r0 = 0x1u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e4724, 64)
extern "C" u32 __h18_lift_002e4724(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e4724");
extern "C" u32 __h18_lift_002e4724(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r4 + 0x64u));
    r2 = _cfg_rd8s((r0 + 0x64u));
    r1 = _cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_002e475c; }
    r0 = _cfg_rd16((r0 + 0x50u));
    r1 = _cfg_rd16((r4 + 0x50u));
    r1 = (r0) - (r1);
L_002e475c:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e481c, 64)
extern "C" u32 __h18_lift_002e481c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e481c");
extern "C" u32 __h18_lift_002e481c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r4 + 0x62u));
    r2 = _cfg_rd8s((r0 + 0x62u));
    r1 = _cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_002e4854; }
    r0 = _cfg_rd16((r0 + 0x50u));
    r1 = _cfg_rd16((r4 + 0x50u));
    r1 = (r0) - (r1);
L_002e4854:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e485c, 64)
extern "C" u32 __h18_lift_002e485c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e485c");
extern "C" u32 __h18_lift_002e485c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r4 + 0x65u));
    r2 = _cfg_rd8s((r0 + 0x65u));
    r1 = _cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_002e4894; }
    r0 = _cfg_rd16((r0 + 0x50u));
    r1 = _cfg_rd16((r4 + 0x50u));
    r1 = (r0) - (r1);
L_002e4894:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e489c, 64)
extern "C" u32 __h18_lift_002e489c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e489c");
extern "C" u32 __h18_lift_002e489c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r4 + 0x63u));
    r2 = _cfg_rd8s((r0 + 0x63u));
    r1 = _cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_002e48d4; }
    r0 = _cfg_rd16((r0 + 0x50u));
    r1 = _cfg_rd16((r4 + 0x50u));
    r1 = (r0) - (r1);
L_002e48d4:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e48dc, 64)
extern "C" u32 __h18_lift_002e48dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e48dc");
extern "C" u32 __h18_lift_002e48dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r4 + 0x61u));
    r2 = _cfg_rd8s((r0 + 0x61u));
    r1 = _cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_002e4914; }
    r0 = _cfg_rd16((r0 + 0x50u));
    r1 = _cfg_rd16((r4 + 0x50u));
    r1 = (r0) - (r1);
L_002e4914:;
    r0 = r1;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f1018, 64)
extern "C" u32 engine_func_002f1018(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    if (t0 < 0x10u) {
        u32 t2 = ui_func_00293c98(t1, 0u, 0u, 0u);
        u32 t3 = (t2 + (t0 << 0x2u));
        u32 t4 = (t3 + 0x4800u);
        u32 t5 = (t4 + 0x17cu);
        *reinterpret_cast<u32*>(t5) = static_cast<u32>(t1);
    }
    return 0x1u;
}

// DECOMP_FUNC(0x002f123c, 64)
extern "C" u32 __h18_lift_002f123c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f123c");
extern "C" u32 __h18_lift_002f123c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = (r0) + (0x4000u);
    r2 = 0x1u;
    r1 = (r1) + (0x9d0u);
    r0 = (((r4) & 0xFFu) >= 32u ? 0u : ((r2) << ((r4) & 31u)));
    { u32 _a = r1; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r12 = _cfg_asr32(r0, 31u);
    r0 = (r0) | (r2);
    r2 = (r3) | (r12);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f78e8, 64)
extern "C" u32 __h18_lift_002f78e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f78e8");
extern "C" u32 __h18_lift_002f78e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x9d0u);
    r1 = 0x1u;
    r1 = (~((((r4 & 0xFFu) >= 32u) ? 0u : (r1 << (r4 & 31u)))));
    { u32 _a = r0; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r12 = _cfg_asr32(r1, 31u);
    r1 = (r1) & (r2);
    r2 = (r3) & (r12);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002176a8, 68)
extern "C" u32 camp_func_002176a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x16u, 0x2u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a0 < t2) ? ((a0 + (a0 << 0x3u))) : (t2);
    u32 t4 = (a0 < t2) ? ((t3 + (a0 << 0x4u))) : (t3);
    u32 t5 = (a0 < t2) ? ((t1 + (t4 << 0x2u))) : (t4);
    u32 t6 = (a0 < t2) ? ((t5 + 0x13u)) : (t5);
    u32 t7 = (a0 >= t2) ? (0x0u) : (t6);
    return t7;
}

// DECOMP_FUNC(0x0023d190, 68)
extern "C" u32 __h18_lift_0023d190(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023d190");
extern "C" u32 __h18_lift_0023d190(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xcu));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023d1b0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r5);
L_0023d1b0:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023d1c4; }
    r0 = __h18_call_002c0a6c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r5);
L_0023d1c4:;
    _cfg_wr32((r4 + 0x10u), r5);
    r4 = (r4 + 0x10u);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xcu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025cdf8, 68)
extern "C" u32 camp_func_0025cdf8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x16u, 0x2u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a0 < t2) ? ((a0 + (a0 << 0x3u))) : (t2);
    u32 t4 = (a0 < t2) ? ((t3 + (a0 << 0x4u))) : (t3);
    u32 t5 = (a0 < t2) ? ((t1 + (t4 << 0x2u))) : (t4);
    u32 t6 = (a0 < t2) ? ((t5 + 0x1u)) : (t5);
    u32 t7 = (a0 >= t2) ? (0x0u) : (t6);
    return t7;
}

// DECOMP_FUNC(0x002623ec, 68)
extern "C" u32 __h18_lift_002623ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002623ec");
extern "C" u32 __h18_lift_002623ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x0u;
    _cfg_wr32(r3, r0);
    r6 = r1;
    r4 = r3;
    r0 = r2;
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_0026242c; }
    r3 = 0x1u;
    r1 = r6;
    r0 = r5;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_00259018(r0, r1, r2, r3);
L_0026242c:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b4a0c, 68)
extern "C" u32 __h18_lift_002b4a0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4a0c");
extern "C" u32 __h18_lift_002b4a0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[4112];
    _cfg_zero_sp(sp_buf, 4112u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 4112));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0xf90u);
    r4 = r0;
    r5 = sp;
    r0 = r5;
    r0 = __h18_call_0013bef4(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr8((sp + 0xee4u), r0);
    r0 = __h18_call_001472a8(r0, r1, r2, r3);
    r0 = __h18_call_0013bff4(r0, r1, r2, r3);
    r0 = __h18_call_0013c024(r0, r1, r2, r3);
    r1 = r5;
    r0 = (sp) + (0xf80u);
    r0 = __h18_call_0013bf64(r0, r1, r2, r3);
    sp = (sp) + (0xf90u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c35d4, 68)
extern "C" u32 __h18_lift_002c35d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c35d4");
extern "C" u32 __h18_lift_002c35d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_get_tls();
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002c3604; }
    r0 = r4;
    r0 = __h18_call_0011bc4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_get_tls(); }
    if (!Z) { _cfg_wr32((r4 + 0x4u), r0); }
    if (Z) { goto L_002c3614; }
L_002c3604:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = 0x1u;
L_002c3614:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cddd8, 68)
extern "C" u32 engine_func_002cddd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = (t0 & 0xffu);
    u32 t3 = camp_func_002544e4(t1, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + (t2 << 0x2u))));
    if (t4 < t1) {
        u32 t5 = (t0 & 0xffu);
        u32 t6 = camp_func_002544e4(t4, 0u, 0u, 0u);
        *reinterpret_cast<u32*>((t6 + (t5 << 0x2u))) = static_cast<u32>(t1);
    }
    return 0x1u;
}

// DECOMP_FUNC(0x002cfce0, 68)
extern "C" u32 __h18_lift_002cfce0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002cfce0");
extern "C" u32 __h18_lift_002cfce0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    r4 = r0;
    if (N == V) { goto L_002cfd0c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x27cu));
    goto L_002cfd14;
L_002cfd0c:;
    r0 = (r0) - (0x6du);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
L_002cfd14:;
    r0 = _cfg_rd16((r0 + 0x46u));
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ef230, 68)
extern "C" u32 engine_func_002ef230(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x2u, 0u, 0u, 0u);
    u32 t3 = script_vm_func_00259544(t1, t2, 0u, 0u);
    u32 t4 = script_vm_func_0027db24(t0, 0u, 0u, 0u);
    u32 t5 = script_vm_func_002eb634(t4, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00221f28, 72)
extern "C" u32 engine_func_00221f28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = Npc2d_func_002523d0(t0, 0x0u, t1, 0u);
    u32 t3 = engine_func_00289628(t2, 0u, 0u, 0u);
    u32 t4 = engine_func_0028949c(t2, 0u, 0u, 0u);
    u32 t5 = battle_func_0028df54(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00245de4, 72)
extern "C" u32 __h18_lift_00245de4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00245de4");
extern "C" u32 __h18_lift_00245de4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b6e78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00245e24; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00245e20; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00245e24; }
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r0 = __h18_call_0022a0c4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00245e24; }
L_00245e20:;
    r4 = 0x1u;
L_00245e24:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028cd9c, 72)
extern "C" u32 __h18_lift_0028cd9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028cd9c");
extern "C" u32 __h18_lift_0028cd9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r2;
    r6 = r0;
    r0 = 0x0u;
    _cfg_wr32(r2, r0);
    _cfg_wr32(r3, r0);
    r4 = r3;
    r0 = r1;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_0028cde0; }
    r3 = r5;
    r2 = 0x1u;
    r0 = r6;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_00232cfc(r0, r1, r2, r3);
L_0028cde0:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002cdd90, 72)
extern "C" u32 __h18_lift_002cdd90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002cdd90");
extern "C" u32 __h18_lift_002cdd90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x1eu;
    r0 = __h18_call_002b49d8(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r3 = 0x6u;
    r2 = r4;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e1e60, 72)
extern "C" u32 __h18_lift_002e1e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e1e60");
extern "C" u32 __h18_lift_002e1e60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r4 = r2;
    r5 = r3;
    r0 = __h18_call_00257744(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e1ea0; }
    r0 = _cfg_rd16s((r0 + 0x22u));
    r0 = __h18_call_002ae54c(r0, r1, r2, r3);
    r2 = r0;
    r3 = r6;
    r1 = 0x13u;
    r0 = 0x2u;
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = __h18_call_002aec80(r0, r1, r2, r3);
L_002e1ea0:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e2808, 72)
extern "C" u32 engine_func_002e2808(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[8] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(sp_base) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((sp_base + 0x4u)) = static_cast<u32>(0x0u);
    u32 t2 = (t1 & 0xffu);
    u32 t3 = (t0 & 0xffu);
    u32 t4 = script_vm_func_0028550c(t3, t2, 0x0u, 0x0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f78a0, 72)
extern "C" u32 __h18_lift_002f78a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f78a0");
extern "C" u32 __h18_lift_002f78a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x9d0u);
    r3 = 0x1u;
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (((r4) & 0xFFu) >= 32u ? 0u : ((r3) << ((r4) & 31u)));
    r1 = (r1) & (r0);
    r0 = (r2) & (_cfg_asr32(r0, 31u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
