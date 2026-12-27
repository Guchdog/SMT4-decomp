#include "script/flowscript.h"
#include "script/script_vm.h"
#include "engine/map_runtime.h"
#include "battle/battle.h"
#include "camp/unite.h"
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

extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_0018aba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("mapIf_func_0018aba8"); // 0x0018aba8
extern "C" u32 __h18_call_00198f1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00198f1c"); // 0x00198f1c
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_001a83c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlUI_Init"); // 0x001a83c8
extern "C" u32 __h18_call_001a8f00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001a8f00"); // 0x001a8f00
extern "C" u32 __h18_call_001a8ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001a8ffc"); // 0x001a8ffc
extern "C" u32 __h18_call_001afb08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001afb08"); // 0x001afb08
extern "C" u32 __h18_call_001d24c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001d24c8"); // 0x001d24c8
extern "C" u32 __h18_call_001d2528(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlHelp_Init"); // 0x001d2528
extern "C" u32 __h18_call_001d2744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlUnit_Init"); // 0x001d2744
extern "C" u32 __h18_call_001d33ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001d33ac"); // 0x001d33ac
extern "C" u32 __h18_call_001dd9f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001dd9f4"); // 0x001dd9f4
extern "C" u32 __h18_call_001ddb40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001ddb40"); // 0x001ddb40
extern "C" u32 __h18_call_001e1f4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlDebug_func_001e1f4c"); // 0x001e1f4c
extern "C" u32 __h18_call_001e2144(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlEvent_func_001e2144"); // 0x001e2144
extern "C" u32 __h18_call_001e2258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlStage_func_001e2258"); // 0x001e2258
extern "C" u32 __h18_call_001e446c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001e446c"); // 0x001e446c
extern "C" u32 __h18_call_001f7ca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001f7ca0"); // 0x001f7ca0
extern "C" u32 __h18_call_001f7e1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlCamera_func_001f7e1c"); // 0x001f7e1c
extern "C" u32 __h18_call_001f7f00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlEditor_func_001f7f00"); // 0x001f7f00
extern "C" u32 __h18_call_001f80b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlEffect_func_001f80b0"); // 0x001f80b0
extern "C" u32 __h18_call_001f81ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001f81ec"); // 0x001f81ec
extern "C" u32 __h18_call_001f8730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001f8730"); // 0x001f8730
extern "C" u32 __h18_call_001fa68c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fa68c"); // 0x001fa68c
extern "C" u32 __h18_call_001fa75c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fa75c"); // 0x001fa75c
extern "C" u32 __h18_call_001fa840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fa840"); // 0x001fa840
extern "C" u32 __h18_call_001fb2fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fb2fc"); // 0x001fb2fc
extern "C" u32 __h18_call_001fc1a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fc1a4"); // 0x001fc1a4
extern "C" u32 __h18_call_00207e04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlEncount_func_00207e04"); // 0x00207e04
extern "C" u32 __h18_call_0020835c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0020835c"); // 0x0020835c
extern "C" u32 __h18_call_002083a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002083a0"); // 0x002083a0
extern "C" u32 __h18_call_0020d530(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020d530"); // 0x0020d530
extern "C" u32 __h18_call_0020e5bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020e5bc"); // 0x0020e5bc
extern "C" u32 __h18_call_0020fe84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0020fe84"); // 0x0020fe84
extern "C" u32 __h18_call_0021ad44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlAIScript_func_0021ad44"); // 0x0021ad44
extern "C" u32 __h18_call_0021ae48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlGameOver_func_0021ae48"); // 0x0021ae48
extern "C" u32 __h18_call_0021aff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021aff4"); // 0x0021aff4
extern "C" u32 __h18_call_0021b1f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021b1f0"); // 0x0021b1f0
extern "C" u32 __h18_call_0021bb08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021bb08"); // 0x0021bb08
extern "C" u32 __h18_call_0021de1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021de1c"); // 0x0021de1c
extern "C" u32 __h18_call_0021e8b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0021e8b0"); // 0x0021e8b0
extern "C" u32 __h18_call_002227fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002227fc"); // 0x002227fc
extern "C" u32 __h18_call_00223a34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00223a34"); // 0x00223a34
extern "C" u32 __h18_call_0025506c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025506c"); // 0x0025506c
extern "C" u32 __h18_call_0025508c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025508c"); // 0x0025508c
extern "C" u32 __h18_call_00255108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255108"); // 0x00255108
extern "C" u32 __h18_call_00255198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255198"); // 0x00255198
extern "C" u32 __h18_call_00255318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255318"); // 0x00255318
extern "C" u32 __h18_call_00255398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255398"); // 0x00255398
extern "C" u32 __h18_call_002553c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002553c0"); // 0x002553c0
extern "C" u32 __h18_call_002553ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002553ec"); // 0x002553ec
extern "C" u32 __h18_call_00256020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00256020"); // 0x00256020
extern "C" u32 __h18_call_00256078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00256078"); // 0x00256078
extern "C" u32 __h18_call_002562e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002562e4"); // 0x002562e4
extern "C" u32 __h18_call_00256364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00256364"); // 0x00256364
extern "C" u32 __h18_call_002563d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002563d4"); // 0x002563d4
extern "C" u32 __h18_call_00262bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00262bcc"); // 0x00262bcc
extern "C" u32 __h18_call_00263eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00263eac"); // 0x00263eac
extern "C" u32 __h18_call_00263ee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00263ee4"); // 0x00263ee4
extern "C" u32 __h18_call_0026407c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026407c"); // 0x0026407c
extern "C" u32 __h18_call_002642d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002642d0"); // 0x002642d0
extern "C" u32 __h18_call_00264368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00264368"); // 0x00264368
extern "C" u32 __h18_call_00264670(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00264670"); // 0x00264670
extern "C" u32 __h18_call_002646d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002646d4"); // 0x002646d4
extern "C" u32 __h18_call_00264774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00264774"); // 0x00264774
extern "C" u32 __h18_call_00264900(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00264900"); // 0x00264900
extern "C" u32 __h18_call_002649c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002649c0"); // 0x002649c0
extern "C" u32 __h18_call_00264a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00264a48"); // 0x00264a48
extern "C" u32 __h18_call_00264b14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00264b14"); // 0x00264b14
extern "C" u32 __h18_call_00264b68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00264b68"); // 0x00264b68
extern "C" u32 __h18_call_0026533c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026533c"); // 0x0026533c
extern "C" u32 __h18_call_002653ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002653ac"); // 0x002653ac
extern "C" u32 __h18_call_00265da4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00265da4"); // 0x00265da4
extern "C" u32 __h18_call_00265e24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00265e24"); // 0x00265e24
extern "C" u32 __h18_call_0026617c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026617c"); // 0x0026617c
extern "C" u32 __h18_call_00266704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00266704"); // 0x00266704
extern "C" u32 __h18_call_002667b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002667b0"); // 0x002667b0
extern "C" u32 __h18_call_002668cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002668cc"); // 0x002668cc
extern "C" u32 __h18_call_002668dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002668dc"); // 0x002668dc
extern "C" u32 __h18_call_00266c58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00266c58"); // 0x00266c58
extern "C" u32 __h18_call_0026fbc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fbc0"); // 0x0026fbc0
extern "C" u32 __h18_call_0026fbd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fbd0"); // 0x0026fbd0
extern "C" u32 __h18_call_0026fc24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fc24"); // 0x0026fc24
extern "C" u32 __h18_call_0026fca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fca0"); // 0x0026fca0
extern "C" u32 __h18_call_0026fd14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fd14"); // 0x0026fd14
extern "C" u32 __h18_call_0027007c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027007c"); // 0x0027007c
extern "C" u32 __h18_call_002701c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002701c4"); // 0x002701c4
extern "C" u32 __h18_call_00270250(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270250"); // 0x00270250
extern "C" u32 __h18_call_00270298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270298"); // 0x00270298
extern "C" u32 __h18_call_00270340(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270340"); // 0x00270340
extern "C" u32 __h18_call_00270404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270404"); // 0x00270404
extern "C" u32 __h18_call_00270458(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270458"); // 0x00270458
extern "C" u32 __h18_call_00270514(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270514"); // 0x00270514
extern "C" u32 __h18_call_0027054c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027054c"); // 0x0027054c
extern "C" u32 __h18_call_00270770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270770"); // 0x00270770
extern "C" u32 __h18_call_0027079c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027079c"); // 0x0027079c
extern "C" u32 __h18_call_0027368c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027368c"); // 0x0027368c
extern "C" u32 __h18_call_002736fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002736fc"); // 0x002736fc
extern "C" u32 __h18_call_0027375c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027375c"); // 0x0027375c
extern "C" u32 __h18_call_00273760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273760"); // 0x00273760
extern "C" u32 __h18_call_002738b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002738b4"); // 0x002738b4
extern "C" u32 __h18_call_0027390c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027390c"); // 0x0027390c
extern "C" u32 __h18_call_00273958(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273958"); // 0x00273958
extern "C" u32 __h18_call_00273a78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273a78"); // 0x00273a78
extern "C" u32 __h18_call_00273a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273a98"); // 0x00273a98
extern "C" u32 __h18_call_00273ab0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273ab0"); // 0x00273ab0
extern "C" u32 __h18_call_00273bdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273bdc"); // 0x00273bdc
extern "C" u32 __h18_call_00273bfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273bfc"); // 0x00273bfc
extern "C" u32 __h18_call_00273ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273ec4"); // 0x00273ec4
extern "C" u32 __h18_call_00273fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273fa4"); // 0x00273fa4
extern "C" u32 __h18_call_002741cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002741cc"); // 0x002741cc
extern "C" u32 __h18_call_002741f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002741f4"); // 0x002741f4
extern "C" u32 __h18_call_00274a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00274a08"); // 0x00274a08
extern "C" u32 __h18_call_002755d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002755d4"); // 0x002755d4
extern "C" u32 __h18_call_00275a18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275a18"); // 0x00275a18
extern "C" u32 __h18_call_00275b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275b48"); // 0x00275b48
extern "C" u32 __h18_call_00275c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275c2c"); // 0x00275c2c
extern "C" u32 __h18_call_00275e38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275e38"); // 0x00275e38
extern "C" u32 __h18_call_00275e58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275e58"); // 0x00275e58
extern "C" u32 __h18_call_00276034(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276034"); // 0x00276034
extern "C" u32 __h18_call_0027605c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027605c"); // 0x0027605c
extern "C" u32 __h18_call_00276170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276170"); // 0x00276170
extern "C" u32 __h18_call_002762d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002762d0"); // 0x002762d0
extern "C" u32 __h18_call_0027636c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027636c"); // 0x0027636c
extern "C" u32 __h18_call_00276488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276488"); // 0x00276488
extern "C" u32 __h18_call_002764a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002764a8"); // 0x002764a8
extern "C" u32 __h18_call_002764d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002764d4"); // 0x002764d4
extern "C" u32 __h18_call_00276580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276580"); // 0x00276580
extern "C" u32 __h18_call_002765b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002765b8"); // 0x002765b8
extern "C" u32 __h18_call_00276718(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276718"); // 0x00276718
extern "C" u32 __h18_call_00276b74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276b74"); // 0x00276b74
extern "C" u32 __h18_call_00276ba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276ba4"); // 0x00276ba4
extern "C" u32 __h18_call_00276bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276bd8"); // 0x00276bd8
extern "C" u32 __h18_call_00276c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276c24"); // 0x00276c24
extern "C" u32 __h18_call_00277dcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00277dcc"); // 0x00277dcc
extern "C" u32 __h18_call_00277f9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_InitRuntimeMemory"); // 0x00277f9c
extern "C" u32 __h18_call_0027b524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("02d_func_0027b524"); // 0x0027b524
extern "C" u32 __h18_call_0027c640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027c640"); // 0x0027c640
extern "C" u32 __h18_call_0027ceb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027ceb8"); // 0x0027ceb8
extern "C" u32 __h18_call_0027cedc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027cedc"); // 0x0027cedc
extern "C" u32 __h18_call_0027d334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d334"); // 0x0027d334
extern "C" u32 __h18_call_0027d67c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d67c"); // 0x0027d67c
extern "C" u32 __h18_call_0027d6e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d6e4"); // 0x0027d6e4
extern "C" u32 __h18_call_0027d700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d700"); // 0x0027d700
extern "C" u32 __h18_call_0027d77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027d77c"); // 0x0027d77c
extern "C" u32 __h18_call_0027d81c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d81c"); // 0x0027d81c
extern "C" u32 __h18_call_0027d830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d830"); // 0x0027d830
extern "C" u32 __h18_call_0027d9b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d9b8"); // 0x0027d9b8
extern "C" u32 __h18_call_0027da20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027da20"); // 0x0027da20
extern "C" u32 __h18_call_0027db00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027db00"); // 0x0027db00
extern "C" u32 __h18_call_0027db24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027db24"); // 0x0027db24
extern "C" u32 __h18_call_0027db38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027db38"); // 0x0027db38
extern "C" u32 __h18_call_0027db78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027db78"); // 0x0027db78
extern "C" u32 __h18_call_0027dbb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbb8"); // 0x0027dbb8
extern "C" u32 __h18_call_0027dbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbd8"); // 0x0027dbd8
extern "C" u32 __h18_call_0027dbfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbfc"); // 0x0027dbfc
extern "C" u32 __h18_call_0027dd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dd94"); // 0x0027dd94
extern "C" u32 __h18_call_0027de00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027de00"); // 0x0027de00
extern "C" u32 __h18_call_0027de14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027de14"); // 0x0027de14
extern "C" u32 __h18_call_0027de38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027de38"); // 0x0027de38
extern "C" u32 __h18_call_0027de94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027de94"); // 0x0027de94
extern "C" u32 __h18_call_0027e108(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e108"); // 0x0027e108
extern "C" u32 __h18_call_0027e5fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e5fc"); // 0x0027e5fc
extern "C" u32 __h18_call_0027e628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e628"); // 0x0027e628
extern "C" u32 __h18_call_0027e668(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e668"); // 0x0027e668
extern "C" u32 __h18_call_0027e9d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e9d0"); // 0x0027e9d0
extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_0027ee10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027ee10"); // 0x0027ee10
extern "C" u32 __h18_call_0027ee6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("mapDepart_func_0027ee6c"); // 0x0027ee6c
extern "C" u32 __h18_call_0027f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f10c"); // 0x0027f10c
extern "C" u32 __h18_call_0027f228(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f228"); // 0x0027f228
extern "C" u32 __h18_call_0027f40c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f40c"); // 0x0027f40c
extern "C" u32 __h18_call_0027f684(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f684"); // 0x0027f684
extern "C" u32 __h18_call_0027f6fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f6fc"); // 0x0027f6fc
extern "C" u32 __h18_call_0027fab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027fab8"); // 0x0027fab8
extern "C" u32 __h18_call_0027fbbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027fbbc"); // 0x0027fbbc
extern "C" u32 __h18_call_0027fbc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027fbc8"); // 0x0027fbc8
extern "C" u32 __h18_call_0027fd08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027fd08"); // 0x0027fd08
extern "C" u32 __h18_call_0027fd54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027fd54"); // 0x0027fd54
extern "C" u32 __h18_call_0027fe84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027fe84"); // 0x0027fe84
extern "C" u32 __h18_call_0027ff10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027ff10"); // 0x0027ff10
extern "C" u32 __h18_call_00280054(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00280054"); // 0x00280054
extern "C" u32 __h18_call_002805d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002805d4"); // 0x002805d4
extern "C" u32 __h18_call_0028075c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028075c"); // 0x0028075c
extern "C" u32 __h18_call_00280bf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00280bf8"); // 0x00280bf8
extern "C" u32 __h18_call_00280d30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FrameTex_func_00280d30"); // 0x00280d30
extern "C" u32 __h18_call_00280f3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00280f3c"); // 0x00280f3c
extern "C" u32 __h18_call_002819f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002819f4"); // 0x002819f4
extern "C" u32 __h18_call_002819f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002819f8"); // 0x002819f8
extern "C" u32 __h18_call_002820a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002820a4"); // 0x002820a4
extern "C" u32 __h18_call_00282314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282314"); // 0x00282314
extern "C" u32 __h18_call_00282498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282498"); // 0x00282498
extern "C" u32 __h18_call_00282588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282588"); // 0x00282588
extern "C" u32 __h18_call_00282600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282600"); // 0x00282600
extern "C" u32 __h18_call_0028277c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028277c"); // 0x0028277c
extern "C" u32 __h18_call_002854ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002854ec"); // 0x002854ec
extern "C" u32 __h18_call_0028550c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028550c"); // 0x0028550c
extern "C" u32 __h18_call_00285f14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00285f14"); // 0x00285f14
extern "C" u32 __h18_call_00287a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287a68"); // 0x00287a68
extern "C" u32 __h18_call_00287afc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287afc"); // 0x00287afc
extern "C" u32 __h18_call_00287c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287c44"); // 0x00287c44
extern "C" u32 __h18_call_00287d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287d74"); // 0x00287d74
extern "C" u32 __h18_call_00287e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287e4c"); // 0x00287e4c
extern "C" u32 __h18_call_00287e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287e9c"); // 0x00287e9c
extern "C" u32 __h18_call_00289654(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289654"); // 0x00289654
extern "C" u32 __h18_call_00289770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289770"); // 0x00289770
extern "C" u32 __h18_call_00289810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289810"); // 0x00289810
extern "C" u32 __h18_call_00289870(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289870"); // 0x00289870
extern "C" u32 __h18_call_00289924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289924"); // 0x00289924
extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_00289a58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289a58"); // 0x00289a58
extern "C" u32 __h18_call_00289ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289ac0"); // 0x00289ac0
extern "C" u32 __h18_call_0028a688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_Init"); // 0x0028a688
extern "C" u32 __h18_call_0028d908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028d908"); // 0x0028d908
extern "C" u32 __h18_call_0028f134(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028f134"); // 0x0028f134
extern "C" u32 __h18_call_002900b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002900b0"); // 0x002900b0
extern "C" u32 __h18_call_0029025c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029025c"); // 0x0029025c
extern "C" u32 __h18_call_00290374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290374"); // 0x00290374
extern "C" u32 __h18_call_00290410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290410"); // 0x00290410
extern "C" u32 __h18_call_002904d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002904d0"); // 0x002904d0
extern "C" u32 __h18_call_002904ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002904ec"); // 0x002904ec
extern "C" u32 __h18_call_00290544(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290544"); // 0x00290544
extern "C" u32 __h18_call_0029066c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029066c"); // 0x0029066c
extern "C" u32 __h18_call_00290694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290694"); // 0x00290694
extern "C" u32 __h18_call_002906a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002906a8"); // 0x002906a8
extern "C" u32 __h18_call_00290874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290874"); // 0x00290874
extern "C" u32 __h18_call_00291018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291018"); // 0x00291018
extern "C" u32 __h18_call_0029117c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029117c"); // 0x0029117c
extern "C" u32 __h18_call_00291a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a08"); // 0x00291a08
extern "C" u32 __h18_call_00291cac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("naviMain_func_00291cac"); // 0x00291cac
extern "C" u32 __h18_call_002920e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002920e4"); // 0x002920e4
extern "C" u32 __h18_call_00295904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295904"); // 0x00295904
extern "C" u32 __h18_call_002959c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlTalkBustUp_func_002959c4"); // 0x002959c4
extern "C" u32 __h18_call_00295e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e48"); // 0x00295e48
extern "C" u32 __h18_call_00295e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e74"); // 0x00295e74
extern "C" u32 __h18_call_00297004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297004"); // 0x00297004
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_00297674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297674"); // 0x00297674
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_00297c9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297c9c"); // 0x00297c9c
extern "C" u32 __h18_call_00298fec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00298fec"); // 0x00298fec
extern "C" u32 __h18_call_0029a2d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2d0"); // 0x0029a2d0
extern "C" u32 __h18_call_0029bddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029bddc"); // 0x0029bddc
extern "C" u32 __h18_call_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c0fc"); // 0x0029c0fc
extern "C" u32 __h18_call_0029c650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c650"); // 0x0029c650
extern "C" u32 __h18_call_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c660"); // 0x0029c660
extern "C" u32 __h18_call_0029e3d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e3d0"); // 0x0029e3d0
extern "C" u32 __h18_call_0029e41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e41c"); // 0x0029e41c
extern "C" u32 __h18_call_0029e468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e468"); // 0x0029e468
extern "C" u32 __h18_call_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0f4"); // 0x0029f0f4
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_002a0640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0640"); // 0x002a0640
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a0790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0790"); // 0x002a0790
extern "C" u32 __h18_call_002a0c54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a0c54"); // 0x002a0c54
extern "C" u32 __h18_call_002a0f50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f50"); // 0x002a0f50
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a7604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7604"); // 0x002a7604
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002a7b50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7b50"); // 0x002a7b50
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8"); // 0x002ad6d8
extern "C" u32 __h18_call_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae16c"); // 0x002ae16c
extern "C" u32 __h18_call_002b01a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b01a0"); // 0x002b01a0
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b6e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e44"); // 0x002b6e44
extern "C" u32 __h18_call_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e60"); // 0x002b6e60
extern "C" u32 __h18_call_002b6e78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e78"); // 0x002b6e78
extern "C" u32 __h18_call_002b88c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b88c4"); // 0x002b88c4
extern "C" u32 __h18_call_002b89d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b89d4"); // 0x002b89d4
extern "C" u32 __h18_call_002b8b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b70"); // 0x002b8b70
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b91c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b91c4"); // 0x002b91c4
extern "C" u32 __h18_call_002b9220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9220"); // 0x002b9220
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bc200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc200"); // 0x002bc200
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c"); // 0x002bd25c
extern "C" u32 __h18_call_002bd348(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd348"); // 0x002bd348
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002be828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be828"); // 0x002be828
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bf9e8"); // 0x002bf9e8
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0128"); // 0x002c0128
extern "C" u32 __h18_call_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b94"); // 0x002c0b94
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c1830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1830"); // 0x002c1830
extern "C" u32 __h18_call_002c1ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1ffc"); // 0x002c1ffc
extern "C" u32 __h18_call_002c20a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c20a8"); // 0x002c20a8
extern "C" u32 __h18_call_002c2210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2210"); // 0x002c2210
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c2ba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2ba4"); // 0x002c2ba4
extern "C" u32 __h18_call_002c2bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2bd0"); // 0x002c2bd0
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002c5e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e10"); // 0x002c5e10
extern "C" u32 __h18_call_002c5e20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e20"); // 0x002c5e20
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_002c8630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c8630"); // 0x002c8630
extern "C" u32 __h18_call_002c8c90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c8c90"); // 0x002c8c90
extern "C" u32 __h18_call_002c9c1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c9c1c"); // 0x002c9c1c
extern "C" u32 __h18_call_002d1da0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002d1da0"); // 0x002d1da0
extern "C" u32 __h18_call_002d41a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d41a0"); // 0x002d41a0
extern "C" u32 __h18_call_002d47c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002d47c8"); // 0x002d47c8
extern "C" u32 __h18_call_002d5780(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d5780"); // 0x002d5780
extern "C" u32 __h18_call_002d78bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d78bc"); // 0x002d78bc
extern "C" u32 __h18_call_002e11bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002e11bc"); // 0x002e11bc
extern "C" u32 __h18_call_002e8294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlTargetSelect_Init"); // 0x002e8294
extern "C" u32 __h18_call_002e8ba0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e8ba0"); // 0x002e8ba0
extern "C" u32 __h18_call_002e8f9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e8f9c"); // 0x002e8f9c
extern "C" u32 __h18_call_002e9b20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e9b20"); // 0x002e9b20
extern "C" u32 __h18_call_002ea100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ea100"); // 0x002ea100
extern "C" u32 __h18_call_002ea4c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ea4c0"); // 0x002ea4c0
extern "C" u32 __h18_call_002eb0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002eb0f4"); // 0x002eb0f4
extern "C" u32 __h18_call_002f3480(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlActionReflect_func_002f3480"); // 0x002f3480
extern "C" u32 __h18_call_002f364c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002f364c"); // 0x002f364c
extern "C" u32 __h18_call_002faf3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002faf3c"); // 0x002faf3c
extern "C" u32 __h18_call_002fb090(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002fb090"); // 0x002fb090
extern "C" u32 __h18_call_002fb7a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002fb7a0"); // 0x002fb7a0
extern "C" u32 __h18_call_00308d20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00308d20"); // 0x00308d20
extern "C" u32 __h18_call_00316f2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00316f2c"); // 0x00316f2c
extern "C" u32 __h18_call_0032acb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0032acb8"); // 0x0032acb8
extern "C" u32 __h18_call_0032b5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0032b5a0"); // 0x0032b5a0
extern "C" u32 __h18_call_003338b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003338b4"); // 0x003338b4
extern "C" u32 __h18_call_00336a64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00336a64"); // 0x00336a64
extern "C" u32 __h18_call_003372e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003372e0"); // 0x003372e0
extern "C" u32 __h18_call_00337f30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00337f30"); // 0x00337f30
extern "C" u32 __h18_call_00338f30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00338f30"); // 0x00338f30
extern "C" u32 __h18_call_0033a8a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033a8a4"); // 0x0033a8a4
extern "C" u32 __h18_call_0033b5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033b5f8"); // 0x0033b5f8
extern "C" u32 __h18_call_00348e68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00348e68"); // 0x00348e68
extern "C" u32 __h18_call_003729e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003729e8"); // 0x003729e8
extern "C" u32 __h18_call_003946f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003946f0"); // 0x003946f0
extern "C" u32 __h18_call_0039658c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0039658c"); // 0x0039658c
extern "C" u32 __h18_call_003968c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003968c0"); // 0x003968c0
extern "C" u32 __h18_call_00396cb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00396cb4"); // 0x00396cb4
extern "C" u32 __h18_call_00397090(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00397090"); // 0x00397090
extern "C" u32 __h18_call_00397120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00397120"); // 0x00397120
extern "C" u32 __h18_call_003ad974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003ad974"); // 0x003ad974
extern "C" u32 __h18_call_003ae354(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003ae354"); // 0x003ae354
extern "C" u32 __h18_call_003ae550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ae550"); // 0x003ae550
extern "C" u32 __h18_call_003bf140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003bf140"); // 0x003bf140
extern "C" u32 __h18_call_003bf1b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003bf1b8"); // 0x003bf1b8
extern "C" u32 __h18_call_003bf2cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003bf2cc"); // 0x003bf2cc
extern "C" u32 __h18_call_003c04bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c04bc"); // 0x003c04bc
extern "C" u32 __h18_call_003c7eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c7eac"); // 0x003c7eac
extern "C" u32 __h18_call_003c8148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c8148"); // 0x003c8148
extern "C" u32 __h18_call_003c859c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c859c"); // 0x003c859c
extern "C" u32 __h18_call_003c8650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c8650"); // 0x003c8650
extern "C" u32 __h18_call_003c88e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c88e4"); // 0x003c88e4
extern "C" u32 __h18_call_003d9e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003d9e10"); // 0x003d9e10


extern "C" u32 __h18_call_00282e6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282e6c"); // 0x00282e6c
extern "C" u32 __h18_call_00289ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289ae8"); // 0x00289ae8
extern "C" u32 __h18_call_00289b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CommonBg_func_00289b4c"); // 0x00289b4c
extern "C" u32 __h18_call_0028d974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ButtonHelp_Init"); // 0x0028d974
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5978"); // 0x002c5978
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c



extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00
extern "C" u32 __h18_call_002c5978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5978"); // 0x002c5978
extern "C" u32 __h18_call_003986c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003986c0"); // 0x003986c0
extern "C" u32 __h18_call_003986c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003986c8"); // 0x003986c8


namespace smt4::script {

NameMainManager g_NameMainManager = {nullptr, nullptr};
OnesRoomManager g_OnesRoomManager = {nullptr};

//
[[maybe_unused]] static void nameMain_Init_Decompiled(void* arg0, s32 arg1) {
    NameMainWork* work = reinterpret_cast<NameMainWork*>(ui::AsdMem_Alloc(sizeof(NameMainWork), 0x100));
    g_NameMainManager.work = work;

    if (work == nullptr) {
        return;
    }

    ui::AsdMem_Zero(work, sizeof(NameMainWork));

    // Register calculation task ("NameMainProc", priority 2)
    work->proc_task = ui::AsdTask_CreateCalc("NameMainProc", 2, 0, 0, nullptr, work, 0);

    // Register 3D stereo naming display passes (tags 0x7A, 0xD8 or 0x80, 0xDE depending on mode)
    if (arg0 != nullptr && arg1 == 1) {
        ui::AsdTask_CreateDraw("NameDrawUp", 0x80, 1, 0, nullptr, work, 0);
        ui::AsdTask_CreateDraw("NameDrawUp", 0xDE, 1, 0, nullptr, work, 0);
    } else {
        ui::AsdTask_CreateDraw("NameDrawUp", 0x7A, 1, 0, nullptr, work, 0);
        ui::AsdTask_CreateDraw("NameDrawUp", 0xD8, 1, 0, nullptr, work, 0);
    }

    // Register bottom touchscreen virtual keyboard interface (tag 0xE6)
    ui::AsdTask_CreateDraw("NameDrawDown", 0xE6, 1, 0, nullptr, work, 0);
}
// DECOMP_FUNC(0x001d374c, 408)


// Exact ARM body from the ROM, including its task-registration literal pool.
extern "C" u32 __h18_lift_001d374c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nameMain_Init");
extern "C" u32 __h18_lift_001d374c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r0 = 0x40576cu;
    r1 = 0xb1u;
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x960u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r6 = 0x44d180u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = r0;
    _cfg_wr32((r6 + 0x4u), r0);
    if (Z) { goto L_001d3868; }
    r0 = _cfg_rd32(r5);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    r0 = (r4) + (0x10u);
    r0 = __h18_call_003986c8(r0, r1, r2, r3);
L_001d37a4:;
    r1 = 0x21f1acu;
    r0 = 0x1d947cu;
    r2 = _cfg_rd32((r6 + 0x4u));
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = r3;
    r0 = 0x40579cu;
    r1 = 0x2u;
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    r1 = _cfg_rd32(r5);
    r8 = 0x1fe08cu;
    r7 = 0x0u;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r1 = _cfg_rd32((r6 + 0x4u));
    r3 = r7;
    r2 = 0x1u;
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32(sp, r8);
    if (Z) { goto L_001d387c; }
    r0 = 0x4057acu;
    r1 = 0x7au;
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r6 + 0x4u));
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r1);
    r0 = 0x4057acu;
    r2 = 0x1u;
    r1 = 0xd8u;
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
L_001d3834:;
    r2 = 0x21f1c4u;
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r6 + 0x4u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r7);
    }
    r3 = 0x0u;
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x4057b8u;
    r2 = 0x1u;
    r1 = 0xe6u;
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_001d3868:;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_003986c0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001d37a4;
L_001d387c:;
    r0 = 0x4057acu;
    r1 = 0x80u;
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r6 + 0x4u));
    r3 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r1);
    r0 = 0x4057acu;
    r2 = 0x1u;
    r1 = 0xdeu;
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001d3834;
    return r0;
}

//
[[maybe_unused]] static void onesRoom_Init_Decompiled(void* arg0, s32 arg1) {
    (void)arg0; (void)arg1;
    OnesRoomWork* work = reinterpret_cast<OnesRoomWork*>(ui::AsdMem_Alloc(sizeof(OnesRoomWork), 0x100));
    g_OnesRoomManager.work = work;

    if (work == nullptr) {
        return;
    }

    ui::AsdMem_Zero(work, sizeof(OnesRoomWork));

    // Initialize button prompt HUD
    camp::ButtonHelp_Init();

    // Register barracks background & event task ("onesRoom C", priority 2)
    work->calc_task = ui::AsdTask_CreateCalc("onesRoom C", 2, 0, 0, nullptr, work, 0);
}
// DECOMP_FUNC(0x001d38fc, 392)


// Exact ARM body from the ROM, including the resource/task setup tail.
extern "C" u32 __h18_lift_001d38fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("onesRoom_Init");
extern "C" u32 __h18_lift_001d38fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    sp = (sp) - (0xcu);
    r1 = 0x7du;
    r0 = (0x1d3914u) + (0xf4u);
    r0 = r0;
    r4 = 0x1u;
    r1 = 0x100u;
    r3 = 0x14u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    r6 = 0x44d1c8u;
    r7 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32(r6, r0);
    _cfg_wr32(r0, r7);
    _cfg_wr32((r0 + 0x4u), r7);
    _cfg_wr32((r0 + 0x8u), r7);
    _cfg_wr32((r0 + 0xcu), r7);
    _cfg_wr32((r0 + 0x10u), r7);
    if (Z) { _cfg_wr8((r0 + 0x10u), r4); }
    r4 = r0;
    r0 = __h18_call_00289b4c(r0, r1, r2, r3);
    r0 = __h18_call_0028d974(r0, r1, r2, r3);
    r0 = __h18_call_00289ae8(r0, r1, r2, r3);
    r0 = 0xa2u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = (0x1d3978u) + (0xc8u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = (0x1d3984u) + (0xd4u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x0u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x10u));
    _cfg_wr8((r4 + 0x11u), r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d39d4; }
    r1 = 0xffu;
    r0 = 0x0u;
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
    r1 = 0xffu;
    r0 = 0x1u;
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
L_001d39d4:;
    r1 = 0x1fc4bcu;
    r0 = 0x1a95f4u;
    r2 = _cfg_rd32(r6);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r2 = r3;
    r1 = 0x2u;
    r0 = (0x1d39f8u) + (0x80u);
    r0 = __h18_call_002c5978(r0, r1, r2, r3);
    r1 = _cfg_rd32(r6);
    _cfg_wr32(r1, r0);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// ============================================================================
// Atlus FlowScript Bytecode Virtual Machine Engine (scrScriptProcess.cpp)
// ============================================================================

// Semantic draft only; exact byte reproduction is provided by the raw wrapper.
[[maybe_unused]] static s32 FlowScript_ExecuteOpcode_Draft(void* script_ctx) {
    if (script_ctx == nullptr) {
        return -1;
    }

    // 99-case branch table for FlowScript bytecode opcodes (0x00..0x63):
    // Handles stack evaluation, variable storage, arithmetic, comparisons,
    // flow jumps, message calls, and native host command hooks.
    struct VMContext {
        u8 pad_00[0x0C];
        u32 opcode;                     // +0x0C
    };

    auto* vm = reinterpret_cast<VMContext*>(script_ctx);
    u32 op = vm->opcode;

    if (op >= 0x63) {
        // Unknown or out-of-range FlowScript instruction
        return 0;
    }

    switch (op) {
        case 0x00: // NOP / END
            return 0;
        case 0x01: // GOTO
        case 0x02: // JIF (Jump If False)
        case 0x03: // JIT (Jump If True)
        case 0x04: // PUSH_IMM
        case 0x05: // PUSH_VAR
        case 0x06: // POP_VAR
        case 0x07: // ADD
        case 0x08: // SUB
        case 0x09: // MUL
        case 0x0A: // DIV
        case 0x0B: // MOD
        case 0x0C: // CMP_EQ
        case 0x0D: // CMP_NE
        case 0x0E: // CMP_LT
        case 0x0F: // CMP_LE
        case 0x10: // CMP_GT
        case 0x11: // CMP_GE
        case 0x12: // AND
        case 0x13: // OR
        case 0x14: // NOT
        case 0x15: // CALL_FUNC
        case 0x16: // RETURN
        case 0x17: // MSG_OPEN
        case 0x18: // MSG_SELECT
        case 0x19: // SET_FLAG
        case 0x1A: // GET_FLAG
        default:
            return 1;
    }
}

// This ledger label/signature is not supported by the machine code: the
// function ignores both incoming arguments and dispatches on the first word
// of the object reached through g_MapSceneView (global pointer slot 0x447E88).
// The word at +0 is the state index, +4 is a phase/substate, and +8 is a
// per-state counter. The view's camera/current and target vectors at +0x1c
// and +0x28 are already independently established by MapSceneView users.
struct FlowScriptOpcodeEvaluatorViewPrefix {
    u32 state;                           // +0x00: 0x27-entry state dispatch
    u32 phase;                           // +0x04: compared against 0..3
    u32 frame;                           // +0x08: incremented by state handlers
    u8  pad_00c[0x10];
    f32 current[3];                      // +0x1c..+0x24
    f32 target[3];                       // +0x28..+0x30
};
static_assert(offsetof(FlowScriptOpcodeEvaluatorViewPrefix, current) == 0x1c);
static_assert(offsetof(FlowScriptOpcodeEvaluatorViewPrefix, target) == 0x28);

// Raw branch destinations from the 39-word ARM jump table at 0x00271570.
// Repeated 0x00271790 entries share the common in-function return path.
[[maybe_unused]] static constexpr u32
kFlowScriptOpcodeEvaluatorStateEntry[0x27] = {
    0x00271790, 0x0027160c, 0x0027161c, 0x002716c0, 0x002716d0, 0x002717c8,
    0x002719e8, 0x00271d58, 0x00271790, 0x00271d68, 0x00271790, 0x00271d78,
    0x00271790, 0x00271d88, 0x00271790, 0x00271d98, 0x00271790, 0x00271da8,
    0x00271790, 0x00271df4, 0x00271790, 0x00271e04, 0x00271790, 0x00271e14,
    0x00271ff8, 0x00272214, 0x002722bc, 0x00271790, 0x0027245c, 0x002726c4,
    0x002726e0, 0x00272754, 0x00272a4c, 0x00272bdc, 0x00272c48, 0x00272ed4,
    0x00272fe4, 0x002732a0, 0x002734a8,
};

// Semantic draft only. It records the verified dispatch, the common-return
// states, and one concrete interpolation operation. The remaining cases call
// engine, event, and UI helpers and mutate additional fields; those handlers
// are intentionally not guessed here.
[[maybe_unused]] static void FlowScript_OpcodeEvaluator_Draft(
    FlowScriptVmWork* ignored_vm, u32 ignored_opcode) {
    (void)ignored_vm;
    (void)ignored_opcode;

    auto* const view = reinterpret_cast<FlowScriptOpcodeEvaluatorViewPrefix*>(
        smt4::engine::g_MapSceneView);
    const u32 state = view->state;
    if (state >= 0x27) {
        return;                            // cmp/ldrlo at 0x00271564..0x0027156c
    }
    if (kFlowScriptOpcodeEvaluatorStateEntry[state] == 0x00271790) {
        return;                            // shared epilogue for these states
    }

    switch (state) {
        case 4:
            // 0x002716f0..0x00271728: current approaches target by 1/3,
            // 1/6, 1/3 on the three axes (ARM VMLA updates).
            view->current[0] += (view->target[0] - view->current[0]) / 3.0f;
            view->current[1] += (view->target[1] - view->current[1]) / 6.0f;
            view->current[2] += (view->target[2] - view->current[2]) / 3.0f;
            // Phase/counter thresholds and subsequent callbacks at
            // 0x0027172c..0x002717bc are observed but not modeled here.
            break;
        default:
            // The table proves a handler entry address for this state, but its
            // engine-side behavior has not yet been reconstructed.
            break;
    }
}

// DECOMP_FUNC(0x0027154c, 8316)
// Exact ARMv6K body, including the 0x27-state jump table and every interleaved
// literal pool through 0x002735c4. The verified extent ends at 0x002735c8.
extern "C" u32 __h18_lift_0027154c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_OpcodeEvaluator");
extern "C" u32 __h18_lift_0027154c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[528];
    _cfg_zero_sp(sp_buf, 528u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 528));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r0 = 0x447e88u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x190u);
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x27u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00271790; case 1u: goto L_0027160c; case 2u: goto L_0027161c; case 3u: goto L_002716c0; case 4u: goto L_002716d0; case 5u: goto L_002717c8; case 6u: goto L_002719e8; case 7u: goto L_00271d58; case 8u: goto L_00271790; case 9u: goto L_00271d68; case 10u: goto L_00271790; case 11u: goto L_00271d78; case 12u: goto L_00271790; case 13u: goto L_00271d88; case 14u: goto L_00271790; case 15u: goto L_00271d98; case 16u: goto L_00271790; case 17u: goto L_00271da8; case 18u: goto L_00271790; case 19u: goto L_00271df4; case 20u: goto L_00271790; case 21u: goto L_00271e04; case 22u: goto L_00271790; case 23u: goto L_00271e14; case 24u: goto L_00271ff8; case 25u: goto L_00272214; case 26u: goto L_002722bc; case 27u: goto L_00271790; case 28u: goto L_0027245c; case 29u: goto L_002726c4; case 30u: goto L_002726e0; case 31u: goto L_00272754; case 32u: goto L_00272a4c; case 33u: goto L_00272bdc; case 34u: goto L_00272c48; case 35u: goto L_00272ed4; case 36u: goto L_00272fe4; case 37u: goto L_002732a0; case 38u: goto L_002734a8; default: break; } }
    goto L_00271790;
L_0027160c:;
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_001fa840(r0, r1, r2, r3);
L_0027161c:;
    /* nop/hint */
    r0 = __h18_call_00280bf8(r0, r1, r2, r3);
    r4 = 0x447e88u;
    s[1] = 0x3eaaaaabu;
    s[3] = 0x3e2aaaabu;
    r0 = _cfg_rd32(r4);
    s[2] = _cfg_rd32((r0 + 0x28u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x1cu), s[0]);
    s[2] = _cfg_rd32((r0 + 0x2cu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    s[2] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_rd32((r0 + 0x24u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x24u), s[0]);
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027169c; }
    r2 = 0x0u;
    s[0] = 0x40a00000u;
    _cfg_wr8((r0 + 0x6cu), r2);
    r3 = (r0) + (0x4u);
    _cfg_wr32((r0 + 0x54u), r2);
    r1 = 0x1u;
    _cfg_wr32((r0 + 0x58u), s[0]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_0027169c:;
    r0 = (r0) + (0x28u);
    r0 = __h18_call_0028075c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    s[1] = _cfg_rd32((r0 + 0x24u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002805d4(r0, r1, r2, r3);
L_002716c0:;
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002c8c90(r0, r1, r2, r3);
L_002716d0:;
    /* nop/hint */
    r0 = __h18_call_00280bf8(r0, r1, r2, r3);
    r0 = 0x447e88u;
    r1 = 0x0u;
    s[1] = 0x3eaaaaabu;
    s[3] = 0x3e2aaaabu;
    r0 = _cfg_rd32(r0);
    _cfg_wr8((r0 + 0x6cu), r1);
    s[2] = _cfg_rd32((r0 + 0x28u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x1cu), s[0]);
    s[2] = _cfg_rd32((r0 + 0x2cu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    s[2] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_rd32((r0 + 0x24u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x24u), s[0]);
    r2 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00271774; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027179c; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00271790; }
    r2 = _cfg_rd32((r0 + 0x8u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r2);
    if (Z || (N != V)) { goto L_00271790; }
    _cfg_wr32((r0 + 0x54u), r1);
    s[0] = 0x40a00000u;
    r2 = 0x3u;
    _cfg_wr32((r0 + 0x58u), s[0]);
    _cfg_wr32((r0 + 0x4u), r2);
    goto L_00273290;
L_00271774:;
    r3 = 0xcu;
    s[0] = 0x40400000u;
    _cfg_wr32((r0 + 0x54u), r3);
    r2 = 0x1u;
    _cfg_wr32((r0 + 0x58u), s[0]);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
L_00271790:;
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0027179c:;
    r2 = _cfg_rd32((r0 + 0x8u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x23u, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r2);
    if (Z || (N != V)) { goto L_00271790; }
    r2 = 0x2u;
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002717c8:;
    /* nop/hint */
    r0 = __h18_call_00280bf8(r0, r1, r2, r3);
    r6 = 0x447e88u;
    r5 = 0x49fa1cu;
    r4 = 0x0u;
    r0 = _cfg_rd32(r6);
    _cfg_wr8((r0 + 0x6cu), r4);
    r1 = _cfg_rd8((r5 + 0x44u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027182c; }
    r1 = (r0) + (0x28u);
    s[2] = _cfg_rd32((r0 + 0x1cu));
    s[3] = 0x3daaaaabu;
    { u32 _b = r1;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    r1 = (r0) + (0x20u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[2]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[0]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[4]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[5]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[6]) * _cfg_f32(s[3])));
    _cfg_wr32((r0 + 0x1cu), s[2]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    goto L_0027186c;
L_0027182c:;
    r1 = (r0) + (0x28u);
    s[1] = _cfg_rd32((r0 + 0x1cu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[2] = _cfg_rd32((r0 + 0x24u));
    s[3] = 0x3eaaaaabu;
    s[4] = 0x3e2aaaabu;
    { u32 _b = r1;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    s[7] = _cfg_rd32(_b + 8u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[1]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[0]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[5]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[6]) * _cfg_f32(s[4])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[7]) * _cfg_f32(s[3])));
    _cfg_wr32((r0 + 0x1cu), s[1]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x24u), s[2]);
L_0027186c:;
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002718b4; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027198c; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00271790; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r1);
    if (Z || (N != V)) { goto L_00271790; }
    r0 = (r0) + (0x4u);
    r1 = 0x3u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002718b4:;
    r0 = 0x1u;
    r0 = __h18_call_0027ff10(r0, r1, r2, r3);
    r1 = 0x49f91cu;
    r0 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    if (Z) { goto L_00271930; }
    r0 = _cfg_rd32(r6);
    r2 = 0x8u;
    s[0] = 0x40000000u;
    _cfg_wr32((r0 + 0x54u), r2);
    _cfg_wr32((r0 + 0x58u), s[0]);
    r2 = _cfg_rd8((r5 + 0x44u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027195c; }
    r1 = (r1) + (0x84u);
    r0 = (r0) + (0x28u);
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287e4c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    _cfg_wr32((r0 + 0x50u), s[0]);
    goto L_0027195c;
L_00271930:;
    r0 = _cfg_rd32(r6);
    s[0] = 0x40a00000u;
    r1 = (r1) + (0x84u);
    _cfg_wr32((r0 + 0x54u), r4);
    _cfg_wr32((r0 + 0x58u), s[0]);
    r0 = (r0) + (0x1cu);
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287e4c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    _cfg_wr32((r0 + 0x50u), s[0]);
L_0027195c:;
    r0 = 0xeu;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = 0xdbu;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0027198c:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r2 = 0x49f91cu;
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x8u), r1);
    r2 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r2, 0x16u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V); }
    if (Z) { goto L_002719cc; }
    (void)_cfg_sub_f(r1, 0x23u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00271790; }
    r0 = (r0) + (0x4u);
    r1 = 0x2u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002719cc:;
    r1 = 0xeu;
    s[0] = 0x40a00000u;
    _cfg_wr32((r0 + 0x54u), r1);
    _cfg_wr32((r0 + 0x58u), s[0]);
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002719e8:;
    /* nop/hint */
    r0 = __h18_call_00280bf8(r0, r1, r2, r3);
    r4 = 0x447e88u;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00271a24; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00271a48; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_00271b8c; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { s[0] = 0x40a00000u; }
    if (Z) { _cfg_wr32((r0 + 0x58u), s[0]); }
    goto L_00271ce4;
L_00271a24:;
    r3 = 0xdu;
    s[0] = 0x40400000u;
    _cfg_wr32((r0 + 0x54u), r3);
    _cfg_wr32((r0 + 0x58u), s[0]);
    r0 = (r0) + (0x4u);
    r1 = 0x1u;
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_00271ce4;
L_00271a48:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r1);
    if (Z || (N != V)) { goto L_00271ce4; }
    r0 = (r0) + (0x28u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0027fd54(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r0 = _cfg_rd8s((r0 + 0x2eu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00271a90; case 1u: goto L_00271ab0; case 2u: goto L_00271ac4; case 3u: goto L_00271b64; case 4u: goto L_00271b78; default: break; } }
    goto L_00271ad8;
L_00271a90:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x100021bu;
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00271ad8;
L_00271ab0:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x100021du;
    goto L_00271ad4;
L_00271ac4:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x100021fu;
L_00271ad4:;
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
L_00271ad8:;
    r0 = (~(0x0u));
    r0 = __h18_call_0027ff10(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    s[20] = 0x3c8efa35u;
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[18] = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0) + (0x20u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    s[19] = 0x42480000u;
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[1] = 0x43160000u;
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    r1 = 0x1u;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[1]));
    r0 = 0x0u;
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[2] = s[17];
    s[1] = s[16];
    s[0] = s[18];
    r0 = (r0) + (0x1000000u);
    r0 = (r0) + (0x23cu);
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    goto L_00271ce4;
L_00271b64:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x1000221u;
    goto L_00271ad4;
L_00271b78:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x1000223u;
    goto L_00271ad4;
L_00271b8c:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r2 = (r1) + (0x1u);
    (void)_cfg_sub_f(r2, 0x12u, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r2);
    if (!Z && (N == V)) { goto L_00271be0; }
    s[0] = r2;
    r2 = (r0) + (0x150u);
    r1 = (r0) + (0x138u);
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x30u), s[0]);
    r0 = (r0) + (0x28u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    goto L_00271ce4;
L_00271be0:;
    r0 = (r0) + (0x28u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0027fd54(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r0 = _cfg_rd8s((r0 + 0x2eu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00271c14; case 1u: goto L_00271c34; case 2u: goto L_00271c48; case 3u: goto L_00271d30; case 4u: goto L_00271d44; default: break; } }
    goto L_00271c5c;
L_00271c14:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x100021cu;
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00271c5c;
L_00271c34:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x100021eu;
    goto L_00271c58;
L_00271c48:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x1000220u;
L_00271c58:;
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
L_00271c5c:;
    r0 = (~(0x0u));
    r0 = __h18_call_0027ff10(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    s[20] = 0x3c8efa35u;
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[18] = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0) + (0x20u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    s[19] = 0x42480000u;
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[1] = 0x42c80000u;
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    r1 = 0x1u;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[1]));
    r0 = 0x0u;
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r1 = 0x100023eu;
    s[2] = s[17];
    s[1] = s[16];
    s[0] = s[18];
    r0 = (r0) + (r1);
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
L_00271ce4:;
    r0 = _cfg_rd32(r4);
    s[1] = 0x3eaaaaabu;
    s[2] = 0x3e2aaaabu;
    s[3] = _cfg_rd32((r0 + 0x28u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x1cu), s[0]);
    s[3] = _cfg_rd32((r0 + 0x2cu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    s[2] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_rd32((r0 + 0x24u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x24u), s[0]);
    goto L_0027169c;
L_00271d30:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x1000222u;
    goto L_00271c58;
L_00271d44:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x1000224u;
    goto L_00271c58;
L_00271d58:;
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00280054(r0, r1, r2, r3);
L_00271d68:;
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002e8ba0(r0, r1, r2, r3);
L_00271d78:;
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002e8f9c(r0, r1, r2, r3);
L_00271d88:;
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002e9b20(r0, r1, r2, r3);
L_00271d98:;
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002ea100(r0, r1, r2, r3);
L_00271da8:;
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002ea4c0(r0, r1, r2, r3);
L_00271df4:;
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002d41a0(r0, r1, r2, r3);
L_00271e04:;
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002d47c8(r0, r1, r2, r3);
L_00271e14:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r5 = 0x447e88u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00271e38; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00271e58; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00272bb4; }
    goto L_00271fd4;
L_00271e38:;
    r2 = 0x7u;
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0x54u), r2);
    r0 = 0x1u;
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x58u), s[0]);
L_00271e50:;
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_00272bb4;
L_00271e58:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (!Z) { goto L_00271e78; }
    r4 = (r4) + (0x28u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0027fd54(r0, r1, r2, r3);
L_00271e78:;
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_00271f78; }
    r2 = 0x0u;
    r1 = 0x32u;
    r0 = 0x1eu;
    r0 = __h18_call_00287c44(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r0 = _cfg_rd8s((r0 + 0x2eu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00271ec0; case 1u: goto L_00271ee0; case 2u: goto L_00271ef4; case 3u: goto L_00271fac; case 4u: goto L_00271fc0; default: break; } }
    goto L_00271f08;
L_00271ec0:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x100021cu;
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00271f08;
L_00271ee0:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x100021eu;
    goto L_00271f04;
L_00271ef4:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x1000220u;
L_00271f04:;
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
L_00271f08:;
    r0 = (~(0x0u));
    r0 = __h18_call_0027ff10(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[20] = 0x3c8efa35u;
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[18] = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0) + (0x20u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[19] = 0x42480000u;
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[1] = 0x42c80000u;
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    r1 = 0x1u;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[1]));
    r0 = 0x0u;
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r1 = 0x100023eu;
    s[2] = s[17];
    s[1] = s[16];
    s[0] = s[18];
    r0 = (r0) + (r1);
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
L_00271f78:;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x23u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00272bb4; }
    r2 = _cfg_rd32((r0 + 0x4u));
    s[0] = 0x40a00000u;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x58u), s[0]);
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x54u), r1);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    goto L_00272bb4;
L_00271fac:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x1000222u;
    goto L_00271f04;
L_00271fc0:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x1000224u;
    goto L_00271f04;
L_00271fd4:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (!Z && (N == V)) { r0 = 0x1u; }
    if (!Z && (N == V)) { r0 = __h18_call_0027fd08(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00272bb4;
L_00271ff8:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r5 = 0x447e88u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027201c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00272050; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00272bb4; }
    goto L_002721e0;
L_0027201c:;
    r0 = 0x7u;
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0x54u), r0);
    _cfg_wr32((r4 + 0x58u), s[0]);
    r0 = 0x8u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    goto L_00272bb4;
L_00272050:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (!Z) { goto L_00272070; }
    r4 = (r4) + (0x28u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0027fd54(r0, r1, r2, r3);
L_00272070:;
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_00272170; }
    r2 = 0x0u;
    r1 = 0x32u;
    r0 = 0x1eu;
    r0 = __h18_call_00287c44(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r0 = _cfg_rd8s((r0 + 0x2eu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_002720b8; case 1u: goto L_002720d8; case 2u: goto L_002720ec; case 3u: goto L_002721b8; case 4u: goto L_002721cc; default: break; } }
    goto L_00272100;
L_002720b8:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x100021cu;
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00272100;
L_002720d8:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x100021eu;
    goto L_002720fc;
L_002720ec:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x1000220u;
L_002720fc:;
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
L_00272100:;
    r0 = (~(0x0u));
    r0 = __h18_call_0027ff10(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[20] = 0x3c8efa35u;
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[18] = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0) + (0x20u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[19] = 0x42480000u;
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[1] = 0x42c80000u;
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    r1 = 0x1u;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[1]));
    r0 = 0x0u;
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r1 = 0x100023eu;
    s[2] = s[17];
    s[1] = s[16];
    s[0] = s[18];
    r0 = (r0) + (r1);
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
L_00272170:;
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x23u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00272bb4; }
    r0 = 0x9u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    s[0] = 0x40a00000u;
    _cfg_wr32((r0 + 0x54u), r1);
    _cfg_wr32((r0 + 0x58u), s[0]);
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    goto L_00272bb4;
L_002721b8:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x1000222u;
    goto L_002720fc;
L_002721cc:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x1000224u;
    goto L_002720fc;
L_002721e0:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (Z || (N != V)) { goto L_00272bb4; }
    r0 = 0x0u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00272bb4;
L_00272214:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r5 = 0x447e88u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00272238; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0027226c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00272bb4; }
    goto L_0027228c;
L_00272238:;
    r0 = 0x1bu;
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0x54u), r0);
    _cfg_wr32((r4 + 0x58u), s[0]);
    r0 = 0x0u;
    r0 = __h18_call_0027ff10(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    goto L_00272bb4;
L_0027226c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (!Z && (N == V)) { r0 = 0x2u; }
    if (!Z && (N == V)) { r1 = 0x0u; }
    if (Z || (N != V)) { goto L_00272bb4; }
    goto L_00271e50;
L_0027228c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (Z || (N != V)) { goto L_00272bb4; }
L_002722a0:;
    r0 = 0x1u;
    s[0] = 0x40a00000u;
    _cfg_wr32((r4 + 0x58u), s[0]);
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00272bb4;
L_002722bc:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r5 = 0x447e88u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002722e0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00272420; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00272bb4; }
    goto L_00272444;
L_002722e0:;
    r2 = 0x1bu;
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0x54u), r2);
    r0 = 0x1u;
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x58u), s[0]);
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x49f91cu;
    r0 = _cfg_rd8s((r0 + 0x2eu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00272324; case 1u: goto L_00272340; case 2u: goto L_0027235c; case 3u: goto L_00272378; case 4u: goto L_00272394; default: break; } }
    goto L_002723a4;
L_00272324:;
    r4 = (r4) + (0x1cu);
    r0 = 0x100021cu;
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002723a4;
L_00272340:;
    r4 = (r4) + (0x1cu);
    r0 = 0x100021eu;
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002723a4;
L_0027235c:;
    r4 = (r4) + (0x1cu);
    r0 = 0x1000220u;
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002723a4;
L_00272378:;
    r4 = (r4) + (0x1cu);
    r0 = 0x1000222u;
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002723a4;
L_00272394:;
    r4 = (r4) + (0x1cu);
    r0 = 0x1000224u;
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
L_002723a4:;
    r0 = (~(0x0u));
    r0 = __h18_call_0027ff10(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[20] = 0x3c8efa35u;
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[18] = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0) + (0x20u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[19] = 0x42480000u;
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[1] = 0x42c80000u;
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    r1 = 0x1u;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[1]));
    r0 = 0x0u;
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r1 = 0x100023eu;
    s[2] = s[17];
    s[1] = s[16];
    s[0] = s[18];
    r0 = (r0) + (r1);
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00272bb4;
L_00272420:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (Z || (N != V)) { goto L_00272bb4; }
    r0 = 0x2u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_00272bb4;
