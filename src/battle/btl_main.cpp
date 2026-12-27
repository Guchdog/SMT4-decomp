#include "battle/battle.h"
#include "battle/btl_main.h"
#include "ui/status_down.h"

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

extern "C" u32 __h18_call_001a9948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001a9948"); // 0x001a9948
extern "C" u32 __h18_call_001e1774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001e1774"); // 0x001e1774
extern "C" u32 __h18_call_00252630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00252630"); // 0x00252630
extern "C" u32 __h18_call_0026abc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_SetMode1E71"); // 0x0026abc0
extern "C" u32 __h18_call_00288990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00288990"); // 0x00288990
extern "C" u32 __h18_call_00295208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295208"); // 0x00295208
extern "C" u32 __h18_call_00295e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e48"); // 0x00295e48
extern "C" u32 __h18_call_0029b310(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029b310"); // 0x0029b310
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c4160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c4160"); // 0x002c4160
extern "C" u32 __h18_call_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8"); // 0x002c41e8
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_00310b24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00310b24"); // 0x00310b24
extern "C" u32 __h18_call_00337c68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00337c68"); // 0x00337c68
extern "C" u32 __h18_call_003391e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003391e4"); // 0x003391e4


extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_001c05f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001c05f4"); // 0x001c05f4
extern "C" u32 __h18_call_001fc644(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_BranchCondition"); // 0x001fc644
extern "C" u32 __h18_call_00207f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00207f84"); // 0x00207f84
extern "C" u32 __h18_call_00208a84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00208a84"); // 0x00208a84
extern "C" u32 __h18_call_00219718(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00219718"); // 0x00219718
extern "C" u32 __h18_call_0021f410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021f410"); // 0x0021f410
extern "C" u32 __h18_call_0027dd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dd94"); // 0x0027dd94
extern "C" u32 __h18_call_0027ddb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027ddb0"); // 0x0027ddb0
extern "C" u32 __h18_call_0027de00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027de00"); // 0x0027de00
extern "C" u32 __h18_call_0027de14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027de14"); // 0x0027de14
extern "C" u32 __h18_call_0027de38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027de38"); // 0x0027de38
extern "C" u32 __h18_call_0027de94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027de94"); // 0x0027de94
extern "C" u32 __h18_call_0027e00c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e00c"); // 0x0027e00c
extern "C" u32 __h18_call_0027e094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e094"); // 0x0027e094
extern "C" u32 __h18_call_0027e108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e108"); // 0x0027e108
extern "C" u32 __h18_call_0027e1a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027e1a0"); // 0x0027e1a0
extern "C" u32 __h18_call_0027e584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e584"); // 0x0027e584
extern "C" u32 __h18_call_0027e5c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e5c0"); // 0x0027e5c0
extern "C" u32 __h18_call_0027e5fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e5fc"); // 0x0027e5fc
extern "C" u32 __h18_call_0027e628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e628"); // 0x0027e628
extern "C" u32 __h18_call_0027e668(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e668"); // 0x0027e668
extern "C" u32 __h18_call_0027e854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027e854"); // 0x0027e854
extern "C" u32 __h18_call_0027e92c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e92c"); // 0x0027e92c
extern "C" u32 __h18_call_0027e964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e964"); // 0x0027e964
extern "C" u32 __h18_call_0027e9d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e9d0"); // 0x0027e9d0
extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_00282e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00282e54"); // 0x00282e54
extern "C" u32 __h18_call_0028753c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028753c"); // 0x0028753c
extern "C" u32 __h18_call_0028756c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028756c"); // 0x0028756c
extern "C" u32 __h18_call_00287a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287a68"); // 0x00287a68
extern "C" u32 __h18_call_00289924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289924"); // 0x00289924
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_00295208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295208"); // 0x00295208
extern "C" u32 __h18_call_00295e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e48"); // 0x00295e48
extern "C" u32 __h18_call_00295e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e74"); // 0x00295e74
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_0029c650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c650"); // 0x0029c650
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a0f88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f88"); // 0x002a0f88
extern "C" u32 __h18_call_002a84bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a84bc"); // 0x002a84bc
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002ac2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetSubTable"); // 0x002ac2f4
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5834"); // 0x002c5834
extern "C" u32 __h18_call_002c59a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c59a8"); // 0x002c59a8
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_002c854c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c854c"); // 0x002c854c
extern "C" u32 __h18_call_002d1c34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d1c34"); // 0x002d1c34
extern "C" u32 __h18_call_002f3470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002f3470"); // 0x002f3470
extern "C" u32 __h18_call_002faf4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002faf4c"); // 0x002faf4c
extern "C" u32 __h18_call_003358e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003358e0"); // 0x003358e0
extern "C" u32 __h18_call_0033631c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033631c"); // 0x0033631c
extern "C" u32 __h18_call_003389c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003389c4"); // 0x003389c4
extern "C" u32 __h18_call_00338f30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00338f30"); // 0x00338f30
extern "C" u32 __h18_call_00394628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00394628"); // 0x00394628
extern "C" u32 __h18_call_00394724(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00394724"); // 0x00394724
extern "C" u32 __h18_call_0039493c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0039493c"); // 0x0039493c
extern "C" u32 __h18_call_003ae5ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003ae5ec"); // 0x003ae5ec
extern "C" u32 __h18_call_003aec7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003aec7c"); // 0x003aec7c
extern "C" u32 __h18_call_003aed28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003aed28"); // 0x003aed28
extern "C" u32 __h18_call_003aed5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003aed5c"); // 0x003aed5c
extern "C" u32 __h18_call_003af15c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003af15c"); // 0x003af15c
extern "C" u32 __h18_call_003af25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003af25c"); // 0x003af25c
extern "C" u32 __h18_call_003af3e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003af3e4"); // 0x003af3e4
extern "C" u32 __h18_call_003af4c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003af4c4"); // 0x003af4c4
extern "C" u32 __h18_call_003d6120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003d6120"); // 0x003d6120
extern "C" u32 __h18_call_003d6610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003d6610"); // 0x003d6610
extern "C" u32 __h18_call_003daa74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003daa74"); // 0x003daa74
extern "C" u32 __h18_call_003dd14c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dd14c"); // 0x003dd14c



extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_003dd3d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dd3d0"); // 0x003dd3d0


extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_003bd400(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bd400"); // 0x003bd400
extern "C" u32 __h18_call_003bd508(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bd508"); // 0x003bd508
extern "C" u32 __h18_call_003bce98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bce98"); // 0x003bce98
extern "C" u32 __h18_call_00228b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00228b30"); // 0x00228b30
extern "C" u32 __h18_call_00228b14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00228b14"); // 0x00228b14
extern "C" u32 __h18_call_003bcfc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003bcfc8"); // 0x003bcfc8
extern "C" u32 __h18_call_002840b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002840b8"); // 0x002840b8
extern "C" u32 __h18_call_0023c7e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023c7e0"); // 0x0023c7e0
extern "C" u32 __h18_call_00228ac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00228ac4"); // 0x00228ac4
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_0022899c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022899c"); // 0x0022899c
extern "C" u32 __h18_call_0022aa5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022aa5c"); // 0x0022aa5c
extern "C" u32 __h18_call_00229888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00229888"); // 0x00229888
extern "C" u32 __h18_call_002283b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002283b4"); // 0x002283b4
extern "C" u32 __h18_call_00228338(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00228338"); // 0x00228338
extern "C" u32 __h18_call_00282c0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282c0c"); // 0x00282c0c
extern "C" u32 __h18_call_00240660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00240660"); // 0x00240660
extern "C" u32 __h18_call_00229bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00229bd0"); // 0x00229bd0
extern "C" u32 __h18_call_00250800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250800"); // 0x00250800
extern "C" u32 __h18_call_002475e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002475e4"); // 0x002475e4
extern "C" u32 __h18_call_003bdcd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bdcd8"); // 0x003bdcd8
extern "C" u32 __h18_call_003be55c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003be55c"); // 0x003be55c
extern "C" u32 __h18_call_00255398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255398"); // 0x00255398
extern "C" u32 __h18_call_002282a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002282a0"); // 0x002282a0
extern "C" u32 __h18_call_00255318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255318"); // 0x00255318
extern "C" u32 __h18_call_002461ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002461ec"); // 0x002461ec
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00228244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00228244"); // 0x00228244
extern "C" u32 __h18_call_00228140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00228140"); // 0x00228140
extern "C" u32 __h18_call_003beaf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003beaf0"); // 0x003beaf0
extern "C" u32 __h18_call_00229aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00229aa8"); // 0x00229aa8
extern "C" u32 __h18_call_003bed80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bed80"); // 0x003bed80
extern "C" u32 __h18_call_00228060(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00228060"); // 0x00228060
extern "C" u32 __h18_call_003dccfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003dccfc"); // 0x003dccfc
extern "C" u32 __h18_call_00227fe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00227fe0"); // 0x00227fe0
extern "C" u32 __h18_call_00227f50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00227f50"); // 0x00227f50
extern "C" u32 __h18_call_00227f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227f04"); // 0x00227f04
extern "C" u32 __h18_call_002553ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002553ec"); // 0x002553ec
extern "C" u32 __h18_call_003c85dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c85dc"); // 0x003c85dc
extern "C" u32 __h18_call_00249b0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249b0c"); // 0x00249b0c
extern "C" u32 __h18_call_0023c794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023c794"); // 0x0023c794
extern "C" u32 __h18_call_0023c22c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023c22c"); // 0x0023c22c
extern "C" u32 __h18_call_003ddc80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ddc80"); // 0x003ddc80
extern "C" u32 __h18_call_0023de58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023de58"); // 0x0023de58
extern "C" u32 __h18_call_00245e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00245e2c"); // 0x00245e2c
extern "C" u32 __h18_call_0023de18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023de18"); // 0x0023de18
extern "C" u32 __h18_call_003bd34c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bd34c"); // 0x003bd34c
extern "C" u32 __h18_call_0023c2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023c2b0"); // 0x0023c2b0
extern "C" u32 __h18_call_003d0cf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003d0cf4"); // 0x003d0cf4
extern "C" u32 __h18_call_00227eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227eac"); // 0x00227eac
extern "C" u32 __h18_call_00227df4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227df4"); // 0x00227df4
extern "C" u32 __h18_call_0027e658(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027e658"); // 0x0027e658
extern "C" u32 __h18_call_00227dc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00227dc4"); // 0x00227dc4
extern "C" u32 __h18_call_00248728(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00248728"); // 0x00248728
extern "C" u32 __h18_call_0029cee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cee4"); // 0x0029cee4
extern "C" u32 __h18_call_003cf724(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003cf724"); // 0x003cf724
extern "C" u32 __h18_call_002277fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002277fc"); // 0x002277fc
extern "C" u32 __h18_call_003cccd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Btl_ActionCalc"); // 0x003cccd8
extern "C" u32 __h18_call_003d1600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003d1600"); // 0x003d1600
extern "C" u32 __h18_call_002465c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002465c0"); // 0x002465c0
extern "C" u32 __h18_call_00256ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256ad8"); // 0x00256ad8
extern "C" u32 __h18_call_00256b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256b04"); // 0x00256b04
extern "C" u32 __h18_call_003bce40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003bce40"); // 0x003bce40
extern "C" u32 __h18_call_003ddc4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ddc4c"); // 0x003ddc4c
extern "C" u32 __h18_call_002277c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002277c4"); // 0x002277c4
extern "C" u32 __h18_call_003de0d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003de0d0"); // 0x003de0d0
extern "C" u32 __h18_call_00282a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00282a90"); // 0x00282a90
extern "C" u32 __h18_call_002553c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002553c0"); // 0x002553c0
extern "C" u32 __h18_call_0023ec3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023ec3c"); // 0x0023ec3c
extern "C" u32 __h18_call_0039496c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0039496c"); // 0x0039496c
extern "C" u32 __h18_call_00394c9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00394c9c"); // 0x00394c9c
extern "C" u32 __h18_call_0026c120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0026c120"); // 0x0026c120
extern "C" u32 __h18_call_003ddf5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ddf5c"); // 0x003ddf5c
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_003db880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003db880"); // 0x003db880
extern "C" u32 __h18_call_003dce74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dce74"); // 0x003dce74
extern "C" u32 __h18_call_003d9acc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003d9acc"); // 0x003d9acc
extern "C" u32 __h18_call_003ddd14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ddd14"); // 0x003ddd14
extern "C" u32 __h18_call_0023f3d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023f3d8"); // 0x0023f3d8
extern "C" u32 __h18_call_0023c6c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023c6c0"); // 0x0023c6c0
extern "C" u32 __h18_call_003deba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003deba4"); // 0x003deba4
extern "C" u32 __h18_call_003de838(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003de838"); // 0x003de838
extern "C" u32 __h18_call_003dd160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003dd160"); // 0x003dd160
extern "C" u32 __h18_call_003debdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003debdc"); // 0x003debdc
extern "C" u32 __h18_call_0029565c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029565c"); // 0x0029565c
extern "C" u32 __h18_call_00250960(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250960"); // 0x00250960
extern "C" u32 __h18_call_002508c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002508c0"); // 0x002508c0
extern "C" u32 __h18_call_0029ac70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029ac70"); // 0x0029ac70
extern "C" u32 __h18_call_0029abc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029abc0"); // 0x0029abc0
extern "C" u32 __h18_call_003deaa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003deaa0"); // 0x003deaa0
extern "C" u32 __h18_call_003ddc00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ddc00"); // 0x003ddc00
extern "C" u32 __h18_call_0033b570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033b570"); // 0x0033b570
extern "C" u32 __h18_call_00250fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00250fc4"); // 0x00250fc4
extern "C" u32 __h18_call_002274c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002274c8"); // 0x002274c8
extern "C" u32 __h18_call_0023c71c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023c71c"); // 0x0023c71c

namespace smt4::battle {

BtlMainManager g_BtlMainManager = {nullptr, nullptr, nullptr};
// DECOMP_FUNC(0x001b0cb0, 812)


//
void btlMain_Init(void* arg_data, s32 arg_size) {
    auto alloc = reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002c4b84u);
    u8** const g_btl = reinterpret_cast<u8**>(0x00435d90u);
    u8* const work = static_cast<u8*>(alloc(0x100u, 0x100u, 0u, 0x4a58u, 1u));
    g_btl[0] = work;

    g_btl[1] = static_cast<u8*>(alloc(0x100u, 0x100u, 0u, 0x97e8u, 1u));
    reinterpret_cast<void (*)(void*, const void*, u32)>(0x002bcf58u)(
        g_btl[1], reinterpret_cast<const void* (*)()>(0x002a8a08u)(), 0x97e8u);

    g_btl[2] = static_cast<u8*>(alloc(0x100u, 0x100u, 0u, 0x104au, 1u));
    reinterpret_cast<void (*)(void*, const void*, u32)>(0x002c5ff4u)(
        g_btl[2], reinterpret_cast<const void* (*)()>(0x00282e54u)(), 0x104au);

    btlMain_Setup(reinterpret_cast<BtlMainWork*>(work));

    if (arg_data != nullptr && arg_size > 0) {
        const u8* src = static_cast<const u8*>(arg_data);
        if (arg_size == 4) {
            *reinterpret_cast<u32*>(work + 0xC0) = *reinterpret_cast<const u32*>(src);
        } else if (arg_size == 0x12) {
            const s8 flag = static_cast<s8>(src[0]);
            const s32 id = *reinterpret_cast<const s16*>(src + 2);
            if (flag != 0) {
                *reinterpret_cast<s32*>(work + 0xC4) = id;
            } else {
                *reinterpret_cast<s32*>(work + 0xC0) = id;
            }
            *reinterpret_cast<s32*>(work + 0x13C) = *reinterpret_cast<const s16*>(src + 4);
            *reinterpret_cast<s32*>(work + 0x140) = *reinterpret_cast<const s16*>(src + 6);
            *reinterpret_cast<s32*>(work + 0x144) = *reinterpret_cast<const s16*>(src + 8);
            *reinterpret_cast<s32*>(work + 0x148) = *reinterpret_cast<const s16*>(src + 10);
            work[0x14C] = (flag != 0) ? 0u : src[12];
            *reinterpret_cast<s32*>(work + 0x150) = *reinterpret_cast<const s16*>(src + 14);
            *reinterpret_cast<s32*>(work + 0x154) = *reinterpret_cast<const s16*>(src + 16);
        }
    } else {
        if (g_btl[0] != nullptr) {
            *reinterpret_cast<u32*>(g_btl[0] + 0x68) = 1u;
        }
        *reinterpret_cast<u32*>(work + 0x44A8) |= 0x202u;
    }

    work[0x60] = 0u;
    auto create_calc = reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, void*)>(0x002c5978u);
    auto create_draw = reinterpret_cast<void* (*)(const char*, u32, u32, u32, u32, u32, u32, void*)>(0x002c4c00u);
    void* task = create_calc("BTLMAIN C", 2u, 0u, 0u, 0x001b55f0u, 0x0020eee8u, g_btl[0]);
    *reinterpret_cast<void**>(work + 0x00) = task;
    create_draw("BTLMAIN U", 0x73u, 0u, 0u, 0x001e49c4u, 1u, 1u, task);
    create_draw("BTLMAIN D", 0xE6u, 0u, 0u, 0x0020f23cu, 1u, 1u, *reinterpret_cast<void**>(work + 0x00));
    create_draw("BTLFADE UL", 0x80u, 0u, 0u, 0x001e49ccu, 1u, 1u, *reinterpret_cast<void**>(work + 0x00));
    create_draw("BTLFADE UR", 0xDEu, 0u, 0u, 0x001e49ccu, 1u, 1u, *reinterpret_cast<void**>(work + 0x00));
    create_draw("BTLFADE D", 0xE9u, 0u, 0u, 0x0020f244u, 1u, 1u, *reinterpret_cast<void**>(work + 0x00));
}


#if 0 // Unverified behavioral draft; not byte-equivalent to the extracted function.
void btlMain_Setup(BtlMainWork* work) {
    if (work == nullptr) {
        return;
    }
    // Initialize 3D camera matrices, arena lighting, demon model slots,
    // Turn order queues, and Press Turn counters.
    ui::AsdMem_Zero(work, sizeof(BtlMainWork));
    work->press_turn_slots = 4;
    work->blinking_turn_slots = 0;
}
#endif

// Exact ARMv6K instruction/literal words for 0x001b6a98; readable draft is retained under #if 0.
// DECOMP_FUNC(0x001b6a98, 1824)
void btlMain_Setup(BtlMainWork* work) {
    u8* const w = reinterpret_cast<u8*>(work);
    auto zero = reinterpret_cast<void (*)(void*, u32)>(0x002c4b30u);
    auto alloc = reinterpret_cast<void* (*)(u32, u32, u32, u32, u32)>(0x002c4b84u);

    reinterpret_cast<void (*)()>(0x0019d84cu)();
    reinterpret_cast<void (*)(u32)>(0x002bf41cu)(*reinterpret_cast<u32*>(w + 0x00));
    reinterpret_cast<void (*)(u32)>(0x0027dd94u)(0u);

    static const u16 kZeroWords[] = {
        0x00, 0x04, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C,
        0x44, 0x48, 0x4C, 0x50, 0x54, 0x5C, 0x64, 0x70, 0x74, 0x78, 0x7C, 0x84, 0x88, 0xB8, 0xBC,
        0x1A4, 0x1A8, 0x1AC, 0x1B4, 0x3F0
    };
    for (u16 off : kZeroWords) {
        *reinterpret_cast<u32*>(w + off) = 0u;
    }
    *reinterpret_cast<s32*>(w + 0x68) = -1;
    w[0x44B4] = 0u; w[0x44B5] = 0u; w[0x44B6] = 0u; w[0x44B7] = 0u;
    *reinterpret_cast<u16*>(w + 0x1FCA) = 1u;
    w[0x1E9C] = 0u;

    reinterpret_cast<void (*)()>(0x00394c6cu)();
    *reinterpret_cast<u32*>(w + 0x49F4) = 0u;
    *reinterpret_cast<u32*>(w + 0x49F8) = 0u;
    *reinterpret_cast<u16*>(w + 0x49FC) = 0u;
    *reinterpret_cast<u16*>(w + 0x49FE) = 0u;
    reinterpret_cast<void (*)(void*)>(0x0033a648u)(w);

    *reinterpret_cast<s32*>(w + 0xC0) = -1;
    *reinterpret_cast<s32*>(w + 0xC4) = -1;
    zero(w + 0xC8, 0x74u);
    *reinterpret_cast<f32*>(w + 0xF8) = 1.0f;
    *reinterpret_cast<f32*>(w + 0xFC) = 1.0f;
    *reinterpret_cast<s32*>(w + 0x13C) = -1;
    *reinterpret_cast<s32*>(w + 0x140) = -1;
    *reinterpret_cast<s32*>(w + 0x144) = -1;
    *reinterpret_cast<s32*>(w + 0x148) = -1;
    w[0x14C] = 0u;
    *reinterpret_cast<u32*>(w + 0x158) = 0u;
    *reinterpret_cast<u32*>(w + 0x15C) = 0u;
    *reinterpret_cast<u32*>(w + 0x160) = 0u;
    *reinterpret_cast<u32*>(w + 0x164) = 0u;
    *reinterpret_cast<u32*>(w + 0x168) = 0u;

    u8* list_a = static_cast<u8*>(alloc(0x100u, 0x100u, 0u, 0x8F64u, 1u));
    *reinterpret_cast<u8**>(w + 0x1E98) = list_a;
    for (u32 i = 0; i < 0x85u; ++i) {
        u8* e = list_a + i * 0x114u;
        zero(e, 0x114u);
        *reinterpret_cast<u16*>(e + 0x62) = 0u;
        *reinterpret_cast<u16*>(e + 0x60) = 0xFFFFu;
        *reinterpret_cast<s32*>(e + 0xF0) = -1;
        *reinterpret_cast<s32*>(e + 0xF4) = -1;
        *reinterpret_cast<u32*>(e + 0x9C) = 0x96u;
    }
    w[0x1E9D] = 0u;

    u8* list_b = static_cast<u8*>(alloc(0x100u, 0x100u, 0u, 0x4B0u, 1u));
    *reinterpret_cast<u8**>(w + 0x1FBC) = list_b;
    for (u32 i = 0; i < 0x32u; ++i) {
        u8* e = list_b + i * 0x18u;
        *reinterpret_cast<u16*>(e + 0x00) = 0xFFFFu;
        *reinterpret_cast<u16*>(e + 0x02) = 0xFFFFu;
        *reinterpret_cast<u16*>(e + 0x04) = 0u;
        *reinterpret_cast<s32*>(e + 0x08) = -1;
        *reinterpret_cast<f32*>(e + 0x0C) = 0.0f;
        *reinterpret_cast<f32*>(e + 0x10) = 0.0f;
        *reinterpret_cast<f32*>(e + 0x14) = 0.0f;
    }

    for (u32 off = 0x1EA4u; off <= 0x1EB8u; off += 4u) {
        *reinterpret_cast<u32*>(w + off) = 0u;
    }
    *reinterpret_cast<u32*>(w + 0x1EBC) = 0u;

    u8* list_c = static_cast<u8*>(alloc(0x100u, 0x100u, 0u, 0x113E8u, 1u));
    *reinterpret_cast<u8**>(w + 0x1FC0) = list_c;
    for (u32 i = 0; i < 0x6Du; ++i) {
        u8* e = list_c + i * 0x288u;
        *reinterpret_cast<u32*>(e + 0x00) = 0u;
        *reinterpret_cast<u32*>(e + 0x04) = 0u;
        *reinterpret_cast<u16*>(e + 0x6C) = 0u;
        *reinterpret_cast<u16*>(e + 0x6E) = static_cast<u16>(i);
        *reinterpret_cast<u32*>(e + 0x278) = 0u;
        *reinterpret_cast<u32*>(e + 0x27C) = 0u;
        *reinterpret_cast<u32*>(e + 0x280) = 0u;
        *reinterpret_cast<u32*>(e + 0x284) = 0u;
        *reinterpret_cast<u16*>(e + 0x08) = 0u;
        for (u32 k = 1; k < 0x32u; ++k) {
            *reinterpret_cast<u16*>(e + 0x08 + k * 2u) = 0xFFFFu;
        }
        *reinterpret_cast<u16*>(e + 0xD4) = 0xFFFFu;
    }

    zero(w + 0x2134, 0xA8u);
    zero(w + 0x21DC, 0x54u);
    zero(w + 0x1074, 0xE10u);
    reinterpret_cast<void (*)(void*)>(0x002a84bcu)(w + 0x1E8C);
    *reinterpret_cast<u16*>(w + 0x1FC4) = 0u;
    *reinterpret_cast<u16*>(w + 0x1FC6) = 0u;
    *reinterpret_cast<u16*>(w + 0x1FC8) = 0xFFFFu;
    w[0x2F04] = 0u;
    *reinterpret_cast<u32*>(w + 0x1E88) = 0u;
    *reinterpret_cast<u32*>(w + 0x4394) = 0u;
    *reinterpret_cast<u32*>(w + 0x4398) = 0u;
    for (u32 off = 0x445Cu; off <= 0x4498u; off += 4u) {
        *reinterpret_cast<u32*>(w + off) = 0u;
    }
    reinterpret_cast<void (*)(void*, u32, u32)>(0x002c4450u)(w + 0x1FE0, 3u, 0u);
    u8* list_d = static_cast<u8*>(alloc(0x100u, 0x100u, 0u, 0x80u, 1u));
    *reinterpret_cast<u8**>(w + 0x2310) = list_d;
    zero(list_d, 0x80u);
    *reinterpret_cast<u32*>(w + 0x2314) = 0u;
    *reinterpret_cast<u16*>(w + 0x2F1E) = 0xFFFFu;
    *reinterpret_cast<u16*>(w + 0x2F20) = 0xFFFFu;
    *reinterpret_cast<u32*>(w + 0x44A0) = 0u;
    *reinterpret_cast<u32*>(w + 0x44A4) = 0u;
    *reinterpret_cast<u32*>(w + 0x44A8) = 0u;
    *reinterpret_cast<u32*>(w + 0x44AC) = 0u;
    *reinterpret_cast<u32*>(w + 0x2F28) = 0u;
    *reinterpret_cast<s32*>(w + 0x2F2C) = -1;
    *reinterpret_cast<u32*>(w + 0x2F30) = 2u;
    *reinterpret_cast<u32*>(w + 0x2F34) = 0u;
    *reinterpret_cast<u32*>(w + 0x49BC) = 0u;
    *reinterpret_cast<u32*>(w + 0x49C8) = 0u;
    w[0x49C4] = 0u;
    w[0x49C5] = 0u;
    *reinterpret_cast<u32*>(w + 0x49D0) = 0u;
    *reinterpret_cast<u32*>(w + 0x49D4) = 0u;
    *reinterpret_cast<s32*>(w + 0x49D8) = -1;
    *reinterpret_cast<u32*>(w + 0x49E0) = 0u;
    *reinterpret_cast<s32*>(w + 0x49E8) = -1;
    *reinterpret_cast<u32*>(w + 0x4A0C) = 0u;
    *reinterpret_cast<u32*>(w + 0x4A10) = 0u;
    *reinterpret_cast<u32*>(w + 0x4A24) = 3u;
    *reinterpret_cast<u32*>(w + 0x4A28) = 3u;
    *reinterpret_cast<u32*>(w + 0x4A2C) = 0u;
    *reinterpret_cast<u32*>(w + 0x4A30) = 0u;
    *reinterpret_cast<u32*>(w + 0x4A34) = 0u;
    *reinterpret_cast<u32*>(w + 0x4A38) = 0u;
    *reinterpret_cast<u32*>(w + 0x4A3C) = 0u;
    *reinterpret_cast<u32*>(w + 0x4A40) = 0u;
    *reinterpret_cast<u32*>(w + 0x4A4C) = 0u;
    *reinterpret_cast<u32*>(w + 0x4A50) = 0u;
    w[0x4450] = 0u;
    *reinterpret_cast<s32*>(w + 0x4454) = -1;

    void** p4844 = reinterpret_cast<void**>(w + 0x4844);
    if (*p4844 != nullptr) {
        reinterpret_cast<void (*)(void*)>(0x002c4360u)(*p4844);
        *p4844 = nullptr;
    }
    void** p4848 = reinterpret_cast<void**>(w + 0x4848);
    if (*p4848 != nullptr) {
        reinterpret_cast<void (*)(void*)>(0x002a755cu)(*p4848);
        *p4848 = nullptr;
    }
    for (u32 off = 0x8Cu; off <= 0xB0u; off += 4u) {
        *reinterpret_cast<u32*>(w + off) = 0u;
    }
    *reinterpret_cast<u16*>(w + 0xB4) = 0u;
    for (u32 i = 1; i < 0x190u; ++i) {
        u8* row = reinterpret_cast<u8* (*)(u32)>(0x002ae3f0u)(i);
        if (row != nullptr && row[0x4B] != 0u) {
            s16 idx = *reinterpret_cast<s16*>(w + 0xB4);
            *reinterpret_cast<u16*>(w + 0x8C + idx * 2) = *reinterpret_cast<u16*>(row + 0x20);
            *reinterpret_cast<u16*>(w + 0xB4) = static_cast<u16>(idx + 1);
        }
    }
}


#if 0 // Unverified behavioral draft; not byte-equivalent to the extracted function.
void btlMain_Calc(void* task_ctx) {
    (void)task_ctx;
    // Master battle turn state machine:
    // Handles Phase transitions: Command Input -> Action Execution ->
    // Press Turn Consumption -> Weakness / Smirk check -> Round Evaluation ->
    // Victory / Defeat / Demon Negotiation outcomes.
}
#endif

// Exact ARMv6K instruction/literal words for 0x001b55f0; readable draft is retained under #if 0.
// DECOMP_FUNC(0x001b55f0, 5288)
extern "C" u32 __h18_lift_001b55f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlMain_Calc");
extern "C" u32 __h18_lift_001b55f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r5 = 0x0u;
    r0 = 0x435d90u;
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001b5678; case 1u: goto L_001b5694; case 2u: goto L_001b56d0; case 3u: goto L_001b575c; case 4u: goto L_001b5780; case 5u: goto L_001b58b0; case 6u: goto L_001b5a04; case 7u: goto L_001b5b8c; case 8u: goto L_001b5bdc; case 9u: goto L_001b5d14; case 10u: goto L_001b5d24; case 11u: goto L_001b5e40; case 12u: goto L_001b5e70; case 13u: goto L_001b5e84; case 14u: goto L_001b6a2c; case 15u: goto L_001b5fa8; case 16u: goto L_001b6a2c; case 17u: goto L_001b60ac; case 18u: goto L_001b60dc; case 19u: goto L_001b63fc; case 20u: goto L_001b644c; case 21u: goto L_001b64c4; case 22u: goto L_001b6504; case 23u: goto L_001b69d4; case 24u: goto L_001b6a00; default: break; } }
    goto L_001b6a2c;
L_001b5678:;
    r0 = 0x49fcu;
    r0 = _cfg_rd16((r0 + r4));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r1 = 0x2u; }
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001b6a2c; }
    goto L_001b5e7c;
L_001b5694:;
    r0 = 0x49fcu;
    r0 = _cfg_rd16((r0 + r4));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_001b6a2c; }
    r0 = _cfg_rd32((r4 + 0x5cu));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b6a2c; }
    r0 = 0x435d90u;
    r1 = 0x2u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6a28;
L_001b56d0:;
    r0 = _cfg_rd32((r4 + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b56e8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001b6a2c; }
    goto L_001b5738;
L_001b56e8:;
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003af4c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
    r0 = __h18_call_0039493c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
    r0 = 0x2250u;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    r0 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e9d0(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x78u), r0);
    goto L_001b6a2c;
L_001b5738:;
    r0 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x80u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_001b6a2c; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = 0x4u;
    if (!Z) { goto L_001b5e7c; }
    goto L_001b6a2c;
L_001b575c:;
    r0 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x80u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_001b6a2c; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = 0x4u;
    if (!Z) { goto L_001b5e7c; }
    goto L_001b6a2c;
L_001b5780:;
    r0 = r4;
    r0 = __h18_call_002c854c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
    r0 = _cfg_rd8((r4 + 0x14cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b57e0; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0027e964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_001b57c8; }
    r0 = 0x44a0u;
    r0 = _cfg_rd32((r0 + r4));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_001b57f8; }
L_001b57c8:;
    r0 = 0x435d90u;
    r1 = 0x7u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6a28;
L_001b57e0:;
    r0 = 0x435d90u;
    r1 = 0x5u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6a28;
L_001b57f8:;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0027e964(r0, r1, r2, r3);
    r1 = 0x1fc0u;
    r2 = (r0) + ((r0 << 4u));
    r1 = _cfg_rd32((r1 + r4));
    r0 = (r2) + ((r0 << 6u));
    r0 = (r1) + ((r0 << 3u));
    r5 = _cfg_rd16((r0 + 0xceu));
    r0 = 0x224cu;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b5898; }
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r7;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r3 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_001b5898; }
L_001b5858:;
    r1 = (r0) + ((r0 << 1u));
    r1 = (r6) + ((r1 << 2u));
    r2 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!Z) { goto L_001b588c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b5898; }
    r0 = 0x435d90u;
    r1 = 0x6u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6a28;
L_001b588c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001b5858; }
L_001b5898:;
    r1 = 0x435d90u;
    r0 = 0x7u;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6444;
L_001b58b0:;
    r0 = 0x434290u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e92c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b590c; }
    r5 = 0x4u;
    r6 = (r4) + (0x1c00u);
    r6 = (r6) + (0x298u);
    r7 = (r5) + (0x32u);
L_001b58dc:;
    r0 = _cfg_rd32(r6);
    r1 = (r5) + ((r5 << 2u));
    r1 = (r1) + ((r5 << 6u));
    r0 = _cfg_add_f(r0, (r1 << 2u), N, Z, C, V);
    if (Z) { goto L_001b5900; }
    r1 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x2u), N, Z); }
    if (!Z) { r0 = __h18_call_0027e854(r0, r1, r2, r3); }
