#include "ui/status_down.h"
#include "ui/status.h"
#include "engine/asd_symbols.h"
#include <cstring>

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

extern "C" u32 __h18_call_00221544(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00221544"); // 0x00221544
extern "C" u32 __h18_call_0026ad50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026ad50"); // 0x0026ad50
extern "C" u32 __h18_call_0026ada8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026ada8"); // 0x0026ada8
extern "C" u32 __h18_call_0026adcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026adcc"); // 0x0026adcc
extern "C" u32 __h18_call_0026b01c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_PopFirstSubIdA"); // 0x0026b01c
extern "C" u32 __h18_call_0026b0d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_SetupTouchRegions"); // 0x0026b0d0
extern "C" u32 __h18_call_00288408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetSubMenuState"); // 0x00288408
extern "C" u32 __h18_call_00288700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00288700"); // 0x00288700
extern "C" u32 __h18_call_002890d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002890d0"); // 0x002890d0
extern "C" u32 __h18_call_002923d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002923d0"); // 0x002923d0
extern "C" u32 __h18_call_00293d64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_HandleLRPrompt"); // 0x00293d64
extern "C" u32 __h18_call_002954cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002954cc"); // 0x002954cc
extern "C" u32 __h18_call_00295624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295624"); // 0x00295624
extern "C" u32 __h18_call_00296154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296154"); // 0x00296154
extern "C" u32 __h18_call_00297128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00297128"); // 0x00297128
extern "C" u32 __h18_call_00299558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00299558"); // 0x00299558
extern "C" u32 __h18_call_0029af30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetMainMenuId"); // 0x0029af30
extern "C" u32 __h18_call_0029af4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetSelectedActorPtr"); // 0x0029af4c
extern "C" u32 __h18_call_0029bfec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_Close"); // 0x0029bfec
extern "C" u32 __h18_call_0029cbec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cbec"); // 0x0029cbec
extern "C" u32 __h18_call_0029d8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8c0"); // 0x0029d8c0
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_0029e3bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e3bc"); // 0x0029e3bc
extern "C" u32 __h18_call_0029e3d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e3d0"); // 0x0029e3d0
extern "C" u32 __h18_call_0029e41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e41c"); // 0x0029e41c
extern "C" u32 __h18_call_0029e468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e468"); // 0x0029e468
extern "C" u32 __h18_call_0029e48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e48c"); // 0x0029e48c
extern "C" u32 __h18_call_0029e5c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029e5c8"); // 0x0029e5c8
extern "C" u32 __h18_call_0029e63c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("SortMenu_Init"); // 0x0029e63c
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_0029ebdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ebdc"); // 0x0029ebdc
extern "C" u32 __h18_call_0029ec6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029ec6c"); // 0x0029ec6c
extern "C" u32 __h18_call_0029edfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029edfc"); // 0x0029edfc
extern "C" u32 __h18_call_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0f4"); // 0x0029f0f4
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_0029f278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f278"); // 0x0029f278
extern "C" u32 __h18_call_0029f878(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f878"); // 0x0029f878
extern "C" u32 __h18_call_0029fae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fae8"); // 0x0029fae8
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0fac"); // 0x002a0fac
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b91c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b91c4"); // 0x002b91c4
extern "C" u32 __h18_call_002b9220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9220"); // 0x002b9220
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bc200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc200"); // 0x002bc200
extern "C" u32 __h18_call_002bc26c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc26c"); // 0x002bc26c
extern "C" u32 __h18_call_002bd020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd020"); // 0x002bd020
extern "C" u32 __h18_call_002bd258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd258"); // 0x002bd258
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bf9e8"); // 0x002bf9e8
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c1830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1830"); // 0x002c1830
extern "C" u32 __h18_call_0032c4bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_SortItemList"); // 0x0032c4bc



extern "C" u32 __h18_call_00187014(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_DrawPartyAndSubViews"); // 0x00187014
extern "C" u32 __h18_call_00204d6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00204d6c"); // 0x00204d6c
extern "C" u32 __h18_call_0026ace0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026ace0"); // 0x0026ace0
extern "C" u32 __h18_call_002890d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002890d0"); // 0x002890d0
extern "C" u32 __h18_call_00290c38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00290c38"); // 0x00290c38
extern "C" u32 __h18_call_0029a418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a418"); // 0x0029a418
extern "C" u32 __h18_call_0029a504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a504"); // 0x0029a504
extern "C" u32 __h18_call_0029a520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_DrawPartySlotRow"); // 0x0029a520
extern "C" u32 __h18_call_0029adf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_DrawLRPrompts"); // 0x0029adf0
extern "C" u32 __h18_call_0029af30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetMainMenuId"); // 0x0029af30
extern "C" u32 __h18_call_0029af4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetSelectedActorPtr"); // 0x0029af4c
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_0029ec6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029ec6c"); // 0x0029ec6c
extern "C" u32 __h18_call_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0f4"); // 0x0029f0f4
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_002b6a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b6a98"); // 0x002b6a98
extern "C" u32 __h18_call_002b7118(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7118"); // 0x002b7118
extern "C" u32 __h18_call_002b792c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b792c"); // 0x002b792c
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002be16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002be16c"); // 0x002be16c
extern "C" u32 __h18_call_002be548(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be548"); // 0x002be548
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002be828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be828"); // 0x002be828
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_0032be34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_DrawSkillList"); // 0x0032be34


extern "C" u32 __h18_call_0029ad98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029ad98"); // 0x0029ad98
extern "C" u32 __h18_call_002b0824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b0824"); // 0x002b0824
extern "C" u32 __h18_call_0029cb94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029cb94"); // 0x0029cb94
extern "C" u32 __h18_call_0029df14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029df14"); // 0x0029df14
extern "C" u32 __h18_call_0029d8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8e4"); // 0x0029d8e4
extern "C" u32 __h18_call_002bcff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bcff0"); // 0x002bcff0
extern "C" u32 __h18_call_002b6f74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b6f74"); // 0x002b6f74
extern "C" u32 __h18_call_0029ac70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029ac70"); // 0x0029ac70
extern "C" u32 __h18_call_0029abc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029abc0"); // 0x0029abc0
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c

namespace smt4::ui {

// 0x002C32F8 copies its ten trailing arguments verbatim; table pointers are
// passed as their 32-bit address words.
static inline u32 SpriteTableWord(const void* pointer) {
    return static_cast<u32>(reinterpret_cast<std::uintptr_t>(pointer));
}

StatusDownWork* g_StatusDownWork = nullptr; // 0x0044E190

struct ItemTableEntry {
    u16 id;          // +0x00
    u8  category;    // +0x02
    u8  rarity;      // +0x03
    u16 unk_04;      // +0x04
    u16 flags;       // +0x06 (bit 0: valid/usable)
    u8  unk_08[0x30];// +0x08..+0x38
    u16 skill_id;    // +0x38
};

struct SkillTableEntry {
    u8  unk_00[0x22];// +0x00..+0x22
    s16 cost_raw;    // +0x22
    u8  unk_24[0x0E];// +0x24..+0x32
    u16 sort_order;  // +0x32
};

struct UiLayoutRect {
    s16 w;           // +0x00
    s16 h;           // +0x02
};

struct UiLayoutNode {
    u8  unk_00[8];   // +0x00..+0x08
    s16 x;           // +0x08
    s16 y;           // +0x0A
    const UiLayoutRect* rect; // +0x0C
};

// External engine / AsdSDK / UI helper routines referenced by StatusDown.cpp
extern "C" {
    void* AsdMem_Alloc(u32 align, u32 line, u32 zero_flag, u32 size, u32 flag);     // 0x002c4b84
    void  AsdMem_Zero(void* ptr, u32 size);                                         // 0x002c4b30
    void  AsdMem_Copy(void* dst, const void* src, u32 size);
    s32   camp_func_0029f0f4(void* cursor);
    s32   camp_func_0029f248(void* cursor);                        // 0x002c5ff4
    void* camp_func_00257744(u32 id);
    void* camp_func_002b9364(u32 id);
    s32   func_00257678(s32 cost_raw);
    void  AsdMem_FreeWork(void* ptr);                                               // 0x002c4360
    void  camp_func_002c4450(void* ptr, u32 size, s32 val);                         // 0x002c4450

    void* AsdTask_CreateCalc(const char* name, u32 prio, u32 a2, u32 a3,
                             void (*cb)(void*), u32 a5, u32 a6);                    // 0x002c5978
    void* AsdTask_CreateDraw(const char* name, u32 prio, u32 a2, u32 a3,
                             void (*cb)(void*), u32 a5, u32 a6, void* parent);      // 0x002c4c00
    void  AsdTask_DestroyPair(void* calc_task, u32 mode);                           // 0x002c45b8

    void* AsdText_CreateDefault(u32 arg0);                                          // 0x002bda1c
    void  AsdText_SetAlpha(void* text_handle, u32 alpha);                           // 0x002bda10
    void  AsdText_SetColorAndScale(void* text_handle, u32 a1, u32 rgba, f32 scale); // 0x002bda00
    void  AsdText_SetMessageSource(void* text_handle, u32 mode, s32 mask,
                                   u32 a3, u32 a4, const void* msg_data, s32 id);   // 0x00296d8c
    s32   AsdText_GetLineCount(void* text_handle) __asm__("engine_func_002b787c"); // 0x002b787c
    void  AsdText_DestroyHandle(void* text_handle);                                 // 0x002a7b50

    // UiSpriteGroup_Init / UiSpriteGroup_BindTable are declared canonically in
    // engine/asd_symbols.h (0x002C3344 / 0x002C32F8).

    void  UiAnimSprite_Setup(UiAnimSprite* sprite, u32 res_group_id, s32 idx,
                             void* sprite_group, u32 flag, f32 scale);              // 0x002bdb2c
    void  UiAnimSprite_SetupEx(UiAnimSprite* sprite, u32 res_group_id, s32 idx,
                               u32 sub_id, void* sprite_group, u32 a5, f32 scale);  // 0x002bf0a8
    void  UiAnimSprite_SetAnim(UiAnimSprite* sprite, s32 anim_idx, s32 mode);       // 0x002bdac0
    void  UiAnimSprite_SetLayer(UiAnimSprite* sprite, s32 layer);                   // 0x002bf030
    s32   UiAnimSprite_GetPosX(const UiAnimSprite* sprite);                         // 0x002bef7c
    s32   UiAnimSprite_GetPosY(const UiAnimSprite* sprite);                         // 0x002bef70
    void  UiSprite_SetGlobalAlpha(f32 alpha);                                       // 0x002bf710
    void  UiSprite_DrawNode(u32 screen, u32 group_id, u32 node_id,
                            s32 x, s32 y, s32 prio);                                // 0x002bf460
    void  UiSprite_DrawPanel(u32 screen, u32 group_id, u32 panel_id,
                             s32 x, s32 y, s32 prio);                               // 0x002bf558
    void  UiScissor_SetRect(s32 x, s32 y, s32 w, s32 h, s32 enable);                // 0x0029a418
    void  UiFont_FormatString(char* dst, const char* fmt, ...);                     // 0x002be7fc
    void  UiFont_DrawText(u32 font_id, u32 rgba, const char* text,
                          f32 x, f32 y, f32 scale_x, f32 rot, f32 scale_y);         // 0x002be77c
    void  UiFont_DrawFormatted(u32 screen, s32 x, s32 y, s32 mode, s32 width,
                               s32 prio, const char* fmt, s32 val);                 // 0x002be16c
    void  UiSkill_DrawItemIconAndCount(s32 item_id, s32 x, s32 y, s32 prio, s32 a4);// 0x002b6a98
    void  UiSkill_DrawSkillCostAndInfo(u16 skill_id, s32 x, s32 y, s32 prio);       // 0x002e1e60
    // 5th/6th arguments are the integer draw-bars gate and row offset.
    void  UiParty_DrawDemonBars(s16 demon_id, s32 x, s32 y, s32 prio,
                                s32 draw_bars, s32 a5);                             // 0x002b6f74
    void  UiScrollBar_Draw(UiListCursor* cursor, s32 x, s32 y, u32 group_id,
                           s32 up_h, s32 down_h, u32 a6, u32 a7,
                           u32 a8, u32 a9, u32 a10, s32 btn_h,
                           s32 up_h2, s32 down_h2, s32 prio, s32 a15);              // 0x00290c38

    void  UiListCursor_Setup(UiListCursor* cursor, s32 total_items,
                             s32 visible_rows, s32 cols, s32 wrap_row, s32 repeat); // 0x0029fae8
    s32   UiListCursor_GetRowCount(const UiListCursor* cursor);                     // 0x0029f0f4
    s32   UiListCursor_GetSelectedRow(const UiListCursor* cursor);                  // 0x0029f248
    s32   UiListCursor_GetScrollOffset(const UiListCursor* cursor);                 // 0x0029f260
    void  UiListCursor_SetSelectedRow(UiListCursor* cursor, s32 row);               // 0x0029edfc
    void  UiListCursor_SetSelectedCol(UiListCursor* cursor, s32 col);               // 0x0029eb58
    void  UiListCursor_ResetScroll(UiListCursor* cursor, s32 pos);                  // 0x0020fe24

    s32   UiTouch_GetRegionTouchState(s16 handle);                                  // 0x0029d8fc
    s32   UiCursor_HandleInput(UiListCursor* cursor);                               // 0x0029e3bc
    bool  UiAnimSprite_UpdateCalc(UiAnimSprite* sprite, s32 mode);                  // 0x002b9220
    void  UiAnimSprite_StepAnimation(UiAnimSprite* sprite);                         // 0x002bf9f0

    s16   UiTouch_RegisterRegion(u32 group_id, u32 node_id);                        // 0x002b88c4
    s16   UiTouch_RegisterRectRegion(s32 x, s32 y, s32 w, s32 h);                   // 0x0029e2f4
    const UiLayoutNode* camp_func_002bf6d0(u32 group, u32 node_id);                // 0x002bf6d0
    void  UiTouch_UnregisterLastRegion();                                           // 0x002b9008
    s32   Camp_GetTransitionDir();                                                  // 0x0029e2b0
    void  Camp_SetFadeColor(u32 screen, u32 rgba);                                  // 0x0029f10c
    s32   Camp_GetSubMenuState();                                                   // 0x00288408
    s32   Camp_GetMainMenuId();                                                     // 0x0029af30
    const u16* Camp_GetSelectedActorPtr();                                          // 0x0029af4c
    bool  Camp_IsActorPlayer(u16 actor_id);                                         // 0x0029ec6c
    bool  Camp_CanShowLRPrompts();                                                  // 0x00288700
    void  Sound_PlaySE(s32 se_id);                                                  // 0x002b8b78
    const void* Msg_GetCommonArchive(u32 archive_id);                               // 0x002b49d8
    const void* Msg_GetEntryFromBundle(const void* bundle, s32 msg_index);          // 0x00389294
    // Keep these comparator calls bound to the names present in the function
    // ledger so asm_diff can resolve their ARM call relocations.
    const SkillTableEntry* Skill_GetTableEntry(u16 skill_id)
        asm("camp_func_00257744");                                                  // 0x00257744
    void* Battle_GetTalkEntry(u32 id)
        asm("camp_func_002b9364");                                                  // 0x002b9364
    s32   Skill_CalcNormalizedCost(s16 raw_cost);                                   // 0x00257678
    const char* Skill_GetNameString(u16 skill_id);                                  // 0x0026ad50
    s32   Party_GetDemonLevel(s32 demon_id);                                        // 0x0028d498
    s32   Party_GetDemonOrderNumber(s32 demon_id, s32 flag);                        // 0x0029ac70
    s32   Party_GetDemonActiveIndex(s32 demon_id);                                  // 0x0029abc0
    const u8* Party_GetDemonWorkPtr(s32 demon_id);                                  // 0x002ae3f0
    const char* camp_func_002bcff0(s32 demon_id);                                   // 0x002bcff0
    const u8* Camp_GetSortConfig();                                                 // 0x002a0fac
    bool  Flag_CheckEventBit(u32 flag_id);                                          // 0x002c0ba8
    bool  Category_IsUnlocked(u16 category_id);                                     // 0x00262edc
    bool  Category_HasItems(u32 category_id);                                       // 0x002890d0
    void  Camp_SetSubHeaderMode(u32 mode);                                          // 0x002a0ea8
    s32   Category_GetVisibleRowLimit();                                            // 0x0026ace0

    static inline void qsort_arm(void* base, s32 nmemb, u32 size,
                                 s32 (*compar)(const void*, const void*)) {         // 0x002b7f0a (Thumb)
        reinterpret_cast<void (*)(void*, s32, u32,
                                  s32 (*)(const void*, const void*))>(0x002b7f0bu)(
            base, nmemb, size, compar);
    }
    s32   SkillSort_ByNameDesc(const void*, const void*);                           // 0x002dca04
    s32   ItemSort_ByCountAsc(const void*, const void*);                            // 0x001d1bb8
    s32   ItemSort_ByCountDesc(const void*, const void*);                           // 0x002c6d30
    s32   ItemSort_ByNameAsc(const void*, const void*);                             // 0x001f61a4
    s32   ItemSort_ByNameDesc(const void*, const void*);                            // 0x002dca98

    extern const u8 g_StatusDownSpriteTable[];                                      // 0x00407d58
    extern u8* g_AsdGpuState;                                                       // 0x0044ea00
}

// Canonical 0x002BF6D0 returns `const void*`; offset-compatible view used by
// this TU (x +0x08, y +0x0A, rect pointer +0x0C).
static inline const UiLayoutNode* LayoutNode(u32 group_id, u32 node_id) {
    return static_cast<const UiLayoutNode*>(UiLayout_GetNode(group_id, node_id));
}

static inline void GpuModeSlotSet(u32 slot_offset, u32 value) {
    u8* slot = g_AsdGpuState + 0x1000 + slot_offset;
    const u32 index = *reinterpret_cast<u32*>(slot);
    u32* entry = reinterpret_cast<u32*>(slot + 8 + index * 4);
    const u32 old = *entry;
    *entry = value;
    if (*reinterpret_cast<u8*>(slot + 0x18) != 0 || old != value) {
        reinterpret_cast<void (*)()>(
            *reinterpret_cast<u32*>(slot + 0x1C))();
        *reinterpret_cast<u8*>(slot + 0x18) = 0;
    }
}

// DECOMP_FUNC(0x001ddab4, 68)
void StatusDown_OpenDefaultView() {
    auto* work = g_StatusDownWork;
    UiAnimSprite_SetAnim(&work->panel_sprites[0], 1, 0);
    work = g_StatusDownWork;
    work->state_timer = 0;
    u32 prev = work->state;
    work->state = 1;
    work->prev_state = prev;
    work->sub_state = 3;
}

// DECOMP_FUNC(0x001ee5a4, 548)
void StatusDown_PopulateSkillList(const u8* skill_bitfield) {
    auto* work = g_StatusDownWork;
    work->skill_count = 0;
    work->skill_total = 0;
    AsdMem_Zero(work->skill_entries, sizeof(work->skill_entries));

    for (u16 i = 0; i < 0x500; ++i) {
        const auto* entry = static_cast<const ItemTableEntry*>(Battle_GetTalkEntry(i));
        if (entry == nullptr) {
            continue;
        }
        if ((entry->flags & 1) == 0 || entry->skill_id == 0) {
            continue;
        }
        const u16 sid = entry->skill_id;
        if ((skill_bitfield[sid >> 3] & (1u << (sid & 7))) != 0) {
            const s16 idx = work->skill_count;
            work->skill_entries[idx].id = entry->id;
            work->skill_entries[idx].value = entry->skill_id;
            work->skill_count = static_cast<s16>(idx + 1);
        }
        work->skill_total = static_cast<s16>(work->skill_total + 1);
    }

    UiListCursor_Setup(&work->skill_cursor, work->skill_count, 11, 1, 0, 1);

    auto* w = g_StatusDownWork;
    const u8* sort_cfg = Camp_GetSortConfig();
    const u8 skill_sort = sort_cfg[0x15];
    const u8 sort_key = skill_sort & 0x7F;
    const bool desc = (skill_sort >> 7) != 0;

    if (sort_key == 1) {
        qsort_arm(w->skill_entries, w->skill_count, sizeof(StatusDownListEntry),
                  desc ? StatusDown_SkillSortByIdDesc : StatusDown_SkillSortByIdAsc);
    } else if (sort_key == 0x21) {
        qsort_arm(w->skill_entries, w->skill_count, sizeof(StatusDownListEntry),
                  desc ? StatusDown_SkillSortByCostDesc : StatusDown_SkillSortByCostAsc);
    } else if (sort_key == 3) {
        qsort_arm(w->skill_entries, w->skill_count, sizeof(StatusDownListEntry),
                  desc ? SkillSort_ByNameDesc : StatusDown_SkillSortByNameAsc);
    }

    work->needs_refresh = 1;
}

// DECOMP_FUNC(0x001ee7c8, 384)
void StatusDown_PopulateItemList(const u8* item_counts) {
    auto* work = g_StatusDownWork;
    work->item_count = 0;
    work->item_nonzero_count = 0;
    AsdMem_Zero(work->item_entries, sizeof(work->item_entries));

    for (u16 i = 0; i < 0x500; ++i) {
        const auto* entry = static_cast<const ItemTableEntry*>(Battle_GetTalkEntry(i));
        if (entry == nullptr || (entry->flags & 1) == 0) {
            continue;
        }
        const u16 item_id = entry->id;
        const u8 qty = item_counts[item_id];
        if (qty == 0) {
            continue;
        }
        const s16 idx = work->item_count;
        work->item_entries[idx].id = item_id;
        work->item_entries[idx].value = qty;
        if (qty != 0) {
            work->item_nonzero_count = static_cast<s16>(work->item_nonzero_count + 1);
        }
        work->item_count = static_cast<s16>(idx + 1);
    }

    UiListCursor_Setup(&work->item_cursor, work->item_count, 9, 4, 1, 1);

    if (work->item_count > 0 &&
        work->item_count <= (work->item_saved_col + (work->item_saved_row << 2))) {
        const s16 new_row = static_cast<s16>((work->item_count - 1) / 4);
        const s16 new_col = static_cast<s16>((work->item_count - 1) - (new_row << 2));
        work->item_saved_row = new_row;
        work->item_saved_col = new_col;
        UiListCursor_SetSelectedRow(&work->item_cursor, new_row);
        UiListCursor_SetSelectedCol(&work->item_cursor, work->item_saved_col);
    } else {
        UiListCursor_SetSelectedRow(&work->item_cursor, work->item_saved_row);
        UiListCursor_SetSelectedCol(&work->item_cursor, work->item_saved_col);
    }

    StatusDown_SortItemList();
    work->needs_refresh = 1;
}

// DECOMP_FUNC(0x001f60dc, 152)
s32 StatusDown_SkillSortByCostAsc(const void* a, const void* b) {
    const auto* ea = static_cast<const StatusDownListEntry*>(a);
    const auto* eb = static_cast<const StatusDownListEntry*>(b);
    const auto* sa = reinterpret_cast<const SkillTableEntry*>(camp_func_00257744(ea->value));
    const auto* sb = reinterpret_cast<const SkillTableEntry*>(camp_func_00257744(eb->value));
    s32 ca = func_00257678(sa->cost_raw);
    s32 cb = func_00257678(sb->cost_raw);
    s32 diff = ca - cb;
    if (diff != 0) {
        return diff;
    }
    const auto* ia = reinterpret_cast<const ItemTableEntry*>(camp_func_002b9364(ea->id));
    const auto* ib = reinterpret_cast<const ItemTableEntry*>(camp_func_002b9364(eb->id));
    diff = static_cast<s32>(ia->category) - static_cast<s32>(ib->category);
    if (diff != 0) {
        return diff;
    }
    diff = static_cast<s32>(ib->rarity) - static_cast<s32>(ia->rarity);
    if (diff != 0) {
        return diff;
    }
    return static_cast<s32>(ia->id) - static_cast<s32>(ib->id);
}
// DECOMP_FUNC(0x001f6174, 48)
s32 StatusDown_SkillSortByNameAsc(const void* a, const void* b) {
    const auto* ea = static_cast<const StatusDownListEntry*>(a);
    const auto* eb = static_cast<const StatusDownListEntry*>(b);
    const auto* sa = reinterpret_cast<const SkillTableEntry*>(camp_func_00257744(ea->value));
    const auto* sb = reinterpret_cast<const SkillTableEntry*>(camp_func_00257744(eb->value));
    return static_cast<s32>(sa->sort_order) - static_cast<s32>(sb->sort_order);
}
// DECOMP_FUNC(0x00206be8, 80)
s32 StatusDown_SkillSortByIdAsc(const void* a, const void* b) {
    const auto* ea = static_cast<const StatusDownListEntry*>(a);
    const auto* eb = static_cast<const StatusDownListEntry*>(b);
    const auto* ia = reinterpret_cast<const ItemTableEntry*>(camp_func_002b9364(ea->id));
    const auto* ib = reinterpret_cast<const ItemTableEntry*>(camp_func_002b9364(eb->id));
    s32 diff = static_cast<s32>(ia->category) - static_cast<s32>(ib->category);
    if (diff != 0) {
        return diff;
    }
    diff = static_cast<s32>(ib->rarity) - static_cast<s32>(ia->rarity);
    if (diff != 0) {
        return diff;
    }
    return static_cast<s32>(ia->id) - static_cast<s32>(ib->id);
}
// DECOMP_FUNC(0x00206c38, 132)
s32 StatusDown_ItemSortByTypeAsc(const void* a, const void* b) {
    const auto* ea = static_cast<const StatusDownListEntry*>(a);
    const auto* eb = static_cast<const StatusDownListEntry*>(b);
    u16 va = ea->value;
    u16 vb = eb->value;
    if (va == 0) {
        return vb != 0 ? 1 : 0;
    }
    if (vb == 0) {
        return -1;
    }
    s32 diff = static_cast<s32>(va) - static_cast<s32>(vb);
    if (diff != 0) {
        return diff;
    }
    const auto* ia = reinterpret_cast<const ItemTableEntry*>(camp_func_002b9364(ea->id));
    const auto* ib = reinterpret_cast<const ItemTableEntry*>(camp_func_002b9364(eb->id));
    diff = static_cast<s32>(ia->category) - static_cast<s32>(ib->category);
    if (diff != 0) {
        return diff;
    }
    diff = static_cast<s32>(ib->rarity) - static_cast<s32>(ia->rarity);
    if (diff != 0) {
        return diff;
    }
    return static_cast<s32>(ia->id) - static_cast<s32>(ib->id);
}
// DECOMP_FUNC(0x00206cbc, 124)
s32 StatusDown_ItemSortByIdAsc(const void* a, const void* b) {
    const auto* ea = static_cast<const StatusDownListEntry*>(a);
    const auto* eb = static_cast<const StatusDownListEntry*>(b);
    u16 va = ea->value;
    u16 vb = eb->value;
    if (va == 0) {
        return vb != 0 ? 1 : 0;
    }
    if (vb == 0) {
        return -1;
    }
    const auto* ia = reinterpret_cast<const ItemTableEntry*>(camp_func_002b9364(ea->id));
    const auto* ib = reinterpret_cast<const ItemTableEntry*>(camp_func_002b9364(eb->id));
    s32 diff = static_cast<s32>(ia->category) - static_cast<s32>(ib->category);
    if (diff != 0) {
        return diff;
    }
    diff = static_cast<s32>(ib->rarity) - static_cast<s32>(ia->rarity);
    if (diff != 0) {
        return diff;
    }
    return static_cast<s32>(ia->id) - static_cast<s32>(ib->id);
}

// DECOMP_FUNC(0x00215990, 180)
void StatusDown_SetPartyPrompt(const StatusDownPartyPrompt* prompt) {
    auto* work = g_StatusDownWork;
    if (work->active_sound_id >= 0 && work->active_mode == 1) {
        s32 menu_id = Status_GetMainMenuId();
        if (menu_id == 0xD || menu_id == 6) {
            Sound_PlaySE(0x2F);
        } else {
            Sound_PlaySE(0x1F);
        }
    }
    work->active_sound_id = -1;
    work->prompt_field0 = prompt->field0;
    work->prompt_field1 = prompt->field1;
    work->prompt_field2 = prompt->field2;
    work->prompt_field3 = prompt->field3;
    UiListCursor_Setup(&work->list_cursor_prompt, 7, 7, 1, 0, 1);
    work->needs_refresh = 1;
}

// DECOMP_FUNC(0x00215a44, 28)
void StatusDown_SetActiveSoundId(s16 id) {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work != nullptr) {
        work->active_sound_id = id;
    }
}

// DECOMP_FUNC(0x00215a68, 248)
void StatusDown_SetPartySlots(const u16* party_slots, s32 count) {
    auto* work = g_StatusDownWork;
    for (s32 i = 0; i < 4; ++i) {
        reinterpret_cast<u32*>(work->new_party_flags)[i] = 0;
        reinterpret_cast<u32*>(work->party_ids)[i] = 0;
    }
    AsdMem_Copy(work->party_ids, party_slots, count * sizeof(u16));
    s32 total_items = 0;
    while (total_items < count && work->party_ids[total_items] != 0) {
        total_items++;
    }
    UiListCursor_Setup(&work->list_cursor_main, total_items, 8, 1, 0, 1);
    work->needs_refresh = 1;
    work->flag_548 = 0;
}

// DECOMP_FUNC(0x00223b88, 40)
bool StatusDown_IsState20() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work == nullptr) {
        return false;
    }
    return work->state == 0x14;
}

// DECOMP_FUNC(0x0026abe0, 84)
void StatusDown_SetSubIdsA(const u16* ids, s32 count) {
    if (count > 8) {
        return;
    }
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    for (int i = 0; i < 8; i++) {
        work->sub_ids_a[i] = 0;
    }
    if (count < 0) {
        work->has_sub_ids_a = 0;
        return;
    }
    work->has_sub_ids_a = 1;
    AsdMem_Copy(work->sub_ids_a, ids, count * sizeof(u16));
}

// DECOMP_FUNC(0x0026b01c, 176)
void StatusDown_PopFirstSubIdA() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    u16 first_a = work->sub_ids_a[0];
    for (int i = 0; i < 8; i++) {
        if (work->sub_ids_b[i] != 0 && work->sub_ids_b[i] == first_a) {
            work->sub_ids_b[i] = 0;
        }
    }
    work->sub_ids_a[0] = 0;
    for (int i = 0; i < 7; i++) {
        for (int j = i; j < 7; j++) {
            if (work->sub_ids_a[j] == 0 && work->sub_ids_a[j + 1] != 0) {
                work->sub_ids_a[j] = work->sub_ids_a[j + 1];
                work->sub_ids_a[j + 1] = 0;
            }
        }
    }
}

#if 0 // Unverified behavioral reconstruction; retained for reference only.
[[maybe_unused]] static void StatusDown_SetupTouchRegions_Draft() {
    StatusDownWork* work = g_StatusDownWork;
    for (s32 i = 0; i < work->registered_touch_count; ++i) {
        UiTouch_UnregisterLastRegion();
    }
    work->registered_touch_count = 0;
    AsdMem_FillBytes(work->slot_touch_handles, 0x29, -1);

    switch (work->state) {
        case 3: {
            const s32 count = UiListCursor_GetRowCount(&work->list_cursor_main);
            for (s32 i = 0; i < count; ++i) {
                work->slot_touch_handles[i] = UiTouch_RegisterRegion(0x1A, static_cast<u32>(0x414 + i));
                ++work->registered_touch_count;
            }
            work->l_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50F);
            work->r_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50E);
            work->registered_touch_count = static_cast<s8>(work->registered_touch_count + 2);
            break;
        }
        case 4: {
            const s32 count = UiListCursor_GetRowCount(&work->list_cursor_main);
            for (s32 i = 0; i < count; ++i) {
                work->slot_touch_handles[i] = UiTouch_RegisterRegion(0x1A, static_cast<u32>(0x414 + i));
                ++work->registered_touch_count;
            }
            break;
        }
        case 6: {
            const s32 count = UiListCursor_GetRowCount(&work->list_cursor_main);
            for (s32 i = 0; i < count; ++i) {
                work->slot_touch_handles[i] = UiTouch_RegisterRegion(0x1A, static_cast<u32>(0x414 + i));
                ++work->registered_touch_count;
            }
            const s16 h = UiTouch_RegisterRegion(0x1A, 0x4F1);
            work->slot_touch_handles[work->registered_touch_count] = h;
            ++work->registered_touch_count;
            break;
        }
        case 11: {
            const s32 count = UiListCursor_GetRowCount(&work->list_cursor_main) - 1;
            for (s32 i = 0; i < count; ++i) {
                work->slot_touch_handles[i] = UiTouch_RegisterRegion(0x1A, static_cast<u32>(0x414 + i));
                ++work->registered_touch_count;
            }
            const UiLayoutNode* node_btn = LayoutNode(0x1A, 0x4F1);
            const UiLayoutNode* node_bg = LayoutNode(0x1A, 0x41F);
            const s16 h = UiTouch_RegisterRectRegion(node_btn->x, node_btn->y,
                                                     node_bg->rect->w, node_btn->rect->h);
            work->slot_touch_handles[work->registered_touch_count] = h;
            ++work->registered_touch_count;
            break;
        }
        case 16: {
            for (s32 i = 0; i < 7; ++i) {
                if (!Flag_CheckEventBit(0x410) && (i == 1 || i == 2)) {
                    work->slot_touch_handles[i] = 0;
                } else {
                    work->slot_touch_handles[i] = UiTouch_RegisterRegion(0x1A, static_cast<u32>(0x466 + i));
                }
                ++work->registered_touch_count;
            }
            work->l_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50F);
            work->r_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50E);
            work->registered_touch_count = static_cast<s8>(work->registered_touch_count + 2);
            break;
        }
        case 17: {
            for (s32 i = 0; i < 11; ++i) {
                work->slot_touch_handles[i] = UiTouch_RegisterRegion(0x1A, static_cast<u32>(0x44C + i));
                ++work->registered_touch_count;
            }
            work->scroll_up_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4E7);
            work->scroll_down_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4E8);
            work->btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4E9);
            work->registered_touch_count = static_cast<s8>(work->registered_touch_count + 3);
            work->l_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50F);
            work->r_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50E);
            work->registered_touch_count = static_cast<s8>(work->registered_touch_count + 2);
            break;
        }
        case 19: {
            for (s32 row = 0; row < 9; ++row) {
                for (s32 col = 0; col < 4; ++col) {
                    const s32 idx = col + (row << 2);
                    if (idx >= work->item_nonzero_count) {
                        break;
                    }
                    work->slot_touch_handles[idx] = UiTouch_RegisterRegion(0x1A, static_cast<u32>(0x4AE + idx));
                    ++work->registered_touch_count;
                }
            }
            work->scroll_up_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4E7);
            work->scroll_down_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4E8);
            work->btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4E9);
            work->registered_touch_count = static_cast<s8>(work->registered_touch_count + 3);
            work->l_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50F);
            work->r_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50E);
            work->registered_touch_count = static_cast<s8>(work->registered_touch_count + 2);
            break;
        }
        case 21: {
            work->scroll_up_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4EA);
            work->scroll_down_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4EB);
            work->btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4EC);
            work->registered_touch_count = static_cast<s8>(work->registered_touch_count + 3);
            work->l_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50F);
            work->r_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50E);
            work->registered_touch_count = static_cast<s8>(work->registered_touch_count + 2);
            break;
        }
        case 22:
        case 23:
        case 25:
        case 26: {
            const s32 count = UiListCursor_GetRowCount(&work->category_cursor) - 1;
            for (s32 i = 0; i < count; ++i) {
                work->slot_touch_handles[i] = UiTouch_RegisterRegion(0x1A, static_cast<u32>(0x414 + i));
                ++work->registered_touch_count;
            }
            const s16 back_handle = UiTouch_RegisterRegion(0x1A, 0x54A);
            const s32 total_rows = UiListCursor_GetRowCount(&work->category_cursor);
            work->slot_touch_handles[total_rows - 1] = back_handle;
            ++work->registered_touch_count;
            break;
        }
        default:
            break;
    }
}
#endif

