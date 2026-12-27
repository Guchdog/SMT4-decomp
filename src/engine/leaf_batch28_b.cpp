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
static inline void _cfg_vcmp_f(u32 a_bits, u32 b_bits, bool& N, bool& Z, bool& C, bool& V) {
    float a = _cfg_f32(a_bits), b = _cfg_f32(b_bits);
    if (a != a || b != b) { N = false; Z = false; C = true; V = true; }
    else if (a == b) { N = false; Z = true; C = true; V = false; }
    else if (a < b) { N = true; Z = false; C = false; V = false; }
    else { N = false; Z = false; C = true; V = false; }
}
#endif

extern "C" u32 __h18_call_002a7b50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7b50"); // 0x002a7b50
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aea7c"); // 0x002aea7c
extern "C" u32 __h18_call_00287e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287e4c"); // 0x00287e4c
extern "C" u32 __h18_call_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b94"); // 0x002c0b94


extern "C" u32 __h18_call_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlActionReflect_func_00226b2c"); // 0x00226b2c
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98


extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4


extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_00297004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297004"); // 0x00297004
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0


extern "C" u32 __h18_call_00149a1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00149a1c"); // 0x00149a1c
extern "C" u32 __h18_call_00149a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00149a44"); // 0x00149a44
extern "C" u32 __h18_call_002475e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002475e4"); // 0x002475e4
extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002b540c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b540c"); // 0x002b540c
extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c


extern "C" u32 __h18_call_002b8d24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b8d24"); // 0x002b8d24
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8


extern "C" u32 __h18_call_00139d80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139d80"); // 0x00139d80
extern "C" u32 __h18_call_002bb54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb54c"); // 0x002bb54c
extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4