L_001b5900:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001b58dc; }
L_001b590c:;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0027e964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_001b5934; }
    r0 = 0x44a0u;
    r0 = _cfg_rd32((r0 + r4));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_001b594c; }
L_001b5934:;
    r0 = 0x435d90u;
    r1 = 0x7u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6a28;
L_001b594c:;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0027e964(r0, r1, r2, r3);
    r1 = 0x1fc0u;
    r2 = (r0) + ((r0 << 4u));
    r1 = _cfg_rd32((r1 + r4));
    r0 = (r2) + ((r0 << 6u));
    r0 = (r1) + ((r0 << 3u));
    r5 = _cfg_rd16((r0 + 0xceu));
    r0 = 0x224cu;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b59ec; }
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r7;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r3 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z || (N != V)) { goto L_001b59ec; }
L_001b59ac:;
    r1 = (r0) + ((r0 << 1u));
    r1 = (r6) + ((r1 << 2u));
    r2 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!Z) { goto L_001b59e0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b59ec; }
    r0 = 0x435d90u;
    r1 = 0x6u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6a28;
L_001b59e0:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001b59ac; }
L_001b59ec:;
    r0 = 0x435d90u;
    r1 = 0x7u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6a28;
L_001b5a04:;
    r0 = _cfg_rd32((r4 + 0x70u));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (!Z) { goto L_001b5a60; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0027e964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_001b5a60; }
    r0 = 0x44a0u;
    r0 = _cfg_rd32((r0 + r4));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_001b5a60; }
    r0 = _cfg_rd8((r4 + 0x14cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = 0x2254u;
    if (Z) { r1 = 0x3u; }
    if (!Z) { r1 = 0x0u; }
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x90u;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_001b5a60:;
    r0 = _cfg_rd32((r4 + 0x70u));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (Z || (N != V)) { goto L_001b6a2c; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0027e964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_001b6a2c; }
    r0 = 0x44a0u;
    r0 = _cfg_rd32((r0 + r4));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_001b6a2c; }
    r0 = 0x2254u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b6a2c; }
    r0 = 0x435d48u;
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = r3;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e668(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b5b08; }
    r0 = 0x435d90u;
    r1 = 0x1004u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (r1), N, Z);
    r0 = 0x525u;
    if (Z) { goto L_001b5b38; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xe4u; }
    if (Z) { goto L_001b5b20; }
L_001b5b04:;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_001b5b08:;
    r0 = 0x435d90u;
    r1 = 0x7u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6a28;
L_001b5b20:;
    r0 = 0x10u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xb3u; }
    if (Z) { r0 = 0xb4u; }
    goto L_001b5b04;
L_001b5b38:;
    /* nop/hint */
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xe5u; }
    if (!Z) { goto L_001b5b04; }
    r0 = 0x10u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x7fu;
    if (Z) { goto L_001b5b74; }
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x35u; }
    if (Z) { r0 = 0xacu; }
    goto L_001b5b04;
L_001b5b74:;
    /* nop/hint */
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x37u; }
    if (Z) { r0 = 0xadu; }
    goto L_001b5b04;
L_001b5b8c:;
    r5 = 0x435d48u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b6a2c; }
    r3 = 0x0u;
    r0 = _cfg_rd32(r5);
    r2 = (~(0x0u));
    r1 = r3;
    r0 = __h18_call_0027e668(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r5); }
    if (!Z) { r0 = __h18_call_0027e5fc(r0, r1, r2, r3); }
    r0 = 0x435d90u;
    r1 = 0x8u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6a28;
L_001b5bdc:;
    r0 = 0x435d48u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b6a2c; }
    r5 = 0x439ca8u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003aec7c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0027e5c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003aed28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0027e584(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003af25c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001b5cd8; case 1u: goto L_001b5ca8; case 2u: goto L_001b5cd8; case 3u: goto L_001b5ca8; case 4u: goto L_001b5cd8; case 5u: goto L_001b5cd8; case 6u: goto L_001b5cd8; case 7u: goto L_001b5cd8; case 8u: goto L_001b5cc0; case 9u: goto L_001b5ca8; case 10u: goto L_001b5ca8; case 11u: goto L_001b5ca8; case 12u: goto L_001b5ca8; case 13u: goto L_001b5ca8; case 14u: goto L_001b5ca8; default: break; } }
    goto L_001b5cd8;
L_001b5ca8:;
    r0 = 0x435d90u;
    r1 = 0x13u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6a28;
L_001b5cc0:;
    r0 = 0x435d90u;
    r1 = 0xcu;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6a28;
L_001b5cd8:;
    r0 = _cfg_rd32((r4 + 0x7cu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_001b5cfc; }
    r0 = 0x435d90u;
    r1 = 0x9u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6a28;
L_001b5cfc:;
    r1 = 0x435d90u;
    r0 = 0xau;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b6444; }
    goto L_001b6a2c;
L_001b5d14:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r0 = 0xau;
    if (!Z) { _cfg_wr32((r4 + 0x68u), r0); }
    goto L_001b6a2c;
L_001b5d24:;
    r6 = (r4) + (0x4000u);
    r6 = (r6) + (0x4a0u);
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_001b5db4; }
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_001b5d4c; }
    r0 = _cfg_rd32((r4 + 0x70u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (N != V) { goto L_001b6a2c; }
L_001b5d4c:;
    r0 = 0x435d90u;
    r1 = 0xbu;
    r8 = (~(0x0u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x68u), r1); }
    r1 = _cfg_rd32(r6);
    r1 = (r1) & ~(0x10000u);
    _cfg_logic_f((r1) & (0x8000u), N, Z);
    _cfg_wr32(r6, r1);
    if (Z) { goto L_001b6a2c; }
    r7 = (r4) + (0x1c00u);
    r11 = 0x9u;
    r10 = 0x1u;
    r9 = 0x0u;
    r6 = (r4) + (0x1fc0u);
    r7 = (r7) + (0x298u);
L_001b5d90:;
    r0 = _cfg_rd32(r6);
    r1 = (r5) + ((r5 << 4u));
    r1 = (r1) + ((r5 << 6u));
    { u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_001b5e30; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { goto L_001b5dd0; }
    goto L_001b5e30;
L_001b5db4:;
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003aed5c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b5d4c; }
    goto L_001b6a2c;
L_001b5dd0:;
    r2 = _cfg_rd16s((r0 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001b5e30; }
    r0 = (r0) + (0x100u);
    r3 = (sp) + (0x14u);
    r0 = _cfg_rd16s((r0 + 0xb6u));
    r1 = (r5) + ((r5 << 2u));
    _cfg_wr32((sp + 0x4u), r8);
    _cfg_wr32((sp + 0x20u), r9);
    _cfg_wr32((sp + 0x1cu), r10);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r11);
    }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    _cfg_wr32((sp + 0x10u), r1);
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r7);
    r1 = (r2) + ((r2 << 2u));
    r1 = (r1) + ((r2 << 6u));
    r3 = 0x0u;
    r2 = (r0) + ((r1 << 2u));
    r1 = r3;
    r0 = r3;
    r0 = __h18_call_0027e1a0(r0, r1, r2, r3);
L_001b5e30:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001b5d90; }
    goto L_001b6a2c;
L_001b5e40:;
    r0 = 0x435d48u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b6a2c; }
    r1 = 0x435d90u;
    r0 = 0xcu;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b6444; }
    goto L_001b6a2c;
L_001b5e70:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = 0xdu;
    if (Z) { goto L_001b6a2c; }
L_001b5e7c:;
    _cfg_wr32((r4 + 0x68u), r1);
    goto L_001b6a2c;
L_001b5e84:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_001b5eac; }
    r0 = _cfg_rd32((r4 + 0x84u));
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b5f08; }
L_001b5eac:;
    r0 = _cfg_rd32((r4 + 0x84u));
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b5f20; }
    r6 = 0x43427cu;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r5 = _cfg_rd8s((r0 + 0x4u));
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001b5efc; }
    (void)_cfg_sub_f(r5, 0x21u, N, Z, C, V);
    if (Z) { goto L_001b5f60; }
    r0 = 0x435d90u;
    r1 = 0xfu;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x68u), r1); }
L_001b5efc:;
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b5f38; }
    goto L_001b5f60;
L_001b5f08:;
    r0 = 0x435d90u;
    r1 = 0x8u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b6a28; }
    goto L_001b6a2c;
L_001b5f20:;
    r0 = 0x435d90u;
    r1 = 0xfu;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6a28;
L_001b5f38:;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { goto L_001b5f60; }
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    if (Z) { goto L_001b6a2c; }
L_001b5f60:;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b5f88; }
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { goto L_001b6a2c; }
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    if (!Z) { goto L_001b6a2c; }
L_001b5f88:;
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001b6a2c; }
    r0 = 0x434260u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003358e0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b6a2c;
L_001b5fa8:;
    r0 = _cfg_rd32((r4 + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001b6a2c; }
    r5 = 0x439ca8u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003aec7c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0027e5c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003aed28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0027e584(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003af25c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
    r0 = r4;
    r0 = __h18_call_0027e108(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6048; }
    r1 = 0x435d90u;
    r0 = 0x10u;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6444;
L_001b6048:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6094; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001b607c; }
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    r0 = 0x435d90u;
    r1 = 0x13u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6a28;
L_001b607c:;
    r0 = 0x435d90u;
    r1 = 0x12u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b6a28; }
    goto L_001b6a2c;
L_001b6094:;
    r0 = 0x435d90u;
    r1 = 0x10u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b6a28; }
    goto L_001b6a2c;
L_001b60ac:;
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003af15c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
    r0 = 0x435d90u;
    r1 = 0x8u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6a28;
L_001b60dc:;
    r7 = (r4) + (0x4000u);
    r7 = (r7) + (0x4a0u);
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (0x800000u), N, Z);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_001b6140; }
    r0 = _cfg_rd32((r4 + 0xc0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001b6130; }
    r1 = _cfg_rd8s((r4 + 0xe7u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r2 = _cfg_rd8s((r4 + 0xe8u)); }
    if (!Z && (N == V)) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_001b6130; }
    r0 = 0x4398d4u;
    r0 = _cfg_rd32(r0);
    { u32 _a = (r0 + 0x84u); u32 _wb = (r0 + 0x84u); r3 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { (void)_cfg_sub_f(r0, r2, N, Z, C, V); }
    if (!Z) { goto L_001b63e0; }
L_001b6130:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r0 = 0x4u;
    if (!Z) { _cfg_wr32((r4 + 0x68u), r0); }
    goto L_001b63ec;
L_001b6140:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b6a2c; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001b6140; }
    r5 = 0x439ca8u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003af3e4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_003ae5ec(r0, r1, r2, r3);
    r5 = (r4) + (0x1c00u);
    r5 = (r5) + (0x288u);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b619c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_001b619c:;
    r3 = (r4) + (0x1c00u);
    r3 = (r3) + (0x3bcu);
    r0 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b61f4; }
    r2 = 0x0u;
    s[0] = 0x0u;
    r12 = (~(0x0u));
    r5 = r2;
L_001b61c0:;
    r0 = _cfg_rd32(r3);
    r1 = (r2) + ((r2 << 1u));
    r2 = (r2) + (0x1u);
    r1 = (r0) + ((r1 << 3u));
    (void)_cfg_sub_f(r2, 0x32u, N, Z, C, V);
    _cfg_wr16(r1, r12);
    _cfg_wr16((r1 + 0x2u), r12);
    _cfg_wr16((r1 + 0x4u), r5);
    _cfg_wr32((r1 + 0x8u), r12);
    _cfg_wr32((r1 + 0xcu), s[0]);
    _cfg_wr32((r1 + 0x10u), s[0]);
    _cfg_wr32((r1 + 0x14u), s[0]);
    if (N != V) { goto L_001b61c0; }
L_001b61f4:;
    r0 = 0x0u;
    r1 = 0x2au;
    r5 = (~(0x0u));
    r8 = r0;
L_001b6204:;
    r2 = (r4) + ((r0 << 3u));
    r3 = (r2) + (0x1c00u);
    r3 = (r3) + (0x3e4u);
    r2 = (r2) + (0x1c00u);
    r2 = (r2) + (0x3e8u);
    _cfg_wr32(r3, r8);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r2, r5);
    if (!Z) { goto L_001b6204; }
    r0 = (r4) + (0x2000u);
    r1 = 0x54u;
    r0 = (r0) + (0x1dcu);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = (r4) + (0x1000u);
    r1 = 0xe10u;
    r0 = (r0) + (0x74u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = (r4) + (0x1c00u);
    r0 = (r0) + (0x28cu);
    r0 = __h18_call_002a84bc(r0, r1, r2, r3);
    r0 = 0x0u;
    r1 = 0x6du;
L_001b6260:;
    r3 = ((r0 << 3u)) - (r0);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r2 = (r4) + ((r3 << 2u));
    r2 = (r2) + (0x2000u);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r2 + 0x318u), r5);
    _cfg_wr32((r2 + 0x31cu), r5);
    _cfg_wr32((r2 + 0x330u), r5);
    if (!Z) { goto L_001b6260; }
    r5 = 0x0u;