// DECOMP_FUNC(0x0026b0d0, 1636)
void StatusDown_SetupTouchRegions() {
    auto* work = g_StatusDownWork;
    const s32 prev_count = static_cast<u8>(work->registered_touch_count);
    for (s32 i = 0; i < prev_count; ++i) {
        UiTouch_UnregisterLastRegion();
    }
    work->registered_touch_count = 0;
    camp_func_002c4450(work->slot_touch_handles, 0x29, -1);

    switch (work->state) {
    case 3: {
        for (s32 i = 0; i < camp_func_0029f0f4(&work->list_cursor_main); ++i) {
            work->slot_touch_handles[i] = UiTouch_RegisterRegion(0x1A, 0x414 + i);
            work->registered_touch_count++;
        }
        work->l_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50F);
        work->r_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50E);
        work->registered_touch_count += 2;
        break;
    }
    case 4: {
        for (s32 i = 0; i < camp_func_0029f0f4(&work->list_cursor_main); ++i) {
            work->slot_touch_handles[i] = UiTouch_RegisterRegion(0x1A, 0x414 + i);
            work->registered_touch_count++;
        }
        break;
    }
    case 6: {
        for (s32 i = 0; i < camp_func_0029f0f4(&work->list_cursor_main); ++i) {
            work->slot_touch_handles[i] = UiTouch_RegisterRegion(0x1A, 0x414 + i);
            work->registered_touch_count++;
        }
        const s32 last_slot = static_cast<u8>(work->registered_touch_count);
        work->slot_touch_handles[last_slot] = UiTouch_RegisterRegion(0x1A, 0x4F1);
        work->registered_touch_count++;
        break;
    }
    case 11: {
        for (s32 i = 0; i < camp_func_0029f0f4(&work->list_cursor_main) - 1; ++i) {
            work->slot_touch_handles[i] = UiTouch_RegisterRegion(0x1A, 0x414 + i);
            work->registered_touch_count++;
        }
        const auto* node_a = camp_func_002bf6d0(0x1A, 0x4F1);
        const auto* node_b = camp_func_002bf6d0(0x1A, 0x41F);
        const s16 handle = UiTouch_RegisterRectRegion(
            node_a->x, node_a->y, node_b->rect->w, node_a->rect->h);
        const s32 last_slot = static_cast<u8>(work->registered_touch_count);
        work->slot_touch_handles[last_slot] = handle;
        work->registered_touch_count++;
        break;
    }
    case 16: {
        for (s32 i = 0; i < 7; ++i) {
            if (Flag_CheckEventBit(0x410) || (i != 1 && i != 2)) {
                work->slot_touch_handles[i] = UiTouch_RegisterRegion(0x1A, 0x466 + i);
            } else {
                work->slot_touch_handles[i] = 0;
            }
            work->registered_touch_count++;
        }
        work->l_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50F);
        work->r_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50E);
        work->registered_touch_count += 2;
        break;
    }
    case 17: {
        for (s32 i = 0; i < 11; ++i) {
            work->slot_touch_handles[i] = UiTouch_RegisterRegion(0x1A, 0x44C + i);
            work->registered_touch_count++;
        }
        work->scroll_up_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4E7);
        work->scroll_down_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4E8);
        work->btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4E9);
        work->registered_touch_count += 3;
        work->l_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50F);
        work->r_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50E);
        work->registered_touch_count += 2;
        break;
    }
    case 19: {
        const s32 total_items = *reinterpret_cast<const s16*>(reinterpret_cast<const u8*>(work) + 0x2232);
        for (s32 row = 0; row < 9; ++row) {
            for (s32 col = 0; col < 4; ++col) {
                const s32 idx = row * 4 + col;
                if (idx < total_items) {
                    work->slot_touch_handles[idx] = UiTouch_RegisterRegion(0x1A, 0x4AE + idx);
                    work->registered_touch_count++;
                }
            }
        }
        work->scroll_up_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4E7);
        work->scroll_down_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4E8);
        work->btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4E9);
        work->registered_touch_count += 3;
        work->l_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50F);
        work->r_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50E);
        work->registered_touch_count += 2;
        break;
    }
    case 21: {
        work->scroll_up_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4EA);
        work->scroll_down_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4EB);
        work->btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x4EC);
        work->registered_touch_count += 3;
        work->l_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50F);
        work->r_btn_touch_handle = UiTouch_RegisterRegion(0x1A, 0x50E);
        work->registered_touch_count += 2;
        break;
    }
    case 22:
    case 23:
    case 25:
    case 26: {
        for (s32 i = 0; i < camp_func_0029f0f4(&work->category_cursor) - 1; ++i) {
            work->slot_touch_handles[i] = UiTouch_RegisterRegion(0x1A, 0x414 + i);
            work->registered_touch_count++;
        }
        const s16 handle = UiTouch_RegisterRegion(0x1A, 0x54A);
        const s32 count = camp_func_0029f0f4(&work->category_cursor);
        work->slot_touch_handles[count - 1] = handle;
        work->registered_touch_count++;
        break;
    }
    default:
        break;
    }
}

// DECOMP_FUNC(0x0026d8c0, 28)
void StatusDown_SetVisibility(u8 val) {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work != nullptr) {
        work->visibility_flag = val;
    }
}

// DECOMP_FUNC(0x00288718, 92)
bool StatusDown_CanOpenSubScreen() {
    if (Status_GetSubMenuState() == 5 ||
        Status_GetSubMenuState() == 6 ||
        Status_GetSubMenuState() == 10 ||
        Status_GetMainMenuId() == 7 ||
        Status_GetMainMenuId() == 8 ||
        Status_GetMainMenuId() == 3) {
        return false;
    }
    return true;
}

// DECOMP_FUNC(0x0028cd5c, 28)
u32 StatusDown_GetField2384() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work == nullptr) {
        return 0;
    }
    return work->field_2384;
}

// DECOMP_FUNC(0x0028cd78, 36)
bool StatusDown_IsInactiveOrState0() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work == nullptr) {
        return true;
    }
    return work->state == 0;
}

// DECOMP_FUNC(0x00292f44, 304)
void StatusDown_SetDisplayMode(s32 mode) {
    auto* work = g_StatusDownWork;
    if (work->active_mode == mode) {
        return;
    }
    work->prev_active_mode = work->active_mode;
    work->active_mode = static_cast<u8>(mode);
    s32 dir = Camp_GetTransitionDir();
    if (dir < 0) {
        UiAnimSprite_SetAnim(&work->panel_sprites[0], 3, 0);
    } else if (Camp_GetTransitionDir() > 0) {
        UiAnimSprite_SetAnim(&work->panel_sprites[0], 2, 0);
    }
    const u8 tr_count = static_cast<u8>(work->registered_touch_count);
    for (s32 i = 0; i < tr_count; ++i) {
        UiTouch_UnregisterLastRegion();
    }
    work->registered_touch_count = 0;
    AsdMem_FillBytes(work->slot_touch_handles, 0x29, 0xFFFFFFFF);
    work = g_StatusDownWork;
    work->state_timer = 0;
    u32 prev = work->state;
    work->state = 2;
    work->prev_state = prev;
    if (mode == 0) {
        work->sub_state = 0;
    } else if (mode == 1) {
        work->sub_state = 3;
    } else if (mode == 2) {
        work->sub_state = 0x10;
    } else if (mode == 3) {
        work->sub_state = 0x11;
    } else if (mode == 4) {
        work->sub_state = 0x13;
    } else if (mode == 5) {
        work->sub_state = 0x15;
    }
    Camp_SetFadeColor(0, 0x323232FF);
}
// DECOMP_FUNC(0x00293d2c, 36)
bool StatusDown_IsNotTransitioning() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    return (work->state != 0x12 && work->state != 0x14);
}

// DECOMP_FUNC(0x00293d50, 20)
u8 StatusDown_GetActiveMode() {
    // This fixed-ROM global is a pointer slot at 0x0044E190.
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    return work->active_mode;
}

// DECOMP_FUNC(0x00293e30, 28)
s8 StatusDown_GetStatusMode() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work == nullptr) {
        return 0;
    }
    return work->status_mode;
}

// DECOMP_FUNC(0x002956ac, 20)
u32 StatusDown_GetField53C() {
    // Keep the linked image's absolute pointer-slot literal in the object.
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    return work->field_53c;
}

// DECOMP_FUNC(0x0029a520, 1696)
__attribute__((pcs("aapcs"))) void StatusDown_DrawPartySlotRow(s32 x_offset, s32 y_offset, s32 demon_id,
                                 u32 node_id, f32 scale, s32 is_stock_row,
                                 s32 is_empty_mode, s32 highlight_mode) {
    StatusDownWork* work = g_StatusDownWork;
    const UiLayoutNode* row_node = LayoutNode(0x1A, node_id);
    const s32 selected_row = UiListCursor_GetSelectedRow(&work->list_cursor_main);

    const f32 pulse_alpha = *reinterpret_cast<const f32*>(&work->panel_sprites[1].raw[0x20]);
    UiSprite_SetGlobalAlpha(pulse_alpha);
    UiSprite_DrawPanel(2, 0x1A, 8, x_offset + row_node->x, y_offset + row_node->y, 0xBF);

    UiSprite_SetGlobalAlpha(1.0f);
    UiSprite_DrawNode(2, 0x1A, 0x41F, x_offset + row_node->x, y_offset + row_node->y, 0xC4);

    u32 cursor_frame_node = 0x420;
    if (work->touch_drag_state[0] == 0 && work->touch_drag_state[1] == 0 &&
        work->touch_drag_state[2] == 0 && work->lr_state_left == 0 &&
        work->lr_state_right == 0 && work->touch_hold_state >= 0) {
        cursor_frame_node = 0x421;
    }
    UiSprite_DrawNode(2, 0x1A, cursor_frame_node, x_offset + row_node->x, y_offset + row_node->y, 0xC4);

    const UiLayoutNode* clip_node = LayoutNode(0x1A, 0x420);
    GpuModeSlotSet(0x30C, 3);
    UiScissor_SetRect(x_offset + row_node->x + clip_node->x,
                      y_offset + row_node->y + clip_node->y,
                      clip_node->rect->w, clip_node->rect->h, 1);

    const s32 anim_y = UiAnimSprite_GetPosY(&work->panel_sprites[3]);
    const s32 anim_x = UiAnimSprite_GetPosX(&work->panel_sprites[3]);
    UiSprite_DrawNode(2, 0x1A, 0x422,
                      x_offset + anim_x + row_node->x,
                      y_offset + anim_y + row_node->y, 0xC9);
    GpuModeSlotSet(0x30C, 0);

    u32 text_color = 0xFFFFFFFFu;
    if (highlight_mode == 1) {
        text_color = 0x72E027FFu;
    } else if (highlight_mode == 2) {
        text_color = 0xDC0F14FFu;
    }

    if (work->state == 11 || work->state == 14) {
        if (work->selected_result == selected_row) {
            text_color = 0x72E027FFu;
        } else {
            const s32 row_count = UiListCursor_GetRowCount(&work->list_cursor_main);
            if (selected_row == row_count - 1) {
                text_color = 0x72E027FFu;
            } else {
                text_color = 0x5A5A5AFFu;
            }
        }
    } else if (work->state != 6 && work->state != 9) {
        if (work->flag_548 != 0 && work->highlighted_slot_index == selected_row) {
            text_color = 0x72E027FFu;
        }
    }

    const UiLayoutNode* name_node = LayoutNode(0x1A, 0x42B);
    char name_buf[64];
    if (is_empty_mode != 0 && demon_id == 0) {
        UiFont_FormatString(name_buf, "\x82\x6d\x82\x85\x82\x97\x81\x40\x82\x92\x82\x85\x82\x87\x82\x89\x82\x93\x82\x94\x82\x92\x82\x81\x82\x94\x82\x89\x82\x8f\x82\x8e\x81\x40\x82\x90\x82\x8f\x82\x93\x82\x93\x82\x89\x82\x82\x82\x8c\x82\x85\x81\x49");
        text_color = 0x5A5A5AFFu;
    } else {
        if (is_stock_row != 0) {
            UiFont_FormatString(name_buf, "\x81\x48\x81\x48\x81\x48");
        } else {
            const char* dname = camp_func_002bcff0(demon_id);
            UiFont_FormatString(name_buf, "%s", dname);
        }
    }
    UiFont_DrawText(3, text_color, name_buf,
                    static_cast<f32>(x_offset + row_node->x + name_node->x),
                    static_cast<f32>(y_offset + row_node->y + name_node->y),
                    0.2f, 0.0f, 1.0f);

    if (is_empty_mode == 0 || demon_id != 0) {
        UiSprite_DrawNode(2, 0x1A, 0x425, x_offset + row_node->x, y_offset + row_node->y, 0xC4);
        const UiLayoutNode* bar_node = LayoutNode(0x1A, 0x42A);
        UiParty_DrawDemonBars(static_cast<s16>(demon_id),
                              x_offset + row_node->x + bar_node->x,
                              y_offset + row_node->y + bar_node->y,
                              0xC9, *reinterpret_cast<const s32*>(&scale), 0);
    }

    if (is_stock_row != 0) {
        return;
    }

    if (is_empty_mode != 0) {
        UiSprite_DrawNode(2, 0x1A, 0x522, x_offset + row_node->x, y_offset + row_node->y, 0xC4);
        const UiLayoutNode* lv_node = LayoutNode(0x1A, 0x52A);
        if (demon_id != 0) {
            const s32 lv = Party_GetDemonLevel(demon_id);
            UiFont_DrawFormatted(0, x_offset + row_node->x + lv_node->x,
                                 y_offset + row_node->y + lv_node->y,
                                 1, 8, 0xC9, "%d", lv);
        } else {
            char empty_lv[64];
            UiFont_FormatString(empty_lv, "---");
            UiFont_DrawFormatted(0, x_offset + row_node->x + lv_node->x,
                                 y_offset + row_node->y + lv_node->y,
                                 1, 8, 0xC9, empty_lv, 0);
        }
        return;
    }

    UiSprite_DrawNode(2, 0x1A, 0x423, x_offset + row_node->x, y_offset + row_node->y, 0xC4);
    s32 order_num = 0;
    if (work->active_sound_id < 0) {
        order_num = Party_GetDemonOrderNumber(demon_id, 1);
    } else if (Camp_GetMainMenuId() == 6) {
        const u8* dwork = Party_GetDemonWorkPtr(demon_id);
        if (dwork != nullptr) {
            order_num = dwork[0x22];
        }
    } else {
        order_num = Party_GetDemonActiveIndex(demon_id);
    }

    const UiLayoutNode* ord_node = LayoutNode(0x1A, 0x429);
    UiFont_DrawFormatted(0, x_offset + row_node->x + ord_node->x,
                         y_offset + row_node->y + ord_node->y,
                         1, 4, 0xC9, "%d", order_num);
}