extern "C" u32 __h18_call_0010f4e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010f4e8"); // 0x0010f4e8
extern "C" u32 __h18_call_0011c184(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011c184"); // 0x0011c184
extern "C" u32 __h18_call_0011c87c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011c87c"); // 0x0011c87c
extern "C" u32 __h18_call_00132cc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00132cc8"); // 0x00132cc8
extern "C" u32 __h18_call_0014d314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d314"); // 0x0014d314
extern "C" u32 __h18_call_00158e30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158e30"); // 0x00158e30
extern "C" u32 __h18_call_0022a640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlHelp_func_0022a640"); // 0x0022a640
extern "C" u32 __h18_call_0024c828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024c828"); // 0x0024c828
extern "C" u32 __h18_call_0024d9e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024d9e4"); // 0x0024d9e4
extern "C" u32 __h18_call_00250420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00250420"); // 0x00250420
extern "C" u32 __h18_call_00250440(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00250440"); // 0x00250440
extern "C" u32 __h18_call_00256c3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00256c3c"); // 0x00256c3c
extern "C" u32 __h18_call_00269614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269614"); // 0x00269614
extern "C" u32 __h18_call_00269644(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269644"); // 0x00269644
extern "C" u32 __h18_call_002820a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002820a4"); // 0x002820a4
extern "C" u32 __h18_call_002861f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Task_func_002861f8"); // 0x002861f8
extern "C" u32 __h18_call_00287958(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287958"); // 0x00287958
extern "C" u32 __h18_call_0028796c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028796c"); // 0x0028796c
extern "C" u32 __h18_call_00289640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00289640"); // 0x00289640
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00293e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_UpdateAffinityTable"); // 0x00293e4c
extern "C" u32 __h18_call_00294180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294180"); // 0x00294180
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_0029da10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029da10"); // 0x0029da10
extern "C" u32 __h18_call_0029ec6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029ec6c"); // 0x0029ec6c
extern "C" u32 __h18_call_002a3068(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a3068"); // 0x002a3068
extern "C" u32 __h18_call_002a6e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6e10"); // 0x002a6e10
extern "C" u32 __h18_call_002a6fa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a6fa0"); // 0x002a6fa0
extern "C" u32 __h18_call_002a704c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a704c"); // 0x002a704c
extern "C" u32 __h18_call_002a728c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a728c"); // 0x002a728c
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002ade34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ade34"); // 0x002ade34
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002af648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af648"); // 0x002af648
extern "C" u32 __h18_call_002b5b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5b44"); // 0x002b5b44
extern "C" u32 __h18_call_002b73a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b73a4"); // 0x002b73a4
extern "C" u32 __h18_call_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b740c"); // 0x002b740c
extern "C" u32 __h18_call_002b8d24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b8d24"); // 0x002b8d24
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002bf85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf85c"); // 0x002bf85c
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c20a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c20a8"); // 0x002c20a8
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002db968(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002db968"); // 0x002db968
extern "C" u32 __h18_call_00351fc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351fc0"); // 0x00351fc0
extern "C" u32 __h18_call_003da0e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003da0e0"); // 0x003da0e0
extern "C" u32 __h18_call_003da7e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003da7e0"); // 0x003da7e0


extern "C" u32 AsdFile_func_002b0434(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b0434
extern "C" u32 AsdList_func_002b2814(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2814
extern "C" u32 AsdMdlManager_func_002a135c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a135c
extern "C" u32 AsdMdlManager_func_002b2928(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2928
extern "C" u32 AsdModel_func_00192594(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00192594
extern "C" u32 AsdModel_func_002b2b78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2b78
extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 battle_func_002bf148(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf148
extern "C" u32 camp_func_0014c9bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014c9bc
extern "C" u32 engine_func_001ab894(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001ab894
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002a9498(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a9498
extern "C" u32 engine_func_002af624(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002af624
extern "C" u32 engine_func_002b0418(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b0418
extern "C" u32 engine_func_002b7488(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b7488
extern "C" u32 engine_func_002bc9d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bc9d8
extern "C" u32 script_vm_func_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027eb98
extern "C" u32 ui_func_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027dca0


extern "C" u32 AsdSequence_func_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c59b8
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_0024df00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024df00
extern "C" u32 battle_func_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf41c
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 battle_func_003de7fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003de7fc
extern "C" u32 engine_func_0024de78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024de78
extern "C" u32 engine_func_00286928(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00286928
extern "C" u32 engine_func_00289640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289640
extern "C" u32 engine_func_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aea7c
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 func_0024df10(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024df10
extern "C" u32 func_002582e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002582e8
extern "C" u32 func_0028686c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028686c
extern "C" u32 func_002d65ac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002d65ac
extern "C" u32 func_00309e5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00309e5c
extern "C" u32 func_0031bac0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0031bac0
extern "C" u32 script_vm_func_00276c24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00276c24
extern "C" u32 script_vm_func_0027d81c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027d81c
extern "C" u32 script_vm_func_002a755c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a755c
extern "C" u32 script_vm_func_002a7b50(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7b50
extern "C" u32 script_vm_func_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aeb2c
extern "C" u32 ui_func_00262c64(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00262c64
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98


// Batch 28 B: complete ARM coverage, explicit returns, and bounded referenced literal tails.

// DECOMP_FUNC(0x0029e41c, 76)
extern "C" u32 __h18_lift_0029e41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e41c");
extern "C" u32 __h18_lift_0029e41c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43dd20u;
    r0 = _cfg_rd8(r5);
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8(r5, r0);
    if (!Z && (N == V)) { goto L_0029e460; }
    r4 = _cfg_rd32((r5 + 0x4u));
    r1 = 0x0u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x4u), r0);
    _cfg_wr8(r5, r0);
L_0029e460:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a86e4, 76)
extern "C" u32 __h18_lift_002a86e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a86e4");
extern "C" u32 __h18_lift_002a86e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a8724; }
    r0 = 0x131eu;
    r0 = _cfg_rd16((r0 + r4));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0xa0u));
    _cfg_wr32((r0 + 0x4u), s[16]);
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x10000u);
    _cfg_wr32(r0, r1);
L_002a8724:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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
// DECOMP_FUNC(0x002ae664, 76)
extern "C" __attribute__((minsize)) u32 func_002ae664(u32 code) {
    const auto* entry = reinterpret_cast<const u8*>(0x00464da8u);
    for (;;) {
        const u16 key = *reinterpret_cast<const u16*>(entry);
        if (key == 0xf890) return 0;
        if (key == code) return *reinterpret_cast<const u32*>(entry + 4);
        entry += 0x10;
    }
}

// DECOMP_FUNC(0x002b74c4, 76)
extern "C" u32 __h18_lift_002b74c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b74c4");
extern "C" u32 __h18_lift_002b74c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r1;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    s[0] = 0x3f800000u;
    if (Z) { s[1] = 0x3f000000u; }
    if (!Z) { _cfg_wr32((r0 + 0x8u), s[0]); }
    if (Z) { _cfg_wr32((r0 + 0x8u), s[1]); }
    r1 = _cfg_rd32(r0);
    r2 = (r1) - (0xfc00u);
    r2 = _cfg_sub_f(r2, 0x97u, N, Z, C, V);
    if (!Z) { r2 = (r1) - (0xfc00u); }
    if (!Z) { r2 = _cfg_sub_f(r2, 0x96u, N, Z, C, V); }
    if (!Z) { r2 = (r1) - (0xfc00u); }
    if (!Z) { r2 = _cfg_sub_f(r2, 0x95u, N, Z, C, V); }
    if (Z) { _cfg_wr32((r0 + 0x8u), s[0]); }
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

// DECOMP_FUNC(0x002b7510, 76)
extern "C" u32 __h18_lift_002b7510(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b7510");
extern "C" u32 __h18_lift_002b7510(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r1;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    s[0] = 0x3f800000u;
    if (Z) { s[1] = 0x3f000000u; }
    if (!Z) { _cfg_wr32((r0 + 0x20u), s[0]); }
    if (Z) { _cfg_wr32((r0 + 0x20u), s[1]); }
    r1 = _cfg_rd32(r0);
    r2 = (r1) - (0xfc00u);
    r2 = _cfg_sub_f(r2, 0x97u, N, Z, C, V);
    if (!Z) { r2 = (r1) - (0xfc00u); }
    if (!Z) { r2 = _cfg_sub_f(r2, 0x96u, N, Z, C, V); }
    if (!Z) { r2 = (r1) - (0xfc00u); }
    if (!Z) { r2 = _cfg_sub_f(r2, 0x95u, N, Z, C, V); }
    if (Z) { _cfg_wr32((r0 + 0x20u), s[0]); }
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

// DECOMP_FUNC(0x002cdac0, 76)
extern "C" u32 engine_func_002cdac0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x2u, 0u, 0u, 0u);
    u32 t3 = script_vm_func_00276c24(t0, t1, t2, 0u);
    *reinterpret_cast<u8*>((0x49f91cu + 0x2f8u)) = static_cast<u8>(0x0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002cf640, 76)
extern "C" u32 __h18_lift_002cf640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002cf640");
extern "C" u32 __h18_lift_002cf640(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43dd38u;
    r0 = _cfg_rd8(r5);
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8(r5, r0);
    if (!Z && (N == V)) { goto L_002cf684; }
    r4 = _cfg_rd32((r5 + 0x4u));
    r1 = 0x0u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x4u), r0);
    _cfg_wr8(r5, r0);
L_002cf684:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d5808, 76)
extern "C" u32 __h18_lift_002d5808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d5808");
extern "C" u32 __h18_lift_002d5808(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x7e8u;
    r6 = r1;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_002d5830; }
    r0 = __h18_call_00269644(r0, r1, r2, r3);
    r5 = r0;
L_002d5830:;
    r0 = (r4) + ((r4 << 1u));
    r3 = (((r4 << 2u)) >= 32u ? 0u : ((r3) << (((r4 << 2u)) & 31u)));
    r2 = (((r0 << 1u)) >= 32u ? 0u : ((r2) << (((r0 << 1u)) & 31u)));
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_00269614(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d8cf8, 76)
extern "C" u32 engine_func_002d8cf8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x2u, 0u, 0u, 0u);
    u32 t3 = script_vm_func_00276c24(t0, t1, t2, 0u);
    *reinterpret_cast<u8*>((0x49f91cu + 0x2f8u)) = static_cast<u8>(0x0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002df714, 76)
extern "C" u32 __h18_lift_002df714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002df714");
extern "C" u32 __h18_lift_002df714(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x49f91cu;
    r1 = _cfg_rd8s((r0 + 0x33u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd8s((r0 + 0x32u)); }
    if (Z) { (void)_cfg_add_f(r1, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_002df754; }
    r1 = _cfg_rd8s((r0 + 0x31u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd8s((r0 + 0x30u)); }
    if (Z) { (void)_cfg_add_f(r1, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_002df754; }
    r1 = _cfg_rd8s((r0 + 0x2fu));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd16((r0 + 0x2cu)); }
    if (Z) { _cfg_wr8((r0 + 0x2eu), r1); }
    if (Z) { goto L_002df758; }
L_002df754:;
    _cfg_wr8((r0 + 0x2eu), r1);
L_002df758:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e2850, 76)
extern "C" u32 engine_func_002e2850(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x2u, 0u, 0u, 0u);
    u32 t3 = script_vm_func_00276c24(t0, t1, t2, 0u);
    *reinterpret_cast<u8*>((0x49f91cu + 0x2f8u)) = static_cast<u8>(0x0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e3e4c, 76)
extern "C" u32 ui_func_002e3e4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s16*>((t1 + 0x4968u)));
    u32 t3 = ui_func_00293c98(t1, 0u, 0u, 0u);
    u32 t4 = (t3 + 0x4900u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const s16*>((t4 + 0x6au)));
    u32 t6 = (static_cast<s32>(t5) > static_cast<s32>(t2)) ? (t5) : (t2);
    u32 t7 = (static_cast<s32>(t6) <= static_cast<s32>(t0)) ? (0x1u) : (t5);
    u32 t8 = (static_cast<s32>(t6) > static_cast<s32>(t0)) ? (0x0u) : (t7);
    u32 t9 = battle_func_0028df54(t8, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002ed584, 76)
extern "C" u32 __h18_lift_002ed584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ed584");
extern "C" u32 __h18_lift_002ed584(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = __h18_call_002a7b50(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002a7b50(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x2du;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r0 = 0x2du;
    r0 = __h18_call_002aea7c(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r1 = 0x43dc20u;
    r0 = 0x0u;
    _cfg_wr32((r1 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f0730, 76)
extern "C" u32 engine_func_002f0730(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0027eb98(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x28u)));
    u32 t4 = (t3 + (t0 << 0x1u));
    u32 t5 = (t4 + 0x100u);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u16*>((t5 + 0x26u)));
    u32 t7 = (0x2u == (t6 >> 0xau)) ? (0x1u) : (0x2u);
    u32 t8 = (0x2u != (t6 >> 0xau)) ? (0x0u) : (t7);
    u32 t9 = battle_func_0028df54(t8, t6, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002fc214, 76)
extern "C" u32 __h18_lift_002fc214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002fc214");
extern "C" u32 __h18_lift_002fc214(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x4e1f68u;
    sp = (sp) - (0x18u);
    r4 = (~(0x0u));
    r0 = r5;
    r0 = __h18_call_002bf85c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fc250; }
    r2 = sp;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_0014d314(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32((sp + 0xcu)); }
L_002fc250:;
    sp = (sp) + (0x18u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ff31c, 76)
extern "C" u32 engine_func_002ff31c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0027eb98(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x28u)));
    u32 t4 = (t3 + (t0 << 0x1u));
    u32 t5 = (t4 + 0x100u);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u16*>((t5 + 0x26u)));
    u32 t7 = (0x3u == (t6 >> 0xau)) ? (0x1u) : (0x3u);
    u32 t8 = (0x3u != (t6 >> 0xau)) ? (0x0u) : (t7);
    u32 t9 = battle_func_0028df54(t8, t6, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002ff368, 76)
extern "C" u32 engine_func_002ff368(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0027eb98(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x28u)));
    u32 t4 = (t3 + (t0 << 0x1u));
    u32 t5 = (t4 + 0x100u);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u16*>((t5 + 0x26u)));
    u32 t7 = (0x4u == (t6 >> 0xau)) ? (0x1u) : (0x4u);
    u32 t8 = (0x4u != (t6 >> 0xau)) ? (0x0u) : (t7);
    u32 t9 = battle_func_0028df54(t8, t6, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002ffe00, 76)
extern "C" u32 __h18_lift_002ffe00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ffe00");
extern "C" u32 __h18_lift_002ffe00(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_002ffe30; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r2 = 0xau; }
    if (Z) { goto L_002ffe30; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r2 = 0xbu; }
L_002ffe30:;
    r0 = 0x43427cu;
    r1 = 0x19u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0024c828(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022aa5c, 80)
extern "C" u32 ui_func_0022aa5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44a0u + a0)));
    if ((t0 & 0x40000u) != 0u) return a0;
    u32 t1 = ui_func_0027dca0(a0, a1, t0, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>(t1));
    if ((t2 & 0x8u) != 0u) return t1;
    if (t1 == 0x0u) return t1;
    u32 t3 = (a2 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0xfcu)))) : (t2);
    u32 t4 = (a2 == 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0xfeu)))) : (t3);
    u32 t5 = (t4 | 0x10u);
    if (a2 != 0x0u) { *reinterpret_cast<u16*>((t1 + 0xfcu)) = static_cast<u16>(t5); }
    if (a2 == 0x0u) { *reinterpret_cast<u16*>((t1 + 0xfeu)) = static_cast<u16>(t5); }
    return t1;
}

// DECOMP_FUNC(0x00244f38, 80)
extern "C" u32 func_00244f38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dfc0u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x630u)));
    u32 t2 = (t1 == a0) ? (0x0u) : (a0);
    if (t1 == a0) return t2;
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x634u)));
    u32 t4 = (t3 == t2) ? (0x1u) : (t2);
    if (t3 == t2) return t4;
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x638u)));
    u32 t6 = (t5 == t4) ? (0x2u) : (t4);
    if (t5 == t4) return t6;
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x63cu)));
    u32 t8 = (t7 == t6) ? (0x3u) : (t6);
    u32 t9 = (t7 != t6) ? ((~(0x0u))) : (t8);
    return t9;
}

// DECOMP_FUNC(0x00256bec, 80)
extern "C" u32 __h18_lift_00256bec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00256bec");
extern "C" u32 __h18_lift_00256bec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r4 = 0x3c7u;
    r3 = 0x0u;
    r12 = 0x85u;
    r2 = r3;
    r1 = (r1) * (r4);
    r1 = (r0) + ((r1 << 2u));