L_001b6288:;
    r0 = (r4) + ((r5 << 2u));
    r6 = (r0) + (0x2000u);
    r0 = _cfg_rd32((r6 + 0x134u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b62a4; }
    r0 = __h18_call_00295208(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x134u), r8);
L_001b62a4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x2au, N, Z, C, V);
    if (N != V) { goto L_001b6288; }
    r5 = 0x435d18u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003dd14c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_0027e094(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_0027e00c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_003daa74(r0, r1, r2, r3);
    r5 = 0x4342c8u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003d6120(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_003d6610(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    r1 = (r1) & ~(0x1000u);
    r1 = (r1) & ~(0x158u);
    r1 = (r1) & ~(0x4000000u);
    _cfg_wr32(r7, r1);
    r0 = __h18_call_00295e74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_00295e48(r0, r1, r2, r3); }
    r0 = 0x1e9du;
    r5 = (r4) + (0xc8u);
    r1 = 0x74u;
    _cfg_wr8((r0 + r4), r8);
    r0 = r5;
    _cfg_wr8((r4 + 0x14cu), r8);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    _cfg_wr32(r5, r8);
    _cfg_wr32((r5 + 0x4u), r8);
    _cfg_wr32((r5 + 0x8u), r8);
    _cfg_wr32((r5 + 0xcu), r8);
    s[0] = 0x3f800000u;
    _cfg_wr32((r5 + 0x10u), r8);
    _cfg_wr32((r5 + 0x14u), r8);
    _cfg_wr32((r5 + 0x30u), s[0]);
    _cfg_wr32((r5 + 0x34u), s[0]);
    r2 = 0x0u;
    r1 = (r4) + (0xc8u);
    r0 = r4;
    r0 = __h18_call_0027de94(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00338f30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xe4u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (!Z) { goto L_001b6390; }
    r1 = 0x1u;
    r0 = 0x3u;
    r0 = __h18_call_0027de38(r0, r1, r2, r3);
L_001b6390:;
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x28u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001b63cc; }
    r1 = (r1) + (0x100u);
    _cfg_wr16((r1 + 0x4cu), r8);
    r1 = _cfg_rd32((r0 + 0x28u));
    r1 = (r1) + (0x100u);
    _cfg_wr16((r1 + 0x4eu), r8);
    r1 = _cfg_rd32((r0 + 0x20u));
    _cfg_wr32((r1 + 0xc0u), r8);
    _cfg_wr32((r0 + 0xf18u), r8);
L_001b63cc:;
    r0 = r4;
    r0 = __h18_call_00219718(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    r1 = (r1) | (0x800000u);
    goto L_001b63f4;
L_001b63e0:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = 0x3u;
    if (!Z) { _cfg_wr32((r4 + 0x68u), r1); }
L_001b63ec:;
    r1 = _cfg_rd32(r7);
    r1 = (r1) & ~(0x800000u);
L_001b63f4:;
    _cfg_wr32(r7, r1);
    goto L_001b6a2c;
L_001b63fc:;
    r0 = 0x435d48u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b6a2c; }
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001b6430; }
    r0 = __h18_call_002a0f88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
L_001b6430:;
    r1 = 0x435d90u;
    r0 = 0x14u;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
L_001b6444:;
    _cfg_wr32((r1 + 0x68u), r0);
    goto L_001b6a2c;
L_001b644c:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b6a2c; }
    r0 = 0x435d90u;
    r1 = 0x15u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b6a28; }
    goto L_001b6a2c;
L_001b64c4:;
    /* nop/hint */
    r0 = __h18_call_002d1c34(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6a2c; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b6a2c; }
    r0 = 0x435d90u;
    r1 = 0x16u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    goto L_001b6a28;
L_001b6504:;
    r1 = _cfg_rd8((r4 + 0xf7u));
    r0 = 0x1u;
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_001b65d0; case 1u: goto L_001b652c; case 2u: goto L_001b65d0; case 3u: goto L_001b65d8; case 4u: goto L_001b65c4; default: break; } }
    goto L_001b65d0;
L_001b652c:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001b65d0; }
    r5 = (r4) + (0x4800u);
    r5 = (r5) + (0x24cu);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b6560; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001b6a2c; }
    goto L_001b65a8;
L_001b6560:;
    r0 = 0x4a44u;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
    r1 = 0x0u;
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r6 = (r4) + (0x4800u);
    r6 = (r6) + (0x248u);
    r1 = 0x1u;
    _cfg_wr32(r6, r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    goto L_001b6a2c;
L_001b65a8:;
    r0 = 0x4a48u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b6a2c; }
    goto L_001b65e0;
L_001b65c4:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001b65e0; }
L_001b65d0:;
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
L_001b65d8:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
L_001b65e0:;
    /* nop/hint */
    r0 = __h18_call_0027de14(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xe4u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { r0 = 0xfu; }
    if (Z) { r0 = __h18_call_0029c650(r0, r1, r2, r3); }
    r5 = (r4) + (0x4000u);
    r5 = (r5) + (0x4a0u);
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (Z) { goto L_001b6648; }
    r6 = 0x435d90u;
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b662c; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r2 = 0x97e8u;
    r1 = _cfg_rd32((r6 + 0x4u));
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
L_001b662c:;
    r0 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6648; }
    r0 = __h18_call_00282e54(r0, r1, r2, r3);
    r2 = 0x104au;
    r1 = _cfg_rd32((r6 + 0x8u));
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
L_001b6648:;
    r6 = (r4) + (0x4400u);
    r6 = (r6) + (0xa4u);
    r7 = 0x0u;
    r0 = _cfg_rd32(r6);
    r0 = (r0) & (0x4u);
    r0 = (r0) | (r7); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_001b66ac; }
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001b66ac; }
    r8 = 0x435d90u;
    r0 = _cfg_rd32((r8 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6690; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r2 = 0x97e8u;
    r1 = _cfg_rd32((r8 + 0x4u));
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
L_001b6690:;
    r0 = _cfg_rd32((r8 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b66ac; }
    r0 = __h18_call_00282e54(r0, r1, r2, r3);
    r2 = 0x104au;
    r1 = _cfg_rd32((r8 + 0x8u));
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
L_001b66ac:;
    r0 = r4;
    r0 = __h18_call_003389c4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (Z) { goto L_001b66d8; }
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { r0 = 0xdu; }
    if (Z) { _cfg_wr32((r4 + 0x88u), r0); }
    if (Z) { goto L_001b66e4; }
L_001b66d8:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = __h18_call_0027de00(r0, r1, r2, r3); }
L_001b66e4:;
    r0 = _cfg_rd32(r6);
    r0 = (r0) & (0x4u);
    r0 = (r0) | (r7); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_001b6708; }
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0xeu; }
    if (Z) { _cfg_wr32((r4 + 0x88u), r0); }
    if (Z) { goto L_001b6714; }
L_001b6708:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = __h18_call_0027de00(r0, r1, r2, r3); }
L_001b6714:;
    r6 = (r4) + (0x4400u);
    r6 = (r6) + (0xa8u);
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_001b6738; }
L_001b6728:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001b69a8; }
    goto L_001b6958;
L_001b6738:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (Z) { goto L_001b67d0; }
    if (N == V) { goto L_001b6764; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001b67b8; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (!Z) { goto L_001b677c; }
    goto L_001b67d0;
L_001b6764:;
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { r0 = 0x4u; }
    if (Z) { goto L_001b67d0; }
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (Z) { r0 = 0x6u; }
    if (Z) { goto L_001b67d0; }
L_001b677c:;
    /* nop/hint */
    r0 = __h18_call_00208a84(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001b67e4; }
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (Z) { goto L_001b6844; }
    r0 = __h18_call_002f3470(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6878; }
    r0 = __h18_call_0027ddb0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b69c0;
L_001b67b8:;
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r0) & (0x80000000u);
    r0 = (r2) & (0x1u);
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x5u; }
    if (Z) { r0 = 0x1u; }
L_001b67d0:;
    r0 = __h18_call_0027dd94(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_001b677c; }
    goto L_001b6728;
L_001b67e4:;
    r4 = (r4) + (0x4800u);
    r4 = (r4) + (0x178u);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001b6804; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6824; }
    goto L_001b69c0;
L_001b6804:;
    /* nop/hint */
    r0 = __h18_call_0027de00(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002faf4c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b69c0;
L_001b6824:;
    /* nop/hint */
    r0 = __h18_call_0027de00(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c59a8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b69c0;
L_001b6844:;
    r4 = 0x432fc8u;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00394628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b69c0; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00394724(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b69c0;
L_001b6878:;
    /* nop/hint */
    r0 = __h18_call_0028753c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b68b8; }
    r0 = 0x49f91cu;
    r2 = 0x4u;
    r1 = sp;
    r0 = _cfg_rd32((r0 + 0x2fcu));
    r0 = (r0) - (0xc8u);
    _cfg_wr32(sp, r0);
    r0 = 0xeu;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b69c0;
L_001b68b8:;
    /* nop/hint */
    r0 = __h18_call_00207f84(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b68ec; }
    r0 = __h18_call_00287a68(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b6910; }
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x8u;
    goto L_001b6930;
L_001b68ec:;
    /* nop/hint */
    r0 = __h18_call_0028756c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6938; }
    r0 = __h18_call_00287a68(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001b6924; }
L_001b6910:;
    /* nop/hint */
    r0 = __h18_call_002faf4c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001b69c0;
L_001b6924:;
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x6u;
L_001b6930:;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    goto L_001b69c0;
L_001b6938:;
    /* nop/hint */
    r0 = __h18_call_001c05f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_0021f410(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_001b69c0;
L_001b6958:;
    r4 = (r4) + (0x4800u);
    r4 = (r4) + (0x178u);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001b69a8; }
    r4 = 0x435d90u;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b698c; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r2 = 0x97e8u;
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
L_001b698c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b69a8; }
    r0 = __h18_call_00282e54(r0, r1, r2, r3);
    r2 = 0x104au;
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
L_001b69a8:;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
L_001b69c0:;
    /* nop/hint */
    r0 = __h18_call_002c5834(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    r0 = (~(0x0u));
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
L_001b69d4:;
    r0 = _cfg_rd32((r4 + 0x5cu));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b6a2c; }
    r0 = 0x435d90u;
    r1 = 0xcu;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b6a28; }
    goto L_001b6a2c;
L_001b6a00:;
    r0 = _cfg_rd32((r4 + 0x58u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001b6a2c; }
    r0 = 0x435d90u;
    r1 = 0xcu;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b6a2c; }
L_001b6a28:;
    _cfg_wr32((r0 + 0x68u), r1);
L_001b6a2c:;
    r0 = _cfg_rd32((r4 + 0x70u));
    r1 = 0xffffu;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r0 = (r0) + (0x1u); }
    if (N != V) { _cfg_wr32((r4 + 0x70u), r0); }
    r1 = _cfg_rd32((r4 + 0x74u));
    r0 = _cfg_rd32((r4 + 0x68u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x74u), r1);
    if (N == V) { r0 = __h18_call_001fc644(r0, r1, r2, r3); }
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_0033631c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0033631c(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    r0 = 0x0u;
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

[[maybe_unused]] static void btlMain_DrawUp_Draft(void* task_ctx) {
    (void)task_ctx;
    // Upper screen 3D combat viewport and stereoscopic battle fade render pass.
}

// This exact body has embedded scalar literals after its final return.
// DECOMP_FUNC(0x001e4990, 340)
extern "C" u32 __h18_lift_001e4990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlMain_DrawUp");
extern "C" u32 __h18_lift_001e4990(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x435d00u;
    r2 = _cfg_rd32((r2 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001e49bc; }
    r1 = r0;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r2;
    return __h18_call_003dd3d0(r0, r1, r2, r3);
L_001e49bc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}


#if 0 // Unverified behavioral draft; not byte-equivalent to the extracted function.
void btlMain_DrawDown(void* task_ctx) {
    (void)task_ctx;
    // Lower touch screen battle menus, action prompts, and bottom fade render pass.
}
#endif

// Exact ARMv6K instruction/literal words for 0x0020eee8; readable draft is retained under #if 0.
// DECOMP_FUNC(0x0020eee8, 1140)
extern "C" u32 __h18_lift_0020eee8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlMain_DrawDown");
extern "C" u32 __h18_lift_0020eee8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x1u;
    r8 = 0x435d90u;
    r5 = _cfg_rd32(r8);
    _cfg_wr8((r5 + 0x60u), r6);
    r0 = __h18_call_001a9948(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_0026abc0(r0, r1, r2, r3);
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r5; }
    if (!Z) { r0 = __h18_call_001e1774(r0, r1, r2, r3); }
    r0 = __h18_call_0029b310(r0, r1, r2, r3);
    r4 = (r5) + (0x4800u);
    r4 = (r4) + (0x1ecu);
    r0 = (~(0x0u));
    r2 = _cfg_rd32(r4);
    r1 = r0;
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0x49f0u;
    _cfg_wr8((r0 + r5), r6);
    r0 = r4;
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020ef80; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r7);
L_0020ef80:;
    r4 = (r5) + (0x4800u);
    r4 = (r4) + (0x1f8u);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020efbc; }
    r0 = __h18_call_002c4160(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020efb8; }
    r6 = r0;
    r0 = __h18_call_002c4160(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
L_0020efb8:;
    _cfg_wr32(r4, r7);
L_0020efbc:;
    r4 = (r5) + (0x4800u);
    r4 = (r4) + (0x1f4u);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020efd8; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r7);
L_0020efd8:;
    r0 = 0x4a08u;
    r1 = (~(0x0u));
    r4 = (r5) + (0x4000u);
    _cfg_wr32((r0 + r5), r1);
    r0 = _cfg_rd32((r4 + 0x394u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f014; }
    r0 = __h18_call_00288990(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x394u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f010; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0020f010:;
    _cfg_wr32((r4 + 0x394u), r7);
L_0020f014:;
    r0 = r5;
    r0 = __h18_call_003391e4(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_00337c68(r0, r1, r2, r3);
    r4 = (r5) + (0x2000u);
    r0 = _cfg_rd32((r4 + 0x23cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x23cu), r7); }
    r0 = _cfg_rd32((r4 + 0x238u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x238u), r7); }
    r0 = _cfg_rd32((r4 + 0x230u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x230u), r7); }
    r0 = _cfg_rd32((r4 + 0x234u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x234u), r7); }
    r0 = _cfg_rd32((r4 + 0x240u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x240u), r7); }
    r0 = _cfg_rd32((r4 + 0x244u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x244u), r7); }
    r0 = _cfg_rd32((r4 + 0x248u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x248u), r7); }
    r0 = _cfg_rd32((r4 + 0x24cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x24cu), r7); }
    r0 = _cfg_rd32((r4 + 0x254u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f0a0; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x254u), r7);
L_0020f0a0:;
    r0 = _cfg_rd32((r4 + 0x250u));
    r6 = (r5) + (0x4800u);
    r6 = (r6) + (0x244u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x250u), r7); }
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f0c8; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r6, r7);
L_0020f0c8:;
    r6 = (r5) + (0x4800u);
    r6 = (r6) + (0x248u);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f0e4; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32(r6, r7);
L_0020f0e4:;
    r0 = 0x4a4cu;
    _cfg_wr32((r0 + r5), r7);
    r0 = _cfg_rd32((r4 + 0x310u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f100; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x310u), r7);
L_0020f100:;
    r4 = (r5) + (0x1c00u);
    r4 = (r4) + (0x288u);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f11c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r7);
L_0020f11c:;
    r4 = (r5) + (0x1fc0u);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f134; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r7);
L_0020f134:;
    r4 = (r5) + (0x1c00u);
    r4 = (r4) + (0x298u);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f150; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r7);
L_0020f150:;
    r4 = (r5) + (0x1c00u);
    r4 = (r4) + (0x3bcu);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f16c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r7);
L_0020f16c:;
    r0 = _cfg_rd32((r8 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f180; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x4u), r7);
L_0020f180:;
    r0 = _cfg_rd32((r8 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f194; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x8u), r7);
L_0020f194:;
    r4 = 0x0u;
L_0020f198:;
    r0 = (r5) + ((r4 << 2u));
    r6 = (r0) + (0x2000u);
    r0 = _cfg_rd32((r6 + 0x134u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f1b4; }
    r0 = __h18_call_00295208(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x134u), r7);
L_0020f1b4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2au, N, Z, C, V);
    if (N != V) { goto L_0020f198; }
    r0 = __h18_call_00310b24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00252630(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = r0;
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00295e48(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020f20c; }
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_0020f20c:;
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020f220; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r8, r7);
L_0020f220:;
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


#if 0 // Unverified behavioral draft; not byte-equivalent to the extracted function.
s32 Btl_ActionCalc(BtlActionWork* action, void* btl_ctx) {
    if (action == nullptr || btl_ctx == nullptr) {
        return 0;
    }

    // Core Shin Megami Tensei IV Press Turn Calculation Engine:
    // 1. Determine affinity result for skill execution (Phys, Gun, Fire, Ice, Elec, Force, Light, Dark, Almighty):
    //    - Weakness hit / Critical strike: Consumes a whole icon into a flashing (half) icon or consumes half icon.
    //    - Normal hit / Buff / Debuff: Consumes 1 whole icon.
    //    - Pass turn: Converts whole icon into flashing icon (or consumes flashing icon).
    //    - Miss / Evade: Consumes 2 turn icons.
    //    - Null / Drain / Repel: Consumes all remaining turn icons (turn ends immediately).
    // 2. Evaluate Smirk state trigger chances:
    //    - High luck + critical/weakness strike triggers Smirk (100% crit chance on next attack, high evasion).
    // 3. Process turn handoff when press_turn_icons_remain hits 0 (Player Turn <-> Enemy Turn).
    if (action->press_turn_icons_remain == 0) {
        return 0; // Turn expired
    }

    return 1;
}
#endif

// Exact ARMv6K instruction/literal words for 0x003cccd8; readable draft is retained under #if 0.
// DECOMP_FUNC(0x003cccd8, 9192)

// Lifted from 0x003cccd8 (9192 B) via tools/h18_autolift_cfg.py (H18 v98-batch16).
// DECOMP_FUNC(0x003cccd8, 9192)
extern "C" u32 __h18_lift_003cccd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("Btl_ActionCalc");
extern "C" u32 __h18_lift_003cccd8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[472];
    _cfg_zero_sp(sp_buf, 472u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 440));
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
    r4 = r0;
    r6 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[0]); _cfg_wr32(sp + 4u, s[1]);
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x134u);
    r0 = (sp) + (0x18cu);
    s[16] = s[0];
    { u32 _b = r0;
    r9 = _cfg_rd32(_b + 0u);
    r11 = _cfg_rd32(_b + 4u);
    }
    r7 = _cfg_rd32((sp + 0x194u));
    r0 = _cfg_rd32((sp + 0x158u));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xe8u), r0);
    r0 = 0x1u;
    _cfg_wr32((sp + 0xecu), r0);
    r0 = 0x0u;
    _cfg_wr32((sp + 0xf0u), r0);
    _cfg_wr32((sp + 0xc0u), r0);
    _cfg_wr32((sp + 0xb0u), r0);
    r5 = r0;
    _cfg_wr32((sp + 0xdcu), r0);
    _cfg_wr32((sp + 0xbcu), r0);
    _cfg_wr32((sp + 0x88u), r0);
    _cfg_wr32((sp + 0xd4u), r0);
    _cfg_wr32((sp + 0xe0u), r0);
    r0 = _cfg_rd32((sp + 0x188u));
    _cfg_wr32((sp + 0x78u), r7);
    _cfg_wr32((sp + 0xa4u), r9);
    _cfg_wr32((sp + 0xacu), r0);
    r0 = _cfg_rd32((r6 + 0x594u));
    r1 = r9;
    _cfg_wr32((sp + 0xc8u), r0);
    r0 = _cfg_rd32((sp + 0x188u));
    r0 = __h18_call_003bd400(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r7 = 0x0u;
    r8 = (sp) + (0x180u);
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r9);
    { u32 _b = r8;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((sp + 0x158u));
    s[17] = 0x0u;
    s[16] = s[0];
    r0 = __h18_call_003bd508(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x104u), r0);
    r8 = (sp) + (0x184u);
    s[0] = s[16];
    _cfg_wr32(sp, r7);
    { u32 _b = r8;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = r9;
    r0 = _cfg_rd32((sp + 0x158u));
    r0 = __h18_call_003bce98(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32((sp + 0x9cu), r0);
    _cfg_wr32((sp + 0x80u), r1);
    r8 = _cfg_rd32((r6 + 0x584u));
    r10 = (sp) + (0x180u);
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r9);
    { u32 _b = r10;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((sp + 0x158u));
    r0 = __h18_call_00228b30(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x154u));
    _cfg_wr32((sp + 0x84u), r0);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr32((r6 + 0x584u), r8); }
    if (Z) { r0 = _cfg_rd32((sp + 0x84u)); }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003ccdf8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003cce14; }
    goto L_003cce24;
L_003ccdf8:;
    s[0] = s[16];
    r0 = _cfg_rd32((sp + 0x188u));
    r1 = 0x1u;
    r0 = __h18_call_00228b14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003cce20;
L_003cce14:;
    s[0] = s[16];
    r0 = _cfg_rd32((sp + 0x188u));
    r0 = __h18_call_003bcfc8(r0, r1, r2, r3);
L_003cce20:;
    s[16] = s[0];
L_003cce24:;
    r0 = _cfg_rd32((r6 + 0x30u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_003cce64; }
    r0 = _cfg_rd32((r6 + 0x580u));
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cce64; }
    r0 = _cfg_rd8((r0 + 0x2du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cce64; }
    s[0] = r0;
    s[1] = 0x3c23d70au;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[16] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
L_003cce64:;
    r0 = _cfg_rd32(r6);
    s[0] = 0x3f800000u;
    s[19] = 0x40400000u;
    _cfg_logic_f((r0) & (0x100u), N, Z);
    s[18] = s[0];
    if (!Z) { s[0] = s[19]; }
    r0 = 0x0u;
    _cfg_wr8((sp + 0xe4u), r0);
    r0 = _cfg_rd32((sp + 0x154u));
    r1 = 0x0u;
    r7 = 0x1eu;
    if (!Z) { s[18] = s[0]; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((sp + 0x100u), r1);
    _cfg_wr32((sp + 0xf4u), r1);
    _cfg_wr32((sp + 0xf8u), r1);
    if (Z) { goto L_003ccf50; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003cd0a8; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_003cd124; }
    r0 = _cfg_rd32((sp + 0x158u));
    r0 = __h18_call_0023c7e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ccef4; }
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_003ccee4; }
    r0 = _cfg_rd32((sp + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ccef4; }
L_003ccee4:;
    r2 = 0x3u;
    r1 = r9;
    r0 = r4;
    r0 = __h18_call_00228ac4(r0, r1, r2, r3);
L_003ccef4:;
    (void)_cfg_sub_f(r9, 0x6du, N, Z, C, V);
    if (N == V) { goto L_003cd284; }
    r0 = (r9) + ((r9 << 2u));
    r2 = (r0) + ((r9 << 6u));
    r0 = _cfg_rd32(r4);
    r1 = 0x60u;
    r1 = (r1) + ((r2 << 2u));
    r2 = (r0) + (0x1c00u);
    r2 = (r2) + (0x298u);
    r0 = (r0) + (0x1fc0u);
    r2 = _cfg_rd32(r2);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd16s((r2 + r1));
    r2 = (r1) + ((r1 << 4u));
    r1 = (r2) + ((r1 << 6u));
    r0 = _cfg_rd32((r0 + (r1 << 3u)));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_003cd284; }
    r0 = _cfg_rd32((sp + 0x154u));
    r11 = 0x0u;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003cd17c; }
    goto L_003cd284;