L_00272444:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (Z || (N != V)) { goto L_00272bb4; }
    goto L_002722a0;
L_0027245c:;
    r4 = (r4) + (0x28u);
    r5 = 0x447e88u;
    { u32 _b = r4;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00280bf8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0xbu, N, Z, C, V);
    if (Z) { goto L_00272540; }
    if (!Z && (N == V)) { goto L_0027249c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002724a8; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00272540; }
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (!Z) { goto L_002725c0; }
    goto L_002724e0;
L_0027249c:;
    (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V);
    if (!Z) { goto L_002725c0; }
    goto L_0027254c;
L_002724a8:;
    r1 = 0x13u;
    s[0] = 0x40a00000u;
    _cfg_wr32((r0 + 0x54u), r1);
    _cfg_wr32((r0 + 0x58u), s[0]);
    r0 = 0x0u;
    r0 = __h18_call_0027ff10(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x6cu), r1);
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x4u), r2);
L_002724d8:;
    _cfg_wr32((r0 + 0x8u), r1);
    goto L_002725c0;
L_002724e0:;
    r1 = 0x4474f4u;
    r2 = 0x13u;
    s[0] = 0x40a00000u;
    _cfg_wr32((r0 + 0x54u), r2);
    _cfg_wr32((r0 + 0x58u), s[0]);
    r1 = _cfg_rd32(r1);
    s[1] = 0x0u;
    r4 = (r0) + (0x1cu);
    s[0] = 0x42a00000u;
    _cfg_wr32((r1 + 0x20cu), s[1]);
    _cfg_wr32((r1 + 0x210u), s[1]);
    r1 = (r0) + (0x28u);
    _cfg_wr32((r0 + 0x68u), s[1]);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = _cfg_rd32((r0 + 0x54u));
    r0 = _cfg_rd32((r0 + 0x194u));
    r0 = __h18_call_0020fe84(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x4u), r2);
    goto L_002724d8;
L_00272540:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    goto L_002724d8;
L_0027254c:;
    r1 = _cfg_rd32((r0 + 0x8u));
    r2 = 0x0u;
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x8u), r1);
    r1 = (sp) + (0x24u);
    r0 = (sp) + (0x20u);
    r0 = __h18_call_0027fbc8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0xbf000000u, N, Z, C, V);
    if (C && !Z) { goto L_002725ac; }
    (void)_cfg_sub_f(r0, 0x3f000000u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002725ac; }
    r0 = _cfg_rd32((sp + 0x24u));
    (void)_cfg_sub_f(r0, 0xbf000000u, N, Z, C, V);
    if (C && !Z) { goto L_002725ac; }
    (void)_cfg_sub_f(r0, 0x3f000000u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002725ac; }
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x194u));
    r0 = __h18_call_0027fbbc(r0, r1, r2, r3);
    r1 = 0x42d20000u;
    r0 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_002725c0; }
L_002725ac:;
    r0 = _cfg_rd32(r5);
    r1 = 0x64u;
    r2 = 0x0u;
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_002725c0:;
    r0 = (sp) + (0x4u);
    r1 = _cfg_rd32(r5);
    r1 = (r1) + (0x28u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0027fab8(r0, r1, r2, r3);
    r2 = (sp) + (0x4u);
    r4 = _cfg_rd32((sp + 0xcu));
    { u32 _b = r2;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = _cfg_rd32(r5);
    r1 = 0x49f91cu;
    r6 = (r2) + (0x28u);
    _cfg_wr32((r2 + 0x30u), r4);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r2) + (0x34u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    r1 = _cfg_rd8((r1 + 0x3ccu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027263c; }
    r1 = 0x49f91cu;
    r1 = _cfg_rd8((r1 + 0x21u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027263c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027263c; }
    s[0] = r12;
    s[1] = 0x40000000u;
    r1 = (r2) + (0x34u);
    r0 = (r2) + (0x28u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r2 + 0x2cu), s[0]);
    r0 = __h18_call_0027f6fc(r0, r1, r2, r3);
L_0027263c:;
    r0 = _cfg_rd32(r5);
    s[0] = 0x3eaaaaabu;
    r1 = (r0) + (0x1cu);
    s[2] = _cfg_rd32((r0 + 0x28u));
    s[1] = _cfg_rd32((r0 + 0x1cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x1cu), s[1]);
    s[2] = _cfg_rd32((r0 + 0x2cu));
    s[1] = _cfg_rd32((r0 + 0x20u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x20u), s[1]);
    s[2] = _cfg_rd32((r0 + 0x30u));
    s[1] = _cfg_rd32((r0 + 0x24u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x24u), s[1]);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = (r0) + (0x40u);
    r0 = (r0) + (0x34u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002726c4:;
    r0 = 0x0u;
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0x54u), r0);
    _cfg_wr32((r4 + 0x58u), s[0]);
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002726e0:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00272724; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00271790; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x96u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (!Z) { goto L_00271790; }
    r0 = 0x0u;
    s[0] = 0x40a00000u;
    _cfg_wr32((r4 + 0x54u), r0);
    _cfg_wr32((r4 + 0x58u), s[0]);
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00272724:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3cu, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (Z || (N != V)) { goto L_00271790; }
    r2 = 0x11u;
    s[0] = 0x40a00000u;
    _cfg_wr32((r4 + 0x54u), r2);
    r0 = 0x1u;
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x58u), s[0]);
    goto L_00272e3c;
L_00272754:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r5 = 0x447e88u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00272780; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00272818; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00272870; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00272a24; }
    goto L_00272a00;
L_00272780:;
    /* nop/hint */
    r0 = __h18_call_001fc1a4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x9u;
    s[0] = 0x0u;
    s[20] = 0x3c8efa35u;
    _cfg_wr32((r0 + 0x54u), r1);
    _cfg_wr32((r0 + 0x58u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x4cu));
    r1 = (r0) + (0x20u);
    _cfg_wr32((r0 + 0x50u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[18] = _cfg_rd32((r0 + 0x1cu));
    r4 = 0x0u;
    { u32 _b = r1;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    r1 = (r0) + (0x2cu);
    _cfg_wr32((r0 + 0x28u), s[18]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    _cfg_wr8((r0 + 0x6cu), r4);
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[19] = 0x42480000u;
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[2] = s[17];
    s[1] = 0x43160000u;
    r0 = 0x100023au;
    s[1] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    s[0] = s[18];
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    goto L_00272a24;
L_00272818:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_0027ff10(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x14u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00272a24; }
    r2 = 0xau;
    s[0] = 0x40400000u;
    _cfg_wr32((r0 + 0x54u), r2);
    _cfg_wr32((r0 + 0x58u), s[0]);
    r2 = _cfg_rd32((r0 + 0x4u));
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r1);
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r5 + 0x4u), r1);
    goto L_00272a24;
L_00272870:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = 0x0u;
    r1 = (sp) + (0xcu);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = (sp) + (0x14u);
    r0 = __h18_call_0027fbc8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    s[0] = r0;
    (void)_cfg_sub_f(r0, 0xbf000000u, N, Z, C, V);
    if (C && !Z) { goto L_002728bc; }
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f000000u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002728bc; }
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0xbf000000u, N, Z, C, V);
    if (C && !Z) { goto L_002728bc; }
    (void)_cfg_sub_f(r0, 0x3f000000u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002728fc; }
L_002728bc:;
    s[1] = _cfg_rd32((sp + 0xcu));
    r0 = __h18_call_002820a4(r0, r1, r2, r3);
    s[1] = 0x42654ca3u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_0027f684(r0, r1, r2, r3);
    s[1] = 0x3e000000u;
    r1 = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_002728fc; }
    r1 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r1 + 0xcu));
    r0 = (r0) + (0x2u);
    _cfg_wr32((r1 + 0xcu), r0);
L_002728fc:;
    r0 = 0x1u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0027294c; }
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0027294c; }
    r0 = 0x9u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0027294c; }
    r0 = 0xau;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0027295c; }
L_0027294c:;
    r1 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r1 + 0xcu));
    r0 = (r0) + (0x3u);
    _cfg_wr32((r1 + 0xcu), r0);
L_0027295c:;
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x4bu, N, Z, C, V);
    if (Z) { goto L_0027298c; }
    if (!Z && (N == V)) { goto L_00272980; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x28u, N, Z, C, V); }
    if (!Z) { goto L_00272994; }
    goto L_0027298c;
L_00272980:;
    (void)_cfg_sub_f(r0, 0x6eu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x91u, N, Z, C, V); }
    if (!Z) { goto L_00272994; }
L_0027298c:;
    r0 = 0x0u;
    r0 = __h18_call_0027ff10(r0, r1, r2, r3);
L_00272994:;
    r1 = _cfg_rd32(r5);
    { u32 _a = (r1 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, 0x78u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00272a24; }
    r0 = __h18_call_0020e5bc(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0027ff10(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r2 = 0xbu;
    s[0] = 0x40400000u;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x54u), r2);
    _cfg_wr32((r0 + 0x58u), s[0]);
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    goto L_00272a24;
L_00272a00:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (Z || (N != V)) { goto L_00272a24; }
    r0 = 0x1u;
    s[0] = 0x40a00000u;
    _cfg_wr32((r4 + 0x58u), s[0]);
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
L_00272a24:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_0028075c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[1] = _cfg_rd32((r0 + 0x24u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    r0 = __h18_call_002805d4(r0, r1, r2, r3);
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00272a4c:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r5 = 0x447e88u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00272a68; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00272bb4; }
    goto L_00272ba0;
L_00272a68:;
    r0 = 0x3u;
    s[0] = 0x40000000u;
    _cfg_wr32((r4 + 0x54u), r0);
    _cfg_wr32((r4 + 0x58u), s[0]);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r3 = (r4) + (0x28u);
    r6 = 0x0u;
    _cfg_wr32((r4 + 0x50u), r0);
    r0 = (r4) + (0x1cu);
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
    r2 = r6;
    r1 = 0x14u;
    r0 = 0xau;
    _cfg_wr8((r4 + 0x6cu), r6);
    r0 = __h18_call_00287c44(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0027ff10(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x1000186u;
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[20] = 0x3c8efa35u;
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[18] = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0) + (0x20u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[19] = 0x42480000u;
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[1] = 0x43160000u;
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    r1 = 0x1u;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[1]));
    r0 = 0x0u;
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[2] = s[17];
    s[1] = s[16];
    s[0] = s[18];
    r0 = (r0) + (0x1000000u);
    r0 = (r0) + (0x238u);
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { goto L_00272b78; }
    r1 = 0x3u;
    r0 = 0x2u;
    r0 = __h18_call_0027f40c(r0, r1, r2, r3);
    r2 = 0xfu;
    r1 = 0x5u;
    r0 = 0x2u;
    r0 = __h18_call_0027f228(r0, r1, r2, r3);
L_00272b64:;
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_00272bb4;
L_00272b78:;
    r1 = 0x5u;
    r0 = 0x2u;
    r0 = __h18_call_0027f40c(r0, r1, r2, r3);
    r2 = 0x5u;
    r1 = r2;
    r0 = 0x2u;
    r0 = __h18_call_0027f228(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00272b64;
L_00272ba0:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (!Z && (N == V)) { goto L_002722a0; }
L_00272bb4:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_0028075c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[1] = _cfg_rd32((r0 + 0x24u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002805d4(r0, r1, r2, r3);
L_00272bdc:;
    /* nop/hint */
    r0 = __h18_call_00280bf8(r0, r1, r2, r3);
    r4 = 0x447e88u;
    r1 = 0x0u;
    s[0] = 0x0u;
    s[1] = 0x3eaaaaabu;
    r0 = _cfg_rd32(r4);
    s[2] = 0x3e2aaaabu;
    _cfg_wr8((r0 + 0x6cu), r1);
    _cfg_wr32((r0 + 0x54u), r1);
    _cfg_wr32((r0 + 0x58u), s[0]);
    s[3] = _cfg_rd32((r0 + 0x28u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x1cu), s[0]);
    s[3] = _cfg_rd32((r0 + 0x2cu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    s[2] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_rd32((r0 + 0x24u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x24u), s[0]);
    goto L_0027169c;
L_00272c48:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r5 = 0x447e88u;
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00272c78; case 1u: goto L_00272ce4; case 2u: goto L_00272d7c; case 3u: goto L_00272df4; case 4u: goto L_00272e34; case 5u: goto L_00272e4c; case 6u: goto L_00272ea4; default: break; } }
    goto L_00271790;
L_00272c78:;
    r0 = 0x21u;
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0x54u), r0);
    _cfg_wr32((r4 + 0x58u), s[0]);
    r0 = 0x5u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[3] = _cfg_rd32((r0 + 0x4cu));
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_001a8f00(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r6 = (r0) + (0x28u);
    r2 = _cfg_rd32((r0 + 0x4cu));
    _cfg_wr32((r0 + 0x50u), r2);
    r2 = (r0) + (0x1cu);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    _cfg_wr8((r0 + 0x6cu), r1);
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00272ce4:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x1000179u; }
    if (Z) { r0 = __h18_call_002bf9e8(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x2du, N, Z, C, V);
    if (!Z) { goto L_00272d20; }
    r0 = 0x10001fdu;
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x2du, N, Z, C, V);
    if (Z) { r0 = 0x1000202u; }
    if (Z) { r0 = __h18_call_002bf9e8(r0, r1, r2, r3); }
L_00272d20:;
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x9cu, N, Z, C, V);
    if (Z) { r0 = 0x1000201u; }
    if (Z) { r0 = __h18_call_002bf9e8(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0xf0u, N, Z, C, V);
    if (Z) { r0 = 0x10001feu; }
    if (Z) { r0 = __h18_call_002bf9e8(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0xf0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r1);
    if (Z || (N != V)) { goto L_00271790; }
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r2 = 0x0u;
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00272d7c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (Z || (N != V)) { goto L_00271790; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00272df4:;
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00271790; }
    r0 = 0x0u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r4 = 0x0u;
    s[0] = 0x40a00000u;
    _cfg_wr32((r0 + 0x54u), r4);
    _cfg_wr32((r0 + 0x58u), s[0]);
    r0 = __h18_call_0020d530(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00272e88;
L_00272e34:;
    r0 = 0x5u;
    r1 = 0x0u;
L_00272e3c:;
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00272e4c:;
    /* nop/hint */
    r0 = __h18_call_001fa68c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x49fb1cu;
    r4 = 0x0u;
    s[0] = 0x0u;
    _cfg_wr32((r0 + 0x54u), r4);
    _cfg_wr32((r0 + 0x58u), s[0]);
    r0 = _cfg_rd8((r1 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00272e88; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_00272e88:;
    r0 = _cfg_rd32(r5);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00272ea4:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (Z || (N != V)) { goto L_00271790; }
    r0 = 0x1u;
    s[0] = 0x40a00000u;
    _cfg_wr32((r4 + 0x58u), s[0]);
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0027fd08(r0, r1, r2, r3);
L_00272ed4:;
    r1 = 0x40482cu;
    r2 = 0x188u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r6 = 0x447e88u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00272f3c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00272f9c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00271790; }
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x62u, N, Z, C, V);
    if (C) { goto L_00272f28; }
    r1 = (sp) + (0x8u);
    r1 = (r1) + ((r0 << 2u));
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[1] = _cfg_rd32(r1);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x20u), s[0]);
L_00272f28:;
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x8u), r0);
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00272f3c:;
    r0 = 0x49f91cu;
    r5 = 0x0u;
    s[0] = 0x40000000u;
    _cfg_wr32((r4 + 0x54u), r5);
    _cfg_wr32((r4 + 0x58u), s[0]);
    r1 = _cfg_rd32((r0 + 0xa0u));
    r0 = (r0) + (0x84u);
    _cfg_wr32((r4 + 0x4cu), r1);
    _cfg_wr32((r4 + 0x50u), r1);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x1cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r0 = (r4) + (0x28u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r0 = 0x6u;
    _cfg_wr8((r4 + 0x6cu), r5);
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00272f9c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (Z || (N != V)) { goto L_00271790; }
    r0 = __h18_call_0021de1c(r0, r1, r2, r3);
    r0 = 0x10000c0u;
    /* nop/hint */
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00272fe4:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r5 = 0x447e88u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027301c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00273078; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00273178; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00271790; }
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_00273240; }
    goto L_002731e0;
L_0027301c:;
    r2 = 0x49f9a0u;
    r6 = 0x0u;
    s[0] = 0x40400000u;
    _cfg_wr32((r4 + 0x54u), r6);
    _cfg_wr32((r4 + 0x58u), s[0]);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x28u);
    r4 = (r4) + (0x1cu);
    s[3] = r0;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    s[5] = r2;
    s[4] = r1;
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287e4c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    _cfg_wr32((r0 + 0x50u), s[0]);
    _cfg_wr8((r0 + 0x6cu), r6);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00273078:;
    /* nop/hint */
    r0 = __h18_call_00280bf8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[1] = 0x3dcccccdu;
    s[2] = _cfg_rd32((r0 + 0x28u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x1cu), s[0]);
    s[2] = _cfg_rd32((r0 + 0x2cu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    s[2] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_rd32((r0 + 0x24u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x24u), s[0]);
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r1);
    if (!Z) { goto L_002730f8; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002730f0; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { goto L_00271790; }
L_002730f0:;
    r0 = 0x7u;
    r0 = __h18_call_0027fe84(r0, r1, r2, r3);
L_002730f8:;
    r0 = 0x49f91cu;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    r0 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r0 + 0x8u));
    if (Z) { goto L_0027316c; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00271790; }
L_00273118:;
    r0 = 0x10000c1u;
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0027316c:;
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (Z || (N != V)) { goto L_00271790; }
    goto L_00273118;
L_00273178:;
    s[3] = _cfg_rd32((r4 + 0x28u));
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[4] = _cfg_rd32((r4 + 0x30u));
    s[1] = _cfg_rd32((r4 + 0x24u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[2] = 0x3dcccccdu;
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x8u), r0);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[2])));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    _cfg_wr32((r4 + 0x24u), s[1]);
    if (Z || (N != V)) { goto L_00271790; }
    r2 = 0x6u;
    s[0] = 0x40400000u;
    _cfg_wr32((r4 + 0x54u), r2);
    r0 = 0x3u;
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x58u), s[0]);
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002731e0:;
    r0 = 0x0u;
    r0 = __h18_call_0027ff10(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[20] = 0x3c8efa35u;
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[18] = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0) + (0x20u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[19] = 0x41200000u;
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[1] = s[0];
    s[2] = s[17];
    s[0] = 0x43160000u;
    r0 = 0x100023bu;
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[19])));
    s[1] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[0]));
    s[0] = s[18];
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
L_00273240:;
    r0 = _cfg_rd32(r5);
    s[1] = 0x3dcccccdu;
    s[0] = _cfg_rd32((r0 + 0x1cu));
    s[2] = _cfg_rd32((r0 + 0x28u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x1cu), s[0]);
    s[2] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_rd32((r0 + 0x24u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    s[2] = 0x40400000u;
    _cfg_wr32((r0 + 0x24u), s[0]);
    r1 = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_rd32((r0 + 0x20u));
    s[0] = r1;
    r1 = (r1) + (0x1u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x20u), s[1]);
L_00273290:;
    _cfg_wr32((r0 + 0x8u), r1);
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002732a0:;
    r6 = 0x49f91cu;
    s[18] = _cfg_rd32((r4 + 0x28u));
    s[17] = _cfg_rd32((r4 + 0x2cu));
    s[16] = _cfg_rd32((r4 + 0x30u));
    s[2] = _cfg_rd32((r6 + 0x90u));
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x50u), s[2]);
    _cfg_wr8((r4 + 0x6cu), r0);
    r0 = _cfg_rd8((r6 + 0x21u));
    r5 = 0x447e88u;
    s[1] = 0x40800000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00273318; }
    r0 = (r6) + (0x0u);
    r0 = _cfg_rd8((r0 + 0x3ccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00273318; }
    s[0] = _cfg_rd32((r4 + 0x68u));
    r1 = 0xbdcccccdu;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_00273308; }
    r0 = s[0];
    r1 = (r1) + (0x80000000u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_00273318; }