L_00256c08:;
    r0 = (r3) + ((r3 << 2u));
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    r0 = (r1) + ((r0 << 1u));
    r0 = (r0) + (0x900u);
    r3 = (r3) + (0x1u);
    _cfg_wr16((r0 + 0xd4u), r2);
    _cfg_wr16((r0 + 0xd6u), r2);
    _cfg_wr16((r0 + 0xd8u), r2);
    _cfg_wr16((r0 + 0xdau), r2);
    if (!Z) { goto L_00256c08; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027ddb0, 80)
extern "C" u32 __h18_lift_0027ddb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027ddb0");
extern "C" u32 __h18_lift_0027ddb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4937a0u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x24u);
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0x4u), r2);
    r2 = (r0) + (0xcu);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r2 = (sp) + (0x8u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    }
    r2 = 0x20u;
    _cfg_wr8(r0, r1);
    r1 = sp;
    r0 = 0x4u;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028549c, 80)
extern "C" u32 engine_func_0028549c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = AsdMdlManager_func_002a135c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x8u)));
    *reinterpret_cast<u32*>((t2 + 0x8u)) = static_cast<u32>(t3);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    u32 t6 = AsdModel_func_00192594(t5, t4, a1, 0u);
    u32 t7 = AsdList_func_002b2814(0x4dad60u, t0, 0x0u, 0u);
    return t0;
}

// DECOMP_FUNC(0x00287e4c, 80)
extern "C" u32 __h18_lift_00287e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287e4c");
extern "C" u32 __h18_lift_00287e4c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002820a4(r0, r1, r2, r3);
    s[3] = 0x42654ca3u;
    s[2] = 0x0u;
    s[1] = 0x43b40000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    r1 = 0x43b40000u;
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1])); }
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1])); }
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

// DECOMP_FUNC(0x0029565c, 80)
extern "C" u32 __h18_lift_0029565c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029565c");
extern "C" u32 __h18_lift_0029565c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002956a4; }
    (void)_cfg_sub_f(r0, 0x1f4u, N, Z, C, V);
    if (C && !Z) { goto L_002956a4; }
    r1 = 0x43e2a8u;
    r2 = _cfg_asr32(r2, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    r3 = 0x1u;
    r2 = (r0) + ((r2 >> 29u));
    r1 = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) + (0x88u);
    r1 = (r1) + (_cfg_asr32(r2, 3u));
    r1 = (r1) + (0x24800u);
    r2 = (r2) & ~(0x7u);
    r1 = (r1) + (0x33cu);
    r2 = (r0) - (r2);
    r0 = _cfg_rd8(r1);
    r0 = (r0) | (((r2 >= 32u) ? 0u : (r3 << (r2 & 31u))));
    _cfg_wr8(r1, r0);
L_002956a4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00297128, 80)
extern "C" u32 __h18_lift_00297128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00297128");
extern "C" u32 __h18_lift_00297128(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00297170; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x35u), r0);
    _cfg_wr8((r4 + 0xa10u), r0);
    r1 = _cfg_rd8((r4 + 0x9u));
    r0 = r4;
    r0 = __h18_call_002b8d24(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x8u), r1);
    _cfg_wr8((r4 + 0x34u), r0);
    _cfg_wr8((r4 + 0x35u), r0);
L_00297170:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029a2d0, 80)
extern "C" u32 engine_func_0029a2d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = AsdMdlManager_func_002a135c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    *reinterpret_cast<u32*>((t1 + 0x8u)) = static_cast<u32>(a1);
    u32 t2 = AsdFile_func_002b0434(a0, 0x0u, 0u, 0u);
    *reinterpret_cast<u32*>((t0 + 0x4u)) = static_cast<u32>(t2);
    u32 t3 = engine_func_002b0418(t2, 0x1u, 0u, 0u);
    u32 t4 = AsdList_func_002b2814(0x4dad6cu, t0, 0x0u, 0u);
    return t0;
}

// DECOMP_FUNC(0x0029e260, 80)
extern "C" u32 __h18_lift_0029e260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e260");
extern "C" u32 __h18_lift_0029e260(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44e140u;
    r2 = 0x1e60u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr8((r2 + r1), r0);
    if (!Z) { goto L_0029e2a4; }
    r0 = (r2) | (_cfg_asr32(r2, 10u));
    r0 = _cfg_rd8((r0 + r1));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_0029e2a4; }
    r1 = (r1) + (0x1000u);
    r0 = _cfg_rd32((r1 + 0x2dcu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr32((r1 + 0x2e0u), r0); }
L_0029e2a4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029e2f4, 80)
extern "C" u32 __h18_lift_0029e2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2f4");
extern "C" u32 __h18_lift_0029e2f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x43dcb0u;
    r12 = _cfg_rd32((r0 + 0x4u));
    r4 = (r12) + (0x600u);
    r0 = _cfg_rd16s((r4 + 0x4au));
    (void)_cfg_sub_f(r0, 0xc8u, N, Z, C, V);
    if (N == V) { r0 = (~(0x0u)); }
    if (N == V) { goto L_0029e338; }
    r12 = (r12) + ((r0 << 3u));
    _cfg_wr16((r12 + 0xau), r5);
    _cfg_wr16((r12 + 0xcu), r1);
    _cfg_wr16((r12 + 0xeu), r2);
    _cfg_wr16((r12 + 0x10u), r3);
    r1 = _cfg_rd16((r4 + 0x4au));
    r1 = (r1) + (0x1u);
    _cfg_wr16((r4 + 0x4au), r1);
L_0029e338:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002abb68, 80)
extern "C" u32 battle_func_002abb68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x8u);
    u32 t1 = engine_func_002bc9d8(0x207u, t0, a2, a3);
    u32 t2 = (0x465064u - 0xcu);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((0x465064u + (t3 << 0x2u))));
    u32 t5 = battle_func_002bf148(t4, t3, 0u, 0u);
    *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(0x1u);
    u32 t6 = engine_func_002b7488(0x1u, 0u, 0u, 0u);
    u32 t7 = engine_func_002af624(t6, t6, 0u, 0u);
    u32 t8 = engine_func_002b7488(t7, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(t8);
    return t8;
}

// DECOMP_FUNC(0x002b03b8, 80)
extern "C" u32 __h18_lift_002b03b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b03b8");
extern "C" u32 __h18_lift_002b03b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = (((r0 << 8u)) >= 32u ? 0u : ((r1) << (((r0 << 8u)) & 31u)));
    r0 = 0x409780u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x34u);
    r2 = (r0) + (0xecu);
    r0 = (r0) + (0x108u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    }
    r2 = (sp) + (0x4u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    }
    r2 = (sp) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = sp;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r2 = 0x1u;
    _cfg_wr32(sp, r1);
    r1 = 0x30u;
    r0 = __h18_call_002ade34(r0, r1, r2, r3);
    sp = (sp) + (0x34u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b5ae8, 80)
extern "C" u32 __h18_lift_002b5ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5ae8");
extern "C" u32 __h18_lift_002b5ae8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x44e360u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b5b10; }
    r0 = _cfg_rd8((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b5b30; }
    r0 = __h18_call_00139d80(r0, r1, r2, r3);
    r0 = 0x0u;
    goto L_002b5b2c;
L_002b5b10:;
    /* nop/hint */
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002b5b30; }
    r0 = __h18_call_002bb54c(r0, r1, r2, r3);
    r0 = 0x1u;
L_002b5b2c:;
    _cfg_wr8((r4 + 0x4u), r0);
L_002b5b30:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b8524, 80)
extern "C" u32 __h18_lift_002b8524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b8524");
extern "C" u32 __h18_lift_002b8524(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x409780u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x34u);
    r2 = (r0) + (0xecu);
    r0 = (r0) + (0x108u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    }
    r2 = (sp) + (0x4u);
    r1 = 0x100u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    }
    r2 = 0x1u;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (sp) + (0x20u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = sp;
    _cfg_wr32(sp, r1);
    r1 = 0x30u;
    r0 = __h18_call_002ade34(r0, r1, r2, r3);
    sp = (sp) + (0x34u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dbb4c, 80)
extern "C" u32 __h18_lift_002dbb4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002dbb4c");
extern "C" u32 __h18_lift_002dbb4c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x28u));
    r2 = _cfg_rd16((r0 + 0xe8u));
    r1 = _cfg_rd16s((r0 + 0xeau));
    r0 = 0x64u;
    r0 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r2))) * (static_cast<s32>(static_cast<s16>(r0))));
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x1u; }
    if (!Z && (N == V)) { r0 = 0x0u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dbbdc, 80)
extern "C" u32 __h18_lift_002dbbdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002dbbdc");
extern "C" u32 __h18_lift_002dbbdc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x28u));
    r2 = _cfg_rd16((r0 + 0xecu));
    r1 = _cfg_rd16s((r0 + 0xeeu));
    r0 = 0x64u;
    r0 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r2))) * (static_cast<s32>(static_cast<s16>(r0))));
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x1u; }
    if (!Z && (N == V)) { r0 = 0x0u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023cccc, 84)