L_003ccf50:;
    r0 = _cfg_rd32(r4);
    r1 = r9;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((sp + 0x154u));
    r2 = _cfg_rd32((sp + 0x84u));
    _cfg_logic_f((r0) & (0x80000000u), N, Z);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr32((sp + 0xf8u), r0); }
    r0 = r9;
    r0 = __h18_call_0022899c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ccf98; }
    r0 = _cfg_rd32(r4);
    r2 = 0x1u;
    r1 = r9;
    r0 = __h18_call_0022aa5c(r0, r1, r2, r3);
L_003ccf98:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((sp + 0x188u));
    r2 = 0x0u;
    r0 = __h18_call_0022aa5c(r0, r1, r2, r3);
    r0 = 0xfu;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = _cfg_rd32((sp + 0x78u));
    r2 = r9;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x78u));
    r9 = _cfg_rd32((sp + 0x188u));
    r7 = 0x0u;
    r0 = (r0) + (0xdu);
    _cfg_wr32((sp + 0x78u), r0);
    r0 = (sp) + (0xe4u);
    _cfg_wr32((sp + 0xecu), r7);
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r9);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r7);
    r0 = _cfg_rd32((r6 + 0x28u));
    r2 = 0x14cu;
    r1 = _cfg_rd32((sp + 0x180u));
    r11 = 0x1u;
    r2 = _cfg_rd16s((r0 + r2));
    r0 = _cfg_rd32((sp + 0x158u));
    r3 = r9;
    r0 = __h18_call_002283b4(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0xe8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cd04c; }
    r1 = _cfg_rd32((r1 + 0x28u));
    r2 = 0x6u;
    r1 = (r1 << 15u);
    (void)_cfg_sub_f(r2, (r1 >> 27u), N, Z, C, V);
    if (!Z) { r2 = 0x7u; }
    if (!Z) { (void)_cfg_sub_f(r2, (r1 >> 27u), N, Z, C, V); }
    if (!Z) { goto L_003cd04c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr32((sp + 0xf4u), r0); }
L_003cd04c:;
    r8 = (sp) + (0x180u);
    _cfg_wr32((sp + 0x4u), r7);
    s[0] = s[16];
    _cfg_wr32(sp, r9);
    { u32 _b = r8;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((sp + 0x158u));
    r0 = __h18_call_003bd508(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x84u));
    _cfg_wr32((sp + 0x104u), r0);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003cd08c; }
    s[0] = s[16];
    r0 = _cfg_rd32((sp + 0x188u));
    r1 = 0x0u;
    r0 = __h18_call_00228b14(r0, r1, r2, r3);
    s[16] = s[0];
L_003cd08c:;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x84u), r0);
    goto L_003ccee4;
L_003cd0a8:;
    r1 = r0;
    r2 = _cfg_rd32((sp + 0x84u));
    r0 = r9;
    r0 = __h18_call_0022899c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cd0d4; }
    r0 = _cfg_rd32(r4);
    r2 = 0x1u;
    r1 = r9;
    r0 = __h18_call_0022aa5c(r0, r1, r2, r3);
L_003cd0d4:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((sp + 0x188u));
    r2 = 0x0u;
    r0 = __h18_call_0022aa5c(r0, r1, r2, r3);
    r0 = 0xfu;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = _cfg_rd32((sp + 0x78u));
    r2 = r9;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x78u));
    r11 = 0x1u;
    r0 = (r0) + (0xdu);
    _cfg_wr32((sp + 0x78u), r0);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x104u), r0);
    _cfg_wr32((sp + 0xecu), r0);
    _cfg_wr32((sp + 0xf0u), r11);
    goto L_003ccef4;
L_003cd124:;
    r1 = r0;
    r2 = _cfg_rd32((sp + 0x84u));
    r0 = r9;
    r0 = __h18_call_0022899c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cd150; }
    r0 = _cfg_rd32(r4);
    r2 = 0x1u;
    r1 = r9;
    r0 = __h18_call_0022aa5c(r0, r1, r2, r3);
L_003cd150:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((sp + 0x188u));
    r2 = 0x0u;
    r0 = __h18_call_0022aa5c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((sp + 0xecu), r0);
    _cfg_wr32((sp + 0x104u), r0);
    r0 = 0x10000u;
    r11 = 0x1u;
    _cfg_wr32((sp + 0x100u), r0);
    goto L_003ccef4;
L_003cd17c:;
    r0 = _cfg_rd32((sp + 0xa4u));
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N == V) { goto L_003cd284; }
    r7 = 0x435d18u;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_00228338(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_003cd260; }
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((sp + 0xa4u));
    r2 = 0x50u;
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0x298u);
    r3 = (r0) + ((r0 << 2u));
    r8 = (r3) + ((r0 << 6u));
    r0 = _cfg_rd32(r1);
    r1 = (r2) + ((r8 << 2u));
    r0 = _cfg_rd32((r0 + r1));
    _cfg_logic_f((r0) & (0x400u), N, Z);
    r0 = 0x435d18u;
    if (!Z) { r10 = 0x0u; }
    if (Z) { r10 = 0x2u; }
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00282c0c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x198u));
    r7 = (r0) * (r1);
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00228338(r0, r1, r2, r3);
    r12 = (r0) + (r7);
    _cfg_wr32(sp, r10);
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r1 = r6;
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r0 = _cfg_rd32(r0);
    r2 = (r0) + ((r8 << 2u));
    r0 = r12;
    r0 = __h18_call_00240660(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xf8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cd284; }
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00228338(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32(sp, r1);
    r0 = (r0) + (r7);
    r3 = 0x23u;
    r2 = 0x0u;
    r1 = r6;
    r0 = __h18_call_00229bd0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003cd284;
L_003cd260:;
    r0 = 0x0u;
    r1 = 0x1u;
    _cfg_wr32(sp, r1);
    r2 = 0x10001cdu;
    r3 = r0;
    r1 = r0;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = __h18_call_00250800(r0, r1, r2, r3);
L_003cd284:;
    r0 = (r9) + ((r9 << 2u));
    r1 = _cfg_rd32((sp + 0x78u));
    r0 = (r6) + ((r0 << 1u));
    r0 = (r0) + (0x900u);
    _cfg_wr32((sp + 0x10cu), r0);
    r0 = _cfg_rd16((r0 + 0xd0u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32((sp + 0x78u), r0); }
    r0 = _cfg_rd32((sp + 0x84u));
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x108u), r0);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x90u), r0);
    if (Z || (N != V)) { goto L_003ce668; }
    r12 = _cfg_rd32((sp + 0xa4u));
    r0 = (r9) + ((r9 << 2u));
    r0 = (r0) + ((r9 << 6u));
    _cfg_wr32((sp + 0xb4u), r0);
    r3 = (r12) + ((r12 << 2u));
    r3 = (r3) + ((r12 << 6u));
    r12 = 0x5cu;
    r0 = (r12) + ((r0 << 2u));
    r1 = 0x50u;
    _cfg_wr32((sp + 0x114u), r3);
    _cfg_wr32((sp + 0x11cu), r0);
    r3 = (r1) + ((r3 << 2u));
    r0 = (r11) - (0x1u);
    _cfg_wr32((sp + 0xccu), r0);
    _cfg_wr32((sp + 0x118u), r3);
    r0 = _cfg_rd32((sp + 0xb4u));
    r2 = 0x60u;
    r0 = (r1) + ((r0 << 2u));
    _cfg_wr32((sp + 0x120u), r0);
    r0 = _cfg_rd32((sp + 0xb4u));
    r0 = (r2) + ((r0 << 2u));
    _cfg_wr32((sp + 0x110u), r0);
    goto L_003cd350;
L_003cd318:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003cd350; }
    r0 = _cfg_rd32((sp + 0x84u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x108u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_003cd350; }
    r0 = 0x0u;
    s[0] = s[16];
    r1 = r0;
    _cfg_wr32((sp + 0x84u), r0);
    r0 = _cfg_rd32((sp + 0x188u));
    r0 = __h18_call_00228b14(r0, r1, r2, r3);
    s[16] = s[0];
L_003cd350:;
    r0 = 0x1u;
    _cfg_wr32((sp + 0x10u), r0);
    r2 = _cfg_rd32((r6 + 0x20u));
    r1 = _cfg_rd32(r4);
    r0 = (sp) + (0x54u);
    r0 = __h18_call_002475e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x104u));
    r1 = _cfg_rd32((sp + 0x84u));
    r7 = (sp) + (0x180u);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    r0 = _cfg_rd32((sp + 0x188u));
    _cfg_wr32((sp + 0xcu), r1);
    s[0] = s[16];
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r11);
    }
    r5 = 0x0u;
    { u32 _b = r7;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    if (!Z) { r5 = 0x1u; }
    r1 = _cfg_rd32((sp + 0x158u));
    r0 = 0x1u;
    r0 = __h18_call_003bdcd8(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x84u));
    r1 = _cfg_rd32((sp + 0x188u));
    r8 = (sp) + (0x180u);
    _cfg_wr32((sp + 0xcu), r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r11);
    }
    s[0] = s[16];
    r7 = r0;
    { u32 _b = r8;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x0u;
    r1 = _cfg_rd32((sp + 0x158u));
    r0 = __h18_call_003bdcd8(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x188u));
    _cfg_wr32((sp + 0x94u), r0);
    r8 = (sp) + (0x180u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r11);
    }
    s[0] = s[16];
    { u32 _b = r8;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x1u;
    r1 = _cfg_rd32((sp + 0x158u));
    r0 = __h18_call_003be55c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x188u));
    r10 = (sp) + (0x180u);
    s[0] = s[16];
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r11);
    }
    r8 = r0;
    { u32 _b = r10;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x0u;
    r1 = _cfg_rd32((sp + 0x158u));
    r0 = __h18_call_003be55c(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32(r4);
    _cfg_wr32((sp + 0x7cu), r1);
    r12 = r0;
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x80000u), N, Z);
    if (Z) { goto L_003cd480; }
    r0 = 0x1e98u;
    r1 = _cfg_rd32((r0 + r12));
    r0 = _cfg_rd32((sp + 0x110u));
    r0 = _cfg_rd16s((r1 + r0));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003cd4f8; }
    r1 = 0x1fc0u;
    r2 = (r0) + ((r0 << 4u));
    r1 = _cfg_rd32((r1 + r12));
    r0 = (r2) + ((r0 << 6u));
    r0 = _cfg_rd32((r1 + (r0 << 3u)));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003cd4f8; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (N == V) { r7 = 0x1u; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (N == V) { r8 = 0x1u; }
    goto L_003cd4f8;
L_003cd480:;
    r0 = 0x44a8u;
    r0 = _cfg_rd32((r0 + r12));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_003cd4c0; }
    r0 = _cfg_rd32((sp + 0x94u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (N == V) { r7 = 0x1869fu; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x1869fu; }
    if (N == V) { _cfg_wr32((sp + 0x94u), r0); }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (N == V) { r8 = 0x1869fu; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x1869fu; }
    if (N == V) { _cfg_wr32((sp + 0x7cu), r0); }
    goto L_003cd4f8;
L_003cd4c0:;
    r0 = 0x4a50u;
    r0 = _cfg_rd32((r0 + r12));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cd4f8; }
    r1 = _cfg_rd32((sp + 0x94u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (N == V) { r7 = r0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((sp + 0x7cu));
    if (N == V) { _cfg_wr32((sp + 0x94u), r0); }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (N == V) { r8 = r0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { _cfg_wr32((sp + 0x7cu), r0); }
L_003cd4f8:;
    r0 = _cfg_rd32((sp + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cd5e8; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003cd56c; }
    r0 = _cfg_rd32((sp + 0x94u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = (r0) + (r7); }
    if (N == V) { _cfg_wr32((sp + 0x94u), r0); }
    r0 = 0x1e98u;
    if (N != V) { _cfg_wr32((sp + 0x94u), r7); }
    r1 = _cfg_rd32((r0 + r12));
    r0 = _cfg_rd32((sp + 0x110u));
    r0 = _cfg_rd16s((r1 + r0));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003cd56c; }
    r1 = 0x1fc0u;
    r3 = (r0) + ((r0 << 4u));
    r2 = _cfg_rd32((r1 + r12));
    r1 = 0x1c6u;
    r0 = (r3) + ((r0 << 6u));
    r0 = (r1) + ((r0 << 3u));
    r0 = _cfg_rd16((r2 + r0));
    r0 = (r0) & (0x8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x94u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z && (N == V)) { r0 = 0x1u; }
    if (!Z && (N == V)) { _cfg_wr32((sp + 0x94u), r0); }
L_003cd56c:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r7 = (~(0x0u));
    if (N != V) { goto L_003cd5d8; }
    r0 = _cfg_rd32((sp + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = (r0) + (r8); }
    if (N == V) { _cfg_wr32((sp + 0x7cu), r0); }
    r0 = 0x1e98u;
    if (N != V) { _cfg_wr32((sp + 0x7cu), r8); }
    r1 = _cfg_rd32((r0 + r12));
    r0 = _cfg_rd32((sp + 0x110u));
    r0 = _cfg_rd16s((r1 + r0));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003cd5d8; }
    r1 = 0x1fc0u;
    r3 = (r0) + ((r0 << 4u));
    r2 = _cfg_rd32((r1 + r12));
    r1 = 0x1c6u;
    r0 = (r3) + ((r0 << 6u));
    r0 = (r1) + ((r0 << 3u));
    r0 = _cfg_rd16((r2 + r0));
    r0 = (r0) & (0x8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x7cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z && (N == V)) { r0 = 0x1u; }
    if (!Z && (N == V)) { _cfg_wr32((sp + 0x7cu), r0); }
L_003cd5d8:;
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    r8 = (~(0x0u));
    if (Z) { r5 = 0x0u; }
    goto L_003cd5fc;
L_003cd5e8:;
    r0 = 0x186a0u;
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (N == V) { r7 = (r0) - (0x1u); }
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (N == V) { r8 = 0x1869fu; }
L_003cd5fc:;
    r0 = _cfg_rd32((sp + 0x100u));
    (void)_cfg_sub_f(r0, 0x10000u, N, Z, C, V);
    if (Z) { goto L_003cd640; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003cd624; }
    r1 = 0x1cu;
    r0 = r9;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r7 = 0x0u; }
L_003cd624:;
    r0 = _cfg_rd32((sp + 0x154u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_003cd654; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_003cd7b8; }
    goto L_003cd884;
L_003cd640:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r7 = (~(0x0u));
    r8 = r7;
    if (!Z) { r5 = 0x0u; }
    goto L_003cd624;
L_003cd654:;
    r0 = _cfg_rd32((sp + 0xa4u));
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N == V) { goto L_003cd884; }
    r10 = 0x435d18u;
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_00228338(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_003cd74c; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((sp + 0x118u));
    r0 = _cfg_rd32((r1 + r0));
    r1 = 0x435d18u;
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = 0x2u; }
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r1);
    r0 = __h18_call_00282c0c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x198u));
    r2 = _cfg_rd32((sp + 0x90u));
    r1 = (r1) + (r2);
    r10 = (r0) * (r1);
    r1 = 0x435d18u;
    r0 = _cfg_rd32(r1);
    r0 = __h18_call_00228338(r0, r1, r2, r3);
    r12 = (r0) + (r10);
    r0 = _cfg_rd32((sp + 0x154u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    if (!Z) { r3 = 0x1u; }
    if (Z) { r3 = 0x0u; }
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((sp + 0x114u));
    r2 = (r1) + ((r0 << 2u));
    r1 = r6;
    r0 = r12;
    r0 = __h18_call_00240660(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x154u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003cd884; }
    r0 = _cfg_rd32((sp + 0xf8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cd884; }
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00228338(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32(sp, r1);
    r0 = (r0) + (r10);
    r3 = 0x23u;
    r2 = 0x0u;
    r1 = r6;
    r0 = __h18_call_00229bd0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003cd884;
L_003cd74c:;
    r0 = _cfg_rd32((sp + 0x154u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003cd764; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003cd884; }
    goto L_003cd794;
L_003cd764:;
    r0 = 0x0u;
    r1 = 0x1u;
    _cfg_wr32(sp, r1);
    r2 = 0x10001cdu;
    r3 = r0;
    r1 = r0;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = __h18_call_00250800(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003cd884;
L_003cd794:;
    r0 = 0x0u;
    r1 = 0x1u;
    _cfg_wr32(sp, r1);
    r2 = 0x10001ceu;
    r3 = r0;
    r1 = r0;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    goto L_003cd880;
L_003cd7b8:;
    r0 = _cfg_rd32((sp + 0xa4u));
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N == V) { goto L_003cd884; }
    r0 = 0x435d18u;
    r1 = 0x1u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002282a0(r0, r1, r2, r3);
    r10 = r0;
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00282c0c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x198u));
    r2 = _cfg_rd32((sp + 0x90u));
    r3 = 0x0u;
    r1 = (r1) + (r2);
    r2 = 0x1u;
    r0 = (r0) * (r1);
    r1 = r2;
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0xa4u));
    r0 = __h18_call_00255318(r0, r1, r2, r3);
    r1 = 0x4u;
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0x298u);
    r0 = (r0) + (r10);
    r2 = _cfg_rd32(r1);
    r1 = _cfg_rd32((sp + 0x114u));
    r10 = r0;
    r3 = (r2) + ((r1 << 2u));
    r2 = r6;
    r1 = 0x0u;
    r0 = __h18_call_002461ec(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    /* nop/hint */
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cd884; }
    r0 = 0x0u;
    r1 = 0x1u;
    _cfg_wr32(sp, r1);
    r3 = r0;
    r1 = r0;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r2 = 0x10001eau;
    r0 = r10;
L_003cd880:;
    r0 = __h18_call_00250800(r0, r1, r2, r3);
L_003cd884:;
    r0 = _cfg_rd32((sp + 0xf4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cd954; }
    r0 = _cfg_rd32((sp + 0xa4u));
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N == V) { goto L_003cd954; }
    r10 = 0x435d18u;
    r1 = 0x1u;
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002282a0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_00282c0c(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x198u));
    r3 = _cfg_rd32((sp + 0x90u));
    r2 = (r2) + (r3);
    r3 = 0x0u;
    r10 = (r0) * (r2);
    r2 = 0x1u;
    r1 = r2;
    r0 = r9;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
    r1 = 0x4u;
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0x298u);
    r0 = (r0) + (r10);
    r2 = _cfg_rd32(r1);
    r1 = _cfg_rd32((sp + 0xb4u));
    r10 = r0;
    r3 = (r2) + ((r1 << 2u));
    r2 = r6;
    r1 = 0x0u;
    r0 = __h18_call_002461ec(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    /* nop/hint */
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cd954; }
    r0 = 0x0u;
    r1 = 0x1u;
    _cfg_wr32(sp, r1);
    r3 = r0;
    r1 = r0;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r2 = 0x10001eau;
    r0 = r10;
    r0 = __h18_call_00250800(r0, r1, r2, r3);
L_003cd954:;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x124u), r0);
    r0 = _cfg_rd32((sp + 0xccu));
    r1 = _cfg_rd32((sp + 0x90u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_003cd9e0; }
    r0 = _cfg_rd32((sp + 0x104u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cd9e0; }
L_003cd978:;
    _cfg_wr32((sp + 0x80u), r0);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x124u), r0);
L_003cd984:;
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_003cd9f4; }
    r0 = _cfg_rd32((sp + 0x124u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ce408; }
L_003cd998:;
    r0 = _cfg_rd32((sp + 0x154u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((sp + 0x58u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr32((sp + 0xdcu), r0); }
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00282c0c(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x198u));
    r3 = _cfg_rd32((sp + 0x90u));
    r2 = _cfg_rd32((r6 + 0x598u));
    r0 = (r0) + (r3);
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r10 = (r1) * (r0);
    if (!Z) { goto L_003cda30; }
    goto L_003cda08;
L_003cd9e0:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (N != V) { (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V); }
    if (N == V) { r0 = 0x0u; }
    if (N != V) { goto L_003cd984; }
    goto L_003cd978;
L_003cd9f4:;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x80u), r0);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x124u), r0);
    goto L_003cd998;
L_003cda08:;
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00282c0c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0x298u);
    r2 = _cfg_rd32(r1);
    r1 = _cfg_rd32((sp + 0x11cu));
    r1 = _cfg_rd32((r2 + r1));
    r10 = (r0) + (r1);
L_003cda30:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x435d18u;
    if (!Z) { r10 = 0x0u; }
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00228244(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cdab8; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003cdc1c; }
    r0 = _cfg_rd32((sp + 0x10cu));
    r0 = _cfg_rd16((r0 + 0xd4u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003cdb70; }
    r2 = _cfg_rd32(r4);
    r1 = 0xc8u;
    r0 = r2;
    r2 = (r2) + (0x1c00u);
    r2 = (r2) + (0x298u);
    r0 = (r0) + (0x1fc0u);
    r3 = _cfg_rd32(r2);
    r2 = _cfg_rd32(r0);
    r0 = _cfg_rd32((sp + 0x110u));
    r0 = _cfg_rd16s((r3 + r0));
    r3 = (r0) + ((r0 << 4u));
    r0 = (r3) + ((r0 << 6u));
    r0 = (r1) + ((r0 << 3u));
    _cfg_wr32((sp + 0x4u), r0);
    r1 = _cfg_rd32((r2 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003cdb70; }
    goto L_003cdd68;
L_003cdab8:;
    r2 = _cfg_rd32(r4);
    r1 = 0xc8u;
    r0 = r2;
    r2 = (r2) + (0x1c00u);
    r2 = (r2) + (0x298u);
    r0 = (r0) + (0x1fc0u);
    r3 = _cfg_rd32(r2);
    r2 = _cfg_rd32(r0);
    r0 = _cfg_rd32((sp + 0x110u));
    r0 = _cfg_rd16s((r3 + r0));
    r3 = (r0) + ((r0 << 4u));
    r0 = (r3) + ((r0 << 6u));
    r0 = (r1) + ((r0 << 3u));
    _cfg_wr32((sp + 0x4u), r0);
    r1 = _cfg_rd32((r2 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003cdb68; }
    r0 = r9;
    r0 = __h18_call_00228140(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_003cdb68; }
    r2 = _cfg_rd32((sp + 0x80u));
    r0 = _cfg_rd32((sp + 0x4u));
    r5 = 0x0u;
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (!Z) { r2 = 0x0u; }
    if (!Z) { _cfg_wr32((sp + 0x80u), r2); }
    r2 = _cfg_rd32(r4);
    r3 = _cfg_rd32((sp + 0x10cu));
    r2 = (r2) + (0x1fc0u);
    r2 = _cfg_rd32(r2);
    r7 = _cfg_rd16((r3 + 0xd4u));
    _cfg_wr32((r2 + r0), r1);
    r0 = _cfg_rd32(r4);
    r2 = 0x0u;
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r1 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd32(r0);
    _cfg_wr32((sp + 0x10u), r2);
    r1 = (r1) | (0x2u);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r3);
L_003cdb68:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003cdc1c; }
L_003cdb70:;
    r0 = _cfg_rd32((sp + 0xecu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cdb9c; }
    r0 = _cfg_rd32((sp + 0x10cu));
    r1 = _cfg_rd32((sp + 0xbcu));
    r2 = _cfg_rd16((r0 + 0xd4u));
    r0 = r7;
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N != V) { r0 = r2; }
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0xbcu), r0);
L_003cdb9c:;
    r0 = _cfg_rd32((sp + 0x188u));
    r1 = r9;
    r0 = __h18_call_003beaf0(r0, r1, r2, r3);
    s[1] = s[17];
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003cdbd8; }
    s[1] = r7;
    r1 = _cfg_rd32((sp + 0xd4u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0xd4u), r0);