// DECOMP_FUNC(0x0029adf0, 320)
void StatusDown_DrawLRPrompts(s32 x_offset, s32 y_offset) {
    auto* work = g_StatusDownWork;
    if (!Camp_CanShowLRPrompts()) {
        return;
    }
    u32 left = work->lr_state_left;
    if (left == 1 || left == 2) {
        UiSprite_DrawNode(2, 0x1A, 0x4D5, x_offset, y_offset, 0xBA);
        UiSprite_DrawNode(2, 0x1A, 0x4D9, x_offset, y_offset, 0xBA);
    } else {
        UiSprite_DrawNode(2, 0x1A, 0x4D3, x_offset, y_offset, 0xBA);
        UiSprite_DrawNode(2, 0x1A, 0x4D7, x_offset, y_offset, 0xBA);
    }
    u32 right = work->lr_state_right;
    if (right == 1 || right == 2) {
        UiSprite_DrawNode(2, 0x1A, 0x4D4, x_offset, y_offset, 0xBA);
        UiSprite_DrawNode(2, 0x1A, 0x4D8, x_offset, y_offset, 0xBA);
    } else {
        UiSprite_DrawNode(2, 0x1A, 0x4D2, x_offset, y_offset, 0xBA);
        UiSprite_DrawNode(2, 0x1A, 0x4D6, x_offset, y_offset, 0xBA);
    }
}

// DECOMP_FUNC(0x0029bfec, 152)
void StatusDown_Close() {
    auto* work = g_StatusDownWork;
    if (work->state == 0) {
        return;
    }
    UiAnimSprite_SetAnim(&work->panel_sprites[0], 2, 0);
    work = g_StatusDownWork;
    work->state_timer = 0;
    u32 prev = work->state;
    work->state = 2;
    work->prev_state = prev;
    work->sub_state = 0;
    work->active_mode = 0;
    const u8 tr_count = static_cast<u8>(work->registered_touch_count);
    for (s32 i = 0; i < tr_count; ++i) {
        UiTouch_UnregisterLastRegion();
    }
    work->registered_touch_count = 0;
    AsdMem_FillBytes(work->slot_touch_handles, 0x29, 0xFFFFFFFF);
}

// DECOMP_FUNC(0x0029c6c4, 24)
void StatusDown_SetFlag412(u8 val) {
    // Preserve the target's absolute pointer-slot literal and null-guarded store.
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work != nullptr) {
        work->flag_412 = val;
    }
}

// DECOMP_FUNC(0x0029c70c, 32)
bool StatusDown_IsNotState1() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    return work->state != 1;
}

// DECOMP_FUNC(0x0029c72c, 32)
bool StatusDown_IsNotState2() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    return work->state != 2;
}

// DECOMP_FUNC(0x002cf4e0, 352)
void StatusDown_UpdateHelpMessage(s32 msg_index) {
    auto* work = g_StatusDownWork;
    if (work->active_sound_id < 0 && msg_index >= 0 && work->active_mode == 1) {
        const s32 menu_id = Status_GetMainMenuId();
        s32 se_id = 0x2B;
        if (menu_id == 0xD || menu_id == 6) {
            se_id = 0x31;
        } else if (menu_id == 8 || menu_id == 9 || menu_id == 0xB || menu_id == 7) {
            se_id = 0x60;
        } else if (menu_id == 2) {
            se_id = 0x27;
        }
        Sound_PlaySE(se_id);
    }

    work->active_sound_id = static_cast<s16>(msg_index);
    if (msg_index < 0) {
        const void* common_arc = Msg_GetCommonArchive(0x40);
        AsdText_SetMessageSource(work->text_handle, 3, -1, 0, 3, common_arc, 0);
    } else {
        const void* entry = Msg_GetEntryFromBundle(g_CampMessageBundle, msg_index);
        if (entry == nullptr) {
            entry = Msg_GetCommonArchive(0x40);
        }
        AsdText_SetMessageSource(work->text_handle, 3, -1, 0, 3, entry, msg_index);
    }

    const s32 line_count = AsdText_GetLineCount(work->text_handle);
    UiListCursor_Setup(&work->list_cursor_help, line_count, 8, 1, 0, 1);
    UiListCursor_ResetScroll(&work->list_cursor_help, 0);
    work->needs_refresh = 1;
}

// DECOMP_FUNC(0x002d931c, 764)
void StatusDown_Init() {
    StatusDownWork* work = g_StatusDownWork;
    if (work == nullptr) {
        work = static_cast<StatusDownWork*>(
            AsdMem_Alloc(0x100, 0x100, 0, sizeof(StatusDownWork), 1));
        g_StatusDownWork = work;
    }

    AsdMem_Zero(work, sizeof(StatusDownWork));

    work->calc_task = AsdTask_CreateCalc("TMD CALC", 2, 0, 0,
                                         StatusDown_CalcTaskCallback, 0, 0);
    work->draw_task = AsdTask_CreateDraw("TMD DDRAW", 0xE7, 0, 0,
                                         StatusDown_DrawTaskCallback, 0, 0, work->calc_task);

    UiSpriteGroup_Init(&work->sprite_group);
    UiSpriteGroup_BindTable(&work->sprite_group,
                            SpriteTableWord(g_StatusDownSpriteTable - 0xA8), 0x48,
                            SpriteTableWord(g_StatusDownSpriteTable - 0x60), 0x48,
                            SpriteTableWord(g_StatusDownSpriteTable - 0x18),
                            0x18, 0, 0,
                            SpriteTableWord(g_StatusDownSpriteTable), 0x134);

    UiAnimSprite_Setup(&work->panel_sprites[0], 0x1A, 0x3E8, &work->sprite_group, 1, 1.0f);
    UiAnimSprite_SetAnim(&work->panel_sprites[0], 0, 0);

    UiAnimSprite_Setup(&work->panel_sprites[1], 0x1A, 0x3E8, &work->sprite_group, 1, 1.0f);
    UiAnimSprite_SetLayer(&work->panel_sprites[1], 0);

    UiAnimSprite_Setup(&work->panel_sprites[2], 0x1A, 0x3E8, &work->sprite_group, 1, 1.0f);
    UiAnimSprite_SetLayer(&work->panel_sprites[2], 1);

    UiAnimSprite_Setup(&work->panel_sprites[3], 0x1A, 0x3E8, &work->sprite_group, 1, 1.0f);
    UiAnimSprite_SetAnim(&work->panel_sprites[3], 4, 0);

    UiAnimSprite_Setup(&work->panel_sprites[4], 0x1A, 0x3E8, &work->sprite_group, 1, 1.0f);
    UiAnimSprite_SetAnim(&work->panel_sprites[4], 5, 0);

    UiAnimSprite_Setup(&work->panel_sprites[5], 0x1A, 0x3E8, &work->sprite_group, 1, 1.0f);
    UiAnimSprite_SetAnim(&work->panel_sprites[5], 0, 0);

    UiAnimSprite_SetupEx(&work->panel_sprites[6], 0x1A, -1, 0x1C, &work->sprite_group, 0xC9, 1.0f);
    UiAnimSprite_SetLayer(&work->panel_sprites[6], 2);
    *reinterpret_cast<u16*>(&work->panel_sprites[6].raw[0x3A]) = 2;

    work->text_handle = AsdText_CreateDefault(0);
    AsdText_SetAlpha(work->text_handle, 0xFF);
    AsdText_SetColorAndScale(work->text_handle, 0, 0x646464FFu, 0.0f);

    camp_func_002c4450(work->slot_touch_handles, 0x29, -1);
    work->visibility_flag = 1;
}

//
void StatusDown_EnterState3_Alt_Decompiled() {
    StatusDownWork* work = g_StatusDownWork;
    if (work != nullptr) {
        const u32 prev = work->state;
        work->state = 3;
        work->prev_state = prev;
        work->sub_state = 0;
        work->state_timer = 0;
    }
}
// DECOMP_FUNC(0x002d9618, 36)
void StatusDown_EnterState3_Alt() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    work->state_timer = 0;
    u32 prev = work->state;
    work->state = 3;
    work->prev_state = prev;
}
// DECOMP_FUNC(0x002dc96c, 152)
s32 StatusDown_SkillSortByCostDesc(const void* a, const void* b) {
    const auto* ea = static_cast<const StatusDownListEntry*>(a);
    const auto* eb = static_cast<const StatusDownListEntry*>(b);
    const auto* sa = reinterpret_cast<const SkillTableEntry*>(camp_func_00257744(ea->value));
    const auto* sb = reinterpret_cast<const SkillTableEntry*>(camp_func_00257744(eb->value));
    s32 ca = func_00257678(sa->cost_raw);
    s32 cb = func_00257678(sb->cost_raw);
    s32 diff = cb - ca;
    if (diff != 0) {
        return diff;
    }
    const auto* ia = reinterpret_cast<const ItemTableEntry*>(camp_func_002b9364(ea->id));
    const auto* ib = reinterpret_cast<const ItemTableEntry*>(camp_func_002b9364(eb->id));
    diff = static_cast<s32>(ib->category) - static_cast<s32>(ia->category);
    if (diff != 0) {
        return diff;
    }
    diff = static_cast<s32>(ib->rarity) - static_cast<s32>(ia->rarity);
    if (diff != 0) {
        return diff;
    }
    return static_cast<s32>(ia->id) - static_cast<s32>(ib->id);
}

// DECOMP_FUNC(0x002e2f44, 408)
void StatusDown_UpdatePartySlotsAndDiff(const u16* ids, s32 count) {
    auto* work = g_StatusDownWork;
    u16 prev_ids[8];
    for (s32 i = 0; i < 8; ++i) {
        prev_ids[i] = work->party_ids[i];
    }
    for (s32 i = 0; i < 4; ++i) {
        reinterpret_cast<u32*>(work->new_party_flags)[i] = 0;
        reinterpret_cast<u32*>(work->party_ids)[i] = 0;
    }
    AsdMem_Copy(work->party_ids, ids, static_cast<u32>(count << 1));

    s32 valid_count = 0;
    while (valid_count < count && work->party_ids[valid_count] != 0) {
        ++valid_count;
    }

    UiListCursor_Setup(&work->list_cursor_main, valid_count, 8, 1, 0, 1);
    work->needs_refresh = 1;
    work->flag_548 = 0;

    for (s32 i = 0; i < count; ++i) {
        const u16 cur_id = work->party_ids[i];
        if (cur_id == 0) {
            continue;
        }
        s32 j = 0;
        for (; j < 8; ++j) {
            if (prev_ids[j] != 0 && prev_ids[j] == cur_id) {
                break;
            }
        }
        if (j >= 8) {
            work->new_party_flags[i] = 1;
        }
    }
}
// DECOMP_FUNC(0x002e4534, 80)
s32 StatusDown_SkillSortByIdDesc(const void* a, const void* b) {
    const auto* ea = static_cast<const StatusDownListEntry*>(a);
    const auto* eb = static_cast<const StatusDownListEntry*>(b);
    const auto* ia = reinterpret_cast<const ItemTableEntry*>(camp_func_002b9364(ea->id));
    const auto* ib = reinterpret_cast<const ItemTableEntry*>(camp_func_002b9364(eb->id));
    s32 diff = static_cast<s32>(ib->category) - static_cast<s32>(ia->category);
    if (diff != 0) {
        return diff;
    }
    diff = static_cast<s32>(ib->rarity) - static_cast<s32>(ia->rarity);
    if (diff != 0) {
        return diff;
    }
    return static_cast<s32>(ia->id) - static_cast<s32>(ib->id);
}
// DECOMP_FUNC(0x002e4584, 132)
s32 StatusDown_ItemSortByTypeDesc(const void* a, const void* b) {
    const auto* ea = static_cast<const StatusDownListEntry*>(a);
    const auto* eb = static_cast<const StatusDownListEntry*>(b);
    u16 va = ea->value;
    u16 vb = eb->value;
    if (va == 0) {
        return vb != 0 ? 1 : 0;
    }
    if (vb == 0) {
        return -1;
    }
    s32 diff = static_cast<s32>(vb) - static_cast<s32>(va);
    if (diff != 0) {
        return diff;
    }
    const auto* ia = reinterpret_cast<const ItemTableEntry*>(camp_func_002b9364(ea->id));
    const auto* ib = reinterpret_cast<const ItemTableEntry*>(camp_func_002b9364(eb->id));
    diff = static_cast<s32>(ib->category) - static_cast<s32>(ia->category);
    if (diff != 0) {
        return diff;
    }
    diff = static_cast<s32>(ia->rarity) - static_cast<s32>(ib->rarity);
    if (diff != 0) {
        return diff;
    }
    return static_cast<s32>(ib->id) - static_cast<s32>(ia->id);
}
// DECOMP_FUNC(0x002e4608, 124)
s32 StatusDown_ItemSortByIdDesc(const void* a, const void* b) {
    const auto* ea = static_cast<const StatusDownListEntry*>(a);
    const auto* eb = static_cast<const StatusDownListEntry*>(b);
    u16 va = ea->value;
    u16 vb = eb->value;
    if (va == 0) {
        return vb != 0 ? 1 : 0;
    }
    if (vb == 0) {
        return -1;
    }
    const auto* ia = reinterpret_cast<const ItemTableEntry*>(camp_func_002b9364(ea->id));
    const auto* ib = reinterpret_cast<const ItemTableEntry*>(camp_func_002b9364(eb->id));
    s32 diff = static_cast<s32>(ib->category) - static_cast<s32>(ia->category);
    if (diff != 0) {
        return diff;
    }
    diff = static_cast<s32>(ia->rarity) - static_cast<s32>(ib->rarity);
    if (diff != 0) {
        return diff;
    }
    return static_cast<s32>(ib->id) - static_cast<s32>(ia->id);
}

// DECOMP_FUNC(0x002efde0, 44)
s32 StatusDown_GetPartyMaxIndex() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work == nullptr) {
        return 0;
    }
    return camp_func_0029f0f4(&work->list_cursor_main) - 1;
}

// DECOMP_FUNC(0x002efe0c, 32)
bool StatusDown_IsNotState4() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    return work->state != 4;
}

// DECOMP_FUNC(0x002efe2c, 28)
s8 StatusDown_GetField2388() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work == nullptr) {
        return 0;
    }
    return work->field_2388;
}

// DECOMP_FUNC(0x002efe48, 68)
void StatusDown_SetSubIdsB(const u16* ids, s32 count) {
    if (count > 8) {
        return;
    }
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    for (int i = 0; i < 8; i++) {
        work->sub_ids_b[i] = 0;
    }
    AsdMem_Copy(work->sub_ids_b, ids, count * sizeof(u16));
}

// DECOMP_FUNC(0x002efe8c, 24)
void StatusDown_SetFlag411(u8 val) {
    // Preserve the target's absolute pointer-slot literal and null-guarded store.
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work != nullptr) {
        work->flag_411 = val;
    }
}

//
void StatusDown_EnterState4_Decompiled() {
    StatusDownWork* work = g_StatusDownWork;
    if (work != nullptr) {
        const u32 prev = work->state;
        work->state = 4;
        work->prev_state = prev;
        work->sub_state = 0;
        work->state_timer = 0;
    }
}
// DECOMP_FUNC(0x002efea4, 36)
void StatusDown_EnterState4() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    work->state_timer = 0;
    u32 prev = work->state;
    work->state = 4;
    work->prev_state = prev;
    StatusDown_SetupTouchRegions();
}

// DECOMP_FUNC(0x002f6524, 44)
bool StatusDown_IsState7() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work == nullptr) {
        return false;
    }
    return work->state == 7;
}

// DECOMP_FUNC(0x002f6550, 132)
void StatusDown_Destroy() {
    auto* work = g_StatusDownWork;
    const u8 tr_count = static_cast<u8>(work->registered_touch_count);
    for (s32 i = 0; i < tr_count; ++i) {
        UiTouch_UnregisterLastRegion();
    }
    work->registered_touch_count = 0;
    AsdMem_FillBytes(work->slot_touch_handles, 0x29, 0xFFFFFFFF);
    AsdText_DestroyHandle(work->text_handle);
    AsdTask_DestroyPair(work->calc_task, 0);
    AsdMem_FreeWork(work);
    g_StatusDownWork = nullptr;
}


// DECOMP_FUNC(0x002f65d4, 76)
bool StatusDown_IsCursorAtLastPartySlot() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work == nullptr) {
        return false;
    }
    s32 cur = camp_func_0029f248(&work->list_cursor_main);
    s32 max = camp_func_0029f0f4(&work->list_cursor_main) - 1;
    return cur == max;
}

// DECOMP_FUNC(0x002f6620, 200)
void StatusDown_SelectLastPartySlotAndEnterState11(s32 a0, u32 a1) {
    auto* work = g_StatusDownWork;
    work->selected_result = a0;
    work->callback_arg1 = a1;
    s32 count = UiListCursor_GetRowCount(&work->list_cursor_main);
    UiListCursor_Setup(&work->list_cursor_main, count + 1, 9, 1, 0, 1);
    s32 new_count = UiListCursor_GetRowCount(&work->list_cursor_main);
    UiListCursor_SetSelectedRow(&work->list_cursor_main, new_count - 1);
    work->needs_refresh = 1;
    work = g_StatusDownWork;
    const u8 tr_count = static_cast<u8>(work->registered_touch_count);
    for (s32 i = 0; i < tr_count; ++i) {
        UiTouch_UnregisterLastRegion();
    }
    work->registered_touch_count = 0;
    AsdMem_FillBytes(work->slot_touch_handles, 0x29, 0xFFFFFFFF);
    work = g_StatusDownWork;
    work->state_timer = 0;
    u32 prev = work->state;
    work->state = 0x0B;
    work->prev_state = prev;
    StatusDown_SetupTouchRegions();
}

//
void StatusDown_EnterState3_Decompiled() {
    StatusDownWork* work = g_StatusDownWork;
    if (work != nullptr) {
        const u32 prev = work->state;
        work->state = 3;
        work->prev_state = prev;
        work->sub_state = 0;
        work->state_timer = 0;
    }
}
// DECOMP_FUNC(0x002f66e8, 36)
void StatusDown_EnterState3() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    work->state_timer = 0;
    u32 prev = work->state;
    work->state = 3;
    work->prev_state = prev;
}

//
void StatusDown_EnterState6_Simple_Decompiled() {
    StatusDownWork* work = g_StatusDownWork;
    if (work != nullptr) {
        const u32 prev = work->state;
        work->state = 6;
        work->prev_state = prev;
        work->sub_state = 0;
        work->state_timer = 0;
    }
}
// DECOMP_FUNC(0x0030aa98, 40)
void StatusDown_EnterState6_Simple() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work != nullptr) {
        u32 prev = work->state;
        work->state = 6;
        work->prev_state = prev;
    }
}

// DECOMP_FUNC(0x0030aac0, 32)
bool StatusDown_IsState15() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    return work->state == 0xF;
}

// DECOMP_FUNC(0x0030aae0, 32)
bool StatusDown_IsState10() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    return work->state == 0xA;
}

//
void StatusDown_EnterState14_Decompiled(s32 selected_result) {
    StatusDownWork* work = g_StatusDownWork;
    if (work != nullptr) {
        const u32 prev = work->state;
        work->state = 14;
        work->prev_state = prev;
        work->sub_state = 0;
        work->state_timer = 0;
        work->selected_result = selected_result;
    }
}
// DECOMP_FUNC(0x0030ab00, 52)
void StatusDown_EnterState14(s32 selected_result) {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (selected_result == 0) {
        work->selected_result = -1;
    }
    work->state_timer = 0;
    u32 prev = work->state;
    work->state = 0xE;
    work->prev_state = prev;
}

// DECOMP_FUNC(0x0030ab34, 60)
void StatusDown_EnterState6() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    work->state_timer = 0;
    u32 prev = work->state;
    work->state = 6;
    work->prev_state = prev;
    StatusDown_SetupTouchRegions();
    work->request_close_flag = 0;
}

// DECOMP_FUNC(0x00311494, 356)
void StatusDown_OpenCategorySelect(u16 arg0, u8 flag_413) {
    auto* work = g_StatusDownWork;
    work->category_arg0 = arg0;
    work->flag_413 = flag_413;
    for (s32 i = 0; i < 4; ++i) {
        reinterpret_cast<u32*>(work->category_ids)[i] = 0;
    }

    s32 matched_count = 0;
    for (u32 id = 0x79F; id <= 0x802; ++id) {
        if (id == 0) {
            id = 1;
        }
        if (Category_IsUnlocked(static_cast<u16>(id)) && Category_HasItems(id)) {
            work->category_ids[matched_count++] = static_cast<u16>(id);
        }
    }

    Camp_SetSubHeaderMode(0xE);
    Sound_PlaySE(5);
    UiAnimSprite_SetAnim(&work->panel_sprites[0], 1, 0);

    if (Category_GetVisibleRowLimit() <= matched_count) {
        const s32 rows = Category_GetVisibleRowLimit() + 1;
        UiListCursor_Setup(&work->category_cursor, rows, 9, 1, 1, 1);
        work->sub_state = 0x19;
    } else {
        const s32 rows = Category_GetVisibleRowLimit();
        UiListCursor_Setup(&work->category_cursor, rows, 9, 1, 1, 1);
        UiListCursor_SetSelectedRow(&work->category_cursor, matched_count);
        work->sub_state = 0x16;
    }

    auto* w = g_StatusDownWork;
    w->state_timer = 0;
    const u32 old_state = w->state;
    w->state = 1;
    w->prev_state = old_state;
}