extern "C" u32 __h18_lift_0023cccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023cccc");
extern "C" u32 __h18_lift_0023cccc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = (r0) + (0x400u);
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    _cfg_wr32((r12 + 0x1ecu), s[0]);
    r4 = 0x0u;
    _cfg_wr32((r0 + 0x6acu), r1);
    _cfg_wr32((r0 + 0x6b0u), r4);
    _cfg_wr32((r0 + 0x6b4u), r2);
    r1 = _cfg_rd32((r0 + 0x634u));
    r0 = (r0 + 0x634u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r1 = (r1) | (0x400u);
    if (Z) { _cfg_wr32(r0, r1); }
    if (Z) { goto L_0023cd0c; }
    r2 = _cfg_rd32((r12 + 0x2a8u));
    r1 = (r1) | (0x200000u);
    _cfg_wr32((r12 + 0x230u), r2);
    _cfg_wr32(r0, r1);
L_0023cd0c:;
    s[0] = 0x0u;
    _cfg_wr32((r12 + 0x2a8u), s[0]);
    r4 = _cfg_rd32(sp + 0u);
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

// DECOMP_FUNC(0x00248790, 84)
extern "C" u32 camp_func_00248790(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    if (0x0u != 0x0u) return 0x0u;
    u32 t1 = Tbb_GetGlobalSubTable(0x5u, 0x9u, a2, a3);
    u32 t2 = Tbb_GetPayloadData(t1, 0u, 0u, 0u);
    u32 t3 = Tbb_GetRowCount(t1, 0u, 0u, 0u);
    u32 t4 = (a0 >= t3) ? (0x0u) : (t3);
    u32 t5 = (a0 < t3) ? ((t2 + (a0 << 0x2u))) : (t4);
    return t5;
}

// DECOMP_FUNC(0x002541d4, 84)
extern "C" u32 __h18_lift_002541d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002541d4");
extern "C" u32 __h18_lift_002541d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00254220; }
    r1 = _cfg_rd32((r0 + 0x54u));
    r2 = (r1 << 22u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x5eu)); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00254220; }
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (Z) { r0 = (r1 << 22u); }
    if (Z) { r0 = (r0 >> 22u); }
    if (Z) { goto L_00254220; }
    r1 = (r1 << 22u);
    r2 = 0x28f5c29u;
    r1 = (r1 >> 22u);
    r0 = (r1) * (r0);
    { u64 _p = (static_cast<u64>(r2) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x1u; }
L_00254220:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029a25c, 84)
extern "C" u32 __h18_lift_0029a25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029a25c");
extern "C" u32 __h18_lift_0029a25c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e140u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = 0x12dcu;
    r0 = _cfg_rd32((r0 + r1));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (Z) { goto L_0029a288; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (!Z) { goto L_0029a2a0; }
L_0029a288:;
    r1 = (r1) + (0x1e80u);
    r0 = _cfg_rd32(r1);
    r0 = __h18_call_00294180(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_0029a2a4; }
L_0029a2a0:;
    r0 = 0x0u;
L_0029a2a4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029db40, 84)
extern "C" u32 __h18_lift_0029db40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029db40");
extern "C" u32 __h18_lift_0029db40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[1680];
    _cfg_zero_sp(sp_buf, 1680u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 1680));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44e140u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x610u);
    r5 = sp;
    r4 = _cfg_rd32((r1 + 0x4u));
    r1 = r5;
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
    r1 = r5;
    r0 = (r4) + (0x1300u);
    r0 = __h18_call_0024d9e4(r0, r1, r2, r3);
    r0 = (r4) + (0x1e00u);
    r0 = (r0) + (0x66u);
    r4 = (r4) + (0x1c00u);
    r1 = 0x4u;
    r4 = (r4) + (0x2b8u);
    r2 = 0x1u;
    _cfg_wr8(r0, r1);
    _cfg_wr8(r4, r2);
    sp = (sp) + (0x610u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b77b8, 84)
extern "C" u32 __h18_lift_002b77b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b77b8");
extern "C" u32 __h18_lift_002b77b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    _cfg_wr32((r0 + 0x1cu), r5);
    _cfg_wr32((r0 + 0x20u), r5);
    r4 = r0;
    _cfg_wr32((r0 + 0x24u), r5);
    _cfg_wr32((r0 + 0x28u), r5);
    r0 = (r0 + 0x28u);
    r0 = (r0) + (0x18u);
    r0 = __h18_call_00149a44(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x12u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr8((r0 + 0x10u), r5);
    _cfg_wr32((r0 + 0xcu), r5);
    _cfg_wr32((r0 + 0x8u), r5);
    r0 = __h18_call_00149a1c(r0, r1, r2, r3);
    r1 = 0x1fffu;
    r0 = (r4) + (0x100u);
    r0 = __h18_call_002b540c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c0ac8, 84)
extern "C" u32 __h18_lift_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8");
extern "C" u32 __h18_lift_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4e3cf4u;
    r2 = (((r0 >> 20u)) >= 32u ? 0u : ((r2) >> (((r0 >> 20u)) & 31u)));
    r3 = _cfg_rd32(r1);
    r1 = (((r0 << 12u)) >= 32u ? 0u : ((r1) << (((r0 << 12u)) & 31u)));
    r0 = _cfg_rd32((r3 + (r2 << 3u)));
    r1 = (((r1 >> 12u)) >= 32u ? 0u : ((r1) >> (((r1 >> 12u)) & 31u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c0b10; }
L_002c0ae8:;
    r2 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_002c0b04; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x48u)); }
    if (!Z) { goto L_002c0b14; }
    goto L_002c0b10;
L_002c0b04:;
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002c0ae8; }
L_002c0b10:;
    r0 = 0x0u;
L_002c0b14:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dc064, 84)
extern "C" u32 __h18_lift_002dc064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002dc064");
extern "C" u32 __h18_lift_002dc064(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x0u;
    r6 = 0x439b58u;
    r0 = _cfg_rd32(r6);
    _cfg_wr32((r0 + 0xb8u), r1);
    _cfg_wr32((r0 + 0xbcu), r1);
    _cfg_wr32((r0 + 0xc0u), r1);
    r0 = r1;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x2u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r1 = _cfg_rd32(r6);
    r1 = (r1) + (0xb8u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r5);
    }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00205a98, 88)
extern "C" u32 __h18_lift_00205a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00205a98");
extern "C" u32 __h18_lift_00205a98(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x2u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r1 = (r0 << 10u);
    r0 = (r4 << 10u);
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r1 = 0x51eb851fu;
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r0, 5u);
    r1 = (r1) - (_cfg_asr32(r0, 31u));
    r0 = (r5) * (r1);
    r0 = _cfg_asr32(r0, 10u);
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0022788c, 88)
extern "C" u32 engine_func_0022788c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x3000u);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x34u)));
    if (t1 != 0x0u) {
        u32 t2 = engine_func_001ab894(t1, a1, a2, a3);
        *reinterpret_cast<u32*>((t0 + 0x34u)) = static_cast<u32>(0x0u);
    }
    *reinterpret_cast<u8*>((t0 + 0x38u)) = static_cast<u8>(0xcu);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x28u)));
    u32 t4 = (t3 & ~(0x2u));
    *reinterpret_cast<u32*>((t0 + 0x28u)) = static_cast<u32>(t4);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4342c8u));
    if (t5 == 0x0u) return t5;
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>((t5 + 0x634u)));
    u32 t7 = (t6 & ~(0x4000000u));
    *reinterpret_cast<u32*>((t5 + 0x634u)) = static_cast<u32>(t7);
    return t5;
}

// DECOMP_FUNC(0x0024ba9c, 88)
extern "C" u32 __h18_lift_0024ba9c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_0024ba9c");
extern "C" u32 __h18_lift_0024ba9c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[320];
    _cfg_zero_sp(sp_buf, 320u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    r4 = r2;
    r8 = r0;
    r9 = r1;
    r5 = r3;
    { u32 _a = (sp + 0x20u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = 0x434290u;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r8)));
    r3 = r9;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x23u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr16((r0 + 0x24u), r4);
    _cfg_wr16((r0 + 0x26u), r5);
    _cfg_wr16((r0 + 0x48u), r6);
    _cfg_wr16((r0 + 0x4au), r7);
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
    return r0;
}

// DECOMP_FUNC(0x0025456c, 88)
extern "C" u32 __h18_lift_0025456c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025456c");
extern "C" u32 __h18_lift_0025456c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r0);
    r0 = 0x7cfc8400u;
    r3 = 0x395fu;
    r0 = _cfg_add_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (r3) + (C ? 1u : 0u);
    r2 = 0x5265c00u;
    r3 = 0x0u;
    r0 = __h18_call_002b5b44(r0, r1, r2, r3);
    r1 = 0xfff4dbf9u;
    r2 = 0x0u;
    r3 = _cfg_add_f(r0, r1, N, Z, C, V);
    r1 = r2;
    r0 = sp;
    r0 = __h18_call_002a6e10(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002545c4, 88)
extern "C" u32 __h18_lift_002545c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002545c4");
extern "C" u32 __h18_lift_002545c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r0);
    r0 = 0x7cfc8400u;
    r3 = 0x395fu;
    r0 = _cfg_add_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (r3) + (C ? 1u : 0u);
    r2 = 0x5265c00u;
    r3 = 0x0u;
    r0 = __h18_call_002b5b44(r0, r1, r2, r3);
    r1 = 0xfff4dbf9u;
    r2 = 0x0u;
    r3 = _cfg_add_f(r0, r1, N, Z, C, V);
    r1 = sp;
    r0 = r2;
    r0 = __h18_call_002a6e10(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025461c, 88)