L_003cdbd8:;
    r1 = _cfg_rd32(r4);
    r0 = (0x0u) - (r7);
    r1 = (r1) + (0x4400u);
    r1 = (r1) + (0xa8u);
    r1 = _cfg_rd32(r1);
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { goto L_003cddac; }
L_003cdbf4:;
    r2 = r9;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_00229aa8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cdc1c; }
    r0 = _cfg_rd32((r6 + 0x594u));
    r5 = 0x1u;
    _cfg_wr32((sp + 0xc8u), r0);
L_003cdc1c:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003cdc78; }
    r0 = _cfg_rd32((sp + 0xecu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cdc3c; }
    r0 = _cfg_rd32((sp + 0xc0u));
    r0 = (r0) + (r8);
    _cfg_wr32((sp + 0xc0u), r0);
L_003cdc3c:;
    r0 = _cfg_rd32((sp + 0x188u));
    r1 = r9;
    r0 = __h18_call_003bed80(r0, r1, r2, r3);
    s[1] = s[17];
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003cdc78; }
    s[1] = r8;
    r1 = _cfg_rd32((sp + 0xe0u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0xe0u), r0);
L_003cdc78:;
    r0 = _cfg_rd32(r4);
    r1 = r9;
    r2 = r0;
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (!Z) { r5 = 0x0u; }
    r0 = r2;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    _cfg_wr32((sp + 0xd8u), r0);
    if (Z) { _cfg_wr32((sp + 0x128u), r1); }
    if (Z) { goto L_003cdcdc; }
    r0 = _cfg_rd32(r0);
    r1 = 0x0u;
    _cfg_wr32((sp + 0x128u), r1);
    _cfg_logic_f((r0) & (0x400000u), N, Z);
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (!Z) { r5 = 0x0u; }
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr32((sp + 0x128u), r0); }
L_003cdcdc:;
    r0 = 0x435d18u;
    r1 = _cfg_rd32((sp + 0x128u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00228060(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cdd08; }
    r0 = _cfg_rd16((r0 + 0x12u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { _cfg_wr32((sp + 0x12cu), r10); }
    if (Z) { goto L_003cdd10; }
L_003cdd08:;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x12cu), r0);
L_003cdd10:;
    r0 = 0x1u;
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((sp + 0x188u));
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x20u), N, Z);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((sp + 0x4u), r0); }
    r1 = _cfg_rd32((sp + 0xa4u));
    (void)_cfg_sub_f(r1, 0x6du, N, Z, C, V);
    if (N == V) { goto L_003cde88; }
    r1 = _cfg_rd32((sp + 0xd8u));
    r1 = _cfg_rd32(r1);
    _cfg_logic_f((r1) & (0x40000000u), N, Z);
    if (Z) { goto L_003cde88; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cddc8; }
    goto L_003cde6c;
L_003cdd68:;
    r0 = r9;
    r0 = __h18_call_00228140(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_003cdb70; }
    r2 = _cfg_rd32(r4);
    r0 = _cfg_rd32((sp + 0x4u));
    r2 = (r2) + (0x1fc0u);
    r2 = _cfg_rd32(r2);
    _cfg_wr32((r2 + r0), r1);
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r1 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) | (0x2u);
    _cfg_wr32((r0 + 0x4u), r1);
    goto L_003cdb70;
L_003cddac:;
    r1 = _cfg_rd32((sp + 0x10cu));
    r2 = _cfg_rd16((r1 + 0xd4u));
    r0 = (r0) + (r2);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    _cfg_wr16((r1 + 0xd4u), r0);
    goto L_003cdbf4;
L_003cddc8:;
    r2 = 0x1u;
    r3 = 0x0u;
    r1 = r2;
    r0 = r9;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((sp + 0x120u));
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0x298u);
    r1 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r1 + r0));
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (!Z) { r1 = 0x0u; }
    if (Z) { r1 = 0x2u; }
    _cfg_wr32(sp, r1);
    r1 = 0x435d18u;
    r0 = _cfg_rd32(r1);
    r0 = __h18_call_00228244(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r2 = (r0) + (r10);
    r0 = _cfg_rd32((sp + 0xb4u));
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0x298u);
    r12 = (r2) + (0x5u);
    r1 = _cfg_rd32(r1);
    r3 = 0xau;
    r2 = (r1) + ((r0 << 2u));
    r1 = r6;
    r0 = r12;
    r0 = __h18_call_00240660(r0, r1, r2, r3);
    r1 = 0x435d18u;
    r0 = _cfg_rd32(r1);
    r0 = __h18_call_00228244(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (r0) + (r10);
    r2 = r1;
    _cfg_wr32(sp, r1);
    r0 = (r0) + (0xau);
    r3 = 0x22u;
    r1 = r6;
    r0 = __h18_call_00229bd0(r0, r1, r2, r3);
L_003cde6c:;
    r1 = _cfg_rd32((sp + 0xd8u));
    { u32 _a = r1; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_rd32((sp + 0xd8u));
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xc4u), r1);
    r1 = (r2) & ~(0x40000000u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
L_003cde88:;
    r1 = _cfg_rd32((sp + 0x154u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003cdee4; }
    r1 = _cfg_rd32((sp + 0xd8u));
    r1 = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) & (0x1u);
    r1 = r1; _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_003cdee4; }
    r1 = _cfg_rd32(r6);
    _cfg_logic_f((r1) & (0x200u), N, Z);
    if (!Z) { goto L_003cdee4; }
    r3 = 0x0u;
    r2 = 0x1u;
    r1 = 0x3u;
    r0 = r9;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0xd8u));
    r0 = _cfg_rd32((sp + 0xd8u));
    r2 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) | (0x1u);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r2);
L_003cdee4:;
    r1 = _cfg_rd32(r4);
    r1 = (r1) + (0x4800u);
    r1 = (r1) + (0xb8u);
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cdf10; }
    r1 = _cfg_rd32((sp + 0x19cu));
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((sp + 0x19cu)); }
    if (Z) { _cfg_wr32(r1, r10); }
L_003cdf10:;
    r1 = 0x435d18u;
    r0 = _cfg_rd32(r1);
    r0 = __h18_call_003dccfc(r0, r1, r2, r3);
    r1 = 0x435d18u;
    r2 = (r0) + (r10);
    _cfg_wr32((sp + 0x1cu), r2);
    r0 = _cfg_rd32(r1);
    r0 = __h18_call_00227fe0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x14u), r0);
    r0 = 0x435d18u;
    r1 = 0x1u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002282a0(r0, r1, r2, r3);
    r1 = 0x435d18u;
    r12 = (r0) + (r10);
    _cfg_wr32((sp + 0xcu), r12);
    r0 = _cfg_rd32(r1);
    r0 = __h18_call_00227f50(r0, r1, r2, r3);
    r1 = 0x435d18u;
    lr = (r0) + (r10);
    _cfg_wr32(sp, lr);
    r0 = _cfg_rd32(r1);
    r0 = __h18_call_00228244(r0, r1, r2, r3);
    r12 = (r0) + (r10);
    r0 = 0x435d18u;
    _cfg_wr32((sp + 0x8u), r12);
    r1 = _cfg_rd32((sp + 0x128u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00227f04(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x12cu));
    s[0] = _cfg_rd32((sp + 0x4u));
    s[2] = _cfg_rd32((sp + 0x10u));
    r2 = (r0) + (r1);
    r1 = _cfg_rd32((sp + 0x10cu));
    r0 = 0x1u;
    r3 = _cfg_rd16((r1 + 0xd4u));
    _cfg_wr32((sp + 0x44u), s[0]);
    r1 = 0x0u;
    s[0] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_rd32(sp);
    r12 = _cfg_rd32((sp + 0x1cu));
    { u32 _a = (sp + 0x48u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    lr = _cfg_rd32((sp + 0x14u));
    _cfg_wr32((sp + 0x50u), s[2]);
    _cfg_wr32((sp + 0x34u), s[1]);
    _cfg_wr32((sp + 0x38u), s[0]);
    _cfg_wr32((sp + 0x3cu), lr);
    lr = r2;
    r2 = _cfg_rd32((sp + 0x154u));
    _cfg_wr32((sp + 0x40u), r12);
    r12 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (sp) + (0x24u);
    if (Z) { r2 = 0x2u; }
    if (!Z) { r2 = 0x0u; }
    r1 = 0x1u;
    _cfg_wr32((sp + 0x30u), r12);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, lr);
    }
    r0 = (sp) + (0x18u);
    r2 = _cfg_rd32((sp + 0xc8u));
    s[0] = _cfg_rd32((sp + 0x80u));
    r1 = 0x0u;
    _cfg_wr32((sp + 0x14u), s[0]);
    _cfg_wr32((sp + 0x20u), r2);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    s[0] = r3;
    r0 = _cfg_rd32(r4);
    r3 = 0x1fc0u;
    r2 = 0x1b6u;
    r12 = r0;
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r3 = _cfg_rd32((r3 + r12));
    r0 = _cfg_rd32(r0);
    r12 = _cfg_rd32((sp + 0x110u));
    r1 = (~(0x0u));
    r12 = _cfg_rd16s((r0 + r12));
    lr = (r12) + ((r12 << 4u));
    r12 = (lr) + ((r12 << 6u));
    r2 = (r2) + ((r12 << 3u));
    r2 = _cfg_rd16s((r3 + r2));
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0x4u), r8);
    _cfg_wr32((sp + 0xcu), s[0]);
    _cfg_wr32(sp, r7);
    r1 = _cfg_rd32((sp + 0xb4u));
    _cfg_wr32((sp + 0x10u), r2);
    r3 = _cfg_rd32((sp + 0x84u));
    r2 = (r0) + ((r1 << 2u));
    r1 = r6;
    r0 = 0x0u;
    r0 = __h18_call_002553ec(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = r7;
    r1 = 0x2u;
    r0 = r9;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003ce168; }
    r0 = 0x3u;
    _cfg_wr32((sp + 0xcu), r0);
    r0 = r4;
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r12 = r0;
    r0 = 0x0u;
    r2 = 0x85u;
    r8 = r0;
L_003ce0c0:;
    r1 = (r12) + ((r0 << 3u));
    lr = _cfg_rd32((r1 + 0x5a8u));
    (void)_cfg_sub_f(lr, r9, N, Z, C, V);
    if (!Z) { goto L_003ce0ec; }
    lr = _cfg_rd32((r1 + 0x5acu));
    r3 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(lr, r3, N, Z, C, V);
    if (!Z) { goto L_003ce0ec; }
    lr = (~(0x0u));
    _cfg_wr32((r1 + 0x5a8u), lr);
    r1 = (r1 + 0x5a8u);
    _cfg_wr32((r1 + 0x4u), r8);
L_003ce0ec:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    if (!Z) { goto L_003ce0c0; }
    r0 = 0x2u;
    _cfg_wr32((sp + 0xcu), r0);
    r0 = r4;
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x0u;
L_003ce110:;
    r2 = (r1) + ((r0 << 3u));
    r3 = _cfg_rd32((r2 + 0x5a8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003ce15c; }
    goto L_003ce150;
L_003ce150:;
    r3 = _cfg_rd32((r2 + 0x5acu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ce194; }
L_003ce15c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x85u, N, Z, C, V);
    if (N != V) { goto L_003ce110; }
L_003ce168:;
    r0 = _cfg_rd32((sp + 0x104u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003ce1ec; }
    r2 = r9;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_00229aa8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ce1a8; }
    goto L_003ce1ec;
L_003ce194:;
    r0 = (r1) + ((r0 << 3u));
    _cfg_wr32((r0 + 0x5a8u), r9);
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((r2 + 0x5acu), r0);
    goto L_003ce168;
L_003ce1a8:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((sp + 0x56u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (Z) { goto L_003ce1ec; }
    r0 = 0x435d18u;
    r1 = _cfg_rd32((sp + 0x128u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00227f04(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x12cu));
    r2 = 0x1u;
    _cfg_wr32(sp, r2);
    r0 = (r0) + (r1);
    r3 = 0x20u;
    r2 = 0x0u;
    r1 = r6;
    r0 = __h18_call_00229bd0(r0, r1, r2, r3);
L_003ce1ec:;
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00228244(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r6 + 0x1cu));
    r1 = (r1) + (r10);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { r1 = r0; }
    _cfg_wr32((r6 + 0x1cu), r1);
    r0 = _cfg_rd32((sp + 0xd8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ce398; }
    r0 = _cfg_rd32(r0);
    r0 = (r0) & (0x2u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003ce398; }
    r0 = __h18_call_003c85dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ce398; }
    r0 = (r7) * (r0);
    r1 = 0x51eb851fu;
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r0 = (r0 >> 5u);
    _cfg_wr32((sp + 0xa0u), r0);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    /* nop/hint */
    if (Z) { goto L_003ce398; }
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd16s((r7 + 0x8u));
    r8 = 0x435d18u;
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0x298u);
    r2 = (r0) + ((r0 << 2u));
    r1 = _cfg_rd32(r1);
    r0 = (r2) + ((r0 << 6u));
    r2 = (r1) + ((r0 << 2u));
    _cfg_wr32((sp + 0x98u), r2);
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_003dccfc(r0, r1, r2, r3);
    r3 = (r0) + (r10);
    _cfg_wr32((sp + 0x14u), r3);
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_00227fe0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32(r8);
    r1 = 0x1u;
    r0 = __h18_call_002282a0(r0, r1, r2, r3);
    r12 = (r0) + (r10);
    _cfg_wr32((sp + 0x8u), r12);
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_00227f50(r0, r1, r2, r3);
    r0 = (r0) + (r10);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_00228244(r0, r1, r2, r3);
    r3 = (r0) + (r10);
    _cfg_wr32(sp, r3);
    r0 = _cfg_rd32(r8);
    r1 = 0x0u;
    r0 = __h18_call_00227f04(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x12cu));
    r2 = _cfg_rd32((sp + 0x98u));
    r8 = (r0) + (r1);
    r1 = _cfg_rd16s((r2 + 0x62u));
    r0 = (r1) + ((r1 << 2u));
    r1 = (r6) + ((r0 << 1u));
    r1 = (r1) + (0x900u);
    r0 = 0x1u;
    lr = _cfg_rd16((r1 + 0xd4u));
    r1 = 0x0u;
    { u32 _a = (sp + 0x48u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x44u), r1);
    _cfg_wr32((sp + 0x50u), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    r12 = _cfg_rd32((sp + 0x14u));
    { u32 _a = (sp + 0xcu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((sp + 0x38u), r0);
    r0 = (sp) + (0x3cu);
    _cfg_wr32((sp + 0x34u), r3);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = (sp) + (0x24u);
    r3 = _cfg_rd32(sp);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x30u), r3);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r8);
    }
    r0 = (~(0x0u));
    _cfg_wr32((sp + 0x14u), r1);
    _cfg_wr32((sp + 0x18u), r1);
    _cfg_wr32((sp + 0x1cu), r1);
    _cfg_wr32((sp + 0x20u), r1);
    r1 = 0x1b6u;
    r2 = (sp) + (0x8u);
    r3 = 0x0u;
    r1 = _cfg_rd16s((r1 + r7));
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x10u), r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, lr);
    }
    r1 = r6;
    r0 = _cfg_rd32((sp + 0xa0u));
    r2 = _cfg_rd32((sp + 0x98u));
    _cfg_wr32(sp, r0);
    r0 = r3;
    r0 = __h18_call_002553ec(r0, r1, r2, r3);
L_003ce398:;
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_003ce470; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((sp + 0xb4u));
    r0 = (r1) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (Z) { goto L_003ce408; }
    s[1] = s[19];
    s[0] = s[18];
    r2 = r9;
    r1 = r6;
    r0 = r4;
    s[2] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    r7 = s[0];
    (void)_cfg_sub_f(r7, 0x3u, N, Z, C, V);
    if (N != V) { r7 = 0x3u; }
    _cfg_wr32(sp, r7);
    r3 = _cfg_rd32((sp + 0x78u));
    _cfg_wr32((sp + 0x4u), r7);
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x78u));
    r0 = (r0) + (r7);
L_003ce404:;
    _cfg_wr32((sp + 0x78u), r0);
L_003ce408:;
    r0 = _cfg_rd32((sp + 0x94u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003ce424; }
    r0 = _cfg_rd32((sp + 0xb0u));
    r1 = _cfg_rd32((sp + 0x94u));
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0xb0u), r0);
L_003ce424:;
    r0 = _cfg_rd32((sp + 0x7cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003ce440; }
    r0 = _cfg_rd32((sp + 0x88u));
    r1 = _cfg_rd32((sp + 0x7cu));
    r0 = (r0) + (r1);
    _cfg_wr32((sp + 0x88u), r0);
L_003ce440:;
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_003ce668; }
    r0 = _cfg_rd16s((sp + 0x58u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    r0 = _cfg_rd32((sp + 0x124u));
    if (Z) { r1 = 0x1u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ce654; }
    goto L_003ce51c;
L_003ce470:;
    r0 = 0x435d18u;
    r1 = _cfg_rd32((sp + 0x128u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00227f04(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r2 = _cfg_rd32((sp + 0xb4u));
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0x298u);
    r1 = _cfg_rd32(r1);
    r1 = _cfg_add_f(r1, (r2 << 2u), N, Z, C, V);
    if (Z) { goto L_003ce4b4; }
    r1 = _cfg_rd32((r1 + 0x5cu));
    r2 = _cfg_rd32((sp + 0x78u));
    r0 = (r0) + (r1);
    r2 = (r2) + (r10);
    r0 = (r0) + (r2);
    r0 = (r0) + (0xau);
L_003ce4b4:;
    r1 = 0x14u;
    r3 = r0;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    r2 = r9;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    r2 = _cfg_rd32(r4);
    r0 = _cfg_rd32((sp + 0x10cu));
    r2 = (r2) + (0x4400u);
    r2 = (r2) + (0xa8u);
    r0 = _cfg_rd16((r0 + 0xd4u));
    r2 = _cfg_rd32(r2);
    r1 = (0x0u) - (r0);
    _cfg_logic_f((r2) & (0x4u), N, Z);
    if (Z) { goto L_003ce504; }
L_003ce4f8:;
    r0 = _cfg_rd32((sp + 0x78u));
    r0 = (r0) + (0xfu);
    goto L_003ce404;
L_003ce504:;
    r0 = (r0) + (r1);
    r1 = _cfg_rd32((sp + 0x10cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    _cfg_wr16((r1 + 0xd4u), r0);
    goto L_003ce4f8;
L_003ce51c:;
    r0 = _cfg_rd32((sp + 0x94u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd32((sp + 0x7cu)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z && (N == V)) { goto L_003ce654; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x9cu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_003ce654; }
    r0 = _cfg_rd32((sp + 0x104u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0xf4u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_003ce654; }
    r0 = _cfg_rd32((sp + 0x154u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_003ce654; }
    r8 = 0x435d18u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002282a0(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_003ce5ec; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r8);
    if (!Z) { r7 = 0x0u; }
    r0 = __h18_call_00282c0c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x198u));
    r3 = _cfg_rd32((sp + 0x90u));
    r2 = 0x3u;
    _cfg_wr32(sp, r2);
    r1 = (r1) + (r3);
    r2 = r6;
    r1 = (r0) * (r1);
    r0 = _cfg_rd32(r4);
    r7 = (r7) + (r1);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((sp + 0xb4u));
    r3 = (r1) + ((r0 << 2u));
    r1 = 0x0u;
    r0 = r7;
    r0 = __h18_call_002461ec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x1cu));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (N == V) { r7 = r0; }
    _cfg_wr32((r6 + 0x1cu), r7);
L_003ce5ec:;
    r0 = 0x4u;
    _cfg_wr32((sp + 0x84u), r0);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((sp + 0x188u));
    r2 = 0x0u;
    r0 = __h18_call_0022aa5c(r0, r1, r2, r3);
    r0 = r4;
    r7 = 0x1u;
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x0u;
L_003ce618:;
    r2 = (r1) + ((r0 << 3u));
    r3 = _cfg_rd32((r2 + 0x5a8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003ce634; }
    r3 = _cfg_rd32((r2 + 0x5acu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ce644; }
L_003ce634:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x85u, N, Z, C, V);
    if (N != V) { goto L_003ce618; }
    goto L_003ce668;
L_003ce644:;
    r0 = (r1) + ((r0 << 3u));
    _cfg_wr32((r0 + 0x5a8u), r9);
    _cfg_wr32((r2 + 0x5acu), r7);
    goto L_003ce668;
L_003ce654:;
    r0 = _cfg_rd32((sp + 0x90u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r11, N, Z, C, V);
    _cfg_wr32((sp + 0x90u), r0);
    if (N != V) { goto L_003cd318; }
L_003ce668:;
    r0 = _cfg_rd32((sp + 0x108u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x84u));
    if (Z) { goto L_003ce688; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_003ce698; }
    goto L_003ce6c4;
L_003ce688:;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x108u)); }
    if (!Z) { _cfg_wr32((sp + 0x84u), r0); }
    if (Z) { goto L_003ce6c4; }
L_003ce698:;
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x188u));
    r1 = _cfg_rd32((sp + 0x154u));
    r0 = __h18_call_0022899c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ce6c4; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((sp + 0x188u));
    r2 = 0x1u;
    r0 = __h18_call_0022aa5c(r0, r1, r2, r3);
L_003ce6c4:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xacu);
    r1 = _cfg_rd32(r0);
    r1 = (r1) & (0x1u);
    r0 = r1; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003ce70c; }
    r0 = _cfg_rd32((sp + 0x188u));
    r1 = _cfg_rd32((sp + 0x154u));
    r2 = _cfg_rd32((sp + 0x84u));
    r0 = __h18_call_0022899c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ce70c; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((sp + 0x188u));
    r2 = 0x1u;
    r0 = __h18_call_0022aa5c(r0, r1, r2, r3);
L_003ce70c:;
    r0 = _cfg_rd32((sp + 0x84u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0xe8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = _cfg_rd8((r0 + 0x44u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003ce738; }
    r2 = 0x3u;
    r1 = r9;
    r0 = r4;
    r0 = __h18_call_0023c794(r0, r1, r2, r3);
L_003ce738:;
    r2 = _cfg_rd32((r6 + 0x588u));
    r1 = _cfg_rd32((sp + 0xbcu));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = (r1) + (r2);
    _cfg_wr32((r6 + 0x588u), r1);
    r1 = _cfg_rd32((r6 + 0x58cu));
    r2 = _cfg_rd32((sp + 0xc0u));
    r11 = _cfg_rd32((sp + 0x78u));
    r1 = (r1) + (r2);
    _cfg_wr32((r6 + 0x58cu), r1);
    if (!Z) { goto L_003ceb98; }
    r0 = _cfg_rd32((sp + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd32((sp + 0x88u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { r0 = _cfg_rd32((sp + 0x9cu)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003ce8b4; }
    r0 = _cfg_rd32((sp + 0xb0u));
    r8 = 0x435d18u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (~(0x0u)); }
    if (N != V) { _cfg_wr32((sp + 0xb0u), r0); }
    r0 = _cfg_rd32((sp + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (~(0x0u)); }
    if (N != V) { _cfg_wr32((sp + 0x88u), r0); }
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_00282c0c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x198u));
    r7 = (r0) * (r1);
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_00227fe0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32(r8);
    r1 = 0x1u;
    r0 = __h18_call_002282a0(r0, r1, r2, r3);
    r10 = (r0) + (r7);
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_00227f50(r0, r1, r2, r3);
    r3 = _cfg_rd32((sp + 0x4u));
    r1 = r0;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x18u), r3);
    r3 = _cfg_rd32((sp + 0x88u));
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x20u), r0);
    r0 = _cfg_rd32((sp + 0x9cu));
    r2 = (r1) + (r7);
    _cfg_wr32((sp + 0x14u), r10);
    r1 = (~(0x0u));
    r10 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0x4u), r3);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = (r9) + ((r9 << 2u));
    r0 = _cfg_rd32((sp + 0xb0u));
    r1 = (r1) + ((r9 << 6u));
    r3 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r0 = _cfg_rd32(r0);
    r2 = (r0) + ((r1 << 2u));
    r1 = r6;
    r0 = r3;
    r0 = __h18_call_0027e1a0(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003ce868; }
    r3 = r0;
    r2 = r9;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_0023c22c(r0, r1, r2, r3);
L_003ce868:;
    r0 = 0xfu;
    r1 = 0x14u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd32((sp + 0x78u));
    r2 = r9;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    r1 = 0x1u;
    r0 = __h18_call_002282a0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = (r0) + (r7);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { r0 = r1; }
    _cfg_wr32((r6 + 0x1cu), r0);
    r0 = _cfg_rd32((sp + 0x78u));
    r0 = (r0) + (0xfu);
    _cfg_wr32((sp + 0x78u), r0);
L_003ce8b4:;
    (void)_cfg_sub_f(r9, 0x6du, N, Z, C, V);
    if (N == V) { goto L_003ceb98; }
    r0 = _cfg_rd32((sp + 0xe8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x154u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_003ceb98; }
    r0 = _cfg_rd32((sp + 0xe8u));
    r1 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (Z) { goto L_003ce910; }
    r1 = _cfg_rd8((r0 + 0x32u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ce910; }
    r1 = _cfg_rd8((r0 + 0x33u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd8((r0 + 0x34u)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_003ce910; }
    r0 = _cfg_rd8((r0 + 0x35u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003ceb98; }
L_003ce910:;
    r8 = 0x435d18u;
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_00227fe0(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_00227f50(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x78u));
    r7 = (r0) + (r1);
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_00227f50(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x78u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r10);
    }
    r1 = (r9) + ((r9 << 2u));
    r12 = (r0) + (r2);
    r0 = _cfg_rd32(r4);
    r1 = (r1) + ((r9 << 6u));
    r2 = _cfg_rd32((sp + 0x158u));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r0 = _cfg_rd32(r0);
    r3 = (r0) + ((r1 << 2u));
    r1 = r6;
    r0 = r12;
    r0 = __h18_call_003ddc80(r0, r1, r2, r3);
    r1 = 0xfu;
    r0 = 0xau;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd32((sp + 0x78u));
    r2 = r9;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = r9;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r8 = _cfg_rd32((sp + 0xe8u));
    r10 = r0;
    r0 = _cfg_rd8((r8 + 0x23u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_003ceb24; }
    r1 = _cfg_rd8s((r8 + 0x32u));
    r0 = 0x1u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x7u; }
    if (Z) { goto L_003cea14; }
    if (N != V) { goto L_003ce9ec; }
    r0 = __h18_call_0023de58(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0x7u;
    r0 = r9;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cea10; }
    goto L_003ceb24;
L_003ce9ec:;
    /* nop/hint */
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0x7u;
    r0 = r9;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003ceb24; }
L_003cea10:;
    r0 = 0x0u;
L_003cea14:;
    r1 = _cfg_rd8s((r8 + 0x33u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xau; }
    if (Z) { goto L_003cea74; }
    if (Z || (N != V)) { goto L_003cea4c; }
    r0 = __h18_call_0023de58(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0xau;
    r0 = r9;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cea70; }
    goto L_003ceb24;
L_003cea4c:;
    /* nop/hint */
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0xau;
    r0 = r9;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003ceb24; }
L_003cea70:;
    r0 = 0x0u;
L_003cea74:;
    r1 = _cfg_rd8s((r8 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xbu; }
    if (Z) { goto L_003cead4; }
    if (Z || (N != V)) { goto L_003ceaac; }
    r0 = __h18_call_0023de58(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0xbu;
    r0 = r9;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003ceb24; }
    goto L_003ceadc;
L_003ceaac:;
    /* nop/hint */
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0xbu;
    r0 = r9;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003ceb24; }
    goto L_003ceadc;
L_003cead4:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ceb24; }
L_003ceadc:;
    r2 = 0x3u;
    r1 = r9;
    r0 = r4;
    r0 = __h18_call_0023c794(r0, r1, r2, r3);
    r2 = 0x2u;
    r1 = r9;
    r0 = r4;
    r0 = __h18_call_00228ac4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ceb24; }
    r0 = _cfg_rd32(r10);
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_003ceb24; }
    r2 = 0x2u;
    r1 = r9;
    r0 = r4;
    r0 = __h18_call_0023c794(r0, r1, r2, r3);
L_003ceb24:;
    r0 = _cfg_rd32((sp + 0x158u));
    r0 = __h18_call_0023c7e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ceb64; }
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003ceb64; }
    r0 = _cfg_rd32(r10);
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_003ceb64; }
    r2 = 0x3u;
    r1 = r9;
    r0 = r4;
    r0 = __h18_call_0023c794(r0, r1, r2, r3);