L_00273308:;
    s[4] = 0x40000000u;
    s[3] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x2cu), s[0]);
L_00273318:;
    s[0] = _cfg_rd32((r4 + 0x7cu));
    r0 = 0x12u;
    _cfg_wr32((r4 + 0x54u), r0);
    r1 = 0x40800000u;
    r0 = s[0];
    s[3] = 0x41200000u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((r4 + 0x58u), s[3]);
    if (Z || (N != V)) { _cfg_wr32((r4 + 0x7cu), s[1]); }
    if (Z || (N != V)) { goto L_00273350; }
    s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[3] = 0x3f000000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    _cfg_wr32((r4 + 0x7cu), s[0]);
L_00273350:;
    s[19] = 0x3c8efa35u;
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[19]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[1] = _cfg_rd32((r0 + 0x28u));
    s[2] = _cfg_rd32((r0 + 0x7cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x28u), s[1]);
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x49f91cu;
    s[1] = _cfg_rd32((r0 + 0x30u));
    s[2] = _cfg_rd32((r0 + 0x7cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x30u), s[1]);
    _cfg_wr32((r0 + 0x34u), s[18]);
    _cfg_wr32((r0 + 0x38u), s[17]);
    _cfg_wr32((r0 + 0x3cu), s[16]);
    r1 = _cfg_rd8((r1 + 0x3ccu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00273408; }
    r1 = _cfg_rd8((r6 + 0x21u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00273408; }
    r1 = (r0) + (0x34u);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_0027f6fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002733e0; }
    r0 = _cfg_rd32(r5);
    s[0] = 0x0u;
    _cfg_wr32((r0 + 0x68u), s[0]);
    goto L_00273408;
L_002733e0:;
    r0 = _cfg_rd32(r5);
    s[1] = 0x40000000u;
    r2 = 0x41a00000u;
    s[0] = _cfg_rd32((r0 + 0x68u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r1 = s[0];
    _cfg_wr32((r0 + 0x68u), s[0]);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = 0x41a00000u; }
    _cfg_wr32((r0 + 0x68u), s[0]);
L_00273408:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_0028075c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[0] = 0x0u;
    _cfg_wr32((r0 + 0x15cu), s[0]);
    s[1] = _cfg_rd32((r0 + 0x24u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    r0 = __h18_call_002805d4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[1] = 0x3eaaaaabu;
    s[2] = _cfg_rd32((r0 + 0x28u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x1cu), s[0]);
    s[2] = _cfg_rd32((r0 + 0x2cu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    s[2] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_rd32((r0 + 0x24u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x24u), s[0]);
    r0 = __h18_call_00280bf8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = (r0) + (0x1cu);
    r4 = (r0) + (0x40u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    _cfg_wr32((r0 + 0x34u), s[18]);
    _cfg_wr32((r0 + 0x38u), s[17]);
    _cfg_wr32((r0 + 0x3cu), s[16]);
    sp = (sp) + (0x190u);
    r0 = 0xfu;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0027fe84(r0, r1, r2, r3);
L_002734a8:;
    r0 = 0x49f91cu;
    r5 = 0x447e88u;
    r1 = _cfg_rd32((r0 + 0x90u));
    _cfg_wr32((r4 + 0x50u), r1);
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002734fc; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00273544; }
    goto L_0027351c;
L_002734fc:;
    r1 = 0x0u;
    s[0] = 0x40a00000u;
    _cfg_wr8((r4 + 0x6cu), r1);
    _cfg_wr32((r4 + 0x54u), r1);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x58u), s[0]);
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_00273544;
L_0027351c:;
    r1 = _cfg_rd32((r4 + 0x8u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r1);
    if (!Z) { goto L_00273544; }
    r0 = _cfg_rd32((r0 + 0xb4u));
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (N != V) { r0 = (r0) + (0x1000000u); }
    if (N != V) { r0 = (r0) + (0xafu); }
    if (N != V) { r0 = __h18_call_002bf9e8(r0, r1, r2, r3); }
L_00273544:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_0028075c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[0] = 0x0u;
    _cfg_wr32((r0 + 0x15cu), s[0]);
    s[1] = _cfg_rd32((r0 + 0x24u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    r0 = __h18_call_002805d4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[1] = 0x3eaaaaabu;
    s[2] = 0x3e2aaaabu;
    s[3] = _cfg_rd32((r0 + 0x28u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x1cu), s[0]);
    s[3] = _cfg_rd32((r0 + 0x2cu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    s[2] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_rd32((r0 + 0x24u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[1])));
    _cfg_wr32((r0 + 0x24u), s[0]);
    sp = (sp) + (0x190u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00280bf8(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

#if 0 // Placeholder behavior only; not a verified reconstruction.
void FlowScript_EventVmExecute_Draft(FlowScriptVmWork* vm, void* event_ctx) {
    (void)event_ctx;
    if (vm == nullptr) {
        return;
    }

    // Scenario Event Script Dispatcher:
    // Coordinates script execution for story scenes (e.g. "event/e899/e899.bf" and "event/e899/e899.mbm").
    vm->exec_state = 0;
}
#endif

// DECOMP_FUNC(0x001955bc, 5812)
extern "C" u32 __h18_lift_001955bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_EventVmExecute");
extern "C" u32 __h18_lift_001955bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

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
    r0 = 0x43dd50u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r4 + 0x5c4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r4) + (0x400u); }
    if (!Z) { r7 = (r7) + (0x1fcu); }
    if (Z) { r7 = (r4) + (0x660u); }
    r0 = (r4) + (0xc0u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x14cu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00196c48; case 1u: goto L_0019567c; case 2u: goto L_001958f8; case 3u: goto L_0019590c; case 4u: goto L_00195be8; case 5u: goto L_001959d8; case 6u: goto L_00195c40; case 7u: goto L_00195d14; case 8u: goto L_00195de4; case 9u: goto L_00196204; case 10u: goto L_00195eb4; case 11u: goto L_00195ed8; case 12u: goto L_00195f84; case 13u: goto L_00196c48; case 14u: goto L_001960a4; case 15u: goto L_00196104; case 16u: goto L_00196198; case 17u: goto L_00196270; case 18u: goto L_0019634c; case 19u: goto L_00196434; case 20u: goto L_00196480; case 21u: goto L_00196654; case 22u: goto L_001966b8; case 23u: goto L_00196818; case 24u: goto L_001968ac; case 25u: goto L_001969ec; case 26u: goto L_00196ad4; case 27u: goto L_00196aec; case 28u: goto L_00196b08; case 29u: goto L_00196b08; case 30u: goto L_00196a04; default: break; } }
    goto L_00196c48;
L_0019567c:;
    r1 = 0x0u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { r6 = (r4) + (0x900u); }
    if (Z) { goto L_00195800; }
    (void)_cfg_sub_f(r0, 0x1du, N, Z, C, V);
    if (Z) { goto L_001956d8; }
    (void)_cfg_sub_f(r0, 0x1cu, N, Z, C, V);
    if (!Z) { r0 = 0x1au; }
    if (Z) { goto L_00195780; }
L_001956bc:;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_001956c0:;
    r0 = 0x43dd50u;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = _cfg_rd32(r0);
L_001956cc:;
    r2 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r0 + 0x8u), r2);
    goto L_00195ba8;
L_001956d8:;
    r0 = 0x43dd50u;
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r5 + 0x5c4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r5 + 0x5d0u));
    if (Z) { goto L_0019571c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001956c0; }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xd5u; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xd4u; }
    if (!Z) { goto L_001956c0; }
    goto L_001956bc;
L_0019571c:;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00195744; }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xd5u; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xd4u; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
L_00195744:;
    r0 = _cfg_rd32((r5 + 0x5d0u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001956c0; }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xd6u; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xd7u; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001957d4; }
    goto L_001956c0;
L_00195780:;
    r0 = 0x43dd50u;
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r5 + 0x5d0u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xeau; }
    if (Z) { goto L_001956bc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001957dc; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001956c0; }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xd6u; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xd7u; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001956c0; }
L_001957d4:;
    r0 = 0xd8u;
    goto L_001956bc;
L_001957dc:;
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xebu; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xecu; }
    if (!Z) { goto L_001956c0; }
    goto L_001956bc;
L_00195800:;
    r0 = r7;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_00195844; }
    r1 = (r5) + (0x9eu);
    r0 = 0x29u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = (r4) + ((r5 << 1u));
    r1 = (r1) + (0x900u);
    r5 = (r5) + (0x1u);
    _cfg_wr16((r1 + 0xdcu), r0);
    r0 = _cfg_rd16((r6 + 0xf8u));
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr16((r6 + 0xf8u), r0);
    if (N != V) { goto L_00195800; }
L_00195844:;
    r1 = 0xbfu;
    r0 = 0x29u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0xf2u), r0);
    r1 = 0xc0u;
    r0 = 0x29u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r6 + 0xf4u), r0);
    r1 = 0xc1u;
    r0 = 0x29u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r6 + 0xf8u));
    _cfg_wr16((r6 + 0xf6u), r0);
    r0 = (r1) + (0x3u);
    _cfg_wr16((r6 + 0xf8u), r0);
    r0 = __h18_call_00290874(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002906a8(r0, r1, r2, r3);
    r0 = 0x215u;
    /* nop/hint */
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196094; }
    r0 = (0x1958b0u) + (0x310u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    r5 = (r4) + (0x400u);
    _cfg_wr32((r4 + 0x5b8u), r0);
    r5 = (r5) + (0x1b8u);
    r0 = (0x1958c4u) + (0x310u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x5bcu), r0);
    r1 = _cfg_rd32(r5);
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x5c0u), r0);
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r0 = 0x43dd50u;
    r1 = 0x1au;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_001958f8:;
    /* nop/hint */
    r0 = __h18_call_001afb08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00196c48;
L_0019590c:;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r8 = 0x43dd50u;
    r5 = _cfg_rd32(r8);
    r0 = _cfg_rd32((r5 + 0x5e0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00195948; }
    r1 = _cfg_rd8((r5 + 0x5f7u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x5e0u), r0);
L_00195948:;
    r6 = (r5) + (0x400u);
    r0 = _cfg_rd32((r5 + 0x5e4u));
    r6 = (r6) + (0x1e4u);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r7 = 0x0u;
    _cfg_wr32(r6, r7);
    r6 = (r5) + (0x400u);
    r0 = _cfg_rd32((r5 + 0x5d4u));
    r6 = (r6) + (0x1d4u);
    r0 = __h18_call_002a7b50(r0, r1, r2, r3);
    _cfg_wr32(r6, r7);
    r6 = (r5) + (0x400u);
    r0 = _cfg_rd32((r5 + 0x5d8u));
    r6 = (r6) + (0x1d8u);
    r0 = __h18_call_002a7b50(r0, r1, r2, r3);
    _cfg_wr32(r6, r7);
    r6 = (r5) + (0x400u);
    r0 = _cfg_rd32((r5 + 0x5dcu));
    r6 = (r6) + (0x1dcu);
    r0 = __h18_call_002a7b50(r0, r1, r2, r3);
    _cfg_wr32(r6, r7);
    r0 = _cfg_rd32(r8);
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x4u));
    { u32 _b = r0;
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    r0 = _b + 8u;
    }
    _cfg_wr32((r0 + 0x8u), r7);
    r0 = _cfg_rd8((r4 + 0x5f2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00196c48; }
    r0 = __h18_call_002a0f50(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00196c48;
L_001959d8:;
    r0 = (r4) + (0x1d8u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r0 = (r4) + (0x1d8u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { goto L_00195a38; }
    r1 = 0x1u;
    r0 = (r4) + (0x1d8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_00195a0c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x5ccu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    _cfg_wr32((r4 + 0x5c8u), r1);
    if (Z) { goto L_00195a50; }
    (void)_cfg_sub_f(r0, 0x1du, N, Z, C, V);
    if (Z) { goto L_00195a64; }
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x1cu, N, Z, C, V);
    if (Z) { goto L_00195b18; }
    goto L_00195b9c;
L_00195a38:;
    r1 = 0x0u;
    r0 = (r4) + (0x1d8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00195a0c;
L_00195a50:;
    /* nop/hint */
    r0 = __h18_call_00290874(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00195b9c;
L_00195a64:;
    r0 = 0x43dd50u;
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r5 + 0x5c4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r5 + 0x5d0u));
    if (Z) { goto L_00195aa8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00195b9c; }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xd5u; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xd4u; }
    if (!Z) { goto L_00195b9c; }
    goto L_00195b98;
L_00195aa8:;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00195ad0; }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xd5u; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xd4u; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
L_00195ad0:;
    r0 = _cfg_rd32((r5 + 0x5d0u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00195b9c; }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xd6u; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xd7u; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0xd8u; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00195b9c;
L_00195b18:;
    r0 = 0x43dd50u;
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r5 + 0x5d0u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xeau; }
    if (Z) { goto L_00195b98; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00195b44; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00195b68; }
    goto L_00195b9c;
L_00195b44:;
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xebu; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xecu; }
    if (!Z) { goto L_00195b9c; }
    goto L_00195b98;
L_00195b68:;
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xd6u; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xd7u; }
    if (Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x5c8u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0xd8u; }
    if (!Z) { goto L_00195b9c; }
L_00195b98:;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_00195b9c:;
    r0 = 0x43dd50u;
    r1 = 0x4u;
    r0 = _cfg_rd32(r0);
L_00195ba8:;
    r2 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0xcu), r2);
    goto L_00196c48;
L_00195be8:;
    r0 = (r4) + (0x1d8u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00195c24; }
    r1 = 0x1u;
    r0 = (r4) + (0x1d8u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
L_00195c14:;
    r0 = 0x43dd50u;
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_00195c24:;
    r1 = 0x0u;
    r0 = (r4) + (0x1d8u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00195c14; }
    goto L_00196c48;
L_00195c40:;
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00196c48; }
    r0 = (r4) + (0x660u);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x660u);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x700u);
    r5 = _cfg_rd16((r0 + 0x8au));
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00195f64; }
    r0 = 0x100025cu;
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x6u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (Z) { goto L_00195cb4; }
    (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V);
    if (Z) { goto L_00195cdc; }
    goto L_00196158;
L_00195cb4:;
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r1 = 0x7u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r0 = 0x43dd50u;
    r1 = 0xeu;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_00195cdc:;
    r0 = (r0) + (0x100u);
    r1 = 0x9u;
    r0 = _cfg_rd16((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x5b4u));
    if (!Z) { r1 = 0xeu; }
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r0 = 0x43dd50u;
    r1 = 0xfu;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_00195d14:;
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00196c48; }
    r0 = (r4) + (0x660u);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r0 = (r4) + (0x660u);
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00195f64; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x6u));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { goto L_00195da8; }
    r0 = __h18_call_0029066c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00195da8; }
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r1 = 0xau;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r0 = 0x43dd50u;
    r1 = 0x10u;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_00195da8:;
    /* nop/hint */
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    r5 = (r4) + (0x900u);
    _cfg_wr16((r5 + 0x80u), r0);
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    r1 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00290544(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x5f3u), r0);
    r0 = _cfg_rd16((r5 + 0x80u));
    r0 = __h18_call_002904ec(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x5f4u), r0);
    /* nop/hint */
    goto L_00196c48;
L_00195de4:;
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00196c48; }
    r0 = (r4) + (0x660u);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r0 = (r4) + (0x660u);
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00195f64; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x6u));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { goto L_00195e78; }
    r0 = __h18_call_0029066c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00195e78; }
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r1 = 0xau;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r0 = 0x43dd50u;
    r1 = 0x9u;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_00195e78:;
    /* nop/hint */
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    r5 = (r4) + (0x900u);
    _cfg_wr16((r5 + 0x80u), r0);
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    r1 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00290544(r0, r1, r2, r3);
    r6 = 0x1u;
    _cfg_wr8((r4 + 0x5f3u), r6);
    r0 = _cfg_rd16((r5 + 0x80u));
    r0 = __h18_call_002904ec(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x5f4u), r0);
    _cfg_wr8((r4 + 0x5f6u), r6);
    goto L_00196c48;
L_00195eb4:;
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00196c48; }
    r0 = __h18_call_00290874(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00196094;
L_00195ed8:;
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00196c48; }
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00195f64; }
    r0 = 0xe2u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002904d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x5b4u));
    if (Z) { goto L_00195f40; }
    r1 = 0x2u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r0 = 0x43dd50u;
    r1 = 0x8u;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_00195f40:;
    r1 = 0x0u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r0 = 0x43dd50u;
    r1 = 0x6u;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_00195f64:;
    /* nop/hint */
    r0 = __h18_call_002906a8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00290874(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00196094;
L_00195f84:;
    r0 = (r4) + (0x264u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x264u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00196c48; }
    r0 = 0x216u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00195ff4; }
    r0 = _cfg_rd32((r4 + 0x5c0u));
    r1 = 0x3u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r0 = 0x43dd50u;
    r1 = 0x1bu;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_00195ff4:;
    /* nop/hint */
    r0 = __h18_call_002906a8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00290874(r0, r1, r2, r3);
    r0 = (r4) + (0x660u);
    /* nop/hint */
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x660u);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x700u);
    r0 = _cfg_rd16((r0 + 0x8au));
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x6u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr8((r4 + 0x5c5u), r0); }
    if (Z) { goto L_00196178; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_00196064; }
    r1 = _cfg_rd8((r4 + 0x5f4u));
    r0 = (r4) + (0x500u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00196088; }
    goto L_00196178;
L_00196064:;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x5c6u), r0);
    r0 = 0x432fc8u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_003946f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00196178;
L_00196088:;
    r0 = _cfg_rd8((r0 + 0xf5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00196178; }
L_00196094:;
    r0 = 0x43dd50u;
    r1 = 0x2u;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_001960a4:;
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00196c48; }
    r0 = (r4) + (0x660u);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r0 = (r4) + (0x660u);
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196158; }
    r1 = _cfg_rd8((r4 + 0x5f4u));
    r0 = (r4) + (0x500u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00196178; }
    r0 = _cfg_rd8((r0 + 0xf5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00196178; }
    goto L_00195f64;
L_00196104:;
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00196c48; }
    r0 = (r4) + (0x660u);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r0 = (r4) + (0x660u);
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196158; }
    r1 = _cfg_rd8((r4 + 0x5f4u));
    r0 = (r4) + (0x500u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019616c; }
    goto L_00196178;
L_00196158:;
    /* nop/hint */
    r0 = __h18_call_00198f1c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00196c48;
L_0019616c:;
    r0 = _cfg_rd8((r0 + 0xf5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00195f64; }
L_00196178:;
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x43dd50u;
    r1 = 0x3u;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_00196198:;
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00196c48; }
    r0 = (r4) + (0x660u);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r0 = (r4) + (0x660u);
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00195f64; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    r1 = 0x980u;
    _cfg_wr16((r1 + r4), r0);
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    r1 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00290544(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x5f3u), r0);
    _cfg_wr8((r4 + 0x5f5u), r0);
    goto L_00196c48;
L_00196204:;
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00196c48; }
    r0 = (r4) + (0x660u);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r0 = (r4) + (0x660u);
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00195f64; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    r1 = 0x980u;
    _cfg_wr16((r1 + r4), r0);
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    r1 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00290544(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x5f3u), r0);
    _cfg_wr8((r4 + 0x5f5u), r0);
    goto L_00196784;
L_00196270:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00196c48; }
    r1 = 0x1u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = (r4) + (0x2f0u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x2f0u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r0 = _cfg_rd32((r4 + 0x5e8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    _cfg_wr32((r4 + 0x5e8u), r0);
    if (N != V) { goto L_00196c48; }
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x5e8u), r0);
    r0 = (r4) + (0x37cu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r5 = 0x0u;
    s[16] = 0x3dcccccdu;
    r7 = 0x78u;
    r8 = (~(0x0u));
    r9 = 0x1u;
L_001962f0:;
    r6 = (r4) + ((r5 << 2u));
    r0 = 0x1u;
    _cfg_wr32((r6 + 0x988u), r7);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r6 + 0x9a4u), r8); }
    r0 = 0x14u;
    if (!Z) { _cfg_wr32((r6 + 0x9a4u), r9); }
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x14u);
    s[0] = r0;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr32((r6 + 0x9c0u), r0);
    if (N != V) { goto L_001962f0; }
    r0 = 0x43dd50u;
    r1 = 0x12u;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_0019634c:;
    r1 = 0x56u;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    s[16] = 0x3dcccccdu;
    r7 = r0;
    r5 = 0x0u;
L_00196364:;
    r6 = (r4) + ((r5 << 2u));
    r1 = (r6) + (0x800u);
    r12 = _cfg_rd32((r6 + 0x9c0u));
    r0 = _cfg_rd32((r6 + 0x9a4u));
    r3 = _cfg_rd32((r6 + 0x988u));
    r1 = (r1) + (0x1a4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r3 = r3 + (r0 * r12);
    _cfg_wr32((r6 + 0x988u), r3);
    if (N == V) { goto L_0019639c; }
    r2 = _cfg_rd16s((r7 + 0xau));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001963e4; }
    goto L_001963b4;
L_0019639c:;
    r12 = _cfg_rd32((r7 + 0xcu));
    r2 = _cfg_rd16s((r7 + 0xau));
    r12 = _cfg_rd16s((r12 + 0x2u));
    r2 = (r2) + (r12);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (N != V) { goto L_001963e4; }
L_001963b4:;
    r0 = (0x0u) - (r0);
    _cfg_wr32((r6 + 0x988u), r2);
    _cfg_wr32(r1, r0);
    r0 = 0x14u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r0 = (r0) + (0x14u);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr32((r6 + 0x9c0u), r0);
L_001963e4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (N != V) { goto L_00196364; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x4u;
    r0 = (r4) + (0x2f0u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = 0x43dd50u;
    r1 = 0x13u;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_00196434:;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x2f0u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x34u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
L_00196460:;
    /* nop/hint */
    r0 = __h18_call_002a0f50(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00196700;
L_00196480:;
    r0 = _cfg_rd8((r4 + 0x5f0u));
    r6 = (r4) + (0x500u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019649c; }
    r1 = 0x0u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
L_0019649c:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x8u);
    r1 = 0x0u;
    r9 = r0;
    r5 = r0;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V); }
    if (Z || (N != V)) { goto L_00196574; }
    (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V);
    if (N == V) { goto L_001964f0; }
    r1 = (r4) + (0x400u);
    s[1] = 0x3d8e8a72u;
    s[0] = _cfg_rd32((r1 + 0x1ecu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x1ecu), s[0]);
    goto L_00196528;
L_001964f0:;
    (void)_cfg_sub_f(r0, 0x25u, N, Z, C, V);
    if (N == V) { goto L_0019650c; }
    r1 = (r4) + (0x400u);
    s[1] = 0x3d0e8a72u;
    s[0] = _cfg_rd32((r1 + 0x1ecu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    goto L_00196524;
L_0019650c:;
    (void)_cfg_sub_f(r0, 0x28u, N, Z, C, V);
    if (N == V) { goto L_00196528; }
    r1 = (r4) + (0x400u);
    s[1] = 0x3d0e8a72u;
    s[0] = _cfg_rd32((r1 + 0x1ecu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
L_00196524:;
    _cfg_wr32((r1 + 0x1ecu), s[0]);
L_00196528:;
    (void)_cfg_sub_f(r0, 0x2bu, N, Z, C, V);
    if (Z) { goto L_00196590; }
L_00196530:;
    r0 = (r4) + (0x400u);
    s[1] = 0x0u;
    s[0] = _cfg_rd32((r0 + 0x1ecu));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00196554; }
    s[1] = 0x40c8f5c3u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x1ecu), s[0]);
L_00196554:;
    r1 = s[0];
    r2 = 0x40c8f5c3u;
    s[0] = r1;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_00196574; }
    s[1] = 0x40c8f5c3u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x1ecu), s[0]);
L_00196574:;
    r0 = (r4) + (0x400u);
    s[0] = _cfg_rd32((r0 + 0x1ecu));
    r0 = r9;
    _cfg_wr32((r0 + 0x30u), s[0]);
    /* nop/hint */
    /* nop/hint */
    goto L_00196c48;
L_00196590:;
    r8 = (r4) + (0x900u);
    r1 = 0x0u;
    r0 = _cfg_rd16((r8 + 0x7eu));
    r0 = __h18_call_00290410(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_003c859c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00290374(r0, r1, r2, r3);
    r0 = _cfg_rd8((r6 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r4) + (0x400u); }
    if (!Z) { r5 = (r4) + (0x400u); }
    if (!Z) { r7 = (r7) + (0x1fcu); }
    if (!Z) { r5 = (r5) + (0x2c4u); }
    if (Z) { r7 = (r4) + (0x660u); }
    if (Z) { r5 = (r4) + (0x700u); }
    if (Z) { r5 = (r5) + (0x8au); }
    r0 = r7;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r10 = r0;
    r0 = r7;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r10);
    r1 = _cfg_rd8((r6 + 0xf2u));
    r0 = (r5) + ((r0 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r8 + 0x7eu)); }
    r0 = __h18_call_0029025c(r0, r1, r2, r3);
    r0 = 0x43dd50u;
    r1 = 0x15u;
    r0 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r0 + 0x8u), r2);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = (r0 + 0x4u);
    r2 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r2);
    goto L_00196530;
L_00196654:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r0 = _cfg_rd8((r4 + 0x5f0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00196688; }
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_00196688:;
    r0 = (r4) + (0x400u);
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r0) + (0x8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001ddb40(r0, r1, r2, r3);
    r0 = 0x43dd50u;
    r1 = 0x16u;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_001966b8:;
    r0 = _cfg_rd8((r4 + 0x5f0u));
    r5 = (r4) + (0x500u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r4) + (0x34u); }
    if (!Z) { r0 = __h18_call_002bf9f0(r0, r1, r2, r3); }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x8u);
    r6 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r0 = _cfg_rd8((r5 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00196710; }
L_00196700:;
    r0 = 0x43dd50u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_00196710:;
    /* nop/hint */
    r0 = __h18_call_00290874(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002906a8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0xf6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00196800; }
    r0 = (r4) + (0x660u);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x660u);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x700u);
    r0 = _cfg_rd16((r0 + 0x8au));
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x6u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (Z) { goto L_0019678c; }
    (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V);
    if (Z) { goto L_001967c8; }
    r0 = 0x100025cu;
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00198f1c(r0, r1, r2, r3);
L_00196780:;
    r0 = 0x0u;
L_00196784:;
    _cfg_wr8((r4 + 0x5f6u), r0);
    goto L_00196c48;
L_0019678c:;
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r1 = 0x7u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196780; }
    r0 = 0x43dd50u;
    r1 = 0xeu;
    r0 = _cfg_rd32(r0);
L_001967b0:;
    r2 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r0 + 0x8u), r2);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = (r0 + 0x4u);
    r2 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r2);
    goto L_00196780;
L_001967c8:;
    r0 = (r0) + (0x100u);
    r1 = 0x9u;
    r0 = _cfg_rd16((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x5b4u));
    if (!Z) { r1 = 0xeu; }
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196780; }
    r0 = 0x43dd50u;
    r1 = 0xfu;
    r0 = _cfg_rd32(r0);
    goto L_001967b0;
L_00196800:;
    r0 = _cfg_rd8((r5 + 0xf4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0xf5u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00196178; }
    goto L_00196094;
L_00196818:;
    r1 = 0x0u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V); }
    if (Z || (N != V)) { goto L_00196c48; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x94u);
    r5 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r0 = _cfg_rd32((r4 + 0x5e0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00196870; }
    r1 = _cfg_rd8((r4 + 0x5f7u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x5e0u), r0);
L_00196870:;
    r0 = 0x97eu;
    r1 = 0x1u;
    r0 = _cfg_rd16((r0 + r4));
    r0 = __h18_call_002900b0(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = r5;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x5u;
    r0 = (r4) + (0x520u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = 0x43dd50u;
    r1 = 0x18u;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_001968ac:;
    r0 = (r4) + (0x400u);
    r1 = 0x0u;
    r0 = (r0) + (0x94u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r0 = (r4) + (0x520u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r1 = 0x0u;
    r0 = 0x8u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019693c; }
    r0 = _cfg_rd32((r4 + 0x5c8u));
    r2 = (r0) - (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x5ccu), r2);
    if (N != V) { r1 = _cfg_rd32((r4 + 0x5d0u)); }
    if (N != V) { r1 = (r1) - (0x1u); }
    if (N != V) { _cfg_wr32((r4 + 0x5ccu), r1); }
    if (N == V) { r1 = _cfg_rd32((r4 + 0x5ccu)); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_00196c48; }
    r2 = 0x0u;
    r1 = 0x3u;
    r0 = (r4) + (0x1d8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x43dd50u;
    r1 = 0x5u;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_0019693c:;
    r1 = 0x0u;
    r0 = 0x7u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019699c; }
    r0 = _cfg_rd32((r4 + 0x5c8u));
    r1 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x5ccu), r1);
    r2 = _cfg_rd32((r4 + 0x5d0u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N == V) { r1 = 0x0u; }
    if (N == V) { _cfg_wr32((r4 + 0x5ccu), r1); }
    if (N != V) { r1 = _cfg_rd32((r4 + 0x5ccu)); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_00196c48; }
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x1d8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x43dd50u;
    r1 = 0x5u;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_0019699c:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001969cc; }
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
L_001969cc:;
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x43dd50u;
    r1 = 0x19u;
    r0 = _cfg_rd32(r0);
    goto L_001956cc;
L_001969ec:;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00196460; }
    goto L_00196c48;
L_00196a04:;
    /* nop/hint */
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196a40; }
    r0 = __h18_call_0029e41c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00290874(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002906a8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00196094;
L_00196a40:;
    /* nop/hint */
    r0 = __h18_call_0029e3d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4bu, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
    r6 = (r4) + (0x500u);
    r0 = _cfg_rd8s((r6 + 0xc4u));
    r0 = __h18_call_0032acb8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r6 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r4) + (0x400u); }
    if (!Z) { r5 = (r5) + (0x2c4u); }
    if (Z) { r5 = (r4) + (0x700u); }
    if (Z) { r5 = (r5) + (0x8au); }
    r0 = r7;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r8 = r0;
    r0 = r7;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = r0;
    r1 = (r1) + (r8);
    r0 = _cfg_rd32((r4 + 0x5e0u));
    r1 = (r5) + ((r1 << 1u));
    r5 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00196abc; }
    r1 = _cfg_rd8((r6 + 0xf7u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x5e0u), r0);
L_00196abc:;
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_002900b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00196c48;
L_00196ad4:;
    r0 = _cfg_rd32((r4 + 0x5c0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196094; }
    goto L_00196c48;
L_00196aec:;
    r0 = _cfg_rd32((r4 + 0x5c0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr8((r4 + 0x5c7u), r0); }
    if (Z) { goto L_00196178; }
    goto L_00196c48;
L_00196b08:;
    r1 = 0x0u;
    r0 = 0x8u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196b68; }
    r0 = _cfg_rd32((r4 + 0x5c8u));
    r2 = (r0) - (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x5ccu), r2);
    if (N != V) { r1 = _cfg_rd32((r4 + 0x5d0u)); }
    if (N != V) { r1 = (r1) - (0x1u); }
    if (N != V) { _cfg_wr32((r4 + 0x5ccu), r1); }
    if (N == V) { r1 = _cfg_rd32((r4 + 0x5ccu)); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_00196c48; }
    r2 = 0x0u;
    r1 = 0x3u;
    r0 = (r4) + (0x1d8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x43dd50u;
    r1 = 0x5u;
    r0 = _cfg_rd32(r0);
    goto L_00196bc4;
L_00196b68:;
    r1 = 0x0u;
    r0 = 0x7u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196be0; }
    r0 = _cfg_rd32((r4 + 0x5c8u));
    r1 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x5ccu), r1);
    r2 = _cfg_rd32((r4 + 0x5d0u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (N == V) { r1 = 0x0u; }
    if (N == V) { _cfg_wr32((r4 + 0x5ccu), r1); }
    if (N != V) { r1 = _cfg_rd32((r4 + 0x5ccu)); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_00196c48; }
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x1d8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x43dd50u;
    r1 = 0x5u;
    r0 = _cfg_rd32(r0);
L_00196bc4:;
    r2 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r0 + 0x8u), r2);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = (r0 + 0x4u);
    r2 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r2);
    r0 = 0x100016fu;
    goto L_00196c44;
L_00196be0:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00196c10; }
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00196c48; }
L_00196c10:;
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x43dd50u;
    r1 = 0x3u;
    r0 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r0 + 0x8u), r2);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = (r0 + 0x4u);
    r2 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r2);
    r0 = 0x100016du;
L_00196c44:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
L_00196c48:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = 0x0u;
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

[[maybe_unused]] static void FlowScript_BranchCondition_Draft(s32 next_state) {
    // The ledger name/signature are misleading: disassembly shows this entry
    // loading BtlMainManager at 0x00435D90, not comparing VM operands. The
    // first argument becomes the battle-work state at +0x64; the old state is
    // saved at +0x6C, and the transition scratch fields are reset below.
    u8* const work = reinterpret_cast<u8*>(
        smt4::battle::g_BtlMainManager.main_work);
    if (work == nullptr) {
        return;                                         // 0x001FC654..0x001FC658
    }

    s32* const state = reinterpret_cast<s32*>(work + 0x64);
    const s32 previous_state = *state;
    *state = next_state;                               // 0x001FC660
    *reinterpret_cast<s32*>(work + 0x70) = 0;           // 0x001FC66C
    *reinterpret_cast<s32*>(work + 0x6C) = previous_state;
    *reinterpret_cast<s32*>(work + 0x68) = -1;
    *reinterpret_cast<s32*>(work + 0x78) = 0;           // 0x001FC680

    // The entry dispatches an unsigned state index 0..24 through a 25-way
    // jump table. State handlers remain to be reconstructed; out-of-range
    // values take the shared return path.
    if (static_cast<u32>(next_state) >= 0x19) {
        return;                                         // 0x001FC684..0x001FC688
    }
}

#if 0 // Placeholder behavior only; not a verified reconstruction.
void FlowScript_MessageWindowHook_Draft(FlowScriptVmWork* vm, void* msg_ctx) {
    (void)msg_ctx;
    if (vm == nullptr) {
        return;
    }

    // FlowScript Message Box Hook
    vm->exec_state = 1;
}
#endif

// DECOMP_FUNC(0x00307978, 4832)
extern "C" u32 __h18_lift_00307978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_MessageWindowHook");
extern "C" u32 __h18_lift_00307978(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r0 = 0x4474f0u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x70u);
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x10u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_003079dc; case 1u: goto L_003079f0; case 2u: goto L_00307a64; case 3u: goto L_00307a78; case 4u: goto L_00307aa8; case 5u: goto L_00307ad8; case 6u: goto L_00307aec; case 7u: goto L_00307b7c; case 8u: goto L_00307c40; case 9u: goto L_00307d20; case 10u: goto L_00307de4; case 11u: goto L_00308040; case 12u: goto L_003082c4; case 13u: goto L_003082d8; case 14u: goto L_003082ec; case 15u: goto L_003085b8; default: break; } }
    goto L_003085c0;
L_003079dc:;
    /* nop/hint */
    r0 = __h18_call_002d1da0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003085c0;
L_003079f0:;
    r5 = 0x447e88u;
    r4 = 0x4474f0u;
    s[0] = _cfg_rd32((r0 + 0x18u));
    r1 = _cfg_rd32(r5);
    s[1] = _cfg_rd32((r1 + 0x50u));
    r0 = __h18_call_00287d74(r0, r1, r2, r3);
    s[3] = 0x0u;
    s[1] = s[0];
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[2] = 0x3e4ccccdu;
    if (!C) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00307a44; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x50u));
    _cfg_wr32((r1 + 0x18u), r0);
    goto L_003085c0;
L_00307a44:;
    _cfg_vcmp_f(s[1], s[3], N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x4u));
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_rd32((r0 + 0x18u));
    if (!C) { s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2])); }
    if (C) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2])); }
    _cfg_wr32((r0 + 0x18u), s[0]);
    goto L_003085c0;
L_00307a64:;
    r1 = 0x447e88u;
    r1 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r1 + 0x50u));
    _cfg_wr32((r0 + 0x18u), r1);
    goto L_003085c0;
L_00307a78:;
    r1 = 0x49f91cu;
    r4 = (r0) + (0x70u);
    r2 = (r1) + (0xc4u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = (r1) + (0xd0u);
    r4 = (r0) + (0x64u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r1 = _cfg_rd32((r1 + 0xdcu));
    _cfg_wr32((r0 + 0x7cu), r1);
    goto L_003085c0;
L_00307aa8:;
    r1 = 0x49f91cu;
    r4 = (r0) + (0x8cu);
    r2 = (r1) + (0xe0u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r3 = _cfg_rd32((r1 + 0xecu));
    r2 = _cfg_rd32((r1 + 0xf0u));
    r1 = _cfg_rd32((r1 + 0xf4u));
    _cfg_wr32((r0 + 0x80u), r3);
    r0 = (r0 + 0x80u);
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32((r0 + 0x8u), r1);
    goto L_003085c0;
L_00307ad8:;
    /* nop/hint */
    r0 = __h18_call_002083a0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003085c0;
L_00307aec:;
    r5 = 0x447e88u;
    s[0] = 0x43160000u;
    r6 = (r0) + (0x58u);
    s[16] = 0x3c8efa35u;
    r1 = _cfg_rd32(r5);
    r4 = 0x4474f0u;
    r2 = (r1) + (0x1cu);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    s[1] = r3;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = (r1) + (0x28u);
    r6 = (r0) + (0x4cu);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x5cu), s[1]);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    s[1] = r3;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x50u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x50u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    s[17] = 0x44160000u;
    s[1] = _cfg_rd32((r0 + 0x4cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[17])));
    _cfg_wr32((r0 + 0x4cu), s[1]);
    r0 = _cfg_rd32(r5);
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    s[1] = _cfg_rd32((r0 + 0x54u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[17])));
    _cfg_wr32((r0 + 0x54u), s[1]);
    goto L_003085c0;