extern "C" u32 __h18_lift_0025461c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025461c");
extern "C" u32 __h18_lift_0025461c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r0);
    r0 = 0x7cfc8400u;
    r3 = 0x395fu;
    r0 = _cfg_add_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (r3) + (C ? 1u : 0u);
    r2 = 0x5265c00u;
    r3 = 0x0u;
    r0 = __h18_call_002b5b44(r0, r1, r2, r3);
    r1 = 0xfff4dbf9u;
    r2 = sp;
    r3 = _cfg_add_f(r0, r1, N, Z, C, V);
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002a6e10(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002874e4, 88)
extern "C" u32 engine_func_002874e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((0x43da28u + 0x1u)));
    u32 t1 = (t0 - 0x1u);
    u32 t2 = static_cast<u32>(static_cast<s8>(t1));
    *reinterpret_cast<u8*>((0x43da28u + 0x1u)) = static_cast<u8>(t2);
    if (static_cast<s32>(t2) > static_cast<s32>(0x0u)) return t2;
    u32 t3 = func_002d65ac(t2, a1, a2, a3);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43da28u + 0x8u)));
    u32 t5 = engine_func_002c4360(t4, 0u, 0u, 0u);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43da28u + 0xcu)));
    u32 t7 = engine_func_002c4360(t6, 0u, 0u, 0u);
    u32 t8 = script_vm_func_002aeb2c(0x12u, 0x0u, 0u, 0u);
    u32 t9 = engine_func_002aea7c(0x12u, 0u, 0u, 0u);
    *reinterpret_cast<u8*>((0x43da28u + 0x1u)) = static_cast<u8>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x0028d498, 88)
extern "C" u32 __h18_lift_0028d498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d498");
extern "C" u32 __h18_lift_0028d498(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_0028d4e4; }
    r0 = _cfg_rd32((r4 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = r0; }
    r0 = _cfg_rd8((r4 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028d4e4; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd8((r4 + 0x54u));
    r2 = 0x51eb851fu;
    r0 = (r1) * (r0);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r0, 5u);
    r5 = (r1) - (_cfg_asr32(r0, 31u));
L_0028d4e4:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c1fa4, 88)
extern "C" u32 __h18_lift_002c1fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c1fa4");
extern "C" u32 __h18_lift_002c1fa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x4e1f68u;
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    r1 = (r3) + (0x1000u);
    r2 = 0x0u;
    if (Z) { _cfg_wr32((r1 + 0x204u), r0); }
    if (Z) { goto L_002c1ff4; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (C) { goto L_002c1ff0; }
    r12 = (r0) + ((r0 << 2u));
    r3 = (r3) + ((r12 << 4u));
    r12 = _cfg_rd32((r3 + 0x4ccu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c1ff0; }
    r3 = (r3) + (0x400u);
    r3 = (r3) + (0xbcu);
    _cfg_wr32((r1 + 0x204u), r3);
    r2 = 0x1u;
    _cfg_wr8((r3 + 0x4cu), r0);
L_002c1ff0:;
    r0 = r2;
L_002c1ff4:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c26a8, 88)
extern "C" u32 __h18_lift_002c26a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c26a8");
extern "C" u32 __h18_lift_002c26a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4c6290u;
    r3 = _cfg_rd32((r2 + 0x124u));
    r2 = (r2) + ((r3 << 2u));
    r2 = _cfg_rd32((r2 + 0x128u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c26f8; }
    (void)_cfg_sub_f(r0, 0x600u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r2 + 0x4u)); }
    if (Z) { goto L_002c26f4; }
    r0 = (r0) - (0x600u);
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r2 + 0x8u)); }
    if (Z) { goto L_002c26f4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r2 + 0xcu)); }
    if (Z) { goto L_002c26f4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r2 + 0x10u)); }
    if (!Z) { goto L_002c26f8; }
L_002c26f4:;
    _cfg_wr32(r1, r0);
L_002c26f8:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ed50c, 88)
extern "C" u32 __h18_lift_002ed50c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ed50c");
extern "C" u32 __h18_lift_002ed50c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r4 + 0x35u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ed548; }
    r1 = _cfg_rd8((r4 + 0x9u));
    r0 = r4;
    r0 = __h18_call_002b8d24(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x8u), r1);
    _cfg_wr8((r4 + 0x34u), r0);
    _cfg_wr8((r4 + 0x35u), r0);
    goto L_002ed558;
L_002ed548:;
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_002ed55c; }
L_002ed558:;
    r0 = 0x0u;
L_002ed55c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002eee5c, 88)
extern "C" u32 engine_func_002eee5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = script_vm_func_0027d81c(t0, 0u, 0u, 0u);
    u32 t3 = script_vm_func_00276c24(0x18u, 0x1u, 0x0u, 0u);
    *reinterpret_cast<u8*>((0x49f91cu + 0x2f8u)) = static_cast<u8>(0x0u);
    u32 t4 = AsdSequence_func_002c59b8(0x6u, 0x0u, 0x0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f7848, 88)
extern "C" u32 engine_func_002f7848(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0027eb98(t1, 0u, 0u, 0u);
    u32 t3 = ui_func_00293c98(t2, 0u, 0u, 0u);
    u32 t4 = (t0 + (t0 << 0x2u));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((0x1e98u + t3)));
    u32 t6 = (t4 + (t0 << 0x6u));
    u32 t7 = (t5 + (t6 << 0x2u));
    u32 t8 = battle_func_003de7fc(0x0u, t2, t7, 0x0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00200fe4, 92)
extern "C" u32 __h18_lift_00200fe4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00200fe4");
extern "C" u32 __h18_lift_00200fe4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[0] = 0x3f000000u;
    r2 = 0x433a58u;
    _cfg_wr32(r0, s[0]);
    s[1] = 0x3f800000u;
    _cfg_wr32((r0 + 0x4u), s[0]);
    r1 = (r0) + (0x8u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd8((r1 + 0x6cu)); }
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00201030; }
    r1 = _cfg_rd32((r1 + 0x2cu));
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32(r2);
    r2 = _cfg_rd32((r1 + 0x30u));
    _cfg_wr32((r0 + 0x4u), r2);
    r1 = _cfg_rd32((r1 + 0x34u));
    _cfg_wr32((r0 + 0x8u), r1);
L_00201030:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00211ad4, 92)
extern "C" u32 __h18_lift_00211ad4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00211ad4");
extern "C" u32 __h18_lift_00211ad4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43dc20u;
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00211b0c; }
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00211b0c; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_00211b0c:;
    r1 = 0x5u;
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x10u), s[0]);
    _cfg_wr32((r4 + 0x14u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00219bc8, 92)
extern "C" u32 __h18_lift_00219bc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00219bc8");
extern "C" u32 __h18_lift_00219bc8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x44ea80u;
    r0 = _cfg_rd32((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00219c1c; }
    r0 = r4;
    r0 = __h18_call_00250440(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x9u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00219c10; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00219c18; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00219c18; }
    r0 = _cfg_rd8((r5 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00219c18; }
L_00219c10:;
    r0 = r4;
    r0 = __h18_call_00250420(r0, r1, r2, r3);
L_00219c18:;
    _cfg_wr32((r5 + 0x2cu), r4);
L_00219c1c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00221e60, 92)
extern "C" u32 battle_func_00221e60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002582e8(a0, a1, a2, a3);
    if (t0 != 0x0u) {
        u32 t1 = func_0024df10(t0, 0u, 0u, 0u);
        u32 t2 = battle_func_0024df00(0x0u, 0u, 0u, 0u);
    }
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e088u + 0x4u)));
    u32 t4 = battle_func_002bf41c(t3, 0u, 0u, 0u);
    if (t4 != 0x0u) {
        u32 t5 = ui_func_00262c64(t4, 0u, 0u, 0u);
        u32 t6 = engine_func_0024de78(t5, 0u, 0u, 0u);
        u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e088u + 0x4u)));
        u32 t8 = battle_func_002c45b8(t7, 0x0u, 0u, 0u);
    }
    return 0x1u;
}

// DECOMP_FUNC(0x00222838, 92)
extern "C" u32 engine_func_00222838(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x2u, 0u, 0u, 0u);
    u32 t3 = script_vm_func_00276c24(t0, t1, t2, 0u);
    *reinterpret_cast<u8*>((0x49f91cu + 0x2f8u)) = static_cast<u8>(0x0u);
    u32 t4 = AsdSequence_func_002c59b8(0x8u, 0x0u, 0x0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00223a34, 92)
extern "C" u32 __h18_lift_00223a34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00223a34");
extern "C" u32 __h18_lift_00223a34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x500u, N, Z, C, V);
    if (C && !Z) { r0 = 0x0u; }
    if (C && !Z) { goto L_00223a88; }
    r2 = 0x43e2a8u;
    r3 = (r0) + ((r0 << 2u));
    r0 = (r3) + ((r0 << 3u));
    (void)_cfg_sub_f(r1, 0x3fu, N, Z, C, V);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = (r2) + ((r0 << 2u));
    r0 = (r0) + (0xc000u);
    r0 = (r0) + (0x1f8u);
    if (!Z && (N == V)) { r1 = _cfg_rd16((r0 + 0x2eu)); }
    if (!Z && (N == V)) { r1 = (r1) | (0xfcu); }
    if (!Z && (N == V)) { goto L_00223a80; }
    r2 = _cfg_rd16((r0 + 0x2eu));
    r3 = 0xfcu;
    r1 = (r3) & ((r1 << 2u));
    r2 = (r2) & ~(0xfcu);
    r1 = (r1) | (r2);