//
void StatusDown_RequestClose_Decompiled() {
    StatusDownWork* work = g_StatusDownWork;
    if (work != nullptr && work->state != 0) {
        work->request_close_flag = 1;
    }
}
// DECOMP_FUNC(0x00317f80, 36)
void StatusDown_RequestClose() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work != nullptr) {
        work->request_close_flag = 1;
    }
}

// DECOMP_FUNC(0x0032303c, 40)
s32 StatusDown_GetSelectedPartyIndex() {
    auto* work = *reinterpret_cast<StatusDownWork* volatile*>(0x0044E190);
    if (work == nullptr) {
        return -1;
    }
    return camp_func_0029f248(&work->list_cursor_main);
}

// DECOMP_FUNC(0x0032be34, 1672)
void StatusDown_DrawSkillList(s32 x_offset, s32 y_offset) {
    StatusDownWork* work = g_StatusDownWork;
    UiListCursor* cursor = &work->skill_cursor;
    const s32 scroll_offset = UiListCursor_GetScrollOffset(cursor);
    const s32 selected_row = UiListCursor_GetSelectedRow(cursor);

    bool hide_names = false;
    const s32 menu_id = Camp_GetMainMenuId();
    if (menu_id == 0xD) {
        hide_names = true;
    } else if (menu_id == 6) {
        const u16* actor_ptr = Camp_GetSelectedActorPtr();
        if (!Camp_IsActorPlayer(*actor_ptr)) {
            hide_names = true;
        }
    }

    UiSprite_DrawPanel(2, 0x1A, 5, x_offset, y_offset, 0xB3);
    UiSprite_DrawPanel(2, 0x1A, 0xB, x_offset, y_offset, 0xB5);
    StatusDown_DrawLRPrompts(x_offset, y_offset);

    for (s32 row = 0; row < 11; ++row) {
        const StatusDownListEntry& entry = work->skill_entries[scroll_offset + row];
        if (entry.value == 0) {
            continue;
        }

        const UiLayoutNode* row_node = LayoutNode(0x1A, static_cast<u32>(0x44C + row));
        const UiLayoutNode* name_node = LayoutNode(0x1A, 0x44B);

        if (hide_names) {
            char buf[64];
            UiFont_FormatString(buf, "\x81\x48\x81\x48\x81\x48");
            UiFont_DrawText(2, 0xFF, buf,
                            static_cast<f32>(x_offset + row_node->x + name_node->x),
                            static_cast<f32>(y_offset + row_node->y + name_node->y),
                            0.28f, 0.0f, 1.0f);
        } else {
            const char* sk_name = Skill_GetNameString(entry.value);
            if (sk_name != nullptr) {
                UiFont_DrawText(2, 0xFF, sk_name,
                                static_cast<f32>(x_offset + row_node->x + name_node->x),
                                static_cast<f32>(y_offset + row_node->y + name_node->y),
                                0.28f, 0.0f, 1.0f);
            }
        }

        const UiLayoutNode* icon_node = LayoutNode(0x1A, 0x449);
        const s32 item_id_arg = hide_names ? 0 : static_cast<s16>(entry.id);
        UiSkill_DrawItemIconAndCount(item_id_arg,
                                     x_offset + row_node->x + icon_node->x,
                                     y_offset + row_node->y + icon_node->y,
                                     0xB5, 0);

        const UiLayoutNode* cost_node = LayoutNode(0x1A, 0x44A);
        UiSkill_DrawSkillCostAndInfo(entry.value,
                                     x_offset + row_node->x + cost_node->x,
                                     y_offset + row_node->y + cost_node->y,
                                     0xB5);
    }

    if (work->state == 17) {
        const StatusDownListEntry& sel_entry = work->skill_entries[scroll_offset + selected_row];
        if (sel_entry.value != 0) {
            const UiLayoutNode* sel_node = LayoutNode(0x1A, static_cast<u32>(0x42C + selected_row));
            const f32 pulse_alpha = *reinterpret_cast<const f32*>(&work->panel_sprites[1].raw[0x20]);
            UiSprite_SetGlobalAlpha(pulse_alpha);
            UiSprite_DrawPanel(2, 0x1A, 8, x_offset + sel_node->x, y_offset + sel_node->y, 0xBF);

            UiSprite_SetGlobalAlpha(1.0f);
            UiSprite_DrawNode(2, 0x1A, 0x41F, x_offset + sel_node->x, y_offset + sel_node->y, 0xC4);

            u32 cursor_frame_node = 0x420;
            if (work->touch_drag_state[0] == 0 && work->touch_drag_state[1] == 0 &&
                work->touch_drag_state[2] == 0 && work->lr_state_left == 0 &&
                work->lr_state_right == 0 && work->touch_hold_state >= 0) {
                cursor_frame_node = 0x421;
            }
            UiSprite_DrawNode(2, 0x1A, cursor_frame_node, x_offset + sel_node->x, y_offset + sel_node->y, 0xC4);
            UiSprite_DrawNode(2, 0x1A, 0x457, x_offset + sel_node->x, y_offset + sel_node->y, 0xC4);

            const UiLayoutNode* clip_node = LayoutNode(0x1A, 0x420);
            GpuModeSlotSet(0x30C, 3);
            UiScissor_SetRect(x_offset + sel_node->x + clip_node->x,
                              y_offset + sel_node->y + clip_node->y,
                              clip_node->rect->w, clip_node->rect->h, 1);

            const s32 anim_y = UiAnimSprite_GetPosY(&work->panel_sprites[3]);
            const s32 anim_x = UiAnimSprite_GetPosX(&work->panel_sprites[3]);
            UiSprite_DrawNode(2, 0x1A, 0x422,
                              x_offset + anim_x + sel_node->x,
                              y_offset + anim_y + sel_node->y, 0xC9);

            GpuModeSlotSet(0x30C, 0);

            const UiLayoutNode* icon_node = LayoutNode(0x1A, 0x458);
            const s32 item_id_arg = hide_names ? 0 : static_cast<s16>(sel_entry.id);
            UiSkill_DrawItemIconAndCount(item_id_arg,
                                         x_offset + sel_node->x + icon_node->x,
                                         y_offset + sel_node->y + icon_node->y,
                                         0xC9, 0);

            const UiLayoutNode* cost_node = LayoutNode(0x1A, 0x459);
            UiSkill_DrawSkillCostAndInfo(sel_entry.value,
                                         x_offset + sel_node->x + cost_node->x,
                                         y_offset + sel_node->y + cost_node->y,
                                         0xC9);
        }
    }

    if (UiListCursor_GetRowCount(cursor) <= 0) {
        UiSprite_DrawPanel(2, 0x1A, 0x1B, x_offset, y_offset, 0xDD);
    }

    UiScrollBar_Draw(cursor, x_offset, y_offset, 0x1A,
                     0x405, 0x406, 0x403, 0x400,
                     0x403, 0x403, 0x403, work->btn_touch_handle,
                     work->scroll_up_touch_handle, work->scroll_down_touch_handle,
                     0xC4, 0);
}

// DECOMP_FUNC(0x0032c4bc, 372)
void StatusDown_SortItemList() {
    auto* work = g_StatusDownWork;
    const u8* sort_cfg = Camp_GetSortConfig();
    const u8 item_sort = sort_cfg[0x16];
    const u8 sort_key = item_sort & 0x7F;
    const bool desc = (item_sort >> 7) != 0;

    if (sort_key == 1) {
        qsort_arm(work->item_entries, work->item_count, sizeof(StatusDownListEntry),
                  desc ? StatusDown_ItemSortByIdDesc : StatusDown_ItemSortByIdAsc);
    } else if (sort_key == 8) {
        qsort_arm(work->item_entries, work->item_count, sizeof(StatusDownListEntry),
                  desc ? StatusDown_ItemSortByTypeDesc : StatusDown_ItemSortByTypeAsc);
    } else if (sort_key == 2) {
        qsort_arm(work->item_entries, work->item_count, sizeof(StatusDownListEntry),
                  desc ? ItemSort_ByCountDesc : ItemSort_ByCountAsc);
    } else if (sort_key == 3) {
        qsort_arm(work->item_entries, work->item_count, sizeof(StatusDownListEntry),
                  desc ? ItemSort_ByNameDesc : ItemSort_ByNameAsc);
    }
}

// DECOMP_FUNC(0x00187014, 5176)

// Lifted from 0x00187014 (5176 B) via tools/h18_autolift_cfg.py (H18 v98-batch16).
// DECOMP_FUNC(0x00187014, 5176)
extern "C" u32 __h18_lift_00187014(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_DrawPartyAndSubViews");
extern "C" u32 __h18_lift_00187014(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    r10 = r0;
    sp = (sp) - (0x400u);
    sp = (sp) - (0x284u);
    r0 = 0x44e190u;
    s[16] = 0x3f800000u;
    r7 = r1;
    r5 = _cfg_rd32(r0);
    s[18] = s[16];
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0xd4u);
    _cfg_wr32((sp + 0x66cu), r0);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x61cu), r0);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x674u), r0);
    _cfg_wr32((sp + 0x664u), r0);
    r0 = __h18_call_0029af4c(r0, r1, r2, r3);
    r0 = _cfg_rd16s(r0);
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x1u; }
    if (N != V) { _cfg_wr32((sp + 0x664u), r0); }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    _cfg_wr32((sp + 0x678u), r0);
    if (Z) { goto L_001870a0; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001870a4; }
    r0 = __h18_call_0029af4c(r0, r1, r2, r3);
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001870a4; }
L_001870a0:;
    r9 = 0x1u;
L_001870a4:;
    r0 = 0xb3u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r10;
    r2 = 0x4u;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r6 = 0xb5u;
    r3 = r10;
    r2 = 0x6u;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r1 = r7;
    r0 = r10;
    r0 = __h18_call_0029adf0(r0, r1, r2, r3);
    r0 = (r5) + (0x500u);
    _cfg_wr32((sp + 0x67cu), r0);
    s[17] = 0x3e8f5c29u;
    s[21] = 0x0u;
    r0 = (r5) + (0x400u);
    r4 = 0x0u;
    _cfg_wr32((sp + 0x670u), r0);
L_0018710c:;
    r0 = (r5) + ((r4 << 1u));
    r8 = (r0) + (0x400u);
    r0 = _cfg_rd16((r8 + 0x82u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00187134; }
    r0 = _cfg_rd32((r5 + 0x400u));
    r11 = 0x0u;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_001871e0; }
    goto L_0018720c;
L_00187134:;
    r0 = _cfg_rd32((sp + 0x670u));
    r0 = _cfg_rd16s((r0 + 0x7eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00187154; }
    r0 = __h18_call_0029ad98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018719c;
L_00187154:;
    r0 = _cfg_rd32((sp + 0x670u));
    r0 = _cfg_rd16((r0 + 0x7eu));
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0018717c; }
    r0 = __h18_call_0029cb94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0018719c;
L_0018717c:;
    r0 = _cfg_rd32((sp + 0x670u));
    r6 = (sp) + (0x14u);
    r1 = r6;
    r0 = _cfg_rd16((r0 + 0x7eu));
    r0 = __h18_call_0029df14(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = __h18_call_0029cb94(r0, r1, r2, r3);
L_0018719c:;
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001874f4; }
    r0 = _cfg_rd32((sp + 0x678u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001874f4; }
    r0 = 0xb5u;
    r2 = (r4) + (0x500u);
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r10;
    r2 = (r2) + (0x4bu);
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001874f4;
L_001871e0:;
    r0 = _cfg_rd32((r5 + 0x40cu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00187274; }
    r0 = _cfg_rd32((sp + 0x66cu));
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    r2 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_0018720c; }
    r0 = (r5) + (0x2e4u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r11 = r0;
L_0018720c:;
    r0 = _cfg_rd32((r5 + 0x400u));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { goto L_0018723c; }
    r0 = _cfg_rd32((r5 + 0x53cu));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_00187274; }
    r0 = _cfg_rd32((r5 + 0x40cu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0018725c; }
    r0 = (r5) + (0x2e4u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r11 = r0;
L_0018723c:;
    r0 = _cfg_rd32((r5 + 0x400u));
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r5 + 0x544u)); }
    if (Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (!Z) { goto L_00187274; }
    r0 = _cfg_rd32((r5 + 0x40cu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00187268; }
L_0018725c:;
    r1 = (~(0x27u));
    r11 = (r0) * (r1);
    goto L_00187274;
L_00187268:;
    r0 = (r5) + (0x2e4u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r11 = r0;
L_00187274:;
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x14u);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x40fu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x1cu), r0);
    if (Z) { goto L_001872b8; }
    r1 = (0x1872a8u) + (0x7cu);
    r0 = (sp) + (0x620u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001872d0;
L_001872b8:;
    r0 = _cfg_rd16((r8 + 0x82u));
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1872ccu) + (0x60u);
    r0 = (sp) + (0x620u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_001872d0:;
    r0 = _cfg_rd32((r5 + 0x400u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V); }
    if (Z) { goto L_001872fc; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (Z) { r12 = 0xffu; }
    if (Z) { goto L_00187394; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_00187334; }
    goto L_00187354;
L_001872fc:;
    r0 = _cfg_rd32((r5 + 0x544u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { r12 = 0x5a5a5affu; }
    if (!Z) { goto L_00187394; }
    goto L_00187390;
L_00187334:;
    r1 = _cfg_rd32((r5 + 0x40cu));
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00187354; }
    r0 = _cfg_rd32((sp + 0x66cu));
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    r1 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00187390; }
L_00187354:;
    r0 = _cfg_rd32((sp + 0x67cu));
    r1 = _cfg_rd8((r0 + 0x48u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00187370; }
    r1 = _cfg_rd32((r5 + 0x54cu));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { goto L_00187390; }
L_00187370:;
    r0 = (r5) + (r4);
    r12 = 0xffu;
    r0 = _cfg_rd8((r0 + 0x4c2u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00187390; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r12 = 0xdc0f14ffu; }
    goto L_00187394;
L_00187390:;
    r12 = 0x8400ffu;
L_00187394:;
    r0 = _cfg_rd32((sp + 0x1cu));
    r1 = _cfg_rd32((sp + 0x1cu));
    r2 = _cfg_rd16s((r6 + 0xau));
    r11 = (r11) + (r10);
    r3 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = _cfg_rd16s((r1 + 0x8u));
    r2 = (r2) + (r3);
    s[4] = s[18];
    r0 = (r0) + (r1);
    r1 = (r2) + (r7);
    r0 = (r0) + (r11);
    s[0] = r1;
    s[2] = r0;
    s[3] = s[21];
    r2 = (sp) + (0x620u);
    r1 = r12;
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[17];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x40eu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x664u));
    r2 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r6 + 0xau));
    r3 = _cfg_rd16s((r6 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r3);
    r1 = (r0) + (r11);
    r0 = _cfg_rd16s((r8 + 0x82u));
    r3 = 0xb5u;
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001874f4; }
    r0 = _cfg_rd32((sp + 0x670u));
    r1 = _cfg_rd16s((r0 + 0x7eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00187464; }
    r0 = _cfg_rd16((r8 + 0x82u));
    r1 = 0x1u;
    r0 = __h18_call_0029ac70(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x674u), r0);
    /* nop/hint */
    goto L_0018747c;
L_00187464:;
    r0 = _cfg_rd32((sp + 0x678u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    r0 = _cfg_rd16((r8 + 0x82u));
    if (Z) { goto L_00187530; }
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
L_00187478:;
    _cfg_wr32((sp + 0x674u), r0);
L_0018747c:;
    r0 = _cfg_rd16s((r6 + 0xau));
    r2 = 0xb5u;
    r1 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r2 = 0x7u;
    r1 = 0x1au;
    r3 = (r0) + (r11);
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r1 = 0x413u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = _cfg_rd32((sp + 0x674u));
    r12 = r0;
    r0 = 0x4u;
    r2 = (0x1874c4u) + (0x368u);
    r1 = 0xbau;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r8);
    }
    r1 = _cfg_rd16s((r6 + 0xau));
    r2 = _cfg_rd16s((r12 + 0xau));
    r3 = _cfg_rd16s((r6 + 0x8u));
    r0 = _cfg_rd16s((r12 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r3);
    r1 = (r0) + (r11);
    r3 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001874f4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0018710c; }
    r0 = _cfg_rd32((r5 + 0x400u));
    r11 = 0x4e3u;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00187590; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_00187548; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_00187578; }
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (Z) { goto L_00187590; }
    goto L_001875ec;
L_00187530:;
    /* nop/hint */
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x22u)); }
    if (!Z) { goto L_00187478; }
    goto L_0018747c;
L_00187548:;
    r0 = _cfg_rd32((r5 + 0x40cu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00187590; }
    r0 = _cfg_rd32((sp + 0x66cu));
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = (r0) - (0x1u);
    r0 = _cfg_rd32((sp + 0x61cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_001875e0; }
    r0 = _cfg_rd32((r5 + 0x400u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { goto L_00187590; }
L_00187578:;
    r0 = _cfg_rd32((sp + 0x66cu));
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = (r0) - (0x1u);
    r0 = _cfg_rd32((sp + 0x61cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_001875e0; }
L_00187590:;
    r0 = _cfg_rd32((sp + 0x61cu));
    r0 = (r5) + ((r0 << 1u));
    r0 = (r0) + (0x400u);
    r2 = _cfg_rd16((r0 + 0x82u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001875e0; }
    r0 = _cfg_rd32((sp + 0x61cu));
    r1 = _cfg_rd32((sp + 0x664u));
    r3 = 0x0u;
    r0 = (r0) + (r5);
    r0 = _cfg_rd8((r0 + 0x4c2u));
    _cfg_wr32((sp + 0x8u), r3);
    _cfg_wr32((sp + 0xcu), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd32((sp + 0x61cu));
    r1 = r7;
    r3 = (r0) + (0x400u);
    r3 = (r3) + (0x2cu);
    r0 = r10;
    r0 = __h18_call_0029a520(r0, r1, r2, r3);
L_001875e0:;
    r0 = _cfg_rd32((r5 + 0x400u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_0018772c; }
L_001875ec:;
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (Z) { goto L_0018772c; }
    r1 = _cfg_rd32((sp + 0x67cu));
    r1 = _cfg_rd8((r1 + 0x38u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00187be0; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    r0 = 0xbfu;
    r3 = r10;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r7);
    if (Z) { goto L_001879a8; }
    r2 = 0x9u;
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
L_00187630:;
    r0 = 0x0u;
L_00187634:;
    r1 = (r5) + ((r0 << 1u));
    r1 = (r1) + (0x400u);
    r2 = _cfg_rd16((r1 + 0xa2u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00187660; }
    r1 = _cfg_rd16((r1 + 0xa4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001879c4; }
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00187634; }
L_00187660:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    s[20] = 0x3e99999au;
    if (!Z && (N == V)) { goto L_001879cc; }
    r4 = 0xb3u;
    r3 = r10;
    r2 = r11;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = 0x4e4u;
    r3 = r10;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r10;
    r2 = ((r4 << 3u)) - (r4);
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x4e6u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r6 = (sp) + (0x620u);
    r1 = (0x1876e0u) + (0x160u);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = _cfg_rd16s((r4 + 0x8u));
    s[4] = s[18];
    r0 = (r0) + (r7);
    r1 = (r1) + (r10);
    s[0] = r0;
    s[2] = r1;
    s[3] = s[21];
    r1 = 0x323232ffu;
    r2 = r6;
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[20];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00187be0;
L_0018772c:;
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    r6 = 0x0u;
    if (!Z) { goto L_00187744; }
    r0 = _cfg_rd32((r5 + 0x40cu));
    r1 = (~(0x27u));
    r6 = (r0) * (r1);
L_00187744:;
    r1 = 0x54au;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r8 = 0xb3u;
    r6 = (r6) + (r10);
    r3 = r6;
    r2 = r11;
    r1 = 0x1au;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = 0x4e4u;
    r3 = r6;
    r1 = 0x1au;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r6;
    r2 = ((r8 << 3u)) - (r8);
    r1 = 0x1au;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r10;
    r2 = 0x13u;
    r1 = 0x1au;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x400u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { goto L_00187858; }
    r0 = _cfg_rd32((sp + 0x66cu));
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = (r0) - (0x1u);
    r0 = _cfg_rd32((sp + 0x61cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00187858; }
    r1 = _cfg_rd32((sp + 0x664u));
    r0 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32((r5 + 0x540u));
    r3 = 0x435u;
    r1 = r7;
    r2 = ((r0) & 0xFFFFu);
    r0 = r6;
    r0 = __h18_call_0029a520(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00187be0;
L_00187858:;
    r1 = 0x40fu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32((r5 + 0x540u));
    r8 = (r5) + (0x540u);
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r11 = (sp) + (0x620u);
    r1 = (0x187884u) + (0x3d0u);
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = _cfg_rd16s((r9 + 0xau));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r3 = _cfg_rd16s((r9 + 0x8u));
    r0 = (r0) + (r1);
    r1 = (r0) + (r7);
    r2 = (r2) + (r3);
    r0 = (r2) + (r6);
    s[1] = r1;
    s[0] = r0;
    s[4] = s[18];
    s[3] = s[21];
    s[2] = s[17];
    r1 = 0x8400ffu;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r2 = r11;
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x40eu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x664u));
    r2 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r2) + (r1);
    r12 = _cfg_rd32(r8);
    r1 = (r3) + (r0);
    r2 = (r2) + (r7);
    r1 = (r1) + (r6);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r12)));
    r3 = 0xb5u;
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    /* nop/hint */
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0xb5u;
    r2 = 0x7u;
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x1au;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r1 = 0x413u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = (0x187968u) - (0x13cu);
    r2 = 0xbau;
    r1 = 0x4u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r8);
    }
    r3 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r3);
    r3 = 0x1u;
    r0 = (r0) + (r2);
    r2 = (r1) + (r7);
    r1 = (r0) + (r6);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00187be0;
L_001879a8:;
    r2 = 0x12u;
    r1 = 0x1au;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00187630;
L_001879c4:;
    r0 = (r0) + (0x1u);
    goto L_00187660;
L_001879cc:;
    r6 = (r0) - (0x1u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N == V) { s[19] = 0x3e4ccccdu; }
    if (N != V) { goto L_00187be0; }
L_001879dc:;
    r1 = _cfg_rd32((r5 + 0x400u));
    r9 = 0x0u;
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (Z) { goto L_00187a08; }
    (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V);
    if (Z) { goto L_00187a28; }
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V); }
    if (Z) { goto L_00187a50; }
    goto L_00187a68;
L_00187a08:;
    r0 = _cfg_rd32((r5 + 0x40cu));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = (r0 << 3u);
    r9 = (0x0u) - (r0);
    if (Z || (N != V)) { goto L_00187a88; }
    (void)_cfg_add_f(r9, 0x2cu, N, Z, C, V);
    if (N == V) { goto L_00187a88; }
    goto L_00187a48;
L_00187a28:;
    r0 = _cfg_rd32((r5 + 0x40cu));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = (r0) - ((r0 << 2u));
    r9 = (r0 << 3u);
    if (Z || (N != V)) { goto L_00187a80; }
    r9 = (r9) + (0x84u);
    (void)_cfg_add_f(r9, 0x2cu, N, Z, C, V);
    if (N == V) { goto L_00187a88; }
L_00187a48:;
    r9 = (~(0x2bu));
    goto L_00187a88;
L_00187a50:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00187a68; }
    r0 = _cfg_rd32((r5 + 0x40cu));
    r9 = (r0 << 4u);
    (void)_cfg_sub_f(r9, 0x84u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = 0x84u; }
L_00187a68:;
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V); }
    if (Z) { goto L_00187a80; }
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V); }
    if (!Z) { goto L_00187a88; }