L_00307b7c:;
    r0 = 0x447e88u;
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_rd32((r0 + 0x4cu));
    r0 = __h18_call_00282588(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r4 = 0x4474f0u;
    s[16] = 0x3c8efa35u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V);
    if (!Z) { r1 = (r0) - (0x100u); }
    r0 = _cfg_rd32((r4 + 0x4u));
    if (!Z) { r1 = _cfg_sub_f(r1, 0xeu, N, Z, C, V); }
    s[0] = _cfg_rd32((r0 + 0x290u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    if (!Z) { goto L_00307be4; }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r0 + 0x30u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x290u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    s[1] = 0x0u;
    _cfg_wr32((r0 + 0x2cu), s[0]);
    _cfg_wr32((r0 + 0x28u), s[1]);
    goto L_00307c10;
L_00307be4:;
    /* nop/hint */
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r0 + 0x28u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x290u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    s[1] = 0x0u;
    r0 = (r0) + (0x2cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
L_00307c10:;
    r0 = 0x4474f0u;
    s[1] = 0x41200000u;
    r2 = 0x43340000u;
    r0 = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x290u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r1 = s[0];
    _cfg_wr32((r0 + 0x290u), s[0]);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = 0x43340000u; }
L_00307c38:;
    _cfg_wr32((r0 + 0x290u), s[0]);
    goto L_003085c0;
L_00307c40:;
    r0 = 0x447e88u;
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_rd32((r0 + 0x4cu));
    r0 = __h18_call_00282588(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r4 = 0x4474f0u;
    s[16] = 0x3c8efa35u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V);
    if (!Z) { r1 = (r0) - (0x100u); }
    r0 = _cfg_rd32((r4 + 0x4u));
    if (!Z) { r1 = _cfg_sub_f(r1, 0xeu, N, Z, C, V); }
    s[0] = _cfg_rd32((r0 + 0x290u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    if (!Z) { goto L_00307ca8; }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r0 + 0x30u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x290u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    s[1] = 0x0u;
    _cfg_wr32((r0 + 0x2cu), s[0]);
    _cfg_wr32((r0 + 0x28u), s[1]);
    goto L_00307cd4;
L_00307ca8:;
    /* nop/hint */
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r0 + 0x28u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x290u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    s[1] = 0x0u;
    r0 = (r0) + (0x2cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
L_00307cd4:;
    r0 = 0x4474f0u;
    s[1] = 0x0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x290u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_00307c38; }
    goto L_00307ddc;
L_00307d20:;
    r0 = 0x447e88u;
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_rd32((r0 + 0x4cu));
    r0 = __h18_call_00282588(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r4 = 0x4474f0u;
    s[16] = 0x3c8efa35u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V);
    if (!Z) { r1 = (r0) - (0x100u); }
    r0 = _cfg_rd32((r4 + 0x4u));
    if (!Z) { r1 = _cfg_sub_f(r1, 0xeu, N, Z, C, V); }
    s[0] = _cfg_rd32((r0 + 0x290u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    if (!Z) { goto L_00307d88; }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r0 + 0x30u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x290u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    s[1] = 0x0u;
    _cfg_wr32((r0 + 0x2cu), s[0]);
    _cfg_wr32((r0 + 0x28u), s[1]);
    goto L_00307db4;
L_00307d88:;
    /* nop/hint */
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r0 + 0x28u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x290u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    s[1] = 0x0u;
    r0 = (r0) + (0x2cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
L_00307db4:;
    r0 = 0x4474f0u;
    s[2] = 0x41200000u;
    s[1] = 0x0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x290u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x290u), s[0]);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_00307c38; }
L_00307ddc:;
    s[0] = s[1];
    goto L_00307c38;
L_00307de4:;
    r1 = _cfg_rd32((r0 + 0x4u));
    r4 = 0x4474f0u;
    r3 = (r0) + (0x220u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00307e0c; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00307f18; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003085c0; }
    goto L_00308028;
L_00307e0c:;
    r1 = (r0) + (0x58u);
    r5 = 0x447e88u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    s[18] = 0x3c8efa35u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = (r0) + (0x4cu);
    r0 = _cfg_rd32((r0 + 0x54u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x14u), r0);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32(r5);
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[16] = _cfg_rd32((r0 + 0x28u));
    s[19] = _cfg_rd32((r0 + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    s[17] = _cfg_rd32((r0 + 0x30u));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[20] = 0x42b40000u;
    s[1] = 0x42960000u;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    _cfg_wr32((sp + 0x18u), s[16]);
    _cfg_wr32((sp + 0x1cu), s[19]);
    s[21] = 0x42dc0000u;
    _cfg_wr32((sp + 0x20u), s[17]);
    r0 = _cfg_rd32(r5);
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[16] = _cfg_rd32((r0 + 0x28u));
    s[19] = _cfg_rd32((r0 + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[21]));
    s[17] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[20] = 0x42f00000u;
    s[1] = 0x43520000u;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[21]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    _cfg_wr32((sp + 0x24u), s[16]);
    _cfg_wr32((sp + 0x28u), s[19]);
    r0 = 0x8u;
    r5 = 0x0u;
    s[1] = 0x0u;
    _cfg_wr32((sp + 0x2cu), s[17]);
    _cfg_wr32((sp + 0x4cu), r0);
    _cfg_wr32((sp + 0x48u), r5);
    _cfg_wr32((sp + 0x6cu), s[1]);
    r0 = sp;
    r0 = __h18_call_00282498(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x21cu), r1);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_003085c0;
L_00307f18:;
    /* nop/hint */
    r0 = __h18_call_00282314(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003085c0; }
    r0 = (r3) + (0x30u);
    r3 = (r3) + (0x3cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r6 = (sp) + (0xcu);
    r5 = 0x447e88u;
    s[17] = 0x3c8efa35u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32(r5);
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[16] = _cfg_rd32((r0 + 0x30u));
    r0 = (r0) + (0x28u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    { u32 _b = r0;
    s[18] = _cfg_rd32(_b + 0u);
    s[19] = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[20] = 0x42b40000u;
    s[1] = 0x42820000u;
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    r0 = (sp) + (0x18u);
    s[21] = 0x42dc0000u;
    _cfg_wr32((sp + 0x20u), s[16]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[18]);
    _cfg_wr32(_b + 4u, s[19]);
    }
    r0 = _cfg_rd32(r5);
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[16] = _cfg_rd32((r0 + 0x30u));
    r0 = (r0) + (0x28u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[21]));
    { u32 _b = r0;
    s[18] = _cfg_rd32(_b + 0u);
    s[19] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[20] = 0x42f00000u;
    s[1] = 0x437a0000u;
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[21]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    r1 = (sp) + (0x24u);
    r0 = 0x12cu;
    r5 = 0x0u;
    s[1] = 0x0u;
    _cfg_wr32((sp + 0x2cu), s[16]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[18]);
    _cfg_wr32(_b + 4u, s[19]);
    }
    _cfg_wr32((sp + 0x4cu), r0);
    _cfg_wr32((sp + 0x48u), r5);
    _cfg_wr32((sp + 0x6cu), s[1]);
    r0 = sp;
    r0 = __h18_call_00282498(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_003085c0;
L_00308028:;
    /* nop/hint */
    r0 = __h18_call_00282314(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0030859c; }
    goto L_003085c0;
L_00308040:;
    r1 = _cfg_rd32((r0 + 0x4u));
    r4 = 0x4474f0u;
    r3 = (r0) + (0x220u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00308068; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_003081a0; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003085c0; }
    goto L_003082ac;
L_00308068:;
    r6 = 0x0u;
    r1 = (r0) + (0x58u);
    _cfg_wr32((r0 + 0xcu), r6);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r5 = 0x447e88u;
    s[17] = 0x3c8efa35u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = (r0) + (0x4cu);
    r0 = _cfg_rd32((r0 + 0x54u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x14u), r0);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32(r5);
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[16] = _cfg_rd32((r0 + 0x30u));
    r0 = (r0) + (0x28u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    { u32 _b = r0;
    s[19] = _cfg_rd32(_b + 0u);
    s[20] = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[18] = 0x42f00000u;
    s[1] = 0x428c0000u;
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[0]) * _cfg_f32(s[18])));
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[20] = _cfg_u32(_cfg_f32(s[20]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[18])));
    r1 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x20u), s[16]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[19]);
    _cfg_wr32(_b + 4u, s[20]);
    }
    r0 = _cfg_rd32(r5);
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[16] = _cfg_rd32((r0 + 0x30u));
    r0 = (r0) + (0x28u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    { u32 _b = r0;
    s[19] = _cfg_rd32(_b + 0u);
    s[20] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[21] = 0x430c0000u;
    s[1] = 0x43480000u;
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[0]) * _cfg_f32(s[21])));
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[20] = _cfg_u32(_cfg_f32(s[20]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[21])));
    r1 = (sp) + (0x24u);
    r0 = 0x8u;
    s[1] = 0x0u;
    _cfg_wr32((sp + 0x2cu), s[16]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[19]);
    _cfg_wr32(_b + 4u, s[20]);
    }
    _cfg_wr32((sp + 0x4cu), r0);
    _cfg_wr32((sp + 0x48u), r6);
    _cfg_wr32((sp + 0x6cu), s[1]);
    r0 = sp;
    r0 = __h18_call_00282498(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x21cu), r1);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_003085c0;
L_003081a0:;
    /* nop/hint */
    r0 = __h18_call_00282314(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003085c0; }
    r0 = (r3) + (0x30u);
    r3 = (r3) + (0x3cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r6 = (sp) + (0xcu);
    r5 = 0x447e88u;
    s[19] = 0x3c8efa35u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32(r5);
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[16] = _cfg_rd32((r0 + 0x28u));
    s[20] = _cfg_rd32((r0 + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    s[18] = _cfg_rd32((r0 + 0x30u));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[17] = 0x42f00000u;
    s[1] = 0x428c0000u;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[17])));
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[20] = _cfg_u32(_cfg_f32(s[20]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[0]) * _cfg_f32(s[17])));
    _cfg_wr32((sp + 0x18u), s[16]);
    _cfg_wr32((sp + 0x1cu), s[20]);
    _cfg_wr32((sp + 0x20u), s[18]);
    r0 = _cfg_rd32(r5);
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[16] = _cfg_rd32((r0 + 0x28u));
    s[20] = _cfg_rd32((r0 + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[17]));
    s[18] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[21] = 0x430c0000u;
    s[1] = 0x43480000u;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[21])));
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[20] = _cfg_u32(_cfg_f32(s[20]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[0]) * _cfg_f32(s[21])));
    _cfg_wr32((sp + 0x24u), s[16]);
    _cfg_wr32((sp + 0x28u), s[20]);
    r0 = 0x12cu;
    r5 = 0x0u;
    s[1] = 0x0u;
    _cfg_wr32((sp + 0x2cu), s[18]);
    _cfg_wr32((sp + 0x4cu), r0);
    _cfg_wr32((sp + 0x48u), r5);
    _cfg_wr32((sp + 0x6cu), s[1]);
    r0 = sp;
    r0 = __h18_call_00282498(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_003085c0;
L_003082ac:;
    /* nop/hint */
    r0 = __h18_call_00282314(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0030859c; }
    goto L_003085c0;
L_003082c4:;
    /* nop/hint */
    r0 = __h18_call_0021b1f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003085c0;
L_003082d8:;
    /* nop/hint */
    r0 = __h18_call_001f8730(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003085c0;
L_003082ec:;
    r1 = _cfg_rd32((r0 + 0x4u));
    r4 = 0x4474f0u;
    r3 = (r0) + (0x220u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00308314; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00308440; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003085c0; }
    goto L_00308588;
L_00308314:;
    r1 = (r0) + (0x58u);
    r5 = 0x447e88u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    s[17] = 0x3c8efa35u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = (r0) + (0x4cu);
    r0 = _cfg_rd32((r0 + 0x54u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x14u), r0);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32(r5);
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[19] = _cfg_rd32((r0 + 0x28u));
    s[18] = _cfg_rd32((r0 + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    s[16] = _cfg_rd32((r0 + 0x30u));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r6 = 0x49f91cu;
    s[1] = 0x41a00000u;
    s[20] = 0x42200000u;
    r0 = _cfg_rd32(r6);
    s[18] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[1]));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    r0 = _cfg_rd32(r5);
    s[0] = _cfg_rd32((r0 + 0x50u));
    if (Z) { s[18] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[1])); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    _cfg_wr32((sp + 0x18u), s[19]);
    _cfg_wr32((sp + 0x1cu), s[18]);
    s[21] = 0x43200000u;
    _cfg_wr32((sp + 0x20u), s[16]);
    r0 = _cfg_rd32(r5);
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[16] = _cfg_rd32((r0 + 0x28u));
    r0 = (r0) + (0x2cu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[21]));
    { u32 _b = r0;
    s[18] = _cfg_rd32(_b + 0u);
    s[19] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[20] = 0x43340000u;
    s[1] = 0x435c0000u;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[21]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    _cfg_wr32((sp + 0x24u), s[16]);
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    if (Z) { s[0] = 0x42a00000u; }
    r1 = (sp) + (0x28u);
    r0 = 0x3cu;
    if (Z) { s[18] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[0])); }
    r5 = 0x0u;
    s[0] = 0x0u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[18]);
    _cfg_wr32(_b + 4u, s[19]);
    }
    _cfg_wr32((sp + 0x4cu), r0);
    _cfg_wr32((sp + 0x48u), r5);
    _cfg_wr32((sp + 0x6cu), s[0]);
    r0 = sp;
    r0 = __h18_call_00282498(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x21cu), r1);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_003085c0;
L_00308440:;
    /* nop/hint */
    r0 = __h18_call_00282314(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003085c0; }
    r0 = (r3) + (0x30u);
    r3 = (r3) + (0x3cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r6 = (sp) + (0xcu);
    r5 = 0x447e88u;
    s[16] = 0x3c8efa35u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = _cfg_rd32(r5);
    s[0] = _cfg_rd32((r0 + 0x50u));
    r0 = (r0) + (0x28u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    { u32 _b = r0;
    s[17] = _cfg_rd32(_b + 0u);
    s[18] = _cfg_rd32(_b + 4u);
    s[19] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r6 = 0x49f91cu;
    s[1] = 0x41a00000u;
    s[20] = 0x42200000u;
    r0 = _cfg_rd32(r6);
    s[18] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[1]));
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    r0 = _cfg_rd32(r5);
    s[0] = _cfg_rd32((r0 + 0x50u));
    if (Z) { s[18] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[1])); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    r0 = (sp) + (0x18u);
    s[21] = 0x432a0000u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[17]);
    _cfg_wr32(_b + 4u, s[18]);
    _cfg_wr32(_b + 8u, s[19]);
    }
    r0 = _cfg_rd32(r5);
    s[0] = _cfg_rd32((r0 + 0x50u));
    r0 = (r0) + (0x28u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[21]));
    { u32 _b = r0;
    s[17] = _cfg_rd32(_b + 0u);
    s[18] = _cfg_rd32(_b + 4u);
    s[19] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[20] = 0x43340000u;
    s[1] = 0x435d0000u;
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    s[0] = _cfg_rd32((r0 + 0x50u));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[21]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[0]) * _cfg_f32(s[20])));
    r1 = (sp) + (0x24u);
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    if (Z) { s[0] = 0x42a00000u; }
    r0 = 0x1c2u;
    r5 = 0x0u;
    if (Z) { s[18] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[0])); }
    s[0] = 0x0u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[17]);
    _cfg_wr32(_b + 4u, s[18]);
    _cfg_wr32(_b + 8u, s[19]);
    }
    _cfg_wr32((sp + 0x4cu), r0);
    _cfg_wr32((sp + 0x48u), r5);
    _cfg_wr32((sp + 0x6cu), s[0]);
    r0 = sp;
    r0 = __h18_call_00282498(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r1 = (r1) + (0x1u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_003085c0;
L_00308588:;
    /* nop/hint */
    r0 = __h18_call_00282314(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003085c0; }
L_0030859c:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0x4u), r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    goto L_003085c0;
L_003085b8:;
    /* nop/hint */
    r0 = __h18_call_0021aff4(r0, r1, r2, r3);
L_003085c0:;
    sp = (sp) + (0x70u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = 0x4474f0u;
    r4 = 0x447e88u;
    s[2] = 0x41a00000u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x50u);
    r0 = _cfg_rd32((r6 + 0x4u));
    r2 = _cfg_rd32(r4);
    s[17] = 0x3f800000u;
    r1 = r0;
    r0 = (r0) + (0x58u);
    r1 = (r1) + (0x4cu);
    s[3] = _cfg_rd32(r0);
    s[5] = _cfg_rd32(r1);
    s[1] = _cfg_rd32((r2 + 0x20u));
    s[6] = _cfg_rd32((r0 + 0x4u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[5]));
    s[20] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[2] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[4] = _cfg_rd32((r1 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[2]));
    r1 = 0x43480000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[0] = s[17];
    s[16] = 0x0u;
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    s[18] = _cfg_rd32((r2 + 0x1cu));
    s[19] = _cfg_rd32((r2 + 0x24u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[3])));
    r0 = s[1];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { s[21] = 0x43480000u; }
    if (N != V) { goto L_003087bc; }
    r1 = 0x447e58u;
    r5 = 0xc2c80000u;
    r8 = 0x44898000u;
    r0 = 0x0u;
    r3 = _cfg_rd32(r1);
    r7 = (r5) + (0x80000000u);
L_00308678:;
    r1 = ((r0 << 3u)) - (r0);
    r1 = (r3) + ((r1 << 3u));
    r12 = _cfg_rd8((r1 + 0xcu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd8((r1 + 0xdu)); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0030870c; }
    s[1] = _cfg_rd32((r1 + 0x20u));
    s[2] = _cfg_rd32((r2 + 0x20u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    r12 = s[1];
    (void)_cfg_sub_f(r12, r5, N, Z, C, V);
    if (C && !Z) { goto L_0030870c; }
    r12 = s[1];
    (void)_cfg_sub_f(r12, r7, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0030870c; }
    s[1] = _cfg_rd32((r1 + 0x1cu));
    s[3] = _cfg_rd32((r2 + 0x1cu));
    s[5] = _cfg_rd32((r1 + 0x20u));
    s[4] = _cfg_rd32((r1 + 0x24u));
    s[3] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    s[6] = _cfg_rd32((r2 + 0x24u));
    s[1] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[6]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[3])));
    r12 = s[1];
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0030870c; }
    r1 = (r1) + (0x1cu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    s[18] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[1]));
    s[20] = _cfg_u32(_cfg_f32(s[20]) + _cfg_f32(s[2]));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + _cfg_f32(s[3]));
L_0030870c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    if (N != V) { goto L_00308678; }
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (N != V) { s[21] = 0x43960000u; }
    if (N != V) { goto L_003087bc; }
    s[1] = _cfg_u32(_cfg_f32(s[17]) / _cfg_f32(s[0]));
    s[2] = _cfg_rd32((r2 + 0x1cu));
    r0 = (r2) + (0x20u);
    r1 = 0x43c80000u;
    s[18] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[1]));
    s[19] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[1]));
    s[20] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[1]));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[20]) - _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    s[5] = s[0];
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_003087b4; }
    s[1] = _cfg_u32(_cfg_f32(s[17]) / _cfg_f32(s[5]));
    s[0] = 0x43c80000u;
    r2 = (r2) + (0x1cu);
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    { u32 _b = r2;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    s[18] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[3]));
    s[20] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[2]));
    s[19] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[1]));
L_003087b4:;
    s[1] = 0x43e10000u;
    s[21] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
L_003087bc:;
    /* nop/hint */
    r0 = __h18_call_002c5e20(r0, r1, r2, r3);
    _cfg_wr32(r0, s[21]);
    r2 = _cfg_rd32((r6 + 0x4u));
    r0 = 0x407fc0u;
    r1 = 0x47800000u;
    s[4] = 0x3f360b61u;
    r3 = _cfg_rd32(r2);
    s[3] = 0x47800000u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r3, 0xcu, N, Z, C, V);
    if (!Z) { goto L_003089dc; }
    r2 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r2, 0x64u, N, Z, C, V);
    if (N != V) { goto L_003089dc; }
    r2 = _cfg_rd32(r4);
    s[1] = 0x43340000u;
    s[2] = s[16];
    r12 = 0x0u;
    s[0] = _cfg_rd32((r2 + 0x4cu));
    r4 = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = 0x4338e38fu;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    if (!C) { lr = 0x1u; }
    if (C) { lr = 0x0u; }
    r2 = s[1];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { goto L_0030884c; }
L_0030883c:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r2 = s[1];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { goto L_0030883c; }
L_0030884c:;
    r2 = s[2];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { goto L_00308868; }
L_00308858:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r2 = s[2];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { goto L_00308858; }
L_00308868:;
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r1 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = ((r1) & 0xFFFFu);
    r2 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r2 = ((r2) & 0xFFFFu);
    r3 = s[3];
    s[3] = r1;
    r1 = (r1) & (0xffu);
    r3 = ((r3) & 0xFFFFu);
    r1 = (r0) + ((r1 << 4u));
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r2;
    r2 = (r2) & (0xffu);
    s[6] = _cfg_rd32(r1);
    r2 = (r0) + ((r2 << 4u));
    s[7] = _cfg_rd32((r2 + 0x4u));
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r3;
    r3 = (r3) & (0xffu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    s[4] = _cfg_rd32((r1 + 0x4u));
    r0 = (r0) + ((r3 << 4u));
    r1 = (r1) + (0x8u);
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    { u32 _b = r1;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    }
    s[8] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[5] = _cfg_rd32(r0);
    r0 = (r0) + (0x8u);
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[0]) * _cfg_f32(s[9])));
    { u32 _b = r0;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[10])));
    r0 = (sp) + (0x34u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32(r2);
    r2 = (r2) + (0x8u);
    { u32 _b = r2;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    if (!Z) { s[6] = _cfg_u32((-_cfg_f32(s[6]))); }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[1]) * _cfg_f32(s[12])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[13])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    s[1] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[8]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[8]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[7]));
    s[11] = _cfg_u32((-_cfg_f32(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    s[9] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[5]));
    s[10] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[7]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[7]));
    s[7] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[7]));
    _cfg_wr32((sp + 0x20u), s[8]);
    s[5] = s[2];
    s[4] = s[9];
    _cfg_wr32((sp + 0x30u), s[10]);
    s[5] = _cfg_u32((-_cfg_f32(s[5])) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32((-_cfg_f32(s[1])) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[9]) * _cfg_f32(s[3])));
    _cfg_wr32((sp + 0x24u), s[5]);
    _cfg_wr32((sp + 0x28u), s[4]);
    _cfg_wr32((sp + 0x40u), s[11]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = (sp) + (0x44u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[6]);
    _cfg_wr32(_b + 4u, s[7]);
    }
    goto L_00308ba0;
L_003089dc:;
    r2 = 0x49f8f8u;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    _cfg_vcmp_f(s[1], s[16], N, Z, C, V);
    if (!C) { r12 = 0x1u; }
    if (C) { r12 = 0x0u; }
    r2 = s[0];
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    if (!C) { lr = 0x1u; }
    if (C) { lr = 0x0u; }
    /* vmrs apsr_nzcv, fpscr */
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[2])));
    if (!C) { r4 = 0x1u; }
    if (C) { r4 = 0x0u; }
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { goto L_00308a48; }
L_00308a38:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r2 = s[0];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { goto L_00308a38; }
L_00308a48:;
    r2 = s[1];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { goto L_00308a64; }
L_00308a54:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r2 = s[1];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { goto L_00308a54; }
L_00308a64:;
    r2 = s[2];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N != V) { goto L_00308a80; }
L_00308a70:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r2 = s[2];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { goto L_00308a70; }
L_00308a80:;
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r1 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = ((r1) & 0xFFFFu);
    r2 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r2 = ((r2) & 0xFFFFu);
    r3 = s[3];
    s[3] = r1;
    r1 = (r1) & (0xffu);
    r3 = ((r3) & 0xFFFFu);
    r1 = (r0) + ((r1 << 4u));
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r2;
    r2 = (r2) & (0xffu);
    s[7] = _cfg_rd32((r1 + 0x4u));
    r2 = (r0) + ((r2 << 4u));
    s[6] = _cfg_rd32((r2 + 0x4u));
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r3;
    r3 = (r3) & (0xffu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    r0 = (r0) + ((r3 << 4u));
    s[5] = _cfg_rd32(r0);
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[8] = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (0x8u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[4] = _cfg_rd32(r1);
    r1 = (r1) + (0x8u);
    { u32 _b = r0;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x34u);
    { u32 _b = r1;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32(r2);
    r2 = (r2) + (0x8u);
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[9])));
    { u32 _b = r2;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[0]) * _cfg_f32(s[10])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[1]) * _cfg_f32(s[12])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[13])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    if (!Z) { s[4] = _cfg_u32((-_cfg_f32(s[4]))); }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    s[1] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[8]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[8]));
    s[11] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[6]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[6]));
    s[10] = _cfg_u32((-_cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    s[9] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[6]));
    _cfg_wr32((sp + 0x20u), s[8]);
    s[4] = s[0];
    _cfg_wr32((sp + 0x30u), s[5]);
    _cfg_wr32((sp + 0x48u), s[6]);
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[0] = s[9];
    s[0] = _cfg_u32((-_cfg_f32(s[0])) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[2] = _cfg_u32((-_cfg_f32(s[2])) + (_cfg_f32(s[9]) * _cfg_f32(s[3])));
    _cfg_wr32((sp + 0x24u), s[0]);
    _cfg_wr32((sp + 0x28u), s[4]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r0 = (sp) + (0x40u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[10]);
    _cfg_wr32(_b + 4u, s[11]);
    }
L_00308ba0:;
    r3 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x2cu), r5);
    _cfg_wr32((sp + 0x3cu), r5);
    _cfg_wr32((sp + 0x4cu), r5);
    _cfg_wr32((sp + 0x14u), s[16]);
    r2 = (sp) + (0x14u);
    r1 = (sp) + (0x20u);
    r0 = r2;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    _cfg_wr32((sp + 0x14u), s[0]);
    s[0] = _cfg_rd32((sp + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    _cfg_wr32((sp + 0x18u), s[0]);
    s[0] = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    _cfg_wr32((sp + 0x1cu), s[0]);
    _cfg_wr32(sp, s[18]);
    _cfg_wr32((sp + 0x4u), s[20]);
    _cfg_wr32((sp + 0x8u), s[19]);
    r0 = __h18_call_002c5e10(r0, r1, r2, r3);
    r1 = sp;
    /* nop/hint */
    r0 = __h18_call_003729e8(r0, r1, r2, r3);
    s[4] = _cfg_rd32(sp);
    s[5] = _cfg_rd32((sp + 0x14u));
    s[2] = _cfg_rd32((sp + 0x4u));
    s[3] = _cfg_rd32((sp + 0x18u));
    s[0] = _cfg_rd32((sp + 0x8u));
    s[1] = _cfg_rd32((sp + 0x1cu));
    s[17] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    s[16] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    s[18] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r0 = __h18_call_002c5e10(r0, r1, r2, r3);
    _cfg_wr32((r0 + 0x58u), s[17]);
    _cfg_wr32((r0 + 0x68u), s[16]);
    _cfg_wr32((r0 + 0x78u), s[18]);
    r1 = _cfg_rd32((r0 + 0x88u));
    r1 = (r1) | (0x800u);
    _cfg_wr32((r0 + 0x88u), r1);
    sp = (sp) + (0x50u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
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

// Exact ARMv6K extent from code.bin. The switch data at 0x001FC68C and the
// literal/string pool through 0x001FD94C are part of the 4,876-byte function.
// Its final tail-call/return sequence is at 0x001FD8EC..0x001FD900; the next
// function starts at 0x001FD950.
// DECOMP_FUNC(0x001fc644, 4876)
extern "C" u32 __h18_lift_001fc644(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_BranchCondition");
extern "C" u32 __h18_lift_001fc644(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[792];
    _cfg_zero_sp(sp_buf, 792u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 792));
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
    sp = (sp) - (0x294u);
    r5 = 0x435d90u;
    r4 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fcb00; }
    r2 = _cfg_rd32((r4 + 0x64u));
    _cfg_wr32((r4 + 0x64u), r0);
    r1 = _cfg_rd32((r4 + 0x64u));
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x70u), r0);
    r3 = (~(0x0u));
    _cfg_wr32((r4 + 0x6cu), r2);
    _cfg_wr32((r4 + 0x68u), r3);
    (void)_cfg_sub_f(r1, 0x19u, N, Z, C, V);
    _cfg_wr32((r4 + 0x78u), r0);
    if (!C) { switch (r1) { case 0u: goto L_001fcb00; case 1u: goto L_001fc6f0; case 2u: goto L_001fc7b8; case 3u: goto L_001fcb48; case 4u: goto L_001fcb80; case 5u: goto L_001fcbcc; case 6u: goto L_001fcb00; case 7u: goto L_001fcb00; case 8u: goto L_001fcb00; case 9u: goto L_001fcb00; case 10u: goto L_001fcd1c; case 11u: goto L_001fcfe4; case 12u: goto L_001fd060; case 13u: goto L_001fd194; case 14u: goto L_001fd1d8; case 15u: goto L_001fd200; case 16u: goto L_001fd3f4; case 17u: goto L_001fcb00; case 18u: goto L_001fcb00; case 19u: goto L_001fd404; case 20u: goto L_001fd528; case 21u: goto L_001fd58c; case 22u: goto L_001fd804; case 23u: goto L_001fc704; case 24u: goto L_001fc760; default: break; } }
    goto L_001fcb00;
L_001fc6f0:;
    sp = (sp) + (0x294u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    r1 = 0x0u;
    return __h18_call_001e1f4c(r0, r1, r2, r3);
L_001fc704:;
    r0 = _cfg_rd32((r4 + 0x84u));
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001fc734; }
    r0 = _cfg_rd32((r4 + 0x84u));
    r1 = 0x0u;
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_001fc734:;
    r0 = 0x43427cu;
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x84u), r5);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    _cfg_wr32(r0, r5);
    sp = (sp) + (0x294u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    r1 = 0x1u;
    return __h18_call_001e1f4c(r0, r1, r2, r3);
L_001fc760:;
    r0 = _cfg_rd32((r4 + 0x84u));
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001fc790; }
    r0 = _cfg_rd32((r4 + 0x84u));
    r1 = 0x0u;
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_001fc790:;
    r0 = 0x43427cu;
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x84u), r5);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    _cfg_wr32(r0, r5);
    sp = (sp) + (0x294u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_001f7f00(r0, r1, r2, r3);
L_001fc7b8:;
    r0 = _cfg_rd32((r4 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001fc7dc; }
    r1 = (r4) + (0x4000u);
    r1 = (r1) + (0x4a0u);
    r2 = _cfg_rd32(r1);
    r2 = (r2) | (0x1u);
    _cfg_wr32(r1, r2);
    goto L_001fc7f0;
L_001fc7dc:;
    r0 = (r4) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r2 = _cfg_rd32(r0);
    r2 = (r2) & ~(0x1u);
    _cfg_wr32(r0, r2);
L_001fc7f0:;
    r5 = (r4) + (0xc8u);
    r1 = 0x74u;
    r0 = r5;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r7 = 0x0u;
    _cfg_wr32(r5, r7);
    _cfg_wr32((r5 + 0x4u), r7);
    _cfg_wr32((r5 + 0x8u), r7);
    _cfg_wr32((r5 + 0xcu), r7);
    s[0] = 0x3f800000u;
    _cfg_wr32((r5 + 0x10u), r7);
    _cfg_wr32((r5 + 0x14u), r7);
    _cfg_wr32((r5 + 0x30u), s[0]);
    _cfg_wr32((r5 + 0x34u), s[0]);
    r2 = r7;
    r1 = (r4) + (0xc8u);
    r0 = r4;
    r0 = __h18_call_0027de94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_003bf140(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_003bf1b8(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_00338f30(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_003372e0(r0, r1, r2, r3);
    r6 = (r4) + (0x4000u);
    r6 = (r6) + (0x4a0u);
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { goto L_001fc96c; }
    r0 = (r4) + (0x100u);
    r1 = _cfg_rd16((r0 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fc8a0; }
    r0 = _cfg_rd16s((r0 + 0x1cu));
    r0 = __h18_call_003c8650(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001fc928;
L_001fc8a0:;
    /* nop/hint */
    r0 = __h18_call_002b6e78(r0, r1, r2, r3);
    r5 = (r4) + (0x2c00u);
    r5 = (r5) + (0x328u);
    r1 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001fc904; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001fc8d0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001fc8f0; }
    goto L_001fc8e4;
L_001fc8d0:;
    /* nop/hint */
    r0 = __h18_call_002563d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001fc8ec;
L_001fc8e4:;
    /* nop/hint */
    r0 = __h18_call_00256364(r0, r1, r2, r3);
L_001fc8ec:;
    r0 = __h18_call_0028f134(r0, r1, r2, r3);
L_001fc8f0:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002562e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001fc928;
L_001fc904:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fc96c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001fc920; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001fc96c; }
    goto L_001fc928;
L_001fc920:;
    /* nop/hint */
    r0 = __h18_call_003c88e4(r0, r1, r2, r3);
L_001fc928:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r2 = (r0) + (0x9000u);
    r2 = (r2) + (0x10cu);
    r0 = _cfg_rd16((r2 + 0x46u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fc96c; }
    r5 = (sp) + (0x8u);
    r1 = (sp) + (0xd4u);
    r0 = r4;
    r0 = __h18_call_00337f30(r0, r1, r2, r3);
    r3 = 0x36u;
    r2 = 0x2u;
    r1 = (r5) + (0xccu);
    r0 = r4;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_00256078(r0, r1, r2, r3);
L_001fc96c:;
    r0 = r4;
    r0 = __h18_call_002f3480(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_001f7e1c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_001d24c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x54u));
    /* nop/hint */
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r4; }
    if (Z) { r0 = __h18_call_001a83c8(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x7cu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_001fc9cc; }
    r0 = 0x439ca8u;
    r1 = 0x1u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003ad974(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001fc9dc;
L_001fc9cc:;
    r0 = 0x439ca8u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003ad974(r0, r1, r2, r3);
L_001fc9dc:;
    r0 = r4;
    r0 = __h18_call_001d2744(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_001e2258(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_001f80b0(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0021ad44(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_001d2528(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002959c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = 0x1eu;
    /* nop/hint */
    r0 = __h18_call_0029117c(r0, r1, r2, r3);
    r0 = 0x49dcu;
    r5 = _cfg_rd32((r4 + 0xecu));
    _cfg_wr32((r0 + r4), r5);
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_001fcab8; }
    r0 = _cfg_rd32((r4 + 0xe0u));
    _cfg_logic_f((r0) & (0x40000000u), N, Z);
    if (Z) { goto L_001fca90; }
    r4 = (r4) + (0x4800u);
    r4 = (r4) + (0x1d8u);
    r5 = 0x100003au;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_001fcb00; }
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001fcaec; }
L_001fca7c:;
    r1 = 0x0u;
    r0 = __h18_call_00262bcc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001fcaec;
L_001fca90:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001fcb00; }
    r4 = (r4) + (0x4800u);
    r4 = (r4) + (0x1d8u);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_001fcb00; }
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001fcaec; }
    goto L_001fca7c;
L_001fcab8:;
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_001fcb20; }
    r0 = _cfg_rd32((r4 + 0xe0u));
    _cfg_logic_f((r0) & (0x40000000u), N, Z);
    if (Z) { goto L_001fcb20; }
    r4 = (r4) + (0x4800u);
    r4 = (r4) + (0x1d8u);
    r5 = 0x100003au;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_001fcb00; }
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001fca7c; }
L_001fcaec:;
    r2 = 0xau;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002a0640(r0, r1, r2, r3);
    _cfg_wr32(r4, r5);
L_001fcb00:;
    sp = (sp) + (0x294u);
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
L_001fcb20:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001fcb00; }
    r4 = (r4) + (0x4800u);
    r4 = (r4) + (0x1d8u);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_001fcb00; }
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001fcaec; }
    goto L_001fca7c;