L_00223a80:;
    _cfg_wr16((r0 + 0x2eu), r1);
    r0 = 0x1u;
L_00223a88:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002355b8, 92)
extern "C" u32 __h18_lift_002355b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002355b8");
extern "C" u32 __h18_lift_002355b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x235u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00235608; }
    r0 = 0x1c0u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00235604; }
    r0 = 0x424u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00235604; }
    r0 = 0x1u;
    r0 = __h18_call_0028796c(r0, r1, r2, r3);
    r1 = 0x4u;
    r0 = __h18_call_00287958(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00235608; }
L_00235604:;
    r0 = 0x1u;
L_00235608:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023c6c0, 92)
extern "C" u32 __h18_lift_0023c6c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_0023c6c0");
extern "C" u32 __h18_lift_0023c6c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r3;
    r3 = r1;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0x434290u;
    r6 = r2;
    r5 = _cfg_rd32((sp + 0x10u));
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023c6fc; }
    r1 = _cfg_rd8((r0 + 0x5u));
    r1 = (r1) | (0x4u);
    _cfg_wr8((r0 + 0x5u), r1);
L_0023c6fc:;
    r1 = 0x16u;
    _cfg_wr32((r0 + 0x28u), r6);
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr16((r0 + 0x24u), r4);
    _cfg_wr16((r0 + 0x26u), r5);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002525d4, 92)
extern "C" u32 __h18_lift_002525d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002525d4");
extern "C" u32 __h18_lift_002525d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x464b8cu;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (Z) { r4 = _cfg_rd32(r1); }
    if (Z) { goto L_00252620; }
    r2 = 0x464b94u;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r4 = _cfg_rd32(r2); }
    if (Z) { goto L_0025261c; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r4 = _cfg_rd32((r1 + 0x4u)); }
    if (Z) { goto L_00252620; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r4 = _cfg_rd32((r2 + 0x4u)); }
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = 0x1u; }
    if (!Z) { goto L_00252624; }
L_0025261c:;
    r0 = __h18_call_002a3068(r0, r1, r2, r3);
L_00252620:;
    r0 = r4;
L_00252624:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026dd68, 92)
extern "C" u32 __h18_lift_0026dd68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026dd68");
extern "C" u32 __h18_lift_0026dd68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x44e140u;
    r4 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026ddb8; }
    r0 = 0x1e66u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_0026ddb8; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_0026ddac; }
    r0 = 0x1300u;
    r0 = _cfg_rd16((r0 + r4));
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0026ddb8; }
L_0026ddac:;
    r4 = (r4) + (0x1800u);
    r4 = (r4) + (0x98u);
    _cfg_wr32(r4, r5);
L_0026ddb8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027de38, 92)
extern "C" u32 __h18_lift_0027de38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027de38");
extern "C" u32 __h18_lift_0027de38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = r1;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0x44a0u;
    r1 = _cfg_rd32((r1 + r0));
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { _cfg_logic_f((r1) & (0x100u), N, Z); }
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0027de88; }
    r1 = (r0) + (0x2000u);
    r0 = (~(0x0u));
    r3 = _cfg_rd32((r1 + 0x230u));
    r1 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
    r2 = r5;
    r0 = r1;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = __h18_call_0022a640(r0, r1, r2, r3);
L_0027de88:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002aef6c, 92)
extern "C" u32 engine_func_002aef6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x2au)));
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t2 = camp_func_0014c9bc(t1, a0, a1, a3);
    if (t2 != 0x0u) return t2;
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x2au)));
    u32 t4 = Tbb_GetGlobalSubTable(0x19u, t3, 0u, 0u);
    u32 t5 = Tbb_GetPayloadData(t4, 0u, 0u, 0u);
    u32 t6 = (a1 + (a1 << 0x2u));
    u32 t7 = (t5 + 0x4u);
    u32 t8 = (t7 + (t6 << 0x2u));
    u32 t9 = (t8 - 0x14u);
    return t9;
}

// DECOMP_FUNC(0x002cd7c8, 92)
extern "C" u32 __h18_lift_002cd7c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002cd7c8");
extern "C" u32 __h18_lift_002cd7c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43dc20u;
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cd800; }
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cd800; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_002cd800:;
    r0 = 0x0u;
    r1 = 0x1u;
    s[0] = 0x0u;
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((r4 + 0x10u), s[0]);
    _cfg_wr32((r4 + 0x14u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002e1b34, 92)
extern "C" u32 __h18_lift_002e1b34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e1b34");
extern "C" u32 __h18_lift_002e1b34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43dc20u;
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e1b6c; }
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e1b6c; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_002e1b6c:;
    r1 = 0x4u;
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x10u), s[0]);
    _cfg_wr32((r4 + 0x14u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00211ce4, 96)
extern "C" u32 __h18_lift_00211ce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00211ce4");
extern "C" u32 __h18_lift_00211ce4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    s[0] = 0x3f800000u;
    s[1] = 0x0u;
    if (Z) { r0 = (r0) + (0x24u); }
    if (Z) { { u32 _b = r0; _cfg_wr32(_b + 0u, s[0]); _cfg_wr32(_b + 4u, s[1]); } }
    if (Z) { goto L_00211d34; }
    s[2] = r4;
    _cfg_wr32((r0 + 0x24u), s[1]);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x28u), s[1]);
L_00211d34:;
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

// DECOMP_FUNC(0x00221b18, 96)
extern "C" u32 __h18_lift_00221b18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00221b18");
extern "C" u32 __h18_lift_00221b18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x433a58u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00221b68; }
    s[4] = _cfg_rd32((r0 + 0x2cu));
    s[0] = 0x3f000000u;
    s[3] = _cfg_rd32((r0 + 0x30u));
    s[2] = _cfg_rd32((r0 + 0x34u));
    s[4] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[1] = 0x3dcccccdu;
    r1 = 0x4u;
    _cfg_wr8((r0 + 0x6cu), r1);
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x44u), s[0]);
    r0 = (r0) + (0x3cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
L_00221b68:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00237ad4, 96)
extern "C" u32 __h18_lift_00237ad4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00237ad4");
extern "C" u32 __h18_lift_00237ad4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4c6410u;
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = 0x44e348u;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x1u; }
    if (Z) { r5 = 0x0u; }
    r0 = r4;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00237b14; }
    r0 = __h18_call_0010f4e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00237b28; }
L_00237b14:;
    r0 = 0x0u;
    r1 = sp;
    _cfg_wr8(sp, r0);
    r0 = __h18_call_00351fc0(r0, r1, r2, r3);
    r0 = _cfg_rd8s(sp);
L_00237b28:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002485f0, 96)
extern "C" u32 __h18_lift_002485f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002485f0");
extern "C" u32 __h18_lift_002485f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = 0x4222f983u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[17] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    sp = (sp) - (0x44u);
    s[0] = s[17];
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[16] = s[0];
    s[0] = s[17];
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[17] = s[0];
    r0 = sp;
    r0 = __h18_call_00256c3c(r0, r1, r2, r3);
    s[0] = _cfg_u32((-_cfg_f32(s[17])));
    _cfg_wr32(sp, s[16]);
    r0 = sp;
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0x20u), s[17]);
    _cfg_wr32((sp + 0x28u), s[16]);
    r0 = __h18_call_002db968(r0, r1, r2, r3);
    sp = (sp) + (0x44u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025a318, 96)
extern "C" u32 __h18_lift_0025a318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025a318");
extern "C" u32 __h18_lift_0025a318(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43dc20u;
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025a350; }
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025a350; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_0025a350:;
    r0 = 0x0u;
    r1 = 0x3u;
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr32((r4 + 0x8u), r1);
    _cfg_wr32((r4 + 0x10u), s[0]);
    _cfg_wr32((r4 + 0x14u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025c470, 96)
extern "C" u32 __h18_lift_0025c470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025c470");
extern "C" u32 __h18_lift_0025c470(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x1cu);
    r1 = (sp) + (0xcu);
    r0 = 0x4474f0u;
    r2 = sp;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    }
    r0 = _cfg_rd32((r0 + 0x4u));
    r3 = (r0) + (0x1cu);
    s[1] = _cfg_rd32((r0 + 0x294u));
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32(sp, s[0]);
    s[1] = _cfg_rd32((r0 + 0x298u));
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x4u), s[0]);
    s[1] = _cfg_rd32((r0 + 0x29cu));
    r0 = 0x49f3f0u;
    s[0] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x8u), s[0]);
    r0 = __h18_call_002c20a8(r0, r1, r2, r3);
    sp = (sp) + (0x1cu);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002aabb0, 96)