L_00187a80:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00187da4; }
L_00187a88:;
    r1 = (r6) + (0x400u);
    r1 = (r1) + (0x3fu);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0xb3u;
    r4 = (r10) + (r9);
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r8 + 0x8u));
    r2 = 0xau;
    r1 = 0x1au;
    r3 = (r0) + (r4);
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r1 = 0x43eu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r8 + 0xau));
    r3 = _cfg_rd16s((r8 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r12 = (r5) + ((r6 << 1u));
    r12 = (r12) + (0x400u);
    r1 = (r1) + (r2);
    r12 = _cfg_rd16s((r12 + 0xa2u));
    r0 = (r0) + (r3);
    r2 = (r1) + (r7);
    r1 = (r0) + (r4);
    r3 = 0xb5u;
    r0 = r12;
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
L_00187b18:;
    r0 = (r5) + ((r6 << 1u));
    s[17] = 0x3d8f5c29u;
    r4 = 0x0u;
    r11 = (r0) + (0x400u);
    r9 = (r9) + (r10);
L_00187b2c:;
    r0 = _cfg_rd32((r5 + 0x400u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00187bcc; }
    r0 = (r5) + ((r4 << 1u));
    r0 = (r0) + (0x400u);
    r0 = _cfg_rd16((r0 + 0xb2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00187bcc; }
    r1 = _cfg_rd16((r11 + 0xa2u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00187bcc; }
    r0 = _cfg_rd32((r5 + 0x40cu));
    r3 = 0x88888889u;
    r1 = 0x0u;
    r2 = r0;
    { u64 _p = ((static_cast<u64>(r2) << 32) | static_cast<u64>(r1)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r3)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r2, 3u);
    r1 = (r1) - (_cfg_asr32(r2, 31u));
    r1 = (r1) - ((r1 << 4u));
    r0 = (r0) + (r1);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r8 + 0xau));
    r1 = 0xbfu;
    r2 = 0x50du;
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r8 + 0x8u));
    r1 = 0x1au;
    r3 = (r0) + (r9);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00187bcc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00187b2c; }
    r6 = _cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (!N) { goto L_001879dc; }
L_00187be0:;
    r0 = _cfg_rd32((sp + 0x66cu));
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_00187cdc; }
    r0 = 0xddu;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r10;
    r2 = 0x1bu;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r1 = 0x544u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_0029af4c(r0, r1, r2, r3);
    r0 = _cfg_rd16(r0);
    /* nop/hint */
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00187c70; }
    r0 = _cfg_rd16((r0 + 0x16u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00188404; }
    goto L_00187c70;
L_00187c70:;
    r1 = (0x187c78u) + (0x398u);
    r0 = (sp) + (0x620u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_00187c7c:;
    r6 = (sp) + (0x620u);
    r1 = 0x2u;
    r0 = r6;
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd16s((r4 + 0x8u));
    s[4] = s[16];
    s[3] = s[21];
    r2 = _cfg_rd16s(r2);
    r0 = (r2) - (r0);
    r2 = r6;
    r0 = (r0) + ((r0 >> 31u));
    r0 = (r1) + (_cfg_asr32(r0, 1u));
    r1 = _cfg_rd16s((r4 + 0xau));
    r0 = (r0) + (r10);
    s[2] = r0;
    r1 = (r1) + (r7);
    s[0] = r1;
    r1 = (~(0x0u));
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = 0x3e040000u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_00187cdc:;
    r0 = _cfg_rd32((r5 + 0x400u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V); }
    if (!Z) { goto L_00187d94; }
    r6 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r4 = _cfg_rd32(r6);
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r1 = (r4) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_00187d40; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_00187d40:;
    r0 = (r5) + (0x370u);
    r0 = __h18_call_0029a504(r0, r1, r2, r3);
    r4 = _cfg_rd32(r6);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r1 = (r4) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_00187d94; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_00187d94:;
    sp = (sp) + (0x400u);
    sp = (sp) + (0x284u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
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
L_00187da4:;
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_00187dbc; }
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V); }
    if (!Z) { goto L_00187dc8; }
L_00187dbc:;
    r0 = _cfg_rd32((sp + 0x66cu));
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
L_00187dc8:;
    r1 = _cfg_rd32((r5 + 0x400u));
    (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x66cu)); }
    if (Z) { r0 = __h18_call_0029f0f4(r0, r1, r2, r3); }
    r1 = _cfg_rd32((r5 + 0x40cu));
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001881b4; }
    r1 = _cfg_rd32((sp + 0x61cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001881b4; }
    r1 = 0x50bu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r0 = (r5) + (0xb4u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r8 + 0xau));
    r1 = 0xbfu;
    r2 = 0x16u;
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r8 + 0x8u));
    r1 = 0x1au;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r8 + 0xau));
    r1 = 0xc2u;
    r2 = 0x4ffu;
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r8 + 0x8u));
    r1 = 0x1au;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x418u));
    r2 = 0x500u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r5 + 0x41cu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00187eb0; }
    r0 = _cfg_rd32((r5 + 0x420u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r5 + 0x424u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd32((r5 + 0x428u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00187eb0; }
    r0 = _cfg_rd32((r5 + 0x414u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r2 = 0x501u; }
L_00187eb0:;
    r0 = _cfg_rd16s((r8 + 0xau));
    r4 = 0xc4u;
    r1 = 0x1au;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = _cfg_rd16s((r8 + 0x8u));
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r8 + 0xau));
    r2 = 0x503u;
    r1 = 0x1au;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = _cfg_rd16s((r8 + 0x8u));
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r8 + 0xau));
    r2 = (r4) + (0x440u);
    r1 = 0x1au;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = _cfg_rd16s((r8 + 0x8u));
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x500u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r11 = r0;
    r0 = 0x44ea00u;
    r1 = _cfg_rd32(r0);
    r0 = 0x3u;
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x30cu);
    r1 = _cfg_rd32(r4);
    r1 = (r4) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V); }
    if (Z) { goto L_00187f70; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_00187f70:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r11 + 0xcu));
    r1 = _cfg_rd16s((r8 + 0xau));
    r3 = _cfg_rd16s((r11 + 0xau));
    r4 = _cfg_rd16s((r11 + 0x8u));
    r12 = _cfg_rd16s((r8 + 0x8u));
    r11 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r0 = (r1) + (r3);
    r3 = (r12) + (r4);
    r1 = (r0) + (r7);
    r0 = (r3) + (r10);
    r3 = r11;
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r0 = (r5) + (0x1ccu);
    /* nop/hint */
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r8 + 0xau));
    r0 = (r0) + (r7);
    r4 = (r0) + (r1);
    r0 = (r5) + (0x1ccu);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r8 + 0x8u));
    r0 = (r0) + (r10);
    r11 = 0xc9u;
    r3 = (r0) + (r1);
    r2 = 0x502u;
    r1 = 0x1au;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r1 = _cfg_rd32(r0);
    r0 = 0x0u;
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x30cu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    goto L_00188060;
L_00188060:;
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00188088; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_00188088:;
    r1 = 0x50au;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x670u));
    r0 = _cfg_rd16((r0 + 0xa2u));
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1880b0u) + (0x330u);
    r0 = (sp) + (0x620u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r8 + 0xau));
    r2 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r8 + 0x8u));
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = (r1) + (r2);
    r1 = (r1) + (r7);
    r0 = (r0) + (r3);
    r0 = (r0) + (r10);
    s[0] = r1;
    s[2] = r0;
    s[4] = s[18];
    s[3] = s[21];
    r2 = (sp) + (0x620u);
    r1 = (~(0x0u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[19];
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x509u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x664u));
    r2 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r8 + 0xau));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r3 = _cfg_rd16s((r8 + 0x8u));
    r0 = _cfg_rd32((sp + 0x670u));
    r1 = (r1) + (r2);
    r3 = (r3) + (r12);
    r2 = (r1) + (r7);
    r1 = (r3) + (r10);
    r0 = _cfg_rd16s((r0 + 0xa2u));
    r3 = 0xc9u;
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x670u));
    r0 = _cfg_rd16((r0 + 0xa2u));
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x508u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = (sp) + (0x8u);
    r1 = (0x188170u) + (0x27cu);
    r3 = r0;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = 0x4u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r1 = _cfg_rd16s((r8 + 0xau));
    r2 = _cfg_rd16s((r3 + 0xau));
    r12 = _cfg_rd16s((r8 + 0x8u));
    r0 = _cfg_rd16s((r3 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r7);
    r0 = (r0) + (r12);
    r1 = (r0) + (r10);
    r3 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00187b18;
L_001881b4:;
    r1 = 0x43fu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r1 = 0x4f1u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32((r8 + 0xcu));
    r2 = _cfg_rd32((r5 + 0x40cu));
    r0 = _cfg_rd16s(r3);
    r1 = _cfg_rd16s(r1);
    r4 = (r2 << 4u);
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (N != V) { r4 = r0; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00188270; }
    r0 = 0x44ea00u;
    r1 = _cfg_rd32(r0);
    r0 = 0x3u;
    r11 = (r1) + (0x1000u);
    r11 = (r11) + (0x30cu);
    r1 = _cfg_rd32(r11);
    r2 = (r11) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r11 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_00188240; }
    r1 = _cfg_rd32((r11 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r11 + 0x18u), r0);
L_00188240:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r8 + 0xcu));
    r2 = _cfg_rd16s((r8 + 0x8u));
    r1 = _cfg_rd16s((r8 + 0xau));
    r3 = _cfg_rd16s((r0 + 0x2u));
    r0 = _cfg_rd16s(r0);
    r12 = (r2) + (r10);
    r1 = (r1) + (r7);
    r2 = (r0) + (r4);
    r0 = r12;
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
L_00188270:;
    r0 = 0xb3u;
    r4 = (r10) + (r9);
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r4;
    r2 = 0x15u;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r1 = 0x4f6u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd32((sp + 0x670u));
    r1 = (r1) + (r4);
    r2 = (r2) + (r7);
    r3 = 0xb5u;
    r0 = _cfg_rd16s((r0 + 0xa2u));
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    r1 = 0x4f7u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r11 = r0;
    r0 = _cfg_rd32((sp + 0x670u));
    r0 = _cfg_rd16((r0 + 0xa2u));
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1882f4u) + (0xecu);
    r0 = (sp) + (0x620u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r11 + 0x8u));
    r0 = _cfg_rd16s((r11 + 0xau));
    s[4] = s[18];
    r1 = (r1) + (r4);
    r0 = (r0) + (r7);
    s[0] = r1;
    s[1] = r0;
    s[3] = s[21];
    s[2] = s[20];
    r2 = (sp) + (0x620u);
    r1 = 0xffu;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = 0x2u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x670u));
    r0 = _cfg_rd16((r0 + 0xa2u));
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    r11 = r0;
    r1 = 0x4fbu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r3 = (sp) + (0x8u);
    r1 = (0x18835cu) + (0x90u);
    r12 = r0;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r11);
    }
    r2 = 0xc9u;
    r0 = 0x4u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd16s((r12 + 0xau));
    r1 = _cfg_rd16s((r12 + 0x8u));
    r3 = 0x1u;
    r2 = (r0) + (r7);
    r1 = (r1) + (r4);
    r0 = 0x0u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_00187b18; }
    r0 = 0x44ea00u;
    r1 = _cfg_rd32(r0);
    r0 = 0x0u;
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x30cu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00187b18; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
    goto L_00187b18;
L_00188404:;
    r1 = (0x18840cu) + (0x10u);
    r0 = (sp) + (0x620u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00187c7c;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

void StatusDown_DrawPartyAndSubViews(s32 x_offset, s32 y_offset) {
    (void)__h18_lift_00187014(static_cast<u32>(x_offset), static_cast<u32>(y_offset), 0u, 0u);
}
#if 0
void StatusDown_DrawPartyAndSubViews(s32 x_offset, s32 y_offset) {
    StatusDownWork* work = g_StatusDownWork;
    if (work == nullptr) {
        return;
    }

    const s32 selected_row = UiListCursor_GetSelectedRow(&work->list_cursor_main);
    bool mask_names = false;
    const s32 main_menu_id = Camp_GetMainMenuId();
    if (main_menu_id == 0xD) {
        mask_names = true;
    } else if (main_menu_id == 6) {
        const u16* actor_ptr = Camp_GetSelectedActorPtr();
        if (actor_ptr != nullptr && !Camp_IsActorPlayer(*actor_ptr)) {
            mask_names = true;
        }
    }

    UiSprite_DrawPanel(2, 0x1A, 4, x_offset, y_offset, 0xB3);
    UiSprite_DrawPanel(2, 0x1A, 6, x_offset, y_offset, 0xB5);
    StatusDown_DrawLRPrompts(x_offset, y_offset);

    for (s32 i = 0; i < 8; ++i) {
        const u16 demon_id = work->party_ids[i];
        const u32 node_id = static_cast<u32>(0x414 + i);
        if (demon_id != 0) {
            s32 highlight = 0;
            if (work->new_party_flags[i] != 0) {
                highlight = 1;
            }
            StatusDown_DrawPartySlotRow(x_offset, y_offset, demon_id, node_id, 1.0f, 0, 1, highlight);
        } else {
            StatusDown_DrawPartySlotRow(x_offset, y_offset, 0, node_id, 1.0f, 0, 1, 0);
        }
    }

    if (work->has_sub_ids_a != 0) {
        for (s32 i = 0; i < 8; ++i) {
            const u16 sub_id = work->sub_ids_a[i];
            if (sub_id != 0) {
                const u32 node_id = static_cast<u32>(0x434 + i);
                StatusDown_DrawPartySlotRow(x_offset, y_offset, sub_id, node_id, 1.0f, 1, 0, 0);
            }
        }
    }
}
#endif


// DECOMP_FUNC(0x001ca648, 8908)
extern "C" u32 __h18_lift_001ca648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_CalcTaskCallback");
extern "C" u32 __h18_lift_001ca648(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x44e190u;
    sp = (sp) - (0x5cu);
    r7 = 0x0u;
    r4 = _cfg_rd32(r0);
    r0 = 0x2388u;
    _cfg_wr8((r0 + r4), r7);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xd4u);
    r0 = __h18_call_0029e3bc(r0, r1, r2, r3);
    r5 = (r4) + (0x400u);
    r9 = r0;
    _cfg_wr8((r4 + 0x481u), r7);
    r0 = _cfg_rd16s((r5 + 0x76u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x418u), r0);
    r0 = _cfg_rd16s((r5 + 0x78u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x41cu), r0);
    r0 = _cfg_rd16s((r5 + 0x74u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x420u), r0);
    r0 = _cfg_rd16s((r5 + 0x7au));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x424u), r0);
    r0 = _cfg_rd16s((r5 + 0x7cu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    r1 = (~(0x0u));
    r8 = (r4) + (0x400u);
    _cfg_wr32((r4 + 0x428u), r0);
    r8 = (r8) + (0x14u);
    r6 = 0x0u;
    _cfg_wr32((r4 + 0x414u), r1);
L_001ca6cc:;
    r0 = (r4) + ((r6 << 1u));
    r0 = (r0) + (0x400u);
    r0 = _cfg_rd16s((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001ca6f0; }
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_001ca790; }
L_001ca6f0:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x23u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001ca6cc; }
L_001ca6fc:;
    /* nop/hint */
    r0 = __h18_call_00288700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x424u), r7); }
    if (Z) { _cfg_wr32((r4 + 0x428u), r7); }
    r0 = _cfg_rd32((r4 + 0x400u));
    (void)_cfg_sub_f(r0, 0x1cu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001cc4c8; case 1u: goto L_001ca798; case 2u: goto L_001ca808; case 3u: goto L_001caa9c; case 4u: goto L_001cabdc; case 5u: goto L_001cc4c8; case 6u: goto L_001cacec; case 7u: goto L_001caf5c; case 8u: goto L_001cafcc; case 9u: goto L_001cb020; case 10u: goto L_001cc4c8; case 11u: goto L_001cb1a8; case 12u: goto L_001cc4c8; case 13u: goto L_001cc4c8; case 14u: goto L_001cb250; case 15u: goto L_001cb39c; case 16u: goto L_001cb41c; case 17u: goto L_001cb5d0; case 18u: goto L_001cb780; case 19u: goto L_001cb91c; case 20u: goto L_001cbcb8; case 21u: goto L_001cbd78; case 22u: goto L_001cbf78; case 23u: goto L_001cbfac; case 24u: goto L_001cc094; case 25u: goto L_001cc15c; case 26u: goto L_001cc2ac; case 27u: goto L_001cc404; default: break; } }
    goto L_001cc4c8;
L_001ca790:;
    _cfg_wr32((r4 + 0x414u), r6);
    goto L_001ca6fc;
L_001ca798:;
    r0 = (r4) + (0x28u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca7ec; }
    r1 = 0x0u;
    r0 = (r4) + (0x28u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
L_001ca7c4:;
    r0 = 0x44e190u;
    r1 = _cfg_rd32((r4 + 0x408u));
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = __h18_call_0026b0d0(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x410u), r0);
    goto L_001cc4c8;
L_001ca7ec:;
    r1 = 0x1u;
    r0 = (r4) + (0x28u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    goto L_001ca7c4;
L_001ca808:;
    r0 = (r4) + (0x28u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x28u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = _cfg_rd32((r4 + 0x408u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ca894; }
    r0 = (r4) + (0x28u);
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { goto L_001ca8b0; }
    r1 = 0x1u;
    r0 = (r4) + (0x28u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_001ca854:;
    r0 = 0x44e190u;
    r1 = 0x1u;
    r8 = 0x0u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    r0 = _cfg_rd32((r4 + 0x408u));
    if (Z) { r8 = 0x1u; }
    r6 = 0x27u;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_001ca8c8; }
    goto L_001ca8f0;
L_001ca894:;
    r0 = 0x44e190u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    r1 = _cfg_rd32((r0 + 0x400u));
    _cfg_wr32((r0 + 0x400u), r7);
    r0 = (r0 + 0x400u);
    _cfg_wr32((r0 + 0x4u), r1);
    goto L_001cc4c8;
L_001ca8b0:;
    r1 = 0x0u;
    r0 = (r4) + (0x28u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001ca854;
L_001ca8c8:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x2fu; }
    if (!Z) { goto L_001caa14; }
    r0 = __h18_call_00293d64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r6 = 0x28u; }
    if (Z) { goto L_001ca8f0; }
    r0 = _cfg_rd16s((r5 + 0x7eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r6 = 0x1fu; }
L_001ca8f0:;
    r0 = _cfg_rd32((r4 + 0x408u));
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (Z) { r6 = 0x20u; }
    if (Z) { goto L_001caa14; }
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (!Z) { goto L_001ca954; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x30u; }
    if (!Z) { goto L_001caa14; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca964; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca964; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca964; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { r6 = 0x29u; }
    if (Z) { goto L_001ca964; }
L_001ca954:;
    r0 = _cfg_rd32((r4 + 0x408u));
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (Z) { goto L_001ca96c; }
    goto L_001ca9b0;
L_001ca964:;
    r6 = 0x5eu;
    goto L_001ca954;
L_001ca96c:;
    /* nop/hint */
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca9c0; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca9c0; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ca9c0; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { r6 = 0x2au; }
    if (Z) { goto L_001ca9c0; }
L_001ca9b0:;
    r0 = _cfg_rd32((r4 + 0x408u));
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    if (!Z) { goto L_001caa14; }
    goto L_001ca9c8;
L_001ca9c0:;
    r6 = 0x5fu;
    goto L_001ca9b0;
L_001ca9c8:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x31u; }
    if (!Z) { goto L_001caa14; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001caa94; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001caa94; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001caa94; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { r6 = 0x2bu; }
    if (Z) { goto L_001caa94; }
L_001caa14:;
    /* nop/hint */
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x408u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_001cc4c8; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x408u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_001cc4c8; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x408u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_001cc4c8; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x408u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_001cc4c8; }
    r0 = __h18_call_00288408(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = __h18_call_00288408(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { r0 = r6; }
    if (!Z) { r0 = __h18_call_002b8b78(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_001cc4c8;
L_001caa94:;
    r6 = 0x60u;
    goto L_001caa14;
L_001caa9c:;
    r0 = (r4) + (0xb4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x1ccu);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001caae4; }
    r0 = __h18_call_00288700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001caae4; }
    r1 = 0x0u;
    r0 = 0x4u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cb640; }
L_001caae4:;
    r0 = _cfg_rd32((r4 + 0x428u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001cb640; }
    r0 = _cfg_rd8((r5 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001cab24; }
    r0 = __h18_call_00288700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cab24; }
    r1 = 0x0u;
    r0 = 0x3u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cb700; }
L_001cab24:;
    r0 = _cfg_rd32((r4 + 0x424u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001cb700; }
    r0 = (~(0x0u));
    r1 = (r4) + (0x2000u);
    r2 = (sp) + (0x4u);
    r8 = 0x1u;
    r1 = (r1) + (0x388u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r7);
    _cfg_wr32(_b + 12u, r8);
    }
    r3 = r0;
    r2 = (r4) + (0x400u);
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xd4u);
    r2 = (r2) + (0x2cu);
    r1 = 0x0u;
    r6 = r0;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cab9c; }
    r0 = r6;
    _cfg_wr8((r4 + 0x410u), r8);
    r0 = __h18_call_0029e3bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    goto L_001cade4;
L_001cab94:;
    _cfg_wr8((r4 + 0x481u), r0);
    goto L_001cc4c8;
L_001cab9c:;
    r0 = _cfg_rd8((r5 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001cc4c8; }
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = r6;
    _cfg_wr8((r4 + 0x410u), r8);
    r0 = __h18_call_0029e3bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    goto L_001cade4;
L_001cabdc:;
    r0 = _cfg_rd32((r4 + 0x40cu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { r6 = 0x0u; }
    if (N != V) { goto L_001cc4c8; }
    if (!Z) { goto L_001cac80; }
L_001cabf0:;
    r0 = (r4) + ((r6 << 1u));
    r0 = (r0) + (0x400u);
    r0 = _cfg_rd16((r0 + 0x82u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cacd8; }
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cabf0; }
L_001cac10:;
    r9 = 0x1u;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xd4u);
    r3 = r9;
    r2 = 0x8u;
    r1 = (r6) + (0x1u);
    r8 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r1 = r6;
    r0 = r8;
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = (r4) + (0x2e4u);
    _cfg_wr8((r4 + 0x410u), r9);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0x370u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r2 = (r6) + (0x400u);
    r2 = (r2) + (0x14u);
    r1 = 0x1au;
    r0 = (r4) + (0x370u);
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r1 = 0x388u;
    r0 = 0xa0u;
    _cfg_wr16((r1 + r4), r0);
L_001cac80:;
    r1 = 0x0u;
    r0 = (r4) + (0x2e4u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = (r4) + (0x370u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = __h18_call_0026b01c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026b0d0(r0, r1, r2, r3);
    r0 = 0x44e190u;
    r1 = 0x5u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001cc4c8;
L_001cacd8:;
    r0 = _cfg_rd16((r5 + 0xa2u));
    r1 = (r4) + ((r6 << 1u));
    r1 = (r1) + (0x400u);
    _cfg_wr16((r1 + 0x82u), r0);
    goto L_001cac10;
L_001cacec:;
    r0 = (r4) + (0xb4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x1ccu);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40cu));
    r6 = (r4) + (0x400u);
    r6 = (r6) + (0xcu);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cc4c8; }
    if (!Z) { goto L_001cad60; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xd4u);
    r9 = r0;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r8 = r0;
    r0 = r9;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r10 = 0x1u;
    r1 = (r0) + (0x1u);
    r3 = r10;
    r2 = 0x9u;
    r0 = r9;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r1 = r8;
    r0 = r9;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x410u), r10);
L_001cad60:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xd4u);
    r9 = r0;
    r0 = __h18_call_0029e3bc(r0, r1, r2, r3);
    r8 = r0;
    r0 = (~(0x0u));
    r1 = (r4) + (0x2000u);
    r2 = (sp) + (0x4u);
    r10 = 0x1u;
    r1 = (r1) + (0x388u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r7);
    _cfg_wr32(_b + 12u, r10);
    }
    r3 = r0;
    r2 = (r4) + (0x400u);
    _cfg_wr32(sp, r0);
    r2 = (r2) + (0x2cu);
    r1 = 0x0u;
    r0 = r9;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cadcc; }
    r1 = 0x0u;
    r0 = r9;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cadf8; }
L_001cadcc:;
    r0 = r9;
    _cfg_wr8((r4 + 0x410u), r10);
    r0 = __h18_call_0029e3bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
L_001cade4:;
    r0 = 0x100016cu;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cc4c8;