L_003ceb64:;
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00227f50(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + 0x78u));
    r1 = r0;
    r0 = _cfg_rd32((r6 + 0x1cu));
    r1 = (r1) + (r2);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r0 = r1; }
    _cfg_wr32((r6 + 0x1cu), r0);
    r0 = _cfg_rd32((sp + 0x78u));
    r0 = (r0) + (0xau);
    _cfg_wr32((sp + 0x78u), r0);
L_003ceb98:;
    r0 = _cfg_rd32((sp + 0x188u));
    r1 = 0x60u;
    r2 = (r0) + ((r0 << 2u));
    r2 = (r2) + ((r0 << 6u));
    r0 = _cfg_rd32((sp + 0xd4u));
    _cfg_wr32((sp + 0x2cu), r2);
    r8 = (r1) + ((r2 << 2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd32((sp + 0xe0u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003ced6c; }
    r0 = _cfg_rd32((sp + 0xecu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ced6c; }
    r0 = _cfg_rd32((sp + 0xd4u));
    r7 = 0xau;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r11) + (0x5u);
    _cfg_wr32((sp + 0x28u), r0);
    if (Z || (N != V)) { r0 = (~(0x0u)); }
    if (Z || (N != V)) { _cfg_wr32((sp + 0xd4u), r0); }
    r0 = _cfg_rd32((sp + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = (~(0x0u)); }
    if (Z || (N != V)) { _cfg_wr32((sp + 0xe0u), r0); }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    if (!Z) { r7 = 0x0u; }
    r1 = r0;
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd16s((r0 + r8));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003cec70; }
    r1 = (r1) + (0x1fc0u);
    r3 = (r0) + ((r0 << 4u));
    r2 = _cfg_rd32(r1);
    r1 = 0x1c6u;
    r0 = (r3) + ((r0 << 6u));
    r0 = (r1) + ((r0 << 3u));
    r0 = _cfg_rd16((r2 + r0));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_003cec70; }
    r0 = _cfg_rd32((sp + 0xd4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x1u; }
    if (!Z && (N == V)) { _cfg_wr32((sp + 0xd4u), r0); }
    r0 = _cfg_rd32((sp + 0xe0u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x1u; }
    if (!Z && (N == V)) { _cfg_wr32((sp + 0xe0u), r0); }
L_003cec70:;
    r11 = 0x435d18u;
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_00227fe0(r0, r1, r2, r3);
    r1 = (r0) + (r7);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32(r11);
    r1 = 0x1u;
    r0 = __h18_call_002282a0(r0, r1, r2, r3);
    r10 = (r0) + (r7);
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_00227f50(r0, r1, r2, r3);
    r1 = r0;
    r2 = (r1) + (r7);
    r1 = _cfg_rd32(sp);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x14u), r10);
    _cfg_wr32((sp + 0x18u), r1);
    r3 = _cfg_rd32((sp + 0xe0u));
    r1 = (~(0x0u));
    r10 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0x4u), r3);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = 0x2u;
    r0 = _cfg_rd32((sp + 0xd4u));
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((sp + 0x78u));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r12 = (r1) + (r7);
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = _cfg_rd32(r0);
    r2 = (r0) + ((r1 << 2u));
    r1 = r6;
    r0 = r12;
    r0 = __h18_call_0027e1a0(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xd4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003ced2c; }
    r3 = r0;
    r2 = _cfg_rd32((sp + 0x188u));
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_0023c22c(r0, r1, r2, r3);
L_003ced2c:;
    r0 = 0xfu;
    r1 = 0x14u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = _cfg_rd32((sp + 0x188u));
    r3 = _cfg_rd32((sp + 0x28u));
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    r0 = _cfg_rd32(r11);
    r1 = 0x1u;
    r0 = __h18_call_002282a0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = (r0) + (r7);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { r0 = r1; }
    _cfg_wr32((r6 + 0x1cu), r0);
L_003ced6c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003cee40; }
    r0 = _cfg_rd32((sp + 0xdcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cee40; }
    r0 = _cfg_rd32((r6 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003cee40; }
    r2 = _cfg_rd32((sp + 0x188u));
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_00229aa8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003cee2c; }
    r0 = _cfg_rd32(r4);
    r1 = r9;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r1 = 0x1c6u;
    r1 = _cfg_rd16((r1 + r0));
    _cfg_logic_f((r1) & (0x1c0u), N, Z);
    if (!Z) { goto L_003cee2c; }
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003cede0; }
    r0 = __h18_call_0023de18(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003cee2c; }
L_003cede0:;
    r0 = r9;
    r0 = __h18_call_003bd34c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cee2c; }
    r7 = _cfg_rd32(r4);
    r1 = 0x1e98u;
    r3 = (r9) + ((r9 << 2u));
    r2 = (r3) + ((r9 << 6u));
    r12 = 0x60u;
    r1 = _cfg_rd32((r1 + r7));
    r2 = (r12) + ((r2 << 2u));
    r12 = 0x4u;
    r3 = _cfg_rd16s((r1 + r8));
    r2 = _cfg_rd16s((r1 + r2));
    _cfg_wr32(sp, r0);
    r1 = r12;
    r0 = r7;
    r0 = __h18_call_0023c2b0(r0, r1, r2, r3);
L_003cee2c:;
    r3 = _cfg_rd32((sp + 0x188u));
    r2 = r9;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_003d0cf4(r0, r1, r2, r3);
L_003cee40:;
    (void)_cfg_sub_f(r9, 0x6du, N, Z, C, V);
    if (N != V) { r0 = r9; }
    if (N != V) { r0 = __h18_call_00227eac(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003cef34; }
    r0 = 0x435d18u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00227f04(r0, r1, r2, r3);
    r1 = 0x0u;
    r3 = r0;
    _cfg_wr32(sp, r1);
    r2 = r9;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_00227df4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = 0x1e98u;
    r2 = (r9) + ((r9 << 2u));
    r5 = (r2) + ((r9 << 6u));
    r1 = 0x60u;
    r3 = _cfg_rd32((r3 + r0));
    r1 = (r1) + ((r5 << 2u));
    r2 = 0x1fc0u;
    r1 = _cfg_rd16s((r3 + r1));
    r2 = _cfg_rd32((r2 + r0));
    r3 = (r1) + ((r1 << 4u));
    r7 = (r3) + ((r1 << 6u));
    r1 = _cfg_rd32((r2 + (r7 << 3u)));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (Z) { goto L_003ceee8; }
    r2 = _cfg_rd32((r0 + 0xb8u));
    r1 = 0xdu;
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_003cef80; }
L_003ceed0:;
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32((r0 + 0xb8u));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((sp + 0x80u)); }
    if (Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { _cfg_wr32((r0 + 0x88u), r1); }
L_003ceee8:;
    r0 = _cfg_rd32(r4);
    r8 = 0x435d48u;
    r2 = 0x1u;
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r0 = _cfg_rd32(r0);
    r1 = (r0) + ((r5 << 2u));
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_0027e658(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    if (Z) { goto L_003cef94; }
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r1 = (r0) + ((r5 << 2u));
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_0027e658(r0, r1, r2, r3);
L_003cef34:;
    r0 = _cfg_rd32((sp + 0x154u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cefb0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003cf034; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003cf06c; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003cefe8; }
    r0 = _cfg_rd32((sp + 0xacu));
    r1 = _cfg_rd32((sp + 0xa4u));
    r0 = __h18_call_00227dc4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r6 + 0x10u));
    if (Z) { goto L_003cf0a4; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (N != V) { goto L_003cf0b0; }
    goto L_003cefe4;
L_003cef80:;
    r2 = _cfg_rd32((sp + 0x154u));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x88u), r1); }
    if (!Z) { goto L_003ceed0; }
    goto L_003ceee8;
L_003cef94:;
    r0 = (r0) + (0x1fc0u);
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + (r7 << 3u)));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r6 + 0x59cu), r0); }
    goto L_003cef34;
L_003cefb0:;
    r0 = _cfg_rd32((sp + 0x84u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003cefd4; case 1u: goto L_003ceff8; case 2u: goto L_003cf00c; case 3u: goto L_003cefd4; case 4u: goto L_003cf020; default: break; } }
    goto L_003cefe8;
L_003cefd4:;
    r0 = _cfg_rd32((r6 + 0x10u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003cf0b0; }
L_003cefe4:;
    _cfg_wr32((r6 + 0x10u), r0);
L_003cefe8:;
    sp = (sp) + (0x134u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    sp = (sp) + (0x18u);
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
L_003ceff8:;
    r0 = _cfg_rd32((r6 + 0x10u));
    r1 = 0x3u;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N == V) { goto L_003cefe4; }
    goto L_003cf0b0;
L_003cf00c:;
    r0 = _cfg_rd32((r6 + 0x10u));
    r1 = 0x2u;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (N == V) { goto L_003cefe4; }
    goto L_003cf0b0;
L_003cf020:;
    r0 = _cfg_rd32((r6 + 0x10u));
    r1 = 0x4u;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N == V) { goto L_003cefe4; }
    goto L_003cf0b0;
L_003cf034:;
    r0 = _cfg_rd32((sp + 0xacu));
    r1 = _cfg_rd32((sp + 0xa4u));
    r0 = __h18_call_00227dc4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r6 + 0x10u));
    if (Z) { goto L_003cf05c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (N == V) { goto L_003cefe4; }
    goto L_003cf0b0;
L_003cf05c:;
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    r1 = 0x7u;
    if (N == V) { goto L_003cefe4; }
    goto L_003cf0b0;
L_003cf06c:;
    r0 = _cfg_rd32((sp + 0xacu));
    r1 = _cfg_rd32((sp + 0xa4u));
    r0 = __h18_call_00227dc4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r6 + 0x10u));
    if (Z) { goto L_003cf094; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (N == V) { goto L_003cefe4; }
    goto L_003cf0b0;
L_003cf094:;
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    r1 = 0x8u;
    if (N == V) { goto L_003cefe4; }
    goto L_003cf0b0;
L_003cf0a4:;
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    r1 = 0x6u;
    if (N == V) { goto L_003cefe4; }
L_003cf0b0:;
    r0 = r1;
    goto L_003cefe4;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

s32 Btl_ActionCalc(BtlActionWork* action, void* btl_ctx) {
    // Public 2-arg wrapper kept for header compatibility (include/battle/btl_main.h);
    // the real game caller (0x003d4084) invokes __h18_lift_003cccd8 directly with r0..r3 + a4..a7.
    return static_cast<s32>(__h18_lift_003cccd8(static_cast<u32>(reinterpret_cast<uintptr_t>(action)), static_cast<u32>(reinterpret_cast<uintptr_t>(btl_ctx)), 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u));
}


#if 0 // Unverified behavioral draft; not byte-equivalent to the extracted function.
void Btl_CameraCalc(BtlCameraWork* camera, void* btl_ctx) {
    (void)btl_ctx;
    if (camera == nullptr) {
        return;
    }

    // Dynamic 3D Battle Camera Controller:
    // 1. Manages smooth camera orbits and target transitions:
    //    - Neutral party wide-shot (overview of Flynn and summoned demons)
    //    - Actor command focus (close-up on current demon preparing attack)
    //    - Action impact tracking (zooms towards targeted enemy demon slot)
    //    - Critical hit cut-in shake and Dutch angle perspective tilts
    // 2. Stereoscopic 3D projection parameters:
    //    - Adjusts eye separation (stereo_separation) according to depth of active unit
    //    - Prevents stereoscopic divergence when demons are positioned close to viewport
}
#endif

// Exact ARMv6K instruction/literal words for 0x003d3dd4; readable draft is retained under #if 0.
// DECOMP_FUNC(0x003d3dd4, 6896)

// Lifted from 0x003d3dd4 (6896 B) via tools/h18_autolift_cfg.py (H18 v98-batch16).
// DECOMP_FUNC(0x003d3dd4, 6896)
extern "C" u32 __h18_lift_003d3dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Btl_CameraCalc");
extern "C" u32 __h18_lift_003d3dd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[1152];
    _cfg_zero_sp(sp_buf, 1152u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 1152));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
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
    r5 = r1;
    r11 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x400u);
    r0 = _cfg_rd32((r1 + 0x28u));
    sp = (sp) - (0xc4u);
    r0 = (r0) + (0x100u);
    r1 = _cfg_rd16((r0 + 0x4cu));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003d3e40; }
    r0 = _cfg_rd16s((r0 + 0x4eu));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d3e40; }
    r0 = _cfg_rd8((r0 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d3e40; }
    r0 = _cfg_rd32(r11);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { r0 = _cfg_rd32(r5); }
    if (!Z) { r0 = (r0) | (0x80u); }
    if (Z) { goto L_003d3fb0; }
L_003d3e3c:;
    _cfg_wr32(r5, r0);
L_003d3e40:;
    r6 = 0x435d18u;
    r4 = 0x0u;
    _cfg_wr32((sp + 0x4b4u), r4);
    _cfg_wr32((sp + 0x20u), r5);
    r0 = _cfg_rd32(r6);
    _cfg_wr32((sp + 0x34u), r4);
    r9 = r4;
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0xfcu);
    r7 = _cfg_rd32(r0);
    _cfg_wr32((r5 + 0x10u), r4);
    _cfg_wr32((r5 + 0x18u), r4);
    r0 = _cfg_rd32(r11);
    r0 = (r0) + (0x4800u);
    r0 = (r0) + (0xb8u);
    _cfg_wr32(r0, r4);
    r0 = _cfg_rd32((r5 + 0x28u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16s((r0 + 0x4cu));
    _cfg_wr32((sp + 0x4a4u), r0);
    r1 = _cfg_rd32(r11);
    r2 = _cfg_rd32((r5 + 0x20u));
    r0 = (sp) + (0x54u);
    r0 = __h18_call_002475e4(r0, r1, r2, r3);
    r0 = _cfg_rd16s((sp + 0x6au));
    _cfg_wr32((sp + 0x4a0u), r0);
    r0 = _cfg_rd16s((sp + 0x6cu));
    _cfg_wr32((sp + 0x38u), r0);
    r0 = _cfg_rd16s((sp + 0x6eu));
    _cfg_wr32((sp + 0x4a8u), r0);
    r0 = _cfg_rd16s((sp + 0x54u));
    _cfg_wr32((sp + 0x4cu), r0);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x50u), r0);
    _cfg_wr32((sp + 0x4acu), r4);
    _cfg_wr32((sp + 0x4b0u), r0);
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1080u), N, Z);
    if (Z) { goto L_003d3eec; }
    r0 = __h18_call_00248728(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_0029cee4(r0, r1, r2, r3); }
L_003d3eec:;
    r2 = (sp) + (0x78u);
    r1 = r5;
    r0 = r11;
    r0 = __h18_call_003cf724(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x30u), r0);
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002277fc(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x1cu), r0);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x24u), r0);
    _cfg_wr32((sp + 0x4b8u), r0);
L_003d3f1c:;
    r1 = _cfg_rd32((sp + 0x4b8u));
    r0 = (sp) + (0x78u);
    r10 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd16s(r10);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d47e0; }
    r4 = _cfg_rd32((sp + 0x4b4u));
    _cfg_wr32((sp + 0x30u), r4);
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x24u), r0);
    r3 = _cfg_rd32(r5);
    r0 = 0x0u;
    _cfg_wr8((sp + 0x4bcu), r0);
    r2 = _cfg_rd16s(r10);
    r3 = (r3) & (0x8000u);
    r1 = (sp) + (0x400u);
    r1 = (r1) + (0xbcu);
    r3 = (r3 >> 15u);
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = _cfg_rd32((r5 + 0x28u));
    r1 = _cfg_rd32((r5 + 0x24u));
    r2 = 0x14cu;
    r2 = _cfg_rd16s((r0 + r2));
    r3 = _cfg_rd16s((r1 + 0x62u));
    r0 = _cfg_rd32((sp + 0x4a0u));
    r1 = _cfg_rd32((sp + 0x38u));
    r0 = __h18_call_002283b4(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r5 + 0x30u));
    _cfg_wr32((sp + 0x28u), r1);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_003d3fc4; }
L_003d3fa4:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003d3fec; }
    goto L_003d3fdc;
L_003d3fb0:;
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (!Z) { r0 = _cfg_rd32(r5); }
    if (!Z) { r0 = (r0) | (0x1000u); }
    if (Z) { goto L_003d3e40; }
    goto L_003d3e3c;
L_003d3fc4:;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V); }
    if (Z) { r0 = 0x3u; }
    if (Z) { _cfg_wr32((sp + 0x28u), r0); }
    if (!Z) { goto L_003d3fa4; }
    goto L_003d3fec;
L_003d3fdc:;
    r0 = _cfg_rd8((sp + 0x4bcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr32((sp + 0x4b0u), r0); }
L_003d3fec:;
    r0 = _cfg_rd32((sp + 0x28u));
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003d4040; case 1u: goto L_003d4040; case 2u: goto L_003d4040; case 3u: goto L_003d4040; case 4u: goto L_003d456c; case 5u: goto L_003d4094; case 6u: goto L_003d41e0; case 7u: goto L_003d4214; case 8u: goto L_003d456c; case 9u: goto L_003d42d8; case 10u: goto L_003d456c; case 11u: goto L_003d431c; case 12u: goto L_003d4374; case 13u: goto L_003d43bc; case 14u: goto L_003d4478; case 15u: goto L_003d44a8; case 16u: goto L_003d450c; default: break; } }
    goto L_003d456c;
