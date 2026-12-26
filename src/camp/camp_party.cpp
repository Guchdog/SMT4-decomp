#include "camp/camp_party.h"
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


extern "C" u32 __h18_call_0018844c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0018844c"); // 0x0018844c
extern "C" u32 __h18_call_0018a2e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0018a2e0"); // 0x0018a2e0
extern "C" u32 __h18_call_0018b878(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0018b878"); // 0x0018b878
extern "C" u32 __h18_call_001921f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001921f8"); // 0x001921f8
extern "C" u32 __h18_call_0019296c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0019296c"); // 0x0019296c
extern "C" u32 __h18_call_00195044(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00195044"); // 0x00195044
extern "C" u32 __h18_call_001a0d7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001a0d7c"); // 0x001a0d7c
extern "C" u32 __h18_call_001a157c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001a157c"); // 0x001a157c
extern "C" u32 __h18_call_001aba28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001aba28"); // 0x001aba28
extern "C" u32 __h18_call_001df5d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001df5d4"); // 0x001df5d4
extern "C" u32 __h18_call_001eb36c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001eb36c"); // 0x001eb36c
extern "C" u32 __h18_call_001eb760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001eb760"); // 0x001eb760
extern "C" u32 __h18_call_001ebcfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001ebcfc"); // 0x001ebcfc
extern "C" u32 __h18_call_001f2f40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001f2f40"); // 0x001f2f40
extern "C" u32 __h18_call_001f2f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Unite_Setup"); // 0x001f2f58
extern "C" u32 __h18_call_001ffaf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CampCec_func_001ffaf4"); // 0x001ffaf4
extern "C" u32 __h18_call_001fff20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fff20"); // 0x001fff20
extern "C" u32 __h18_call_002013d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002013d4"); // 0x002013d4
extern "C" u32 __h18_call_002116a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002116a4"); // 0x002116a4
extern "C" u32 __h18_call_00213af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00213af8"); // 0x00213af8
extern "C" u32 __h18_call_00215918(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00215918"); // 0x00215918
extern "C" u32 __h18_call_00215bc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00215bc0"); // 0x00215bc0
extern "C" u32 __h18_call_00216880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00216880"); // 0x00216880
extern "C" u32 __h18_call_0021e054(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0021e054"); // 0x0021e054
extern "C" u32 __h18_call_00222a38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00222a38"); // 0x00222a38
extern "C" u32 __h18_call_00222a64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00222a64"); // 0x00222a64
extern "C" u32 __h18_call_00223be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00223be8"); // 0x00223be8
extern "C" u32 __h18_call_00223cac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00223cac"); // 0x00223cac
extern "C" u32 __h18_call_00223cdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00223cdc"); // 0x00223cdc
extern "C" u32 __h18_call_0024195c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024195c"); // 0x0024195c
extern "C" u32 __h18_call_00241ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241ac0"); // 0x00241ac0
extern "C" u32 __h18_call_00241ae0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241ae0"); // 0x00241ae0
extern "C" u32 __h18_call_00241b28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241b28"); // 0x00241b28
extern "C" u32 __h18_call_00241b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241b44"); // 0x00241b44
extern "C" u32 __h18_call_00241b74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241b74"); // 0x00241b74
extern "C" u32 __h18_call_00241b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241b94"); // 0x00241b94
extern "C" u32 __h18_call_00241c70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241c70"); // 0x00241c70
extern "C" u32 __h18_call_00248728(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00248728"); // 0x00248728
extern "C" u32 __h18_call_0024ddb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024ddb0"); // 0x0024ddb0
extern "C" u32 __h18_call_00252574(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00252574"); // 0x00252574
extern "C" u32 __h18_call_00254228(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00254228"); // 0x00254228
extern "C" u32 __h18_call_00254298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00254298"); // 0x00254298
extern "C" u32 __h18_call_00257bf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00257bf0"); // 0x00257bf0
extern "C" u32 __h18_call_00257c84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00257c84"); // 0x00257c84
extern "C" u32 __h18_call_0025a2bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025a2bc"); // 0x0025a2bc
extern "C" u32 __h18_call_00262edc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00262edc"); // 0x00262edc
extern "C" u32 __h18_call_00262f6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00262f6c"); // 0x00262f6c
extern "C" u32 __h18_call_00263140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00263140"); // 0x00263140
extern "C" u32 __h18_call_00269f34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00269f34"); // 0x00269f34
extern "C" u32 __h18_call_0026a004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a004"); // 0x0026a004
extern "C" u32 __h18_call_0026a62c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a62c"); // 0x0026a62c
extern "C" u32 __h18_call_0026ace0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026ace0"); // 0x0026ace0
extern "C" u32 __h18_call_0026ada8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026ada8"); // 0x0026ada8
extern "C" u32 __h18_call_0026bc28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026bc28"); // 0x0026bc28
extern "C" u32 __h18_call_0026dd50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026dd50"); // 0x0026dd50
extern "C" u32 __h18_call_00273ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273ec4"); // 0x00273ec4
extern "C" u32 __h18_call_00273fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273fa4"); // 0x00273fa4
extern "C" u32 __h18_call_002741cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002741cc"); // 0x002741cc
extern "C" u32 __h18_call_00275e58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275e58"); // 0x00275e58
extern "C" u32 __h18_call_0027db78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027db78"); // 0x0027db78
extern "C" u32 __h18_call_0027dbb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbb8"); // 0x0027dbb8
extern "C" u32 __h18_call_00282df8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282df8"); // 0x00282df8
extern "C" u32 __h18_call_00282f24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282f24"); // 0x00282f24
extern "C" u32 __h18_call_002831f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002831f0"); // 0x002831f0
extern "C" u32 __h18_call_002890d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002890d0"); // 0x002890d0
extern "C" u32 __h18_call_00289984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289984"); // 0x00289984
extern "C" u32 __h18_call_0028a494(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028a494"); // 0x0028a494
extern "C" u32 __h18_call_0028a580(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a580"); // 0x0028a580
extern "C" u32 __h18_call_0028a5d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a5d0"); // 0x0028a5d0
extern "C" u32 __h18_call_0028ab8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_Calc"); // 0x0028ab8c
extern "C" u32 __h18_call_0028d498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d498"); // 0x0028d498
extern "C" u32 __h18_call_0028ec78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028ec78"); // 0x0028ec78
extern "C" u32 __h18_call_0028f914(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028f914"); // 0x0028f914
extern "C" u32 __h18_call_002911ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002911ec"); // 0x002911ec
extern "C" u32 __h18_call_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a5c"); // 0x00291a5c
extern "C" u32 __h18_call_00291be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291be8"); // 0x00291be8
extern "C" u32 __h18_call_00292ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00292ae8"); // 0x00292ae8
extern "C" u32 __h18_call_00296bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296bd8"); // 0x00296bd8
extern "C" u32 __h18_call_002976ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002976ac"); // 0x002976ac
extern "C" u32 __h18_call_00298a74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298a74"); // 0x00298a74
extern "C" u32 __h18_call_00298ae4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298ae4"); // 0x00298ae4
extern "C" u32 __h18_call_00298bdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298bdc"); // 0x00298bdc
extern "C" u32 __h18_call_00298d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298d74"); // 0x00298d74
extern "C" u32 __h18_call_00298fa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00298fa8"); // 0x00298fa8
extern "C" u32 __h18_call_0029933c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029933c"); // 0x0029933c
extern "C" u32 __h18_call_002993d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002993d4"); // 0x002993d4
extern "C" u32 __h18_call_00299410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00299410"); // 0x00299410
extern "C" u32 __h18_call_002994b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002994b4"); // 0x002994b4
extern "C" u32 __h18_call_00299b9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00299b9c"); // 0x00299b9c
extern "C" u32 __h18_call_00299e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00299e60"); // 0x00299e60
extern "C" u32 __h18_call_0029b0e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetSubState"); // 0x0029b0e0
extern "C" u32 __h18_call_0029c650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c650"); // 0x0029c650
extern "C" u32 __h18_call_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c660"); // 0x0029c660
extern "C" u32 __h18_call_0029c74c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c74c"); // 0x0029c74c
extern "C" u32 __h18_call_0029c768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c768"); // 0x0029c768
extern "C" u32 __h18_call_0029c784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c784"); // 0x0029c784
extern "C" u32 __h18_call_0029ccf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029ccf8"); // 0x0029ccf8
extern "C" u32 __h18_call_0029d924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d924"); // 0x0029d924
extern "C" u32 __h18_call_0029db94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029db94"); // 0x0029db94
extern "C" u32 __h18_call_0029dcd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029dcd4"); // 0x0029dcd4
extern "C" u32 __h18_call_0029e19c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e19c"); // 0x0029e19c
extern "C" u32 __h18_call_0029e260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e260"); // 0x0029e260
extern "C" u32 __h18_call_0029e2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2b0"); // 0x0029e2b0
extern "C" u32 __h18_call_0029e2cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2cc"); // 0x0029e2cc
extern "C" u32 __h18_call_0029e2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2f4"); // 0x0029e2f4
extern "C" u32 __h18_call_0029e3d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e3d0"); // 0x0029e3d0
extern "C" u32 __h18_call_0029e41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e41c"); // 0x0029e41c
extern "C" u32 __h18_call_0029e468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e468"); // 0x0029e468
extern "C" u32 __h18_call_0029e48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e48c"); // 0x0029e48c
extern "C" u32 __h18_call_0029e5c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029e5c8"); // 0x0029e5c8
extern "C" u32 __h18_call_0029e63c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("SortMenu_Init"); // 0x0029e63c
extern "C" u32 __h18_call_0029e8e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8e8"); // 0x0029e8e8
extern "C" u32 __h18_call_0029ea14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ea14"); // 0x0029ea14
extern "C" u32 __h18_call_0029ea28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ea28"); // 0x0029ea28
extern "C" u32 __h18_call_0029eb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029eb14"); // 0x0029eb14
extern "C" u32 __h18_call_0029eb30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029eb30"); // 0x0029eb30
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_0029ebf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029ebf8"); // 0x0029ebf8
extern "C" u32 __h18_call_0029f0cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0cc"); // 0x0029f0cc
extern "C" u32 __h18_call_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0f4"); // 0x0029f0f4
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_0029f278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f278"); // 0x0029f278
extern "C" u32 __h18_call_0029f878(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f878"); // 0x0029f878
extern "C" u32 __h18_call_0029fae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fae8"); // 0x0029fae8
extern "C" u32 __h18_call_002a05fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a05fc"); // 0x002a05fc
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a0ea8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0ea8"); // 0x002a0ea8
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a497c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a497c"); // 0x002a497c
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002aea60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aea60"); // 0x002aea60
extern "C" u32 __h18_call_002b88c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b88c4"); // 0x002b88c4
extern "C" u32 __h18_call_002b8a80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b8a80"); // 0x002b8a80
extern "C" u32 __h18_call_002b8adc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b8adc"); // 0x002b8adc
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b8ccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ccc"); // 0x002b8ccc
extern "C" u32 __h18_call_002b8ce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ce4"); // 0x002b8ce4
extern "C" u32 __h18_call_002b9094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9094"); // 0x002b9094
extern "C" u32 __h18_call_002b9220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9220"); // 0x002b9220
extern "C" u32 __h18_call_002bc200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc200"); // 0x002bc200
extern "C" u32 __h18_call_002bc210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bc210"); // 0x002bc210
extern "C" u32 __h18_call_002bc26c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bc26c"); // 0x002bc26c
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c1830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1830"); // 0x002c1830
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c5a9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5a9c"); // 0x002c5a9c
extern "C" u32 __h18_call_002c85d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c85d4"); // 0x002c85d4
extern "C" u32 __h18_call_002cf68c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002cf68c"); // 0x002cf68c
extern "C" u32 __h18_call_002cf6a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002cf6a4"); // 0x002cf6a4
extern "C" u32 __h18_call_002cf6bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002cf6bc"); // 0x002cf6bc
extern "C" u32 __h18_call_002d7804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d7804"); // 0x002d7804
extern "C" u32 __h18_call_002d963c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d963c"); // 0x002d963c
extern "C" u32 __h18_call_002efee8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002efee8"); // 0x002efee8
extern "C" u32 __h18_call_002eff00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002eff00"); // 0x002eff00
extern "C" u32 __h18_call_002f60e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002f60e0"); // 0x002f60e0
extern "C" u32 __h18_call_002f64f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002f64f8"); // 0x002f64f8
extern "C" u32 __h18_call_002fe318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002fe318"); // 0x002fe318
extern "C" u32 __h18_call_0030a9a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0030a9a4"); // 0x0030a9a4
extern "C" u32 __h18_call_0030aa1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0030aa1c"); // 0x0030aa1c
extern "C" u32 __h18_call_0030ab70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0030ab70"); // 0x0030ab70
extern "C" u32 __h18_call_00311280(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00311280"); // 0x00311280
extern "C" u32 __h18_call_0033138c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033138c"); // 0x0033138c
extern "C" u32 __h18_call_00332100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_WhisperSkillTransfer"); // 0x00332100
extern "C" u32 __h18_call_003ac688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003ac688"); // 0x003ac688
extern "C" u32 __h18_call_003acc2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003acc2c"); // 0x003acc2c
extern "C" u32 __h18_call_003acd28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003acd28"); // 0x003acd28
extern "C" u32 __h18_call_003ad0d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003ad0d4"); // 0x003ad0d4
extern "C" u32 __h18_call_003ad13c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ad13c"); // 0x003ad13c
extern "C" u32 __h18_call_003ad5b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ad5b0"); // 0x003ad5b0


namespace smt4::camp {

//
void Camp_SubModeProcess_Decompiled(void* task_ctx) {
    (void)task_ctx;
    CampWork* work = g_CampWork;
    if (work == nullptr || work->state == 0) {
        return;
    }

    // Demonica Camp Sub-Mode & Demon Stock Processor:
    // 1. Manages party member formation (Flynn + 3 active demon allies in battle):
    //    - Summoning demon from stock into battle party slot
    //    - Returning demon from battle party back to stock
    //    - Swapping positions between party slots
    // 2. Demon Whisper System:
    //    - When a demon learns all inherent skills, triggers Demon Whisper event
    //    - Prompts Flynn to learn new skills or upgrade existing skill tiers (+1..+8)
    // 3. Sub-mode transition coordinator:
    //    - Handles transitions into Status Down inspection, Skill mutation checks,
    //      and item application modals.
}
// DECOMP_FUNC(0x0032cb08, 12620)


//
extern "C" u32 __h18_lift_0032cb08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_SubModeProcess");
extern "C" u32 __h18_lift_0032cb08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[1712];
    _cfg_zero_sp(sp_buf, 1712u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 1712));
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
    sp = (sp) - (0x630u);
    r0 = 0x43da90u;
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (!Z) { goto L_0032cb4c; }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x35u, N, Z, C, V); }
    if (Z) { goto L_0032cc34; }
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x0u; }
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
L_0032cb4c:;
    r0 = (r4) + (0x760u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x3ecu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b9094(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr8((r4 + 0x30u), r0);
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V); }
    if (Z) { goto L_0032cc6c; }
    (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x1bu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x1cu, N, Z, C, V); }
    if (Z) { goto L_0032cc6c; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r5 = r0;
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032cc6c; }
    r0 = r5;
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032cc6c; }
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = (r4) + (0x34u);
    /* nop/hint */
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_0032cc1c; }
L_0032cbe4:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N != V) { goto L_0032cc10; }
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x0u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
L_0032cc10:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (N != V) { goto L_0032cbe4; }
L_0032cc1c:;
    /* nop/hint */
    r0 = __h18_call_0028f914(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0032cc6c; }
    goto L_0032cc48;
L_0032cc34:;
    r0 = 0x1u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032cb4c;
L_0032cc48:;
    /* nop/hint */
    r0 = __h18_call_001f2f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0032cc6c; }
    r0 = (r4) + (0x800u);
    r1 = 0x0u;
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
L_0032cc6c:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x37u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0032cd58; case 1u: goto L_0032cda8; case 2u: goto L_0032cdb8; case 3u: goto L_0032d10c; case 4u: goto L_0032d630; case 5u: goto L_0032d854; case 6u: goto L_0032d25c; case 7u: goto L_0032d270; case 8u: goto L_0032d2f4; case 9u: goto L_0032d4e8; case 10u: goto L_0032db30; case 11u: goto L_0032db38; case 12u: goto L_0032dbec; case 13u: goto L_0032dbf8; case 14u: goto L_0032dc0c; case 15u: goto L_0032dc20; case 16u: goto L_0032dcc8; case 17u: goto L_0032e014; case 18u: goto L_0032e1dc; case 19u: goto L_0032e140; case 20u: goto L_0032e284; case 21u: goto L_0032e428; case 22u: goto L_0032e4d0; case 23u: goto L_0032e578; case 24u: goto L_0032e61c; case 25u: goto L_0032e61c; case 26u: goto L_0032e87c; case 27u: goto L_0032e8a8; case 28u: goto L_0032e900; case 29u: goto L_0032e974; case 30u: goto L_0032ead8; case 31u: goto L_0032ebac; case 32u: goto L_0032ecb0; case 33u: goto L_0032eeec; case 34u: goto L_0032f08c; case 35u: goto L_0032f1e0; case 36u: goto L_0032f234; case 37u: goto L_0032fc30; case 38u: goto L_0032fc30; case 39u: goto L_0032fc30; case 40u: goto L_0032f540; case 41u: goto L_0032f554; case 42u: goto L_0032f63c; case 43u: goto L_0032f3d8; case 44u: goto L_0032f444; case 45u: goto L_0032f4b0; case 46u: goto L_0032f67c; case 47u: goto L_0032f734; case 48u: goto L_0032fad4; case 49u: goto L_0032f7d4; case 50u: goto L_0032f7d4; case 51u: goto L_0032f7d4; case 52u: goto L_0032f87c; case 53u: goto L_0032fa78; case 54u: goto L_0032fb68; default: break; } }
    goto L_0032fc30;
L_0032cd58:;
    /* nop/hint */
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    r1 = 0x2488u;
    _cfg_wr32((r1 + r4), r0);
    r0 = __h18_call_00241c70(r0, r1, r2, r3);
    r1 = 0x6u;
    _cfg_wr32((r4 + 0x20u), r1);
    r0 = 0x1u;
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029933c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002993d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032cda8:;
    r1 = 0x2u;
    r0 = 0x0u;
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_0032fc30;
L_0032cdb8:;
    r0 = 0x0u;
    r0 = __h18_call_002b8ce4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = _cfg_rd32((r4 + 0x20u));
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8s((r4 + 0x98u));
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0xabu));
    r5 = r0;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0xadu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_0032ce34; }
    r0 = r5;
    r0 = __h18_call_00241b94(r0, r1, r2, r3);
    r1 = 0x323232ffu;
    /* nop/hint */
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x2du, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0032ce34; }
    r0 = 0xa11923ffu;
    r3 = 0x15u;
    r2 = 0x12u;
    r1 = 0x1u;
    r0 = __h18_call_00254228(r0, r1, r2, r3);