L_001fcb48:;
    r5 = 0x4398d4u;
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x13cu), r0);
    _cfg_wr32((r4 + 0x140u), r0);
    r0 = _cfg_rd32(r5);
    r1 = r4;
    r0 = __h18_call_003c8148(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = r4;
    r0 = __h18_call_003c7eac(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    sp = (sp) + (0x294u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_0027e9d0(r0, r1, r2, r3);
L_001fcb80:;
    r0 = 0x44b4u;
    r3 = 0x2314u;
    r1 = 0x0u;
    r2 = (r0) | (_cfg_asr32(r0, 10u));
    _cfg_wr8((r0 + r4), r1);
    _cfg_wr8((r2 + r4), r1);
    r0 = r4;
    _cfg_wr32((r3 + r4), r1);
    r0 = __h18_call_00336a64(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x50u));
    /* nop/hint */
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r4; }
    if (Z) { r0 = __h18_call_001e2144(r0, r1, r2, r3); }
    sp = (sp) + (0x294u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_00207e04(r0, r1, r2, r3);
L_001fcbcc:;
    r10 = (r4) + (0x4000u);
    r10 = (r10) + (0x4a0u);
    r0 = r4;
    r1 = _cfg_rd32(r10);
    _cfg_logic_f((r1) & (0x200u), N, Z);
    if (!Z) { goto L_001fcb00; }
    r1 = 0x4u;
    r8 = (r0) + (0x1c00u);
    r4 = r1;
    r11 = 0x1u;
    r9 = 0x0u;
    r6 = (r0) + (0x1fc0u);
    r8 = (r8) + (0x298u);
    r7 = (r1) + (0x32u);
L_001fcc04:;
    r0 = _cfg_rd32(r6);
    r1 = (r4) + ((r4 << 4u));
    r1 = (r1) + ((r4 << 6u));
    r5 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_001fcce4; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_001fcce4; }
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_001fcce4; }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd32(r8);
    r2 = (r0) + ((r0 << 2u));
    r0 = (r2) + ((r0 << 6u));
    r0 = (r1) + ((r0 << 2u));
    _cfg_wr32((sp + 0x54u), r0);
    r1 = 0xfu;
    r0 = 0x5u;
    r0 = __h18_call_00256020(r0, r1, r2, r3);
    r5 = (r5) + (0x100u);
    r1 = r0;
    r3 = _cfg_rd16s((r5 + 0xb6u));
    r0 = 0x51eb851fu;
    _cfg_wr32((sp + 0x44u), r11);
    _cfg_wr32((sp + 0x48u), r11);
    r1 = (r3) * (r1);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r0)) * static_cast<s64>(static_cast<s32>(r1))); r12 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r0 = (sp) + (0x4cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = (sp) + (0x38u);
    _cfg_wr32((sp + 0x34u), r9);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = (sp) + (0x20u);
    _cfg_wr32((sp + 0x40u), r9);
    _cfg_wr32((sp + 0x28u), r9);
    _cfg_wr32((sp + 0x2cu), r9);
    _cfg_wr32((sp + 0x30u), r9);
    _cfg_wr32((sp + 0x14u), r9);
    _cfg_wr32((sp + 0x18u), r9);
    _cfg_wr32((sp + 0x1cu), r9);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r11);
    }
    r12 = _cfg_asr32(r1, 5u);
    r5 = _cfg_rd16s((r5 + 0xb4u));
    r1 = (r12) - (_cfg_asr32(r1, 31u));
    r12 = (~(0x0u));
    _cfg_wr32((sp + 0x10u), r3);
    r3 = 0x0u;
    _cfg_wr32((sp + 0x4u), r12);
    _cfg_wr32(sp, r1);
    r2 = _cfg_rd32((sp + 0x54u));
    r1 = r3;
    r0 = r3;
    _cfg_wr32((sp + 0xcu), r5);
    _cfg_wr32((sp + 0x8u), r12);
    r0 = __h18_call_002553ec(r0, r1, r2, r3);
L_001fcce4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r7, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001fcc04; }
    r1 = 0x1u;
    r0 = 0x8u;
    r0 = __h18_call_0027de38(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_001fcb00; }
    sp = (sp) + (0x294u);
    r1 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    r0 = 0x3u;
    return __h18_call_0029c0fc(r0, r1, r2, r3);
L_001fcd1c:;
    r8 = (r4) + (0x4000u);
    r8 = (r8) + (0x4a0u);
    r10 = r4;
    r0 = _cfg_rd32(r8);
    r7 = (r10) + (0x4900u);
    r2 = 0x0u;
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { r0 = 0x4u; }
    if (!Z) { r1 = 0x32u; }
    if (Z) { r0 = 0x0u; }
    if (Z) { r1 = 0x4u; }
    r3 = (r0) + (r1);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    r11 = r2;
    _cfg_wr16((r7 + 0x68u), r2);
    if (Z || (N != V)) { goto L_001fcdc0; }
    r1 = 0x1fc0u;
    r4 = 0x284u;
    r1 = _cfg_rd32((r1 + r10));
L_001fcd68:;
    r2 = (r0) + ((r0 << 4u));
    r12 = (r2) + ((r0 << 6u));
    r2 = _cfg_rd32((r1 + (r12 << 3u)));
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_001fcdb4; }
    _cfg_logic_f((r2) & (0x40u), N, Z);
    if (!Z) { goto L_001fcdb4; }
    _cfg_logic_f((r2) & (0xeu), N, Z);
    if (!Z) { r2 = _cfg_rd16((r7 + 0x68u)); }
    if (!Z) { r2 = (r2) + (0x1u); }
    if (!Z) { goto L_001fcdb0; }
    r2 = (r4) + ((r12 << 3u));
    r5 = 0x0u;
    r2 = _cfg_rd32((r1 + r2));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r5 = _cfg_rd16((r2 + 0x22u)); }
    r2 = _cfg_rd16((r7 + 0x68u));
    r2 = (r2) + (r5);
L_001fcdb0:;
    _cfg_wr16((r7 + 0x68u), r2);
L_001fcdb4:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001fcd68; }
L_001fcdc0:;
    r0 = _cfg_rd16s((r7 + 0x68u));
    _cfg_wr16((r7 + 0x6cu), r0);
    _cfg_wr16((r7 + 0x6au), r0);
    _cfg_wr16((r7 + 0x6eu), r0);
    r1 = _cfg_rd32((r10 + 0x7cu));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_001fcdf4; }
    r1 = _cfg_rd32(r8);
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (!Z) { goto L_001fcdf4; }
    _cfg_wr16((r7 + 0x6cu), r0);
    _cfg_wr16((r7 + 0x6au), r0);
    _cfg_wr16((r7 + 0x6eu), r0);
L_001fcdf4:;
    _cfg_wr16((r7 + 0x70u), r0);
    r0 = _cfg_rd16((r7 + 0x6cu));
    _cfg_wr16((r7 + 0x72u), r0);
    r0 = _cfg_rd32(r8);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { r4 = 0x4u; }
    if (Z) { r4 = 0x0u; }
    if (!Z) { r0 = 0x32u; }
    if (Z) { r0 = 0x4u; }
    r5 = r4;
    r6 = (r4) + (r0);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (Z || (N != V)) { goto L_001fceac; }
L_001fce28:;
    r2 = 0x0u;
    r1 = 0x12u;
    r0 = r5;
    r0 = __h18_call_002553c0(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x13u;
    r0 = r5;
    r0 = __h18_call_002553c0(r0, r1, r2, r3);
    r1 = 0x1bu;
    r0 = r5;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001fce74; }
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x1bu;
    r0 = r5;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
L_001fce74:;
    r1 = 0x1cu;
    r0 = r5;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001fcea0; }
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x1cu;
    r0 = r5;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
L_001fcea0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001fce28; }
L_001fceac:;
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { r9 = (r10) + (0x1fc0u); }
    if (Z || (N != V)) { goto L_001fcf1c; }
L_001fceb8:;
    r0 = _cfg_rd32(r9);
    r1 = (r4) + ((r4 << 4u));
    r1 = (r1) + ((r4 << 6u));
    r5 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_001fcf10; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_001fcf10; }
    r0 = _cfg_rd16s((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001fcf10; }
    r1 = 0xdu;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001fcf10; }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0xdu;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
L_001fcf10:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001fceb8; }
L_001fcf1c:;
    r0 = 0x0u;
    _cfg_wr32((r10 + 0x88u), r0);
    r0 = _cfg_rd32(r8);
    _cfg_logic_f((r0) & (0x200000u), N, Z);
    if (Z) { goto L_001fcfd0; }
    r1 = _cfg_rd32(r8);
    r1 = (r1) & ~(0x200000u);
    _cfg_wr32(r8, r1);
L_001fcf3c:;
    r0 = _cfg_rd32(r8);
    r1 = 0x0u;
    r2 = (r0) & (0x4u);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    r4 = (r2 >> 2u);
    if (Z) { goto L_001fcf68; }
    r10 = (r10) + (0x4400u);
    r10 = (r10) + (0xb4u);
    r2 = _cfg_rd8(r10);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
L_001fcf68:;
    r0 = (r0) & (0x10u);
    _cfg_wr32(sp, r1);
    r0 = (r0 >> 4u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd16((r7 + 0x68u));
    r5 = 0x439ca8u;
    r1 = r4;
    r0 = (r0) + (r11);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r11)));
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003ae354(r0, r1, r2, r3);
    r1 = _cfg_rd32(r8);
    r1 = (r1) | (0x10u);
    _cfg_logic_f((r1) & (0x4000u), N, Z);
    _cfg_wr32(r8, r1);
    if (Z) { goto L_001fcb00; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001fcb00; }
    r1 = (r1) & ~(0x4000u);
    r1 = (r1) | (0x8000u);
    _cfg_wr32(r8, r1);
    r0 = _cfg_rd32(r5);
    sp = (sp) + (0x294u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_003ae550(r0, r1, r2, r3);
L_001fcfd0:;
    r0 = r10;
    r0 = __h18_call_00255198(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001fcf3c;
L_001fcfe4:;
    r5 = 0x435d48u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001fcb00; }
    r4 = (r4) + (0x4000u);
    r4 = (r4) + (0x4a0u);
    r3 = 0x0u;
    r0 = _cfg_rd32(r4);
    r2 = (~(0x0u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_001fd038; }
    r0 = _cfg_rd32(r5);
    r1 = 0x2u;
    r0 = __h18_call_0027e668(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001fd050; }
    sp = (sp) + (0x294u);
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
L_001fd038:;
    r0 = _cfg_rd32(r5);
    r1 = 0x1u;
    r0 = __h18_call_0027e668(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001fcb00; }
L_001fd050:;
    r0 = _cfg_rd32(r5);
    sp = (sp) + (0x294u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_0027e5fc(r0, r1, r2, r3);
L_001fd060:;
    r0 = 0x49c0u;
    r1 = (r4) + (0x4000u);
    r2 = 0xffu;
    r1 = (r1) + (0x4a0u);
    _cfg_wr32((r0 + r4), r2);
    r2 = _cfg_rd32(r1);
    r6 = (~(0x0u));
    r0 = r4;
    r2 = (r2) & ~(0x1000000u);
    _cfg_wr32(r1, r2);
    r0 = __h18_call_0027e108(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001fcb00; }
    r5 = (r4) + (0x2f00u);
    r0 = _cfg_rd16s((r5 + 0x1eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001fd0bc; }
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x2f00u);
    r0 = _cfg_rd16s((r0 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001fd120; }
L_001fd0bc:;
    r0 = 0x0u;
    r12 = 0xcu;
    r2 = (r4) + (0x1fc0u);
L_001fd0c8:;
    r1 = (r4) + ((r0 << 1u));
    r3 = (r1) + (0x2f00u);
    r1 = _cfg_rd16s((r3 + 0x6u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001fd100; }
    r7 = _cfg_rd32(r2);
    r8 = (r1) + ((r1 << 4u));
    r1 = (r8) + ((r1 << 6u));
    r1 = _cfg_rd32((r7 + (r1 << 3u)));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_001fd0fc; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { goto L_001fd100; }
L_001fd0fc:;
    _cfg_wr16((r3 + 0x6u), r6);
L_001fd100:;
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    if (!Z) { goto L_001fd0c8; }
    r0 = r4;
    r0 = __h18_call_00255108(r0, r1, r2, r3);
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0025508c(r0, r1, r2, r3);
L_001fd120:;
    r0 = _cfg_rd16s((r5 + 0x1eu));
    r2 = 0x2f06u;
    r1 = 0x0u;
    r3 = 0x4u;
    r0 = (r4) + ((r0 << 1u));
    r12 = 0x8u;
    r2 = _cfg_rd16s((r0 + r2));
    r0 = (r4) + (0x2000u);
    r6 = 0xcu;
    r4 = _cfg_rd32((r0 + 0x310u));
    r5 = _cfg_rd32((r0 + 0x314u));
    _cfg_wr32((r4 + (r5 << 4u)), r1);
    r5 = _cfg_rd32((r0 + 0x314u));
    r4 = _cfg_rd32((r0 + 0x310u));
    r3 = (r3) + ((r5 << 4u));
    _cfg_wr32((r4 + r3), r2);
    r2 = (r0) + (0x310u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r3 = (r12) + ((r3 << 4u));
    _cfg_wr32((r2 + r3), r1);
    r2 = (r0) + (0x310u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r3 = (r6) + ((r3 << 4u));
    _cfg_wr32((r2 + r3), r1);
    r1 = _cfg_rd32((r0 + 0x314u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x314u), r1);
    sp = (sp) + (0x294u);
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
L_001fd194:;
    r1 = (sp) + (0x8u);
    r0 = r4;
    r0 = __h18_call_0033b5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    r5 = (sp) + (0x8u);
    _cfg_wr32(sp, r0);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = r4;
    r0 = __h18_call_001f7ca0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    /* nop/hint */
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = r4; }
    if (Z) { r0 = __h18_call_002e8294(r0, r1, r2, r3); }
    sp = (sp) + (0x294u);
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
L_001fd1d8:;
    r1 = 0x0u;
    r0 = r4;
    _cfg_wr32((r4 + 0x88u), r1);
    r0 = __h18_call_00255198(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0xcu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x68u), r1); }
    sp = (sp) + (0x294u);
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
L_001fd200:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001fd2a4; }
    r0 = __h18_call_002904d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001fd26c; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00287afc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_001fd26c; }
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r1 = 0x608u;
    r1 = _cfg_rd16((r1 + r0));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { r1 = _cfg_rd16((r0 + 0x46u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001fd26c; }
    r1 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_001fd280; }
    r0 = _cfg_rd16((r0 + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fd280; }
L_001fd26c:;
    r0 = 0x1fc6u;
    r0 = _cfg_rd16((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fd28c; }
    goto L_001fd2a4;
L_001fd280:;
    r0 = 0x3u;
    _cfg_wr32((r4 + 0x88u), r0);
    goto L_001fd2a4;
L_001fd28c:;
    r0 = 0x44a0u;
    r0 = _cfg_rd32((r0 + r4));
    _cfg_logic_f((r0) & (0x10000u), N, Z);
    if (!Z) { r0 = 0x5u; }
    if (Z) { r0 = 0x1u; }
    _cfg_wr32((r4 + 0x88u), r0);
L_001fd2a4:;
    r0 = 0x1fc0u;
    r0 = _cfg_rd32((r0 + r4));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_001fd2d0; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_001fd2d0; }
    r1 = 0x1b4u;
    r1 = _cfg_rd16s((r1 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001fd344; }
L_001fd2d0:;
    r1 = _cfg_rd32((r0 + 0x288u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_001fd2f4; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_001fd2f4; }
    r1 = 0x43cu;
    r1 = _cfg_rd16s((r1 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001fd344; }
L_001fd2f4:;
    r1 = _cfg_rd32((r0 + 0x510u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_001fd318; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_001fd318; }
    r1 = 0x6c4u;
    r1 = _cfg_rd16s((r1 + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001fd344; }
L_001fd318:;
    r1 = _cfg_rd32((r0 + 0x798u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_001fd33c; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_001fd33c; }
    r0 = (r0) + (0x900u);
    r0 = _cfg_rd16s((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001fd344; }
L_001fd33c:;
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x88u), r0);
L_001fd344:;
    r0 = r4;
    r0 = __h18_call_0027e108(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001fcb00; }
    r0 = _cfg_rd32((r4 + 0xbcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001fd3ac; }
    r1 = (r4) + (0x4900u);
    r2 = _cfg_rd16((r1 + 0x6cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd16((r1 + 0x6eu)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { r1 = _cfg_rd32((r4 + 0xb8u)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001fd3ac; }
    r1 = 0x1fc6u;
    r1 = _cfg_rd16s((r1 + r4));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001fd3ac; }
    r1 = 0x44b5u;
    r0 = (r0) - (0x1u);
    r1 = _cfg_rd8((r1 + r4));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0xdu; }
    if (Z || (N != V)) { _cfg_wr32((r4 + 0x88u), r0); }
L_001fd3ac:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0xau, N, Z, C, V); }
    if (!Z) { goto L_001fcb00; }
    r0 = __h18_call_003bf2cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001fcb00; }
    r0 = (r4) + (0x4400u);
    r0 = (r0) + (0xb7u);
    r2 = 0x6u;
    r1 = _cfg_rd8(r0);
    r1 = (r1) + (0x1u);
    _cfg_wr8(r0, r1);
    _cfg_wr32((r4 + 0x88u), r2);
    sp = (sp) + (0x294u);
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
L_001fd3f4:;
    sp = (sp) + (0x294u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_00308d20(r0, r1, r2, r3);
L_001fd404:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001fcb00; case 1u: goto L_001fd4e0; case 2u: goto L_001fcb00; case 3u: goto L_001fd438; case 4u: goto L_001fcb00; case 5u: goto L_001fcb00; case 6u: goto L_001fcb00; case 7u: goto L_001fcb00; case 8u: goto L_001fcb00; default: break; } }
    goto L_001fd4e0;
L_001fd438:;
    r8 = r4;
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fcb00; }
    r0 = ((r4) & 0xFFFFu);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001fcb00; }
    r1 = 0x60u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = ((r4) & 0xFFFFu);
    /* nop/hint */
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r1 = r0;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = (sp) + (0x8u);
    r0 = 0xdu;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = 0x2230u;
    r2 = 0x0u;
    r3 = 0x6u;
    r1 = r2;
    r0 = _cfg_rd32((r0 + r8));
    r0 = __h18_call_0025506c(r0, r1, r2, r3);
    r0 = (r8) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r2 = _cfg_rd32(r0);
    r2 = (r2) | (0x100000u);
    _cfg_wr32(r0, r2);
    r0 = 0x90u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    sp = (sp) + (0x294u);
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
L_001fd4e0:;
    r4 = 0x435d48u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001fcb00; }
    r0 = _cfg_rd32(r4);
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x8u;
    r0 = __h18_call_0027e668(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001fcb00; }
    r0 = _cfg_rd32(r4);
    sp = (sp) + (0x294u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_0027e5fc(r0, r1, r2, r3);
L_001fd528:;
    r0 = 0xfu;
    r0 = __h18_call_0029c650(r0, r1, r2, r3);
    r0 = 0x435d18u;
    r1 = r4;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003d9e10(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00295e74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_00295e48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x24u));
    /* nop/hint */
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001fd57c; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_001fd57c:;
    sp = (sp) + (0x294u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_0021ae48(r0, r1, r2, r3);
L_001fd58c:;
    r0 = 0x0u;
    r2 = (r4) + (0x1fc0u);
L_001fd594:;
    r3 = (r0) + ((r0 << 4u));
    r1 = _cfg_rd32(r2);
    r3 = (r3) + ((r0 << 6u));
    { u32 _a = (r1 + (r3 << 3u)); u32 _wb = (r1 + (r3 << 3u)); r3 = _cfg_rd32(_a); r1 = _wb; }
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (Z) { goto L_001fd610; }
    _cfg_logic_f((r3) & (0x40u), N, Z);
    if (!Z) { goto L_001fd610; }
    r3 = _cfg_rd32((r1 + 0x278u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fd5e4; }
    r12 = 0x1b6u;
    r3 = _cfg_rd16s((r3 + 0x1cu));
    _cfg_wr16((r12 + r1), r3);
    r1 = _cfg_rd32((r1 + 0x278u));
    r12 = _cfg_rd16s((r1 + 0x2au));
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (Z || (N != V)) { r3 = r12; }
    _cfg_wr16((r1 + 0x2au), r3);
    goto L_001fd610;
L_001fd5e4:;
    r3 = _cfg_rd32((r1 + 0x27cu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fd610; }
    r12 = 0x1b6u;
    r3 = _cfg_rd16s((r3 + 0xeu));
    _cfg_wr16((r12 + r1), r3);
    r12 = _cfg_rd32((r1 + 0x27cu));
    r1 = _cfg_rd16s((r12 + 0x2au));
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (Z || (N != V)) { r3 = r1; }
    _cfg_wr16((r12 + 0x2au), r3);
L_001fd610:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N != V) { goto L_001fd594; }
    r7 = (r4) + (0x4000u);
    r7 = (r7) + (0x4a0u);
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (Z) { r0 = r4; }
    if (Z) { r0 = __h18_call_0033a8a4(r0, r1, r2, r3); }
    r5 = 0x0u;
L_001fd638:;
    r6 = (r4) + ((r5 << 2u));
    r6 = (r6) + (0x4400u);
    r6 = (r6) + (0x5cu);
    r0 = _cfg_rd16s(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001fd690; }
    r0 = _cfg_rd16((r6 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fd690; }
    r0 = _cfg_rd16(r6);
    r0 = __h18_call_002227fc(r0, r1, r2, r3);
    r2 = _cfg_rd16((r6 + 0x2u));
    r1 = r0;
    r0 = _cfg_rd16(r6);
    r1 = (r1) + (r2);
    r0 = __h18_call_00223a34(r0, r1, r2, r3);
    r1 = _cfg_rd16((r6 + 0x2u));
    r0 = _cfg_rd16(r6);
    r0 = __h18_call_00348e68(r0, r1, r2, r3);
    r0 = _cfg_rd16(r6);
    r1 = 0x1u;
    r0 = __h18_call_001dd9f4(r0, r1, r2, r3);
L_001fd690:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x10u, N, Z, C, V);
    if (N != V) { goto L_001fd638; }
    r0 = 0x44a8u;
    r0 = _cfg_rd32((r0 + r4));
    _cfg_logic_f((r0) & (0x10000000u), N, Z);
    if (Z) { goto L_001fd6c0; }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x1a8u), r0);
    _cfg_wr32((r4 + 0x1acu), r0);
    _cfg_wr32((r4 + 0x1b4u), r0);
    _cfg_wr32((r4 + 0x1b8u), r0);
L_001fd6c0:;
    r1 = 0x44acu;
    r0 = 0x0u;
    r8 = (r4) + (0x2000u);
    r2 = _cfg_rd32((r1 + r4));
    r1 = (r2) & (0x8u);
    r1 = (r1) | (r0); _cfg_logic_f(r1, N, Z);
    if (!Z) { r1 = 0x1u; }
    if (!Z) { _cfg_wr8((r4 + 0x1b0u), r1); }
    r1 = (r2) & (0x10u);
    r1 = (r1) | (r0); _cfg_logic_f(r1, N, Z);
    if (!Z) { r1 = 0x1u; }
    if (!Z) { _cfg_wr8((r4 + 0x1b1u), r1); }
    r1 = _cfg_rd32((r8 + 0x26cu));
    _cfg_wr32((r4 + 0x1b8u), r1);
    r1 = _cfg_rd32((r4 + 0x1a4u));
    r2 = _cfg_rd32((r8 + 0x2a4u));
    r1 = (r1) + (r2);
    _cfg_wr32((r4 + 0x1a4u), r1);
    r5 = _cfg_rd32((r8 + 0x2a0u));
L_001fd70c:;
    r1 = (r4) + ((r5 << 2u));
    r1 = (r1) + (0x2000u);
    r2 = _cfg_rd32((r1 + 0x270u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x1u; }
    if (!Z) { r2 = 0x0u; }
    if (Z) { goto L_001fd778; }
L_001fd728:;
    r3 = (r4) + ((r2 << 2u));
    r12 = _cfg_rd32((r3 + 0x174u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r9 = _cfg_rd32((r1 + 0x270u)); }
    if (!Z) { (void)_cfg_sub_f(r12, r9, N, Z, C, V); }
    if (!Z) { goto L_001fd764; }
    r12 = _cfg_rd32((r1 + 0x270u));
    r6 = 0x0u;
    _cfg_wr32((r3 + 0x174u), r12);
    r12 = _cfg_rd32((r3 + 0x18cu));
    r9 = _cfg_rd32((r1 + 0x288u));
    r12 = (r12) + (r9);
    _cfg_wr32((r3 + 0x18cu), r12);
    _cfg_wr32((r1 + 0x270u), r0);
    _cfg_wr32((r1 + 0x288u), r0);
L_001fd764:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x6u, N, Z, C, V);
    if (N != V) { goto L_001fd728; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001fd790; }
L_001fd778:;
    r1 = _cfg_rd32((r8 + 0x2a0u));
    r5 = (r5) - (0x1u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r5 = 0x5u; }
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_001fd70c; }
L_001fd790:;
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { goto L_001fcb00; }
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001fcb00; case 1u: goto L_001fd7dc; case 2u: goto L_001fcb00; case 3u: goto L_001fd7dc; case 4u: goto L_001fd7dc; case 5u: goto L_001fd7dc; case 6u: goto L_001fcb00; case 7u: goto L_001fcb00; case 8u: goto L_001fcb00; case 9u: goto L_001fcb00; case 10u: goto L_001fd7dc; case 11u: goto L_001fd7dc; default: break; } }
    goto L_001fcb00;
L_001fd7dc:;
    r0 = _cfg_rd32((r4 + 0xe0u));
    _cfg_logic_f((r0) & (0x800000u), N, Z);
    if (!Z) { goto L_001fcb00; }
    r0 = __h18_call_003c04bc(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_001f81ec(r0, r1, r2, r3);
    sp = (sp) + (0x294u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_0020835c(r0, r1, r2, r3);
L_001fd804:;
    r0 = _cfg_rd8((r4 + 0xf7u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001fd8dc; case 1u: goto L_001fd828; case 2u: goto L_001fd8a8; case 3u: goto L_001fcb00; case 4u: goto L_001fd8d0; default: break; } }
    goto L_001fd8dc;
L_001fd828:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001fd8dc; }
    r6 = (r4) + (0x4800u);
    r6 = (r6) + (0x244u);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fd854; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(r6, r1);
L_001fd854:;
    r5 = (r4) + (0x4800u);
    r5 = (r5) + (0x248u);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fd874; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_001fd874:;
    r4 = (r4) + (0x4800u);
    r4 = (r4) + (0x24cu);
    r0 = 0x0u;
    r2 = r0;
    _cfg_wr32(r4, r0);
    r0 = 0x400b98u;
    r1 = r6;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r4, r0);
    sp = (sp) + (0x294u);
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
L_001fd8a8:;
    r2 = (~(0x0u));
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    sp = (sp) + (0x294u);
    r2 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    r1 = 0xau;
    r0 = 0x1u;
    return __h18_call_0029c660(r0, r1, r2, r3);
L_001fd8d0:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001fcb00; }
L_001fd8dc:;
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    sp = (sp) + (0x294u);
    r2 = 0xffu;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    r1 = 0xau;
    r0 = 0x1u;
    return __h18_call_0029c660(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// Exact ARMv6K span [0x001D3D40, 0x001D9538), including the jump table
// and every in-function literal/data pool.
// DECOMP_FUNC(0x001d3d40, 22520)
extern "C" u32 __h18_lift_001d3d40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("FlowScript_ExecuteOpcode");
extern "C" u32 __h18_lift_001d3d40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[456];
    _cfg_zero_sp(sp_buf, 456u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 456));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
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
    r0 = 0x447060u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x144u);
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001d3ef8; case 1u: goto L_001d42fc; case 2u: goto L_001d4304; case 3u: goto L_001d43d0; case 4u: goto L_001d44a0; case 5u: goto L_001d4574; case 6u: goto L_001d4598; case 7u: goto L_001d45b8; case 8u: goto L_001d45d8; case 9u: goto L_001d4678; case 10u: goto L_001d49b4; case 11u: goto L_001d4ca8; case 12u: goto L_001d5a68; case 13u: goto L_001d5bc8; case 14u: goto L_001d5e10; case 15u: goto L_001d5e64; case 16u: goto L_001d5ecc; case 17u: goto L_001d60f8; case 18u: goto L_001d6170; case 19u: goto L_001d6238; case 20u: goto L_001d625c; case 21u: goto L_001d62e0; case 22u: goto L_001d8d28; case 23u: goto L_001d8d28; case 24u: goto L_001d8d28; case 25u: goto L_001d8d28; case 26u: goto L_001d8d28; case 27u: goto L_001d8d28; case 28u: goto L_001d8d28; case 29u: goto L_001d66e0; case 30u: goto L_001d67e4; case 31u: goto L_001d689c; case 32u: goto L_001d6938; case 33u: goto L_001d69f0; case 34u: goto L_001d6a88; case 35u: goto L_001d6398; case 36u: goto L_001d6450; case 37u: goto L_001d6514; case 38u: goto L_001d6594; case 39u: goto L_001d6654; case 40u: goto L_001d6b78; case 41u: goto L_001d6bec; case 42u: goto L_001d6cc0; case 43u: goto L_001d6d10; case 44u: goto L_001d6d38; case 45u: goto L_001d6ecc; case 46u: goto L_001d6fb0; case 47u: goto L_001d7024; case 48u: goto L_001d70b8; case 49u: goto L_001d7148; case 50u: goto L_001d71c4; case 51u: goto L_001d7290; case 52u: goto L_001d7370; case 53u: goto L_001d73c8; case 54u: goto L_001d74b8; case 55u: goto L_001d750c; case 56u: goto L_001d75f4; case 57u: goto L_001d7674; case 58u: goto L_001d76c4; case 59u: goto L_001d7710; case 60u: goto L_001d7780; case 61u: goto L_001d789c; case 62u: goto L_001d7968; case 63u: goto L_001d82a4; case 64u: goto L_001d7a34; case 65u: goto L_001d7a6c; case 66u: goto L_001d7b48; case 67u: goto L_001d7c04; case 68u: goto L_001d8968; case 69u: goto L_001d7c2c; case 70u: goto L_001d7c44; case 71u: goto L_001d7da8; case 72u: goto L_001d7ee8; case 73u: goto L_001d7f2c; case 74u: goto L_001d80fc; case 75u: goto L_001d81e4; case 76u: goto L_001d82a4; case 77u: goto L_001d82c4; case 78u: goto L_001d8308; case 79u: goto L_001d83dc; case 80u: goto L_001d8490; case 81u: goto L_001d8968; case 82u: goto L_001d84ac; case 83u: goto L_001d84c4; case 84u: goto L_001d85b4; case 85u: goto L_001d86d4; case 86u: goto L_001d871c; case 87u: goto L_001d8818; case 88u: goto L_001d88d8; case 89u: goto L_001d88ec; case 90u: goto L_001d8968; case 91u: goto L_001d8988; case 92u: goto L_001d89a0; case 93u: goto L_001d8a54; case 94u: goto L_001d8ac4; case 95u: goto L_001d8b30; case 96u: goto L_001d8b5c; case 97u: goto L_001d8d0c; case 98u: goto L_001d8dfc; default: break; } }
    goto L_001d8d28;
L_001d3ef8:;
    r7 = 0x49f91cu;
    r9 = 0x1u;
    r10 = 0x0u;
    _cfg_wr8((r7 + 0x24u), r9);
    _cfg_wr8((r7 + 0x25u), r9);
    _cfg_wr8((r7 + 0x284u), r10);
    r0 = __h18_call_002819f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = 0x1u;
    r0 = __h18_call_0018aba8(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x99au), r10);
    _cfg_wr8((r6 + 0x792u), r10);
    _cfg_wr8((r4 + 0x14u), r9);
    _cfg_wr8((r4 + 0x998u), r10);
    s[0] = 0x44160000u;
    s[1] = 0x41a00000u;
    r1 = (r7) + (0x254u);
    _cfg_wr8((r4 + 0x999u), r10);
    r0 = 0x3cu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r11 = 0x2u;
    _cfg_wr32((r7 + 0x25cu), r0);
    r0 = (r7) + (0x0u);
    _cfg_wr32((r7 + 0x14u), r11);
    r0 = _cfg_rd8((r0 + 0x2f8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d414c; }
    r0 = _cfg_rd32((r7 + 0x2fcu));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N != V) { goto L_001d414c; }
    r5 = 0x0u;
    r8 = r5;
    r0 = __h18_call_0027dbfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001d3fa4; case 1u: goto L_001d4030; case 2u: goto L_001d4060; case 3u: goto L_001d3fa4; case 4u: goto L_001d4078; case 5u: goto L_001d4040; case 6u: goto L_001d4080; default: break; } }
    goto L_001d4094;
L_001d3fa4:;
    /* nop/hint */
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d3fc4; }
    r0 = __h18_call_00287afc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x994u), r9); }
L_001d3fc4:;
    r0 = _cfg_rd16((r6 + 0x22u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d3ff0; }
    r0 = __h18_call_0027dbd8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d4010; }
    r2 = 0x1u;
    r0 = _cfg_rd16s((r6 + 0x22u));
    r1 = r2;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_001d3ff0:;
    r0 = 0x0u;
    r0 = __h18_call_0027dd94(r0, r1, r2, r3);
    r8 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_001fb2fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x999u), r9); }
    goto L_001d4094;
L_001d4010:;
    /* nop/hint */
    r0 = __h18_call_0027dbb8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027db78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d3ff0;
L_001d4030:;
    /* nop/hint */
    r0 = __h18_call_0027db38(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x990u), r9); }
L_001d4040:;
    r0 = 0x1u;
    r0 = __h18_call_00285f14(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0027dd94(r0, r1, r2, r3);
    r5 = 0x1u;
    _cfg_wr32((r7 + 0x280u), r10);
    goto L_001d4094;
L_001d4060:;
    r5 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_0027dd94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d4094;
L_001d4078:;
    _cfg_wr32((r4 + 0x994u), r11);
    goto L_001d4094;
L_001d4080:;
    r0 = 0x2u;
    r0 = __h18_call_00285f14(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0027dd94(r0, r1, r2, r3);
L_001d4094:;
    _cfg_wr16((r6 + 0x22u), r10);
    r0 = __h18_call_00287a68(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x1u; }
    if (!Z) { goto L_001d40b0; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d40cc; }
L_001d40b0:;
    _cfg_wr8((r7 + 0x145u), r10);
    _cfg_wr8((r7 + 0xacu), r10);
    r0 = __h18_call_0027de00(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0027db24(r0, r1, r2, r3);
    _cfg_wr8((r7 + 0xfeu), r10);
L_001d40cc:;
    r0 = _cfg_rd32((r7 + 0x2fcu));
    r1 = (r7) + (0x30cu);
    _cfg_wr32((r4 + 0x40u), r0);
    _cfg_wr32(r7, r0);
    r0 = _cfg_rd32((r7 + 0x300u));
    _cfg_wr32((r4 + 0x48u), r0);
    _cfg_wr32((r7 + 0x4u), r0);
    r0 = _cfg_rd32((r7 + 0x304u));
    _cfg_wr32((r7 + 0x8u), r0);
    r0 = 0x447e88u;
    r2 = _cfg_rd32((r7 + 0x308u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x20u);
    _cfg_wr32((r0 + 0x1cu), r2);
    _cfg_wr32((r0 + 0x28u), r2);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r5 = (r0) + (0x2cu);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = _cfg_rd32((r7 + 0x314u));
    _cfg_wr32((r0 + 0x4cu), r1);
    _cfg_wr32((r0 + 0x50u), r1);
    r0 = 0x49fd14u;
    _cfg_wr8((r7 + 0x2f8u), r10);
    _cfg_wr32(r0, r10);
    r0 = __h18_call_0027db00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r11);
    /* nop/hint */
    r0 = __h18_call_0027d830(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d8d28;
L_001d414c:;
    r0 = 0x49fd14u;
    r1 = _cfg_rd32(r0);
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d42ec; }
    _cfg_wr32((r7 + 0x280u), r10);
    _cfg_wr32((r4 + 0x40u), r1);
    _cfg_wr32(r7, r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0x48u), r1);
    _cfg_wr32((r7 + 0x4u), r1);
    r1 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r7 + 0x8u), r1);
    r2 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_add_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d424c; }
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x48u));
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d4218; }
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0x4u));
    r1 = r0;
    r0 = 0x447e88u;
    s[0] = r2;
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x1cu), s[0]);
    r2 = _cfg_rd16s((r1 + 0x6u));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    r2 = _cfg_rd16s((r1 + 0x8u));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x24u), s[0]);
    { u32 _a = (r0 + 0x1cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x28u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r0 + 0x30u), s[0]);
    r2 = _cfg_rd16s((r1 + 0xau));
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r0 + 0x4cu), s[0]);
    _cfg_wr32((r0 + 0x50u), s[0]);
    r0 = _cfg_rd16s((r1 + 0xau));
    r1 = 0x4474f4u;
    s[0] = r0;
    r1 = _cfg_rd32(r1);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x18u), s[0]);
L_001d4218:;
    /* nop/hint */
    r0 = __h18_call_0027db00(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x990u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d42d8; }
    goto L_001d4284;
L_001d424c:;
    r1 = 0x447e88u;
    r2 = _cfg_rd32((r0 + 0x10u));
    r1 = _cfg_rd32(r1);
    _cfg_wr32((r1 + 0x1cu), r2);
    r2 = _cfg_rd32((r0 + 0x14u));
    _cfg_wr32((r1 + 0x20u), r2);
    r0 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r1 + 0x24u), r0);
    { u32 _a = (r1 + 0x1cu); u32 _wb = (r1 + 0x1cu); r0 = _cfg_rd32(_a); r1 = _wb; }
    { u32 _a = (r1 + 0x8u); u32 _wb = (r1 + 0x8u); r3 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    _cfg_wr8((r4 + 0x14u), r10);
    goto L_001d4218;
L_001d4284:;
    r0 = _cfg_rd32((r4 + 0x994u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d42d8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001d42d8; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x145u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d42d8; }
    r0 = _cfg_rd8((r7 + 0xfeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d42d8; }
    r0 = 0x529u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d42d8; }
    r0 = _cfg_rd32((r4 + 0x40u));
    r0 = __h18_call_002c8630(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x998u), r9); }