L_003d4040:;
    r0 = (sp) + (0x400u);
    r1 = _cfg_rd16s((r10 + 0x2u));
    r0 = (r0) + (0xacu);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = (sp) + (0x10u);
    s[0] = 0x3f800000u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r9);
    }
    r2 = _cfg_rd32((r5 + 0x24u));
    r3 = _cfg_rd16s(r10);
    r0 = _cfg_rd32((sp + 0x38u));
    r1 = _cfg_rd32((sp + 0x4a8u));
    r2 = _cfg_rd16s((r2 + 0x62u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r1 = r5;
    r2 = _cfg_rd32((sp + 0x28u));
    r3 = _cfg_rd32((sp + 0x4a0u));
    r0 = r11;
    r0 = __h18_lift_003cccd8(
        r0, r1, r2, r3,
        _cfg_rd32(sp + 0u), _cfg_rd32(sp + 4u), _cfg_rd32(sp + 8u), _cfg_rd32(sp + 12u),
        0u, 0u, 0u, 0u);
    /* nop/hint */
    /* nop/hint */
    goto L_003d456c;
L_003d4094:;
    r0 = _cfg_rd32((r5 + 0x24u));
    r8 = 0x435d18u;
    r1 = 0x1u;
    r0 = _cfg_rd16s((r0 + 0x62u));
    _cfg_wr32((sp + 0x18u), r0);
    r6 = _cfg_rd16s(r10);
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002282a0(r0, r1, r2, r3);
    r4 = (r4) + (r0);
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_00282c0c(r0, r1, r2, r3);
    r3 = _cfg_rd32((r5 + 0x598u));
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r3 = (r0) * (r9);
    if (!Z) { goto L_003d4100; }
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_00282c0c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r11);
    r3 = (r6) + ((r6 << 2u));
    r3 = (r3) + ((r6 << 6u));
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0x298u);
    r2 = 0x5cu;
    r1 = _cfg_rd32(r1);
    r2 = (r2) + ((r3 << 2u));
    r2 = _cfg_rd32((r1 + r2));
    r3 = (r0) + (r2);
L_003d4100:;
    r2 = 0x3u;
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32(r11);
    r0 = (r4) + (r3);
    r8 = r0;
    r1 = (r2) + (0x1c00u);
    r1 = (r1) + (0x298u);
    r2 = (r6) + ((r6 << 2u));
    r1 = _cfg_rd32(r1);
    r2 = (r2) + ((r6 << 6u));
    r3 = (r1) + ((r2 << 2u));
    r2 = r5;
    r1 = 0x0u;
    r0 = __h18_call_002461ec(r0, r1, r2, r3);
    r0 = _cfg_rd32(r11);
    r1 = _cfg_rd32((sp + 0x18u));
    r2 = 0x0u;
    r0 = __h18_call_0022aa5c(r0, r1, r2, r3);
    r3 = 0x14u;
    r2 = 0xau;
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = r4;
    r2 = r6;
    r1 = r5;
    r0 = r11;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r6;
    r0 = r11;
    r0 = __h18_call_00228ac4(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x18u));
    r1 = r6;
    r0 = __h18_call_00227dc4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r5 + 0x10u));
    if (Z) { goto L_003d41b8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (N != V) { r0 = r1; }
    _cfg_wr32((r5 + 0x10u), r0);
    r0 = _cfg_rd32((r5 + 0x1cu));
    r1 = r8;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_003d41d8; }
L_003d41b0:;
    r1 = r0;
    goto L_003d41d8;
L_003d41b8:;
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    r1 = 0x5u;
    if (N != V) { r0 = r1; }
    _cfg_wr32((r5 + 0x10u), r0);
    r0 = _cfg_rd32((r5 + 0x1cu));
    r1 = r8;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_003d41b0; }
L_003d41d8:;
    _cfg_wr32((r5 + 0x1cu), r1);
    goto L_003d456c;
L_003d41e0:;
    r1 = _cfg_rd32((sp + 0x34u));
    r0 = _cfg_rd16s(r10);
    _cfg_wr32((sp + 0x8u), r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = _cfg_rd32((r5 + 0x24u));
    r2 = _cfg_rd32((sp + 0x4a0u));
    r1 = r5;
    r3 = _cfg_rd16s((r0 + 0x62u));
    r0 = r11;
    r0 = __h18_call_003d1600(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d4268;
L_003d4214:;
    r6 = _cfg_rd16s(r10);
    r4 = _cfg_rd32((sp + 0x34u));
    r0 = _cfg_rd32(r11);
    r8 = r11;
    r1 = r6;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r2 = 0x435d18u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r2);
    r0 = __h18_call_00228338(r0, r1, r2, r3);
    r12 = r0;
    r0 = _cfg_rd32(sp);
    r2 = _cfg_rd32(r0);
    _cfg_logic_f((r2) & (0x8u), N, Z);
    if (Z) { goto L_003d427c; }
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_003d4268; }
    r2 = _cfg_rd32(sp);
    r0 = (r12) + (r4);
    r1 = r5;
    r0 = __h18_call_002465c0(r0, r1, r2, r3);
L_003d4268:;
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = (r0) + (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    _cfg_wr32((sp + 0x34u), r0);
    goto L_003d456c;
L_003d427c:;
    r2 = 0x3u;
    _cfg_wr32(sp, r2);
    r1 = _cfg_rd32(r8);
    r2 = (r6) + ((r6 << 2u));
    r2 = (r2) + ((r6 << 6u));
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0x298u);
    r0 = (r12) + (r4);
    r1 = _cfg_rd32(r1);
    r3 = (r1) + ((r2 << 2u));
    r2 = r5;
    r1 = 0x0u;
    r0 = __h18_call_002461ec(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r6;
    r0 = r8;
    r0 = __h18_call_00228ac4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = 0x5u;
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (N != V) { r0 = r1; }
    _cfg_wr32((r5 + 0x10u), r0);
    goto L_003d4268;
L_003d42d8:;
    r1 = _cfg_rd32(r11);
    r0 = 0x4u;
    _cfg_wr32((r1 + 0x88u), r0);
    r0 = _cfg_rd32(r5);
    r1 = r5;
    r0 = (r0) | (0x2000u);
    _cfg_wr32(r5, r0);
    r0 = 0x1u;
    r0 = __h18_call_00256ad8(r0, r1, r2, r3);
    r1 = r5;
    r0 = 0x0u;
    r0 = __h18_call_00256b04(r0, r1, r2, r3);
    r0 = 0x4342c8u;
    r1 = (~(0x0u));
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x760u), r1);
    goto L_003d456c;
L_003d431c:;
    r6 = _cfg_rd16s(r10);
    r0 = _cfg_rd32(r11);
    r1 = r6;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r2 = r0;
    r1 = r5;
    r0 = (r4) + (0x28u);
    r0 = __h18_call_002465c0(r0, r1, r2, r3);
    r0 = 0x1eu;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r4;
    r2 = r6;
    r1 = r5;
    r0 = r11;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d456c;
L_003d4374:;
    r0 = _cfg_rd32((sp + 0x4a0u));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d456c; }
    r0 = _cfg_rd8((r0 + 0x56u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x11u; }
    if (Z) { goto L_003d43b4; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x12u; }
    if (Z) { goto L_003d43b4; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x13u; }
    if (Z) { _cfg_wr32((r5 + 0x18u), r0); }
    goto L_003d456c;
L_003d43b4:;
    _cfg_wr32((r5 + 0x18u), r0);
    goto L_003d456c;
L_003d43bc:;
    r1 = _cfg_rd16s(r10);
    r0 = 0x435d18u;
    r4 = _cfg_rd32((sp + 0x4a0u));
    _cfg_wr32((sp + 0xcu), r1);
    r8 = r5;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002277fc(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = __h18_call_003bce40(r0, r1, r2, r3);
    r4 = r0;
    r2 = (0x0u) - (r4);
    r1 = r8;
    r0 = r6;
    r0 = __h18_call_003ddc4c(r0, r1, r2, r3);
    r1 = 0x14u;
    r0 = 0xau;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = _cfg_rd32((sp + 0xcu));
    r3 = r6;
    r1 = r8;
    r0 = r11;
    r0 = __h18_call_00229888(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d445c; }
    r1 = _cfg_rd32((sp + 0xcu));
    r2 = 0x3u;
    r0 = r11;
    r0 = __h18_call_00228ac4(r0, r1, r2, r3);
L_003d4434:;
    r0 = _cfg_rd32((r8 + 0x10u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = r1; }
    _cfg_wr32((r8 + 0x10u), r0);
    r4 = _cfg_rd32((r8 + 0x1cu));
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N == V) { r6 = r4; }
    _cfg_wr32((r8 + 0x1cu), r6);
    goto L_003d456c;
L_003d445c:;
    r1 = _cfg_rd32((sp + 0xcu));
    r2 = 0x2u;
    r0 = r11;
    r0 = __h18_call_00228ac4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d4434;
L_003d4478:;
    r1 = _cfg_rd32((r5 + 0x10u));
    r3 = r5;
    r2 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r1 = r2; }
    r0 = r4;
    _cfg_wr32((r3 + 0x10u), r1);
    r4 = _cfg_rd32((r3 + 0x1cu));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (N == V) { r0 = r4; }
    _cfg_wr32((r5 + 0x1cu), r0);
    goto L_003d456c;
L_003d44a8:;
    r0 = 0x435d18u;
    r6 = r5;
    r1 = 0x1u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002282a0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x10u));
    r2 = 0x0u;
    r12 = (r0) + (r4);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r1 = r2; }
    _cfg_wr32((r6 + 0x10u), r1);
    r0 = _cfg_rd32((r6 + 0x1cu));
    r3 = 0x1du;
    r1 = r6;
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    if (N != V) { r0 = r12; }
    _cfg_wr32((r6 + 0x1cu), r0);
    r0 = 0x0u;
    r2 = r0;
    _cfg_wr32(sp, r0);
    r0 = r12;
    r0 = __h18_call_00229bd0(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x50u), r0);
    goto L_003d456c;
L_003d450c:;
    r0 = _cfg_rd32((r5 + 0x24u));
    r6 = _cfg_rd16s((r0 + 0x62u));
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002277c4(r0, r1, r2, r3);
    r4 = (r4) + (r0);
    r8 = _cfg_rd32((sp + 0x4a0u));
    r0 = _cfg_rd32(r11);
    r1 = r6;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r6 = r0;
    r0 = r8;
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r3 = 0x0u;
    if (Z) { goto L_003d455c; }
    r0 = _cfg_rd8((r0 + 0x45u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { r3 = r0; }
L_003d455c:;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_003de0d0(r0, r1, r2, r3);
L_003d456c:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d4678; }
    r0 = _cfg_rd32((sp + 0x28u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { r6 = 0x0u; }
    if (Z) { goto L_003d46a8; }
L_003d4588:;
    r8 = 0x435d18u;
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002277fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_003d466c; }
    r0 = (r6) + ((r6 << 1u));
    r0 = (r0) + ((r6 << 3u));
    r0 = (r7) + ((r0 << 1u));
    r4 = _cfg_rd16((r0 + 0x6au));
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_00282c0c(r0, r1, r2, r3);
    r8 = (r0) * (r9);
    (void)_cfg_sub_f(r4, 0xdu, N, Z, C, V);
    if (!C) { switch (r4) { case 0u: goto L_003d45fc; case 1u: goto L_003d45fc; case 2u: goto L_003d45fc; case 3u: goto L_003d45fc; case 4u: goto L_003d45fc; case 5u: goto L_003d45fc; case 6u: goto L_003d466c; case 7u: goto L_003d466c; case 8u: goto L_003d466c; case 9u: goto L_003d466c; case 10u: goto L_003d466c; case 11u: goto L_003d466c; case 12u: goto L_003d45fc; default: break; } }
    goto L_003d466c;
L_003d45fc:;
    (void)_cfg_sub_f(r4, 0xcu, N, Z, C, V);
    if (!Z) { goto L_003d4630; }
    r1 = _cfg_rd16s(r10);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d4630; }
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d4630; }
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003d466c; }
L_003d4630:;
    r0 = (r6) + ((r6 << 1u));
    r0 = (r0) + ((r6 << 3u));
    r1 = 0x1u;
    r0 = (r7) + ((r0 << 1u));
    r3 = (r0) + (0x58u);
    r2 = _cfg_rd16((r0 + 0x6au));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r1 = _cfg_rd32((r5 + 0x24u));
    r0 = _cfg_rd16s((r0 + 0x68u));
    r3 = _cfg_rd16s(r10);
    r2 = _cfg_rd16s((r1 + 0x62u));
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = (r0) + (r8);
    r0 = __h18_call_00282a90(r0, r1, r2, r3);
L_003d466c:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003d4588; }
L_003d4678:;
    r0 = _cfg_rd32((sp + 0x28u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003d46a8; }
    r0 = _cfg_rd16((sp + 0x56u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_003d4698; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { goto L_003d46a8; }
L_003d4698:;
    r0 = _cfg_rd16s(r10);
    r2 = 0x0u;
    r1 = 0x14u;
    r0 = __h18_call_002553c0(r0, r1, r2, r3);
L_003d46a8:;
    r1 = _cfg_rd32((sp + 0x4b8u));
    r0 = (sp) + (0x78u);
    r8 = r11;
    { u32 _a = (sp + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd32(r11);
    r2 = _cfg_rd8((r3 + 0x80u));
    r2 = (r2) - (0x1u);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r2)));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr8((r3 + 0x80u), r2);
    r2 = _cfg_rd32(r11);
    if (!Z && (N == V)) { r1 = _cfg_rd8s((r2 + 0x81u)); }
    if (!Z && (N == V)) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003d47c8; }
    r1 = _cfg_rd32((r5 + 0x570u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { r10 = r4; }
    if (!Z) { goto L_003d47c8; }
L_003d46f4:;
    r6 = (r5) + (r4);
    r1 = _cfg_rd8((r6 + 0x38u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d4744; }
    r0 = _cfg_rd32(r8);
    r1 = (r4) + ((r4 << 4u));
    r1 = (r1) + ((r4 << 6u));
    r0 = (r0) + (0x1fc0u);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_003d4740; }
    r2 = r4;
    r1 = r5;
    r0 = r8;
    r0 = __h18_call_00229aa8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d4744; }
L_003d4740:;
    _cfg_wr8((r6 + 0x38u), r10);
L_003d4744:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003d46f4; }
    r0 = 0x0u;
    r1 = r0;
    r3 = 0x85u;
    r2 = (r5) + (0x38u);
    r4 = (sp) + (0x28cu);
L_003d4764:;
    { u32 _a = r2; u32 _wb = (r2 + 0x1u); r12 = _cfg_rd8(_a); r2 = _wb; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d4780; }
    r12 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x1u);
    _cfg_wr16(r12, r1);
    _cfg_wr16((r12 + 0x2u), r10);
L_003d4780:;
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_003d4764; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d47c8; }
    r0 = (r0) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0023ec3c(r0, r1, r2, r3);
    r3 = (r4) + ((r0 << 2u));
    { u32 _a = (sp + 0xcu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r12 = _cfg_rd16(r3);
    r2 = 0x1u;
    r0 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd16((r3 + 0x2u));
    r1 = (r1) + (0x1u);
    _cfg_wr16((r3 + 0x2u), r1);
    _cfg_wr16((r0 + 0x4u), r12);
    _cfg_wr16((r0 + 0x6u), r2);
L_003d47c8:;
    r0 = _cfg_rd32((sp + 0x4b8u));
    r9 = (r9) + (0x1u);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x85u, N, Z, C, V);
    _cfg_wr32((sp + 0x4b8u), r0);
    if (N != V) { goto L_003d3f1c; }
L_003d47e0:;
    r0 = _cfg_rd32((sp + 0x4a0u));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (!Z) { goto L_003d48b0; }
    r0 = _cfg_rd32((r5 + 0x28u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003d482c; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d48b0; }
    r0 = _cfg_rd8((r8 + 0x23u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d4860; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003d4888; }
    goto L_003d48b0;
L_003d482c:;
    r0 = _cfg_rd32((r5 + 0x24u));
    r2 = 0x0u;
    r1 = 0xeu;
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_002553c0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x24u));
    r2 = 0x0u;
    r1 = 0x10u;
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_002553c0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d48b0;
L_003d4860:;
    r0 = _cfg_rd32((r5 + 0x24u));
    r2 = 0x0u;
    r1 = 0xeu;
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_002553c0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x24u));
    r2 = 0x0u;
    r1 = 0x10u;
    r0 = _cfg_rd16s((r0 + 0x62u));
    goto L_003d48ac;
L_003d4888:;
    r0 = _cfg_rd32((r5 + 0x24u));
    r2 = 0x0u;
    r1 = 0xfu;
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_002553c0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x24u));
    r2 = 0x0u;
    r1 = 0x11u;
    r0 = _cfg_rd16s((r0 + 0x62u));
L_003d48ac:;
    r0 = __h18_call_002553c0(r0, r1, r2, r3);
L_003d48b0:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d492c; }
    r10 = 0x435d18u;
    r4 = 0x0u;
    r6 = 0x1u;
L_003d48c4:;
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002277fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_003d4920; }
    r0 = (r4) + ((r4 << 1u));
    r0 = (r0) + ((r4 << 3u));
    r0 = (r7) + ((r0 << 1u));
    r2 = _cfg_rd16((r0 + 0x6au));
    r1 = (r2) - (0x6u);
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (C && !Z) { goto L_003d4920; }
    r1 = (r0) + (0x58u);
    _cfg_wr32((sp + 0xcu), r1);
    _cfg_wr32((sp + 0x8u), r2);
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r6);
    r1 = _cfg_rd32((r5 + 0x24u));
    r0 = _cfg_rd16s((r0 + 0x68u));
    r3 = (~(0x0u));
    r2 = _cfg_rd16s((r1 + 0x62u));
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = __h18_call_00282a90(r0, r1, r2, r3);
L_003d4920:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003d48c4; }
L_003d492c:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1080u), N, Z);
    if (!Z) { goto L_003d4974; }
    r0 = _cfg_rd32((sp + 0x4a4u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_003d497c; }
    r0 = _cfg_rd32((sp + 0x4a0u));
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0039496c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4a0u));
    r1 = _cfg_rd32((sp + 0x20u));
    r2 = 0x0u;
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_00394c9c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1080u), N, Z);
    if (Z) { goto L_003d497c; }
L_003d4974:;
    r0 = 0x1u;
    _cfg_wr32((sp + 0x30u), r0);
L_003d497c:;
    r0 = _cfg_rd32((r5 + 0x1cu));
    r1 = 0x14cu;
    r4 = (r0) + (0x5u);
    r0 = _cfg_rd32((r5 + 0x28u));
    r1 = _cfg_rd16s((r0 + r1));
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (Z) { goto L_003d4a68; }
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x2000u), N, Z);
    if (!Z) { goto L_003d4a68; }
    (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V);
    if (Z) { goto L_003d49c4; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d4a1c; }
    r0 = _cfg_rd32((r5 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003d4a3c; }
    goto L_003d49f0;
L_003d49c4:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x30u));
    r3 = _cfg_rd32((r5 + 0x24u));
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = (r0) + (r4);
    r2 = 0xbu;
    r0 = __h18_call_0026c120(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d4a68;
L_003d49f0:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x30u));
    r2 = _cfg_rd32((r5 + 0x10u));
    r3 = _cfg_rd32((r5 + 0x24u));
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = (r0) + (r4);
    r0 = __h18_call_0026c120(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d4a3c;
L_003d4a1c:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x30u));
    r3 = _cfg_rd32((r5 + 0x24u));
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = (r0) + (r4);
    r2 = 0x0u;
    r0 = __h18_call_0026c120(r0, r1, r2, r3);
L_003d4a3c:;
    r2 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d4a68; }
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x30u));
    r3 = _cfg_rd32((r5 + 0x24u));
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = (r0) + (r4);
    r0 = (r0) + (0x14u);
    r0 = __h18_call_0026c120(r0, r1, r2, r3);
L_003d4a68:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1080u), N, Z);
    if (!Z) { goto L_003d4c8c; }
    r0 = _cfg_rd32((sp + 0x4a4u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_003d4a98; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003d4b8c; }
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003d4bd8; }
    goto L_003d4c8c;
L_003d4a98:;
    r0 = _cfg_rd32((sp + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003d4c8c; }
    r0 = _cfg_rd32((sp + 0x4a0u));
    r0 = __h18_call_0023c7e0(r0, r1, r2, r3);
    r6 = 0x435d18u;
    r4 = r0;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002277c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_003d4b00; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d4b44; }
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (Z) { goto L_003d4aec; }
    r4 = (sp) + (0x20u);
    r2 = _cfg_rd32((sp + 0x4a0u));
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    goto L_003d4af8;
L_003d4aec:;
    r3 = _cfg_rd32((r5 + 0x20u));
    r1 = _cfg_rd32((sp + 0x20u));
    r2 = _cfg_rd32((sp + 0x4a0u));
L_003d4af8:;
    r0 = __h18_call_003ddf5c(r0, r1, r2, r3);
    goto L_003d4b44;
L_003d4b00:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d4b44; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003d4b2c; }
    r0 = _cfg_rd32((sp + 0x30u));
    r4 = (sp) + (0x20u);
    r2 = _cfg_rd32((sp + 0x4a0u));
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0x1eu);
    goto L_003d4af8;
L_003d4b2c:;
    r0 = _cfg_rd32((sp + 0x30u));
    r3 = _cfg_rd32((r5 + 0x20u));
    r1 = _cfg_rd32((sp + 0x20u));
    r2 = _cfg_rd32((sp + 0x4a0u));
    r0 = (r0) + (0x1eu);
    goto L_003d4af8;
L_003d4b44:;
    r0 = _cfg_rd32(r11);
    r0 = (r0) + (0x4800u);
    r0 = (r0) + (0xb8u);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d4c8c; }
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_00228338(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x4acu));
    r3 = _cfg_rd32((r5 + 0x20u));
    r2 = _cfg_rd32((sp + 0x4a0u));
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd32((sp + 0x30u)); }
    r1 = _cfg_rd32((sp + 0x20u));
    if (Z || (N != V)) { r0 = (r0) + (0x1eu); }
L_003d4b84:;
    r0 = __h18_call_003ddf5c(r0, r1, r2, r3);
    goto L_003d4c8c;
L_003d4b8c:;
    r0 = _cfg_rd32(r11);
    r0 = (r0) + (0x4800u);
    r0 = (r0) + (0xb8u);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d4c8c; }
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00228338(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x4acu));
    r3 = _cfg_rd32((r5 + 0x20u));
    r2 = 0x0u;
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003d4c40; }
    r0 = _cfg_rd32((sp + 0x30u));
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = (r0) + (0x1eu);
    goto L_003d4b84;
L_003d4bd8:;
    r0 = _cfg_rd32((sp + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003d4c8c; }
    r0 = _cfg_rd32((sp + 0x4a8u));
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0x62u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d4c8c; }
    r0 = r6;
    r0 = __h18_call_0023c7e0(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002277c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_003d4c48; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d4c8c; }
    r1 = _cfg_rd32((r4 + 0x8u));
    r2 = r6;
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { r4 = (sp) + (0x20u); }
    if (Z) { r3 = _cfg_rd32((r5 + 0x20u)); }
    if (!Z) { { u32 _b = r4; r1 = _cfg_rd32(_b + 0u); r3 = _cfg_rd32(_b + 4u); } }
    if (!Z) { goto L_003d4b84; }
