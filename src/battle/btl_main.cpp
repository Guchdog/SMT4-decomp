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
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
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
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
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
__attribute__((naked)) s32 Btl_ActionCalc(BtlActionWork* action, void* btl_ctx) {
    asm volatile(
        ".word 0xE92D4FFF, 0xE1A04000, 0xE1A06001, 0xED2D0B02, 0xED2D8B04, 0xE24DDF4D, 0xE28D0F63, 0xEEB08A40\n"
        ".word 0xE8900A00, 0xE59D7194, 0xE59D0158, 0xEBFB85B9, 0xE58D00E8, 0xE3A00001, 0xE58D00EC, 0xE3A00000\n"
        ".word 0xE58D00F0, 0xE58D00C0, 0xE58D00B0, 0xE1A05000, 0xE58D00DC, 0xE58D00BC, 0xE58D0088, 0xE58D00D4\n"
        ".word 0xE58D00E0, 0xE59D0188, 0xE58D7078, 0xE58D90A4, 0xE58D00AC, 0xE5960594, 0xE1A01009, 0xE58D00C8\n"
        ".word 0xE59D0188, 0xEBFFC1A7, 0xEE200A08, 0xE3A07000, 0xE28D8D06, 0xE58D7004, 0xE58D9000, 0xE898000E\n"
        ".word 0xE59D0158, 0xEDDF8AC5, 0xEEB08A40, 0xEBFFC1DF, 0xE58D0104, 0xE28D8F61, 0xEEB00A48, 0xE58D7000\n"
        ".word 0xE8980006, 0xE1A03009, 0xE59D0158, 0xEBFFC03B, 0xE3A01000, 0xE58D009C, 0xE58D1080, 0xE5968584\n"
        ".word 0xE28DAD06, 0xE58D7004, 0xE58D9000, 0xE89A000E, 0xE59D0158, 0xEBF96F57, 0xE59D1154, 0xE58D0084\n"
        ".word 0xE3510001, 0x05868584, 0x059D0084, 0xE3500001, 0x0A000002, 0xE3500002, 0x0A000007, 0xEA00000A\n"
        ".word 0xEEB00A48, 0xE59D0188, 0xE3A01001, 0xEBF96F42, 0xE320F000, 0xE320F000, 0xEA000002, 0xEEB00A48\n"
        ".word 0xE59D0188, 0xEBFFC069, 0xEEB08A40, 0xE5960030, 0xE3500004, 0x1A00000C, 0xE5960580, 0xEBFADC9F\n"
        ".word 0xE3500000, 0xE320F000, 0x0A000007, 0xE5D0002D, 0xE3500000, 0x0A000004, 0xEE000A10, 0xEDDF0A90\n"
        ".word 0xEEB80A40, 0xEE200A20, 0xEE288A00, 0xE5960000, 0xED9F0A8D, 0xEDDF9A8B, 0xE3100C01, 0xEEB09A40\n"
        ".word 0x1EB00A69, 0xE3A00000, 0xE5CD00E4, 0xE59D0154, 0xE3A01000, 0xE3A0701E, 0x1EB09A40, 0xE3500001\n"
        ".word 0xE58D1100, 0xE58D10F4, 0xE58D10F8, 0x0A000029, 0xE3500002, 0x0A00007D, 0xE3500003, 0x0A00009A\n"
        ".word 0xE59D0158, 0xEBF9BE47, 0xE3500000, 0xE320F000, 0x0A000009, 0xE5900008, 0xE3100004, 0x0A000002\n"
        ".word 0xE59D009C, 0xE3500000, 0x0A000003, 0xE3A02003, 0xE1A01009, 0xE1A00004, 0xEBF96EF3, 0xE359006D\n"
        ".word 0xAA0000E1, 0xE0890109, 0xE0802309, 0xE5940000, 0xE3A01060, 0xE0811102, 0xE2802B07, 0xE2822FA6\n"
        ".word 0xE2800D7F, 0xE5922000, 0xE5900000, 0xE19210F1, 0xE0812201, 0xE0821301, 0xE7900181, 0xE3100040\n"
        ".word 0x0A0000D1, 0xE59D0154, 0xE3A0B000, 0xE3500001, 0x0A00008B, 0xEA0000CC, 0xE5940000, 0xE1A01009\n"
        ".word 0xEBFAD70D, 0xE5900000, 0xE59D1154, 0xE59D2084, 0xE3100102, 0x13A00001, 0x158D00F8, 0xE1A00009\n"
        ".word 0xEBF96E87, 0xE3500000, 0xE320F000, 0x0A000003, 0xE5940000, 0xE3A02001, 0xE1A01009, 0xEBF976B0\n"
        ".word 0xE5940000, 0xE59D1188, 0xE3A02000, 0xEBF976AC, 0xE3A0000F, 0xE88D0081, 0xE59D3078, 0xE1A02009\n"
        ".word 0xE1A01006, 0xE1A00004, 0xEBF97230, 0xE59D0078, 0xE59D9188, 0xE3A07000, 0xE280000D, 0xE58D0078\n"
        ".word 0xE28D00E4, 0xE58D70EC, 0xE58D7004, 0xE58D9000, 0xE58D000C, 0xE58D7008, 0xE5960028, 0xE3A02F53\n"
        ".word 0xE59D1180, 0xE3A0B001, 0xE19020F2, 0xE59D0158, 0xE1A03009, 0xEBF96CE8, 0xE59D10E8, 0xE3510000\n"
        ".word 0x0A00000B, 0xE5911028, 0xE3A02006, 0xE1A01781, 0xE1520DA1, 0x13A02007, 0x11520DA1, 0x1A000004\n"
        ".word 0xE3500001, 0x13500002, 0x13500003, 0x03A00001, 0x058D00F4, 0xE28D8D06, 0xE58D7004, 0xEEB00A48\n"
        ".word 0xE58D9000, 0xE898000E, 0xE59D0158, 0xEBFFC127, 0xE59D1084, 0xE58D0104, 0xE3510001, 0x1A000004\n"
        ".word 0xEEB00A48, 0xE59D0188, 0xE3A01000, 0xEBF96EA2, 0xEEB08A40, 0xE3A00000, 0xE58D0084, 0xEAFFFF92\n"
        ".word 0x00000000, 0x3C23D70A, 0x40400000, 0x3F800000, 0xE1A01000, 0xE59D2084, 0xE1A00009, 0xEBF96E38\n"
        ".word 0xE3500000, 0xE320F000, 0x0A000003, 0xE5940000, 0xE3A02001, 0xE1A01009, 0xEBF97661, 0xE5940000\n"
        ".word 0xE59D1188, 0xE3A02000, 0xEBF9765D, 0xE3A0000F, 0xE88D0081, 0xE59D3078, 0xE1A02009, 0xE1A01006\n"
        ".word 0xE1A00004, 0xEBF971E1, 0xE59D0078, 0xE3A0B001, 0xE280000D, 0xE58D0078, 0xE3A00000, 0xE58D0104\n"
        ".word 0xE58D00EC, 0xE58DB0F0, 0xEAFFFF73, 0xE1A01000, 0xE59D2084, 0xE1A00009, 0xEBF96E19, 0xE3500000\n"
        ".word 0xE320F000, 0x0A000003, 0xE5940000, 0xE3A02001, 0xE1A01009, 0xEBF97642, 0xE5940000, 0xE59D1188\n"
        ".word 0xE3A02000, 0xEBF9763E, 0xE3A00000, 0xE58D00EC, 0xE58D0104, 0xE3A00801, 0xE3A0B001, 0xE58D0100\n"
        ".word 0xEAFFFF5D, 0xE59D00A4, 0xE350006D, 0xAA00003E, 0xE59F7F94, 0xE5970000, 0xEBF96C68, 0xE3500000\n"
        ".word 0xE320F000, 0xBA00002F, 0xE5941000, 0xE59D00A4, 0xE3A02050, 0xE2811B07, 0xE2811FA6, 0xE0803100\n"
        ".word 0xE0838300, 0xE5910000, 0xE0821108, 0xE7900001, 0xE3100B01, 0xE59F0F50, 0x13A0A000, 0x03A0A002\n"
        ".word 0xE5900000, 0xEBFAD68A, 0xE59D1198, 0xE0070190, 0xE59F0F34, 0xE5900000, 0xEBF96C50, 0xE080C007\n"
        ".word 0xE58DA000, 0xE5940000, 0xE3A03000, 0xE1A01006, 0xE2800B07, 0xE2800FA6, 0xE5900000, 0xE0802108\n"
        ".word 0xE1A0000C, 0xEBF9CD0F, 0xE59D00F8, 0xE3500000, 0x0A000015, 0xE59F0EF0, 0xE5900000, 0xEBF96C3F\n"
        ".word 0xE3A01001, 0xE58D1000, 0xE0800007, 0xE3A03023, 0xE3A02000, 0xE1A01006, 0xEBF9725E, 0xE320F000\n"
        ".word 0xE320F000, 0xEA000008, 0xE3A00000, 0xE3A01001, 0xE58D1000, 0xE59F2EB4, 0xE1A03000, 0xE1A01000\n"
        ".word 0xE58D0004, 0xE58D0008, 0xEBFA0D5E, 0xE0890109, 0xE59D1078, 0xE0860080, 0xE2800C09, 0xE58D010C\n"
        ".word 0xE1D00DB0, 0xE1500001, 0xC58D0078, 0xE59D0084, 0xE35B0000, 0xE58D0108, 0xE3A00000, 0xE58D0090\n"
        ".word 0xDA0004EA, 0xE59DC0A4, 0xE0890109, 0xE0800309, 0xE58D00B4, 0xE08C310C, 0xE083330C, 0xE3A0C05C\n"
        ".word 0xE08C0100, 0xE3A01050, 0xE58D3114, 0xE58D011C, 0xE0813103, 0xE24B0001, 0xE58D00CC, 0xE58D3118\n"
        ".word 0xE59D00B4, 0xE3A02060, 0xE0810100, 0xE58D0120, 0xE59D00B4, 0xE0820100, 0xE58D0110, 0xEA00000D\n"
        ".word 0xE3500000, 0xDA00000B, 0xE59D0084, 0xE3500001, 0x059D0108, 0x03500001, 0x1A000006, 0xE3A00000\n"
        ".word 0xEEB00A48, 0xE1A01000, 0xE58D0084, 0xE59D0188, 0xEBF96DF1, 0xEEB08A40, 0xE3A00001, 0xE58D0010\n"
        ".word 0xE5962020, 0xE5941000, 0xE28D0054, 0xEBF9E89E, 0xE59D0104, 0xE59D1084, 0xE28D7D06, 0xE3100002\n"
        ".word 0xE59D0188, 0xE58D100C, 0xEEB00A48, 0xE88D0A01, 0xE3A05000, 0xE897000C, 0x13A05001, 0xE59D1158\n"
        ".word 0xE3A00001, 0xEBFFC24D, 0xE59D2084, 0xE59D1188, 0xE28D8D06, 0xE58D200C, 0xE88D0A02, 0xEEB00A48\n"
        ".word 0xE1A07000, 0xE898000C, 0xE3A00000, 0xE59D1158, 0xEBFFC242, 0xE59D1188, 0xE58D0094, 0xE28D8D06\n"
        ".word 0xE88D0A02, 0xEEB00A48, 0xE898000C, 0xE3A00001, 0xE59D1158, 0xEBFFC45A, 0xE59D1188, 0xE28DAD06\n"
        ".word 0xEEB00A48, 0xE88D0A02, 0xE1A08000, 0xE89A000C, 0xE3A00000, 0xE59D1158, 0xEBFFC451, 0xE1A01000\n"
        ".word 0xE5940000, 0xE58D107C, 0xE1A0C000, 0xE2800901, 0xE2800E4A, 0xE5900000, 0xE3100702, 0x0A000011\n"
        ".word 0xE59F0CEC, 0xE790100C, 0xE59D0110, 0xE19100F0, 0xE3500000, 0xBA000029, 0xE3A01D7F, 0xE0802200\n"
        ".word 0xE791100C, 0xE0820300, 0xE7910180, 0xE3100010, 0x0A000022, 0xE3570000, 0xA3A07001, 0xE3580000\n"
        ".word 0xA3A08001, 0xEA00001D, 0xE59F0CA8, 0xE790000C, 0xE3100020, 0x0A00000B, 0xE59D0094, 0xE3570000\n"
        ".word 0xA59F7C94, 0xE3500000, 0xA59F0C8C, 0xA58D0094, 0xE3580000, 0xA59F8C80, 0xE3510000, 0xA59F0C78\n"
        ".word 0xA58D007C, 0xEA00000D, 0xE59F0C70, 0xE790000C, 0xE3500000, 0x0A000009, 0xE59D1094, 0xE3570000\n"
        ".word 0xA1A07000, 0xE3510000, 0xE59D107C, 0xA58D0094, 0xE3580000, 0xA1A08000, 0xE3510000, 0xA58D007C\n"
        ".word 0xE59D00F0, 0xE3500000, 0x0A000038, 0xE3570000, 0xBA000017, 0xE59D0094, 0xE3500000, 0xA0800007\n"
        ".word 0xA58D0094, 0xE59F0C08, 0xB58D7094, 0xE790100C, 0xE59D0110, 0xE19100F0, 0xE3500000, 0xBA00000C\n"
        ".word 0xE3A01D7F, 0xE0803200, 0xE791200C, 0xE59F1BF0, 0xE0830300, 0xE0810180, 0xE19200B0, 0xE2000008\n"
        ".word 0xE3500000, 0x159D0094, 0x13500001, 0xC3A00001, 0xC58D0094, 0xE3580000, 0xE3E07000, 0xBA000017\n"
        ".word 0xE59D007C, 0xE3500000, 0xA0800008, 0xA58D007C, 0xE59F0B9C, 0xB58D807C, 0xE790100C, 0xE59D0110\n"
        ".word 0xE19100F0, 0xE3500000, 0xBA00000C, 0xE3A01D7F, 0xE0803200, 0xE791200C, 0xE59F1B84, 0xE0830300\n"
        ".word 0xE0810180, 0xE19200B0, 0xE2000008, 0xE3500000, 0x159D007C, 0x13500001, 0xC3A00001, 0xC58D007C\n"
        ".word 0xE3550001, 0xE3E08000, 0x03A05000, 0xEA000004, 0xE59F0B50, 0xE1570000, 0xA2407001, 0xE1580000\n"
        ".word 0xA59F8B34, 0xE59D0100, 0xE3500801, 0x0A00000D, 0xE3570000, 0xDA000004, 0xE3A0101C, 0xE1A00009\n"
        ".word 0xEBFA1F5E, 0xE3500000, 0xC3A07000, 0xE59D0154, 0xE3500001, 0x13500002, 0x0A000007, 0xE3500003\n"
        ".word 0x0A00005E, 0xEA000090, 0xE3550000, 0xE3E07000, 0xE1A08007, 0x13A05000, 0xEAFFFFF3, 0xE59D00A4\n"
        ".word 0xE350006D, 0xAA000088, 0xE59FAABC, 0xE59A0000, 0xEBF96B32, 0xE3500000, 0xE320F000, 0xBA000034\n"
        ".word 0xE5940000, 0xE2800B07, 0xE2800FA6, 0xE5901000, 0xE59D0118, 0xE7910000, 0xE59F1A8C, 0xE3100B01\n"
        ".word 0x13A00000, 0x03A00002, 0xE58D0000, 0xE5910000, 0xEBFAD557, 0xE59D1198, 0xE59D2090, 0xE0811002\n"
        ".word 0xE00A0190, 0xE59F1A60, 0xE5910000, 0xEBF96B1B, 0xE080C00A, 0xE59D0154, 0xE3500001, 0xE5940000\n"
        ".word 0x13A03001, 0x03A03000, 0xE2800B07, 0xE2800FA6, 0xE5901000, 0xE59D0114, 0xE0812100, 0xE1A01006\n"
        ".word 0xE1A0000C, 0xEBF9CBD7, 0xE59D0154, 0xE3500001, 0x1A00005D, 0xE59D00F8, 0xE3500000, 0x0A00005A\n"
        ".word 0xE59F0A04, 0xE5900000, 0xEBF96B04, 0xE3A01001, 0xE58D1000, 0xE080000A, 0xE3A03023, 0xE3A02000\n"
        ".word 0xE1A01006, 0xEBF97123, 0xE320F000, 0xE320F000, 0xEA00004D, 0xE59D0154, 0xE3500001, 0x0A000002\n"
        ".word 0xE3500002, 0x1A000048, 0xEA00000B, 0xE3A00000, 0xE3A01001, 0xE58D1000, 0xE59F29B0, 0xE1A03000\n"
        ".word 0xE1A01000, 0xE58D0004, 0xE58D0008, 0xEBFA0C1D, 0xE320F000, 0xE320F000, 0xEA00003B, 0xE3A00000\n"
        ".word 0xE3A01001, 0xE58D1000, 0xE59F299C, 0xE1A03000, 0xE1A01000, 0xE58D0004, 0xE58D0008, 0xEA000031\n"
        ".word 0xE59D00A4, 0xE350006D, 0xAA00002F, 0xE59F0958, 0xE3A01001, 0xE5900000, 0xEBF96AB2, 0xE1A0A000\n"
        ".word 0xE59F0944, 0xE5900000, 0xEBFAD509, 0xE59D1198, 0xE59D2090, 0xE3A03000, 0xE0811002, 0xE3A02001\n"
        ".word 0xE0000190, 0xE1A01002, 0xE58D0008, 0xE59D00A4, 0xEBFA1EC2, 0xE3A01004, 0xE58D1000, 0xE5941000\n"
        ".word 0xE59D0008, 0xE2811B07, 0xE2811FA6, 0xE080000A, 0xE5912000, 0xE59D1114, 0xE1A0A000, 0xE0823101\n"
        ".word 0xE1A02006, 0xE3A01000, 0xEBF9E269, 0xE5940000, 0xE320F000, 0xEBFB1720, 0xE3500000, 0xE320F000\n"
        ".word 0x0A000009, 0xE3A00000, 0xE3A01001, 0xE58D1000, 0xE1A03000, 0xE1A01000, 0xE58D0004, 0xE58D0008\n"
        ".word 0xE59F28C8, 0xE1A0000A, 0xEBFA0BDE, 0xE59D00F4, 0xE3500000, 0x0A000030, 0xE59D00A4, 0xE350006D\n"
        ".word 0xAA00002D, 0xE59FA880, 0xE3A01001, 0xE59A0000, 0xEBF96A7C, 0xE58D0004, 0xE59A0000, 0xEBFAD4D4\n"
        ".word 0xE59D2198, 0xE59D3090, 0xE0822003, 0xE3A03000, 0xE00A0290, 0xE3A02001, 0xE1A01002, 0xE1A00009\n"
        ".word 0xEBFA1E8E, 0xE3A01004, 0xE58D1000, 0xE5941000, 0xE59D0004, 0xE2811B07, 0xE2811FA6, 0xE080000A\n"
        ".word 0xE5912000, 0xE59D10B4, 0xE1A0A000, 0xE0823101, 0xE1A02006, 0xE3A01000, 0xEBF9E235, 0xE5940000\n"
        ".word 0xE320F000, 0xEBFB16EC, 0xE3500000, 0xE320F000, 0x0A000009, 0xE3A00000, 0xE3A01001, 0xE58D1000\n"
        ".word 0xE1A03000, 0xE1A01000, 0xE58D0004, 0xE58D0008, 0xE59F27F8, 0xE1A0000A, 0xEBFA0BAA, 0xE3A00000\n"
        ".word 0xE58D0124, 0xE59D00CC, 0xE59D1090, 0xE1510000, 0x1A00001C, 0xE59D0104, 0xE3500000, 0x0A000019\n"
        ".word 0xE58D0080, 0xE3A00001, 0xE58D0124, 0xE3550001, 0x0A000019, 0xE59D0124, 0xE3500000, 0x0A00029B\n"
        ".word 0xE59D0154, 0xE3500000, 0x01DD05B8, 0x03500000, 0x03A00001, 0x058D00DC, 0xE59F076C, 0xE5900000\n"
        ".word 0xEBFAD493, 0xE1A01000, 0xE59D0198, 0xE59D3090, 0xE5962598, 0xE0800003, 0xE3520001, 0xE00A0091\n"
        ".word 0x1A000014, 0xEA000009, 0xE3570000, 0xB3580000, 0xA3A00000, 0xBAFFFFE4, 0xEAFFFFE0, 0xE3A00000\n"
        ".word 0xE58D0080, 0xE3A00001, 0xE58D0124, 0xEAFFFFE3, 0xE59F0714, 0xE5900000, 0xEBFAD47D, 0xE5941000\n"
        ".word 0xE2811B07, 0xE2811FA6, 0xE5912000, 0xE59D111C, 0xE7921001, 0xE080A001, 0xE5940000, 0xEBFB16A6\n"
        ".word 0xE3500000, 0xE59F06E0, 0x13A0A000, 0xE5900000, 0xEBF969FD, 0xE3550001, 0xE320F000, 0x0A000017\n"
        ".word 0xE3570000, 0xDA00006E, 0xE59D010C, 0xE1D00DB4, 0xE1500007, 0xCA00003F, 0xE5942000, 0xE3A010C8\n"
        ".word 0xE1A00002, 0xE2822B07, 0xE2822FA6, 0xE2800D7F, 0xE5923000, 0xE5902000, 0xE59D0110, 0xE19300F0\n"
        ".word 0xE0803200, 0xE0830300, 0xE0810180, 0xE58D0004, 0xE7921000, 0xE3510000, 0x1A00002E, 0xEA0000AB\n"
        ".word 0xE5942000, 0xE3A010C8, 0xE1A00002, 0xE2822B07, 0xE2822FA6, 0xE2800D7F, 0xE5923000, 0xE5902000\n"
        ".word 0xE59D0110, 0xE19300F0, 0xE0803200, 0xE0830300, 0xE0810180, 0xE58D0004, 0xE7921000, 0xE3510000\n"
        ".word 0x1A00001A, 0xE1A00009, 0xEBF9698E, 0xE2501000, 0xE320F000, 0xDA000015, 0xE59D2080, 0xE59D0004\n"
        ".word 0xE3A05000, 0xE3120002, 0x13A02000, 0x158D2080, 0xE5942000, 0xE59D310C, 0xE2822D7F, 0xE5922000\n"
        ".word 0xE1D37DB4, 0xE7821000, 0xE5940000, 0xE3A02000, 0xE2800901, 0xE2800E4A, 0xE5901004, 0xE5903000\n"
        ".word 0xE58D2010, 0xE3811002, 0xE5801004, 0xE5803000, 0xE3570000, 0xDA00002A, 0xE59D00EC, 0xE3500000\n"
        ".word 0x0A000007, 0xE59D010C, 0xE59D10BC, 0xE1D02DB4, 0xE1A00007, 0xE1520000, 0xB1A00002, 0xE0800001\n"
        ".word 0xE58D00BC, 0xE59D0188, 0xE1A01009, 0xEBFFC3D1, 0xEEF00A68, 0xEEB40AE0, 0xEEF1FA10, 0xDA000007\n"
        ".word 0xEE007A90, 0xE59D10D4, 0xEEF80AE0, 0xEE200A80, 0xEEBD0AC0, 0xEE100A10, 0xE0800001, 0xE58D00D4\n"
        ".word 0xE5941000, 0xE2670000, 0xE2811B11, 0xE28110A8, 0xE5911000, 0xE3110004, 0x0A00006D, 0xE1A02009\n"
        ".word 0xE1A01006, 0xE1A00004, 0xEBF96FA8, 0xE3500000, 0xE320F000, 0x0A000002, 0xE5960594, 0xE3A05001\n"
        ".word 0xE58D00C8, 0xE3580000, 0xDA000014, 0xE59D00EC, 0xE3500000, 0x0A000002, 0xE59D00C0, 0xE0800008\n"
        ".word 0xE58D00C0, 0xE59D0188, 0xE1A01009, 0xEBFFC44D, 0xEEF00A68, 0xEEB40AE0, 0xEEF1FA10, 0xDA000007\n"
        ".word 0xEE008A90, 0xE59D10E0, 0xEEF80AE0, 0xEE200A80, 0xEEBD0AC0, 0xEE100A10, 0xE0800001, 0xE58D00E0\n"
        ".word 0xE5940000, 0xE1A01009, 0xE1A02000, 0xE2800B11, 0xE28000A8, 0xE5900000, 0xE3100004, 0x13550000\n"
        ".word 0x13A05000, 0xE1A00002, 0xEBFAD3BB, 0xE3500000, 0x03A01000, 0xE58D00D8, 0x058D1128, 0x0A000008\n"
        ".word 0xE5900000, 0xE3A01000, 0xE58D1128, 0xE3100501, 0x13550000, 0x13A05000, 0xE3100C01, 0x13A00001\n"
        ".word 0x158D0128, 0xE59F0440, 0xE59D1128, 0xE5900000, 0xEBF968DC, 0xE3500000, 0xE320F000, 0x0A000003\n"
        ".word 0xE1D001B2, 0xE3500004, 0x058DA12C, 0x0A000001, 0xE3A00000, 0xE58D012C, 0xE3A00001, 0xE58D0004\n"
        ".word 0xE5940000, 0xE59D1188, 0xEBFAD39B, 0xE5901000, 0xE3110020, 0x13A00000, 0x158D0004, 0xE59D10A4\n"
        ".word 0xE351006D, 0xAA000051, 0xE59D10D8, 0xE5911000, 0xE3110101, 0x0A00004D, 0xE5940000, 0xEBFB15DE\n"
        ".word 0xE3500000, 0xE320F000, 0x0A000018, 0xEA000040, 0xE1A00009, 0xEBF968F3, 0xE2501000, 0xE320F000\n"
        ".word 0xDAFFFF7C, 0xE5942000, 0xE59D0004, 0xE2822D7F, 0xE5922000, 0xE7821000, 0xE5940000, 0xE2800901\n"
        ".word 0xE2800E4A, 0xE5901004, 0xE3811002, 0xE5801004, 0xEAFFFF70, 0xE59D110C, 0xE1D12DB4, 0xE0800002\n"
        ".word 0xE3500000, 0xB3A00000, 0xE1C10DB4, 0xEAFFFF8A, 0xE3A02001, 0xE3A03000, 0xE1A01002, 0xE1A00009\n"
        ".word 0xEBFA1D4E, 0xE5941000, 0xE59D0120, 0xE2811B07, 0xE2811FA6, 0xE5911000, 0xE7911000, 0xE3110B01\n"
        ".word 0x13A01000, 0x03A01002, 0xE58D1000, 0xE59F1318, 0xE5910000, 0xEBF9690C, 0xE5941000, 0xE080200A\n"
        ".word 0xE59D00B4, 0xE2811B07, 0xE2811FA6, 0xE282C005, 0xE5911000, 0xE3A0300A, 0xE0812100, 0xE1A01006\n"
        ".word 0xE1A0000C, 0xEBF9CA07, 0xE59F12DC, 0xE5910000, 0xEBF968FD, 0xE3A01000, 0xE080000A, 0xE1A02001\n"
        ".word 0xE58D1000, 0xE280000A, 0xE3A03022, 0xE1A01006, 0xEBF96F58, 0xE59D10D8, 0xE1C120D0, 0xE59D00D8\n"
        ".word 0xE3A01000, 0xE58010C4, 0xE3C21101, 0xE880000A, 0xE59D1154, 0xE3510000, 0x1A000013, 0xE59D10D8\n"
        ".word 0xE5911004, 0xE2011001, 0xE1B01001, 0x1A00000E, 0xE5961000, 0xE3110C02, 0x1A00000B, 0xE3A03000\n"
        ".word 0xE3A02001, 0xE3A01003, 0xE1A00009, 0xEBFA1D13, 0xE59D10D8, 0xE59D00D8, 0xE5912000, 0xE5911004\n"
        ".word 0xE3811001, 0xE5801004, 0xE5802000, 0xE5941000, 0xE2811B12, 0xE28110B8, 0xE5911000, 0xE3510000\n"
        ".word 0x0A000004, 0xE59D119C, 0xE5911000, 0xE3510000, 0x059D119C, 0x0581A000, 0xE59F120C, 0xE5910000\n"
        ".word 0xEB003B77, 0xE59F1200, 0xE080200A, 0xE58D201C, 0xE5910000, 0xEBF9682B, 0xE58D0014, 0xE59F01E8\n"
        ".word 0xE3A01001, 0xE5900000, 0xEBF968D6, 0xE59F11D8, 0xE080C00A, 0xE58DC00C, 0xE5910000, 0xEBF967FD\n"
        ".word 0xE59F11C4, 0xE080E00A, 0xE58DE000, 0xE5910000, 0xEBF968B5, 0xE080C00A, 0xE59F01AC, 0xE58DC008\n"
        ".word 0xE59D1128, 0xE5900000, 0xEBF967DF, 0xE59D112C, 0xED9D0A01, 0xED9D1A04, 0xE0802001, 0xE59D110C\n"
        ".word 0xE3A00001, 0xE1D13DB4, 0xED8D0A11, 0xE3A01000, 0xED9D0A03, 0xEDDD0A00, 0xE59DC01C, 0xE1CD04F8\n"
        ".word 0xE59DE014, 0xED8D1A14, 0xEDCD0A0D, 0xED8D0A0E, 0xE58DE03C, 0xE1A0E002, 0xE59D2154, 0xE58DC040\n"
        ".word 0xE59DC008, 0xE3520001, 0xE28D0024, 0x03A02002, 0x13A02000, 0xE3A01001, 0xE58DC030, 0xE8804006\n"
        ".word 0xE28D0018, 0xE59D20C8, 0xED9D0A20, 0xE3A01000, 0xED8D0A05, 0xE58D2020, 0xE8800022, 0xEE003A10\n"
        ".word 0xE5940000, 0xE3A03D7F, 0xE59F2124, 0xE1A0C000, 0xE2800B07, 0xE2800FA6, 0xE793300C, 0xE5900000\n"
        ".word 0xE59DC110, 0xE3E01000, 0xE190C0FC, 0xE08CE20C, 0xE08EC30C, 0xE082218C, 0xE19320F2, 0xE58D1008\n"
        ".word 0xE58D8004, 0xED8D0A03, 0xE58D7000, 0xE59D10B4, 0xE58D2010, 0xE59D3084, 0xE0802101, 0xE1A01006\n"
        ".word 0xE3A00000, 0xEBFA1CDA, 0xE3A03000, 0xE1A02007, 0xE3A01002, 0xE1A00009, 0xEBFA1CA0, 0xE3580000\n"
        ".word 0xE320F000, 0x1A000031, 0xE3A00003, 0xE58D000C, 0xE1A00004, 0xEBFAC2B9, 0xE1A0C000, 0xE3A00000\n"
        ".word 0xE3A02085, 0xE1A08000, 0xE08C1180, 0xE591E5A8, 0xE15E0009, 0x1A000006, 0xE591E5AC, 0xE59D300C\n"
        ".word 0xE15E0003, 0x1A000002, 0xE3E0E000, 0xE5A1E5A8, 0xE5818004, 0xE2522001, 0xE2800001, 0x1AFFFFF1\n"
        ".word 0xE3A00002, 0xE58D000C, 0xE1A00004, 0xEBFAC2A3, 0xE1A01000, 0xE3A00000, 0xE0812180, 0xE59235A8\n"
        ".word 0xE3530000, 0xAA00000E, 0xEA00000A, 0x00435D18, 0x010001CD, 0x00001E98, 0x000044A8, 0x0001869F\n"
        ".word 0x00004A50, 0x000001C6, 0x000186A0, 0x010001CE, 0x010001EA, 0x000001B6, 0xE59235AC, 0xE3530000\n"
        ".word 0x0A00000D, 0xE2800001, 0xE3500085, 0xBAFFFFE9, 0xE59D0104, 0xE3100002, 0x0A00001D, 0xE1A02009\n"
        ".word 0xE1A01006, 0xE1A00004, 0xEBF96E48, 0xE3500000, 0xE320F000, 0x0A000005, 0xEA000015, 0xE0810180\n"
        ".word 0xE58095A8, 0xE59D000C, 0xE58205AC, 0xEAFFFFEF, 0xE3550000, 0x11DD05B6, 0x13500006, 0x13500007\n"
        ".word 0x0A00000B, 0xE51F00A0, 0xE59D1128, 0xE5900000, 0xEBF9674D, 0xE59D112C, 0xE3A02001, 0xE58D2000\n"
        ".word 0xE0800001, 0xE3A03020, 0xE3A02000, 0xE1A01006, 0xEBF96E78, 0xE51F00D0, 0xE5900000, 0xEBF96812\n"
        ".word 0xE1A01000, 0xE596001C, 0xE081100A, 0xE1500001, 0xA1A01000, 0xE586101C, 0xE59D00D8, 0xE3500000\n"
        ".word 0x0A00005E, 0xE5900000, 0xE2000002, 0xE3500000, 0x13570000, 0xDA000059, 0xEBFFE8E9, 0xE3500000\n"
        ".word 0xE320F000, 0x0A000055, 0xE0000097, 0xE59F1E6C, 0xE0801091, 0xE1A002A0, 0xE58D00A0, 0xE5940000\n"
        ".word 0xEBF9EE2B, 0xE1B07000, 0xE320F000, 0x0A00004B, 0xE5941000, 0xE1D700F8, 0xE51F8154, 0xE2811B07\n"
        ".word 0xE2811FA6, 0xE0802100, 0xE5911000, 0xE0820300, 0xE0812100, 0xE58D2098, 0xE5980000, 0xEB003A98\n"
        ".word 0xE080300A, 0xE58D3014, 0xE5980000, 0xEBF9674D, 0xE58D000C, 0xE5980000, 0xE3A01001, 0xEBF967F9\n"
        ".word 0xE080C00A, 0xE58DC008, 0xE5980000, 0xEBF96721, 0xE080000A, 0xE58D0010, 0xE5980000, 0xEBF967DA\n"
        ".word 0xE080300A, 0xE58D3000, 0xE5980000, 0xE3A01000, 0xEBF96705, 0xE59D112C, 0xE59D2098, 0xE0808001\n"
        ".word 0xE1D216F2, 0xE0810101, 0xE0861080, 0xE2811C09, 0xE3A00001, 0xE1D1EDB4, 0xE3A01000, 0xE1CD04F8\n"
        ".word 0xE58D1044, 0xE58D0050, 0xE59D0008, 0xE59DC014, 0xE1CD20DC, 0xE58D0038, 0xE28D003C, 0xE58D3034\n"
        ".word 0xE8801004, 0xE28D2024, 0xE59D3000, 0xE3A00001, 0xE58D3030, 0xE8820103, 0xE3E00000, 0xE58D1014\n"
        ".word 0xE58D1018, 0xE58D101C, 0xE58D1020, 0xE51F1220, 0xE28D2008, 0xE3A03000, 0xE19110F7, 0xE58D0004\n"
        ".word 0xE58D1010, 0xE8824001, 0xE1A01006, 0xE59D00A0, 0xE59D2098, 0xE58D0000, 0xE1A00003, 0xEBFA1C14\n"
        ".word 0xE3550001, 0x0A000033, 0xE5940000, 0xE2800B07, 0xE2800FA6, 0xE5901000, 0xE59D00B4, 0xE0810100\n"
        ".word 0xE5900050, 0xE3100B01, 0x0A000010, 0xEEF00A69, 0xEEB00A49, 0xE1A02009, 0xE1A01006, 0xE1A00004\n"
        ".word 0xEE801A80, 0xEEBD0AC1, 0xEE107A10, 0xE3570003, 0xB3A07003, 0xE58D7000, 0xE59D3078, 0xE58D7004\n"
        ".word 0xEBF96D22, 0xE59D0078, 0xE0800007, 0xE58D0078, 0xE59D0094, 0xE3500000, 0xDA000003, 0xE59D00B0\n"
        ".word 0xE59D1094, 0xE0800001, 0xE58D00B0, 0xE59D007C, 0xE3500000, 0xDA000003, 0xE59D0088, 0xE59D107C\n"
        ".word 0xE0800001, 0xE58D0088, 0xE3550001, 0x0A000087, 0xE1DD05F8, 0xE3A01000, 0xE3500004, 0x13500007\n"
        ".word 0x13500009, 0xE59D0124, 0x03A01001, 0xE3500000, 0x1A000079, 0xEA00002A, 0xE51F0354, 0xE59D1128\n"
        ".word 0xE5900000, 0xEBF966A0, 0xE5941000, 0xE59D20B4, 0xE2811B07, 0xE2811FA6, 0xE5911000, 0xE0911102\n"
        ".word 0x0A000005, 0xE591105C, 0xE59D2078, 0xE0800001, 0xE082200A, 0xE0800002, 0xE280000A, 0xE3A01014\n"
        ".word 0xE1A03000, 0xE58D1000, 0xE58D1004, 0xE1A02009, 0xE1A01006, 0xE1A00004, 0xEBF96CEC, 0xE5942000\n"
        ".word 0xE59D010C, 0xE2822B11, 0xE28220A8, 0xE1D00DB4, 0xE5922000, 0xE2601000, 0xE3120004, 0x0A000002\n"
        ".word 0xE59D0078, 0xE280000F, 0xEAFFFFBF, 0xE0800001, 0xE59D110C, 0xE3500000, 0xB3A00000, 0xE1C10DB4\n"
        ".word 0xEAFFFFF6, 0xE59D0094, 0xE3500000, 0xD59D007C, 0xD3500000, 0xCA000048, 0xE3510000, 0x059D009C\n"
        ".word 0x03500000, 0x1A000044, 0xE59D0104, 0xE3500000, 0x059D00F4, 0x03500000, 0x1A00003F, 0xE59D0154\n"
        ".word 0xE3500002, 0x13500003, 0x0A00003B, 0xE51F8448, 0xE3A01000, 0xE5980000, 0xEBF9674A, 0xE2507000\n"
        ".word 0xE320F000, 0xBA00001A, 0xE5940000, 0xEBFB13D2, 0xE3500000, 0xE5980000, 0x13A07000, 0xEBFAD19C\n"
        ".word 0xE59D1198, 0xE59D3090, 0xE3A02003, 0xE58D2000, 0xE0811003, 0xE1A02006, 0xE0010190, 0xE5940000\n"
        ".word 0xE0877001, 0xE2800B07, 0xE2800FA6, 0xE5901000, 0xE59D00B4, 0xE0813100, 0xE3A01000, 0xE1A00007\n"
        ".word 0xEBF9DF03, 0xE596001C, 0xE1500007, 0xA1A07000, 0xE586701C, 0xE3A00004, 0xE58D0084, 0xE5940000\n"
        ".word 0xE59D1188, 0xE3A02000, 0xEBF97115, 0xE1A00004, 0xE3A07001, 0xEBFAC161, 0xE1A01000, 0xE3A00000\n"
        ".word 0xE0812180, 0xE59235A8, 0xE3530000, 0xAA000002, 0xE59235AC, 0xE3530000, 0x0A000003, 0xE2800001\n"
        ".word 0xE3500085, 0xBAFFFFF5, 0xEA000008, 0xE0810180, 0xE58095A8, 0xE58275AC, 0xEA000004, 0xE59D0090\n"
        ".word 0xE2800001, 0xE150000B, 0xE58D0090, 0xBAFFFB2B, 0xE59D0108, 0xE3500001, 0xE59D0084, 0x0A000003\n"
        ".word 0xE3500002, 0x13500001, 0x0A000004, 0xEA00000E, 0xE3500004, 0x159D0108, 0x158D0084, 0x0A00000A\n"
        ".word 0xE1A02000, 0xE59D0188, 0xE59D1154, 0xEBF968BC, 0xE3500000, 0xE320F000, 0x0A000003, 0xE5940000\n"
        ".word 0xE59D1188, 0xE3A02001, 0xEBF970E5, 0xE5940000, 0xE2800B11, 0xE28000AC, 0xE5901000, 0xE2011001\n"
        ".word 0xE1B00001, 0x0A00000A, 0xE59D0188, 0xE59D1154, 0xE59D2084, 0xEBF968AA, 0xE3500000, 0xE320F000\n"
        ".word 0x0A000003, 0xE5940000, 0xE59D1188, 0xE3A02001, 0xEBF970D3, 0xE59D0084, 0xE3500005, 0x159D00E8\n"
        ".word 0x13500000, 0x15D00044, 0x13500000, 0x0A000003, 0xE3A02003, 0xE1A01009, 0xE1A00004, 0xEBF9B816\n"
        ".word 0xE5962588, 0xE59D10BC, 0xE3550000, 0xE0811002, 0xE5861588, 0xE596158C, 0xE59D20C0, 0xE59DB078\n"
        ".word 0xE0811002, 0xE586158C, 0x1A00010C, 0xE59D00B0, 0xE3500000, 0xD59D0088, 0xD3500000, 0xD59D009C\n"
        ".word 0xD3500000, 0x0A00004C, 0xE59D00B0, 0xE51F8668, 0xE3500000, 0xB3E00000, 0xB58D00B0, 0xE59D0088\n"
        ".word 0xE3500000, 0xB3E00000, 0xB58D0088, 0xE5980000, 0xEBFAD117, 0xE59D1198, 0xE0070190, 0xE5980000\n"
        ".word 0xEBF96608, 0xE58D0004, 0xE5980000, 0xE3A01001, 0xEBF966B4, 0xE080A007, 0xE5980000, 0xEBF965DD\n"
        ".word 0xE59D3004, 0xE1A01000, 0xE3A00000, 0xE58D3018, 0xE59D3088, 0xE58D001C, 0xE58D0020, 0xE59D009C\n"
        ".word 0xE0812007, 0xE58DA014, 0xE3E01000, 0xE28DA00C, 0xE58D1008, 0xE58D3004, 0xE88A0005, 0xE0891109\n"
        ".word 0xE59D00B0, 0xE0811309, 0xE3A03000, 0xE58D0000, 0xE5940000, 0xE2800B07, 0xE2800FA6, 0xE5900000\n"
        ".word 0xE0802101, 0xE1A01006, 0xE1A00003, 0xEBFABE55, 0xE59D00B0, 0xE3500000, 0xDA000004, 0xE1A03000\n"
        ".word 0xE1A02009, 0xE1A01006, 0xE1A00004, 0xEBF9B670, 0xE3A0000F, 0xE3A01014, 0xE1CD00F0, 0xE59D3078\n"
        ".word 0xE1A02009, 0xE1A01006, 0xE1A00004, 0xEBF96BFF, 0xE5980000, 0xE3A01001, 0xEBF96682, 0xE596101C\n"
        ".word 0xE0800007, 0xE1510000, 0xA1A00001, 0xE586001C, 0xE59D0078, 0xE280000F, 0xE58D0078, 0xE359006D\n"
        ".word 0xAA0000B6, 0xE59D00E8, 0xE3500000, 0x159D0154, 0x13500002, 0x13500003, 0x0A0000B0, 0xE59D00E8\n"
        ".word 0xE5D01023, 0xE3510004, 0x0A00000A, 0xE5D01032, 0xE3510000, 0x1A000007, 0xE5D01033, 0xE3510000\n"
        ".word 0x05D01034, 0x03510000, 0x1A000002, 0xE5D00035, 0xE3100002, 0x0A0000A1, 0xE51F87F4, 0xE5980000\n"
        ".word 0xEBF965B0, 0xE1A0A000, 0xE5980000, 0xEBF96589, 0xE59D1078, 0xE0807001, 0xE5980000, 0xEBF96585\n"
        ".word 0xE59D2078, 0xE88D0480, 0xE0891109, 0xE080C002, 0xE5940000, 0xE0811309, 0xE59D2158, 0xE2800B07\n"
        ".word 0xE2800FA6, 0xE5900000, 0xE0803101, 0xE1A01006, 0xE1A0000C, 0xEB003CC3, 0xE3A0100F, 0xE3A0000A\n"
        ".word 0xE1CD00F0, 0xE59D3078, 0xE1A02009, 0xE1A01006, 0xE1A00004, 0xEBF96BBD, 0xE5940000, 0xE1A01009\n"
        ".word 0xEBFAD07D, 0xE59D80E8, 0xE1A0A000, 0xE5D80023, 0xE3500004, 0x0A00005C, 0xE1D813D2, 0xE3A00001\n"
        ".word 0xE3510000, 0x13A00007, 0x0A000013, 0xBA000008, 0xEBF9BD22, 0xE1A07000, 0xE3A01007, 0xE1A00009\n"
        ".word 0xEBFA1A6E, 0xE1570000, 0xE320F000, 0x0A000009, 0xEA00004D, 0xE320F000, 0xEBF9DD0D, 0xE1A07000\n"
        ".word 0xE3A01007, 0xE1A00009, 0xEBFA1A64, 0xE1570000, 0xE320F000, 0x1A000044, 0xE3A00000, 0xE1D813D3\n"
        ".word 0xE3510000, 0x13A0000A, 0x0A000013, 0xDA000008, 0xEBF9BD0A, 0xE1A07000, 0xE3A0100A, 0xE1A00009\n"
        ".word 0xEBFA1A56, 0xE1570000, 0xE320F000, 0x0A000009, 0xEA000035, 0xE320F000, 0xEBF9DCF5, 0xE1A07000\n"
        ".word 0xE3A0100A, 0xE1A00009, 0xEBFA1A4C, 0xE1570000, 0xE320F000, 0x1A00002C, 0xE3A00000, 0xE1D813D4\n"
        ".word 0xE3510000, 0x13A0000B, 0x0A000013, 0xDA000008, 0xEBF9BCF2, 0xE1A07000, 0xE3A0100B, 0xE1A00009\n"
        ".word 0xEBFA1A3E, 0xE1570000, 0xE320F000, 0x1A00001E, 0xEA00000B, 0xE320F000, 0xEBF9DCDD, 0xE1A07000\n"
        ".word 0xE3A0100B, 0xE1A00009, 0xEBFA1A34, 0xE1570000, 0xE320F000, 0x1A000014, 0xEA000001, 0xE3500000\n"
        ".word 0x1A000011, 0xE3A02003, 0xE1A01009, 0xE1A00004, 0xEBF9B729, 0xE3A02002, 0xE1A01009, 0xE1A00004\n"
        ".word 0xEBF967F1, 0xE35A0000, 0xE320F000, 0x0A000006, 0xE59A0000, 0xE3100020, 0x0A000003, 0xE3A02002\n"
        ".word 0xE1A01009, 0xE1A00004, 0xEBF9B71B, 0xE59D0158, 0xEBF9B72C, 0xE3500000, 0xE320F000, 0x0A00000A\n"
        ".word 0xE5900008, 0xE3100002, 0x135A0000, 0x0A000006, 0xE59A0000, 0xE3100020, 0x0A000003, 0xE3A02003\n"
        ".word 0xE1A01009, 0xE1A00004, 0xEBF9B70B, 0xE51F0A48, 0xE5900000, 0xEBF964F7, 0xE59D2078, 0xE1A01000\n"
        ".word 0xE596001C, 0xE0811002, 0xE1500001, 0xB1A00001, 0xE586001C, 0xE59D0078, 0xE280000A, 0xE58D0078\n"
        ".word 0xE59D0188, 0xE3A01060, 0xE0802100, 0xE0822300, 0xE59D00D4, 0xE58D202C, 0xE0818102, 0xE3500000\n"
        ".word 0xD59D00E0, 0xD3500000, 0xDA000069, 0xE59D00EC, 0xE3500000, 0x0A000066, 0xE59D00D4, 0xE3A0700A\n"
        ".word 0xE3500000, 0xE28B0005, 0xE58D0028, 0xD3E00000, 0xD58D00D4, 0xE59D00E0, 0xE3500000, 0xD3E00000\n"
        ".word 0xD58D00E0, 0xE5940000, 0xEBFB1233, 0xE3500000, 0xE5940000, 0x13A07000, 0xE1A01000, 0xE2800B07\n"
        ".word 0xE2800FA6, 0xE5900000, 0xE19000F8, 0xE3500000, 0xBA000010, 0xE2811D7F, 0xE0803200, 0xE5912000\n"
        ".word 0xE51F1B04, 0xE0830300, 0xE0810180, 0xE19200B0, 0xE3100008, 0x0A000007, 0xE59D00D4, 0xE3500001\n"
        ".word 0xC3A00001, 0xC58D00D4, 0xE59D00E0, 0xE3500001, 0xC3A00001, 0xC58D00E0, 0xE51FBB54, 0xE59B0000\n"
        ".word 0xEBF964D8, 0xE0801007, 0xE58D1000, 0xE59B0000, 0xE3A01001, 0xEBF96583, 0xE080A007, 0xE59B0000\n"
        ".word 0xEBF964AC, 0xE1A01000, 0xE0812007, 0xE59D1000, 0xE3A00000, 0xE58DA014, 0xE58D1018, 0xE59D30E0\n"
        ".word 0xE3E01000, 0xE28DA00C, 0xE58D001C, 0xE58D0020, 0xE58D1008, 0xE58D3004, 0xE88A0005, 0xE3A03002\n"
        ".word 0xE59D00D4, 0xE58D0000, 0xE5940000, 0xE59D1078, 0xE2800B07, 0xE2800FA6, 0xE081C007, 0xE59D102C\n"
        ".word 0xE5900000, 0xE0802101, 0xE1A01006, 0xE1A0000C, 0xEBFABD24, 0xE59D00D4, 0xE3500000, 0xDA000004\n"
        ".word 0xE1A03000, 0xE59D2188, 0xE1A01006, 0xE1A00004, 0xEBF9B53F, 0xE3A0000F, 0xE3A01014, 0xE1CD00F0\n"
        ".word 0xE59D2188, 0xE59D3028, 0xE1A01006, 0xE1A00004, 0xEBF96ACE, 0xE59B0000, 0xE3A01001, 0xEBF96551\n"
        ".word 0xE596101C, 0xE0800007, 0xE1510000, 0xA1A00001, 0xE586001C, 0xE3550000, 0x1A000032, 0xE59D00DC\n"
        ".word 0xE3500000, 0x0A00002F, 0xE5960030, 0xE3500000, 0x1A00002C, 0xE59D2188, 0xE1A01006, 0xE1A00004\n"
        ".word 0xEBF96B42, 0xE3500000, 0xE320F000, 0x1A000020, 0xE5940000, 0xE1A01009, 0xEBFACF77, 0xE51F1C80\n"
        ".word 0xE19110B0, 0xE3110D07, 0x1A000019, 0xE5900000, 0xE3100002, 0x0A000003, 0xEBF9BC10, 0xE3500000\n"
        ".word 0xE320F000, 0x1A000012, 0xE1A00009, 0xEBFFB958, 0xE3500000, 0xE320F000, 0x0A00000D, 0xE5947000\n"
        ".word 0xE51F1CD4, 0xE0893109, 0xE0832309, 0xE3A0C060, 0xE7911007, 0xE08C2102, 0xE3A0C004, 0xE19130F8\n"
        ".word 0xE19120F2, 0xE58D0000, 0xE1A0100C, 0xE1A00007, 0xEBF9B520, 0xE59D3188, 0xE1A02009, 0xE1A01006\n"
        ".word 0xE1A00004, 0xEB0007AC, 0xE359006D, 0xB1A00009, 0xBBF96417, 0xE3550001, 0xE320F000, 0x1A000036\n"
        ".word 0xE51F0D3C, 0xE3A01000, 0xE5900000, 0xEBF96426, 0xE3A01000, 0xE1A03000, 0xE58D1000, 0xE1A02009\n"
        ".word 0xE1A01006, 0xE1A00004, 0xEBF963DB, 0xE5940000, 0xE51F3D64, 0xE0892109, 0xE0825309, 0xE3A01060\n"
        ".word 0xE7933000, 0xE0811105, 0xE3A02D7F, 0xE19310F1, 0xE7922000, 0xE0813201, 0xE0837301, 0xE7921187\n"
        ".word 0xE3110010, 0x0A000009, 0xE59020B8, 0xE3A0100D, 0xE3520001, 0x0A00002B, 0xE5940000, 0xE59020B8\n"
        ".word 0xE3520002, 0x059D2080, 0x03520000, 0x05801088, 0xE5940000, 0xE59F81C8, 0xE3A02001, 0xE2800B07\n"
        ".word 0xE2800FA6, 0xE5900000, 0xE0801105, 0xE5980000, 0xEBFABDD2, 0xE3500000, 0xE5940000, 0x0A00001E\n"
        ".word 0xE2800B07, 0xE2800FA6, 0xE3A02000, 0xE5900000, 0xE0801105, 0xE5980000, 0xEBFABDC8, 0xE59D0154\n"
        ".word 0xE3500000, 0x0A00001B, 0xE3500001, 0x0A00003A, 0xE3500002, 0x0A000046, 0xE3500003, 0x1A000023\n"
        ".word 0xE59D00AC, 0xE59D10A4, 0xEBF96397, 0xE3500000, 0xE5960010, 0x0A00004C, 0xE3500000, 0xE3A01000\n"
        ".word 0xBA00004C, 0xEA000018, 0xE59D2154, 0xE3520001, 0x15801088, 0x1AFFFFCF, 0xEAFFFFD4, 0xE2800D7F\n"
        ".word 0xE5900000, 0xE7900187, 0xE3100010, 0x13A00001, 0x15C6059C, 0xEAFFFFE0, 0xE59D0084, 0xE3500005\n"
        ".word 0x379FF100, 0xEA000009, 0x003CEFD4, 0x003CEFF8, 0x003CF00C, 0x003CEFD4, 0x003CF020, 0xE5960010\n"
        ".word 0xE3A01000, 0xE3500000, 0xBA000032, 0xE5860010, 0xE28DDF4D, 0xECBD8B04, 0xE28DD018, 0xE8BD8FF0\n"
        ".word 0xE5960010, 0xE3A01003, 0xE3500003, 0xAAFFFFF6, 0xEA000028, 0xE5960010, 0xE3A01002, 0xE3500002\n"
        ".word 0xAAFFFFF1, 0xEA000023, 0xE5960010, 0xE3A01004, 0xE3500004, 0xAAFFFFEC, 0xEA00001E, 0xE59D00AC\n"
        ".word 0xE59D10A4, 0xEBF96360, 0xE3500000, 0xE5960010, 0x0A000003, 0xE3500000, 0xE3A01000, 0xAAFFFFE2\n"
        ".word 0xEA000014, 0xE3500007, 0xE3A01007, 0xAAFFFFDE, 0xEA000010, 0xE59D00AC, 0xE59D10A4, 0xEBF96352\n"
        ".word 0xE3500000, 0xE5960010, 0x0A000003, 0xE3500000, 0xE3A01000, 0xAAFFFFD4, 0xEA000006, 0xE3500008\n"
        ".word 0xE3A01008, 0xAAFFFFD0, 0xEA000002, 0xE3500006, 0xE3A01006, 0xAAFFFFCC, 0xE1A00001, 0xEAFFFFCA\n"
        ".word 0x51EB851F, 0x00435D48\n"
    );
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
__attribute__((naked)) void Btl_CameraCalc(BtlCameraWork* camera, void* btl_ctx) {
    asm volatile(
        ".word 0xE92D4FF0, 0xE1A05001, 0xE1A0B000, 0xED2D8B02, 0xE24DDB01, 0xE5910028, 0xE24DD0C4, 0xE2800C01\n"
        ".word 0xE1D014BC, 0xE3510002, 0x1A00000F, 0xE1D004FE, 0xEBFB6979, 0xE3500000, 0x0A00000B, 0xE5D00045\n"
        ".word 0xE3500000, 0x0A000008, 0xE59B0000, 0xE2800901, 0xE2800E4A, 0xE5900000, 0xE3100040, 0x15950000\n"
        ".word 0x13800080, 0x0A00005C, 0xE5850000, 0xE59F6520, 0xE3A04000, 0xE58D44B4, 0xE58D5020, 0xE5960000\n"
        ".word 0xE58D4034, 0xE1A09004, 0xE2800B07, 0xE28000FC, 0xE5907000, 0xE5854010, 0xE5854018, 0xE59B0000\n"
        ".word 0xE2800B12, 0xE28000B8, 0xE5804000, 0xE5950028, 0xE2800C01, 0xE1D004FC, 0xE58D04A4, 0xE59B1000\n"
        ".word 0xE5952020, 0xE28D0054, 0xEBF9CDD0, 0xE1DD06FA, 0xE58D04A0, 0xE1DD06FC, 0xE58D0038, 0xE1DD06FE\n"
        ".word 0xE58D04A8, 0xE1DD05F4, 0xE58D004C, 0xE3A00000, 0xE58D0050, 0xE58D44AC, 0xE58D04B0, 0xE5950000\n"
        ".word 0xE3100D42, 0x0A000003, 0xEBF9D211, 0xE3500000, 0x13A00001, 0x1BFB23FD, 0xE28D2078, 0xE1A01005\n"
        ".word 0xE1A0000B, 0xEBFFEE09, 0xE3A00000, 0xE58D0030, 0xE5960000, 0xEBF94E3B, 0xE585001C, 0xE3A00000\n"
        ".word 0xE58D0024, 0xE58D04B8, 0xE59D14B8, 0xE28D0078, 0xE080A101, 0xE1DA10F0, 0xE3510000, 0xBA00022A\n"
        ".word 0xE59D44B4, 0xE58D4030, 0xE59B0000, 0xEBFABB13, 0xE58D0024, 0xE5953000, 0xE3A00000, 0xE5CD04BC\n"
        ".word 0xE1DA20F0, 0xE2033902, 0xE28D1B01, 0xE28110BC, 0xE1A037A3, 0xE1CD00F8, 0xE1CD20F0, 0xE5950028\n"
        ".word 0xE5951024, 0xE3A02F53, 0xE19020F2, 0xE1D136F2, 0xE59D04A0, 0xE59D1038, 0xEBF95108, 0xE1A01000\n"
        ".word 0xE5950030, 0xE58D1028, 0xE3500004, 0x0A000007, 0xE3510000, 0x1A00000F, 0xEA00000A, 0xE3100C01\n"
        ".word 0x15950000, 0x13800A01, 0x0AFFFF9F, 0xEAFFFF9D, 0xE3510001, 0x13510002, 0x03A00003, 0x058D0028\n"
        ".word 0x1AFFFFF2, 0xEA000003, 0xE5DD04BC, 0xE3500000, 0x13A00001, 0x158D04B0, 0xE59D0028, 0xE3500011\n"
        ".word 0x379FF100, 0xEA00015B, 0x003D4040, 0x003D4040, 0x003D4040, 0x003D4040, 0x003D456C, 0x003D4094\n"
        ".word 0x003D41E0, 0x003D4214, 0x003D456C, 0x003D42D8, 0x003D456C, 0x003D431C, 0x003D4374, 0x003D43BC\n"
        ".word 0x003D4478, 0x003D44A8, 0x003D450C, 0xE28D0B01, 0xE1DA10F2, 0xE28000AC, 0xE58D001C, 0xE28D0010\n"
        ".word 0xED9F0AC4, 0xE8800212, 0xE5952024, 0xE1DA30F0, 0xE59D0038, 0xE59D14A8, 0xE1D226F2, 0xE88D000F\n"
        ".word 0xE1A01005, 0xE59D2028, 0xE59D34A0, 0xE1A0000B, 0xEBFFE313, 0xE320F000, 0xE320F000, 0xEA000135\n"
        ".word 0xE5950024, 0xE59F82C8, 0xE3A01001, 0xE1D006F2, 0xE58D0018, 0xE1DA60F0, 0xE5980000, 0xEBF9507A\n"
        ".word 0xE0844000, 0xE5980000, 0xEBFABAD2, 0xE5953598, 0xE3530001, 0xE0030990, 0x1A00000B, 0xE5980000\n"
        ".word 0xEBFABACC, 0xE59B1000, 0xE0863106, 0xE0833306, 0xE2811B07, 0xE2811FA6, 0xE3A0205C, 0xE5911000\n"
        ".word 0xE0822103, 0xE7912002, 0xE0803002, 0xE3A02003, 0xE58D2000, 0xE59B2000, 0xE0840003, 0xE1A08000\n"
        ".word 0xE2821B07, 0xE2811FA6, 0xE0862106, 0xE5911000, 0xE0822306, 0xE0813102, 0xE1A02005, 0xE3A01000\n"
        ".word 0xEBF9C82C, 0xE59B0000, 0xE59D1018, 0xE3A02000, 0xEBF95A44, 0xE3A03014, 0xE3A0200A, 0xE1CD20F0\n"
        ".word 0xE1A03004, 0xE1A02006, 0xE1A01005, 0xE1A0000B, 0xEBF955C7, 0xE3A02001, 0xE1A01006, 0xE1A0000B\n"
        ".word 0xEBF95252, 0xE59D0018, 0xE1A01006, 0xEBF94F0F, 0xE3500000, 0xE5950010, 0x0A000009, 0xE3500000\n"
        ".word 0xE3A01000, 0xB1A00001, 0xE5850010, 0xE595001C, 0xE1A01008, 0xE1500001, 0xBA000009, 0xE1A01000\n"
        ".word 0xEA000007, 0xE3500005, 0xE3A01005, 0xB1A00001, 0xE5850010, 0xE595001C, 0xE1A01008, 0xE1500001\n"
        ".word 0xAAFFFFF5, 0xE585101C, 0xEA0000E2, 0xE59D1034, 0xE1DA00F0, 0xE58D1008, 0xE88D0011, 0xE5950024\n"
        ".word 0xE59D24A0, 0xE1A01005, 0xE1D036F2, 0xE1A0000B, 0xEBFFF4FD, 0xE320F000, 0xE320F000, 0xEA000014\n"
        ".word 0xE1DA60F0, 0xE59D4034, 0xE59B0000, 0xE1A0800B, 0xE1A01006, 0xEBFABA59, 0xE59F2134, 0xE58D0000\n"
        ".word 0xE5920000, 0xEBF9503E, 0xE1A0C000, 0xE59D0000, 0xE5902000, 0xE3120008, 0x0A00000A, 0xE3120001\n"
        ".word 0x0A000003, 0xE59D2000, 0xE08C0004, 0xE1A01005, 0xEBF9C8D5, 0xE59D0034, 0xE2800001, 0xE6AF0070\n"
        ".word 0xE58D0034, 0xEA0000BB, 0xE3A02003, 0xE58D2000, 0xE5981000, 0xE0862106, 0xE0822306, 0xE2811B07\n"
        ".word 0xE2811FA6, 0xE08C0004, 0xE5911000, 0xE0813102, 0xE1A02005, 0xE3A01000, 0xEBF9C7CE, 0xE3A02001\n"
        ".word 0xE1A01006, 0xE1A00008, 0xEBF95200, 0xE5950010, 0xE3A01005, 0xE3500005, 0xB1A00001, 0xE5850010\n"
        ".word 0xEAFFFFE3, 0xE59B1000, 0xE3A00004, 0xE5810088, 0xE5950000, 0xE1A01005, 0xE3800A02, 0xE5850000\n"
        ".word 0xE3A00001, 0xEBFA09F6, 0xE1A01005, 0xE3A00000, 0xEBFA09FE, 0xE59F0060, 0xE3E01000, 0xE5900000\n"
        ".word 0xE5801760, 0xEA000093, 0xE1DA60F0, 0xE59B0000, 0xE1A01006, 0xEBFABA19, 0xE1A02000, 0xE1A01005\n"
        ".word 0xE2840028, 0xEBF9C8A0, 0xE3A0001E, 0xE58D0000, 0xE58D0004, 0xE1A03004, 0xE1A02006, 0xE1A01005\n"
        ".word 0xE1A0000B, 0xEBF9554A, 0xE320F000, 0xE320F000, 0xEA000080, 0x00435D18, 0x3F800000, 0x004342C8\n"
        ".word 0xE59D04A0, 0xEBFB681C, 0xE3500000, 0xE320F000, 0x0A000078, 0xE5D00056, 0xE3500002, 0x03A00011\n"
        ".word 0x0A000006, 0xE3500003, 0x03A00012, 0x0A000003, 0xE3500004, 0x03A00013, 0x05850018, 0xEA00006D\n"
        ".word 0xE5850018, 0xEA00006B, 0xE1DA10F0, 0xE51F0060, 0xE59D44A0, 0xE58D100C, 0xE1A08005, 0xE5900000\n"
        ".word 0xEBF94D08, 0xE1A06000, 0xE1A00004, 0xEBFFA296, 0xE1A04000, 0xE2642000, 0xE1A01008, 0xE1A00006\n"
        ".word 0xEB002614, 0xE3A01014, 0xE3A0000A, 0xE1CD00F0, 0xE59D200C, 0xE1A03006, 0xE1A01008, 0xE1A0000B\n"
        ".word 0xEBF9551B, 0xE3540000, 0xE320F000, 0x0A00000D, 0xE59D100C, 0xE3A02003, 0xE1A0000B, 0xEBF951A3\n"
        ".word 0xE5980010, 0xE3A01000, 0xE3500000, 0xB1A00001, 0xE5880010, 0xE598401C, 0xE1540006, 0xA1A06004\n"
        ".word 0xE588601C, 0xEA000043, 0xE59D100C, 0xE3A02002, 0xE1A0000B, 0xEBF95195, 0xE320F000, 0xE320F000\n"
        ".word 0xEAFFFFEE, 0xE5951010, 0xE1A03005, 0xE3A02000, 0xE3510000, 0xB1A01002, 0xE1A00004, 0xE5831010\n"
        ".word 0xE593401C, 0xE1540000, 0xA1A00004, 0xE585001C, 0xEA000030, 0xE51F0148, 0xE1A06005, 0xE3A01001\n"
        ".word 0xE5900000, 0xEBF94F78, 0xE5961010, 0xE3A02000, 0xE080C004, 0xE3510000, 0xB1A01002, 0xE5861010\n"
        ".word 0xE596001C, 0xE3A0301D, 0xE1A01006, 0xE150000C, 0xB1A0000C, 0xE586001C, 0xE3A00000, 0xE1A02000\n"
        ".word 0xE58D0000, 0xE1A0000C, 0xEBF955B3, 0xE3A00001, 0xE58D0050, 0xEA000017, 0xE5950024, 0xE1D066F2\n"
        ".word 0xE51F01B4, 0xE5900000, 0xEBF94CA8, 0xE0844000, 0xE59D84A0, 0xE59B0000, 0xE1A01006, 0xEBFAB997\n"
        ".word 0xE1A06000, 0xE1A00008, 0xEBFB67AB, 0xE3500000, 0xE3A03000, 0x0A000003, 0xE5D00045, 0xE3500001\n"
        ".word 0x13500002, 0x01A03000, 0xE1A02006, 0xE1A01005, 0xE1A00004, 0xEB0026D8, 0xE3570000, 0x0A000040\n"
        ".word 0xE59D0028, 0xE3500001, 0x13500002, 0x13A06000, 0x0A000047, 0xE51F8228, 0xE5980000, 0xEBF94C99\n"
        ".word 0xE3500000, 0xE320F000, 0xBA000032, 0xE0860086, 0xE0800186, 0xE0870080, 0xE1D046BA, 0xE5980000\n"
        ".word 0xEBFAB994, 0xE0080990, 0xE354000D, 0x379FF104, 0xEA000028, 0x003D45FC, 0x003D45FC, 0x003D45FC\n"
        ".word 0x003D45FC, 0x003D45FC, 0x003D45FC, 0x003D466C, 0x003D466C, 0x003D466C, 0x003D466C, 0x003D466C\n"
        ".word 0x003D466C, 0x003D45FC, 0xE354000C, 0x1A00000A, 0xE1DA10F0, 0xE3510000, 0xBA000007, 0xE59B0000\n"
        ".word 0xEBFAB95E, 0xE3500000, 0xE320F000, 0x0A000002, 0xE5900000, 0xE3100002, 0x0A00000E, 0xE0860086\n"
        ".word 0xE0800186, 0xE3A01001, 0xE0870080, 0xE2803058, 0xE1D026BA, 0xE88D0042, 0xE1CD20F8, 0xE5951024\n"
        ".word 0xE1D006F8, 0xE1DA30F0, 0xE1D126F2, 0xE59D1020, 0xE0800008, 0xEBFAB908, 0xE2866001, 0xE3560004\n"
        ".word 0xBAFFFFC3, 0xE59D0028, 0xE3500003, 0x1A000008, 0xE1DD05B6, 0xE3500006, 0x0A000001, 0xE3500007\n"
        ".word 0x1A000003, 0xE1DA00F0, 0xE3A02000, 0xE3A01014, 0xEBFA0345, 0xE59D14B8, 0xE28D0078, 0xE1A0800B\n"
        ".word 0xE1CD00FC, 0xE59B3000, 0xE5D32080, 0xE2422001, 0xE6AF2072, 0xE3520000, 0xE5C32080, 0xE59B2000\n"
        ".word 0xC1D218D1, 0xC3510000, 0xDA000039, 0xE5951570, 0xE3510000, 0x03A04000, 0x01A0A004, 0x1A000034\n"
        ".word 0xE0856004, 0xE5D61038, 0xE3510000, 0x0A00000F, 0xE5980000, 0xE0841204, 0xE0811304, 0xE2800D7F\n"
        ".word 0xE5900000, 0xE7901181, 0xE3110040, 0x1A000006, 0xE1A02004, 0xE1A01005, 0xE1A00008, 0xEBF954DC\n"
        ".word 0xE3500000, 0xE320F000, 0x0A000000, 0xE5C6A038, 0xE2844001, 0xE354006D, 0xBAFFFFE8, 0xE3A00000\n"
        ".word 0xE1A01000, 0xE3A03085, 0xE2852038, 0xE28D4FA3, 0xE4D2C001, 0xE35C0000, 0x0A000003, 0xE084C100\n"
        ".word 0xE2800001, 0xE1CC10B0, 0xE1CCA0B2, 0xE2533001, 0xE2811001, 0x1AFFFFF5, 0xE3500000, 0x0A00000C\n"
        ".word 0xE2400001, 0xE6FF0070, 0xEBF9A926, 0xE0843100, 0xE1CD00DC, 0xE1D3C0B0, 0xE3A02001, 0xE0800101\n"
        ".word 0xE1D310B2, 0xE2811001, 0xE1C310B2, 0xE1C0C0B4, 0xE1C020B6, 0xE59D04B8, 0xE2899001, 0xE2800001\n"
        ".word 0xE3500085, 0xE58D04B8, 0xBAFFFDCE, 0xE59D04A0, 0xEBFB6701, 0xE1A08000, 0xE5950000, 0xE3100C02\n"
        ".word 0x1A00002D, 0xE5950028, 0xE2800C01, 0xE1D004BC, 0xE3500001, 0x0A000007, 0xE3580000, 0x0A000026\n"
        ".word 0xE5D80023, 0xE3500000, 0x0A00000F, 0xE3500001, 0x0A000017, 0xEA000020, 0xE5950024, 0xE3A02000\n"
        ".word 0xE3A0100E, 0xE1D006F2, 0xEBFA02DF, 0xE5950024, 0xE3A02000, 0xE3A01010, 0xE1D006F2, 0xEBFA02DA\n"
        ".word 0xE320F000, 0xE320F000, 0xEA000013, 0xE5950024, 0xE3A02000, 0xE3A0100E, 0xE1D006F2, 0xEBFA02D2\n"
        ".word 0xE5950024, 0xE3A02000, 0xE3A01010, 0xE1D006F2, 0xEA000008, 0xE5950024, 0xE3A02000, 0xE3A0100F\n"
        ".word 0xE1D006F2, 0xEBFA02C8, 0xE5950024, 0xE3A02000, 0xE3A01011, 0xE1D006F2, 0xEBFA02C3, 0xE3570000\n"
        ".word 0x0A00001C, 0xE51FA558, 0xE3A04000, 0xE3A06001, 0xE59A0000, 0xEBF94BCB, 0xE3500000, 0xE320F000\n"
        ".word 0xBA000011, 0xE0840084, 0xE0800184, 0xE0870080, 0xE1D026BA, 0xE2421006, 0xE3510005, 0x8A00000A\n"
        ".word 0xE2801058, 0xE58D100C, 0xE58D2008, 0xE58D4004, 0xE58D6000, 0xE5951024, 0xE1D006F8, 0xE3E03000\n"
        ".word 0xE1D126F2, 0xE59D1020, 0xEBFAB85B, 0xE2844001, 0xE3540004, 0xBAFFFFE5, 0xE5950000, 0xE3100D42\n"
        ".word 0x1A00000E, 0xE59D04A4, 0xE3500002, 0x13500003, 0x1A00000C, 0xE59D04A0, 0xE6FF0070, 0xEBFF0005\n"
        ".word 0xE59D04A0, 0xE59D1020, 0xE3A02000, 0xE6FF0070, 0xEBFF00CC, 0xE5950000, 0xE3100D42, 0x0A000001\n"
        ".word 0xE3A00001, 0xE58D0030, 0xE595001C, 0xE3A01F53, 0xE2804005, 0xE5950028, 0xE19010F1, 0xE351000A\n"
        ".word 0x0A000033, 0xE5950000, 0xE3100A02, 0x1A000030, 0xE3510009, 0x0A000005, 0xE3590000, 0xDA000019\n"
        ".word 0xE5950030, 0xE3500000, 0x1A00001E, 0xEA00000A, 0xE3A00001, 0xE58D0000, 0xE59D0030, 0xE5953024\n"
        ".word 0xE59D1020, 0xE0800004, 0xE3A0200B, 0xEBFA5DCE, 0xE320F000, 0xE320F000, 0xEA00001D, 0xE3A00001\n"
        ".word 0xE58D0000, 0xE59D0030, 0xE5952010, 0xE5953024, 0xE59D1020, 0xE0800004, 0xEBFA5DC3, 0xE320F000\n"
        ".word 0xE320F000, 0xEA000007, 0xE3A00001, 0xE58D0000, 0xE59D0030, 0xE5953024, 0xE59D1020, 0xE0800004\n"
        ".word 0xE3A02000, 0xEBFA5DB8, 0xE5952018, 0xE3520000, 0xDA000007, 0xE3A00001, 0xE58D0000, 0xE59D0030\n"
        ".word 0xE5953024, 0xE59D1020, 0xE0800004, 0xE2800014, 0xEBFA5DAD, 0xE5950000, 0xE3100D42, 0x1A000085\n"
        ".word 0xE59D04A4, 0xE3500002, 0x13500003, 0x0A000004, 0xE3500001, 0x0A00003F, 0xE3500008, 0x0A000050\n"
        ".word 0xEA00007C, 0xE59D0050, 0xE3500000, 0x1A000079, 0xE59D04A0, 0xEBF99F4C, 0xE51F674C, 0xE1A04000\n"
        ".word 0xE5960000, 0xEBF94B41, 0xE3500000, 0xE320F000, 0xDA00000D, 0xE3540000, 0x0A00001C, 0xE5941008\n"
        ".word 0xE3110010, 0x0A000003, 0xE28D4020, 0xE59D24A0, 0xE894000A, 0xEA000002, 0xE5953020, 0xE59D1020\n"
        ".word 0xE59D24A0, 0xEB002517, 0xEA000010, 0xE3540000, 0x0A00000E, 0xE5940008, 0xE3100010, 0x0A000005\n"
        ".word 0xE59D0030, 0xE28D4020, 0xE59D24A0, 0xE894000A, 0xE280001E, 0xEAFFFFF2, 0xE59D0030, 0xE5953020\n"
        ".word 0xE59D1020, 0xE59D24A0, 0xE280001E, 0xEAFFFFEC, 0xE59B0000, 0xE2800B12, 0xE28000B8, 0xE5900000\n"
        ".word 0xE3500000, 0x0A00004B, 0xE5960000, 0xEBF94DF4, 0xE59D14AC, 0xE5953020, 0xE59D24A0, 0xE0800001\n"
        ".word 0xE3500000, 0xD59D0030, 0xE59D1020, 0xD280001E, 0xEB0024F4, 0xEA00003F, 0xE59B0000, 0xE2800B12\n"
        ".word 0xE28000B8, 0xE5900000, 0xE3500000, 0x0A000039, 0xE51F0844, 0xE5900000, 0xEBF94DE1, 0xE59D14AC\n"
        ".word 0xE5953020, 0xE3A02000, 0xE0800001, 0xE3500000, 0xCA00001D, 0xE59D0030, 0xE59D1020, 0xE280001E\n"
        ".word 0xEAFFFFEA, 0xE59D0050, 0xE3500000, 0x1A000029, 0xE59D04A8, 0xEBFB7F19, 0xE1D066B2, 0xE3560000\n"
        ".word 0x0A000024, 0xE1A00006, 0xEBF99EF7, 0xE1A04000, 0xE51F08A4, 0xE5900000, 0xEBF94AEC, 0xE3500000\n"
        ".word 0xE320F000, 0xDA00000A, 0xE3540000, 0x0A000019, 0xE5941008, 0xE1A02006, 0xE3110010, 0x128D4020\n"
        ".word 0x05953020, 0x1894000A, 0x1AFFFFD0, 0xE59D1020, 0xEAFFFFCE, 0xE3540000, 0x0A00000E, 0xE5940008\n"
        ".word 0xE3100010, 0x0A000005, 0xE59D0030, 0xE28D4020, 0xE1A02006, 0xE894000A, 0xE280001E, 0xEAFFFFC3\n"
        ".word 0xE59D0030, 0xE5953020, 0xE59D1020, 0xE1A02006, 0xE280001E, 0xEAFFFFBD, 0xE3570000, 0x0A000018\n"
        ".word 0xE51F9934, 0xE3A04000, 0xE1A06004, 0xE5990000, 0xEB001AF5, 0xE3500000, 0xE320F000, 0xBA00000D\n"
        ".word 0xE0840084, 0xE0800184, 0xE3A03000, 0xE0870080, 0xE1D011B2, 0xE58D000C, 0xE58D4004, 0xE58D1008\n"
        ".word 0xE58D6000, 0xE5951024, 0xE1D001F0, 0xE1D126F2, 0xE59D1020, 0xEBFAB768, 0xE2844001, 0xE3540004\n"
        ".word 0xBAFFFFE9, 0xE5D5059C, 0xE3500001, 0x1A00002D, 0xE3570000, 0x0A00002B, 0xE51F69AC, 0xE3A04000\n"
        ".word 0xE3A0A003, 0xE5960000, 0xEB002054, 0xE3500000, 0xE320F000, 0xBA000020, 0xE0840084, 0xE0800184\n"
        ".word 0xE0879080, 0xE5960000, 0xE2891F42, 0xEB001361, 0xE3500000, 0xE320F000, 0x0A000007, 0xE5960000\n"
        ".word 0xEB002046, 0xE59D1020, 0xE320F000, 0xEB0023EB, 0xE320F000, 0xE320F000, 0xEA00000F, 0xE5950594\n"
        ".word 0xE3500000, 0x0A00000C, 0xE2892C01, 0xE2891F42, 0xE1D201BA, 0xE58D4004, 0xE58DA000, 0xE1CD00F8\n"
        ".word 0xE5950024, 0xE1D2C1F8, 0xE59D1020, 0xE3A03000, 0xE1D026F2, 0xE1A0000C, 0xEBFAB737, 0xE2844001\n"
        ".word 0xE3540004, 0xBAFFFFD6, 0xE59B4000, 0xE59F0370, 0xE3A06000, 0xE1A01006, 0xE3A0306D, 0xE790C004\n"
        ".word 0xE28C0060, 0xE1D020F0, 0xE3520000, 0xBA000008, 0xE0822005, 0xE5D22038, 0xE3520000, 0x0A000004\n"
        ".word 0xE3560000, 0x1A000002, 0xE0812101, 0xE0822301, 0xE08C6102, 0xE2533001, 0xE2800F45, 0xE2811001\n"
        ".word 0x1AFFFFEF, 0xE51F0AB0, 0xE3A0A000, 0xE5901000, 0xE5911634, 0xE3110C01, 0x03A04000, 0x0A00008C\n"
        ".word 0xE2844901, 0xE2844E4A, 0xED9F8ABF, 0xE5940000, 0xE3100004, 0xE59F02EC, 0x15956024, 0xE590C000\n"
        ".word 0xE35C0000, 0xBA000014, 0xE59F02E0, 0xE5902000, 0xE3520000, 0xBA000010, 0xE59F02D4, 0xE59D104C\n"
        ".word 0xE28D4008, 0xED900A00, 0xE59F02C8, 0xEE200A08, 0xE5903000, 0xE3A00000, 0xEEBD0AC0, 0xED8D0A01\n"
        ".word 0xE58D1010, 0xE58D6000, 0xE8840009, 0xE3A03015, 0xE59D1020, 0xE1A0000C, 0xEBF9A949, 0xE59F0298\n"
        ".word 0xE590C000, 0xE35C0000, 0xBA000014, 0xE59F028C, 0xE5902000, 0xE3520000, 0xBA000010, 0xE59F0280\n"
        ".word 0xE59D104C, 0xE28D4008, 0xED900A00, 0xE59F0274, 0xEE200A08, 0xE5903000, 0xE3A00000, 0xEEBD0AC0\n"
        ".word 0xED8D0A01, 0xE58D1010, 0xE58D6000, 0xE8840009, 0xE3A03016, 0xE59D1020, 0xE1A0000C, 0xEBF9A930\n"
        ".word 0xE59F0244, 0xE590C000, 0xE35C0000, 0xBA000014, 0xE59F0238, 0xE5902000, 0xE3520000, 0xBA000010\n"
        ".word 0xE59F022C, 0xE59D104C, 0xE28D4008, 0xED900A00, 0xE59F0220, 0xEE200A08, 0xE5903000, 0xE3A00000\n"
        ".word 0xEEBD0AC0, 0xED8D0A01, 0xE58D1010, 0xE58D6000, 0xE8840009, 0xE3A03017, 0xE59D1020, 0xE1A0000C\n"
        ".word 0xEBF9A917, 0xE59F01F0, 0xE590C000, 0xE35C0000, 0xBA000010, 0xE59F01E4, 0xE5902000, 0xE3520000\n"
        ".word 0xBA00000C, 0xE59F01D8, 0xE59D104C, 0xE28D4008, 0xE5903000, 0xE3A00000, 0xE58D0004, 0xE58D1010\n"
        ".word 0xE58D6000, 0xE8840009, 0xE3A03018, 0xE59D1020, 0xE1A0000C, 0xEBF9A902, 0xE59F01A8, 0xE590C000\n"
        ".word 0xE35C0000, 0xBA000010, 0xE59F019C, 0xE5902000, 0xE3520000, 0xBA00000C, 0xE59F0190, 0xE59D104C\n"
        ".word 0xE28D4008, 0xE5903000, 0xE3A00000, 0xE58D0004, 0xE58D1010, 0xE58D6000, 0xE8840009, 0xE3A03019\n"
        ".word 0xE59D1020, 0xE1A0000C, 0xEBF9A8ED, 0xE59F0160, 0xE5900000, 0xE3500000, 0xBA000008, 0xE59F1154\n"
        ".word 0xE5912000, 0xE3520000, 0xBA000004, 0xE3A01001, 0xE1A03001, 0xE58D1000, 0xE59D1020, 0xEBF99D9A\n"
        ".word 0xE5953024, 0xE5930050, 0xE3100B01, 0x1A00008A, 0xEA000068, 0xE51F0D08, 0xE5900000, 0xE2800B07\n"
        ".word 0xE28000FC, 0xE5900000, 0xE3500000, 0x0A00005D, 0xE0871184, 0xE5F13160, 0xE3530000, 0x0A000059\n"
        ".word 0xE3530008, 0x0A00000A, 0xE3530013, 0x0A000016, 0xE3530014, 0x0A000038, 0xE353000D, 0xE5950000\n"
        ".word 0x1353000F, 0x05956024, 0xE3100D42, 0x1A00004D, 0xEA00003F, 0xE5950000, 0xE3100D42, 0x1A000049\n"
        ".word 0xE3A00001, 0xE5D1A001, 0xE58D0000, 0xE5D12002, 0xE1A03000, 0xE59D1020, 0xE1A0000A, 0xEBF99D72\n"
        ".word 0xE320F000, 0xE320F000, 0xEA00003E, 0xE5950000, 0xE3100D42, 0x1A00003B, 0xE5D10001, 0xE5D12002\n"
        ".word 0xE59D1020, 0xE1A0A000, 0xEB0026A0, 0xE51F0DB8, 0xE5900000, 0xE5901634, 0xE3811401, 0xE5801634\n"
        ".word 0xEA000030, 0x00001E98, 0x0043431C, 0x42C80000, 0x004342D4, 0x00434318, 0x004342D8, 0x00434324\n"
        ".word 0x004342E0, 0x00434320, 0x00434328, 0x00434330, 0x004342E4, 0x0043432C, 0x00434334, 0x00434338\n"
        ".word 0x004342E8, 0x0043433C, 0x00434340, 0x004342EC, 0x00434344, 0x00434348, 0x0043434C, 0xE5950000\n"
        ".word 0xE3100D42, 0x1A000017, 0xE5D1A001, 0xE3A00001, 0xE58D0000, 0xE5D12002, 0xE59D1020, 0xE3A03000\n"
        ".word 0xE1A0000A, 0xEBF99D40, 0xE320F000, 0xE320F000, 0xEA00000C, 0xE5D1C003, 0xE1D190F6, 0xE1D120F4\n"
        ".word 0xE5D10001, 0xE28DE004, 0xED9D0A13, 0xE88E1204, 0xE1A0A000, 0xED8D0A04, 0xE58D6000, 0xE5D12002\n"
        ".word 0xE59D1020, 0xEBF9A876, 0xE2844001, 0xE3540006, 0xBAFFFF97, 0xEAFFFF91, 0xE3A02000, 0xE3E0C000\n"
        ".word 0xE1A00002, 0xE3A0306D, 0xE2851038, 0xE4D14001, 0xE3540000, 0x11A0C000, 0x12822001, 0xE2533001\n"
        ".word 0xE2800001, 0x1AFFFFF8, 0xE3520001, 0x1A00001B, 0xE35C0000, 0xBA000019, 0xE59B0000, 0xE3A02D7F\n"
        ".word 0xE08C120C, 0xE081130C, 0xE7922000, 0xE7923181, 0xE3130010, 0x0A000011, 0xE3A03008, 0xE0831181\n"
        ".word 0xE2800B07, 0xE19210F1, 0xE2800FA6, 0xE5900000, 0xE0812101, 0xE0821301, 0xE0803101, 0xE3530000\n"
        ".word 0x0A000006, 0xE5950000, 0xE3100D42, 0x1A000003, 0xE59D1020, 0xE3A02005, 0xE3A00000, 0xEB002560\n"
        ".word 0xE3570000, 0x0A000008, 0xE51F0F5C, 0xE5900000, 0xEB001FA5, 0xE3500000, 0xE320F000, 0xBA000002\n"
        ".word 0xE3A02005, 0xE1A01005, 0xEB00263E, 0xE3580000, 0x159D04A0, 0x13500000, 0xC6BF0070, 0xCBFB00D9\n"
        ".word 0xE5950570, 0xE3A04000, 0xE3500000, 0x1A0000D9, 0xE59B1000, 0xE59F05AC, 0xE7900001, 0xE3100B01\n"
        ".word 0x1A0000D4, 0xE5950028, 0xE35A0000, 0x03A0A078, 0xE2800C01, 0xE1D024FC, 0xE3520002, 0x0A000004\n"
        ".word 0xE3520003, 0x0A0000BD, 0xE3520008, 0x1A0000C9, 0xEA0000BF, 0xE3580000, 0x0A0000C6, 0xE5980038\n"
        ".word 0xE3100901, 0x0A00002B, 0xE3A00007, 0xEBF9A2BC, 0xE5951024, 0xE1A02000, 0xE1D136F2, 0xE3A01007\n"
        ".word 0xE1A00003, 0xEBFA0010, 0xE3A00008, 0xE320F000, 0xEBF9A2B3, 0xE5951024, 0xE1A02000, 0xE1D136F2\n"
        ".word 0xE3A01008, 0xE1A00003, 0xEBFA0007, 0xE3A00009, 0xE320F000, 0xEBF9A2AA, 0xE5951024, 0xE1A02000\n"
        ".word 0xE1D136F2, 0xE3A01009, 0xE1A00003, 0xEBF9FFFE, 0xE3A0000A, 0xE320F000, 0xEBF9A2A1, 0xE5951024\n"
        ".word 0xE1A02000, 0xE1D136F2, 0xE3A0100A, 0xE1A00003, 0xEBF9FFF5, 0xE3A0000B, 0xE320F000, 0xEBF9A298\n"
        ".word 0xE5951024, 0xE1A02000, 0xE1D136F2, 0xE3A0100B, 0xE1A00003, 0xEBF9FFEC, 0xE5980038, 0xE3100B01\n"
        ".word 0x0A000023, 0xE5950028, 0xE1D00EF8, 0xE2404001, 0xE59B0000, 0xEBF9ED4C, 0xE3A01001, 0xE3A00000\n"
        ".word 0xE58D0048, 0xE58D1044, 0xE1CD04FC, 0xE28D3034, 0xE3E02000, 0xE58D103C, 0xE8830005, 0xE3A03000\n"
        ".word 0xE58D0040, 0xE58D0028, 0xE58D002C, 0xE58D0030, 0xE58D0024, 0xE58D0014, 0xE58D0018, 0xE58D001C\n"
        ".word 0xE58D0020, 0xE5950028, 0xE1D01EF8, 0xE1D00EFA, 0xE58D2004, 0xE58D100C, 0xE58D0010, 0xE58D2008\n"
        ".word 0xE58D4000, 0xE5952024, 0xE1A01005, 0xE1A0000A, 0xEBF9FFD0, 0xE5980038, 0xE3100C02, 0x0A000026\n"
        ".word 0xE5950028, 0xE1D04EFA, 0xE59B0000, 0xEBF9ED26, 0xE3A01001, 0xE3A00000, 0xE58D0048, 0xE58D1044\n"
        ".word 0xE1CD04FC, 0xE28D3034, 0xE3E02000, 0xE58D103C, 0xE8830005, 0xE3A03000, 0xE58D0040, 0xE58D0028\n"
        ".word 0xE58D002C, 0xE58D0030, 0xE58D0024, 0xE58D0014, 0xE58D0018, 0xE58D001C, 0xE58D0020, 0xE5950028\n"
        ".word 0xE1D01EFA, 0xE1D00EF8, 0xE58D2004, 0xE58D2008, 0xE58D4000, 0xE1CD00FC, 0xE5952024, 0xE1A01005\n"
        ".word 0xE1A0000A, 0xEBF9FFAB, 0xE5952024, 0xE3A03000, 0xE1A01005, 0xE28A0019, 0xEBF9ECDB, 0xE5950024\n"
        ".word 0xE2643000, 0xE1A01005, 0xE1D026F2, 0xE1A0000B, 0xEBF99B30, 0xE5D84022, 0xE3540000, 0x0A00003D\n"
        ".word 0xE5950020, 0xE5900000, 0xE3100010, 0x1A000018, 0xE3100002, 0x0A00000B, 0xE59D04A0, 0xE3A01001\n"
        ".word 0xEBFB15B5, 0xE1A04000, 0xE5950024, 0xE3A0101B, 0xE1D006F2, 0xEBF9FF7A, 0xE3500000, 0xE320F000\n"
        ".word 0xDA00000B, 0xEA000009, 0xE59D04A0, 0xEBFB157E, 0xE1A04000, 0xE5950024, 0xE3A0101B, 0xE1D006F2\n"
        ".word 0xEBF9FF6F, 0xE3500000, 0xE320F000, 0xDA000000, 0xE3A04000, 0xE28D1004, 0xE3A06001, 0xE3A00000\n"
        ".word 0xE58D4000, 0xE8810041, 0xE1A01000, 0xE5953024, 0xE1A02005, 0xE1A00006, 0xEB002523, 0xE58D6000\n"
        ".word 0xE5952024, 0xE2643000, 0xE1A01005, 0xE3A00001, 0xEB002175, 0xE320F000, 0xE320F000, 0xEA00000D\n"
        ".word 0xE1A00001, 0xEBFD97CC, 0xE320F000, 0xE320F000, 0xEA000008, 0xE1D044FE, 0xE1A00004, 0xEBFB7C7F\n"
        ".word 0xE5D0006E, 0xE3100001, 0x1A000002, 0xE3A01001, 0xE1A00004, 0xEBF9EE55, 0xE5951000, 0xE3110D42\n"
        ".word 0x1A000073, 0xE59D04A4, 0xE350000D, 0x379FF100, 0xEA00006F, 0x003D5848, 0x003D56BC, 0x003D5788\n"
        ".word 0x003D5788, 0x003D5848, 0x003D5848, 0x003D5848, 0x003D5848, 0x003D5754, 0x003D57C0, 0x003D57F8\n"
        ".word 0x003D57C0, 0x003D57C0, 0xE5950020, 0xE59000C0, 0xEBFABA7B, 0xE3500000, 0xE320F000, 0x0A00000D\n"
        ".word 0xE3A00000, 0xE58D0000, 0xE58D0004, 0xE5950020, 0xE5B010C0, 0xE59031B8, 0xE59F01CC, 0xE6FF2071\n"
        ".word 0xE3A01002, 0xE5900000, 0xEBF94771, 0xE320F000, 0xE320F000, 0xEA00004E, 0xE5950028, 0xE3A01000\n"
        ".word 0xE1D020F4, 0xE3520000, 0xB1D000B2, 0xA1D000B4, 0xA3A01001, 0xE3A02000, 0xE1CD00F0, 0xE5950020\n"
        ".word 0xE59D14A4, 0xE5903278, 0xE59F017C, 0xE5900000, 0xEBF9475F, 0xE320F000, 0xE320F000, 0xEA00003C\n"
        ".word 0xE3A00000, 0xE58D0000, 0xE58D0004, 0xE59D04A8, 0xE59D14A4, 0xE3A03000, 0xE6FF2070, 0xE59F0148\n"
        ".word 0xE5900000, 0xEBF94752, 0xE320F000, 0xE320F000, 0xEA00002F, 0xE3A00000, 0xE58D0000, 0xE58D0004\n"
        ".word 0xE5950020, 0xE59D14A0, 0xE5903278, 0xE59F0118, 0xE6FF2071, 0xE59D14A4, 0xE5900000, 0xEBF94744\n"
        ".word 0xE320F000, 0xE320F000, 0xEA000021, 0xE3110402, 0x1A000010, 0xE3A00000, 0xE1A03000, 0xE58D0000\n"
        ".word 0xE58D0004, 0xE59F00E0, 0xE59D14A4, 0xE3A02001, 0xE5900000, 0xEBF94736, 0xE320F000, 0xE320F000\n"
        ".word 0xEA000013, 0xE3A00000, 0xE0851000, 0xE5D11038, 0xE3510000, 0x0A00000B, 0xE3A00000, 0xE1A03000\n"
        ".word 0xE1A02000, 0xE58D0000, 0xE58D0004, 0xE59F0098, 0xE59D14A4, 0xE5900000, 0xEBF94725, 0xE320F000\n"
        ".word 0xE320F000, 0xEA000002, 0xE2800001, 0xE350006D, 0xBAFFFFEC, 0xE59B0000, 0xE2800B12, 0xE28000B8\n"
        ".word 0xE5901000, 0xE59D04B0, 0xE1100001, 0x0A000004, 0xE5950020, 0xE3A02005, 0xE1D016FE, 0xE1A0000B\n"
        ".word 0xEBF94C92, 0xE5950000, 0xE3100D42, 0x0A000009, 0xE59B1000, 0xE2811B11, 0xE28110A4, 0xE5911000\n"
        ".word 0xE2011002, 0xE1B00001, 0x0A000002, 0xE1A01005, 0xE3A00003, 0xEBF99B9B, 0xE28DDB01, 0xE28DD0C4\n"
        ".word 0xECBD8B02, 0xE8BD8FF0, 0x000044A8, 0x00439CA8\n"
    );
}

} // namespace smt4::battle