L_001d42d8:;
    _cfg_wr32((r4 + 0xcu), r11);
    r0 = __h18_call_0027d830(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d8d28;
L_001d42ec:;
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr16((r4 + 0x4eu), r9);
    r0 = (r0) + (0x1u);
    goto L_001d43c8;
L_001d42fc:;
    r0 = 0x2u;
    goto L_001d43c8;
L_001d4304:;
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x48u));
    r0 = __h18_call_0021bb08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002f364c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = (0x1d4328u) + (0x3d0u);
    r3 = (r0) - (0x64u);
    r2 = r3;
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (sp) + (0x40u);
    r0 = __h18_call_002a0c54(r0, r1, r2, r3);
    r5 = 0x49f91cu;
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x26u), r0);
    r0 = __h18_call_0027d81c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002854ec(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x40u));
    _cfg_wr32((r5 + 0xcu), r1);
    r0 = _cfg_rd32((r4 + 0x48u));
    _cfg_wr32((r5 + 0x10u), r0);
    r0 = 0x0u;
    r0 = __h18_call_00291cac(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    /* nop/hint */
    r0 = __h18_call_0021e8b0(r0, r1, r2, r3);
    r0 = 0x447e88u;
    r2 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x48u));
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_rd32((r0 + 0x4cu));
    r0 = _cfg_rd32((r4 + 0x40u));
    r0 = __h18_call_0027d6e4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d43b4; }
    r0 = _cfg_rd8((r4 + 0x998u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d7bf8; }
L_001d43b4:;
    { u32 _a = r5; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00277dcc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d7bf8;
L_001d43c8:;
    _cfg_wr32((r4 + 0xcu), r0);
    goto L_001d8d28;
L_001d43d0:;
    r8 = 0x447060u;
    r0 = _cfg_rd32(r8);
    r0 = _cfg_rd32((r0 + 0x40u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (Z) { goto L_001d8d28; }
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = (0x1d43f0u) + (0x320u);
    r2 = (r0) - (0x64u);
    r3 = r2;
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = (r4) + (0x800u);
    r2 = 0x1u;
    r1 = (r1) + (0x298u);
    r0 = (sp) + (0x40u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r7 = (r8) + (0x18u);
    r5 = 0x0u;
    r0 = (r7) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 - 0x190u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d7bf8; }
L_001d442c:;
    r0 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V); }
    if (Z) { goto L_001d4484; }
    r3 = (r0) - (0x64u);
    r2 = r3;
    r1 = (0x1d444cu) + (0x2e0u);
    r0 = (sp) + (0x40u);
    _cfg_wr32(sp, r5);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r6 = _cfg_rd32(r8);
    r0 = (sp) + (0x40u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d4484; }
    r1 = 0x1c0u;
    r0 = __h18_call_0029a2d0(r0, r1, r2, r3);
    r1 = _cfg_rd8((r6 + 0xa90u));
    r1 = (r6) + ((r1 << 2u));
    _cfg_wr32((r1 + 0xa10u), r0);
    r0 = _cfg_rd8((r6 + 0xa90u));
    r0 = (r0) + (0x1u);
    _cfg_wr8((r6 + 0xa90u), r0);
L_001d4484:;
    r0 = _cfg_rd32((r4 + 0x40u));
    r5 = (r5) + (0x1u);
    r0 = (r7) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 - 0x190u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001d442c; }
    goto L_001d7bf8;
L_001d44a0:;
    r7 = 0x447060u;
    r6 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r6 + 0x40u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (Z) { goto L_001d4574; }
    r0 = _cfg_rd32((r4 + 0xa98u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8d28; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_001d44f8; }
L_001d44cc:;
    r0 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0xa10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d44ec; }
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
L_001d44ec:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d44cc; }
L_001d44f8:;
    r0 = 0x49f91cu;
    r0 = _cfg_rd32((r0 + 0x280u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00266c58(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002668dc(r0, r1, r2, r3);
    r7 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (!Z) { r8 = r5; }
    if (Z) { goto L_001d4568; }
L_001d4528:;
    r6 = (r7) + ((r5 << 2u));
    { u32 _a = (r6 + 0xa10u); u32 _wb = (r6 + 0xa10u); r0 = _cfg_rd32(_a); r6 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d455c; }
    r1 = 0x1u;
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x1u;
    r0 = __h18_call_002e11bc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f4u), r8);
L_001d455c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d4528; }
L_001d4568:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r0);
L_001d4574:;
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x48u));
    r0 = __h18_call_0027d334(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r0);
L_001d4598:;
    /* nop/hint */
    r0 = __h18_call_0027cedc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = 0x0u;
    r0 = __h18_call_0027ceb8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r0);
L_001d45b8:;
    /* nop/hint */
    r0 = __h18_call_0027c640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r0);
L_001d45d8:;
    r1 = 0x49f91cu;
    r0 = _cfg_rd32((r1 + 0x288u));
    _cfg_wr32((r4 + 0x9a4u), r0);
    r1 = _cfg_rd32((r1 + 0x28cu));
    _cfg_wr32((r4 + 0x9a8u), r1);
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x3u;
    _cfg_wr32((r4 + 0x9acu), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = (0x1d4608u) + (0x140u);
    r3 = (r0) - (0x64u);
    r2 = r3;
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = (sp) + (0x40u);
    /* nop/hint */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x9b0u), r0);
    r0 = _cfg_rd32((r4 + 0x40u));
    r5 = (r4) + (0x9b0u);
    r1 = (0x1d4634u) + (0x128u);
    r3 = (r0) - (0x64u);
    r2 = r3;
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = (sp) + (0x40u);
    /* nop/hint */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x9b4u), r0);
    r2 = _cfg_rd32(r5);
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x3u;
    _cfg_wr32((r4 + 0x9b8u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r0);
L_001d4678:;
    r1 = 0x1c0u;
    r0 = (0x1d4684u) + (0xecu);
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0xbcu), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r1 = 0x1c0u;
    r0 = (0x1d469cu) + (0xecu);
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0xd8u), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    s[0] = 0x43340000u;
    s[16] = 0x0u;
    _cfg_wr32((r4 + 0x50u), s[0]);
    s[17] = 0x3f800000u;
    r0 = (r4) + (0x54u);
    s[0] = 0x43960000u;
    r3 = (r4) + (0x84u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = (r4) + (0x6cu);
    _cfg_wr32((r4 + 0x5cu), s[16]);
    _cfg_wr32((r4 + 0x6cu), s[16]);
    _cfg_wr32((r4 + 0x70u), s[16]);
    _cfg_wr32((r4 + 0x74u), s[16]);
    _cfg_wr32((r4 + 0x60u), s[16]);
    _cfg_wr32((r4 + 0x64u), s[0]);
    _cfg_wr32((r4 + 0x68u), s[0]);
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
    goto L_001d47b0;
L_001d47b0:;
    r1 = _cfg_rd32((r4 + 0x64u));
    _cfg_wr32((r4 + 0x78u), s[16]);
    r0 = 0x49f3f0u;
    _cfg_wr32((r4 + 0x7cu), r1);
    _cfg_wr32((r4 + 0x80u), s[0]);
    r1 = 0x1u;
    r0 = __h18_call_002c2210(r0, r1, r2, r3);
    r0 = 0x49f3f0u;
    r3 = (r4) + (0x54u);
    r2 = (r4) + (0x6cu);
    r1 = (r4) + (0x60u);
    r0 = __h18_call_002c20a8(r0, r1, r2, r3);
    s[18] = 0x42100000u;
    r0 = 0x49f3f0u;
    s[3] = 0x3fd55555u;
    s[0] = s[18];
    r1 = 0x1u;
    s[2] = 0x4a1c4000u;
    s[1] = 0x41a00000u;
    r0 = __h18_call_002c1ffc(r0, r1, r2, r3);
    r0 = 0x49f3f0u;
    /* nop/hint */
    r0 = __h18_call_00298fec(r0, r1, r2, r3);
    r0 = 0x4474f4u;
    r5 = 0x0u;
    s[2] = 0x43160000u;
    s[3] = 0x452f0000u;
    r0 = _cfg_rd32(r0);
    s[4] = 0x44fa0000u;
    s[5] = 0x42200000u;
    s[0] = 0x453b8000u;
    _cfg_wr32((r0 + 0xc4u), r5);
    _cfg_wr32((r0 + 0xc8u), s[2]);
    _cfg_wr32((r0 + 0x108u), s[3]);
    _cfg_wr32((r0 + 0x188u), s[4]);
    _cfg_wr32((r0 + 0x1c8u), s[5]);
    _cfg_wr32((r0 + 0xccu), s[16]);
    _cfg_wr32((r0 + 0x10cu), s[0]);
    _cfg_wr32((r0 + 0x18cu), s[0]);
    s[6] = 0x45abe000u;
    _cfg_wr32((r0 + 0x1ccu), s[18]);
    s[7] = 0x42c80000u;
    _cfg_wr32((r0 + 0xd0u), s[16]);
    _cfg_wr32((r0 + 0x110u), s[6]);
    _cfg_wr32((r0 + 0x190u), s[7]);
    s[1] = 0x44160000u;
    _cfg_wr32((r0 + 0x1d0u), s[18]);
    _cfg_wr32((r4 + 0x98u), s[16]);
    _cfg_wr32((r4 + 0xa4u), s[1]);
    _cfg_wr32((r4 + 0xb0u), s[1]);
    _cfg_wr32((r4 + 0x9cu), s[16]);
    _cfg_wr32((r4 + 0xa8u), s[16]);
    _cfg_wr32((r4 + 0xb4u), s[16]);
    _cfg_wr32((r4 + 0xa0u), s[16]);
    _cfg_wr32((r4 + 0xacu), s[16]);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0xb8u), s[16]);
    _cfg_wr8((r4 + 0x94u), r1);
    _cfg_wr32((r4 + 0x90u), s[16]);
    _cfg_wr8((r0 + 0xb0u), r5);
    _cfg_wr8((r0 + 0xb1u), r5);
    _cfg_wr16((r0 + 0xb2u), r5);
    _cfg_wr16((r0 + 0xb4u), r5);
    _cfg_wr32((r0 + 0xb8u), s[16]);
    r6 = 0x49f91cu;
    r0 = (r0) + (0xbcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    _cfg_wr8((r6 + 0x18u), r1);
    r0 = _cfg_rd32((r4 + 0x40u));
    r2 = _cfg_rd32((r4 + 0x48u));
    r1 = (r0) - (0x64u);
    r0 = (r4) + (0xecu);
    r0 = __h18_call_002668cc(r0, r1, r2, r3);
    r0 = (r4) + (0xecu);
    /* nop/hint */
    r0 = __h18_call_00397090(r0, r1, r2, r3);
    r0 = 0x447060u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x40u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0xecu));
    if (!Z) { r0 = (r0) & ~(0x1u); }
    if (Z) { r0 = (r0) | (0x1u); }
    _cfg_wr32((r4 + 0xecu), r0);
    r0 = _cfg_rd32((r6 + 0x280u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_00266c58(r0, r1, r2, r3); }
    _cfg_wr32((r6 + 0x280u), r5);
    r0 = _cfg_rd32((r4 + 0x40u));
    r0 = __h18_call_002667b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (!Z) { r3 = 0x0u; }
    if (Z) { r3 = 0xau; }
    if (Z) { r2 = 0x65u; }
    if (!Z) { r2 = r3; }
    r0 = __h18_call_0027b524(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x48u));
    r0 = __h18_call_00277f9c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    /* nop/hint */
    r0 = __h18_call_0027d77c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027d700(r0, r1, r2, r3);
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d4988; }
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276ba4(r0, r1, r2, r3);
L_001d4988:;
    r1 = 0x8u;
    r0 = 0x1u;
    r0 = __h18_call_00276bd8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (Z) { r0 = 0x10101003u; }
    if (Z) { r0 = __h18_call_0027d67c(r0, r1, r2, r3); }
L_001d49a4:;
    { u32 _a = (r4 + 0xcu); u32 _wb = (r4 + 0xcu); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001d8d28;
L_001d49b4:;
    r0 = (r4) + (0xecu);
    r0 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r0 = (r4) + (0xecu);
    r0 = __h18_call_00266704(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = 0x0u;
    r0 = __h18_call_002a0790(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r6 = 0x1u;
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr8((r4 + 0x94u), r6);
    r0 = __h18_call_0027079c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002755d4(r0, r1, r2, r3);
    r8 = 0x49f91cu;
    r7 = 0x0u;
    _cfg_wr8((r8 + 0x18u), r7);
    _cfg_wr8((r8 + 0x229u), r6);
    _cfg_wr8((r8 + 0x22au), r6);
    r0 = _cfg_rd32((r4 + 0xa9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d4a70; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d4a70; }
L_001d4a50:;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_00265da4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xa9cu));
    r5 = (r5) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001d4a50; }
L_001d4a70:;
    r5 = 0x49fa1cu;
    r0 = _cfg_rd8((r5 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d4ae0; }
    r0 = _cfg_rd8((r5 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d4ae0; }
    r0 = _cfg_rd8((r4 + 0x999u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d4ae0; }
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d4abc; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001d4abc:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d4ae0; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001d4ae0:;
    r9 = 0x447060u;
    _cfg_wr8((r8 + 0x11cu), r6);
    _cfg_wr8((r8 + 0x24u), r7);
    _cfg_wr8((r8 + 0x25u), r7);
    r0 = _cfg_rd32(r9);
    r0 = _cfg_rd32((r0 + 0x40u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002653ac(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d4b60; }
    r0 = _cfg_rd32(r9);
    r1 = 0x3u;
    r2 = _cfg_rd32((r0 + 0xccu));
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { goto L_001d4b80; }
    goto L_001d4b74;
L_001d4b60:;
    r0 = _cfg_rd32(r9);
    r1 = 0x1u;
    r2 = _cfg_rd32((r0 + 0xccu));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d4b80; }
L_001d4b74:;
    r2 = (r0) + (0xccu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    _cfg_wr32((r0 + 0xd4u), r7);
L_001d4b80:;
    r0 = _cfg_rd8((r8 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d4b98; }
    r0 = _cfg_rd8((r4 + 0x998u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d4ba0; }
L_001d4b98:;
    _cfg_wr8((r4 + 0x998u), r7);
    r0 = __h18_call_00276b74(r0, r1, r2, r3);
L_001d4ba0:;
    _cfg_wr8((r8 + 0x34u), r7);
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r8 + 0x4u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd16((r4 + 0x4eu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001d4bd4; }
    r0 = 0x529u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d4c38; }
L_001d4bd4:;
    r0 = _cfg_rd8((r4 + 0x990u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r8 + 0xfeu), r7); }
    if (!Z) { _cfg_wr8((r8 + 0x18u), r6); }
    r0 = _cfg_rd32((r4 + 0x994u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { _cfg_wr8((r8 + 0xfeu), r7); }
    if (Z) { _cfg_wr8((r8 + 0x18u), r6); }
    r0 = _cfg_rd8((r5 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d4c78; }
    r4 = (r4) + (0xcu);
    _cfg_wr8((r8 + 0x145u), r7);
    r0 = 0x1du;
    _cfg_wr8((r8 + 0x18u), r6);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r1 = (r8) + (0x14cu);
    r0 = _cfg_rd32((r8 + 0x148u));
    _cfg_wr32((r8 + 0x54u), r0);
    r0 = (r8) + (0x5cu);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d8d28;
L_001d4c38:;
    r4 = (r4) + (0xcu);
    r0 = 0x39u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = 0x447e88u;
    _cfg_wr8((r8 + 0x18u), r6);
    _cfg_wr8((r8 + 0x229u), r7);
    _cfg_wr8((r8 + 0x22au), r7);
    r0 = _cfg_rd32(r0);
    s[0] = 0xc40d4000u;
    s[1] = 0x0u;
    s[2] = 0xc5932800u;
    r1 = (r0) + (0x1cu);
    r0 = (r0) + (0x28u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    goto L_001d8d28;
L_001d4c78:;
    r0 = _cfg_rd8((r8 + 0xfeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8d28; }
    _cfg_wr8((r8 + 0xfeu), r7);
    r1 = (r8) + (0x104u);
    r0 = (r8) + (0x5cu);
    _cfg_wr8((r8 + 0x18u), r6);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r4 = (r4) + (0xcu);
    r0 = 0x23u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_001d8d28;
L_001d4ca8:;
    r5 = 0x0u;
    _cfg_wr8((r4 + 0xe1u), r5);
    r0 = __h18_call_001a8ffc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d4d08; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001d4d20; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_001d4d3c; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_001d4d58; }
    r7 = 0x49fa1cu;
    r0 = _cfg_rd16((r7 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d4db0; }
    r2 = 0x2cu;
    r0 = (r7) - (0x100u);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0xcu), r2);
    _cfg_wr8((r0 + 0x18u), r1);
    _cfg_wr8((r0 + 0x20u), r1);
L_001d4d00:;
    _cfg_wr32((r4 + 0x10u), r5);
    goto L_001d8d28;
L_001d4d08:;
    r1 = 0x28u;
    _cfg_wr32((r4 + 0xcu), r1);
    r1 = 0x49f91cu;
    r0 = 0x1u;
    _cfg_wr8((r1 + 0x18u), r0);
    goto L_001d4d00;
L_001d4d20:;
    r1 = 0x2au;
    _cfg_wr32((r4 + 0xcu), r1);
    r1 = 0x49f91cu;
    r0 = 0x1u;
    _cfg_wr8((r1 + 0x18u), r0);
    _cfg_wr32((r4 + 0x10u), r5);
    goto L_001d8d28;
L_001d4d3c:;
    r1 = 0x2cu;
    _cfg_wr32((r4 + 0xcu), r1);
    r1 = 0x49f91cu;
    r0 = 0x1u;
    _cfg_wr8((r1 + 0x18u), r0);
    _cfg_wr32((r4 + 0x10u), r5);
    goto L_001d8d28;
L_001d4d58:;
    r6 = 0x49f91cu;
    r4 = (r4) + (0xcu);
    r1 = 0x25u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x1u;
    _cfg_wr8((r6 + 0x18u), r0);
    r0 = _cfg_rd32((r6 + 0xb0u));
    r1 = 0x1u;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = (sp) + (0xc0u);
    /* nop/hint */
    r0 = __h18_call_002bd348(r0, r1, r2, r3);
    r1 = (sp) + (0xc0u);
    r0 = 0x0u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r2 = 0x17u;
    r1 = (0x1d4da0u) + (0x1a4u);
    r0 = (r6) + (0x5cu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d8d28;
L_001d4db0:;
    r0 = 0x432fc8u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd8((r0 + 0xc1u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d4df0; }
    r1 = 0x0u;
    r0 = (r0) + (0xa8u);
    _cfg_wr8((r0 + 0x19u), r1);
    r1 = 0x49f91cu;
    r4 = (r4) + (0xcu);
    r2 = 0x12u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x1u;
    _cfg_wr8((r1 + 0x18u), r0);
    _cfg_wr8((r1 + 0x20u), r0);
    goto L_001d4e84;
L_001d4df0:;
    r0 = _cfg_rd16((r7 + 0x7au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d4e20; }
    r0 = 0x49f91cu;
    r4 = (r4) + (0xcu);
    r1 = 0x11u;
    _cfg_wr16((r7 + 0x7au), r5);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = 0x1u;
    _cfg_wr8((r0 + 0x18u), r2);
    _cfg_wr8((r0 + 0x20u), r2);
    goto L_001d4e84;
L_001d4e20:;
    r0 = _cfg_rd16((r7 + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d4e50; }
    r0 = 0x49f91cu;
    r4 = (r4) + (0xcu);
    r2 = 0x10u;
    _cfg_wr16((r7 + 0x78u), r5);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x18u), r1);
    _cfg_wr8((r0 + 0x20u), r1);
    goto L_001d4e84;
L_001d4e50:;
    r0 = 0x433158u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00276718(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d4e8c; }
    r1 = 0x49f91cu;
    r4 = (r4) + (0xcu);
    r2 = 0x14u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x1u;
    _cfg_wr8((r1 + 0x18u), r0);
    _cfg_wr8((r1 + 0x20u), r0);
L_001d4e84:;
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    goto L_001d8d28;
L_001d4e8c:;
    r10 = 0x49fc1cu;
    r0 = _cfg_rd8((r10 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d4ec0; }
    r0 = _cfg_rd8((r4 + 0xbu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d4eb8; }
    r0 = __h18_call_002fb7a0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d4ec0;
L_001d4eb8:;
    r0 = r4;
    r0 = __h18_call_00264b68(r0, r1, r2, r3);
L_001d4ec0:;
    /* nop/hint */
    r0 = __h18_call_0027079c(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x9a0u), r0);
    r0 = r4;
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002755d4(r0, r1, r2, r3);
    r11 = 0x447e88u;
    r9 = 0x49f91cu;
    r1 = _cfg_rd32((r4 + 0x48u));
    r0 = _cfg_rd32(r11);
    r2 = _cfg_rd32((r9 + 0x8u));
    s[0] = _cfg_rd32((r0 + 0x4cu));
    r0 = _cfg_rd32((r4 + 0x40u));
    r0 = __h18_call_0027d6e4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x9a0u));
    r8 = (r4) + (0x900u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d4f68; }
    _cfg_wr8((r4 + 0x9a0u), r5);
    r0 = 0x1u;
    r4 = (r4) + (0xcu);
    r1 = 0x36u;
    _cfg_wr8((r9 + 0x18u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001d8d28;
L_001d4f68:;
    r0 = _cfg_rd32(r11);
    s[5] = 0x42700000u;
    r1 = (r0) + (0x1cu);
    s[3] = _cfg_rd32((r0 + 0x38u));
    s[4] = _cfg_rd32((r0 + 0x34u));
    s[6] = _cfg_rd32((r0 + 0x3cu));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[5]));
    s[3] = 0x43340000u;
    r0 = __h18_call_00280f3c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xbu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (r4) + (0xecu); }
    if (Z) { r0 = __h18_call_00264b14(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274a08(r0, r1, r2, r3);
    r0 = 0x447060u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x40u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002653ac(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r8 + 0x90u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d5024; }
    r0 = 0x1u;
    _cfg_wr8((r9 + 0xfeu), r5);
    r4 = (r4) + (0xcu);
    _cfg_wr8((r9 + 0x18u), r0);
    r1 = 0x30u;
    r0 = 0x0u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d500c; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001d500c:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
    goto L_001d6b5c;
L_001d5024:;
    r0 = _cfg_rd32((r4 + 0x994u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d5048; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001d5048; }
    r0 = _cfg_rd8((r10 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d5064; }
    goto L_001d8d28;
L_001d5048:;
    r0 = 0x1u;
    r4 = (r4) + (0xcu);
    _cfg_wr8((r9 + 0xfeu), r5);
    r1 = 0x2eu;
    _cfg_wr8((r9 + 0x18u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001d8d28;
L_001d5064:;
    r0 = _cfg_rd8((r9 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d8d28; }
    r0 = _cfg_rd32((r9 + 0x38u));
    (void)_cfg_sub_f(r0, 0x2eu, N, Z, C, V);
    if (Z) { goto L_001d50d0; }
    (void)_cfg_sub_f(r0, 0x2fu, N, Z, C, V);
    if (Z) { goto L_001d51b4; }
    (void)_cfg_sub_f(r0, 0x30u, N, Z, C, V);
    if (Z) { goto L_001d52b8; }
    (void)_cfg_sub_f(r0, 0x31u, N, Z, C, V);
    if (Z) { goto L_001d539c; }
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (Z) { goto L_001d5474; }
    (void)_cfg_sub_f(r0, 0x33u, N, Z, C, V);
    if (Z) { goto L_001d54a0; }
    (void)_cfg_sub_f(r0, 0x34u, N, Z, C, V);
    if (Z) { goto L_001d54e4; }
    (void)_cfg_sub_f(r0, 0x35u, N, Z, C, V);
    if (Z) { goto L_001d54fc; }
    (void)_cfg_sub_f(r0, 0x36u, N, Z, C, V);
    if (Z) { goto L_001d55ec; }
    (void)_cfg_sub_f(r0, 0x37u, N, Z, C, V);
    if (Z) { goto L_001d56b0; }
    (void)_cfg_sub_f(r0, 0x3cu, N, Z, C, V);
    if (Z) { goto L_001d5778; }
    goto L_001d57a4;
L_001d50d0:;
    /* nop/hint */
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d57a4; }
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r0 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d57a4; }
    r0 = 0x1u;
    _cfg_wr8((r9 + 0x18u), r0);
    r0 = _cfg_rd16s((r9 + 0xc0u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d5154; }
    r0 = __h18_call_002764d4(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d5130; }
    r3 = (0x1d5128u) + (0x148u);
    r6 = (r9) + (0x5cu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
L_001d5130:;
    r0 = _cfg_rd16((r1 + 0x28u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d5368; }
L_001d513c:;
    r0 = (0x1d5144u) + (0x138u);
    { u32 _a = r0; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r9 + 0x64u), r0);
    { u32 _a = (r9 + 0x5cu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    goto L_001d5368;
L_001d5154:;
    r0 = _cfg_rd8((r9 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d54b4; }
    r1 = _cfg_rd8((r9 + 0xfdu));
    r0 = _cfg_rd8((r9 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r9 + 0xfbu));
    r2 = _cfg_rd8((r9 + 0xfau));
    r1 = _cfg_rd8((r9 + 0xf9u));
    r0 = _cfg_rd8((r9 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xf9u));
    r0 = _cfg_rd8((r9 + 0xf8u));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xfbu));
    r0 = _cfg_rd8((r9 + 0xfau));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xfdu));
    r0 = _cfg_rd8((r9 + 0xfcu));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r4 = (r4) + (0xcu);
    r0 = 0x56u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001d8d28;
L_001d51b4:;
    /* nop/hint */
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d57a4; }
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r0 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d57a4; }
    r6 = 0x1u;
    _cfg_wr8((r9 + 0x18u), r6);
    r1 = _cfg_rd8((r9 + 0xfdu));
    r0 = _cfg_rd8((r9 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r9 + 0xfbu));
    r2 = _cfg_rd8((r9 + 0xfau));
    r1 = _cfg_rd8((r9 + 0xf9u));
    r0 = _cfg_rd8((r9 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xf9u));
    r0 = _cfg_rd8((r9 + 0xf8u));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xfbu));
    r0 = _cfg_rd8((r9 + 0xfau));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xfdu));
    r0 = _cfg_rd8((r9 + 0xfcu));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r9 + 0xc0u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d5288; }
    r0 = __h18_call_002764d4(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d5258; }
    r3 = (0x1d5250u) + (0x20u);
    r6 = (r9) + (0x5cu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
L_001d5258:;
    r0 = _cfg_rd16((r1 + 0x28u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d5368; }
    goto L_001d513c;
L_001d5288:;
    r0 = _cfg_rd8((r9 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d54b4; }
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002649c0(r0, r1, r2, r3);
    r1 = (r4) + (0xcu);
    r0 = 0x5du;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr8((r4 + 0xau), r6);
    goto L_001d8d28;
L_001d52b8:;
    /* nop/hint */
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d57a4; }
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r0 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d57a4; }
    r0 = 0x1u;
    _cfg_wr8((r9 + 0x18u), r0);
    r1 = _cfg_rd8((r9 + 0xfdu));
    r0 = _cfg_rd8((r9 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r9 + 0xfbu));
    r2 = _cfg_rd8((r9 + 0xfau));
    r1 = _cfg_rd8((r9 + 0xf9u));
    r0 = _cfg_rd8((r9 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xf9u));
    r0 = _cfg_rd8((r9 + 0xf8u));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xfbu));
    r0 = _cfg_rd8((r9 + 0xfau));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xfdu));
    r0 = _cfg_rd8((r9 + 0xfcu));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r9 + 0xc0u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d538c; }
    r0 = __h18_call_002764d4(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d535c; }
    r3 = (0x1d5354u) - (0xe4u);
    r6 = (r9) + (0x5cu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
L_001d535c:;
    r0 = _cfg_rd16((r1 + 0x28u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d513c; }
L_001d5368:;
    r0 = 0x0u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r4 = (r4) + (0xcu);
    r0 = 0x25u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = __h18_call_002764a8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d8d28;
L_001d538c:;
    r0 = _cfg_rd8((r9 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d54b4; }
    goto L_001d54d4;
L_001d539c:;
    /* nop/hint */
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d57a4; }
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r0 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d57a4; }
    r0 = 0x1u;
    _cfg_wr8((r9 + 0x18u), r0);
    r1 = _cfg_rd8((r9 + 0xfdu));
    r0 = _cfg_rd8((r9 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r9 + 0xfbu));
    r2 = _cfg_rd8((r9 + 0xfau));
    r1 = _cfg_rd8((r9 + 0xf9u));
    r0 = _cfg_rd8((r9 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xf9u));
    r0 = _cfg_rd8((r9 + 0xf8u));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xfbu));
    r0 = _cfg_rd8((r9 + 0xfau));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xfdu));
    r0 = _cfg_rd8((r9 + 0xfcu));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r9 + 0xc0u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d5464; }
    r0 = __h18_call_002764d4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d543c; }
    r3 = (0x1d5434u) - (0x1c4u);
    r6 = (r9) + (0x5cu);
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
L_001d543c:;
    r1 = _cfg_rd16((r0 + 0x28u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d545c; }
    r1 = (0x1d5450u) - (0x1d4u);
    { u32 _a = r1; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r9 + 0x64u), r1);
    { u32 _a = (r9 + 0x5cu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
L_001d545c:;
    r1 = r0;
    goto L_001d5368;
L_001d5464:;
    r4 = (r4) + (0xcu);
    r0 = 0x1fu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001d8d28;
L_001d5474:;
    r6 = 0x1u;
    _cfg_wr8((r9 + 0x18u), r6);
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002649c0(r0, r1, r2, r3);
    r1 = (r4) + (0xcu);
    r0 = 0x5eu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr8((r4 + 0xau), r6);
    goto L_001d8d28;
L_001d54a0:;
    r0 = 0x1u;
    _cfg_wr8((r9 + 0x18u), r0);
    r0 = _cfg_rd8((r9 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d54d4; }
L_001d54b4:;
    r2 = 0x11u;
    r1 = (0x1d54c0u) + (0x334u);
    r0 = (r9) + (0x5cu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r4 = (r4) + (0xcu);
    r0 = 0x25u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001d6a80;
L_001d54d4:;
    r4 = (r4) + (0xcu);
    r0 = 0x1du;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001d8d28;
L_001d54e4:;
    r1 = 0x1u;
    r4 = (r4) + (0xcu);
    r0 = 0x1fu;
    _cfg_wr8((r9 + 0x18u), r1);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001d8d28;
L_001d54fc:;
    /* nop/hint */
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d57a4; }
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r0 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d57a4; }
    r0 = 0x1u;
    _cfg_wr8((r9 + 0x18u), r0);
    _cfg_wr8((r9 + 0x229u), r0);
    _cfg_wr8((r9 + 0x22au), r5);
    r1 = _cfg_rd8((r9 + 0xfdu));
    r0 = _cfg_rd8((r9 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r9 + 0xfbu));
    r2 = _cfg_rd8((r9 + 0xfau));
    r1 = _cfg_rd8((r9 + 0xf9u));
    r0 = _cfg_rd8((r9 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xf9u));
    r0 = _cfg_rd8((r9 + 0xf8u));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xfbu));
    r0 = _cfg_rd8((r9 + 0xfau));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xfdu));
    r0 = _cfg_rd8((r9 + 0xfcu));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r9 + 0xc0u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d55dc; }
    r0 = __h18_call_002764d4(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d55a8; }
    r3 = (0x1d55a0u) - (0x330u);
    r6 = (r9) + (0x5cu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
L_001d55a8:;
    r0 = _cfg_rd16((r1 + 0x28u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d55c4; }
    r3 = (0x1d55bcu) - (0x340u);
    r9 = (r9) + (0x5cu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
L_001d55c4:;
    r0 = 0x0u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r4 = (r4) + (0xcu);
    r0 = 0x25u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001d6a80;
L_001d55dc:;
    r4 = (r4) + (0xcu);
    r0 = 0x23u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001d8d28;
L_001d55ec:;
    /* nop/hint */
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d57a4; }
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r0 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d57a4; }
    r0 = 0x1u;
    _cfg_wr8((r9 + 0x18u), r0);
    r0 = _cfg_rd16s((r9 + 0xc0u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d5670; }
    r0 = __h18_call_002764d4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d5648; }
    r3 = (0x1d5640u) - (0x3d0u);
    r6 = (r9) + (0x5cu);
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
L_001d5648:;
    r1 = _cfg_rd16((r0 + 0x28u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d5668; }
    r1 = (0x1d565cu) - (0x3e0u);
    { u32 _a = r1; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r9 + 0x64u), r1);
    { u32 _a = (r9 + 0x5cu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
L_001d5668:;
    r1 = r0;
    goto L_001d55c4;
L_001d5670:;
    r4 = (r4) + (0xcu);
    r0 = 0x34u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd32((r9 + 0x3cu));
    r0 = __h18_call_002765b8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r1 = 0x1u;
    r0 = __h18_call_00316f2c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276580(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d8d28;
L_001d56b0:;
    /* nop/hint */
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d57a4; }
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r0 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d57a4; }
    r6 = 0x1u;
    _cfg_wr8((r9 + 0x18u), r6);
    r0 = _cfg_rd32((r9 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_001d5724; }
    r0 = _cfg_rd32((r9 + 0xa8u));
    r0 = __h18_call_002762d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d5754; }
    r0 = _cfg_rd32((r9 + 0xa8u));
    r1 = 0x1u;
    r0 = __h18_call_002fb090(r0, r1, r2, r3);
    r4 = (r4) + (0xcu);
    _cfg_wr8((r9 + 0x18u), r6);
    r0 = 0x34u;
    _cfg_wr8((r9 + 0x22au), r5);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001d8d28;
L_001d5724:;
    r0 = (0x1d572cu) + (0xdcu);
    r4 = (r4) + (0xcu);
    { u32 _b = r0;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r1 = 0x25u;
    r6 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((r0 + 0x10u));
    _cfg_wr32((r9 + 0x68u), r6);
    _cfg_wr32((r9 + 0x6cu), r0);
    r9 = (r9) + (0x5cu);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001d6a80;
L_001d5754:;
    r0 = (0x1d575cu) + (0xc0u);
    r4 = (r4) + (0xcu);
    { u32 _a = r0; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x25u;
    _cfg_wr32((r9 + 0x64u), r0);
    { u32 _a = (r9 + 0x5cu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001d6a80;
L_001d5778:;
    r10 = 0x1u;
    _cfg_wr8((r4 + 0xe1u), r10);
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d57a4; }
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r0 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d582c; }
L_001d57a4:;
    r0 = _cfg_rd32(r11);
    r0 = (r0) + (0x28u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_001fa75c(r0, r1, r2, r3);
    r10 = 0x447e58u;
    r0 = _cfg_rd32(r10);
    r0 = _cfg_rd8((r0 + 0xe0cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d591c; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d591c; }
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r0 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d58e4; }
    goto L_001d591c;
L_001d582c:;
    /* nop/hint */
    r0 = __h18_call_002764a8(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xfdu));
    r0 = _cfg_rd8((r9 + 0xfcu));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = _cfg_rd8((r9 + 0xfbu));
    r2 = _cfg_rd8((r9 + 0xfau));
    r1 = _cfg_rd8((r9 + 0xf9u));
    r0 = _cfg_rd8((r9 + 0xf8u));
    r0 = __h18_call_0028550c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xf9u));
    r0 = _cfg_rd8((r9 + 0xf8u));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xfbu));
    r0 = _cfg_rd8((r9 + 0xfau));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r1 = _cfg_rd8((r9 + 0xfdu));
    r0 = _cfg_rd8((r9 + 0xfcu));
    r0 = __h18_call_00264a48(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xbu));
    _cfg_wr8((r9 + 0x18u), r10);
    _cfg_wr8((r9 + 0x22au), r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d58b4; }
    r0 = _cfg_rd32((r9 + 0x78u));
    r1 = 0x49u;
    _cfg_wr32((r4 + 0x48u), r0);
    r4 = (r4) + (0xcu);
    _cfg_wr32((r9 + 0x4u), r0);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d8d28;
L_001d58b4:;
    /* nop/hint */
    r0 = __h18_call_002b8b70(r0, r1, r2, r3);
    r1 = (r4) + (0xcu);
    r0 = 0x3bu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x9b8u));
    r1 = 0x0u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d8d28;
L_001d58e4:;
    r1 = 0x1u;
    r0 = (~(0x0u));
    _cfg_wr8((r9 + 0x18u), r1);
    _cfg_wr32((r9 + 0x58u), r0);
    r0 = _cfg_rd32(r10);
    r1 = (r0) + (0xc00u);
    r1 = (r1) + (0x21cu);
    r0 = (r9) + (0x5cu);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = (r4) + (0xcu);
    r0 = 0x21u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x100016cu;
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
L_001d591c:;
    r0 = _cfg_rd32((r9 + 0x368u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0xbu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001d5958; }
    r0 = __h18_call_002c9c1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d5958; }
    r1 = 0x1u;
    r4 = (r4) + (0xcu);
    r0 = 0xcu;
    _cfg_wr8((r9 + 0x18u), r1);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001d8d28;
L_001d5958:;
    r0 = _cfg_rd8((r8 + 0x9au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d5978; }
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x48u));
    r0 = __h18_call_001d33ac(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x99au), r0);