L_0032ce34:;
    r0 = r5;
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0xfu), N, Z);
    if (Z) { goto L_0032cfb4; }
    r0 = 0x43da90u;
    r7 = _cfg_rd32(r0);
    r10 = (r7) + (0xe00u);
    r0 = _cfg_rd8((r7 + 0xe3bu));
    r10 = (r10) + (0x3bu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { r11 = (~(0x0u)); }
    if (!Z) { goto L_0032cfc4; }
L_0032ce6c:;
    r0 = (r5) + ((r5 << 1u));
    r1 = (r7) + ((r5 << 1u));
    r0 = (r7) + ((r0 << 1u));
    r9 = (r1) + (0xe00u);
    r8 = (r0) + (0xe00u);
    _cfg_wr16((r9 + 0x22u), r11);
    _cfg_wr16((r8 + 0x28u), r11);
    _cfg_wr16((r8 + 0x2au), r11);
    r2 = 0x0u;
    r1 = r5;
    r0 = (sp) + (0x18u);
    _cfg_wr16((r8 + 0x2cu), r11);
    r0 = __h18_call_00257c84(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032cfa4; }
    r1 = (r5) + (0x87u);
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r1 = (r5) + (0x87u);
    r0 = 0x24u;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    _cfg_wr16((r9 + 0x22u), r0);
    r1 = 0x7fu;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r12 = _cfg_rd16((r6 + 0xau));
    lr = _cfg_rd16((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = _cfg_rd16((r0 + 0xau));
    r9 = _cfg_rd16((r6 + 0x8u));
    r3 = _cfg_rd16s((r1 + 0x2u));
    r2 = _cfg_rd16s(r1);
    r1 = (r12) + (r0);
    r0 = (r9) + (lr);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    _cfg_wr16((r8 + 0x28u), r0);
    r1 = 0x80u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r12 = _cfg_rd16((r6 + 0xau));
    lr = _cfg_rd16((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = _cfg_rd16((r0 + 0xau));
    r9 = _cfg_rd16((r6 + 0x8u));
    r3 = _cfg_rd16s((r1 + 0x2u));
    r2 = _cfg_rd16s(r1);
    r1 = (r12) + (r0);
    r0 = (r9) + (lr);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    _cfg_wr16((r8 + 0x2au), r0);
    r1 = 0x81u;
    r0 = 0x24u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = r0;
    r12 = _cfg_rd16((r6 + 0xau));
    r9 = _cfg_rd16((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = _cfg_rd16((r0 + 0xau));
    r6 = _cfg_rd16((r6 + 0x8u));
    r0 = (r0) + (r12);
    r3 = _cfg_rd16s((r1 + 0x2u));
    r2 = _cfg_rd16s(r1);
    r12 = (r6) + (r9);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r12)));
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    _cfg_wr16((r8 + 0x2cu), r0);
    r0 = _cfg_rd8((r7 + 0xe3bu));
    r0 = (r0) + (0x4u);
    _cfg_wr8(r10, r0);
L_0032cfa4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0032ce6c; }
    goto L_0032cfc4;
L_0032cfb4:;
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
L_0032cfc4:;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_0032d044; }
    r0 = (0x8u) - (r6);
    r1 = (0x7u) - (r6);
    r0 = (r0) + ((r0 >> 31u));
    r1 = (r1) + ((r1 >> 31u));
    r3 = 0x4u;
    r2 = 0x14u;
    r7 = (r4) + (0xe00u);
    r8 = (r3) + (_cfg_asr32(r0, 1u));
    r7 = (r7) + (0x3au);
    r9 = (r2) + (_cfg_asr32(r1, 1u));
L_0032d000:;
    _cfg_logic_f((r6) & (0x1u), N, Z);
    if (Z) { r0 = r8; }
    if (!Z) { r0 = r9; }
    r1 = (r0) + (r5);
    r0 = 0x1du;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8((r4 + 0xe3au));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0xd00u);
    _cfg_wr16((r0 + 0xf0u), r1);
    r0 = _cfg_rd8(r7);
    r0 = (r0) + (0x1u);
    _cfg_wr8(r7, r0);
    if (N != V) { goto L_0032d000; }
L_0032d044:;
    r0 = _cfg_rd8((r4 + 0xabu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032d07c; }
    r0 = _cfg_rd8((r4 + 0x99u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0032fc30; }
    r0 = _cfg_rd8((r4 + 0xadu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { r0 = 0x50u; }
    if (Z) { r0 = 0x4fu; }
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032d07c:;
    r1 = 0xe0u;
    r0 = 0x1du;
    r0 = __h18_call_002b88c4(r0, r1, r2, r3);
    r2 = 0xe00u;
    _cfg_wr16((r2 + r4), r0);
    r0 = _cfg_rd8((r4 + 0xe3au));
    r0 = (r0) + (0x1u);
    _cfg_wr8((r4 + 0xe3au), r0);
    r0 = _cfg_rd8((r4 + 0x99u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0032d0c8; }
    r0 = __h18_call_00263140(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x4u; }
    if (Z) { r0 = 0x3u; }
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00257bf0(r0, r1, r2, r3);
L_0032d0c8:;
    r0 = _cfg_rd8((r4 + 0x98u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0032fc30; }
    r0 = _cfg_rd8s((r4 + 0x99u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0032fc30; }
    r0 = __h18_call_00263140(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { r0 = 0x2u; }
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00257bf0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032d10c:;
    r5 = 0x0u;
L_0032d110:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x1u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032d110; }
    r0 = _cfg_rd8((r4 + 0x98u));
    _cfg_wr8((r4 + 0x99u), r0);
    r0 = _cfg_rd8((r4 + 0x9au));
    _cfg_wr8((r4 + 0x98u), r0);
    r0 = __h18_call_00298d74(r0, r1, r2, r3);
    r0 = 0x25bdu;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032d190; }
    r0 = 0x43da90u;
    r1 = 0x0u;
    r2 = 0x1bu;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x25bdu;
    _cfg_wr8((r0 + r4), r1);
    goto L_0032d1bc;
L_0032d190:;
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x43da90u;
    r1 = 0x2u;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
L_0032d1bc:;
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    if (Z) { goto L_0032fc30; }
    r0 = _cfg_rd8s((r4 + 0x98u));
    r6 = (r4) + (0x9bu);
    r1 = _cfg_rd8s((r0 + r6));
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0xfu), N, Z);
    if (!Z) { goto L_0032d228; }
    r0 = _cfg_rd8s((r4 + 0x99u));
    r1 = _cfg_rd8s((r0 + r6));
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0xfu), N, Z);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_0028a5d0(r0, r1, r2, r3); }
L_0032d228:;
    r0 = _cfg_rd8((r5 + 0x3u));
    r0 = (r0 >> 4u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0032fc30; }
    r0 = _cfg_rd8s((r4 + 0x99u));
    r1 = _cfg_rd8s((r0 + r6));
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0xf0u), N, Z);
    if (!Z) { goto L_0032f708; }
    goto L_0032fc30;