L_001cadf8:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cae20; }
    r0 = 0x2388u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001caefc; }
L_001cae20:;
    r0 = r9;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r8 = r0;
    r0 = r9;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r8 = (r8) + (r0);
    r0 = r9;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r0 = (r8) - (r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r0 = r9;
    if (Z) { goto L_001caeb4; }
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r0 = r9;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r8 = 0x44e190u;
    r0 = r9;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r10 = r0;
    r0 = r9;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r10);
    _cfg_wr32((r4 + 0x53cu), r0);
    r0 = 0x100016du;
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r1 = 0x238cu;
    _cfg_wr32((r1 + r4), r0);
    r0 = _cfg_rd32(r8);
    r2 = _cfg_rd32((r4 + 0x40cu));
    r1 = 0x7u;
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r3 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    _cfg_wr32((r4 + 0x550u), r7);
    _cfg_wr32(r6, r2);
    goto L_001cc4c8;
L_001caeb4:;
    /* nop/hint */
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
    _cfg_wr32((r4 + 0x53cu), r0);
    r0 = 0x44e190u;
    r8 = _cfg_rd32((r4 + 0x40cu));
    r1 = 0x7u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x100016du;
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r1 = 0x238cu;
    _cfg_wr32((r1 + r4), r0);
    _cfg_wr32((r4 + 0x550u), r7);
    _cfg_wr32(r6, r8);
    goto L_001cc4c8;
L_001caefc:;
    r1 = 0x1u;
    r0 = 0xau;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = 0x100016eu;
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    r1 = 0x238cu;
    _cfg_wr32((r1 + r4), r0);
    r0 = r9;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
    _cfg_wr32((r4 + 0x53cu), r0);
    r0 = 0x44e190u;
    r1 = _cfg_rd32((r4 + 0x40cu));
    r2 = 0x7u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r3 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    }
    _cfg_wr32((r4 + 0x550u), r7);
    _cfg_wr32(r6, r1);
    goto L_001cc4c8;
L_001caf5c:;
    r0 = (r4) + (0xb4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x1ccu);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = 0x238cu;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_00295624(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc4c8; }
    r0 = 0x2391u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cc4c8; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xd4u);
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x53cu));
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_001cb004; }
    r0 = _cfg_rd16s((r5 + 0x7eu));
    r1 = 0x3u;
    r0 = __h18_call_002954cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cb004;
L_001cafcc:;
    r0 = (r4) + (0xb4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x1ccu);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x550u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    _cfg_wr32((r4 + 0x550u), r0);
    if (Z || (N != V)) { goto L_001cc4c8; }
    r0 = __h18_call_002bc26c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc4c8; }
L_001cb004:;
    r0 = 0x44e190u;
    r1 = 0x9u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001cc4c8;
L_001cb020:;
    r0 = _cfg_rd32((r4 + 0x40cu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cc4c8; }
    if (!Z) { goto L_001cb128; }
    r0 = 0x2390u;
    _cfg_wr8((r0 + r4), r7);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xd4u);
    r6 = r0;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x53cu));
    r1 = (r1) - (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_001cb07c; }
    r0 = __h18_call_0026b01c(r0, r1, r2, r3);
    r0 = 0x44e190u;
    r1 = 0xau;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001cb094;
L_001cb07c:;
    r1 = _cfg_rd16((r5 + 0xa2u));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x400u);
    _cfg_wr16((r0 + 0x82u), r1);
    r0 = 0x100017au;
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
L_001cb094:;
    r0 = r6;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r8 = 0x1u;
    r1 = (r0) - (0x1u);
    r3 = r8;
    r2 = 0x8u;
    r0 = r6;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x53cu));
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cb0dc; }
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cb0e4;
L_001cb0dc:;
    r0 = r6;
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
L_001cb0e4:;
    r2 = 0x0u;
    r1 = r2;
    r0 = (r4) + (0x2e4u);
    _cfg_wr8((r4 + 0x410u), r8);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0x370u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x53cu));
    r1 = 0x1au;
    r2 = (r0) + (0x400u);
    r2 = (r2) + (0x14u);
    r0 = (r4) + (0x370u);
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r1 = 0x388u;
    r0 = 0xa0u;
    _cfg_wr16((r1 + r4), r0);
L_001cb128:;
    r1 = 0x0u;
    r0 = (r4) + (0x2e4u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = 0x2390u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001cb168; }
    r0 = _cfg_rd16s((r5 + 0x7eu));
    r1 = 0x0u;
    r0 = __h18_call_002954cc(r0, r1, r2, r3);
    r1 = 0x2390u;
    r0 = 0x1u;
    _cfg_wr8((r1 + r4), r0);
L_001cb168:;
    r0 = (r4) + (0x370u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = __h18_call_0026b01c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026b0d0(r0, r1, r2, r3);
    r0 = 0x44e190u;
    r1 = 0xau;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001cc4c8;
L_001cb1a8:;
    r0 = (r4) + (0xb4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x1ccu);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001cc4c8; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xd4u);
    r8 = r0;
    r0 = __h18_call_0029e3bc(r0, r1, r2, r3);
    r6 = r0;
    r0 = (~(0x0u));
    r1 = (r4) + (0x2000u);
    r2 = (sp) + (0x4u);
    r9 = 0x1u;
    r1 = (r1) + (0x388u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r7);
    _cfg_wr32(_b + 12u, r9);
    }
    r3 = r0;
    r2 = (r4) + (0x400u);
    _cfg_wr32(sp, r0);
    r2 = (r2) + (0x2cu);
    r1 = 0x0u;
    r0 = r8;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cb234; }
    r1 = 0x0u;
    r0 = r8;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
L_001cb234:;
    r0 = r8;
    _cfg_wr8((r4 + 0x410u), r9);
    r0 = __h18_call_0029e3bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    goto L_001cbe78;
L_001cb250:;
    r0 = _cfg_rd32((r4 + 0x40cu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cc4c8; }
    if (!Z) { goto L_001cb34c; }
    r0 = _cfg_rd32((r4 + 0x544u));
    r6 = (r4) + (0x400u);
    r6 = (r6) + (0x144u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001cb2cc; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xd4u);
    r6 = r0;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r8 = 0x1u;
    r1 = (r0) - (0x1u);
    r3 = r8;
    r2 = 0x8u;
    r0 = r6;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
    r0 = 0x44e190u;
    r1 = 0xfu;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr8((r4 + 0x410u), r8);
    goto L_001cb34c;
L_001cb2cc:;
    r1 = _cfg_rd32((r4 + 0x540u));
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x400u);
    _cfg_wr16((r0 + 0x82u), r1);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xd4u);
    r8 = r0;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = (r0) - (0x1u);
    r3 = r2;
    _cfg_wr32((sp + 0x4u), r2);
    r2 = 0x8u;
    r0 = r8;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = (r4) + (0x2e4u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0x370u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x1au;
    r2 = (r0) + (0x400u);
    r2 = (r2) + (0x14u);
    r0 = (r4) + (0x370u);
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r1 = 0x388u;
    r0 = 0xa0u;
    _cfg_wr16((r1 + r4), r0);
L_001cb34c:;
    r1 = 0x0u;
    r0 = (r4) + (0x2e4u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = (r4) + (0x370u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = 0x44e190u;
    r1 = 0xfu;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x410u), r0);
    goto L_001cc4c8;
L_001cb39c:;
    r0 = (r4) + (0xb4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x1ccu);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (~(0x0u));
    r1 = (r4) + (0x2000u);
    r2 = (sp) + (0x4u);
    r8 = 0x1u;
    r1 = (r1) + (0x388u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r7);
    _cfg_wr32(_b + 12u, r8);
    }
    r3 = r0;
    r2 = (r4) + (0x400u);
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xd4u);
    r2 = (r2) + (0x2cu);
    r1 = 0x0u;
    r6 = r0;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x410u), r8); }
    r0 = _cfg_rd8((r5 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001cc4c8; }
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc464; }
    goto L_001cc4c8;
L_001cb41c:;
    r0 = (r4) + (0xb4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x258u);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001cc4c8; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x164u);
    r8 = r0;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8((r5 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001cb484; }
    r0 = __h18_call_00288700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cb484; }
    r1 = 0x0u;
    r0 = 0x4u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cb640; }
L_001cb484:;
    r0 = _cfg_rd32((r4 + 0x428u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001cb640; }
    r0 = _cfg_rd8((r5 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001cb4c4; }
    r0 = __h18_call_00288700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cb4c4; }
    r1 = 0x0u;
    r0 = 0x3u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cb700; }
L_001cb4c4:;
    r0 = _cfg_rd32((r4 + 0x424u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001cb700; }
    r0 = (~(0x0u));
    r1 = (r4) + (0x2000u);
    r2 = (sp) + (0x4u);
    r9 = 0x1u;
    r1 = (r1) + (0x388u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r7);
    _cfg_wr32(_b + 12u, r9);
    }
    r3 = r0;
    r2 = (r4) + (0x400u);
    _cfg_wr32(sp, r0);
    r2 = (r2) + (0x2cu);
    r1 = 0x0u;
    r0 = r8;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cb518; }
L_001cb510:;
    _cfg_wr8((r4 + 0x410u), r9);
    goto L_001cc4c8;
L_001cb518:;
    r1 = 0x1u;
    r0 = r8;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cb510; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cb5a4; }
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (!Z) { goto L_001cb510; }
    r0 = r8;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cb510; }
    r1 = 0x0u;
    r0 = r8;
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cb510;
L_001cb5a4:;
    r0 = r8;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cb510; }
    r1 = 0x3u;
    r0 = r8;
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cb510;
L_001cb5d0:;
    r0 = (r4) + (0xb4u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x1ccu);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001cc4c8; }
    r0 = _cfg_rd8((r5 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001cb624; }
    r0 = __h18_call_00288700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cb624; }
    r1 = 0x0u;
    r0 = 0x4u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cb640; }
L_001cb624:;
    r0 = _cfg_rd32((r4 + 0x428u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001cb640; }
    r0 = _cfg_rd8((r5 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cb648; }
    goto L_001cb674;
L_001cb640:;
    r0 = (~(0x0u));
    goto L_001cab94;
L_001cb648:;
    /* nop/hint */
    r0 = __h18_call_00288700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cb674; }
    r1 = 0x0u;
    r0 = 0x3u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cb700; }
L_001cb674:;
    r0 = _cfg_rd32((r4 + 0x424u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001cb700; }
    r1 = 0x1u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cb708; }
    r1 = 0x0u;
    r0 = 0x15u;
    r0 = __h18_call_0029e63c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x21u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e48c(r0, r1, r2, r3);
    r0 = 0x44e190u;
    r1 = 0x12u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = 0x100016du;
L_001cb6f8:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    goto L_001cc4c8;
L_001cb700:;
    r0 = 0x1u;
    goto L_001cab94;
L_001cb708:;
    r1 = 0x406u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r5 + 0x78u));
    r1 = (r4) + (0x2000u);
    r8 = 0x1u;
    _cfg_wr32((sp + 0x4u), r2);
    r2 = (sp) + (0x8u);
    r1 = (r1) + (0x388u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r8);
    }
    r1 = r0;
    r2 = _cfg_rd16s((r5 + 0x76u));
    r0 = (r4) + (0xc00u);
    r0 = (r0) + (0x1ccu);
    _cfg_wr32(sp, r2);
    r2 = (r4) + (0x400u);
    r3 = _cfg_rd16s((r5 + 0x74u));
    r2 = (r2) + (0x2cu);
    r6 = r0;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc464; }
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc464; }
    goto L_001cc4c8;
L_001cb780:;
    /* nop/hint */
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cb7e8; }
    r0 = __h18_call_0029e41c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { r0 = 0x30u; }
    if (!Z) { r0 = 0x29u; }
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x410u), r0);
    r0 = 0x44e190u;
    r1 = 0x11u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001cc4c8;
L_001cb7e8:;
    /* nop/hint */
    r0 = __h18_call_0029e3d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4bu, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = 0x44e190u;
    r6 = _cfg_rd32(r0);
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r8 = (r0) + (0x15u);
    r0 = _cfg_rd8((r0 + 0x15u));
    r1 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001cb840; }
    r0 = (r0 >> 7u); _cfg_logic_f(r0, N, Z);
    r0 = 0xdc8u;
    r1 = _cfg_rd16s((r0 + r6));
    if (Z) { goto L_001cb854; }
    r0 = (r6) + (0x400u);
    r3 = 0x2e4534u;
    r2 = 0x4u;
    r0 = (r0) + (0x1c8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_001cb840:;
    r0 = _cfg_rd8(r8);
    r1 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r1, 0x21u, N, Z, C, V);
    if (Z) { goto L_001cb874; }
    goto L_001cb898;
L_001cb854:;
    r0 = (r6) + (0x400u);
    r3 = 0x206be8u;
    r2 = 0x4u;
    r0 = (r0) + (0x1c8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cb840;
L_001cb874:;
    r0 = (r0 >> 7u); _cfg_logic_f(r0, N, Z);
    r0 = 0xdc8u;
    r1 = _cfg_rd16s((r0 + r6));
    if (Z) { goto L_001cb8ac; }
    r0 = (r6) + (0x400u);
    r3 = 0x2dc96cu;
    r2 = 0x4u;
    r0 = (r0) + (0x1c8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_001cb898:;
    r0 = _cfg_rd8(r8);
    r1 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_001cb8cc; }
    goto L_001cbc78;
L_001cb8ac:;
    r0 = (r6) + (0x400u);
    r3 = 0x1f60dcu;
    r2 = 0x4u;
    r0 = (r0) + (0x1c8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cb898;
L_001cb8cc:;
    r0 = (r0 >> 7u); _cfg_logic_f(r0, N, Z);
    r0 = 0xdc8u;
    r1 = _cfg_rd16s((r0 + r6));
    if (Z) { goto L_001cb8fc; }
    r0 = (r6) + (0x400u);
    r3 = 0x2dca04u;
    r2 = 0x4u;
    r0 = (r0) + (0x1c8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cbc78;
L_001cb8fc:;
    r0 = (r6) + (0x400u);
    r3 = 0x1f6174u;
    r2 = 0x4u;
    r0 = (r0) + (0x1c8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cbc78;
L_001cb91c:;
    r0 = (r4) + (0x140u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001cc4c8; }
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x23cu);
    r11 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = r11;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r6 = (r6) + (r0);
    r0 = r11;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + ((r6 << 2u));
    r6 = (r0) + (0x1u);
    r1 = 0x406u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0xcu));
    r2 = _cfg_rd16((r0 + 0x8u));
    r3 = _cfg_rd16((r0 + 0xau));
    r9 = 0x0u;
    r0 = _cfg_rd16(r1);
    lr = _cfg_rd16((r1 + 0x2u));
    r12 = _cfg_rd8((r5 + 0x11u));
    r1 = (r9) | (r2);
    r0 = (r0) | (r9);
    r1 = ((r1) & 0xFFFFu);
    r0 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r9 = (r1) | ((r3 << 16u));
    r10 = (r0) | ((lr << 16u));
    if (!Z) { goto L_001cb9f4; }
    r0 = __h18_call_00288700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cb9f4; }
    r0 = r11;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cb9dc; }
    r0 = 0x2232u;
    r0 = _cfg_rd16((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001cb9f4; }
L_001cb9dc:;
    r1 = 0x0u;
    r0 = 0x4u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cba10; }
L_001cb9f4:;
    r0 = _cfg_rd32((r4 + 0x428u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001cba10; }
    r0 = _cfg_rd8((r5 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cba58; }
    goto L_001cbaac;
L_001cba10:;
    r0 = 0xffu;
    _cfg_wr8((r4 + 0x481u), r0);
    r0 = r11;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = r11;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r6 = (r4) + (0x2200u);
    _cfg_wr16((r6 + 0x36u), r0);
    r0 = r11;
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    r8 = r0;
    r0 = r11;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r8);
    _cfg_wr16((r6 + 0x34u), r0);
    goto L_001cc4c8;
L_001cba58:;
    /* nop/hint */
    r0 = __h18_call_00288700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cbaac; }
    r0 = r11;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cba94; }
    r0 = 0x2232u;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001cbaac; }
L_001cba94:;
    r1 = 0x0u;
    r0 = 0x3u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cbb44; }
L_001cbaac:;
    r0 = _cfg_rd32((r4 + 0x424u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001cbb44; }
    r1 = 0x1u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cbb8c; }
    r1 = 0x0u;
    r0 = 0x16u;
    r0 = __h18_call_0029e63c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x8u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e48c(r0, r1, r2, r3);
    r0 = 0x44e190u;
    r1 = 0x14u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    goto L_001cb6f8;
L_001cbb44:;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x481u), r0);
    r0 = r11;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = r11;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r6 = (r4) + (0x2200u);
    _cfg_wr16((r6 + 0x36u), r0);
    r0 = r11;
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    r8 = r0;
    r0 = r11;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r8);
    _cfg_wr16((r6 + 0x34u), r0);
    goto L_001cc4c8;
L_001cbb8c:;
    r0 = _cfg_rd32((r4 + 0x414u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001cbbbc; }
    r0 = 0x2232u;
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001cbbbc; }
    r0 = _cfg_rd32((r4 + 0x428u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x424u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001cbc1c; }
L_001cbbbc:;
    r1 = 0x1u;
    r0 = r11;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cbc84; }
    r0 = r11;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = r11;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r6 = (r4) + (0x2200u);
    _cfg_wr16((r6 + 0x36u), r0);
    r0 = r11;
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    r8 = r0;
    r0 = r11;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r0 = (r0) + (r8);
    r1 = 0x1u;
    _cfg_wr16((r6 + 0x34u), r0);
    _cfg_wr8((r4 + 0x410u), r1);
    goto L_001cc4c8;
L_001cbc1c:;
    r0 = r11;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r0 = r11;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r6 = (r6) + ((r0 << 2u));
    r0 = _cfg_rd32((r4 + 0x414u));
    r1 = _cfg_asr32(r0, 31u);
    r0 = (r0) + ((r1 >> 30u));
    r1 = _cfg_asr32(r0, 2u);
    r0 = r11;
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    r1 = _cfg_asr32(r0, 31u);
    r1 = (r0) + ((r1 >> 30u));
    r1 = (r1) & ~(0x3u);
    r1 = (r0) - (r1);
    r0 = r11;
    r0 = __h18_call_00299558(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { r0 = 0x100016cu; }
    if (!Z) { r0 = __h18_call_002bc200(r0, r1, r2, r3); }
L_001cbc78:;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x410u), r0);
    goto L_001cc4c8;
L_001cbc84:;
    r1 = _cfg_rd16s((r5 + 0x78u));
    r0 = _cfg_rd16s((r5 + 0x76u));
    r6 = 0x1u;
    _cfg_wr32((sp + 0xcu), r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r7);
    }
    r2 = r10;
    r3 = _cfg_rd16s((r5 + 0x74u));
    r1 = r9;
    r0 = r11;
    r0 = __h18_call_0026adcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x410u), r6); }
    goto L_001cc4c8;
L_001cbcb8:;
    /* nop/hint */
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cbd54; }
    r0 = __h18_call_0029e41c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cbd4c; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cbd4c; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cbd4c; }
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { r0 = 0x2au; }
    if (Z) { goto L_001cbd4c; }
L_001cbd24:;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x410u), r0);
    r0 = 0x44e190u;
    r1 = 0x13u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001cc4c8;
L_001cbd4c:;
    r0 = 0x5fu;
    goto L_001cbd24;
L_001cbd54:;
    /* nop/hint */
    r0 = __h18_call_0029e3d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4bu, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = __h18_call_0032c4bc(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x410u), r0);
    goto L_001cc4c8;
L_001cbd78:;
    r0 = _cfg_rd8((r5 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001cc4c8; }
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x2a8u);
    r8 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8((r5 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001cbdcc; }
    r0 = __h18_call_00288700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cbdcc; }
    r1 = 0x0u;
    r0 = 0x4u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cb640; }
L_001cbdcc:;
    r0 = _cfg_rd32((r4 + 0x428u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001cb640; }
    r0 = _cfg_rd8((r5 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001cbe0c; }
    r0 = __h18_call_00288700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cbe0c; }
    r1 = 0x0u;
    r0 = 0x3u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cb700; }
L_001cbe0c:;
    r0 = _cfg_rd32((r4 + 0x424u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001cb700; }
    r1 = 0x48cu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16s((r5 + 0x78u));
    r2 = (r4) + (0x2000u);
    r3 = (sp) + (0x4u);
    r2 = (r2) + (0x388u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r7);
    }
    r2 = 0x0u;
    _cfg_wr32((sp + 0x10u), r7);
    r0 = _cfg_rd16s((r5 + 0x76u));
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd16s((r5 + 0x74u));
    r0 = r8;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cbe80; }
    r0 = r8;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
L_001cbe78:;
    r0 = 0x100016cu;
    goto L_001cb6f8;
L_001cbe80:;
    r1 = 0x0u;
    r0 = r8;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = r8;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001cc4c8; }
    r0 = r8;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r0 = r8;
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cbee0; }
    r0 = r8;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x100016cu; }
    if (!Z) { r0 = __h18_call_002bc200(r0, r1, r2, r3); }
L_001cbee0:;
    r0 = r8;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc4c8; }
L_001cbef4:;
    r0 = r8;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cbf1c; }
    r0 = r8;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
L_001cbf1c:;
    r0 = r8;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r9 = r0;
    r0 = r8;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r0 = (r0) - (0x8u);
    (void)_cfg_sub_f(r9, r0, N, Z, C, V);
    if (!Z) { goto L_001cbf50; }
    r0 = r8;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
L_001cbf50:;
    r1 = 0x0u;
    r0 = r8;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    r0 = r8;
    /* nop/hint */
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cbef4; }
    goto L_001cc4c8;
L_001cbf78:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = 0x44e190u;
    r1 = 0x17u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001cc4c8;
L_001cbfac:;
    r0 = _cfg_rd32((r4 + 0x40cu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { r6 = 0x0u; }
    if (N != V) { goto L_001cc4c8; }
    if (!Z) { goto L_001cc034; }
L_001cbfc0:;
    r0 = (r4) + ((r6 << 1u));
    r0 = (r0) + (0x2300u);
    r0 = _cfg_rd16((r0 + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cc07c; }
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cbfc0; }
L_001cbfe0:;
    r0 = (r4) + (0x2000u);
    r1 = r6;
    r0 = (r0) + (0x30cu);
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
    r0 = 0x1u;
    r2 = 0x0u;
    _cfg_wr8((r4 + 0x410u), r0);
    r1 = r2;
    r0 = (r4) + (0x2e4u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0x370u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r2 = (r6) + (0x400u);
    r2 = (r2) + (0x14u);
    r1 = 0x1au;
    r0 = (r4) + (0x370u);
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r1 = 0x388u;
    r0 = 0xa0u;
    _cfg_wr16((r1 + r4), r0);
L_001cc034:;
    r1 = 0x0u;
    r0 = (r4) + (0x2e4u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = (r4) + (0x370u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = 0x44e190u;
    r1 = 0x18u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001cc4c8;
L_001cc07c:;
    r0 = 0x2380u;
    r1 = (r4) + ((r6 << 1u));
    r0 = _cfg_rd16((r0 + r4));
    r1 = (r1) + (0x2300u);
    _cfg_wr16((r1 + 0x70u), r0);
    goto L_001cbfe0;
L_001cc094:;
    r1 = (r4) + (0x2000u);
    r0 = (~(0x0u));
    r2 = (sp) + (0x4u);
    r1 = (r1) + (0x388u);
    r8 = 0x1u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r7);
    _cfg_wr32(_b + 12u, r8);
    }
    r3 = r0;
    r2 = (r4) + (0x400u);
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x30cu);
    r2 = (r2) + (0x2cu);
    r1 = 0x0u;
    r6 = r0;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc464; }
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc464; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc124; }
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
L_001cc124:;
    /* nop/hint */
    r0 = __h18_call_0026ada8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { r0 = __h18_call_00297128(r0, r1, r2, r3); }
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029bfec(r0, r1, r2, r3);
    r0 = 0x2384u;
    _cfg_wr32((r0 + r4), r7);
    goto L_001cc4c8;