extern "C" u32 __h18_lift_002aabb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002aabb0");
extern "C" u32 __h18_lift_002aabb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4652a0u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r12 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r2 + 0x4u));
    r4 = (r12) + ((r1 << 2u));
    r4 = (r4) + (0x8u);
    (void)_cfg_sub_f(r4, r3, N, Z, C, V);
    if (C) { _cfg_wr32(r2, r3); }
    if (C) { goto L_002aac04; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aac04; }
    r1 = (r1) - (0x1u);
    r4 = 0x0u;
    r6 = (r0) | ((r1 << 20u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = (r12) + (0x8u);
    if (!Z) { r1 = (r1) + (0x1u); }
    _cfg_wr32(r2, r0);
    r0 = (r0) + ((r1 << 2u));
    _cfg_wr32(r2, r0);
L_002aac04:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002aec20, 96)
extern "C" u32 __h18_lift_002aec20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002aec20");
extern "C" u32 __h18_lift_002aec20(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r5 = r0;
    r4 = r1;
    r6 = r2;
    if (Z) { goto L_002aec4c; }
    r0 = 0x432fc8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002a704c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aec78; }
L_002aec4c:;
    r0 = r4;
    r0 = __h18_call_002a728c(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r1 = r0;
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_002aec78; }
    r2 = r6;
    r0 = r5;
    r0 = __h18_call_002a6fa0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
L_002aec78:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c1f44, 96)
extern "C" u32 __h18_lift_002c1f44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c1f44");
extern "C" u32 __h18_lift_002c1f44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r4 = 0x4e1f68u;
    r0 = 0x0u;
    r1 = (r4) + (0x1000u);
    r5 = _cfg_rd32((r1 + 0x204u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c1f9c; }
    r2 = (~(0x0u));
    r1 = r6;
    r0 = (r4) + (0x250u);
    r0 = __h18_call_00132cc8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_002c1f9c; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r3 = (~(0x0u));
    r2 = r5;
    r1 = r6;
    r0 = (r4) + (0x250u);
    r0 = __h18_call_002af648(r0, r1, r2, r3);
L_002c1f9c:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002c586c, 96)
extern "C" u32 __h18_lift_002c586c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c586c");
extern "C" u32 __h18_lift_002c586c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r4 = r0;
    r0 = __h18_call_0011c87c(r0, r1, r2, r3);
    r12 = 0xf4240u;
    r3 = 0x0u;
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r12)); r2 = static_cast<u32>(_p); r5 = static_cast<u32>(_p >> 32); }
    r1 = r5 + (r1 * r12);
    _cfg_wr32(sp, r2);
    r1 = r1 + (r0 * r3);
    r2 = 0x44e630u;
    r3 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x4u), r1);
    r1 = sp;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0011c184(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r4; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00211708, 100)
extern "C" u32 __h18_lift_00211708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00211708");
extern "C" u32 __h18_lift_00211708(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x446fe8u;
    r12 = _cfg_rd8(r12);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00211760; }
    r12 = 0x49e85cu;
    s[0] = _cfg_rd32((r12 + 0x320u));
    s[1] = _cfg_rd32((r12 + 0x324u));
    s[2] = _cfg_rd32((r12 + 0x328u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    s[0] = _cfg_rd32((r12 + 0x32cu));
    s[1] = _cfg_rd32((r12 + 0x330u));
    s[2] = _cfg_rd32((r12 + 0x334u));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    s[0] = _cfg_rd32((r12 + 0x338u));
    s[1] = _cfg_rd32((r12 + 0x33cu));
    s[2] = _cfg_rd32((r12 + 0x340u));
    r12 = (r12) + (0x344u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = 0x1u;
L_00211760:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002210b0, 100)
extern "C" u32 engine_func_002210b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[8] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e188u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? (0x14u) : (a1);
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0xa11u)) = static_cast<u8>(t1); }
    u32 t2 = func_0028686c(t0, t1, a2, a3);
    u32 t3 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t4 = engine_func_00289640(t3, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(sp_base) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((sp_base + 0x4u)) = static_cast<u32>(0x0u);
    u32 t5 = engine_func_00286928(t2, t3, t4, 0x8u);
    return t5;
}

// DECOMP_FUNC(0x00245330, 100)
extern "C" u32 __h18_lift_00245330(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_00245330");
extern "C" u32 __h18_lift_00245330(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = r3;
    r3 = r1;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0x434290u;
    r5 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r2 = 0x0u;
    r4 = _cfg_rd32((sp + 0x1cu));
    r0 = _cfg_rd32(r0);
    s[16] = _cfg_rd32((sp + 0x18u));
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00245374; }
    r1 = _cfg_rd8((r0 + 0x5u));
    r1 = (r1) | (0x4u);
    _cfg_wr8((r0 + 0x5u), r1);
L_00245374:;
    r1 = 0x22u;
    _cfg_wr32((r0 + 0x14u), r5);
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x28u), s[16]);
    _cfg_wr32((r0 + 0x4cu), r6);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00289ae8, 100)
extern "C" u32 __h18_lift_00289ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289ae8");
extern "C" u32 __h18_lift_00289ae8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43dc20u;
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00289b20; }
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00289b20; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_00289b20:;
    r3 = (r4) + (0x8u);
    r2 = 0x1u;
    r1 = 0x3u;
    s[0] = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x10u), s[0]);
    _cfg_wr32((r4 + 0x14u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029e01c, 100)
extern "C" u32 __h18_lift_0029e01c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e01c");
extern "C" u32 __h18_lift_0029e01c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44e140u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x0u;
    r4 = _cfg_rd32((r1 + 0x4u));
    r2 = (r4) + (0x1e00u);
    r2 = (r2) + (0x66u);
    r1 = (r4) + (0x1000u);
    r3 = _cfg_rd8(r2);
    _cfg_wr8(r2, r0);
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (Z) { goto L_0029e05c; }
    (void)_cfg_sub_f(r3, 0x7u, N, Z, C, V);
    if (!Z) { goto L_0029e078; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_0029e078; }
    goto L_0029e064;
L_0029e05c:;
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_0029e078; }
L_0029e064:;
    _cfg_wr32((r1 + 0x2e4u), r5);
    r0 = __h18_call_00293e4c(r0, r1, r2, r3);
    r4 = (r4) + (0x1e00u);
    r4 = (r4) + (0x63u);
    _cfg_wr8(r4, r5);
L_0029e078:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ac880, 100)
extern "C" u32 __h18_lift_002ac880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac880");
extern "C" u32 __h18_lift_002ac880(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr8((r4 + 0x8u), r0);
    r0 = r1; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_002ac8d8; }
    r1 = _cfg_rd32(r0);
    r2 = 0x4b4e4243u;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_002ac8d8; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0xff000000u);
    (void)_cfg_sub_f(r1, 0x100u, N, Z, C, V);
    if (C && !Z) { goto L_002ac8d8; }
    _cfg_wr32(r4, r0);
    r0 = __h18_call_00158e30(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r0) + (0x8u);
    _cfg_wr8((r4 + 0x8u), r1);
    _cfg_wr32((r4 + 0x4u), r0);
L_002ac8d8:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bcd94, 100)
extern "C" u32 __h18_lift_002bcd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bcd94");
extern "C" u32 __h18_lift_002bcd94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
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
    s[1] = 0x0u;
    r2 = _cfg_rd32((r0 + 0xacu));
    r3 = _cfg_rd32((r0 + 0xa8u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = s[1]; }
    s[1] = _cfg_rd32((r0 + 0xa4u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (N == V) { goto L_002bcddc; }
    s[3] = r2;
    s[2] = _cfg_rd32((r0 + 0xa0u));
    s[4] = r3;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[4] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
L_002bcddc:;
    r2 = 0x0u;
    _cfg_wr32((r0 + 0xa0u), s[1]);
    _cfg_wr32((r0 + 0xa4u), s[0]);
    r0 = (r0) + (0xa8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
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

// DECOMP_FUNC(0x002c9ad8, 100)
extern "C" u32 __h18_lift_002c9ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c9ad8");
extern "C" u32 __h18_lift_002c9ad8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    s[9] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    r4 = 0x447e88u;
    s[8] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[7] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    s[6] = 0x3d638e39u;
    r0 = _cfg_rd32(r4);
    r1 = (r0) + (0x138u);
    _cfg_wr32((r0 + 0x150u), s[9]);
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[6]));
    _cfg_wr32((r0 + 0x154u), s[8]);
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[6]));
    _cfg_wr32((r0 + 0x158u), s[7]);
    r0 = (r0) + (0x150u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    }
    _cfg_wr32(r0, s[9]);
    _cfg_wr32((r0 + 0x4u), s[8]);
    _cfg_wr32((r0 + 0x8u), s[6]);
    r0 = __h18_call_00287e4c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x50u), s[0]);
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

// DECOMP_FUNC(0x00211d8c, 104)
extern "C" u32 __h18_lift_00211d8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00211d8c");
extern "C" u32 __h18_lift_00211d8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00211de4; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    s[0] = 0x3f800000u;
    s[1] = 0x0u;
    if (Z) { r0 = (r0) + (0xcu); }
    if (Z) { { u32 _b = r0; _cfg_wr32(_b + 0u, s[0]); _cfg_wr32(_b + 4u, s[1]); } }
    if (Z) { goto L_00211de4; }
    s[2] = r4;
    _cfg_wr32((r0 + 0xcu), s[1]);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x10u), s[1]);
L_00211de4:;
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

// DECOMP_FUNC(0x00221ab0, 104)
extern "C" u32 __h18_lift_00221ab0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00221ab0");
extern "C" u32 __h18_lift_00221ab0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r5 = 0x0u;
    r1 = 0x70u;
    r2 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x4u), r1);
    r0 = 0x3u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = r5;
    r0 = 0x2009c0u;
    r2 = r5;
    r1 = r5;
    _cfg_wr32((sp + 0x10u), r5);
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002861f8(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_00221b08; }
    r1 = 0x70u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x433a58u;
    _cfg_wr32(r0, r4);
    _cfg_wr8((r4 + 0x6cu), r5);