L_0032d25c:;
    /* nop/hint */
    r0 = __h18_call_00332100(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032d270:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r6 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032d284:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032d284; }
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = 0x43da90u;
    r1 = 0x0u;
    r2 = 0x8u;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_0032fc30;
L_0032d2f4:;
    /* nop/hint */
    r0 = __h18_call_0029b0e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032d38c; }
    r1 = _cfg_rd8((r4 + 0xacu));
    r0 = (r0) + (r1);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0xacu), r0);
    if (N != V) { r0 = 0x2u; }
    if (N != V) { goto L_0032d330; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_0032d334; }
L_0032d330:;
    _cfg_wr8((r4 + 0xacu), r0);
L_0032d334:;
    r5 = (sp) + (0x18u);
    r2 = _cfg_rd8s((r4 + 0xacu));
    r1 = _cfg_rd8s((r4 + 0xadu));
    r0 = r5;
    r0 = __h18_call_00257c84(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032d38c; }
    r0 = _cfg_rd8((r4 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032d3a4; }
    r0 = 0x0u;
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = r5;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
L_0032d378:;
    r0 = 0x1u;
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r4 + 0xacu));
    r1 = 0x1u;
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
L_0032d38c:;
    /* nop/hint */
    r0 = __h18_call_0029e2cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032d3dc; }
    goto L_0032fc30;