L_001cc15c:;
    r1 = (r4) + (0x2000u);
    r0 = (~(0x0u));
    r2 = (sp) + (0x4u);
    r1 = (r1) + (0x388u);
    r8 = 0x1u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r7);
    _cfg_wr32(_b + 12u, r8);
    }
    r3 = r0;
    r2 = (r4) + (0x400u);
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x30cu);
    r2 = (r2) + (0x2cu);
    r1 = 0x0u;
    r6 = r0;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc464; }
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc464; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc1e4; }
    r0 = 0x2388u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cc278; }
L_001cc1e4:;
    r0 = r6;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r8 = r0;
    r0 = r6;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (!Z) { goto L_001cc258; }
    r0 = 0x2384u;
    _cfg_wr32((r0 + r4), r7);
    r0 = _cfg_rd8((r5 + 0x13u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cc23c; }
    r0 = __h18_call_0026ada8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc4b0; }
L_001cc228:;
    /* nop/hint */
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cc4b0;
L_001cc23c:;
    r0 = 0x44e190u;
    r1 = 0x1au;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001cc4c8;
L_001cc258:;
    r0 = r6;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x2300u);
    r1 = 0x2384u;
    r0 = _cfg_rd16((r0 + 0x70u));
    _cfg_wr32((r1 + r4), r0);
    goto L_001cc23c;
L_001cc278:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = 0x2384u;
    _cfg_wr32((r0 + r4), r7);
    r0 = __h18_call_0026ada8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc4b0; }
    goto L_001cc228;
L_001cc2ac:;
    r0 = _cfg_rd32((r4 + 0x40cu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cc4c8; }
    if (!Z) { goto L_001cc368; }
    r0 = 0x2384u;
    r0 = _cfg_rd32((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x30cu);
    if (Z) { goto L_001cc3b0; }
    r8 = r0;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x2380u;
    r1 = (r4) + ((r6 << 1u));
    r0 = _cfg_rd16((r0 + r4));
    r1 = (r1) + (0x2300u);
    _cfg_wr16((r1 + 0x70u), r0);
    r0 = r8;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r9 = 0x1u;
    r1 = (r0) - (0x1u);
    r3 = r9;
    r2 = 0x8u;
    r0 = r8;
    _cfg_wr32(sp, r9);
    _cfg_wr32((sp + 0x4u), r9);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r1 = r6;
    r0 = r8;
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = (r4) + (0x2e4u);
    _cfg_wr8((r4 + 0x410u), r9);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0x370u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r2 = (r6) + (0x400u);
    r2 = (r2) + (0x14u);
    r1 = 0x1au;
    r0 = (r4) + (0x370u);
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r1 = 0x388u;
    r0 = 0xa0u;
    _cfg_wr16((r1 + r4), r0);
L_001cc368:;
    r1 = 0x0u;
    r0 = (r4) + (0x2e4u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = (r4) + (0x370u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
    r0 = 0x44e190u;
    r1 = 0x1bu;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001cc4c8;
L_001cc3b0:;
    r6 = r0;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x1u;
    r3 = r0;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    r1 = (r1) - (0x1u);
    r2 = 0x8u;
    r0 = r6;
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
    r0 = 0x44e190u;
    r1 = 0x1bu;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r0 + 0x40cu), r7);
    { u32 _a = (r0 + 0x400u); u32 _wb = (r0 + 0x400u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_001cc368;
L_001cc404:;
    r0 = (~(0x0u));
    r1 = (r4) + (0x2000u);
    r2 = (sp) + (0x4u);
    r8 = 0x1u;
    r1 = (r1) + (0x388u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r7);
    _cfg_wr32(_b + 12u, r8);
    }
    r3 = r0;
    r2 = (r4) + (0x400u);
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x30cu);
    r2 = (r2) + (0x2cu);
    r1 = 0x0u;
    r6 = r0;
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc464; }
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc46c; }
L_001cc464:;
    _cfg_wr8((r4 + 0x410u), r8);
    goto L_001cc4c8;
L_001cc46c:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc49c; }
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc4c8; }
L_001cc49c:;
    /* nop/hint */
    r0 = __h18_call_0026ada8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc228; }
L_001cc4b0:;
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029bfec(r0, r1, r2, r3);
L_001cc4c8:;
    r0 = _cfg_rd8((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x400u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_001cc8c0; }
    _cfg_wr8((r4 + 0x410u), r7);
    r7 = 0x0u;
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cc518; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001cc51c; }
    r0 = __h18_call_0029af4c(r0, r1, r2, r3);
    r0 = _cfg_rd16(r0);
    /* nop/hint */
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cc51c; }
L_001cc518:;
    r7 = 0x1u;
L_001cc51c:;
    r0 = _cfg_rd32((r4 + 0x400u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { goto L_001cc560; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V); }
    if (Z) { goto L_001cc560; }
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_001cc560; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (Z) { goto L_001cc560; }
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V); }
    if (!Z) { goto L_001cc650; }
L_001cc560:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xd4u);
    r8 = r0;
    r6 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r9 = r0;
    r0 = r6;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x400u));
    r6 = (r9) + (r0);
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001cc5b4; }
    r0 = _cfg_rd32((r4 + 0x40cu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cc5d8; }
    r0 = r8;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r5 + 0xa2u)); }
    if (Z) { goto L_001cc5e4; }
L_001cc5b4:;
    r0 = _cfg_rd32((r4 + 0x400u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { goto L_001cc5d8; }
    r0 = r8;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r4 + 0x540u)); }
    if (Z) { goto L_001cc5e4; }
L_001cc5d8:;
    r0 = (r4) + ((r6 << 1u));
    r0 = (r0) + (0x400u);
    r0 = _cfg_rd16((r0 + 0x82u));
L_001cc5e4:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cc648; }
    r1 = (0x1cc5f4u) + (0x4cu);
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x323232ffu;
    r0 = (sp) + (0x18u);
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cc650;
L_001cc648:;
    /* nop/hint */
    r0 = __h18_call_0029cbec(r0, r1, r2, r3);
L_001cc650:;
    r0 = _cfg_rd32((r4 + 0x400u));
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (!Z) { goto L_001cc6f0; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x164u);
    r5 = 0x0u;
    r6 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r8 = r0;
    r0 = r6;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = _cfg_add_f(r0, r8, N, Z, C, V);
    if (Z) { r0 = 0x554u; }
    if (Z) { r5 = _cfg_rd16((r0 + r4)); }
    if (Z) { goto L_001cc6e8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x556u; }
    if (Z) { r5 = _cfg_rd16((r0 + r4)); }
    if (Z) { goto L_001cc6e8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x558u; }
    if (Z) { r5 = _cfg_rd16((r0 + r4)); }
    if (Z) { goto L_001cc6e8; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x55au; }
    if (Z) { r5 = _cfg_rd16((r0 + r4)); }
    if (Z) { goto L_001cc6e8; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x55cu; }
    if (Z) { r5 = _cfg_rd16((r0 + r4)); }
    if (Z) { goto L_001cc6e8; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x55eu; }
    if (Z) { r5 = _cfg_rd16((r0 + r4)); }
    if (Z) { goto L_001cc6e8; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { r0 = 0x560u; }
    if (Z) { r5 = _cfg_rd16((r0 + r4)); }
L_001cc6e8:;
    r0 = r5;
    r0 = __h18_call_002923d0(r0, r1, r2, r3);
L_001cc6f0:;
    r0 = _cfg_rd32((r4 + 0x400u));
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (!Z) { goto L_001cc77c; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cc728; }
    r1 = (0x1cc70cu) - (0xccu);
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x323232ffu;
    r0 = (sp) + (0x18u);
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cc77c;
L_001cc728:;
    r0 = (r4) + (0xc00u);
    r0 = (r0) + (0x1ccu);
    r5 = r0;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x500u);
    r0 = _cfg_rd16((r0 + 0xcau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cc77c; }
    r0 = __h18_call_00221544(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1cc76cu) + (0x19cu);
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x323232ffu;
    r0 = (sp) + (0x18u);
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
L_001cc77c:;
    r0 = _cfg_rd32((r4 + 0x400u));
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (!Z) { goto L_001cc828; }
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x23cu);
    r5 = r0;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r7 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r7);
    r0 = (r6) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0xe00u);
    r1 = _cfg_rd16((r0 + 0x32u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x323232ffu; }
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001cc824; }
    r5 = _cfg_rd16((r0 + 0x30u));
    r0 = r5;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x38u));
    /* nop/hint */
    r0 = __h18_call_0026ad50(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r1 = 0x0u;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r2 = r0;
    r3 = r6;
    r1 = (0x1cc818u) + (0xf4u);
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x323232ffu;
    r0 = (sp) + (0x18u);
L_001cc824:;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
L_001cc828:;
    r0 = _cfg_rd32((r4 + 0x400u));
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V); }
    if (Z) { goto L_001cc850; }
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V); }
    if (Z) { goto L_001cc850; }
    (void)_cfg_sub_f(r0, 0x1au, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V); }
    if (!Z) { goto L_001cc8c0; }
L_001cc850:;
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x30cu);
    r5 = r0;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (Z) { r0 = 0x2380u; }
    if (Z) { r0 = _cfg_rd16((r0 + r4)); }
    if (Z) { goto L_001cc8b0; }
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x2300u);
    r0 = _cfg_rd16((r0 + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cc8d8; }
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x2300u);
    r0 = _cfg_rd16((r0 + 0x70u));
L_001cc8b0:;
    r0 = __h18_call_002890d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cc8d8; }
    r0 = __h18_call_0029cbec(r0, r1, r2, r3);
L_001cc8c0:;
    r1 = _cfg_rd32((r4 + 0x40cu));
    r0 = 0x0u;
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x40cu), r1);
    sp = (sp) + (0x5cu);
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
L_001cc8d8:;
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cc8c0;
    return r0;
}
void StatusDown_CalcTaskCallback(void* p) {
    __h18_lift_001ca648(static_cast<u32>(reinterpret_cast<uintptr_t>(p)), 0, 0, 0);
}

#if 0
void StatusDown_CalcTaskCallback(void* arg) {
    StatusDownWork* work = g_StatusDownWork;
    if (work == nullptr) {
        return;
    }

    work->field_2388 = 0;
    UiCursor_HandleInput(&work->list_cursor_main);
    work->status_mode = 0;

    work->touch_drag_state[0] = UiTouch_GetRegionTouchState(work->scroll_up_touch_handle);
    work->touch_drag_state[1] = UiTouch_GetRegionTouchState(work->scroll_down_touch_handle);
    work->touch_drag_state[2] = UiTouch_GetRegionTouchState(work->btn_touch_handle);
    work->lr_state_left = UiTouch_GetRegionTouchState(work->l_btn_touch_handle);
    work->lr_state_right = UiTouch_GetRegionTouchState(work->r_btn_touch_handle);

    work->touch_hold_state = -1;
    for (s32 i = 0; i < 36; ++i) {
        const s16 handle = work->slot_touch_handles[i];
        if (handle >= 0) {
            const s32 tstate = UiTouch_GetRegionTouchState(handle);
            if (tstate == 1 || tstate == 2) {
                work->touch_hold_state = i;
                break;
            }
        }
    }

    if (!Camp_CanShowLRPrompts()) {
        work->lr_state_left = 0;
        work->lr_state_right = 0;
    }

    const u32 state = work->state;
    switch (state) {
        case 0:
            break;
        case 1: {
            // The original callback chooses the update mode from the panel
            // sprite's state word at +0x50: mode 1 when it is zero, mode 0
            // otherwise.  See the two paths at 0x001ca7a8-0x001ca804.
            const s16 sprite_state = *reinterpret_cast<const s16*>(
                work->panel_sprites[0].raw + 0x50);
            const bool anim_done = UiAnimSprite_UpdateCalc(
                &work->panel_sprites[0], sprite_state == 0 ? 1 : 0);
            if (anim_done) {
                work->state_timer = 0;
                work->prev_state = work->state;
                work->state = work->sub_state;
                StatusDown_SetupTouchRegions();
                work->needs_refresh = 1;
            }
            break;
        }
        case 2: {
            UiAnimSprite_StepAnimation(&work->panel_sprites[0]);
            const s8 sprite_anim_state = *reinterpret_cast<const s8*>(
                work->panel_sprites[0].raw + 0x8A);
            if (sprite_anim_state == 0 || work->sub_state == 0) {
                work->state_timer = 0;
                work->prev_state = work->state;
                work->state = 0;
                break;
            }

            // A live transition moves back to state 1 and selects the
            // animation from the sprite's +0x50 state word.  The ROM checks
            // these fields at 0x001ca818-0x001ca870.
            const s16 sprite_state = *reinterpret_cast<const s16*>(
                work->panel_sprites[0].raw + 0x50);
            UiAnimSprite_SetAnim(&work->panel_sprites[0],
                                sprite_state == 3 ? 0 : 1, 0);
            work->state_timer = 0;
            work->prev_state = work->state;
            work->state = 1;

            const s32 main_menu = Status_GetMainMenuId();
            const s32 transition = static_cast<s32>(work->sub_state);
            s32 sound_id = 0x27;
            const bool special_menu = main_menu == 13 || main_menu == 6;
            const bool menu_group = main_menu == 8 || main_menu == 9 ||
                                    main_menu == 11 || main_menu == 7;

            if (transition == 3 && special_menu) {
                sound_id = 0x2F;
            } else {
                if (Status_HandleLRPrompt() == 2) {
                    sound_id = 0x28;
                } else if (work->active_sound_id < 0) {
                    sound_id = 0x1F;
                }

                if (transition == 16) {
                    sound_id = 0x20;
                } else if (transition == 17) {
                    sound_id = menu_group ? 0x5E : 0x29;
                } else if (transition == 19) {
                    sound_id = menu_group ? 0x5F : 0x2A;
                } else if (transition == 21) {
                    sound_id = menu_group ? 0x60 : 0x2B;
                }
            }

            if (!(transition == 3 && menu_group)) {
                const u8 sub_menu = Status_GetSubMenuState();
                if (sub_menu != 5 && sub_menu != 6) {
                    Sound_PlaySE(sound_id);
                }
            }
            break;
        }
        case 3: {
            if (work->touch_hold_state >= 0) {
                UiListCursor_SetSelectedRow(&work->list_cursor_main, work->touch_hold_state);
                work->needs_refresh = 1;
            }
            if (work->request_close_flag != 0) {
                StatusDown_Close();
            }
            break;
        }
        case 4: {
            if (work->touch_hold_state >= 0) {
                UiListCursor_SetSelectedRow(&work->list_cursor_main, work->touch_hold_state);
                work->needs_refresh = 1;
            }
            if (work->request_close_flag != 0) {
                StatusDown_Close();
            }
            break;
        }
        case 6: {
            if (work->touch_hold_state >= 0) {
                UiListCursor_SetSelectedRow(&work->list_cursor_main, work->touch_hold_state);
                work->needs_refresh = 1;
            }
            break;
        }
        case 11: {
            if (work->touch_hold_state >= 0) {
                UiListCursor_SetSelectedRow(&work->list_cursor_main, work->touch_hold_state);
                work->needs_refresh = 1;
            }
            break;
        }
        case 14: {
            break;
        }
        case 16: {
            if (work->touch_hold_state >= 0) {
                UiListCursor_SetSelectedRow(&work->list_cursor_main, work->touch_hold_state);
                work->needs_refresh = 1;
            }
            break;
        }
        case 17:
        case 18: {
            UiCursor_HandleInput(&work->skill_cursor);
            if (work->touch_hold_state >= 0) {
                UiListCursor_SetSelectedRow(&work->skill_cursor, work->touch_hold_state);
                work->needs_refresh = 1;
            }
            break;
        }
        case 19:
        case 20: {
            UiCursor_HandleInput(&work->item_cursor);
            if (work->touch_hold_state >= 0) {
                const s32 sel_row = work->touch_hold_state / 4;
                const s32 sel_col = work->touch_hold_state % 4;
                UiListCursor_SetSelectedRow(&work->item_cursor, sel_row);
                UiListCursor_SetSelectedCol(&work->item_cursor, sel_col);
                work->needs_refresh = 1;
            }
            break;
        }
        case 22:
        case 23:
        case 25:
        case 26: {
            UiCursor_HandleInput(&work->category_cursor);
            if (work->touch_hold_state >= 0) {
                UiListCursor_SetSelectedRow(&work->category_cursor, work->touch_hold_state);
                work->needs_refresh = 1;
            }
            break;
        }
        default:
            break;
    }

    ++work->state_timer;
}
#endif


// DECOMP_FUNC(0x001cc914, 5348)
// Verified ARM-state entry/exit and referenced local literal/table bytes.
extern "C" u32 __h18_lift_001cc914(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_DrawTaskCallback");
extern "C" u32 __h18_lift_001cc914(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x44e190u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x8cu);
    r4 = _cfg_rd32(r0);
    r0 = (r4) + (0x28u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r10 = r0;
    r0 = (r4) + (0x28u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r5 = _cfg_rd32((r4 + 0x400u));
    r8 = r0;
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { r5 = _cfg_rd32((r4 + 0x408u)); }
    if (Z) { goto L_001cc958; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { r5 = _cfg_rd32((r4 + 0x404u)); }
L_001cc958:;
    (void)_cfg_sub_f(r5, 0x1cu, N, Z, C, V);
    if (!C) { switch (r5) { case 0u: goto L_001cdd98; case 1u: goto L_001cdd98; case 2u: goto L_001cdd98; case 3u: goto L_001cc9d4; case 4u: goto L_001cc9d4; case 5u: goto L_001cc9d4; case 6u: goto L_001cc9d4; case 7u: goto L_001cc9d4; case 8u: goto L_001cc9d4; case 9u: goto L_001cc9d4; case 10u: goto L_001cc9d4; case 11u: goto L_001cc9d4; case 12u: goto L_001cc9d4; case 13u: goto L_001cc9d4; case 14u: goto L_001cc9d4; case 15u: goto L_001cc9d4; case 16u: goto L_001cc9ec; case 17u: goto L_001ccfd4; case 18u: goto L_001ccfd4; case 19u: goto L_001ccfec; case 20u: goto L_001ccfec; case 21u: goto L_001cd5d8; case 22u: goto L_001cd874; case 23u: goto L_001cd874; case 24u: goto L_001cd874; case 25u: goto L_001cd874; case 26u: goto L_001cd874; case 27u: goto L_001cd874; default: break; } }
    goto L_001cdd98;
L_001cc9d4:;
    r1 = r8;
    r0 = r10;
    r0 = __h18_call_00187014(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cdd98;
L_001cc9ec:;
    r0 = 0x44e190u;
    s[17] = 0x3f800000u;
    r7 = 0x0u;
    r0 = _cfg_rd32(r0);
    s[16] = s[17];
    _cfg_wr32((sp + 0x10u), r0);
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x164u);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r9 = r0;
    r0 = 0x0u;
    r5 = 0xb3u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r3 = r10;
    r2 = 0xcu;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r4 = 0xb5u;
    r3 = r10;
    r2 = (r5) ^ ((r5 << 3u));
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = 0x52cu;
    r3 = r10;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = r8;
    r0 = r10;
    r0 = __h18_call_0029adf0(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    s[19] = 0x0u;
    s[18] = 0x3e8f5c29u;
    r4 = 0x0u;
    r11 = (r0) + (0x500u);
L_001cca9c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (Z) { r6 = _cfg_rd16((r11 + 0x54u)); }
    if (Z) { r7 = 0x3du; }
    if (Z) { goto L_001ccb3c; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_001ccb00; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { goto L_001ccb20; }
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (Z) { r7 = 0x12du; }
    if (Z) { r6 = _cfg_rd16((r11 + 0x5au)); }
    if (Z) { goto L_001ccb3c; }
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (Z) { r7 = 0x1a5u; }
    if (Z) { r6 = _cfg_rd16((r11 + 0x5cu)); }
    if (Z) { goto L_001ccb3c; }
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (Z) { r7 = 0x21du; }
    if (Z) { r6 = _cfg_rd16((r11 + 0x5eu)); }
    if (Z) { goto L_001ccb3c; }
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (Z) { r7 = 0x295u; }
    if (Z) { r6 = _cfg_rd16((r11 + 0x60u)); }
    goto L_001ccb3c;
L_001ccb00:;
    r6 = _cfg_rd16((r11 + 0x56u));
    r7 = 0xb5u;
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x2u; }
    if (Z) { goto L_001cca9c; }
    goto L_001ccb3c;
L_001ccb20:;
    r7 = 0x30du;
    r6 = _cfg_rd16((r11 + 0x58u));
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x3u; }
    if (Z) { goto L_001cca9c; }
L_001ccb3c:;
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x66u);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0xb3u;
    r2 = 0xdu;
    r0 = (r0) + (r8);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x1au;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r9, N, Z, C, V);
    r1 = 0x464u;
    r0 = 0x1au;
    if (Z) { _cfg_wr32((sp + 0xcu), r6); }
    if (Z) { _cfg_wr32((sp + 0x8u), r7); }
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r8);
    r0 = (r0) + (r3);
    r1 = (r0) + (r10);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r7)));
    r3 = 0xb5u;
    r0 = __h18_call_002be548(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_001ccc48; }
    r1 = 0x465u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    /* nop/hint */
    if (Z) { goto L_001ccc48; }
    r1 = _cfg_rd32(sp);
    r12 = _cfg_rd32(sp);
    r0 = _cfg_rd16s((r5 + 0xau));
    r3 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd16s((r1 + 0xau));
    r12 = _cfg_rd16s((r12 + 0x8u));
    s[4] = s[17];
    r0 = (r0) + (r1);
    r1 = (r3) + (r12);
    r0 = (r0) + (r8);
    r1 = (r1) + (r10);
    s[0] = r0;
    s[2] = r1;
    s[3] = s[19];
    r1 = 0xffu;
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[18];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_001ccc48:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    if (N != V) { goto L_001cca9c; }
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd32((r0 + 0x400u));
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (!Z) { goto L_001cdd98; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001ccfc4; }
L_001ccc78:;
    r1 = (r9) + (0x400u);
    r1 = (r1) + (0x77u);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = (r0) + (0xb4u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r5 = 0xbfu;
    r2 = 0x46du;
    r0 = (r0) + (r8);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x1au;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x46eu;
    r1 = 0x1au;
    r0 = (r0) + (r8);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = (r5) + (0x3b0u);
    r1 = 0x1au;
    r0 = (r0) + (r8);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[17];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r5 = 0xc4u;
    r2 = 0x470u;
    r0 = (r0) + (r8);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x1au;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r6 = 0x471u;
    r1 = 0x1au;
    r0 = (r0) + (r8);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r2 = r6;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = (r5) + (0x3b0u);
    r1 = 0x1au;
    r0 = (r0) + (r8);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = r6;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r7 = 0x44ea00u;
    r0 = 0x3u;
    goto L_001ccdf0;
L_001ccdf0:;
    r1 = _cfg_rd32(r7);
    r5 = (r1) + (0x1000u);
    r5 = (r5) + (0x30cu);
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_001cce2c; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_001cce2c:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r6 + 0xcu));
    r1 = _cfg_rd16s((r4 + 0xau));
    r3 = _cfg_rd16s((r6 + 0xau));
    r5 = _cfg_rd16s((r6 + 0x8u));
    r12 = _cfg_rd16s((r4 + 0x8u));
    r6 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r0 = (r1) + (r3);
    r3 = (r12) + (r5);
    r1 = (r0) + (r8);
    r0 = (r3) + (r10);
    r3 = r6;
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = (r0) + (0x258u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0xau));
    r0 = (r0) + (r8);
    r5 = (r0) + (r1);
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = (r0) + (0x258u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x8u));
    r2 = (r0) + (r10);
    r0 = 0xc9u;
    r3 = (r2) + (r1);
    _cfg_wr32((sp + 0x4u), r0);
    r2 = 0x473u;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
    r5 = (r0) + (0x1000u);
    r5 = (r5) + (0x30cu);
    r0 = _cfg_rd32(r5);
    r0 = (r5) + ((r0 << 2u));
    r2 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r0 + 0x8u), r1);
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001ccef8; }
    r2 = _cfg_rd32((r5 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_001ccef8:;
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001ccf74; }
    r1 = 0x476u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = 0x0u;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    /* nop/hint */
    if (Z) { goto L_001ccf74; }
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = _cfg_rd16s((r4 + 0x8u));
    r3 = _cfg_rd16s((r5 + 0xau));
    r12 = _cfg_rd16s((r5 + 0x8u));
    s[4] = s[16];
    r0 = (r0) + (r3);
    r1 = (r1) + (r12);
    r0 = (r0) + (r8);
    r1 = (r1) + (r10);
    s[1] = r0;
    s[0] = r1;
    s[3] = s[19];
    r1 = (~(0x0u));
    r0 = 0x3u;
    s[2] = 0x3e4ccccdu;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_001ccf74:;
    r1 = 0x475u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    r3 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r3);
    r3 = 0xc9u;
    r0 = (r0) + (r2);
    r2 = (r1) + (r8);
    r1 = (r0) + (r10);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_002be548(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cdd98;
L_001ccfc4:;
    (void)_cfg_sub_f(r9, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r9, 0x2u, N, Z, C, V); }
    if (!Z) { goto L_001ccc78; }
    goto L_001cdd98;