L_001d5978:;
    r0 = _cfg_rd8((r6 + 0xdc8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d59bc; }
    r0 = 0x1u;
    _cfg_wr8((r6 + 0xdc8u), r5);
    _cfg_wr8((r9 + 0x18u), r0);
    r2 = 0xeu;
    r1 = (0x1d599cu) + (0x36cu);
    r0 = (r9) + (0x5cu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r4 = (r4) + (0xcu);
    r0 = 0x25u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = __h18_call_002764a8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d8d28;
L_001d59bc:;
    r0 = (r4) + (0xecu);
    r0 = __h18_call_0039658c(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r6 = r0;
    if (Z) { goto L_001d8d28; }
    r0 = _cfg_rd8((r7 + 0x99u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d59f0; }
L_001d59dc:;
    r9 = (r9) + (0x254u);
    s[0] = 0x44160000u;
    s[1] = 0x41a00000u;
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    goto L_001d8d28;
L_001d59f0:;
    r0 = _cfg_rd32((r9 + 0x36cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d59dc; }
    r0 = 0x1000184u;
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027605c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002649c0(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr8((r4 + 0x9u), r1);
    r1 = (r4) + (0xcu);
    r0 = 0x5fu;
    _cfg_wr32((r4 + 0x44u), r6);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd32((r9 + 0x1b8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8d28; }
    r0 = 0x32u;
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd32((r9 + 0x1b8u));
    _cfg_wr32((r4 + 0x9bcu), r0);
    r0 = _cfg_rd32((r9 + 0x1bcu));
    _cfg_wr32((r4 + 0x9e0u), r0);
    goto L_001d8d28;
L_001d5a68:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d5a9c; }
    r1 = 0x49f91cu;
    r0 = 0x1u;
    _cfg_wr8((r1 + 0x22cu), r0);
    r0 = __h18_call_00276034(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00275e58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00275e38(r0, r1, r2, r3);
L_001d5a9c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_001d5b88; }
    r8 = 0x49f91cu;
    r0 = 0x447060u;
    r7 = 0x1u;
    _cfg_wr8((r8 + 0x22u), r7);
    r6 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r6 + 0xa9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d5af8; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d5af8; }
L_001d5ad8:;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_00265da4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0xa9cu));
    r5 = (r5) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001d5ad8; }
L_001d5af8:;
    r5 = 0x0u;
    s[16] = 0x0u;
    r9 = r5;
L_001d5b04:;
    r1 = (r6) + ((r5 << 2u));
    { u32 _a = (r1 + 0xa10u); u32 _wb = (r1 + 0xa10u); r0 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d5b40; }
    r2 = _cfg_rd32(r0);
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (!Z) { goto L_001d5b40; }
    r2 = (r2) | (0x2u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r9);
    r0 = _cfg_rd32(r1);
    r0 = __h18_call_002d5780(r0, r1, r2, r3);
L_001d5b40:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d5b04; }
    r0 = r6;
    _cfg_wr8((r8 + 0x22u), r7);
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    r0 = (r6) + (0xecu);
    /* nop/hint */
    r0 = __h18_call_00264b14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002755d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274a08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027de14(r0, r1, r2, r3);
L_001d5b88:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r0);
    if (Z || (N != V)) { goto L_001d8d28; }
    r0 = __h18_call_00275c2c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00275b48(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0028a688(r0, r1, r2, r3);
    r0 = 0xdu;
    r1 = 0x0u;
L_001d5bc0:;
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001d8d28;
L_001d5bc8:;
    /* nop/hint */
    r0 = __h18_call_002b89d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
    r9 = 0x49f91cu;
    r10 = 0x0u;
    r0 = 0x1u;
    _cfg_wr8((r9 + 0x22cu), r10);
    r0 = __h18_call_00280d30(r0, r1, r2, r3);
    r0 = r4;
    _cfg_wr8((r9 + 0x22u), r10);
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00275a18(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027d700(r0, r1, r2, r3);
    r11 = 0x447060u;
    r7 = _cfg_rd32(r11);
    r0 = _cfg_rd32((r7 + 0x40u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002653ac(r0, r1, r2, r3); }
    r5 = 0x0u;
    s[16] = 0x3f800000u;
    r8 = 0x1u;
L_001d5c34:;
    r0 = (r7) + ((r5 << 2u));
    { u32 _a = (r0 + 0xa10u); u32 _wb = (r0 + 0xa10u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d5c70; }
    r2 = _cfg_rd32(r1);
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (Z) { goto L_001d5c70; }
    r2 = (r2) & ~(0x2u);
    _cfg_wr32(r1, r2);
    r1 = _cfg_rd32((r1 + 0x8u));
    s[0] = s[16];
    r1 = _cfg_rd32((r1 + 0x2cu));
    _cfg_wr8((r1 + 0x1f6u), r8);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002d5780(r0, r1, r2, r3);
L_001d5c70:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d5c34; }
    r0 = r7;
    _cfg_wr8((r9 + 0x22u), r10);
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    r0 = (r7) + (0xecu);
    /* nop/hint */
    r0 = __h18_call_00264b14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002755d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274a08(r0, r1, r2, r3);
    r1 = (r4) + (0xcu);
    r0 = 0xeu;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_002741f4(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd8((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8d28; }
    r0 = _cfg_rd8((r5 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d5d38; }
    r0 = _cfg_rd16((r5 + 0x8u));
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r7 = 0x49fa1cu;
    r1 = _cfg_rd16((r0 + 0x2u));
    _cfg_wr16((r7 + 0x66u), r1);
    r1 = (r0) + (0x138u);
    r0 = (r9) + (0x168u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    _cfg_wr16((r7 + 0x64u), r8);
    /* nop/hint */
    goto L_001d5d4c;
L_001d5d38:;
    r0 = _cfg_rd8((r5 + 0x3u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d5d4c; }
    r0 = 0x49fa1cu;
    _cfg_wr16((r0 + 0x7au), r8);
L_001d5d4c:;
    _cfg_wr16((r6 + 0x22u), r10);
    r0 = __h18_call_002741cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027dbb8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027db78(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d5d80; }
    r0 = 0x49fa1cu;
    _cfg_wr16((r0 + 0x78u), r8);
L_001d5d80:;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d5d9c; }
    r4 = (r4) + (0xcu);
    r0 = 0xfu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    goto L_001d8d28;
L_001d5d9c:;
    r0 = _cfg_rd16((r5 + 0x6u));
    _cfg_wr16((r6 + 0x1eu), r0);
    r0 = __h18_call_00273fa4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00273ec4(r0, r1, r2, r3);
    r0 = (r4) + (0xecu);
    /* nop/hint */
    r0 = __h18_call_00396cb4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r2 = _cfg_rd32((r4 + 0x48u));
    r1 = (r0) - (0x64u);
    r0 = (r4) + (0xecu);
    r0 = __h18_call_002668cc(r0, r1, r2, r3);
    r0 = (r4) + (0xecu);
    /* nop/hint */
    r0 = __h18_call_003968c0(r0, r1, r2, r3);
    r4 = _cfg_rd32(r11);
    /* nop/hint */
    r0 = __h18_call_002819f4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    /* nop/hint */
    r0 = __h18_call_002667b0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00264900(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d61f0;
L_001d5e10:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r0);
    if (N != V) { goto L_001d8d28; }
    r0 = 0x0u;
    r0 = __h18_call_00275e58(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r1 = _cfg_rd8((r0 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d8b54; }
    r1 = 0x4474f4u;
    r2 = 0xdu;
    r12 = 0x0u;
    r4 = (r4) + (0xcu);
    r3 = _cfg_rd32(r1);
    r1 = 0xbu;
    _cfg_wr16((r3 + 0xb2u), r2);
    _cfg_wr8((r0 + 0x18u), r12);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    goto L_001d8d28;
L_001d5e64:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r0);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_00275e58(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (N != V) { goto L_001d4e84; }
    if (!Z) { goto L_001d8d28; }
    r0 = 0x1000184u;
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027605c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002649c0(r0, r1, r2, r3);
    r2 = 0x1u;
    r0 = 0x5fu;
    r1 = 0x0u;
    _cfg_wr8((r4 + 0x9u), r2);
    goto L_001d5bc0;
L_001d5ecc:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d5fb0; }
    r6 = 0x432fc8u;
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00273bfc(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_001d60c0; }
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00291a08(r0, r1, r2, r3);
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001d5fd4; }
    r0 = 0x49f91cu;
    s[0] = 0x0u;
    r1 = 0x2u;
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0xcu), s[0]);
    _cfg_wr8(sp, r1);
    r1 = _cfg_rd32(r0);
    r2 = 0x447e88u;
    r7 = 0x0u;
    r1 = (r1) - (0x64u);
    _cfg_wr8((sp + 0x1u), r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr8((sp + 0x2u), r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr8((sp + 0x3u), r0);
    r0 = _cfg_rd32(r2);
    r1 = _cfg_rd32((r0 + 0x1cu));
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd32((r0 + 0x20u));
    _cfg_wr32((sp + 0x8u), r1);
    r1 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32((sp + 0xcu), r1);
    r0 = _cfg_rd32((r0 + 0x4cu));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((sp + 0x14u), r0);
    r0 = sp;
    r0 = __h18_call_00273bdc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    r1 = (r4) + (0xcu);
    r0 = 0x60u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_001d60b8;
L_001d5fb0:;
    r0 = 0x432fc8u;
    r1 = 0x1u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_0028d908(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
L_001d5fcc:;
    _cfg_wr32((r4 + 0x10u), r0);
    goto L_001d8d28;
L_001d5fd4:;
    r8 = 0x49f91cu;
    r0 = _cfg_rd32((r8 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d608c; }
    r1 = 0x2u;
    s[0] = 0x0u;
    r0 = 0x447e88u;
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0xcu), s[0]);
    _cfg_wr8(sp, r1);
    r1 = _cfg_rd32(r8);
    r7 = 0x0u;
    r1 = (r1) - (0x64u);
    _cfg_wr8((sp + 0x1u), r1);
    r1 = _cfg_rd32((r8 + 0x4u));
    _cfg_wr8((sp + 0x2u), r1);
    r1 = _cfg_rd32((r8 + 0x8u));
    _cfg_wr8((sp + 0x3u), r1);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x1cu));
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd32((r0 + 0x20u));
    _cfg_wr32((sp + 0x8u), r1);
    r1 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32((sp + 0xcu), r1);
    r0 = _cfg_rd32((r0 + 0x4cu));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((sp + 0x14u), r0);
    r0 = sp;
    r0 = __h18_call_00273bdc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002649c0(r0, r1, r2, r3);
    r2 = (r4) + (0xcu);
    r1 = 0x60u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0xau), r0);
    goto L_001d60b8;
L_001d608c:;
    /* nop/hint */
    r0 = __h18_call_00289770(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r8 + 0x18u), r1);
    r0 = 0xbu;
    _cfg_wr8((r8 + 0x20u), r1);
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = __h18_call_00266c58(r0, r1, r2, r3);
L_001d60b8:;
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { goto L_001d60dc; }
L_001d60c0:;
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r0 + 0x754u));
    r2 = (r1) & (0x10u);
    r1 = (r1) & ~(0x70u);
    r2 = (r2 >> 4u); _cfg_logic_f(r2, N, Z);
    _cfg_wr32((r0 + 0x754u), r1);
    if (Z) { goto L_001d8d28; }
L_001d60dc:;
    r1 = 0x49f91cu;
    r0 = 0x1u;
    r2 = 0x15u;
    r3 = 0x0u;
    _cfg_wr8((r1 + 0x18u), r0);
    _cfg_wr8((r1 + 0x20u), r0);
    goto L_001d74b0;
L_001d60f8:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d6138; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
L_001d6138:;
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r0 = 0x432fc8u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00289654(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    goto L_001d8b54;
L_001d6170:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d61f8; }
    r5 = 0x432fc8u;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00273958(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_0027390c(r0, r1, r2, r3);
    r0 = 0x447060u;
    r5 = _cfg_rd32(r0);
    r0 = __h18_call_002819f4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x40u));
    /* nop/hint */
    r0 = __h18_call_002667b0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00264900(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r2 = 0x49f91cu;
    r1 = 0x0u;
    r0 = 0xbu;
    _cfg_wr8((r2 + 0x18u), r1);
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_001d61f0:;
    r0 = __h18_call_00266c58(r0, r1, r2, r3);
    goto L_001d8d28;
L_001d61f8:;
    r0 = 0x432fc8u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_002738b4(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0027fd08(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8b70(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    goto L_001d5fcc;
L_001d6238:;
    r0 = 0x432fc8u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00289654(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8b54; }
    goto L_001d8d28;
L_001d625c:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d62c0; }
    r5 = 0x432fc8u;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00273760(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_002736fc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029066c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d6378; }
    goto L_001d6350;
L_001d62c0:;
    r0 = 0x432fc8u;
    r1 = 0x1u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_0027368c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    goto L_001d5fcc;
L_001d62e0:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r5 = 0x432fc8u;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x754u));
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { _cfg_logic_f((r1) & (0x8u), N, Z); }
    if (!Z) { goto L_001d8d28; }
    r2 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d6358; }
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_0027375c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00289810(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029066c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d6378; }
L_001d6350:;
    r0 = 0x11u;
    goto L_001d6f04;
L_001d6358:;
    r1 = (r1) & ~(0x70u);
    _cfg_wr32((r0 + 0x754u), r1);
    r1 = 0x1u;
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00289870(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    goto L_001d5fcc;
L_001d6378:;
    r1 = 0x49f91cu;
    r2 = 0x0u;
    r4 = (r4) + (0xcu);
    r0 = 0xbu;
    _cfg_wr8((r1 + 0x18u), r2);
    _cfg_wr8((r1 + 0x20u), r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001d8d28;
L_001d6398:;
    r5 = 0x49f91cu;
    r0 = _cfg_rd32((r5 + 0x58u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d63b8; }
    r0 = _cfg_rd32((r4 + 0x9b0u));
    r1 = (r5) + (0x5cu);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x58u), r0);
L_001d63b8:;
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x58u));
    r0 = _cfg_rd32((r4 + 0x9b8u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00264b68(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027079c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002755d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274a08(r0, r1, r2, r3);
    r0 = 0x447060u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x40u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002653ac(r0, r1, r2, r3); }
    r0 = 0x447e88u;
    r2 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x48u));
    r3 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r4 + 0x40u));
    s[0] = _cfg_rd32((r3 + 0x4cu));
    r0 = __h18_call_0027d6e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d7c1c;
L_001d6450:;
    r0 = r4;
    r0 = __h18_call_00264b68(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027079c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002755d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00274a08(r0, r1, r2, r3);
    r0 = 0x447060u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x40u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002653ac(r0, r1, r2, r3); }
    r0 = 0x447e88u;
    r5 = 0x49f91cu;
    r1 = _cfg_rd32((r4 + 0x48u));
    r3 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r4 + 0x40u));
    s[0] = _cfg_rd32((r3 + 0x4cu));
    r0 = __h18_call_0027d6e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x9b8u));
    /* nop/hint */
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
    r0 = __h18_call_00276b74(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    _cfg_wr8((r5 + 0x18u), r2);
    r4 = (r4) + (0xcu);
    _cfg_wr8((r5 + 0x229u), r1);
    r0 = 0xbu;
    _cfg_wr8((r5 + 0x22au), r1);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001d8d28;
L_001d6514:;
    /* nop/hint */
    r0 = __h18_call_002b8b70(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r1 = 0x49f91cu;
    r6 = 0x0u;
    _cfg_wr32((r1 + 0x54u), r6);
    r0 = _cfg_rd32((r4 + 0x9a4u));
    r1 = (r1) + (0x5cu);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x19cu);
    _cfg_wr32((r4 + 0x99cu), r0);
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r4 + 0x9acu));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00264b68(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    { u32 _a = (r4 + 0xcu); u32 _wb = (r4 + 0xcu); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001d8d28;
L_001d6594:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = r4;
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00264b68(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x9acu));
    /* nop/hint */
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
    r5 = 0x49f91cu;
    r0 = _cfg_rd8((r5 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d65fc; }
    r0 = _cfg_rd8s((r5 + 0xb9u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_001d6614; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_001d6628; }
L_001d65fc:;
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0xbu;
    _cfg_wr8((r5 + 0x18u), r1);
    goto L_001d5bc0;
L_001d6614:;
    /* nop/hint */
    r0 = __h18_call_00273a98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d7b38;
L_001d6628:;
    r2 = _cfg_rd8((r5 + 0xbcu));
    r1 = _cfg_rd8((r5 + 0xbbu));
    r0 = _cfg_rd8s((r5 + 0xbau));
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00273a98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = 0x0u;
    r1 = (r1) + (0x1u);
    goto L_001d8300;
L_001d6654:;
    /* nop/hint */
    r0 = __h18_call_00273a78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
    r5 = 0x49f91cu;
    r0 = _cfg_rd8((r5 + 0xb8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d66b8; }
    r0 = _cfg_rd8((r5 + 0xb9u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { goto L_001d66b8; }
    r0 = 0x447e88u;
    r1 = 0x0u;
    _cfg_wr8((r5 + 0xb8u), r1);
    r1 = _cfg_rd32((r5 + 0x94u));
    r0 = _cfg_rd32(r0);
    { u32 _a = (r5 + 0x98u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r6 = (r0) + (0x1cu);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r6 = (r0) + (0x28u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = _cfg_rd32((r5 + 0x90u));
    _cfg_wr32((r0 + 0x4cu), r1);
    _cfg_wr32((r0 + 0x50u), r1);
L_001d66b8:;
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0xbu;
    _cfg_wr8((r5 + 0x18u), r1);
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = __h18_call_00276ba4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d8d28;
L_001d66e0:;
    r0 = 0x1u;
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = 0x447060u;
    r5 = _cfg_rd32(r0);
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r6 = 0x49f91cu;
    r1 = 0x404484u;
    r0 = (sp) + (0xc0u);
    r2 = _cfg_rd32((r6 + 0x54u));
    r3 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = (sp) + (0xc0u);
    /* nop/hint */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x9e4u), r0);
    r2 = _cfg_rd32((r6 + 0x54u));
    r1 = 0x40446cu;
    r0 = (sp) + (0xc0u);
    r3 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = (sp) + (0xc0u);
    /* nop/hint */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x9e8u), r0);
    r2 = _cfg_rd32((r5 + 0x9e4u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r5 + 0x9ecu), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r6 + 0x54u));
    r1 = (r6) + (0x5cu);
    r0 = __h18_call_00289a58(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x9f0u), r0);
    r0 = _cfg_rd32((r5 + 0x9e4u));
    r1 = (r6) + (0x5cu);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x9ecu));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r6 + 0x54u), r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = r4;
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00264b68(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d8d28;
L_001d67e4:;
    r0 = r4;
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00264b68(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00264774(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r5 = 0x49f91cu;
    r0 = _cfg_rd32((r5 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d6ad0; }
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d8b54; }
    r0 = 0x0u;
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002646d4(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0xbu;
    _cfg_wr8((r5 + 0x18u), r1);
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = r1;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d6884; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001d6884:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
    goto L_001d6b5c;
L_001d689c:;
    r0 = 0x1u;
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    r5 = 0x49f91cu;
    r0 = _cfg_rd32((r5 + 0x58u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d68d0; }
    r0 = _cfg_rd32((r4 + 0x9b0u));
    r1 = (r5) + (0x5cu);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x58u), r0);
L_001d68d0:;
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x58u));
    r0 = _cfg_rd32((r4 + 0x9b8u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x54u), r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = r4;
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00264b68(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d8d28;
L_001d6938:;
    r0 = r4;
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00264b68(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x9b8u));
    /* nop/hint */
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
    r5 = 0x49f91cu;
    r0 = _cfg_rd32((r5 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d6ad0; }
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d8b54; }
    r0 = 0x0u;
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002646d4(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0xbu;
    _cfg_wr8((r5 + 0x18u), r1);
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = r1;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d69d8; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001d69d8:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
    goto L_001d6b5c;
L_001d69f0:;
    /* nop/hint */
    r0 = __h18_call_002b8b70(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    r5 = 0x49f91cu;
    r0 = _cfg_rd32((r5 + 0x58u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d6a24; }
    r0 = _cfg_rd32((r4 + 0x9b0u));
    r1 = (r5) + (0x5cu);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x58u), r0);
L_001d6a24:;
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x58u));
    r0 = _cfg_rd32((r4 + 0x9b8u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x54u), r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = r4;
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00264b68(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
L_001d6a80:;
    r0 = __h18_call_002764a8(r0, r1, r2, r3);
    goto L_001d8d28;
L_001d6a88:;
    r0 = r4;
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00264b68(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x9b8u));
    /* nop/hint */
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
    r5 = 0x49f91cu;
    r0 = _cfg_rd32((r5 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d6af4; }
L_001d6ad0:;
    /* nop/hint */
    r0 = __h18_call_002649c0(r0, r1, r2, r3);
    r3 = (r4) + (0xcu);
    r1 = 0x5eu;
    r2 = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0xau), r0);
    goto L_001d8d28;
L_001d6af4:;
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d8b54; }
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002646d4(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0xbu;
    _cfg_wr8((r5 + 0x18u), r1);
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = r1;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d6b48; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001d6b48:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
L_001d6b5c:;
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d8d28;
L_001d6b78:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r6 = 0x0u;
    r1 = (0x1d6bb8u) + (0x2f8u);
    _cfg_wr32((r0 + 0x54u), r6);
    r0 = _cfg_rd32((r4 + 0x9a4u));
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x19cu);
    _cfg_wr32((r4 + 0x99cu), r0);
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r4 + 0x9acu));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    { u32 _a = (r4 + 0xcu); u32 _wb = (r4 + 0xcu); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001d8d28;
L_001d6bec:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd32((r4 + 0x9acu));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
    r6 = 0x447060u;
    r5 = _cfg_rd32(r6);
    r0 = __h18_call_002819f4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x40u));
    /* nop/hint */
    r0 = __h18_call_002667b0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00264900(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027dbb8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027db78(r0, r1, r2, r3);
    r5 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d6c98; }
    r0 = __h18_call_00273fa4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00273ec4(r0, r1, r2, r3);
    r0 = (r5) + (0xecu);
    /* nop/hint */
    r0 = __h18_call_00264670(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x40u));
    r2 = _cfg_rd32((r5 + 0x48u));
    r1 = (r0) - (0x64u);
    r0 = (r5) + (0xecu);
    r0 = __h18_call_002668cc(r0, r1, r2, r3);
    r0 = (r5) + (0xecu);
    /* nop/hint */
    r0 = __h18_call_00266704(r0, r1, r2, r3);
L_001d6c98:;
    /* nop/hint */
    r0 = __h18_call_00275a18(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00266c58(r0, r1, r2, r3);
    r2 = 0x49f91cu;
    r1 = 0x0u;
    r0 = 0xbu;
    _cfg_wr8((r2 + 0x18u), r1);
    goto L_001d5bc0;
L_001d6cc0:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r5 = 0x0u;
    _cfg_wr32((r0 + 0x54u), r5);
    r0 = __h18_call_002b6e44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d49a4; }
    goto L_001d8d28;
L_001d6d10:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = 0xbu;
    r2 = (r2) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r2);
    r2 = 0x49f91cu;
    _cfg_wr8((r2 + 0x18u), r1);
    goto L_001d5bc0;
L_001d6d38:;
    r6 = 0x0u;
    _cfg_wr8((r4 + 0x999u), r6);
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r7 = 0x49f91cu;
    r0 = (r7) + (0x100u);
    _cfg_wr32((r7 + 0x54u), r6);
    _cfg_wr8((r7 + 0x22au), r6);
    r1 = _cfg_rd16((r0 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d6da8; }
    _cfg_wr16((r0 + 0x64u), r6);
    r0 = _cfg_rd16s((r0 + 0x66u));
    r1 = (r7) + (0x168u);
    _cfg_wr32((r7 + 0x54u), r0);
    r0 = (r7) + (0x5cu);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x54u));
    r1 = (r7) + (0x5cu);
    _cfg_wr32((r4 + 0x9bcu), r0);
    r0 = (r4) + (0x9c0u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d6df4;
L_001d6da8:;
    /* nop/hint */
    r0 = __h18_call_0027dbd8(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d6df4; }
    r0 = __h18_call_0027dbd8(r0, r1, r2, r3);
    r0 = ((r0) & 0xFFFFu);
    /* nop/hint */
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2u));
    _cfg_wr32((r7 + 0x54u), r1);
    r1 = (r0) + (0x128u);
    r0 = (r7) + (0x5cu);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x54u));
    r1 = (r7) + (0x5cu);
    _cfg_wr32((r4 + 0x9bcu), r0);
    r0 = (r4) + (0x9c0u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
L_001d6df4:;
    r0 = 0x447060u;
    r5 = _cfg_rd32(r0);
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r2 = _cfg_rd32((r7 + 0x54u));
    r1 = 0x404484u;
    r0 = (sp) + (0xc0u);
    r3 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = (sp) + (0xc0u);
    /* nop/hint */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x9e4u), r0);
    r2 = _cfg_rd32((r7 + 0x54u));
    r1 = 0x40446cu;
    r0 = (sp) + (0xc0u);
    r3 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = (sp) + (0xc0u);
    /* nop/hint */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x9e8u), r0);
    r2 = _cfg_rd32((r5 + 0x9e4u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r5 + 0x9ecu), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r7 + 0x54u));
    r1 = (r7) + (0x5cu);
    r0 = __h18_call_00289a58(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x9f0u), r0);
    r0 = _cfg_rd32((r5 + 0x9e4u));
    r1 = (r7) + (0x5cu);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r5 + 0x9ecu));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    { u32 _a = (r4 + 0xcu); u32 _wb = (r4 + 0xcu); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001d8d28;
L_001d6ecc:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = __h18_call_00264774(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d6f0c; }
    goto L_001d8b54;
L_001d6f04:;
    r1 = 0x0u;
    goto L_001d5bc0;
L_001d6f0c:;
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d6f30; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001d6f30:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d6f54; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001d6f54:;
    /* nop/hint */
    r0 = __h18_call_002819f4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    /* nop/hint */
    r0 = __h18_call_002667b0(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00264900(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00266c58(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r2 = 0x0u;
    r3 = 0x1u;
    r4 = (r4) + (0xcu);
    _cfg_wr8((r0 + 0x18u), r2);
    r1 = 0xbu;
    _cfg_wr8((r0 + 0x22au), r3);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001d8d28;
L_001d6fb0:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r6 = 0x0u;
    _cfg_wr32((r4 + 0x994u), r6);
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r0 = __h18_call_002b8b70(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r1 = (0x1d6ff0u) + (0x2e0u);
    _cfg_wr32((r0 + 0x54u), r6);
    r0 = _cfg_rd32((r4 + 0x9a4u));
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x19cu);
    _cfg_wr32((r4 + 0x99cu), r0);
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = _cfg_rd32((r4 + 0x9acu));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    { u32 _a = (r4 + 0xcu); u32 _wb = (r4 + 0xcu); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001d8d28;
L_001d7024:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd32((r4 + 0x9acu));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
    r0 = __h18_call_0027dbfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_00275a18(r0, r1, r2, r3); }
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0027dd94(r0, r1, r2, r3);
    r0 = 0x447060u;
    r5 = _cfg_rd32(r0);
    r0 = __h18_call_002819f4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x40u));
    /* nop/hint */
    r0 = __h18_call_002667b0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00264900(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00266c58(r0, r1, r2, r3);
    r2 = 0x49f91cu;
    r1 = 0x0u;
    r0 = 0xbu;
    _cfg_wr8((r2 + 0x18u), r1);
    goto L_001d5bc0;
L_001d70b8:;
    r7 = 0x0u;
    _cfg_wr8((r4 + 0x990u), r7);
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8b70(r0, r1, r2, r3);
    r0 = (0x1d70d8u) + (0x208u);
    /* nop/hint */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    r5 = (r4) + (0x800u);
    _cfg_wr32((r4 + 0x9f4u), r0);
    r5 = (r5) + (0x1f4u);
    r0 = (0x1d70f0u) + (0x204u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r4 + 0x9f8u), r0);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r6 = (r4) + (0x800u);
    r6 = (r6) + (0x1fcu);
    r1 = 0x3u;
    _cfg_wr32((r4 + 0x9fcu), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32(r5);
    r1 = (0x1d7120u) + (0x1ecu);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    { u32 _a = (r4 + 0xcu); u32 _wb = (r4 + 0xcu); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_001d8d28;
L_001d7148:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r5 = (r4) + (0x800u);
    r0 = _cfg_rd32((r4 + 0x9fcu));
    r5 = (r5) + (0x1fcu);
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
    r0 = _cfg_rd32((r4 + 0x9fcu));
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    r6 = 0x0u;
    _cfg_wr32(r5, r6);
    r5 = (r4) + (0x800u);
    r0 = _cfg_rd32((r4 + 0x9f4u));
    r5 = (r5) + (0x1f4u);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
    r5 = (r4) + (0x800u);
    r0 = _cfg_rd32((r4 + 0x9f8u));
    r5 = (r5) + (0x1f8u);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r1 = 0x49f91cu;
    r4 = (r4) + (0xcu);
    r0 = 0xbu;
    _cfg_wr8((r1 + 0x18u), r6);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001d8d28;
L_001d71c4:;
    /* nop/hint */
    r0 = __h18_call_002649c0(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = 0x447060u;
    r5 = _cfg_rd32(r0);
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x9bcu));
    r1 = (0x1d71f4u) + (0x130u);
    r0 = (sp) + (0xc0u);
    r3 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = (sp) + (0xc0u);
    /* nop/hint */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x9e4u), r0);
    r2 = _cfg_rd32((r5 + 0x9bcu));
    r1 = (0x1d7218u) + (0x124u);
    r0 = (sp) + (0xc0u);
    r3 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = (sp) + (0xc0u);
    /* nop/hint */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r5 + 0x9e8u), r0);
    r0 = _cfg_rd32((r5 + 0x9e4u));
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r5 + 0x9ecu), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r5 + 0x9ecu));
    r1 = _cfg_rd32((r5 + 0x9e0u));
    r0 = __h18_call_00289ac0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x9bcu));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_00289a58(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x9f0u), r0);
    { u32 _a = (r5 + 0x9e0u); u32 _wb = (r5 + 0x9e0u); r1 = _cfg_rd32(_a); r5 = _wb; }
    r0 = _cfg_rd32((r5 + 0xcu));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r2 = 0x1u;
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x18u), r2);
    _cfg_wr32((r0 + 0x54u), r1);
    r0 = _cfg_rd32((r4 + 0xcu));
    goto L_001d7b40;
L_001d7290:;
    /* nop/hint */
    r0 = __h18_call_00264774(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd32((r0 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d7354; }
    r0 = 0x0u;
    r2 = 0x5eu;
    _cfg_wr32((r4 + 0x10u), r0);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0xcu), r2);
    _cfg_wr8((r4 + 0xau), r1);
    goto L_001d7368;
L_001d7354:;
    r3 = (r4) + (0xcu);
    r1 = 0x5eu;
    r2 = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
L_001d7368:;
    _cfg_wr8((r4 + 0x9u), r0);
    goto L_001d8d28;
L_001d7370:;
    r5 = 0x49f91cu;
    r6 = 0x0u;
    _cfg_wr32(sp, r6);
    r1 = 0x20u;
    r0 = _cfg_rd32((r5 + 0x3cu));
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r5 + 0x84u));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd32((r5 + 0x88u));
    _cfg_wr32((sp + 0x14u), r0);
    r0 = _cfg_rd32((r5 + 0x8cu));
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd32((r5 + 0x90u));
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = sp;
    r0 = __h18_call_0027ee6c(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x22bu), r0);
    { u32 _a = (r4 + 0xcu); u32 _wb = (r4 + 0xcu); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001d8d28;
L_001d73c8:;
    /* nop/hint */
    r0 = __h18_call_0027ee10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d7488; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd32((r0 + 0xb4u));
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (N != V) { r0 = (r0) + (0x1000000u); }
    if (N != V) { r0 = (r0) + (0xafu); }
    if (N != V) { r0 = __h18_call_002bf9e8(r0, r1, r2, r3); }
    r0 = 0x447e88u;
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_rd32((r0 + 0x1cu));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    _cfg_wr16((r6 + 0x32u), r1);
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    _cfg_wr16((r6 + 0x34u), r1);
    s[0] = _cfg_rd32((r0 + 0x24u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr16((r6 + 0x36u), r0);
    r0 = _cfg_rd16s((r6 + 0x28u));
    r1 = _cfg_rd16s((r6 + 0x2au));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d7470; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001d747c; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_0027d81c(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_001d7480;
L_001d7470:;
    r0 = r1;
    r0 = __h18_call_0027636c(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r0 + 0x8u));
L_001d747c:;
    r0 = __h18_call_0027d81c(r0, r1, r2, r3);
L_001d7480:;
    r0 = 0x5du;
    goto L_001d6f04;
L_001d7488:;
    /* nop/hint */
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r3 = 0x0u;
    r1 = 0x1u;
    r2 = 0xbu;
    _cfg_wr8((r0 + 0x22bu), r3);
    _cfg_wr8((r0 + 0x229u), r1);
    _cfg_wr8((r0 + 0x22au), r1);
    _cfg_wr8((r0 + 0x18u), r3);
L_001d74b0:;
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    goto L_001d8d28;
L_001d74b8:;
    r0 = 0xdbu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r6 = 0x0u;
    r5 = (r4) + (0x9a0u);
    _cfg_wr8((r4 + 0x9a0u), r6);
    r0 = __h18_call_0027079c(r0, r1, r2, r3);
    _cfg_wr8(r5, r0);
    r0 = r4;
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002755d4(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    _cfg_wr8((r0 + 0x22au), r6);
    { u32 _a = (r4 + 0xcu); u32 _wb = (r4 + 0xcu); r0 = _cfg_rd32(_a); r4 = _wb; }
    r0 = (r0) + (0x1u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001d8d28;
L_001d750c:;
    r6 = 0x0u;
    r5 = (r4) + (0x9a0u);
    _cfg_wr8((r4 + 0x9a0u), r6);
    r0 = __h18_call_0027079c(r0, r1, r2, r3);
    _cfg_wr8(r5, r0);
    r0 = r4;
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002755d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002eb0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x13cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d75cc; }
    r0 = __h18_call_002b8b70(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x140u));
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = (sp) + (0xc0u);
    /* nop/hint */
    r0 = __h18_call_002bd348(r0, r1, r2, r3);
    r1 = (sp) + (0xc0u);
    r0 = 0x0u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x9a4u));
    r1 = (0x1d75acu) + (0x2d0u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r4 + 0x99cu), r0);
    r0 = _cfg_rd32((r4 + 0x9acu));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r4 = (r4) + (0xcu);
    r0 = 0x38u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001d8d28;
L_001d75cc:;
    r0 = 0x0u;
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r2 = 0x1u;
    r4 = (r4) + (0xcu);
    r1 = 0xbu;
    _cfg_wr8((r0 + 0x22au), r2);
    _cfg_wr8((r0 + 0x18u), r6);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    goto L_001d8d28;
L_001d75f4:;
    /* nop/hint */
    r0 = __h18_call_0027079c(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x9a0u), r0);
    r0 = r4;
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002755d4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd32((r4 + 0x9acu));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
    r6 = 0x49f91cu;
    r5 = 0x0u;
    r0 = r5;
    _cfg_wr8((r6 + 0x13cu), r5);
    _cfg_wr32((r6 + 0x140u), r5);
    r0 = __h18_call_00273ab0(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = (r4) + (0xcu);
    _cfg_wr8((r6 + 0x22au), r0);
    r1 = 0xbu;
    _cfg_wr8((r6 + 0x18u), r5);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    goto L_001d8d28;
L_001d7674:;
    r0 = 0x49f91cu;
    r1 = 0x1u;
    r5 = 0x0u;
    _cfg_wr8((r0 + 0x18u), r1);
    _cfg_wr8((r0 + 0x229u), r5);
    _cfg_wr8((r0 + 0x22au), r5);
    r0 = 0x447060u;
    r1 = 0x8u;
    r0 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0xccu));
    (void)_cfg_sub_f(r2, 0x8u, N, Z, C, V);
    if (Z) { goto L_001d76b0; }
    r2 = (r0) + (0xccu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32((r0 + 0xd4u), r5);
L_001d76b0:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d49a4;
L_001d76c4:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xccu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001d8d28; }
    r2 = 0x1u;
    r0 = 0x529u;
    r1 = r2;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r2 = 0x49f91cu;
    r0 = 0x1u;
    r3 = 0x0u;
    r4 = (r4) + (0xcu);
    _cfg_wr8((r2 + 0x229u), r0);
    _cfg_wr8((r2 + 0x22au), r0);
    r1 = 0xbu;
    _cfg_wr8((r2 + 0x18u), r3);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    goto L_001d8d28;
L_001d7710:;
    /* nop/hint */
    r0 = __h18_call_00264368(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x9b8u));
    /* nop/hint */
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8d28; }
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d775c; }
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d7f08;
L_001d775c:;
    r1 = 0x49f91cu;
    r3 = 0x1u;
    r2 = 0x0u;
    r4 = (r4) + (0xcu);
    _cfg_wr8((r1 + 0x18u), r3);
    r0 = 0x3cu;
    _cfg_wr8((r1 + 0x22au), r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001d8d28;
L_001d7780:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d77ec; }
    r12 = 0x1u;
    r0 = 0x2u;
    _cfg_wr8((r4 + 0xbu), r12);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x447e88u;
    s[0] = 0x0u;
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x38u), r1);
    _cfg_wr32((r4 + 0x3cu), s[0]);
    r3 = _cfg_rd32(r0);
    r5 = (r4) + (0x20u);
    s[1] = 0x44480000u;
    r3 = (r3) + (0x1cu);
    r1 = 0x63u;
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r5 = (r4) + (0x2cu);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = 0x49f91cu;
    _cfg_wr32((r4 + 0x30u), s[1]);
    _cfg_wr32((r4 + 0xdcu), s[0]);
    _cfg_wr8((r4 + 0xe0u), r12);
    _cfg_wr32((r4 + 0x48u), r1);
    _cfg_wr32((r0 + 0x4u), r1);
L_001d77ec:;
    r0 = 0x447e88u;
    s[1] = _cfg_rd32((r4 + 0x30u));
    r0 = _cfg_rd32(r0);
    s[0] = _cfg_rd32((r0 + 0x20u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_001d7814; }
    s[1] = 0x41a00000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x20u), s[0]);
L_001d7814:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (!Z) { goto L_001d7840; }
    r2 = (~(0x0u));
    r1 = 0xfu;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xfu;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