L_0032d3a4:;
    r0 = 0x1u;
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = _cfg_rd16s((sp + 0x5eu));
    r1 = 0x0u;
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_0029c784(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c74c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032d378;
L_0032d3dc:;
    /* nop/hint */
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0032d44c; }
    r0 = (r4) + (0x800u);
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r0) + (0x248u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032d41c:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x2u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032d41c; }
    goto L_0032d4b8;
L_0032d44c:;
    /* nop/hint */
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0032d4b8; }
    r0 = (r4) + (0x800u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0x248u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032d48c:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x1u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032d48c; }
L_0032d4b8:;
    r0 = 0x50u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r1 = 0x0u;
    r2 = 0x9u;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_0032fc30;
L_0032d4e8:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r6 = r0;
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032d5e4; }
    r0 = (r4) + (0x800u);
    r1 = 0x0u;
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032d524:;
    r1 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032d524; }
L_0032d54c:;
    r0 = r6;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x78u);
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = 0x43da90u;
    r1 = 0x0u;
    r2 = 0x6u;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd8s((r4 + 0xadu));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_0032fc30; }
    r5 = (sp) + (0x18u);
    r2 = _cfg_rd8s((r4 + 0xacu));
    r0 = r5;
    r0 = __h18_call_00257c84(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r2 = _cfg_rd16((sp + 0x5eu));
    r3 = r5;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_0029dcd4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032d5e4:;
    r0 = (r4) + (0x800u);
    r1 = 0x1u;
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032d604:;
    r1 = 0x1u;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032d604; }
    goto L_0032d54c;
L_0032d630:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r6 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032d644:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032d644; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x2d4u);
    r5 = r0;
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032d784; }
    r0 = r5;
    r0 = _cfg_rd16s((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032d79c; }
    r0 = r5;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
L_0032d6a0:;
    /* nop/hint */
    r0 = __h18_call_00213af8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = r6;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = r5;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r4 + 0x98u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x20u));
    r5 = r0;
    (void)_cfg_sub_f(r1, 0xeu, N, Z, C, V);
    if (Z) { goto L_0032d7b4; }
    (void)_cfg_sub_f(r1, 0x1au, N, Z, C, V);
    if (Z) { goto L_0032d7d4; }
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (Z) { r0 = 0x9u; }
    if (Z) { goto L_0032d7cc; }
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    if (Z) { goto L_0032d7c8; }
    (void)_cfg_sub_f(r1, 0xdu, N, Z, C, V);
    if (Z) { r0 = 0x8u; }
    if (Z) { goto L_0032d7cc; }
    (void)_cfg_sub_f(r1, 0x2bu, N, Z, C, V);
    if (Z) { r0 = 0x5u; }
    if (Z) { goto L_0032d7cc; }
    (void)_cfg_sub_f(r1, 0x2cu, N, Z, C, V);
    if (Z) { r0 = 0x98u; }
    if (Z) { goto L_0032d7cc; }
    (void)_cfg_sub_f(r1, 0x2du, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00241c70(r0, r1, r2, r3); }
L_0032d74c:;
    r0 = r5;
    r0 = __h18_call_00299b9c(r0, r1, r2, r3);
    r1 = 0x43da90u;
    r0 = _cfg_rd32((r4 + 0x20u));
    r2 = 0x0u;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, 0x30u, N, Z, C, V);
    r6 = (r1) + (0x18u);
    r3 = _cfg_rd32((r1 + 0x18u));
    _cfg_wr32((r1 + 0x24u), r3);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r1 + 0x14u), r2);
    if (!Z) { goto L_0032fc30; }
    goto L_0032f0d4;
L_0032d784:;
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032d6a0;
L_0032d79c:;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032d6a0;
L_0032d7b4:;
    r0 = (r4) + (0x1dcu);
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x32u; }
    if (!Z && (N == V)) { goto L_0032d7cc; }
L_0032d7c8:;
    r0 = 0x7u;
L_0032d7cc:;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    goto L_0032d74c;
L_0032d7d4:;
    (void)_cfg_sub_f(r5, 0x11u, N, Z, C, V);
    if (Z) { goto L_0032d824; }
    (void)_cfg_sub_f(r5, 0x12u, N, Z, C, V);
    if (Z) { r0 = 0xfu; }
    if (Z) { goto L_0032d7cc; }
    (void)_cfg_sub_f(r5, 0x13u, N, Z, C, V);
    if (Z) { r0 = 0x10u; }
    if (Z) { goto L_0032d7cc; }
    (void)_cfg_sub_f(r5, 0x14u, N, Z, C, V);
    if (Z) { goto L_0032d83c; }
    (void)_cfg_sub_f(r5, 0x15u, N, Z, C, V);
    if (Z) { r0 = 0x12u; }
    if (Z) { goto L_0032d7cc; }
    (void)_cfg_sub_f(r5, 0x16u, N, Z, C, V);
    if (Z) { r0 = 0x13u; }
    if (Z) { goto L_0032d7cc; }
    (void)_cfg_sub_f(r5, 0x17u, N, Z, C, V);
    if (Z) { r0 = 0x14u; }
    if (Z) { goto L_0032d7cc; }
    goto L_0032d74c;
L_0032d824:;
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x15u; }
    if (!Z) { r0 = 0xeu; }
    goto L_0032d7cc;
L_0032d83c:;
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x16u; }
    if (!Z) { r0 = 0x11u; }
    goto L_0032d7cc;
L_0032d854:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x2d4u);
    r5 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x2bu, N, Z, C, V);
    if (Z) { r0 = __h18_call_001a0d7c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x2cu, N, Z, C, V);
    if (Z) { r0 = __h18_call_001aba28(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (Z) { goto L_0032da4c; }
    if (N == V) { goto L_0032d8b8; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_0032d8cc; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { goto L_0032fc30; }
    goto L_0032d9e0;
L_0032d8b8:;
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (Z) { goto L_0032dab8; }
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    if (!Z) { goto L_0032fc30; }
    goto L_0032db04;
L_0032d8cc:;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r4 + 0x98u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0xfu), N, Z);
    if (!Z) { goto L_0032d91c; }
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
L_0032d91c:;
    r0 = _cfg_rd8((r5 + 0x3u));
    _cfg_logic_f((r0) & (0xf0u), N, Z);
    if (!Z) { goto L_0032d954; }
    r0 = __h18_call_00248728(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0032d954; }
    r0 = __h18_call_002993d4(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029933c(r0, r1, r2, r3);
L_0032d954:;
    r0 = (r4) + (0x400u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0x248u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032d96c:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x1u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032d96c; }
    r0 = (r4) + (0x800u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x2du, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00241c70(r0, r1, r2, r3); }
L_0032d9b8:;
    r0 = 0x43da90u;
    r1 = 0x1u;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
    goto L_0032fc30;
L_0032d9e0:;
    r1 = _cfg_rd32((r4 + 0x2cu));
    r2 = (~(0x0u));
    r0 = 0x9u;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ea14(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r2 = _cfg_rd32((r4 + 0x20u));
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x30u, N, Z, C, V);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    if (!Z) { goto L_0032fc30; }
    goto L_0032f0d4;
L_0032da4c:;
    r0 = (r4) + (0x1dcu);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x1dcu);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r4) + ((r0 << 3u));
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x23cu);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x6u;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r2 = _cfg_rd32((r4 + 0x20u));
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x30u, N, Z, C, V);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    if (!Z) { goto L_0032fc30; }
    goto L_0032f0d4;