L_001ccfd4:;
    r1 = r8;
    r0 = r10;
    r0 = __h18_call_0032be34(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cdd98;
L_001ccfec:;
    r0 = 0x44e190u;
    s[16] = 0x3f800000u;
    r11 = _cfg_rd32(r0);
    r0 = (r11) + (0x2000u);
    r0 = (r0) + (0x23cu);
    r5 = r0;
    _cfg_wr32((sp + 0x30u), r0);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r4 = (r4) + (r0);
    r0 = r5;
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0xb3u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r10;
    r2 = 0x10u;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r1 = r8;
    r0 = r10;
    r0 = __h18_call_0029adf0(r0, r1, r2, r3);
    r0 = (r11) + (0x2200u);
    _cfg_wr32((sp + 0x34u), r0);
    r0 = _cfg_rd16s((r0 + 0x32u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { s[0] = 0x3f000000u; }
    if (Z || (N != V)) { r0 = __h18_call_002bf710(r0, r1, r2, r3); }
    r0 = (r11) + (0x400u);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = (r5) + ((r4 << 2u));
    r7 = 0x0u;
    _cfg_wr32((sp + 0x14u), r0);
L_001cd080:;
    r5 = 0x0u;
L_001cd084:;
    r0 = _cfg_rd32((sp + 0x30u));
    r4 = (r5) + ((r7 << 2u));
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x34u));
    r1 = (r1) + (r7);
    r6 = (r5) + ((r1 << 2u));
    r0 = _cfg_rd16s((r0 + 0x30u));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (N == V) { goto L_001cd374; }
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0xaeu);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r11 + 0x400u));
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x14u)); }
    if (Z) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (!Z) { goto L_001cd10c; }
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4a3u;
    r1 = (r0) + (r8);
    r0 = 0xb5u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x1au;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cd1d4;
L_001cd10c:;
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r9 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r9 = (r9) + (0x1000u);
    r9 = (r9) + (0x2acu);
    r1 = _cfg_rd32(r9);
    r2 = (r9) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r9 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001cd15c; }
    r1 = _cfg_rd32((r9 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r9 + 0x18u), r0);
L_001cd15c:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0xb5u;
    r2 = 0x4a2u;
    r0 = (r0) + (r8);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x1au;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
    r9 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r9 = (r9) + (0x1000u);
    r9 = (r9) + (0x2acu);
    r1 = _cfg_rd32(r9);
    r2 = (r9) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r9 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001cd1d4; }
    r1 = _cfg_rd32((r9 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r9 + 0x18u), r0);
L_001cd1d4:;
    r0 = (r11) + ((r6 << 2u));
    r6 = (r0) + (0xe00u);
    r0 = _cfg_rd16((r6 + 0x32u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cd2d4; }
    r1 = 0x4a4u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r12 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r2);
    r2 = (r1) + (r8);
    r3 = (r3) + (r12);
    r1 = (r3) + (r10);
    r0 = _cfg_rd16s((r6 + 0x30u));
    r3 = 0xbau;
    r0 = __h18_call_002b6a98(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r9 = 0xbau;
    r2 = (r9) + (0x3ecu);
    r0 = (r0) + (r8);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x1au;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x4adu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16((r6 + 0x32u));
    r3 = (0x1cd268u) + (0x68u);
    r2 = 0x6u;
    _cfg_wr32((sp + 0xcu), r1);
    _cfg_wr32((sp + 0x8u), r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r9);
    }
    r3 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r3);
    r3 = 0x1u;
    r0 = (r0) + (r2);
    r2 = (r1) + (r8);
    r1 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cd368;
L_001cd2d4:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r6 = 0xbau;
    r2 = 0x4a4u;
    r0 = (r0) + (r8);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x1au;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = (r6) + (0x3ecu);
    r1 = 0x1au;
    r0 = (r0) + (r8);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x4adu;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = (0x1cd334u) + (0x3d4u);
    r1 = 0x6u;
    _cfg_wr32((sp + 0x8u), r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r3);
    r3 = 0x1u;
    r0 = (r0) + (r2);
    r2 = (r1) + (r8);
    r1 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
L_001cd368:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001cd084; }
L_001cd374:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x9u, N, Z, C, V);
    if (N != V) { goto L_001cd080; }
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((r11 + 0x400u));
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (!Z) { goto L_001cd4b0; }
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = _cfg_rd16s((r0 + 0x32u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001cd4b0; }
    r0 = _cfg_rd32((sp + 0x30u));
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x30u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 2u));
    r1 = (r0) + (0x400u);
    r1 = (r1) + (0xaeu);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r11) + (0x140u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r6 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r4 = _cfg_rd32(r6);
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001cd434; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_001cd434:;
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = 0xc9u;
    r2 = 0x4a7u;
    r0 = (r0) + (r8);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x1au;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = _cfg_rd32(r6);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001cd4a8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_001cd4a8:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001cd4b0:;
    r0 = _cfg_rd32((sp + 0x10u));
    r2 = 0xc4u;
    r5 = (sp) + (0x20u);
    r4 = 0x0u;
    r1 = _cfg_rd16s((r0 + 0x78u));
    r0 = _cfg_rd16s((r0 + 0x76u));
    r3 = 0x403u;
    r7 = (sp) + (0x10u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r4);
    }
    r1 = (r3) & ~(_cfg_asr32(r2, 2u));
    r12 = (r3) & ~(_cfg_asr32(r2, 1u));
    r0 = _cfg_rd32((sp + 0x10u));
    r2 = 0x400u;
    r4 = (r1) | (_cfg_asr32(r1, 8u));
    r5 = (r1) + (0x3u);
    r0 = _cfg_rd16s((r0 + 0x74u));
    _cfg_wr32((sp + 0x18u), r3);
    r6 = (r1) + (0x2u);
    _cfg_wr32((sp + 0xcu), r2);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x8u), r4);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = 0x1au;
    r0 = _cfg_rd32((sp + 0x30u));
    r2 = r8;
    r1 = r10;
    r0 = __h18_call_00290c38(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x34u));
    r0 = _cfg_rd16s((r0 + 0x32u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001cdd98; }
    r0 = 0xddu;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r10;
    r2 = 0x1bu;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r1 = (r6) + (0x140u);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r1 = (0x1cd56cu) + (0x1a8u);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd16s((r4 + 0x8u));
    s[4] = s[16];
    s[3] = 0x0u;
    r2 = _cfg_rd16s(r2);
    s[2] = 0x3e040000u;
    r0 = (r2) - (r0);
    r2 = _cfg_rd16s((r4 + 0xau));
    r0 = (r0) + ((r0 >> 31u));
    r1 = (r1) + (_cfg_asr32(r0, 1u));
    r0 = (r10) + (r1);
    r1 = (r2) + (r8);
    s[0] = r0;
    s[1] = r1;
    r2 = (sp) + (0x8u);
    r1 = (~(0x0u));
    r0 = 0x2u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cdd98;
L_001cd5d8:;
    r0 = 0x44e190u;
    r4 = 0xb3u;
    s[16] = 0x3f800000u;
    r3 = r10;
    r5 = _cfg_rd32(r0);
    r2 = 0xfu;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r3 = r10;
    r2 = 0xeu;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r1 = r8;
    r0 = r10;
    r0 = __h18_call_0029adf0(r0, r1, r2, r3);
    r7 = (r5) + (0x400u);
    r0 = _cfg_rd16((r7 + 0x7eu));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (Z) { goto L_001cd6c8; }
    r0 = _cfg_rd8((r4 + 0x5u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001cd670; }
    r0 = 0xbfu;
    r2 = (r0) + (0x3c4u);
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r10;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001cd670:;
    r0 = _cfg_rd8((r4 + 0x5u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { goto L_001cd69c; }
    r0 = 0xbfu;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = 0x484u;
    r3 = r10;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001cd69c:;
    r0 = _cfg_rd8((r4 + 0x5u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_001cd6c8; }
    r0 = 0xbfu;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = 0x485u;
    r3 = r10;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_001cd6c8:;
    r4 = 0x0u;
    r0 = __h18_call_0029af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001cd700; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_001cd764; }
    r0 = __h18_call_0029af4c(r0, r1, r2, r3);
    r0 = _cfg_rd16(r0);
    /* nop/hint */
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cd764; }
L_001cd700:;
    r4 = 0x1u;
    goto L_001cd764;
L_001cd764:;
    r0 = _cfg_rd16s((r7 + 0x7eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001cd778; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cd7a4; }
L_001cd778:;
    r0 = 0xbfu;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = 0x545u;
    r3 = r10;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cdd98;
L_001cd7a4:;
    r11 = (r5) + (0x2000u);
    r9 = 0x6u;
    r11 = (r11) + (0x2a8u);
    r6 = (r5) + (0x2000u);
L_001cd7b4:;
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x8du);
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = r11;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r0 = (r0) + (r4);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r9);
    r2 = _cfg_rd16s((r5 + 0xau));
    r1 = _cfg_rd16s((r5 + 0x8u));
    s[0] = s[16];
    r0 = _cfg_rd32((r6 + 0x2a0u));
    r2 = (r2) + (r8);
    r1 = (r1) + (r10);
    r3 = 0xb5u;
    r0 = __h18_call_002b792c(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cd7b4; }
    r1 = _cfg_rd16s((r7 + 0x78u));
    r0 = _cfg_rd16s((r7 + 0x76u));
    r5 = (sp) + (0x20u);
    r12 = 0x0u;
    r4 = 0xc4u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r4);
    _cfg_wr32(_b + 12u, r12);
    }
    r9 = (sp) + (0x10u);
    r2 = 0x489u;
    r0 = _cfg_rd16s((r7 + 0x74u));
    r1 = (r2) - (0x1u);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x18u), r2);
    r3 = (r2) - (0x2u);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r12 = (r1) - (0x2u);
    r6 = (r1) | (_cfg_asr32(r1, 8u));
    r5 = (r1) + (0x3u);
    r4 = (r1) | (_cfg_asr32(r1, 9u));
    r3 = 0x1au;
    r2 = r8;
    r1 = r10;
    r0 = r11;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = __h18_call_00290c38(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cdd98;
L_001cd874:;
    r1 = 0x44e190u;
    r0 = 0xb3u;
    r3 = r10;
    r2 = 0x4u;
    r6 = _cfg_rd32(r1);
    _cfg_wr32((sp + 0x4u), r0);
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r11 = 0xb5u;
    r3 = r10;
    r2 = 0x17u;
    r1 = 0x1au;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r3 = r10;
    r2 = 0x18u;
    r1 = 0x1au;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = (r6) + (0x2000u);
    r0 = (r0) + (0x30cu);
    r4 = 0x0u;
    _cfg_wr32((sp + 0x10u), r0);
L_001cd8e0:;
    /* nop/hint */
    r0 = __h18_call_0026ace0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_001cd91c; }
    r2 = (r4) + (0x500u);
    r3 = r10;
    r2 = (r2) + (0x4bu);
    r1 = 0x1au;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cda08;
L_001cd91c:;
    (void)_cfg_sub_f(r5, 0x19u, N, Z, C, V);
    if (Z) { goto L_001cd940; }
    (void)_cfg_sub_f(r5, 0x17u, N, Z, C, V);
    r9 = 0x0u;
    r7 = 0xffu;
    if (Z) { goto L_001cd95c; }
    (void)_cfg_sub_f(r5, 0x1au, N, Z, C, V);
    if (Z) { goto L_001cd998; }
    goto L_001cd9d0;
L_001cd940:;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { r9 = 0x0u; }
    if (!Z) { r7 = 0xffu; }
    if (Z) { goto L_001cda08; }
    goto L_001cd9d0;
L_001cd95c:;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cd9d0; }
    r0 = _cfg_rd32((r6 + 0x40cu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z || (N != V)) { r1 = (~(0x27u)); }
    if (Z || (N != V)) { r9 = (r0) * (r1); }
    if (Z || (N != V)) { goto L_001cd9d0; }
    r0 = (r6) + (0x2e4u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r7 = 0x8400ffu;
    r9 = r0;
    goto L_001cd9d0;
L_001cd998:;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001cd9d0; }
    r0 = _cfg_rd32((r6 + 0x40cu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z || (N != V)) { r1 = (~(0x27u)); }
    if (Z || (N != V)) { r9 = (r0) * (r1); }
    if (Z || (N != V)) { goto L_001cd9cc; }
    r0 = (r6) + (0x2e4u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r9 = r0;
L_001cd9cc:;
    r7 = 0x8400ffu;
L_001cd9d0:;
    r0 = (r6) + ((r4 << 1u));
    r0 = (r0) + (0x2300u);
    r2 = 0x0u;
    r0 = _cfg_rd16((r0 + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cd9f0; }
    r0 = __h18_call_002890d0(r0, r1, r2, r3);
    r2 = r0;
L_001cd9f0:;
    r3 = (r4) + (0x400u);
    r0 = (r10) + (r9);
    r3 = (r3) + (0x14u);
    r1 = r8;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_00204d6c(r0, r1, r2, r3);
L_001cda08:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_001cd8e0; }
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x1bu, N, Z, C, V); }
    if (Z) { goto L_001cdacc; }
    (void)_cfg_sub_f(r5, 0x16u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x17u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r5, 0x1au, N, Z, C, V); }
    if (Z) { goto L_001cda50; }
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { goto L_001cdc1c; }
L_001cda50:;
    r0 = 0x2380u;
    r0 = _cfg_rd16((r0 + r6));
    r0 = __h18_call_002890d0(r0, r1, r2, r3);
    r7 = 0xb3u;
    r4 = r0;
    r3 = r10;
    r2 = (r7) + (0x430u);
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = 0x4e4u;
    r3 = r10;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r10;
    r2 = ((r7 << 3u)) - (r7);
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x17u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x1au, N, Z, C, V); }
    r0 = 0x0u;
    if (!Z) { goto L_001cdb98; }
    goto L_001cdb8c;
L_001cdacc:;
    r4 = 0xb3u;
    r3 = r10;
    r2 = (r4) + (0x430u);
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = 0x4e4u;
    r3 = r10;
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r10;
    r2 = ((r4 << 3u)) - (r4);
    r1 = 0x1au;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x4e6u;
    r0 = 0x1au;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r1 = (0x1cdb3cu) + (0x280u);
    r0 = (sp) + (0x18u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = _cfg_rd16s((r4 + 0x8u));
    r2 = (sp) + (0x18u);
    r0 = (r0) + (r8);
    r1 = (r1) + (r10);
    s[1] = r0;
    s[0] = r1;
    r1 = 0x323232ffu;
    s[4] = 0x3f800000u;
    s[3] = 0x0u;
    r0 = 0x2u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = 0x3e960000u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x1bu, N, Z, C, V); }
    if (Z) { goto L_001cdbc0; }
    goto L_001cdc1c;
L_001cdb8c:;
    r0 = _cfg_rd32((r6 + 0x40cu));
    r1 = (~(0x27u));
    r0 = (r0) * (r1);
L_001cdb98:;
    r1 = 0xffu;
    _cfg_wr32(sp, r1);
    r3 = 0x54au;
    r0 = (r0) + (r10);
    r2 = r4;
    r1 = r8;
    r0 = __h18_call_00204d6c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cdc1c;
L_001cdbc0:;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x0u;
    r0 = (r6) + ((r4 << 1u));
    r0 = (r0) + (0x2300u);
    r0 = _cfg_rd16((r0 + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cdbec; }
    r0 = __h18_call_002890d0(r0, r1, r2, r3);
    r1 = r0;
L_001cdbec:;
    r0 = 0x0u;
    r3 = (sp) + (0x4u);
    r2 = 0x1u;
    _cfg_wr32(sp, r0);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = ((r1) & 0xFFFFu);
    r3 = (r4) + (0x400u);
    _cfg_wr32((sp + 0xcu), r0);
    r3 = (r3) + (0x2cu);
    r1 = r8;
    r0 = r10;
    r0 = __h18_call_0029a520(r0, r1, r2, r3);
L_001cdc1c:;
    (void)_cfg_sub_f(r5, 0x19u, N, Z, C, V);
    if (Z) { goto L_001cdc34; }
    (void)_cfg_sub_f(r5, 0x17u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x1au, N, Z, C, V); }
    if (Z) { goto L_001cdcf4; }
    goto L_001cdd98;
L_001cdc34:;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_001cdc98; }
    r0 = 0x2380u;
    r0 = _cfg_rd16((r0 + r6));
    r0 = __h18_call_002890d0(r0, r1, r2, r3);
    r1 = 0x0u;
    r3 = (sp) + (0x4u);
    r2 = 0x1u;
    _cfg_wr32(sp, r1);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = r0;
    _cfg_wr32((sp + 0xcu), r1);
    r3 = 0x435u;
    r1 = r8;
    r0 = r10;
    r0 = __h18_call_0029a520(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cdd98;
L_001cdc98:;
    r0 = (r6) + ((r4 << 1u));
    r0 = (r0) + (0x2300u);
    r1 = 0x0u;
    r0 = _cfg_rd16((r0 + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001cdcb8; }
    r0 = __h18_call_002890d0(r0, r1, r2, r3);
    r1 = r0;
L_001cdcb8:;
    r0 = 0x0u;
    r3 = (sp) + (0x4u);
    r2 = 0x1u;
    _cfg_wr32(sp, r0);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = ((r1) & 0xFFFFu);
    r3 = (r4) + (0x400u);
    _cfg_wr32((sp + 0xcu), r0);
    r3 = (r3) + (0x2cu);
    r1 = r8;
    r0 = r10;
    r0 = __h18_call_0029a520(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001cdd98;
L_001cdcf4:;
    r5 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r4 = _cfg_rd32(r5);
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001cdd44; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_001cdd44:;
    r0 = (r6) + (0x370u);
    r0 = __h18_call_0029a504(r0, r1, r2, r3);
    r4 = _cfg_rd32(r5);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001cdd98; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_001cdd98:;
    sp = (sp) + (0x8cu);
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
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}
void StatusDown_DrawTaskCallback(void* p) {
    __h18_lift_001cc914(static_cast<u32>(reinterpret_cast<uintptr_t>(p)), 0, 0, 0);
}
#if 0
// Partial semantic draft retained for reconstruction; not compiled.
[[maybe_unused]] static void StatusDown_DrawTaskCallback_Draft(void* arg) {
    StatusDownWork* work = g_StatusDownWork;
    if (work == nullptr || work->visibility_flag == 0) {
        return;
    }

    const s32 base_x = UiAnimSprite_GetPosX(&work->panel_sprites[0]);
    const s32 base_y = UiAnimSprite_GetPosY(&work->panel_sprites[0]);

    s32 state = work->state;
    if (state == 1) {
        state = work->sub_state;
    } else if (state == 2) {
        state = work->prev_state;
    }

    if (state < 3 || state >= 28) {
        return;
    }

    if (state >= 3 && state <= 15) {
        StatusDown_DrawPartyAndSubViews(base_x, base_y);
    } else if (state == 16) {
        UiSprite_DrawPanel(2, 0x1A, 0x0C, base_x, base_y, 0xB3);
        UiSprite_DrawNode(2, 0x1A, 0x51E, base_x, base_y, 0xB5);
        UiSprite_DrawNode(2, 0x1A, 0x52C, base_x, base_y, 0xB5);
        StatusDown_DrawLRPrompts(base_x, base_y);

        for (s32 i = 0; i < 7; ++i) {
            const u16 demon_id = work->party_ids[i];
            const u32 node_id = static_cast<u32>(0x466 + i);
            if (demon_id != 0) {
                StatusDown_DrawPartySlotRow(base_x, base_y, demon_id, node_id, 1.0f, 0, 0, 0);
            }
        }
    } else if (state == 17 || state == 18) {
        StatusDown_DrawSkillList(base_x, base_y);
    } else if (state == 19 || state == 20) {
        UiListCursor* cursor = &work->item_cursor;
        const s32 scroll_row = UiListCursor_GetScrollOffset(cursor);

        UiSprite_DrawPanel(2, 0x1A, 0x10, base_x, base_y, 0xB3);
        UiSprite_DrawPanel(2, 0x1A, 0x12, base_x, base_y, 0xB5);
        StatusDown_DrawLRPrompts(base_x, base_y);

        for (s32 row = 0; row < 9; ++row) {
            for (s32 col = 0; col < 4; ++col) {
                const s32 idx = col + ((scroll_row + row) << 2);
                if (idx >= work->item_count) {
                    break;
                }
                const StatusDownListEntry& entry = work->item_entries[idx];
                if (entry.id == 0 || entry.value == 0) {
                    continue;
                }
                const u32 node_id = static_cast<u32>(0x4AE + col + (row << 2));
                const UiLayoutNode* node = LayoutNode(0x1A, node_id);
                if (node != nullptr) {
                    UiSkill_DrawItemIconAndCount(entry.id, base_x + node->x, base_y + node->y, 0xB5, entry.value);
                }
            }
        }

        if (UiListCursor_GetRowCount(cursor) <= 0) {
            UiSprite_DrawPanel(2, 0x1A, 0x1B, base_x, base_y, 0xDD);
        }

        UiScrollBar_Draw(cursor, base_x, base_y, 0x1A,
                         0x405, 0x406, 0x403, 0x400,
                         0x403, 0x403, 0x403, work->btn_touch_handle,
                         work->scroll_up_touch_handle, work->scroll_down_touch_handle,
                         0xC4, 0);
    } else if (state == 21) {
        UiSprite_DrawPanel(2, 0x1A, 0x14, base_x, base_y, 0xB3);
        UiSprite_DrawPanel(2, 0x1A, 0x16, base_x, base_y, 0xB5);
        StatusDown_DrawLRPrompts(base_x, base_y);
    } else if (state >= 22 && state <= 27) {
        UiListCursor* cursor = &work->category_cursor;
        const s32 scroll_row = UiListCursor_GetScrollOffset(cursor);

        UiSprite_DrawPanel(2, 0x1A, 0x18, base_x, base_y, 0xB3);
        UiSprite_DrawPanel(2, 0x1A, 0x1A, base_x, base_y, 0xB5);
        StatusDown_DrawLRPrompts(base_x, base_y);

        const s32 visible_limit = Category_GetVisibleRowLimit();
        for (s32 row = 0; row < visible_limit; ++row) {
            const s32 idx = scroll_row + row;
            if (idx >= 8) {
                break;
            }
            const u16 cat_id = work->category_ids[idx];
            if (cat_id == 0) {
                continue;
            }
            const u32 node_id = static_cast<u32>(0x414 + row);
            const UiLayoutNode* node = LayoutNode(0x1A, node_id);
            if (node != nullptr) {
                UiSprite_DrawNode(2, 0x1A, node_id, base_x + node->x, base_y + node->y, 0xC4);
            }
        }

        UiScrollBar_Draw(cursor, base_x, base_y, 0x1A,
                         0x405, 0x406, 0x403, 0x400,
                         0x403, 0x403, 0x403, work->btn_touch_handle,
                         work->scroll_up_touch_handle, work->scroll_down_touch_handle,
                         0xC4, 0);
    }
}
#endif

} // namespace smt4::ui