L_001d7840:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r0);
    if (Z || (N != V)) { goto L_001d8d28; }
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d7b38;
L_001d789c:;
    r0 = 0x0u;
    r0 = __h18_call_002a7604(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002819f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027054c(r0, r1, r2, r3);
    r5 = 0x0u;
L_001d78c0:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0xa10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d78c0; }
    r0 = _cfg_rd32((r4 + 0xa9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d7938; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d7938; }
L_001d78f8:;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_00265da4(r0, r1, r2, r3);
    r0 = (r5) + ((r5 << 4u));
    r0 = (r4) + ((r0 << 3u));
    r0 = _cfg_rd8((r0 + 0xb30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d7924; }
    r0 = _cfg_rd32((r4 + 0xa9cu));
    r1 = r5;
    r0 = __h18_call_002642d0(r0, r1, r2, r3);
L_001d7924:;
    r0 = _cfg_rd32((r4 + 0xa9cu));
    r5 = (r5) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001d78f8; }
L_001d7938:;
    r0 = _cfg_rd32((r4 + 0xa0cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r0 = (r4) + (0xecu);
    /* nop/hint */
    r0 = __h18_call_00264670(r0, r1, r2, r3);
    r0 = (r4) + (0xecu);
    /* nop/hint */
    r0 = __h18_call_00397120(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d81a4;
L_001d7968:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { r7 = r5; }
    _cfg_wr32((r4 + 0x10u), r0);
    if (!Z) { goto L_001d8d28; }
L_001d7984:;
    r6 = (r4) + ((r5 << 2u));
    { u32 _a = (r6 + 0xa10u); u32 _wb = (r6 + 0xa10u); r0 = _cfg_rd32(_a); r6 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d799c; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32(r6, r7);
L_001d799c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d7984; }
    r0 = _cfg_rd32((r4 + 0xa9cu));
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x29cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0xa90u), r7);
    if (Z) { goto L_001d79c8; }
    r0 = __h18_call_0026407c(r0, r1, r2, r3);
    _cfg_wr32(r5, r7);
L_001d79c8:;
    r0 = _cfg_rd32((r4 + 0xa0cu));
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x20cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d79e4; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32(r5, r7);
L_001d79e4:;
    r0 = _cfg_rd32((r4 + 0xbcu));
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xd8u));
    /* nop/hint */
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    r0 = (r4) + (0xecu);
    /* nop/hint */
    r0 = __h18_call_002b01a0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270404(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270340(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270250(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d7bf8;
L_001d7a34:;
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = 0x1d46f8u;
    r3 = (r0) - (0x64u);
    r2 = r3;
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (sp) + (0x40u);
    r0 = __h18_call_002a0c54(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = 0x0u;
    r0 = (r0) + (0x1u);
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001d8d28;
L_001d7a6c:;
    r8 = 0x447060u;
    r0 = _cfg_rd32(r8);
    r0 = _cfg_rd32((r0 + 0x40u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (Z) { goto L_001d8d28; }
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = 0x1d4710u;
    r2 = (r0) - (0x64u);
    r3 = r2;
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = (r4) + (0x800u);
    r2 = 0x1u;
    r1 = (r1) + (0x298u);
    r0 = (sp) + (0x40u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r7 = (r8) + (0x18u);
    r5 = 0x0u;
    r0 = (r7) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 - 0x190u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d7b38; }
L_001d7ac8:;
    r0 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V); }
    if (Z) { goto L_001d7b20; }
    r3 = (r0) - (0x64u);
    r1 = 0x1d472cu;
    r2 = r3;
    r0 = (sp) + (0x40u);
    _cfg_wr32(sp, r5);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r6 = _cfg_rd32(r8);
    r0 = (sp) + (0x40u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d7b20; }
    r1 = 0x1c0u;
    r0 = __h18_call_0029a2d0(r0, r1, r2, r3);
    r1 = _cfg_rd8((r6 + 0xa90u));
    r1 = (r6) + ((r1 << 2u));
    _cfg_wr32((r1 + 0xa10u), r0);
    r0 = _cfg_rd8((r6 + 0xa90u));
    r0 = (r0) + (0x1u);
    _cfg_wr8((r6 + 0xa90u), r0);
L_001d7b20:;
    r0 = _cfg_rd32((r4 + 0x40u));
    r5 = (r5) + (0x1u);
    r0 = (r7) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 - 0x190u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001d7ac8; }
L_001d7b38:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = 0x0u;
L_001d7b40:;
    r0 = (r0) + (0x1u);
    goto L_001d5bc0;
L_001d7b48:;
    r7 = 0x447060u;
    r6 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r6 + 0x40u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xa98u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001d8d28; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_001d7b9c; }
L_001d7b70:;
    r0 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0xa10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d7b90; }
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
L_001d7b90:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d7b70; }
L_001d7b9c:;
    /* nop/hint */
    r0 = __h18_call_002668dc(r0, r1, r2, r3);
    r7 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (!Z) { r8 = r5; }
    if (Z) { goto L_001d7bf8; }
L_001d7bb8:;
    r6 = (r7) + ((r5 << 2u));
    { u32 _a = (r6 + 0xa10u); u32 _wb = (r6 + 0xa10u); r0 = _cfg_rd32(_a); r6 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d7bec; }
    r1 = 0x1u;
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x1u;
    r0 = __h18_call_002e11bc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f4u), r8);
L_001d7bec:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d7bb8; }
L_001d7bf8:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x1u);
    goto L_001d43c8;
L_001d7c04:;
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x48u));
    r0 = __h18_call_0027d334(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
L_001d7c1c:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r0);
    goto L_001d8d28;
L_001d7c2c:;
    /* nop/hint */
    r0 = __h18_call_0027c640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    goto L_001d7c1c;
L_001d7c44:;
    r0 = 0x1d4770u;
    r1 = 0x1c0u;
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0xbcu), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = 0x1d4788u;
    r1 = 0x1c0u;
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0xd8u), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00297c9c(r0, r1, r2, r3);
    r0 = 0x447060u;
    r5 = _cfg_rd32(r0);
    r0 = 0x261u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d7d50; }
    r0 = _cfg_rd32((r5 + 0x40u));
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (!Z) { goto L_001d7d50; }
    r9 = 0x447358u;
    r5 = 0x0u;
    s[16] = 0x0u;
    s[18] = 0x43960000u;
    s[17] = 0x447a0000u;
    r7 = 0x27u;
    r8 = (~(0x0u));
    r6 = r5;
L_001d7cc8:;
    r0 = (r5) + ((r5 << 1u));
    r2 = (sp) + (0x30u);
    r0 = (r9) + ((r0 << 3u));
    s[3] = s[18];
    r1 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((sp + 0x2cu), r6);
    s[6] = s[16];
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = (sp) + (0xcu);
    _cfg_wr32((sp + 0x38u), r6);
    _cfg_wr32((sp + 0x1cu), r6);
    _cfg_wr32((sp + 0x20u), r6);
    _cfg_wr32((sp + 0x24u), r6);
    _cfg_wr32((sp + 0x28u), r6);
    r1 = _cfg_rd32((r0 + 0x14u));
    s[5] = s[3];
    s[4] = s[17];
    r1 = (r1) & (0xffu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = 0x3cu;
    _cfg_wr32((sp + 0x14u), r6);
    _cfg_wr32((sp + 0x18u), r6);
    r1 = _cfg_rd32((r0 + 0x10u));
    r2 = 0x404460u;
    r1 = (r1) & (0xffu);
    _cfg_wr32((sp + 0x8u), r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = 0x0u;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = r1;
    r0 = __h18_call_00263ee4(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x10u, N, Z, C, V);
    if (!C) { goto L_001d7cc8; }
L_001d7d50:;
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (!Z) { r3 = 0x0u; }
    if (Z) { r3 = 0xau; }
    if (Z) { r2 = 0x65u; }
    if (!Z) { r2 = r3; }
    r0 = __h18_call_0027b524(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x48u));
    r0 = __h18_call_00277f9c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    /* nop/hint */
    r0 = __h18_call_0027d77c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027d700(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = 0x0u;
    r0 = (r0) + (0x1u);
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001d8d28;
L_001d7da8:;
    r0 = 0x0u;
    r0 = __h18_call_002a0790(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xa9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d7df4; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d7dec; }
L_001d7dcc:;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_00265da4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xa9cu));
    r5 = (r5) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001d7dcc; }
L_001d7dec:;
    /* nop/hint */
    r0 = __h18_call_002653ac(r0, r1, r2, r3);
L_001d7df4:;
    r0 = 0x1u;
    r1 = 0x2u;
    _cfg_wr8((r4 + 0xbu), r0);
    _cfg_wr32((r4 + 0x18u), r1);
    r5 = 0x0u;
    s[0] = 0x0u;
    s[1] = 0x3f800000u;
    _cfg_wr32((r4 + 0x38u), r5);
    r6 = 0x49f91cu;
    _cfg_wr32((r4 + 0x3cu), s[0]);
    r1 = 0x447e88u;
    _cfg_wr32((r4 + 0xdcu), s[1]);
    _cfg_wr8((r4 + 0xe0u), r0);
    r3 = (r6) + (0x88u);
    r1 = _cfg_rd32(r1);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x38u;
    r2 = _cfg_rd32((r6 + 0x84u));
    r7 = (r1) + (0x1cu);
    s[5] = 0x44480000u;
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r7 = (r1) + (0x28u);
    _cfg_wr32((r1 + 0x20u), s[5]);
    s[5] = r12;
    s[4] = 0x437a0000u;
    s[2] = 0x43340000u;
    s[3] = 0x43480000u;
    s[1] = 0x42200000u;
    s[4] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[4]));
    _cfg_wr32((r1 + 0x24u), s[4]);
    r3 = _cfg_rd32((r1 + 0x20u));
    r12 = s[4];
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r7 = (r1) + (0x34u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    _cfg_wr32((r1 + 0x4cu), s[0]);
    _cfg_wr32((r1 + 0x50u), s[0]);
    _cfg_wr32((r4 + 0x50u), s[2]);
    _cfg_wr32((r4 + 0x90u), s[3]);
    _cfg_wr8((r4 + 0xe1u), r5);
    _cfg_wr32((r4 + 0xe4u), r0);
    _cfg_wr32((r4 + 0xe8u), s[1]);
    s[0] = _cfg_rd32((r1 + 0x4cu));
    r2 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x48u));
    r0 = __h18_call_0027d6e4(r0, r1, r2, r3);
    _cfg_wr8((r6 + 0x24u), r5);
    _cfg_wr8((r6 + 0x25u), r5);
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0xfu;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xfu;
    r0 = 0x1u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r5);
    /* nop/hint */
    goto L_001d7c1c;
L_001d7ee8:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
L_001d7f08:;
    r0 = 0x49f91cu;
    r3 = 0x0u;
    r2 = 0x1u;
    r4 = (r4) + (0xcu);
    _cfg_wr8((r0 + 0x18u), r3);
    r1 = 0xbu;
    _cfg_wr8((r0 + 0x22au), r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    goto L_001d8d28;
L_001d7f2c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d8014; }
    r6 = 0x49f91cu;
    r7 = 0x1u;
    r8 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r7);
    _cfg_wr8((r6 + 0x22au), r8);
    r0 = _cfg_rd32((r6 + 0x78u));
    _cfg_wr32((r4 + 0x48u), r0);
    _cfg_wr32((r6 + 0x4u), r0);
    r0 = 0x447060u;
    r5 = _cfg_rd32(r0);
    r0 = __h18_call_0027054c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x40u));
    r1 = _cfg_rd32((r5 + 0x48u));
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (!Z) { r3 = 0x0u; }
    if (Z) { r3 = 0xau; }
    if (Z) { r2 = 0x65u; }
    if (!Z) { r2 = r3; }
    r0 = __h18_call_0027b524(r0, r1, r2, r3);
    s[16] = 0x40000000u;
    r9 = 0x447e88u;
    _cfg_wr32((r5 + 0xdcu), s[16]);
    _cfg_wr8((r5 + 0xe0u), r7);
    _cfg_wr8((r6 + 0x18u), r7);
    _cfg_wr8((r6 + 0x22au), r8);
    r0 = _cfg_rd32(r9);
    r3 = (r5) + (0x28u);
    r1 = _cfg_rd32((r0 + 0x20u));
    r2 = _cfg_rd32((r0 + 0x1cu));
    r0 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32((r5 + 0x24u), r1);
    _cfg_wr32((r5 + 0x20u), r2);
    _cfg_wr32((r5 + 0x30u), r1);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r5 + 0x34u), r0);
    r0 = (r5) + (0x2cu);
    r0 = __h18_call_002d78bc(r0, r1, r2, r3);
    r5 = (r5) + (0x18u);
    r0 = 0x4u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32((r4 + 0xdcu), s[16]);
    _cfg_wr8((r4 + 0xe0u), r7);
    _cfg_wr8((r6 + 0x18u), r7);
    _cfg_wr8((r6 + 0x22au), r8);
    r3 = _cfg_rd32(r9);
    r9 = (r4) + (0x20u);
    r6 = (r6) + (0x84u);
    r3 = (r3) + (0x1cu);
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r9 = (r4) + (0x18u);
    { u32 _b = r6;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = (r4) + (0x2cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
L_001d8014:;
    r0 = 0x447e88u;
    r2 = 0x42c80000u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r1 + 0x20u));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d803c; }
    s[0] = r0;
    s[1] = 0x41a00000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x20u), s[0]);
L_001d803c:;
    /* nop/hint */
    goto L_001d80a0;
L_001d80a0:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (!Z) { goto L_001d80cc; }
    r2 = 0xffu;
    r1 = 0xfu;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xfu;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
L_001d80cc:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r0);
    if (Z || (N != V)) { goto L_001d8d28; }
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    goto L_001d7b38;
L_001d80fc:;
    r0 = 0x0u;
    r0 = __h18_call_002a7604(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002819f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027054c(r0, r1, r2, r3);
    r5 = 0x0u;
L_001d8120:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0xa10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d8120; }
    r0 = _cfg_rd32((r4 + 0xa9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8198; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d8198; }
L_001d8158:;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_00265da4(r0, r1, r2, r3);
    r0 = (r5) + ((r5 << 4u));
    r0 = (r4) + ((r0 << 3u));
    r0 = _cfg_rd8((r0 + 0xb30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8184; }
    r0 = _cfg_rd32((r4 + 0xa9cu));
    r1 = r5;
    r0 = __h18_call_002642d0(r0, r1, r2, r3);
L_001d8184:;
    r0 = _cfg_rd32((r4 + 0xa9cu));
    r5 = (r5) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001d8158; }
L_001d8198:;
    r0 = _cfg_rd32((r4 + 0xa0cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
L_001d81a4:;
    r0 = _cfg_rd32((r4 + 0xbcu));
    r0 = __h18_call_00152af8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xd8u));
    /* nop/hint */
    r0 = __h18_call_00152af8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270514(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270458(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = 0x0u;
    r0 = (r0) + (0x1u);
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001d8d28;
L_001d81e4:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { r7 = r5; }
    _cfg_wr32((r4 + 0x10u), r0);
    if (!Z) { goto L_001d8d28; }
L_001d8200:;
    r6 = (r4) + ((r5 << 2u));
    { u32 _a = (r6 + 0xa10u); u32 _wb = (r6 + 0xa10u); r0 = _cfg_rd32(_a); r6 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8218; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32(r6, r7);
L_001d8218:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d8200; }
    r0 = _cfg_rd32((r4 + 0xa9cu));
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x29cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0xa90u), r7);
    if (Z) { goto L_001d8244; }
    r0 = __h18_call_0026407c(r0, r1, r2, r3);
    _cfg_wr32(r5, r7);
L_001d8244:;
    r0 = _cfg_rd32((r4 + 0xa0cu));
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x20cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8260; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32(r5, r7);
L_001d8260:;
    r0 = _cfg_rd32((r4 + 0xbcu));
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xd8u));
    /* nop/hint */
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270404(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270340(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270250(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d7bf8;
L_001d82a4:;
    r0 = 0x49f91cu;
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x24u), r1);
    _cfg_wr8((r0 + 0x25u), r1);
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = (r0) + (0x1u);
    r0 = 0x0u;
    goto L_001d8300;
L_001d82c4:;
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = 0x1d46f8u;
    r3 = (r0) - (0x64u);
    r2 = r3;
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (sp) + (0x40u);
    r0 = __h18_call_002a0c54(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00277dcc(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = 0x0u;
    r1 = (r1) + (0x1u);
L_001d8300:;
    _cfg_wr32((r4 + 0xcu), r1);
    goto L_001d5fcc;
L_001d8308:;
    r8 = 0x447060u;
    r0 = _cfg_rd32(r8);
    r0 = _cfg_rd32((r0 + 0x40u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (Z) { goto L_001d8d28; }
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = 0x1d4710u;
    r2 = (r0) - (0x64u);
    r3 = r2;
    r0 = (sp) + (0x40u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = (r4) + (0x800u);
    r2 = 0x1u;
    r1 = (r1) + (0x298u);
    r0 = (sp) + (0x40u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r7 = (r8) + (0x18u);
    r5 = 0x0u;
    r0 = (r7) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 - 0x190u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d7b38; }
L_001d8364:;
    r0 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V); }
    if (Z) { goto L_001d83c0; }
    r3 = (r0) - (0x64u);
    r1 = 0x1d472cu;
    r2 = r3;
    r0 = (sp) + (0x40u);
    _cfg_wr32(sp, r5);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r6 = _cfg_rd32(r8);
    r0 = (sp) + (0x40u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d83c0; }
    r1 = 0x1c0u;
    r0 = __h18_call_0029a2d0(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8((r6 + 0xa90u));
    r0 = (r6) + ((r0 << 2u));
    _cfg_wr32((r0 + 0xa10u), r1);
    r0 = _cfg_rd8((r6 + 0xa90u));
    r0 = (r0) + (0x1u);
    _cfg_wr8((r6 + 0xa90u), r0);
L_001d83c0:;
    r0 = _cfg_rd32((r4 + 0x40u));
    r5 = (r5) + (0x1u);
    r0 = (r7) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 - 0x190u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001d8364; }
    goto L_001d7b38;
L_001d83dc:;
    r7 = 0x447060u;
    r6 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r6 + 0x40u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xa98u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001d8d28; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_001d8430; }
L_001d8404:;
    r0 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0xa10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8424; }
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
L_001d8424:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d8404; }
L_001d8430:;
    /* nop/hint */
    r0 = __h18_call_002668dc(r0, r1, r2, r3);
    r7 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (!Z) { r8 = r5; }
    if (Z) { goto L_001d7bf8; }
L_001d844c:;
    r6 = (r7) + ((r5 << 2u));
    { u32 _a = (r6 + 0xa10u); u32 _wb = (r6 + 0xa10u); r0 = _cfg_rd32(_a); r6 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8480; }
    r1 = 0x1u;
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x1u;
    r0 = __h18_call_002e11bc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f4u), r8);
L_001d8480:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d844c; }
    goto L_001d7bf8;
L_001d8490:;
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x48u));
    r0 = __h18_call_0027d334(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    goto L_001d7c1c;
L_001d84ac:;
    /* nop/hint */
    r0 = __h18_call_0027c640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    goto L_001d7c1c;
L_001d84c4:;
    r0 = 0x1d4770u;
    r1 = 0x1c0u;
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0xbcu), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = 0x1d4788u;
    r1 = 0x1c0u;
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0xd8u), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r2 = _cfg_rd32((r4 + 0x48u));
    r1 = (r0) - (0x64u);
    r0 = (r4) + (0xecu);
    r0 = __h18_call_002668cc(r0, r1, r2, r3);
    r0 = (r4) + (0xecu);
    /* nop/hint */
    r0 = __h18_call_00397090(r0, r1, r2, r3);
    r0 = 0x447060u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x40u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0xecu));
    if (!Z) { r0 = (r0) & ~(0x1u); }
    if (Z) { r0 = (r0) | (0x1u); }
    _cfg_wr32((r4 + 0xecu), r0);
    r0 = __h18_call_00266c58(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    /* nop/hint */
    r0 = __h18_call_002667b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (!Z) { r3 = 0x0u; }
    if (Z) { r3 = 0xau; }
    if (Z) { r2 = 0x65u; }
    if (!Z) { r2 = r3; }
    r0 = __h18_call_0027b524(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x48u));
    r0 = __h18_call_00277f9c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    /* nop/hint */
    r0 = __h18_call_0027d77c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027d700(r0, r1, r2, r3);
    r0 = 0x447e88u;
    r1 = _cfg_rd32((r4 + 0x48u));
    r3 = _cfg_rd32(r0);
    r0 = 0x49f91cu;
    s[0] = _cfg_rd32((r3 + 0x4cu));
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r4 + 0x40u));
    r0 = __h18_call_0027d6e4(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x10u), r0);
    goto L_001d7c1c;
L_001d85b4:;
    r0 = (r4) + (0xecu);
    r0 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r0 = (r4) + (0xecu);
    r0 = __h18_call_00266704(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0790(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xa9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8620; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d8618; }
L_001d85f8:;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_00265da4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xa9cu));
    r5 = (r5) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001d85f8; }
L_001d8618:;
    /* nop/hint */
    r0 = __h18_call_002653ac(r0, r1, r2, r3);
L_001d8620:;
    r0 = 0x447e88u;
    s[2] = 0x3f800000u;
    r5 = 0x49f91cu;
    r1 = 0x1u;
    _cfg_wr32((r4 + 0xdcu), s[2]);
    _cfg_wr8((r4 + 0xe0u), r1);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r5 + 0x84u));
    { u32 _a = (r5 + 0x88u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r6 = (r0) + (0x1cu);
    s[0] = 0x43340000u;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r6 = (r0) + (0x28u);
    s[1] = 0x0u;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r6 = (r0) + (0x34u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    _cfg_wr32((r0 + 0x4cu), s[0]);
    _cfg_wr32((r0 + 0x50u), s[0]);
    _cfg_wr32((r4 + 0x50u), s[0]);
    _cfg_wr32((r4 + 0x90u), s[1]);
    r0 = __h18_call_00266c58(r0, r1, r2, r3);
    r6 = 0x0u;
    _cfg_wr8((r4 + 0xbu), r6);
    r0 = __h18_call_00276170(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x24u), r6);
    _cfg_wr8((r5 + 0x25u), r6);
    r0 = __h18_call_00276b74(r0, r1, r2, r3);
    r0 = 0x38u;
    s[0] = 0x42200000u;
    _cfg_wr8((r4 + 0xe1u), r6);
    _cfg_wr32((r4 + 0xe4u), r0);
    _cfg_wr32((r4 + 0xe8u), s[0]);
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xfu;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xfu;
    r0 = 0x1u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r6);
    /* nop/hint */
    goto L_001d7c1c;
L_001d86d4:;
    /* nop/hint */
    r0 = __h18_call_0026533c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r2 = 0x49f91cu;
    r3 = 0x0u;
    r1 = 0x1u;
    r4 = (r4) + (0xcu);
    _cfg_wr8((r2 + 0x18u), r3);
    _cfg_wr8((r2 + 0x229u), r1);
    r0 = 0xbu;
    _cfg_wr8((r2 + 0x22au), r1);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    goto L_001d8d28;
L_001d871c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d8750; }
    r0 = 0x447060u;
    r2 = 0x2u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0xccu));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_001d8788; }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xd0u), r1);
    _cfg_wr32((r0 + 0xccu), r2);
    _cfg_wr32((r0 + 0xd4u), r1);
L_001d8750:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (!Z) { goto L_001d8788; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x8u;
    r0 = __h18_call_00270770(r0, r1, r2, r3);
L_001d8788:;
    r0 = r4;
    r0 = __h18_call_00264b68(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r0);
    if (Z || (N != V)) { goto L_001d8d28; }
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = 0x49f990u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d87f4; }
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r2 = _cfg_rd8((r0 + 0x2u));
    r1 = _cfg_rd8s((r0 + 0x1u));
    r0 = _cfg_rd8s(r0);
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
L_001d87f4:;
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0xc8u, N, Z, C, V);
    if (N == V) { goto L_001d8810; }
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N == V) { r0 = 0x57u; }
    if (N == V) { goto L_001d43c8; }
L_001d8810:;
    r0 = 0x60u;
    goto L_001d43c8;
L_001d8818:;
    /* nop/hint */
    r0 = __h18_call_00270458(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027054c(r0, r1, r2, r3);
    r2 = 0x49fd14u;
    r0 = 0x49f91cu;
    r1 = _cfg_rd32(r2);
    _cfg_wr32((r4 + 0x40u), r1);
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r2 + 0x4u));
    _cfg_wr32((r4 + 0x48u), r1);
    _cfg_wr32((r0 + 0x4u), r1);
    r2 = _cfg_rd32((r2 + 0x8u));
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x48u));
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0x4u));
    r1 = r0;
    r0 = 0x447e88u;
    s[1] = r2;
    s[0] = 0x43340000u;
    r0 = _cfg_rd32(r0);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((r0 + 0x1cu), s[1]);
    r2 = _cfg_rd16s((r1 + 0x6u));
    s[1] = r2;
    r2 = (r0) + (0x20u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((r0 + 0x20u), s[1]);
    r1 = _cfg_rd16s((r1 + 0x8u));
    s[1] = r1;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((r0 + 0x24u), s[1]);
    r1 = _cfg_rd32((r0 + 0x1cu));
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r2 = (r0) + (0x2cu);
    _cfg_wr32((r0 + 0x28u), r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    _cfg_wr32((r0 + 0x34u), r1);
    _cfg_wr32((r0 + 0x4cu), s[0]);
    _cfg_wr32((r0 + 0x50u), s[0]);
    r0 = (r0) + (0x38u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    goto L_001d7c1c;
L_001d88d8:;
    /* nop/hint */
    r0 = __h18_call_00270340(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d7c1c;
L_001d88ec:;
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (!Z) { r3 = 0x0u; }
    if (Z) { r3 = 0xau; }
    if (Z) { r2 = 0x65u; }
    if (!Z) { r2 = r3; }
    r0 = __h18_call_0027b524(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00266c58(r0, r1, r2, r3);
    r0 = (r4) + (0xecu);
    /* nop/hint */
    r0 = __h18_call_00264670(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r2 = _cfg_rd32((r4 + 0x48u));
    r1 = (r0) - (0x64u);
    r0 = (r4) + (0xecu);
    r0 = __h18_call_002668cc(r0, r1, r2, r3);
    r0 = (r4) + (0xecu);
    /* nop/hint */
    r0 = __h18_call_00266704(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d7c1c;
L_001d8968:;
    /* nop/hint */
    r0 = __h18_call_0027cedc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = 0x0u;
    r0 = __h18_call_0027ceb8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d7c1c;
L_001d8988:;
    /* nop/hint */
    r0 = __h18_call_0027c640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8d28; }
    goto L_001d7c1c;
L_001d89a0:;
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d89c4; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001d89c4:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d89e8; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001d89e8:;
    /* nop/hint */
    r0 = __h18_call_00276ba4(r0, r1, r2, r3);
    r1 = 0x8u;
    r0 = 0x0u;
    r0 = __h18_call_00276bd8(r0, r1, r2, r3);
    r0 = 0x447060u;
    r2 = 0x3u;
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r1 + 0xccu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_001d8a24; }
    r0 = 0x0u;
    _cfg_wr32((r1 + 0xd0u), r0);
    _cfg_wr32((r1 + 0xccu), r2);
    _cfg_wr32((r1 + 0xd4u), r0);
L_001d8a24:;
    r2 = 0x49f91cu;
    r1 = 0x0u;
    r0 = 0xbu;
    _cfg_wr8((r2 + 0x18u), r1);
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d8d28;
L_001d8a54:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d8a88; }
    r0 = 0x447060u;
    r2 = 0x2u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0xccu));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_001d8a88; }
    r1 = 0x0u;
    _cfg_wr32((r0 + 0xd0u), r1);
    _cfg_wr32((r0 + 0xccu), r2);
    _cfg_wr32((r0 + 0xd4u), r1);
L_001d8a88:;
    r0 = r4;
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00264b68(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r0);
    if (!Z && (N == V)) { r0 = 0x5eu; }
    if (!Z && (N == V)) { goto L_001d6f04; }
    goto L_001d8d28;
L_001d8ac4:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d8af0; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
L_001d8af0:;
    r0 = r4;
    r0 = __h18_call_0026617c(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00264b68(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00265e24(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d8b54; }
    goto L_001d8d28;
L_001d8b30:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x4u; }
    if (Z) { r0 = __h18_call_00270298(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r0);
    if (Z || (N != V)) { goto L_001d8d28; }
L_001d8b54:;
    r0 = 0x60u;
    goto L_001d6f04;
L_001d8b5c:;
    r0 = 0x0u;
    r0 = __h18_call_002a7604(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002819f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027054c(r0, r1, r2, r3);
    r5 = 0x0u;
L_001d8b80:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0xa10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d8b80; }
    r0 = _cfg_rd32((r4 + 0xa9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8bf8; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d8bf8; }
L_001d8bb8:;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_00265da4(r0, r1, r2, r3);
    r0 = (r5) + ((r5 << 4u));
    r0 = (r4) + ((r0 << 3u));
    r0 = _cfg_rd8((r0 + 0xb30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8be4; }
    r0 = _cfg_rd32((r4 + 0xa9cu));
    r1 = r5;
    r0 = __h18_call_002642d0(r0, r1, r2, r3);
L_001d8be4:;
    r0 = _cfg_rd32((r4 + 0xa9cu));
    r5 = (r5) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001d8bb8; }
L_001d8bf8:;
    r0 = _cfg_rd32((r4 + 0xa0cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r0 = (r4) + (0xecu);
    /* nop/hint */
    r0 = __h18_call_00264670(r0, r1, r2, r3);
    r0 = (r4) + (0xecu);
    /* nop/hint */
    r0 = __h18_call_00397120(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xbcu));
    /* nop/hint */
    r0 = __h18_call_00152af8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xd8u));
    /* nop/hint */
    r0 = __h18_call_00152af8(r0, r1, r2, r3);
    r0 = 0x49f3f0u;
    /* nop/hint */
    r0 = __h18_call_00263eac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270514(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270458(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0032b5a0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x9acu));
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x1acu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8c84; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_001d8c84:;
    r0 = _cfg_rd32((r4 + 0x9b8u));
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x1b8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8ca4; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_001d8ca4:;
    r0 = _cfg_rd32((r4 + 0x9b0u));
    r5 = (r4) + (0x9b0u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8cc0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_001d8cc0:;
    r0 = _cfg_rd32((r4 + 0x9b4u));
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x1b4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8ce0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_001d8ce0:;
    /* nop/hint */
    r0 = __h18_call_0027de14(r0, r1, r2, r3);
    r1 = 0x49f91cu;
    r0 = 0x0u;
    _cfg_wr8((r1 + 0x284u), r0);
    _cfg_wr8((r1 + 0x22du), r0);
    r1 = _cfg_rd32((r4 + 0xcu));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0xcu), r1);
    r4 = (r4 + 0xcu);
    _cfg_wr32((r4 + 0x4u), r0);
    goto L_001d8d28;
L_001d8d0c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { r7 = r5; }
    _cfg_wr32((r4 + 0x10u), r0);
    if (Z) { goto L_001d8d38; }
L_001d8d28:;
    sp = (sp) + (0x144u);
    r0 = 0x0u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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
L_001d8d38:;
    r6 = (r4) + ((r5 << 2u));
    { u32 _a = (r6 + 0xa10u); u32 _wb = (r6 + 0xa10u); r0 = _cfg_rd32(_a); r6 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8d50; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32(r6, r7);
L_001d8d50:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d8d38; }
    r0 = _cfg_rd32((r4 + 0xa9cu));
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x29cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8d78; }
    r0 = __h18_call_0026407c(r0, r1, r2, r3);
    _cfg_wr32(r5, r7);
L_001d8d78:;
    r0 = _cfg_rd32((r4 + 0xa0cu));
    r5 = (r4) + (0x800u);
    r5 = (r5) + (0x20cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8d94; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32(r5, r7);
L_001d8d94:;
    r0 = _cfg_rd32((r4 + 0xbcu));
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xd8u));
    /* nop/hint */
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    r0 = (r4) + (0xecu);
    /* nop/hint */
    r0 = __h18_call_002b01a0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270404(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270340(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00270250(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00275c2c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_003338b4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + (0x1u);
    goto L_001d43c8;
L_001d8dfc:;
    r5 = 0x49f91cu;
    r0 = _cfg_rd8((r5 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8e50; }
    r0 = __h18_call_002701c4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00287e9c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027007c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026fd14(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d8e50; }
    r0 = __h18_call_002c0b94(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x2u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001d8f00; }
L_001d8e50:;
    r0 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d90dc; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { goto L_001d8e7c; }
    r0 = __h18_call_00287afc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d8f44; }
L_001d8e7c:;
    r1 = 0x0u;
    r0 = (~(0x0u));
    _cfg_wr8(sp, r1);
    _cfg_wr16((sp + 0x4u), r0);
    _cfg_wr16((sp + 0x8u), r0);
    _cfg_wr8((sp + 0xcu), r1);
    _cfg_wr16((sp + 0x2u), r0);
    _cfg_wr16((sp + 0x6u), r0);
    _cfg_wr16((sp + 0xau), r0);
    _cfg_wr16((sp + 0xeu), r1);
    _cfg_wr16((sp + 0x10u), r1);
    r0 = __h18_call_002faf3c(r0, r1, r2, r3);
    _cfg_wr16((sp + 0x2u), r0);
    r0 = 0x447e88u;
    r1 = _cfg_rd32((r4 + 0x48u));
    r0 = _cfg_rd32(r0);
    s[1] = _cfg_rd32((r0 + 0x24u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r0 = __h18_call_001e446c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001d9000; case 1u: goto L_001d8f68; case 2u: goto L_001d8f7c; case 3u: goto L_001d8f90; case 4u: goto L_001d8fa4; case 5u: goto L_001d9014; case 6u: goto L_001d9028; case 7u: goto L_001d8fb8; case 8u: goto L_001d8fcc; case 9u: goto L_001d8fa4; default: break; } }
    goto L_001d8fe0;
L_001d8f00:;
    /* nop/hint */
    r0 = __h18_call_0026fc24(r0, r1, r2, r3);
    r0 = 0xfu;
    /* nop/hint */
    r0 = __h18_call_0029c650(r0, r1, r2, r3);
    r0 = 0x0u;
    r1 = 0x1u;
    r2 = (~(0x0u));
    _cfg_wr8((r5 + 0x34u), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = (0x1d8f30u) + (0x25cu);
    r2 = 0x20u;
    { u32 _a = r1; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = sp;
    r0 = 0x4u;
    goto L_001d9070;
L_001d8f44:;
    r0 = r6;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0x48u));
    r0 = __h18_call_0026fbd0(r0, r1, r2, r3);
    sp = (sp) + (0x144u);
    r0 = (~(0x0u));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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
L_001d8f68:;
    r1 = 0x1u;
    r0 = 0x4u;
    _cfg_wr16((sp + 0xeu), r1);
    _cfg_wr16((sp + 0x10u), r0);
    goto L_001d9038;
L_001d8f7c:;
    r1 = 0x5u;
    r0 = 0x1du;
    _cfg_wr16((sp + 0xeu), r1);
    _cfg_wr16((sp + 0x10u), r0);
    goto L_001d9038;
L_001d8f90:;
    r1 = 0x1u;
    r0 = 0x5u;
    _cfg_wr16((sp + 0xeu), r1);
    _cfg_wr16((sp + 0x10u), r0);
    goto L_001d9038;
L_001d8fa4:;
    r1 = 0x5u;
    r0 = 0x1fu;
    _cfg_wr16((sp + 0xeu), r1);
    _cfg_wr16((sp + 0x10u), r0);
    goto L_001d9038;
L_001d8fb8:;
    r1 = 0x5u;
    r0 = 0x1eu;
    _cfg_wr16((sp + 0xeu), r1);
    _cfg_wr16((sp + 0x10u), r0);
    goto L_001d9038;
L_001d8fcc:;
    r1 = 0x5u;
    r0 = 0x23u;
    _cfg_wr16((sp + 0xeu), r1);
    _cfg_wr16((sp + 0x10u), r0);
    goto L_001d9038;
L_001d8fe0:;
    r0 = _cfg_rd32((r4 + 0x40u));
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (Z) { goto L_001d9000; }
    (void)_cfg_sub_f(r0, 0x66u, N, Z, C, V);
    if (Z) { goto L_001d9014; }
    (void)_cfg_sub_f(r0, 0x67u, N, Z, C, V);
    if (Z) { goto L_001d9028; }
    goto L_001d9038;
L_001d9000:;
    r1 = 0x1u;
    r0 = 0x6u;
    _cfg_wr16((sp + 0xeu), r1);
    _cfg_wr16((sp + 0x10u), r0);
    goto L_001d9038;
L_001d9014:;
    r1 = 0x5u;
    r0 = 0x24u;
    _cfg_wr16((sp + 0xeu), r1);
    _cfg_wr16((sp + 0x10u), r0);
    goto L_001d9038;
L_001d9028:;
    r1 = 0x5u;
    r0 = 0x26u;
    _cfg_wr16((sp + 0xeu), r1);
    _cfg_wr16((sp + 0x10u), r0);
L_001d9038:;
    r0 = _cfg_rd16((sp + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d9078; }
    r0 = 0x1u;
    _cfg_wr8(sp, r0);
    r0 = 0x0u;
    r0 = __h18_call_0026fca0(r0, r1, r2, r3);
L_001d9054:;
    r0 = _cfg_rd32((r4 + 0x40u));
    r2 = 0x12u;
    r1 = sp;
    _cfg_wr16((sp + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x48u));
    _cfg_wr16((sp + 0xau), r0);
    r0 = 0x5u;
L_001d9070:;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    goto L_001d9178;
L_001d9078:;
    /* nop/hint */
    r0 = __h18_call_0026fbc0(r0, r1, r2, r3);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr16((sp + 0x2u), r0);
    if (Z) { goto L_001d90b4; }
    r0 = __h18_call_0026fbc0(r0, r1, r2, r3);
    _cfg_wr16((sp + 0x2u), r0);
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8(sp, r1);
    r0 = __h18_call_0027db24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001d9054;
L_001d90b4:;
    r0 = _cfg_rd32((r4 + 0x44u));
    _cfg_wr16((sp + 0x2u), r0);
    r0 = 0x64u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4bu, N, Z, C, V);
    if (!C) { r0 = 0x3u; }
    if (!C) { _cfg_wr8((sp + 0xcu), r0); }
    r0 = 0x2u;
    _cfg_wr32((r5 + 0x280u), r0);
    goto L_001d9054;
L_001d90dc:;
    r0 = _cfg_rd8((r4 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d9110; }
    r0 = _cfg_rd32((r5 + 0x54u));
    r1 = (~(0x0u));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (r5) + (0x5cu);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r2 = 0x20u;
    r1 = sp;
    r0 = 0x4u;
    goto L_001d9070;
L_001d9110:;
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0xc8u, N, Z, C, V);
    if (N != V) { goto L_001d9138; }
    r0 = (r0) - (0xc8u);
    _cfg_wr32(sp, r0);
    r2 = 0x4u;
    r1 = sp;
    r0 = 0xeu;
    goto L_001d9070;
L_001d9138:;
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001d9158; }
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    r2 = 0x0u;
    r1 = r2;
    if (N != V) { r0 = 0x6u; }
    if (N == V) { r0 = 0x8u; }
    goto L_001d9070;
L_001d9158:;
    r0 = 0x447060u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = 0xfu;
    /* nop/hint */
    r0 = __h18_call_0029c650(r0, r1, r2, r3);
L_001d9178:;
    sp = (sp) + (0x144u);
    r0 = (~(0x0u));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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

} // namespace smt4::script