L_0032dab8:;
    r1 = _cfg_rd32((r4 + 0x2cu));
    r2 = (~(0x0u));
    r0 = 0x7u;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r1 = _cfg_rd32((r4 + 0x20u));
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x30u, N, Z, C, V);
    r5 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
    if (!Z) { goto L_0032fc30; }
    goto L_0032f0d4;
L_0032db04:;
    r1 = 0x43da90u;
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, 0x30u, N, Z, C, V);
    r1 = _cfg_rd32(r1);
    r5 = (r1) + (0x18u);
    r3 = _cfg_rd32((r1 + 0x18u));
    _cfg_wr32((r1 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r1 + 0x14u), r2);
    if (!Z) { goto L_0032fc30; }
    goto L_0032f0d4;
L_0032db30:;
    r0 = 0xbu;
    goto L_0032dbf0;
L_0032db38:;
    r6 = 0x43da90u;
    r5 = _cfg_rd32(r6);
    r0 = __h18_call_0028a580(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = _cfg_rd32((r5 + 0x2cu));
    r0 = __h18_call_0028ec78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xbu; }
    if (Z) { r0 = __h18_call_0026a62c(r0, r1, r2, r3); }
    r0 = (r5) + (0xb0u);
    /* nop/hint */
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (!Z && (N == V)) { goto L_0032dbb4; }
    r0 = (r5) + (0x400u);
    r1 = 0x3u;
    r0 = (r0) + (0x2d4u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x6u;
    _cfg_wr32((r5 + 0x20u), r0);
    r0 = _cfg_rd32(r6);
    r1 = 0x5u;
    r2 = 0x0u;
    r7 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_0032f704;
L_0032dbb4:;
    r0 = (r5) + (0x400u);
    r1 = 0x1u;
    r0 = (r0) + (0x2d4u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0xau;
    _cfg_wr32((r5 + 0x20u), r0);
    r0 = _cfg_rd32(r6);
    r1 = 0x4u;
    r2 = 0x0u;
    r7 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_0032f704;
L_0032dbec:;
    r0 = 0xcu;
L_0032dbf0:;
    r0 = __h18_call_0033138c(r0, r1, r2, r3);
    goto L_0032fc30;
L_0032dbf8:;
    r0 = 0xdu;
    r0 = __h18_call_0033138c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032dc0c:;
    /* nop/hint */
    r0 = __h18_call_0018a2e0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032dc20:;
    r6 = 0x43da90u;
    r5 = _cfg_rd32(r6);
    r0 = __h18_call_0028a580(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = (r5) + (0x1dcu);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r5) + (0x1dcu);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r7);
    r0 = (r5) + ((r0 << 3u));
    r1 = _cfg_rd32((r0 + 0xe3cu));
    r0 = _cfg_rd32((r0 + 0xe40u));
    r0 = __h18_call_00298a74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { r0 = __h18_call_00262f6c(r0, r1, r2, r3); }
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = (r5) + (0x400u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0x2d4u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0xeu;
    _cfg_wr32((r5 + 0x20u), r0);
    r0 = _cfg_rd32(r6);
    r1 = 0x4u;
    r2 = 0x0u;
    r7 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
    r0 = 0x1u;
    r0 = __h18_call_00298fa8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032dcc8:;
    r7 = 0x43da90u;
    r5 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r5 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032dcf0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0032dd28; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0032fc30; }
    goto L_0032dfa4;
L_0032dcf0:;
    /* nop/hint */
    r0 = __h18_call_003acd28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = _cfg_rd32((r5 + 0x1cu));
    r1 = 0x1u;
    r0 = (r0) + (0x1u);
    _cfg_wr32((r5 + 0x1cu), r0);
    r0 = (r5) + (0x240u);
    r0 = __h18_call_00299e60(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032dd28:;
    r0 = (r5) + (0x240u);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r5) + (0x240u);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r8 = 0x0u;
    r6 = (r6) + (r0);
    r1 = 0x56du;
    r0 = 0x1du;
    _cfg_wr8((sp + 0x24u), r8);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = (r5) + (0xe00u);
    r3 = 0x1u;
    r1 = _cfg_rd16s((r2 + 0x6u));
    r9 = (sp) + (0x4u);
    r12 = (sp) + (0x24u);
    _cfg_wr32((sp + 0x10u), r3);
    _cfg_wr32((sp + 0xcu), r8);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r1 = _cfg_rd16s((r2 + 0x4u));
    _cfg_wr32(sp, r1);
    r3 = _cfg_rd16s((r2 + 0x2u));
    r2 = (r5) + (0xc00u);
    r1 = r0;
    r2 = (r2) + (0x20cu);
    r0 = (r5) + (0x240u);
    r0 = __h18_call_0029f878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0032ddb8; }
    r1 = 0x1u;
    r0 = (r5) + (0x240u);
    r0 = __h18_call_0029f278(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032de08; }
L_0032ddb8:;
    r0 = (r5) + ((r6 << 1u));
    r0 = (r0) + (0x1d00u);
    r0 = _cfg_rd16s((r0 + 0xb4u));
    r0 = __h18_call_003ad13c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_003acc2c(r0, r1, r2, r3);
    r0 = (r5) + (0x34u);
    /* nop/hint */
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r5 + 0x98u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00299b9c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032de08:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    r1 = _cfg_rd8s((sp + 0x24u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0032dec8; }
    r0 = (r5) + ((r6 << 1u));
    r0 = (r0) + (0x1d00u);
    r0 = _cfg_rd16((r0 + 0xb4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_002890d0(r0, r1, r2, r3);
    r6 = r0;
    r1 = (~(0x0u));
    r0 = __h18_call_00298ae4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032debc; }
    r0 = r6;
    r0 = __h18_call_0028d498(r0, r1, r2, r3);
    r9 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r9, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0032debc; }
    r1 = 0x1u;
    r0 = (r5) + (0x240u);
    r0 = __h18_call_00299410(r0, r1, r2, r3);
    r0 = (r5) + (0x400u);
    r2 = 0x0u;
    r1 = 0x3u;
    r0 = (r0) + (0x2d4u);
    _cfg_wr32((r5 + 0x2cu), r6);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x11u;
    _cfg_wr32((r5 + 0x20u), r0);
    r0 = _cfg_rd32(r7);
    r1 = 0x5u;
    r3 = (r0) + (0x18u);
    r2 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r2);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32((r0 + 0x14u), r8);
    goto L_0032df9c;
L_0032debc:;
    r0 = 0x100016eu;
L_0032dec0:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    goto L_0032fc30;
L_0032dec8:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x1u;
    if (Z) { goto L_0032df08; }
    r0 = (r5) + (0x240u);
    r0 = __h18_call_00299410(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_003ac688(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x1cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r5 + 0x1cu), r0);
    r0 = 0x100016eu;
    goto L_0032dec0;
L_0032df08:;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r1 = 0x0u;
    r0 = 0x2u;
    r0 = __h18_call_0029e63c(r0, r1, r2, r3);
    r0 = 0xbu;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0xeu;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0xfu;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x11u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8ccc(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x31u), r0);
    r0 = _cfg_rd32(r7);
    r1 = 0x28u;
    r3 = (r0) + (0x18u);
    r2 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r2);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32((r0 + 0x14u), r8);
L_0032df9c:;
    r0 = 0x100016du;
    goto L_0032dec0;
L_0032dfa4:;
    /* nop/hint */
    r0 = __h18_call_00241b74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_003ad0d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_003ad5b0(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00299b9c(r0, r1, r2, r3);
    r0 = (r5) + (0x400u);
    r2 = 0x0u;
    r1 = 0x3u;
    r0 = (r0) + (0x2d4u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x6u;
    _cfg_wr32((r5 + 0x20u), r0);
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
    r2 = 0x5u;
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_0032fc30;
L_0032e014:;
    r9 = 0x43da90u;
    r7 = _cfg_rd32(r9);
    r0 = __h18_call_0028a580(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = (r7) + (0x1dcu);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r0 = (r7) + (0x1dcu);
    /* nop/hint */
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x2cu));
    /* nop/hint */
    r0 = __h18_call_0028d498(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_0032e0f8; }
    r5 = 0x79fu;
    r8 = _cfg_rd32(r9);
    r6 = 0x0u;
    r10 = (r5) + (0x63u);
    goto L_0032e084;
L_0032e078:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x1u; }
    if (Z) { goto L_0032e078; }
L_0032e084:;
    r0 = ((r5) & 0xFFFFu);
    r0 = __h18_call_00262edc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032e0bc; }
    r0 = r5;
    r0 = __h18_call_002890d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032e0bc; }
    r0 = (r8) + ((r6 << 1u));
    r0 = (r0) + (0x1d00u);
    r6 = (r6) + (0x1u);
    _cfg_wr16((r0 + 0xb4u), r5);