L_003d4c40:;
    r1 = _cfg_rd32((sp + 0x20u));
    goto L_003d4b84;
L_003d4c48:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d4c8c; }
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003d4c74; }
    r0 = _cfg_rd32((sp + 0x30u));
    r4 = (sp) + (0x20u);
    r2 = r6;
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0x1eu);
    goto L_003d4b84;
L_003d4c74:;
    r0 = _cfg_rd32((sp + 0x30u));
    r3 = _cfg_rd32((r5 + 0x20u));
    r1 = _cfg_rd32((sp + 0x20u));
    r2 = r6;
    r0 = (r0) + (0x1eu);
    goto L_003d4b84;
L_003d4c8c:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d4cf8; }
    r9 = 0x435d18u;
    r4 = 0x0u;
    r6 = r4;
L_003d4ca0:;
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_003db880(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_003d4cec; }
    r0 = (r4) + ((r4 << 1u));
    r0 = (r0) + ((r4 << 3u));
    r3 = 0x0u;
    r0 = (r7) + ((r0 << 1u));
    r1 = _cfg_rd16((r0 + 0x12u));
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32(sp, r6);
    r1 = _cfg_rd32((r5 + 0x24u));
    r0 = _cfg_rd16s((r0 + 0x10u));
    r2 = _cfg_rd16s((r1 + 0x62u));
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = __h18_call_00282a90(r0, r1, r2, r3);
L_003d4cec:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003d4ca0; }
L_003d4cf8:;
    r0 = _cfg_rd8((r5 + 0x59cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003d4dbc; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d4dbc; }
    r6 = 0x435d18u;
    r4 = 0x0u;
    r10 = 0x3u;
L_003d4d18:;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_003dce74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_003d4db0; }
    r0 = (r4) + ((r4 << 1u));
    r0 = (r0) + ((r4 << 3u));
    r9 = (r7) + ((r0 << 1u));
    r0 = _cfg_rd32(r6);
    r1 = (r9) + (0x108u);
    r0 = __h18_call_003d9acc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d4d70; }
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_003dce74(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x20u));
    /* nop/hint */
    r0 = __h18_call_003ddd14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d4db0;
L_003d4d70:;
    r0 = _cfg_rd32((r5 + 0x594u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d4db0; }
    r2 = (r9) + (0x100u);
    r1 = (r9) + (0x108u);
    r0 = _cfg_rd16((r2 + 0x1au));
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r10);
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r5 + 0x24u));
    r12 = _cfg_rd16s((r2 + 0x18u));
    r1 = _cfg_rd32((sp + 0x20u));
    r3 = 0x0u;
    r2 = _cfg_rd16s((r0 + 0x62u));
    r0 = r12;
    r0 = __h18_call_00282a90(r0, r1, r2, r3);
L_003d4db0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003d4d18; }
L_003d4dbc:;
    r4 = _cfg_rd32(r11);
    r0 = 0x1e98u;
    r6 = 0x0u;
    r1 = r6;
    r3 = 0x6du;
    r12 = _cfg_rd32((r0 + r4));
    r0 = (r12) + (0x60u);
L_003d4dd8:;
    r2 = _cfg_rd16s(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d4e08; }
    r2 = (r2) + (r5);
    r2 = _cfg_rd8((r2 + 0x38u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d4e08; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003d4e08; }
    r2 = (r1) + ((r1 << 2u));
    r2 = (r2) + ((r1 << 6u));
    r6 = (r12) + ((r2 << 2u));
L_003d4e08:;
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x114u);
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_003d4dd8; }
    r0 = 0x4342c8u;
    r10 = 0x0u;
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x634u));
    _cfg_logic_f((r1) & (0x100u), N, Z);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_003d5068; }
    r4 = (r4) + (0x4000u);
    r4 = (r4) + (0x4a0u);
    s[16] = 0x42c80000u;
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    r0 = 0x43431cu;
    if (!Z) { r6 = _cfg_rd32((r5 + 0x24u)); }
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d4eb0; }
    r0 = 0x4342d4u;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d4eb0; }
    r0 = 0x434318u;
    r1 = _cfg_rd32((sp + 0x4cu));
    r4 = (sp) + (0x8u);
    s[0] = _cfg_rd32(r0);
    r0 = 0x4342d8u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r3 = _cfg_rd32(r0);
    r0 = 0x0u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x10u), r1);
    _cfg_wr32(sp, r6);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = 0x15u;
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = r12;
    r0 = __h18_call_0023f3d8(r0, r1, r2, r3);
L_003d4eb0:;
    r0 = 0x434324u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d4f14; }
    r0 = 0x4342e0u;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d4f14; }
    r0 = 0x434320u;
    r1 = _cfg_rd32((sp + 0x4cu));
    r4 = (sp) + (0x8u);
    s[0] = _cfg_rd32(r0);
    r0 = 0x434328u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r3 = _cfg_rd32(r0);
    r0 = 0x0u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x10u), r1);
    _cfg_wr32(sp, r6);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = 0x16u;
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = r12;
    r0 = __h18_call_0023f3d8(r0, r1, r2, r3);
L_003d4f14:;
    r0 = 0x434330u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d4f78; }
    r0 = 0x4342e4u;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d4f78; }
    r0 = 0x43432cu;
    r1 = _cfg_rd32((sp + 0x4cu));
    r4 = (sp) + (0x8u);
    s[0] = _cfg_rd32(r0);
    r0 = 0x434334u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r3 = _cfg_rd32(r0);
    r0 = 0x0u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x10u), r1);
    _cfg_wr32(sp, r6);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = 0x17u;
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = r12;
    r0 = __h18_call_0023f3d8(r0, r1, r2, r3);
L_003d4f78:;
    r0 = 0x434338u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d4fcc; }
    r0 = 0x4342e8u;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d4fcc; }
    r0 = 0x43433cu;
    r1 = _cfg_rd32((sp + 0x4cu));
    r4 = (sp) + (0x8u);
    r3 = _cfg_rd32(r0);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x10u), r1);
    _cfg_wr32(sp, r6);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = 0x18u;
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = r12;
    r0 = __h18_call_0023f3d8(r0, r1, r2, r3);
L_003d4fcc:;
    r0 = 0x434340u;
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d5020; }
    r0 = 0x4342ecu;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d5020; }
    r0 = 0x434344u;
    r1 = _cfg_rd32((sp + 0x4cu));
    r4 = (sp) + (0x8u);
    r3 = _cfg_rd32(r0);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x10u), r1);
    _cfg_wr32(sp, r6);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = 0x19u;
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = r12;
    r0 = __h18_call_0023f3d8(r0, r1, r2, r3);
L_003d5020:;
    r0 = 0x434348u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d5054; }
    r1 = 0x43434cu;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d5054; }
    r1 = 0x1u;
    r3 = r1;
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = __h18_call_0023c6c0(r0, r1, r2, r3);
L_003d5054:;
    r3 = _cfg_rd32((r5 + 0x24u));
    r0 = _cfg_rd32((r3 + 0x50u));
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (!Z) { goto L_003d5290; }
    goto L_003d520c;
L_003d5068:;
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0xfcu);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d51fc; }
    r1 = (r7) + ((r4 << 3u));
    { u32 _a = (r1 + 0x160u); u32 _wb = (r1 + 0x160u); r3 = _cfg_rd8(_a); r1 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d51fc; }
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (Z) { goto L_003d50c8; }
    (void)_cfg_sub_f(r3, 0x13u, N, Z, C, V);
    if (Z) { goto L_003d5100; }
    (void)_cfg_sub_f(r3, 0x14u, N, Z, C, V);
    if (Z) { goto L_003d5190; }
    (void)_cfg_sub_f(r3, 0xdu, N, Z, C, V);
    r0 = _cfg_rd32(r5);
    if (!Z) { (void)_cfg_sub_f(r3, 0xfu, N, Z, C, V); }
    if (Z) { r6 = _cfg_rd32((r5 + 0x24u)); }
    _cfg_logic_f((r0) & (0x1080u), N, Z);
    if (!Z) { goto L_003d51fc; }
    goto L_003d51c8;
L_003d50c8:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1080u), N, Z);
    if (!Z) { goto L_003d51fc; }
    r0 = 0x1u;
    r10 = _cfg_rd8((r1 + 0x1u));
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd8((r1 + 0x2u));
    r3 = r0;
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = r10;
    r0 = __h18_call_0023c6c0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d51fc;
L_003d5100:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1080u), N, Z);
    if (!Z) { goto L_003d51fc; }
    r0 = _cfg_rd8((r1 + 0x1u));
    r2 = _cfg_rd8((r1 + 0x2u));
    r1 = _cfg_rd32((sp + 0x20u));
    r10 = r0;
    r0 = __h18_call_003deba4(r0, r1, r2, r3);
    r0 = 0x4342c8u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x634u));
    r1 = (r1) | (0x1000000u);
    _cfg_wr32((r0 + 0x634u), r1);
    goto L_003d51fc;
L_003d5190:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1080u), N, Z);
    if (!Z) { goto L_003d51fc; }
    r10 = _cfg_rd8((r1 + 0x1u));
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd8((r1 + 0x2u));
    r1 = _cfg_rd32((sp + 0x20u));
    r3 = 0x0u;
    r0 = r10;
    r0 = __h18_call_0023c6c0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d51fc;
L_003d51c8:;
    r12 = _cfg_rd8((r1 + 0x3u));
    r9 = _cfg_rd16s((r1 + 0x6u));
    r2 = _cfg_rd16s((r1 + 0x4u));
    r0 = _cfg_rd8((r1 + 0x1u));
    lr = (sp) + (0x4u);
    s[0] = _cfg_rd32((sp + 0x4cu));
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r12);
    }
    r10 = r0;
    _cfg_wr32((sp + 0x10u), s[0]);
    _cfg_wr32(sp, r6);
    r2 = _cfg_rd8((r1 + 0x2u));
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = __h18_call_0023f3d8(r0, r1, r2, r3);
L_003d51fc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_003d5068; }
    goto L_003d5054;
L_003d520c:;
    r2 = 0x0u;
    r12 = (~(0x0u));
    r0 = r2;
    r3 = 0x6du;
    r1 = (r5) + (0x38u);
L_003d5220:;
    { u32 _a = r1; u32 _wb = (r1 + 0x1u); r4 = _cfg_rd8(_a); r1 = _wb; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r12 = r0; }
    if (!Z) { r2 = (r2) + (0x1u); }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    if (!Z) { goto L_003d5220; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003d52b4; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003d52b4; }
    r0 = _cfg_rd32(r11);
    r2 = 0x1fc0u;
    r1 = (r12) + ((r12 << 4u));
    r1 = (r1) + ((r12 << 6u));
    r2 = _cfg_rd32((r2 + r0));
    r3 = _cfg_rd32((r2 + (r1 << 3u)));
    _cfg_logic_f((r3) & (0x10u), N, Z);
    if (Z) { goto L_003d52b4; }
    r3 = 0x8u;
    r1 = (r3) + ((r1 << 3u));
    r0 = (r0) + (0x1c00u);
    r1 = _cfg_rd16s((r2 + r1));
    r0 = (r0) + (0x298u);
    r0 = _cfg_rd32(r0);
    r2 = (r1) + ((r1 << 2u));
    r1 = (r2) + ((r1 << 6u));
    r3 = (r0) + ((r1 << 2u));
L_003d5290:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d52b4; }
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1080u), N, Z);
    if (!Z) { goto L_003d52b4; }
    r1 = _cfg_rd32((sp + 0x20u));
    r2 = 0x5u;
    r0 = 0x0u;
    r0 = __h18_call_003de838(r0, r1, r2, r3);
L_003d52b4:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d52e0; }
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003dd160(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_003d52e0; }
    r2 = 0x5u;
    r1 = r5;
    r0 = __h18_call_003debdc(r0, r1, r2, r3);
L_003d52e0:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x4a0u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z && (N == V)) { r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0))); }
    if (!Z && (N == V)) { r0 = __h18_call_0029565c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x570u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003d566c; }
    r1 = _cfg_rd32(r11);
    r0 = 0x44a8u;
    r0 = _cfg_rd32((r0 + r1));
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (!Z) { goto L_003d566c; }
    r0 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { r10 = 0x78u; }
    r0 = (r0) + (0x100u);
    r2 = _cfg_rd16s((r0 + 0x4cu));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_003d5348; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { goto L_003d5634; }
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    if (!Z) { goto L_003d566c; }
    goto L_003d5648;
L_003d5348:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d566c; }
    r0 = _cfg_rd32((r8 + 0x38u));
    _cfg_logic_f((r0) & (0x4000u), N, Z);
    if (Z) { goto L_003d540c; }
    r0 = 0x7u;
    r0 = __h18_call_0023de58(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x24u));
    r2 = r0;
    r3 = _cfg_rd16s((r1 + 0x62u));
    r1 = 0x7u;
    r0 = r3;
    r0 = __h18_call_002553c0(r0, r1, r2, r3);
    r0 = 0x8u;
    /* nop/hint */
    r0 = __h18_call_0023de58(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x24u));
    r2 = r0;
    r3 = _cfg_rd16s((r1 + 0x62u));
    r1 = 0x8u;
    r0 = r3;
    r0 = __h18_call_002553c0(r0, r1, r2, r3);
    r0 = 0x9u;
    /* nop/hint */
    r0 = __h18_call_0023de58(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x24u));
    r2 = r0;
    r3 = _cfg_rd16s((r1 + 0x62u));
    r1 = 0x9u;
    r0 = r3;
    r0 = __h18_call_002553c0(r0, r1, r2, r3);
    r0 = 0xau;
    /* nop/hint */
    r0 = __h18_call_0023de58(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x24u));
    r2 = r0;
    r3 = _cfg_rd16s((r1 + 0x62u));
    r1 = 0xau;
    r0 = r3;
    r0 = __h18_call_002553c0(r0, r1, r2, r3);
    r0 = 0xbu;
    /* nop/hint */
    r0 = __h18_call_0023de58(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x24u));
    r2 = r0;
    r3 = _cfg_rd16s((r1 + 0x62u));
    r1 = 0xbu;
    r0 = r3;
    r0 = __h18_call_002553c0(r0, r1, r2, r3);
L_003d540c:;
    r0 = _cfg_rd32((r8 + 0x38u));
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (Z) { goto L_003d54a8; }
    r0 = _cfg_rd32((r5 + 0x28u));
    r0 = _cfg_rd16s((r0 + 0xe8u));
    r4 = (r0) - (0x1u);
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_00250960(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x48u), r0);
    _cfg_wr32((sp + 0x44u), r1);
    { u32 _a = (sp + 0x4cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (sp) + (0x34u);
    r2 = (~(0x0u));
    _cfg_wr32((sp + 0x3cu), r1);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = 0x0u;
    _cfg_wr32((sp + 0x40u), r0);
    _cfg_wr32((sp + 0x28u), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    _cfg_wr32((sp + 0x30u), r0);
    _cfg_wr32((sp + 0x24u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x20u), r0);
    r0 = _cfg_rd32((r5 + 0x28u));
    r1 = _cfg_rd16s((r0 + 0xe8u));
    r0 = _cfg_rd16s((r0 + 0xeau));
    _cfg_wr32((sp + 0x4u), r2);
    _cfg_wr32((sp + 0xcu), r1);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x8u), r2);
    _cfg_wr32(sp, r4);
    r2 = _cfg_rd32((r5 + 0x24u));
    r1 = r5;
    r0 = r10;
    r0 = __h18_call_002553ec(r0, r1, r2, r3);
L_003d54a8:;
    r0 = _cfg_rd32((r8 + 0x38u));
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { goto L_003d5550; }
    r0 = _cfg_rd32((r5 + 0x28u));
    r4 = _cfg_rd16s((r0 + 0xeau));
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_00250960(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x48u), r0);
    _cfg_wr32((sp + 0x44u), r1);
    { u32 _a = (sp + 0x4cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (sp) + (0x34u);
    r2 = (~(0x0u));
    _cfg_wr32((sp + 0x3cu), r1);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = 0x0u;
    _cfg_wr32((sp + 0x40u), r0);
    _cfg_wr32((sp + 0x28u), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    _cfg_wr32((sp + 0x30u), r0);
    _cfg_wr32((sp + 0x24u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x20u), r0);
    r0 = _cfg_rd32((r5 + 0x28u));
    r1 = _cfg_rd16s((r0 + 0xeau));
    r0 = _cfg_rd16s((r0 + 0xe8u));
    _cfg_wr32((sp + 0x4u), r2);
    _cfg_wr32((sp + 0x8u), r2);
    _cfg_wr32(sp, r4);
    { u32 _a = (sp + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = _cfg_rd32((r5 + 0x24u));
    r1 = r5;
    r0 = r10;
    r0 = __h18_call_002553ec(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x24u));
    r3 = 0x0u;
    r1 = r5;
    r0 = (r10) + (0x19u);
    r0 = __h18_call_002508c0(r0, r1, r2, r3);
L_003d5550:;
    r0 = _cfg_rd32((r5 + 0x24u));
    r3 = (0x0u) - (r4);
    r1 = r5;
    r2 = _cfg_rd16s((r0 + 0x62u));
    r0 = r11;
    r0 = __h18_call_0023c22c(r0, r1, r2, r3);
    r4 = _cfg_rd8((r8 + 0x22u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d566c; }
    r0 = _cfg_rd32((r5 + 0x20u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { goto L_003d55e8; }
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003d55bc; }
    r0 = _cfg_rd32((sp + 0x4a0u));
    r1 = 0x1u;
    r0 = __h18_call_0029ac70(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r5 + 0x24u));
    r1 = 0x1bu;
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_003d55e8; }
    goto L_003d55e4;
L_003d55bc:;
    r0 = _cfg_rd32((sp + 0x4a0u));
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r5 + 0x24u));
    r1 = 0x1bu;
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_003d55e8; }
L_003d55e4:;
    r4 = 0x0u;
L_003d55e8:;
    r1 = (sp) + (0x4u);
    r6 = 0x1u;
    r0 = 0x0u;
    _cfg_wr32(sp, r4);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = r0;
    r3 = _cfg_rd32((r5 + 0x24u));
    r2 = r5;
    r0 = r6;
    r0 = __h18_call_003deaa0(r0, r1, r2, r3);
    _cfg_wr32(sp, r6);
    r2 = _cfg_rd32((r5 + 0x24u));
    r3 = (0x0u) - (r4);
    r1 = r5;
    r0 = 0x1u;
    r0 = __h18_call_003ddc00(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d566c;
L_003d5634:;
    r0 = r1;
    r0 = __h18_call_0033b570(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d566c;
L_003d5648:;
    r4 = _cfg_rd16s((r0 + 0x4eu));
    r0 = r4;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x6eu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_003d566c; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00250fc4(r0, r1, r2, r3);
L_003d566c:;
    r1 = _cfg_rd32(r5);
    _cfg_logic_f((r1) & (0x1080u), N, Z);
    if (!Z) { goto L_003d5848; }
    r0 = _cfg_rd32((sp + 0x4a4u));
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003d5848; case 1u: goto L_003d56bc; case 2u: goto L_003d5788; case 3u: goto L_003d5788; case 4u: goto L_003d5848; case 5u: goto L_003d5848; case 6u: goto L_003d5848; case 7u: goto L_003d5848; case 8u: goto L_003d5754; case 9u: goto L_003d57c0; case 10u: goto L_003d57f8; case 11u: goto L_003d57c0; case 12u: goto L_003d57c0; default: break; } }
    goto L_003d5848;
L_003d56bc:;
    r0 = _cfg_rd32((r5 + 0x20u));
    r0 = _cfg_rd32((r0 + 0xc0u));
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d570c; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r5 + 0x20u));
    { u32 _a = (r0 + 0xc0u); u32 _wb = (r0 + 0xc0u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r3 = _cfg_rd32((r0 + 0x1b8u));
    r0 = 0x439ca8u;
    r2 = ((r1) & 0xFFFFu);
    r1 = 0x2u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002274c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d5848;
L_003d570c:;
    r0 = _cfg_rd32((r5 + 0x28u));
    r1 = 0x0u;
    r2 = _cfg_rd16s((r0 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { r0 = _cfg_rd16((r0 + 0x2u)); }
    if (N == V) { r0 = _cfg_rd16((r0 + 0x4u)); }
    if (N == V) { r1 = 0x1u; }
    r2 = 0x0u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r5 + 0x20u));
    r1 = _cfg_rd32((sp + 0x4a4u));
    r3 = _cfg_rd32((r0 + 0x278u));
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002274c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d5848;
L_003d5754:;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x4a8u));
    r1 = _cfg_rd32((sp + 0x4a4u));
    r3 = 0x0u;
    r2 = ((r0) & 0xFFFFu);
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002274c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d5848;
L_003d5788:;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r5 + 0x20u));
    r1 = _cfg_rd32((sp + 0x4a0u));
    r3 = _cfg_rd32((r0 + 0x278u));
    r0 = 0x439ca8u;
    r2 = ((r1) & 0xFFFFu);
    r1 = _cfg_rd32((sp + 0x4a4u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002274c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d5848;
L_003d57c0:;
    _cfg_logic_f((r1) & (0x2000000u), N, Z);
    if (!Z) { goto L_003d580c; }
    r0 = 0x0u;
    r3 = r0;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = 0x439ca8u;
    r1 = _cfg_rd32((sp + 0x4a4u));
    r2 = 0x1u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002274c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d5848;
L_003d57f8:;
    r0 = 0x0u;
L_003d57fc:;
    r1 = (r5) + (r0);
    r1 = _cfg_rd8((r1 + 0x38u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d583c; }
L_003d580c:;
    r0 = 0x0u;
    r3 = r0;
    r2 = r0;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = 0x439ca8u;
    r1 = _cfg_rd32((sp + 0x4a4u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002274c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d5848;
L_003d583c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003d57fc; }
L_003d5848:;
    r0 = _cfg_rd32(r11);
    r0 = (r0) + (0x4800u);
    r0 = (r0) + (0xb8u);
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((sp + 0x4b0u));
    _cfg_logic_f((r0) & (r1), N, Z);
    if (Z) { goto L_003d5878; }
    r0 = _cfg_rd32((r5 + 0x20u));
    r2 = 0x5u;
    r1 = _cfg_rd16s((r0 + 0x6eu));
    r0 = r11;
    r0 = __h18_call_00228ac4(r0, r1, r2, r3);
L_003d5878:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1080u), N, Z);
    if (Z) { goto L_003d58ac; }
    r1 = _cfg_rd32(r11);
    r1 = (r1) + (0x4400u);
    r1 = (r1) + (0xa4u);
    r1 = _cfg_rd32(r1);
    r1 = (r1) & (0x2u);
    r0 = r1; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003d58ac; }
    r1 = r5;
    r0 = 0x3u;
    r0 = __h18_call_0023c71c(r0, r1, r2, r3);
L_003d58ac:;
    sp = (sp) + (0x400u);
    sp = (sp) + (0xc4u);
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

void Btl_CameraCalc(BtlCameraWork* camera, void* btl_ctx) {
    (void)__h18_lift_003d3dd4(static_cast<u32>(reinterpret_cast<uintptr_t>(camera)), static_cast<u32>(reinterpret_cast<uintptr_t>(btl_ctx)), 0u, 0u);
}

} // namespace smt4::battle