L_00221b08:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023f3d8, 104)
extern "C" u32 __h18_lift_0023f3d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_0023f3d8");
extern "C" u32 __h18_lift_0023f3d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[320];
    _cfg_zero_sp(sp_buf, 320u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    u32 s[32] = {};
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
    r8 = r2;
    r9 = r3;
    r3 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = 0x434290u;
    r2 = (sp) + (0x2cu);
    s[16] = _cfg_rd32((sp + 0x28u));
    { u32 _b = r2;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r6 = _cfg_rd32(_b + 8u);
    r7 = _cfg_rd32(_b + 12u);
    }
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x15u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x14u), s[16]);
    _cfg_wr32((r0 + 0x28u), r8);
    _cfg_wr32((r0 + 0x4cu), r9);
    _cfg_wr16((r0 + 0x24u), r4);
    _cfg_wr16((r0 + 0x26u), r5);
    _cfg_wr16((r0 + 0x48u), r6);
    _cfg_wr16((r0 + 0x4au), r7);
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
    sp += 32u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025be50, 104)
extern "C" u32 engine_func_0025be50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = AsdMdlManager_func_002a135c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    *reinterpret_cast<u32*>((t1 + 0x8u)) = static_cast<u32>(a2);
    u32 t2 = AsdModel_func_002b2b78(a0, a1, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    *reinterpret_cast<u32*>((t3 + 0x4u)) = static_cast<u32>(t2);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    u32 t5 = engine_func_002a9498(t4, a2, 0u, 0u);
    u32 t6 = AsdMdlManager_func_002b2928(t0, 0u, 0u, 0u);
    u32 t7 = AsdList_func_002b2814(0x4dad60u, t0, 0x0u, 0u);
    return t0;
}

// DECOMP_FUNC(0x002e22b4, 104)
extern "C" u32 __h18_lift_002e22b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002e22b4");
extern "C" u32 __h18_lift_002e22b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x43df98u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    if (Z) { goto L_002e22dc; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_002e2314; }
    goto L_002e2310;
L_002e22dc:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e2310; }
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002e2310; }
    r0 = _cfg_rd32(r4);
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x164u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_002e2310:;
    r0 = 0x0u;
L_002e2314:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f0160, 104)
extern "C" u32 __h18_lift_002f0160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002f0160");
extern "C" u32 __h18_lift_002f0160(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x28u);
    r5 = 0x43427cu;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x28u));
    r6 = 0x1u;
    r4 = (r0) + (0x100u);
    _cfg_wr16((r4 + 0x4cu), r6);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r5 = _cfg_rd32((r0 + 0x20u));
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r0;
    r2 = r5;
    r0 = sp;
    r0 = __h18_call_002475e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((sp + 0x2u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { _cfg_wr16((r4 + 0x4eu), r0); }
    if (!Z) { _cfg_wr16((r4 + 0x4eu), r6); }
    sp = (sp) + (0x28u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002f5b58, 104)
extern "C" u32 engine_func_002f5b58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dad0u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xa4u)));
    u32 t2 = engine_func_002c4360(t1, a1, a2, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xa8u)));
    u32 t4 = engine_func_002c4360(t3, 0u, 0u, 0u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xacu)));
    u32 t6 = engine_func_002c4360(t5, 0u, 0u, 0u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xb0u)));
    u32 t8 = script_vm_func_002a7b50(t7, 0u, 0u, 0u);
    u32 t9 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xa0u)));
    u32 t10 = script_vm_func_002a755c(t9, 0u, 0u, 0u);
    u32 t11 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x10u)));
    u32 t12 = func_0031bac0(t11, 0u, 0u, 0u);
    u32 t13 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xcu)));
    u32 t14 = func_00309e5c(t13, 0u, 0u, 0u);
    u32 t15 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t16 = battle_func_002c45b8(t15, 0x0u, 0u, 0u);
    u32 t17 = engine_func_002c4360(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x43dad0u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002ffe9c, 104)
extern "C" u32 __h18_lift_002ffe9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ffe9c");
extern "C" u32 __h18_lift_002ffe9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r1 = 0x435d18u;
    r3 = _cfg_rd32(r1);
    r1 = 0x3028u;
    r1 = _cfg_rd32((r1 + r3));
    _cfg_logic_f((r1) & (0x4000u), N, Z);
    if (Z) { goto L_002ffee4; }
    r0 = r3;
    r0 = __h18_call_003da7e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_002ffef8; }
    goto L_002ffef4;
L_002ffee4:;
    r2 = ((r0) & 0xFFFFu);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r4)));
    r0 = r3;
    r0 = __h18_call_003da0e0(r0, r1, r2, r3);
L_002ffef4:;
    r0 = 0x0u;
L_002ffef8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00289770, 108)
extern "C" u32 __h18_lift_00289770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289770");
extern "C" u32 __h18_lift_00289770(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r2 = (r0) + (0x24800u);
    r0 = 0x0u;
    r1 = (r4) & ~(0xffu);
    r1 = (r1) | (r0);
    r3 = (r0 << 8u);
    r1 = (r1) & ~(0xff00u);
    r3 = (r3) & (0xff00u);
    r12 = (r0 << 16u);
    r1 = (r1) | (r3);
    r3 = (r12) & (0xff0000u);
    r12 = (r1) & ~(0xff0000u);
    r1 = (r0 << 24u);
    r2 = (r2) + (0x384u);
    r0 = (r12) | (r3);
    r0 = (r0) & ~(0xff000000u);
    r0 = (r0) | (r1);
    _cfg_wr32((r2 + 0x10u), s[17]);
    s[0] = 0x0u;
    _cfg_wr32(r2, r0);
    _cfg_wr32((r2 + 0x14u), s[16]);
    _cfg_wr32((r2 + 0x4u), s[0]);
    _cfg_wr32((r2 + 0x8u), s[0]);
    _cfg_wr32((r2 + 0xcu), s[0]);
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

// DECOMP_FUNC(0x0029db94, 108)
extern "C" u32 __h18_lift_0029db94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029db94");
extern "C" u32 __h18_lift_0029db94(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x44e140u;
    r6 = r2;
    r4 = _cfg_rd32((r1 + 0x4u));
    r1 = r0;
    r0 = (r4) + (0x1300u);
    r0 = __h18_call_0024d9e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x1e00u);
    r0 = (r0) + (0x66u);
    if (!Z) { r1 = 0x6u; }
    if (Z) { r1 = 0x2u; }
    _cfg_wr8(r0, r1);
    r0 = (r4) + (0x1000u);
    r1 = (r4) + (0x1c00u);
    r0 = (r0) + (0xe70u);
    r1 = (r1) + (0x2b8u);
    r4 = (r4) + (0x1e00u);
    r2 = 0x1u;
    r4 = (r4) + (0x71u);
    _cfg_wr8(r0, r6);
    r3 = 0x0u;
    _cfg_wr8(r1, r2);
    _cfg_wr8(r4, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a21b8, 108)
extern "C" u32 __h18_lift_002a21b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a21b8");
extern "C" u32 __h18_lift_002a21b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { r2 = r0; }
    if (Z) { goto L_002a2218; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r2 = (((r0 << 1u)) >= 32u ? 0u : ((r2) << (((r0 << 1u)) & 31u))); }
    if (Z) { goto L_002a2218; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_002a2218; }
    r3 = 0x49249249u;
    r1 = 0x0u;
    r12 = 0x49249249u;
    r2 = r3;
    { u64 _p = ((static_cast<u64>(r1) << 32) | static_cast<u64>(r3)) + (static_cast<u64>(r0) * static_cast<u64>(r2)); r3 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r3 = 0x0u;
    { u64 _p = ((static_cast<u64>(r3) << 32) | static_cast<u64>(r12)) + (static_cast<u64>(r0) * static_cast<u64>(r2)); r12 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r1 = (((r1 >> 2u)) >= 32u ? 0u : ((r1) >> (((r1 >> 2u)) & 31u)));
    r1 = (r1) - ((r1 << 3u));
    r1 = _cfg_add_f(r0, (r1 << 1u), N, Z, C, V);
    r0 = (((r3 >> 2u)) >= 32u ? 0u : ((r0) >> (((r3 >> 2u)) & 31u)));
    r0 = (((r0 << 4u)) >= 32u ? 0u : ((r0) << (((r0 << 4u)) & 31u)));
    if (!Z) { r0 = (r0) + (r1); }
    if (!Z) { r0 = (r0) + (0x2u); }
    r2 = (((r0 >> 1u)) >= 32u ? 0u : ((r2) >> (((r0 >> 1u)) & 31u)));
L_002a2218:;
    r0 = r2;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a8608, 108)
extern "C" u32 __h18_lift_002a8608(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a8608");
extern "C" u32 __h18_lift_002a8608(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r2;
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a866c; }
    r0 = 0x131eu;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16((r0 + r5));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0xa0u));
    r1 = (r0) + (0x4u);
    r1 = (r1) + ((r4 << 1u));
    _cfg_wr16((r1 + 0x24u), r6);
    if (Z) { r1 = _cfg_rd32(r0); }
    if (Z) { r1 = (r1) | (0x100u); }
    if (Z) { goto L_002a8664; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32(r0); }
    if (Z) { r1 = (r1) | (0x200u); }
    if (!Z) { goto L_002a8668; }
L_002a8664:;
    _cfg_wr32(r0, r1);
L_002a8668:;
    r0 = 0x1u;
L_002a866c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