L_0032e0bc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r10, N, Z, C, V);
    if (!C || Z) { goto L_0032e078; }
    r0 = __h18_call_0026ace0(r0, r1, r2, r3);
    r2 = 0x1u;
    r3 = r2;
    r1 = r0;
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r2);
    r2 = 0xbu;
    r0 = (r8) + (0x240u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = 0xau;
    /* nop/hint */
    r0 = __h18_call_002831f0(r0, r1, r2, r3);
L_0032e0f8:;
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = (r7) + (0x400u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0x2d4u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x10u;
    _cfg_wr32((r7 + 0x20u), r0);
    r0 = _cfg_rd32(r9);
    r1 = 0x4u;
    r2 = 0x0u;
    r5 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
    goto L_0032fc30;
L_0032e140:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r6 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032e154:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032e154; }
    r0 = r6;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0xdu;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ea14(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r1 = 0x14u;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
    goto L_0032fc30;
L_0032e1dc:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r6 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032e1f0:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032e1f0; }
    r0 = r6;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0xcu;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ea14(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00257bf0(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r1 = 0x14u;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
    goto L_0032fc30;
L_0032e284:;
    r7 = 0x43da90u;
    r6 = _cfg_rd32(r7);
    r0 = __h18_call_0028a580(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_002f64f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032e2bc; }
    r1 = 0x4u;
    r0 = 0x2u;
    _cfg_wr8((r6 + 0x98u), r1);
    _cfg_wr8((r6 + 0x9cu), r0);
L_0032e2bc:;
    r0 = _cfg_rd8((r6 + 0x98u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_0032e2d8; }
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
L_0032e2d8:;
    r0 = 0x25bcu;
    r0 = _cfg_rd8((r0 + r6));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032e304; }
    r0 = __h18_call_002f64f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr8((r6 + 0x98u), r0); }
    r0 = 0x25bcu;
    r1 = 0x0u;
    _cfg_wr8((r0 + r6), r1);
L_0032e304:;
    /* nop/hint */
    r0 = __h18_call_00311280(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00298d74(r0, r1, r2, r3);
    r0 = (r6) + (0x400u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0x248u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032e330:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x1u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r6) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032e330; }
    r0 = 0x6u;
    _cfg_wr32((r6 + 0x20u), r0);
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
    r2 = 0x2u;
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd8((r6 + 0x98u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_0032e3cc; }
    r0 = __h18_call_00248728(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0032e3b8; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029933c(r0, r1, r2, r3);
L_0032e3b8:;
    /* nop/hint */
    r0 = __h18_call_00241b44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { r0 = __h18_call_002993d4(r0, r1, r2, r3); }
L_0032e3cc:;
    /* nop/hint */
    r0 = __h18_call_00241c70(r0, r1, r2, r3);
    r0 = _cfg_rd8((r6 + 0x98u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_0032e408; }
    r0 = __h18_call_002993d4(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029933c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r6 + 0x98u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_0032fc30; }
L_0032e408:;
    r0 = 0x2u;
    r0 = __h18_call_0026a004(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032e428:;
    /* nop/hint */
    r0 = __h18_call_00298bdc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e2cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0032fc30; }
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0032e478; }
    r0 = (r4) + (0x400u);
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r0) + (0x2d4u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032e4a0;
L_0032e478:;
    /* nop/hint */
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0032e4a0; }
    r0 = (r4) + (0x400u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0x2d4u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_0032e4a0:;
    r0 = 0xeu;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x43da90u;
    r1 = 0x4u;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
    goto L_0032fc30;
L_0032e4d0:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r6 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032e4e4:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032e4e4; }
    r0 = r6;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0x4u;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ea14(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00257bf0(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r1 = 0x0u;
    r2 = 0x18u;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_0032fc30;
L_0032e578:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r6 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032e58c:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032e58c; }
    r0 = r6;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0xfu;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ea14(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00257bf0(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r2 = 0x0u;
    r3 = 0x19u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x1cu), r2);
    { u32 _a = (r0 + 0x14u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    goto L_0032fc30;
L_0032e61c:;
    r3 = 0x43da90u;
    r2 = 0x0u;
    r12 = r2;
    r0 = r2;
    r6 = _cfg_rd32(r3);
    r1 = r2;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r12);
    }
    r1 = sp;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_00222a64(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032e784; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r11 = r0;
    r0 = _cfg_rd32((sp + 0x8u));
    r9 = (~(0x0u));
    r10 = r9;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0032e68c; }
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r9 = 0x0u; }
    if (!Z) { goto L_0032e68c; }
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { r9 = 0x1u; }
    if (!Z) { goto L_0032e68c; }
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (!Z) { r9 = 0x2u; }
L_0032e68c:;
    r7 = _cfg_rd32((sp + 0x4u));
    r8 = _cfg_rd32(sp);
    r5 = 0x0u;
L_0032e698:;
    r0 = 0x1u;
    r1 = 0x0u;
    r2 = r5;
    r0 = __h18_call_0024ddb0(r0, r1, r2, r3);
    r0 = (r0) & (r8);
    r1 = (r1) & (r7);
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0032e6c0; }
    r10 = (r5) - (0x1u);
    goto L_0032e6cc;
L_0032e6c0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x19u, N, Z, C, V);
    if (N != V) { goto L_0032e698; }
L_0032e6cc:;
    r0 = _cfg_rd32((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (!Z) { goto L_0032e72c; }
    r2 = 0x9108u;
    r1 = (r11) + (r10);
    r0 = (r11) + (r9);
    r1 = (r1) + (0x9000u);
    r2 = _cfg_rd8s((r2 + r0));
    r3 = _cfg_rd8s((r1 + 0xf0u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { goto L_0032e70c; }
    r0 = (r0) + (0x9000u);
    r1 = 0xffu;
    _cfg_wr8((r0 + 0x108u), r1);
    r0 = 0x1000172u;
    goto L_0032e728;
L_0032e70c:;
    r0 = (r0) + (0x9000u);
    r2 = 0xffu;
    _cfg_wr8((r0 + 0x108u), r2);
    r1 = _cfg_rd8s((r1 + 0xf0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { _cfg_wr8((r0 + 0x108u), r1); }
    r0 = 0x1000171u;
L_0032e728:;
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
L_0032e72c:;
    /* nop/hint */
    r0 = __h18_call_0026bc28(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (!Z) { goto L_0032e75c; }
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0x4u;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
L_0032e75c:;
    r0 = _cfg_rd32((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V);
    if (!Z) { goto L_0032e784; }
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0xfu;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
L_0032e784:;
    /* nop/hint */
    r0 = __h18_call_0028a580(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_00298d74(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00262f6c(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = (r6) + (0x400u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0x248u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032e7d0:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x1u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r6) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032e7d0; }
    r0 = 0x6u;
    _cfg_wr32((r6 + 0x20u), r0);
    r0 = 0x43da90u;
    r1 = 0x2u;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
    r0 = __h18_call_00248728(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0032e850; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029933c(r0, r1, r2, r3);
L_0032e850:;
    /* nop/hint */
    r0 = __h18_call_00241b44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { r0 = __h18_call_002993d4(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00241c70(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032f708;
L_0032e87c:;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8s((r4 + 0x98u));
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0018844c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032e8a8:;
    r0 = 0x0u;
    r0 = __h18_call_002b8ce4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_002c5a9c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001f2f58(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0026a004(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r1 = 0x0u;
    r2 = 0x1cu;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_0032fc30;
L_0032e900:;
    /* nop/hint */
    r0 = __h18_call_00216880(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r5 = 0x0u;
    r1 = 0x1u;
    _cfg_wr8((r4 + 0xabu), r1);
    r0 = 0x3u;
    _cfg_wr8((r4 + 0xacu), r5);
    _cfg_wr8((r4 + 0xadu), r0);
    r0 = (r4) + (0x800u);
    r2 = r5;
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x43da90u;
    r1 = 0x2u;
    r0 = _cfg_rd32(r0);
    r3 = (r0) + (0x18u);
    r2 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r2);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32((r0 + 0x14u), r5);
    goto L_0032fc30;
L_0032e974:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r6 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032e988:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032e988; }
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_0028f914(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_0026bc28(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0026a004(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00262f6c(r0, r1, r2, r3);
    r8 = 0x43da90u;
    r5 = 0x79fu;
    r6 = 0x0u;
    r7 = _cfg_rd32(r8);
    r9 = (r5) + (0x63u);
    goto L_0032ea20;
L_0032ea14:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x1u; }
    if (Z) { goto L_0032ea14; }
L_0032ea20:;
    r0 = ((r5) & 0xFFFFu);
    r0 = __h18_call_00262edc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032ea58; }
    r0 = r5;
    r0 = __h18_call_002890d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032ea58; }
    r0 = (r7) + ((r6 << 1u));
    r0 = (r0) + (0x1d00u);
    r6 = (r6) + (0x1u);
    _cfg_wr16((r0 + 0xb4u), r5);
L_0032ea58:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r9, N, Z, C, V);
    if (!C || Z) { goto L_0032ea14; }
    r0 = __h18_call_0026ace0(r0, r1, r2, r3);
    r2 = 0x1u;
    r3 = r2;
    r1 = r0;
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r2);
    r2 = 0xbu;
    r0 = (r7) + (0x240u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = 0xau;
    /* nop/hint */
    r0 = __h18_call_002831f0(r0, r1, r2, r3);
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = _cfg_rd32(r8);
    r1 = 0x5u;
    r2 = 0x0u;
    r5 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032ead8:;
    /* nop/hint */
    r0 = __h18_call_00241b28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0032eb50; }
    r0 = __h18_call_0026ada8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032eb50; }
    r2 = 0xffu;
    r1 = 0x14u;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r1 = 0x1fu;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
    r0 = 0xau;
    r0 = __h18_call_0029c650(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001df5d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032eb50:;
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_0029f0cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_00289984(r0, r1, r2, r3);
    r0 = 0x100016du;
    /* nop/hint */
    r0 = __h18_call_002bc200(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bc26c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002bc210(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032ebac:;
    r0 = 0x0u;
    r0 = __h18_call_002b8ce4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_00223cdc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002aea60(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr8((r4 + 0xabu), r5);
    r0 = __h18_call_00269f34(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r1 = 0x3u;
    r0 = _cfg_rd32(r0);
    r3 = (r0) + (0x18u);
    r2 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r2);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = 0xau;
    _cfg_wr32((r0 + 0x14u), r5);
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8a80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032ec70; }
    r0 = __h18_call_0021e054(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032ec9c;
L_0032ec70:;
    /* nop/hint */
    r0 = __h18_call_002b8adc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032ec94; }
    r0 = __h18_call_002c85d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032ec9c;
L_0032ec94:;
    r0 = 0x2du;
    r0 = __h18_call_002911ec(r0, r1, r2, r3);
L_0032ec9c:;
    r0 = 0x1u;
    r0 = __h18_call_002013d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032ecb0:;
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x78u);
    r7 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r6 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032ecd4:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032ecd4; }
    r0 = __h18_call_00216880(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r5 = (sp) + (0x18u);
    r2 = _cfg_rd8s((r4 + 0xacu));
    r1 = _cfg_rd8s((r4 + 0xadu));
    r0 = r5;
    r0 = __h18_call_00257c84(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032ed94; }
    r0 = __h18_call_0026dd50(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032edf0; }
    r0 = _cfg_rd8((r4 + 0xacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032eeb4; }
    r0 = 0x0u;
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_0029db94(r0, r1, r2, r3);
L_0032ed5c:;
    r0 = _cfg_rd8s((r4 + 0xacu));
    r1 = 0x1u;
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002d963c(r0, r1, r2, r3);
    r1 = _cfg_rd16((sp + 0x5eu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    r0 = __h18_call_0029d924(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032ee14;
L_0032ed94:;
    r1 = 0x3u;
    _cfg_wr8((r4 + 0xadu), r1);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xacu), r0);
    r1 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r4 + 0x98u));
    r1 = (r4) + (0x9bu);
    r1 = _cfg_rd8s((r0 + r1));
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a05fc(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032ee14;
L_0032edf0:;
    r0 = _cfg_rd8s((r4 + 0xacu));
    r1 = 0x1u;
    r0 = __h18_call_0029eb30(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ea28(r0, r1, r2, r3);
L_0032ee14:;
    /* nop/hint */
    r0 = __h18_call_00241c70(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026bc28(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00262f6c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = r7;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032ee58:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x1u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032ee58; }
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x43da90u;
    r1 = 0x0u;
    r2 = 0x2u;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_0032fc30;
L_0032eeb4:;
    r0 = 0x1u;
    r0 = __h18_call_0029c768(r0, r1, r2, r3);
    r0 = _cfg_rd16s((sp + 0x5eu));
    r1 = 0x0u;
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_0029c784(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0029c74c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032ed5c;
L_0032eeec:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r6 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032ef00:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032ef00; }
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_001921f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r5 = 0x43da90u;
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x20u), r0);
    r1 = 0x5u;
    r0 = _cfg_rd32(r5);
    r2 = 0x0u;
    r6 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
    r0 = __h18_call_00262f6c(r0, r1, r2, r3);
    r7 = _cfg_rd32(r5);
    r5 = 0x79fu;
    r6 = 0x0u;
    r8 = (r5) + (0x63u);
    goto L_0032efa8;
L_0032ef9c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x1u; }
    if (Z) { goto L_0032ef9c; }
L_0032efa8:;
    r0 = ((r5) & 0xFFFFu);
    r0 = __h18_call_00262edc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032efe0; }
    r0 = r5;
    r0 = __h18_call_002890d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032efe0; }
    r0 = (r7) + ((r6 << 1u));
    r0 = (r0) + (0x1d00u);
    r6 = (r6) + (0x1u);
    _cfg_wr16((r0 + 0xb4u), r5);
L_0032efe0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r8, N, Z, C, V);
    if (!C || Z) { goto L_0032ef9c; }
    r0 = __h18_call_0026ace0(r0, r1, r2, r3);
    r2 = 0x1u;
    r3 = r2;
    r1 = r0;
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r2);
    r2 = 0xbu;
    r0 = (r7) + (0x240u);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = 0xau;
    /* nop/hint */
    r0 = __h18_call_002831f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0026bc28(r0, r1, r2, r3);
    r0 = _cfg_rd8s((r4 + 0x98u));
    r1 = (r4) + (0x9bu);
    r1 = _cfg_rd8s((r0 + r1));
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0032f060; }
    r0 = __h18_call_002993d4(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029933c(r0, r1, r2, r3);
L_0032f060:;
    r0 = 0x2u;
    r0 = __h18_call_0026a004(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0ea8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00223cac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032f08c:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = __h18_call_001eb36c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0032fc30; }
    r0 = __h18_call_002f60e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032f0f4; }
    r0 = __h18_call_002fe318(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r2 = 0x30u;
    r3 = 0x0u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r1);
    { u32 _a = (r0 + 0x18u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r0 + 0x14u), r3);
L_0032f0d4:;
    /* nop/hint */
    r0 = __h18_call_00241ae0(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_00275e58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032f0f4:;
    /* nop/hint */
    r0 = __h18_call_002fe318(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0x248u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032f130:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x1u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032f130; }
    r0 = __h18_call_0026bc28(r0, r1, r2, r3);
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x43da90u;
    r1 = 0x2u;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
    r0 = __h18_call_00248728(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0032f1b4; }
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029933c(r0, r1, r2, r3);
L_0032f1b4:;
    /* nop/hint */
    r0 = __h18_call_00241b44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { r0 = __h18_call_002993d4(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00241c70(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032f1e0:;
    /* nop/hint */
    r0 = __h18_call_00241ac0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_00296bd8(r0, r1, r2, r3);
    r0 = 0x25bcu;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032f220; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x98u), r0);
    r0 = __h18_call_00298d74(r0, r1, r2, r3);
    r0 = 0x25bcu;
    r1 = 0x0u;
    _cfg_wr8((r0 + r4), r1);
L_0032f220:;
    r0 = 0x0u;
    r0 = __h18_call_00299b9c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032f7a8;
L_0032f234:;
    /* nop/hint */
    r0 = __h18_call_00241ac0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r9 = 0x493784u;
    r0 = _cfg_rd8((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0032f260; }
    r0 = __h18_call_002cf6a4(r0, r1, r2, r3);
    _cfg_wr8((r9 + 0x4u), r0);
L_0032f260:;
    /* nop/hint */
    r0 = __h18_call_0030ab70(r0, r1, r2, r3);
    _cfg_wr16((r9 + 0x6u), r0);
    /* nop/hint */
    r0 = __h18_call_002efee8(r0, r1, r2, r3);
    _cfg_wr16((r9 + 0x8u), r0);
    /* nop/hint */
    r0 = __h18_call_00215bc0(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_002cf68c(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_00223be8(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    r0 = __h18_call_002eff00(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_002cf6bc(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_00296bd8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032f2f0; }
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr16((r0 + 0x22u), r1);
    r0 = __h18_call_002741cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027dbb8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0027db78(r0, r1, r2, r3);
L_0032f2f0:;
    r0 = (r8) | (r7);
    r0 = (r0) | (r6);
    r0 = (r0) | (r5);
    r0 = (r0) | (r10); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0032f354; }
    r0 = 0x43da90u;
    _cfg_wr8(r9, r8);
    _cfg_wr8((r9 + 0x1u), r7);
    _cfg_wr8((r9 + 0x2u), r6);
    _cfg_wr8((r9 + 0x3u), r5);
    r0 = _cfg_rd32(r0);
    r1 = 0x30u;
    r2 = 0x0u;
    r10 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
    r0 = __h18_call_00241ae0(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_00275e58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032f3a4;
L_0032f354:;
    r0 = 0x0u;
    r0 = __h18_call_00299b9c(r0, r1, r2, r3);
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x43da90u;
    r1 = 0x5u;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
    r0 = __h18_call_002993d4(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029933c(r0, r1, r2, r3);
L_0032f3a4:;
    r0 = _cfg_rd8(r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0032fc30; }
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = _cfg_rd16((r9 + 0x6u));
    _cfg_wr16((r0 + 0x1eu), r1);
    r0 = __h18_call_00273fa4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00273ec4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032f3d8:;
    /* nop/hint */
    r0 = __h18_call_0018b878(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0019296c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = 0x0u;
    r0 = __h18_call_00299b9c(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r2 = 0x0u;
    r1 = 0x3u;
    r0 = (r0) + (0x2d4u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x43da90u;
    r1 = 0x0u;
    r2 = 0x5u;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_0032fc30;
L_0032f444:;
    /* nop/hint */
    r0 = __h18_call_00195044(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_001a157c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = 0x0u;
    r0 = __h18_call_00299b9c(r0, r1, r2, r3);
    r2 = 0x0u;
    r0 = (r4) + (0x400u);
    r1 = r2;
    r0 = (r0) + (0x2d4u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x43da90u;
    r1 = 0x0u;
    r2 = 0x5u;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_0032fc30;
L_0032f4b0:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r6 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032f4c4:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032f4c4; }
    r0 = r6;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0032fc30; }
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x43da90u;
    r1 = 0x5u;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
    goto L_0032fc30;
L_0032f540:;
    /* nop/hint */
    r0 = __h18_call_0029e48c(r0, r1, r2, r3);
    r0 = 0x29u;
    _cfg_wr32((r4 + 0x18u), r0);
    goto L_0032fc30;
L_0032f554:;
    r0 = (r4) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r4 + 0x98u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    r6 = 0x43da90u;
    r7 = r0;
    r5 = _cfg_rd32(r6);
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032f61c; }
    r0 = __h18_call_0029e41c(r0, r1, r2, r3);
    r0 = (r5) + (0x34u);
    /* nop/hint */
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8s((r5 + 0x98u));
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00299b9c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x31u));
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x24u));
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_0029e260(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r6);
    r2 = _cfg_rd32((r5 + 0x24u));
    r1 = 0x0u;
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    (void)_cfg_sub_f(r2, 0x30u, N, Z, C, V);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    if (!Z) { goto L_0032f604; }
    r0 = __h18_call_00241ae0(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_00275e58(r0, r1, r2, r3);
L_0032f604:;
    r0 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x1au, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (!Z) { r0 = 0x1u; }
    _cfg_wr32((r5 + 0x1cu), r0);
    goto L_0032fc30;
L_0032f61c:;
    /* nop/hint */
    r0 = __h18_call_0029e3d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4bu, N, Z, C, V);
    if (!Z) { r0 = r7; }
    if (!Z) { r0 = __h18_call_002831f0(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032f63c:;
    /* nop/hint */
    r0 = __h18_call_00222a38(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_00241c70(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r1 = 0x0u;
    r2 = 0x6u;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_0032fc30;
L_0032f67c:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r6 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032f690:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032f690; }
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_0030aa1c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0032fc30; }
    r0 = r6;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_00282df8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032f7a8; }
    goto L_0032fc30;
L_0032f704:;
    _cfg_wr32((r0 + 0x14u), r2);
L_0032f708:;
    /* nop/hint */
    r0 = __h18_call_002993d4(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029933c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032f734:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = __h18_call_0030a9a4(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0032fc30; }
    r0 = __h18_call_00282df8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0032fc30; }
    r0 = __h18_call_00215918(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032f7a8; }
    r1 = 0x493784u;
    r0 = 0x1u;
    r2 = 0x0u;
    _cfg_wr8((r1 + 0xau), r0);
    r1 = 0x49f91cu;
    _cfg_wr8((r1 + 0x34u), r0);
    r1 = 0x43da90u;
    r0 = 0x36u;
    r1 = _cfg_rd32(r1);
    r5 = (r1) + (0x18u);
    r3 = _cfg_rd32((r1 + 0x18u));
    _cfg_wr32((r1 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r1 + 0x14u), r2);
    goto L_0032fc30;
L_0032f7a8:;
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x43da90u;
    r1 = 0x5u;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_0032f704;
L_0032f7d4:;
    /* nop/hint */
    r0 = __h18_call_001fff20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_00298d74(r0, r1, r2, r3);
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x20u), r0);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029933c(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0x248u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032f824:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x1u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032f824; }
    r0 = (r4) + (0x800u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00241c70(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032d9b8;
L_0032f87c:;
    /* nop/hint */
    r0 = __h18_call_00282f24(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032f954; }
    r0 = __h18_call_001fff20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032f9bc; }
    r0 = 0x31u;
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x2u));
    _cfg_wr8((r4 + 0x9au), r0);
    r1 = _cfg_rd8((r4 + 0x98u));
    _cfg_wr8((r4 + 0x99u), r1);
    _cfg_wr8((r4 + 0x98u), r0);
    r0 = __h18_call_00298d74(r0, r1, r2, r3);
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = (r4) + (0x400u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0x248u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032f8e0:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x1u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032f8e0; }
    r0 = (r4) + (0x800u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0x78u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00241c70(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r1 = 0x0u;
    r2 = 0x1u;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_0032fc30;
L_0032f954:;
    r6 = (r4) + (0xc00u);
    r5 = 0x0u;
    r6 = (r6) + (0xd8u);
    goto L_0032f980;
L_0032f964:;
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (!Z) { goto L_0032f980; }
    r0 = r6;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_001ffaf4(r0, r1, r2, r3); }
L_0032f980:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032f964; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032f9bc:;
    /* nop/hint */
    r0 = __h18_call_001ebcfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_0024195c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00241b44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { r0 = __h18_call_002993d4(r0, r1, r2, r3); }
    r0 = 0x9u;
    _cfg_wr8((r4 + 0x98u), r0);
    r0 = __h18_call_00298d74(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0x248u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032fa10:;
    r2 = 0x0u;
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x1u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032fa10; }
    r0 = 0x6u;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = 0x43da90u;
    r1 = 0x2u;
    r2 = 0x0u;
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0x18u);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x24u), r3);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x14u), r2);
    r0 = __h18_call_00252574(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0032fc30;
L_0032fa78:;
    /* nop/hint */
    r0 = __h18_call_001eb760(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = (r4) + (0x1dcu);
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x32u; }
    if (Z || (N != V)) { r0 = 0x7u; }
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x43da90u;
    r2 = _cfg_rd32((r4 + 0x24u));
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x30u, N, Z, C, V);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    if (!Z) { goto L_0032fc30; }
    goto L_0032f0d4;
L_0032fad4:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x248u);
    r6 = r0;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032fae8:;
    r0 = ((r5 << 3u)) - (r5);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0032fae8; }
    r0 = __h18_call_00213af8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = r6;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = __h18_call_0025a2bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fc30; }
    r0 = 0x43da90u;
    r1 = 0x0u;
    r2 = 0x36u;
    r0 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x24u), r3);
    r0 = (r0) + (0x14u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_0032fc30;
L_0032fb68:;
    r0 = 0x248eu;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032fbd4; }
    r0 = 0x24u;
    r0 = __h18_call_002976ac(r0, r1, r2, r3);
    r5 = 0x0u;
L_0032fb84:;
    r0 = r5;
    r0 = __h18_call_00254298(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fbbc; }
    r0 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032fbb4; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0032fbbc; }
L_0032fbb4:;
    r0 = r5;
    r0 = __h18_call_002d7804(r0, r1, r2, r3);
L_0032fbbc:;
    r0 = (r5) + (0x1u);
    r5 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r5, 0x50u, N, Z, C, V);
    if (!C) { goto L_0032fb84; }
    r0 = 0x24u;
    r0 = __h18_call_002a497c(r0, r1, r2, r3);
L_0032fbd4:;
    r6 = 0x43da90u;
    r5 = _cfg_rd32(r6);
    r0 = __h18_call_00252574(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0028a494(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00291be8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00291a5c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002116a4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r6, r0);
L_0032fc30:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x14u), r0);
    sp = (sp) + (0x630u);
    r0 = 0x0u;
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

} // namespace smt4::camp
