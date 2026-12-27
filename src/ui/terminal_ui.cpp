#include "ui/terminal_ui.h"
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
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_001d03a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001d03a4"); // 0x001d03a4
extern "C" u32 __h18_call_00208a70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00208a70"); // 0x00208a70
extern "C" u32 __h18_call_0020fe84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0020fe84"); // 0x0020fe84
extern "C" u32 __h18_call_0025a268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025a268"); // 0x0025a268
extern "C" u32 __h18_call_002637b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002637b4"); // 0x002637b4
extern "C" u32 __h18_call_0026385c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_SetPos"); // 0x0026385c
extern "C" u32 __h18_call_0026389c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_SetScale"); // 0x0026389c
extern "C" u32 __h18_call_002638dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_Dismiss"); // 0x002638dc
extern "C" u32 __h18_call_002638fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_SetVisible"); // 0x002638fc
extern "C" u32 __h18_call_00263910(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_CheckState"); // 0x00263910
extern "C" u32 __h18_call_0026394c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_IsActive"); // 0x0026394c
extern "C" u32 __h18_call_00263978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_ShowMessage"); // 0x00263978
extern "C" u32 __h18_call_002639f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_Init"); // 0x002639f4
extern "C" u32 __h18_call_00263bb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_Calc"); // 0x00263bb4
extern "C" u32 __h18_call_00263e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00263e48"); // 0x00263e48
extern "C" u32 __h18_call_0026e97c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026e97c"); // 0x0026e97c
extern "C" u32 __h18_call_00276c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276c24"); // 0x00276c24
extern "C" u32 __h18_call_0027fbbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027fbbc"); // 0x0027fbbc
extern "C" u32 __h18_call_00281e20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00281e20"); // 0x00281e20
extern "C" u32 __h18_call_00282d98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282d98"); // 0x00282d98
extern "C" u32 __h18_call_00282e6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282e6c"); // 0x00282e6c
extern "C" u32 __h18_call_00287298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00287298"); // 0x00287298
extern "C" u32 __h18_call_002876d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002876d0"); // 0x002876d0
extern "C" u32 __h18_call_00288990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00288990"); // 0x00288990
extern "C" u32 __h18_call_002891c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002891c8"); // 0x002891c8
extern "C" u32 __h18_call_00289b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CommonBg_func_00289b4c"); // 0x00289b4c
extern "C" u32 __h18_call_0028d850(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0028d850"); // 0x0028d850
extern "C" u32 __h18_call_0028d974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ButtonHelp_Init"); // 0x0028d974
extern "C" u32 __h18_call_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a5c"); // 0x00291a5c
extern "C" u32 __h18_call_00291be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291be8"); // 0x00291be8
extern "C" u32 __h18_call_00294180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294180"); // 0x00294180
extern "C" u32 __h18_call_002946f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002946f4"); // 0x002946f4
extern "C" u32 __h18_call_00294a64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00294a64"); // 0x00294a64
extern "C" u32 __h18_call_00294a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294a98"); // 0x00294a98
extern "C" u32 __h18_call_00295904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295904"); // 0x00295904
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_00297920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297920"); // 0x00297920
extern "C" u32 __h18_call_00298fec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00298fec"); // 0x00298fec
extern "C" u32 __h18_call_0029a2d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2d0"); // 0x0029a2d0
extern "C" u32 __h18_call_0029b0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029b0fc"); // 0x0029b0fc
extern "C" u32 __h18_call_0029bb8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bb8c"); // 0x0029bb8c
extern "C" u32 __h18_call_0029bda8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bda8"); // 0x0029bda8
extern "C" u32 __h18_call_0029bddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029bddc"); // 0x0029bddc
extern "C" u32 __h18_call_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c0fc"); // 0x0029c0fc
extern "C" u32 __h18_call_0029c56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c56c"); // 0x0029c56c
extern "C" u32 __h18_call_0029c650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c650"); // 0x0029c650
extern "C" u32 __h18_call_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c660"); // 0x0029c660
extern "C" u32 __h18_call_0029e3d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e3d0"); // 0x0029e3d0
extern "C" u32 __h18_call_0029e41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e41c"); // 0x0029e41c
extern "C" u32 __h18_call_0029e468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e468"); // 0x0029e468
extern "C" u32 __h18_call_0029e48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e48c"); // 0x0029e48c
extern "C" u32 __h18_call_0029e5c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029e5c8"); // 0x0029e5c8
extern "C" u32 __h18_call_0029e63c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("SortMenu_Init"); // 0x0029e63c
extern "C" u32 __h18_call_002a0640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0640"); // 0x002a0640
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a0790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0790"); // 0x002a0790
extern "C" u32 __h18_call_002a0c54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a0c54"); // 0x002a0c54
extern "C" u32 __h18_call_002a3d50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a3d50"); // 0x002a3d50
extern "C" u32 __h18_call_002a5058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a5058"); // 0x002a5058
extern "C" u32 __h18_call_002a51dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParts_func_002a51dc"); // 0x002a51dc
extern "C" u32 __h18_call_002a5a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a5a48"); // 0x002a5a48
extern "C" u32 __h18_call_002a7540(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a7540"); // 0x002a7540
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a7604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7604"); // 0x002a7604
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002a7bd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a7bd4"); // 0x002a7bd4
extern "C" u32 __h18_call_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae16c"); // 0x002ae16c
extern "C" u32 __h18_call_002ae18c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ae18c"); // 0x002ae18c
extern "C" u32 __h18_call_002b2cec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b2cec"); // 0x002b2cec
extern "C" u32 __h18_call_002b85bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b85bc"); // 0x002b85bc
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b902c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b902c"); // 0x002b902c
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bf9e8"); // 0x002bf9e8
extern "C" u32 __h18_call_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0128"); // 0x002c0128
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c1774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1774"); // 0x002c1774
extern "C" u32 __h18_call_002c1830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1830"); // 0x002c1830
extern "C" u32 __h18_call_002c1ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1ffc"); // 0x002c1ffc
extern "C" u32 __h18_call_002c20a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c20a8"); // 0x002c20a8
extern "C" u32 __h18_call_002c2210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2210"); // 0x002c2210
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c2430(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2430"); // 0x002c2430
extern "C" u32 __h18_call_002c2ba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2ba4"); // 0x002c2ba4
extern "C" u32 __h18_call_002c2bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2bd0"); // 0x002c2bd0
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_002c5e3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5e3c"); // 0x002c5e3c
extern "C" u32 __h18_call_002c7938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c7938"); // 0x002c7938
extern "C" u32 __h18_call_002cf2d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002cf2d8"); // 0x002cf2d8
extern "C" u32 __h18_call_002cf4c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002cf4c4"); // 0x002cf4c4
extern "C" u32 __h18_call_002e28d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002e28d4"); // 0x002e28d4
extern "C" u32 __h18_call_002fbfcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002fbfcc"); // 0x002fbfcc
extern "C" u32 __h18_call_0033534c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033534c"); // 0x0033534c


namespace smt4::ui {

// DECOMP_FUNC(0x001d98c4, 5880)
// Exact ARM-state bytes for the ledger-bounded function, including literal pools.
// This wrapper proves byte identity only; the readable source-level draft below is partial.
extern "C" u32 __h18_lift_001d98c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_TerminalSceneRender");
extern "C" u32 __h18_lift_001d98c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r11 = 0x432ce0u;
    r9 = 0x0u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x8cu);
    r4 = _cfg_rd32(r11);
    s[19] = 0x40a00000u;
    s[16] = 0x3f800000u;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_001d998c; }
    r0 = _cfg_rd32((r4 + 0x550u));
    s[17] = s[19];
    r0 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x3cu));
    r0 = sp;
    r0 = __h18_call_002ae18c(r0, r1, r2, r3);
    s[1] = s[16];
    s[0] = s[17];
    r0 = (r4) + (0x48u);
    r0 = __h18_call_002c1774(r0, r1, r2, r3);
    r3 = (sp) + (0x18u);
    r2 = (sp) + (0xcu);
    r1 = sp;
    r0 = (r4) + (0x48u);
    r0 = __h18_call_002c20a8(r0, r1, r2, r3);
    r2 = (sp) + (0x24u);
    r1 = 0x1u;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (r4) + (0x48u);
    r0 = __h18_call_002c1ffc(r0, r1, r2, r3);
    r5 = 0x0u;
L_001d9948:;
    r0 = (r5) + ((r5 << 1u));
    r6 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd8((r6 + 0x56cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d9980; }
    r7 = (r6) + (0x400u);
    r0 = _cfg_rd32((r6 + 0x568u));
    r7 = (r7) + (0x168u);
    r0 = __h18_call_00281e20(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    /* nop/hint */
    r0 = __h18_call_002c7938(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r6 + 0x56cu), r9); }
L_001d9980:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001d9948; }
L_001d998c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r10 = 0x432cf8u;
    s[20] = 0x41a00000u;
    s[17] = 0x40800000u;
    s[18] = 0x0u;
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    r5 = 0x9u;
    r6 = 0x6u;
    r7 = 0x63u;
    r8 = 0x1u;
    if (Z) { goto L_001da7a0; }
    if (N == V) { goto L_001d99f0; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001d9a3c; case 1u: goto L_001d9f34; case 2u: goto L_001d9fdc; case 3u: goto L_001da1fc; case 4u: goto L_001dabcc; case 5u: goto L_001da234; case 6u: goto L_001da414; case 7u: goto L_001dabcc; case 8u: goto L_001da5bc; case 9u: goto L_001da740; default: break; } }
    goto L_001dabcc;
L_001d99f0:;
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    if (Z) { goto L_001daa80; }
    if (N == V) { goto L_001d9a20; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_001da890; }
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (Z) { goto L_001da8b8; }
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_001da9c4; }
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (!Z) { goto L_001dabcc; }
    goto L_001daa00;
L_001d9a20:;
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    if (Z) { goto L_001daaac; }
    (void)_cfg_sub_f(r0, 0x62u, N, Z, C, V);
    if (Z) { goto L_001daaf4; }
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (!Z) { goto L_001dabcc; }
    goto L_001dabb8;
L_001d9a3c:;
    r5 = _cfg_rd32(r11);
    r0 = 0x100u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d9a60; }
    r0 = __h18_call_00294a98(r0, r1, r2, r3);
    r1 = 0x420420u;
    _cfg_wr32(r0, r1);
L_001d9a60:;
    r1 = 0x1c0u;
    _cfg_wr32((r5 + 0x30u), r0);
    r0 = __h18_call_00294a64(r0, r1, r2, r3);
    r6 = 0x0u;
L_001d9a70:;
    r0 = _cfg_rd32((r5 + 0x30u));
    r1 = (r6) & (0xffu);
    r2 = 0x1c0u;
    r0 = __h18_call_002946f4(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (N != V) { goto L_001d9a70; }
    r0 = _cfg_rd8((r5 + 0x9u));
    r1 = 0x7u;
    r0 = (r0) + ((r0 << 3u));
    r0 = (r10) + ((r0 << 2u));
    r0 = _cfg_rd8s((r0 + 0x5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r5 + 0x560u), r0);
    if (Z) { goto L_001d9df8; }
    r0 = (0x1d9ab4u) + (0x1dcu);
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r5 + 0x38u), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x38u));
    r1 = _cfg_rd32(r0);
    r1 = (r1) & ~(0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r8);
L_001d9adc:;
    r0 = (0x1d9ae4u) + (0x1c4u);
    r0 = __h18_call_00263e48(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x3cu), r0);
    r0 = (0x1d9af0u) + (0x1d0u);
    r0 = __h18_call_00263e48(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x40u), r0);
    r0 = (0x1d9afcu) + (0x1e0u);
    r0 = __h18_call_00263e48(r0, r1, r2, r3);
    r1 = (~(0x0u));
    _cfg_wr32((r5 + 0x550u), r1);
    _cfg_wr32((r5 + 0x44u), r0);
    r1 = 0x0u;
    r0 = (0x1d9b14u) + (0x1e4u);
    r0 = __h18_call_002a0c54(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0790(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = r5;
    r0 = __h18_call_00263bb4(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r5) + (0x48u);
    r0 = __h18_call_002c2210(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x550u));
    r0 = (r5) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x3cu));
    r0 = sp;
    r0 = __h18_call_002ae18c(r0, r1, r2, r3);
    s[1] = s[16];
    s[0] = s[19];
    r0 = (r5) + (0x48u);
    r0 = __h18_call_002c1774(r0, r1, r2, r3);
    r3 = (sp) + (0x18u);
    r2 = (sp) + (0xcu);
    r1 = sp;
    r0 = (r5) + (0x48u);
    r0 = __h18_call_002c20a8(r0, r1, r2, r3);
    r2 = (sp) + (0x24u);
    r1 = 0x1u;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (r5) + (0x48u);
    r0 = __h18_call_002c1ffc(r0, r1, r2, r3);
    r0 = (r5) + (0x48u);
    /* nop/hint */
    r0 = __h18_call_00298fec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002639f4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00289b4c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0028d974(r0, r1, r2, r3);
    r3 = 0x80u;
    r2 = 0x1u;
    r1 = (sp) + (0x44u);
    r0 = (0x1d9bc8u) + (0x148u);
    r0 = __h18_call_002c5e3c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x564u), r0);
    r3 = 0x80u;
    r2 = 0x1u;
    r1 = (sp) + (0x44u);
    r0 = (0x1d9be0u) + (0x14cu);
    r0 = __h18_call_002c5e3c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x570u), r0);
    r3 = 0x80u;
    r2 = 0x1u;
    r1 = (sp) + (0x44u);
    r0 = (0x1d9bf8u) + (0x150u);
    r0 = __h18_call_002c5e3c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x57cu), r0);
    r3 = 0x80u;
    r2 = 0x1u;
    r1 = (sp) + (0x44u);
    r0 = (0x1d9c10u) + (0x154u);
    r0 = __h18_call_002c5e3c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x588u), r0);
    r0 = 0x3ff000u;
    lr = (sp) + (0x48u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r6 = _cfg_rd32(_b + 12u);
    r7 = _cfg_rd32(_b + 16u);
    r10 = _cfg_rd32(_b + 20u);
    r11 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r6);
    _cfg_wr32(_b + 16u, r7);
    _cfg_wr32(_b + 20u, r10);
    _cfg_wr32(_b + 24u, r11);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = (r0) + (0x20u);
    r6 = (r0) + (0x30u);
    r11 = (sp) + (0x78u);
    r0 = _cfg_rd32((r0 + 0x3cu));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r6;
    r6 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r10 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((sp + 0x84u), r0);
    r0 = (sp) + (0x68u);
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r10);
    }
    r6 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r10 = (sp) + (0x48u);
L_001d9c54:;
    r0 = (r6) + ((r6 << 1u));
    r7 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r7 + 0x564u));
    r0 = __h18_call_002a51dc(r0, r1, r2, r3);
    r1 = (r10) + ((r6 << 4u));
    /* nop/hint */
    goto L_001d9d84;
L_001d9d84:;
    _cfg_wr32((r7 + 0x568u), r0);
    r0 = __h18_call_002a3d50(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    _cfg_wr8((r7 + 0x56cu), r9);
    if (N != V) { goto L_001d9c54; }
    r0 = 0x668u;
    _cfg_wr8((r5 + 0x6u), r9);
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d9dc8; }
    r0 = 0x1d7u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d9ddc; }
L_001d9dc8:;
    r0 = 0x263u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d9de0; }
L_001d9ddc:;
    _cfg_wr8((r5 + 0x6u), r8);
L_001d9de0:;
    r0 = 0x13bu;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d9e54; }
    goto L_001d9e2c;
L_001d9df8:;
    r0 = (0x1d9e00u) + (0x370u);
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r5 + 0x34u), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x34u));
    r1 = _cfg_rd32(r0);
    r1 = (r1) & ~(0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r8);
    goto L_001d9adc;
L_001d9e2c:;
    r0 = 0x1a0u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d9e54; }
    r0 = 0x1bau;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d9e78; }
L_001d9e54:;
    r0 = 0x18cu;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d9e78; }
    r0 = 0x1d8u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8((r5 + 0x6u), r8); }
L_001d9e78:;
    r0 = 0x1f4u;
    _cfg_wr8((r5 + 0x7u), r9);
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d9ea4; }
    r0 = 0x1e1u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d9ea8; }
L_001d9ea4:;
    _cfg_wr8((r5 + 0x7u), r8);
L_001d9ea8:;
    r0 = 0x1f3u;
    _cfg_wr8((r5 + 0x8u), r9);
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001d9ed4; }
    r0 = 0x1d8u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d9ed8; }
L_001d9ed4:;
    _cfg_wr8((r5 + 0x8u), r8);
L_001d9ed8:;
    /* nop/hint */
    r0 = __h18_call_002891c8(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x33u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r5 = 0x1000058u;
    r0 = r5;
    r0 = __h18_call_002876d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d9f14; }
    r2 = 0x3cu;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002a0640(r0, r1, r2, r3);
L_001d9f14:;
    r1 = (r4) + (0x10u);
    r0 = 0x2u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = 0x1u;
    r0 = __h18_call_002e28d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001dabcc;
L_001d9f34:;
    r0 = 0x4u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d9f6c; }
    r0 = _cfg_rd8((r4 + 0x9u));
    r1 = (r0) - (0x1u);
    (void)_cfg_sub_f(r1, 0x13u, N, Z, C, V);
    if (C && !Z) { r0 = 0x0u; }
    if (C && !Z) { goto L_001d9f68; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x13u; }
    if (N == V) { r0 = (r0) - (0x1u); }
L_001d9f68:;
    _cfg_wr8((r4 + 0x9u), r0);
L_001d9f6c:;
    r0 = 0x3u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001d9f98; }
    r0 = _cfg_rd8((r4 + 0x9u));
    r1 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, 0x13u, N, Z, C, V);
    if (C && !Z) { r0 = 0x0u; }
    if (!C || Z) { r0 = (r0) + (0x1u); }
    _cfg_wr8((r4 + 0x9u), r0);
L_001d9f98:;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001dabcc; }
    _cfg_wr32((r4 + 0x10u), r9);
    r1 = 0xffu;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x14u), r9);
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
    r1 = 0xffu;
    r0 = 0x1u;
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001dabcc;
L_001d9fdc:;
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_00294180(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001dabcc; }
    s[0] = s[18];
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = 0x0u;
    r0 = __h18_call_002a5a48(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0029bda8(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r4 + 0x18u), r1);
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = (0x1da028u) + (0x174u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = (0x1da034u) + (0x180u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x24u), r0);
    r2 = _cfg_rd32((r4 + 0x20u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x28u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001da0a0; }
    r0 = (r0) + ((r0 << 3u));
    r0 = (r10) + ((r0 << 2u));
    r0 = (r0) + (0x6u);
L_001da06c:;
    r1 = r0;
    r0 = 0x28u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r0 = (0x1da080u) + (0x14cu);
    /* nop/hint */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001da0c4; }
    goto L_001da0b4;
L_001da0a0:;
    /* nop/hint */
    r0 = __h18_call_002891c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001da06c;
L_001da0b4:;
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001da0c4:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001da0e8; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_001da0e8:;
    r0 = r4;
    r0 = __h18_call_002fbfcc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r11);
    r0 = _cfg_rd8((r0 + 0x9u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001da1e8; }
    r0 = (r0) + ((r0 << 3u));
    r0 = (r10) + ((r0 << 2u));
    r0 = (r0) + (0x6u);
L_001da10c:;
    r2 = r0;
    r1 = 0x3ff040u;
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = sp;
    /* nop/hint */
    r0 = __h18_call_00263978(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r9);
    r0 = _cfg_rd8((r4 + 0x9u));
    r1 = (r0) + ((r0 << 3u));
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = (r10) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x20u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x5u;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = 0xbdu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001dabcc;
L_001da1e8:;
    /* nop/hint */
    r0 = __h18_call_002891c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001da10c;
L_001da1fc:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001dabcc; }
    r0 = _cfg_rd8((r4 + 0x9u));
    r1 = (r0) + ((r0 << 3u));
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = (r10) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x20u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x5u;
    /* nop/hint */
    goto L_001da350;
L_001da234:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001dabcc; }
    r0 = _cfg_rd32((r4 + 0x5e4u));
    _cfg_wr32((r4 + 0x14u), r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001da338; }
    r0 = 0xa6u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (~(0x0u));
    r0 = __h18_call_0029e63c(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x18u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop/hint */
    r0 = __h18_call_002cf4c4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x5e4u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001da370; }
L_001da288:;
    r0 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x594u));
    r0 = _cfg_rd16s(r0);
    (void)_cfg_sub_f(r0, 0xc8u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x3du; }
    if (!Z && (N == V)) { goto L_001da35c; }
    (void)_cfg_sub_f(r0, 0x23u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001da360; case 1u: goto L_001da358; case 2u: goto L_001da384; case 3u: goto L_001da38c; case 4u: goto L_001da394; case 5u: goto L_001da39c; case 6u: goto L_001da3a4; case 7u: goto L_001da3ac; case 8u: goto L_001da3b4; case 9u: goto L_001da360; case 10u: goto L_001da3bc; case 11u: goto L_001da360; case 12u: goto L_001da360; case 13u: goto L_001da360; case 14u: goto L_001da360; case 15u: goto L_001da360; case 16u: goto L_001da360; case 17u: goto L_001da360; case 18u: goto L_001da360; case 19u: goto L_001da360; case 20u: goto L_001da360; case 21u: goto L_001da360; case 22u: goto L_001da404; case 23u: goto L_001da40c; case 24u: goto L_001da360; case 25u: goto L_001da3c4; case 26u: goto L_001da3cc; case 27u: goto L_001da3d4; case 28u: goto L_001da3dc; case 29u: goto L_001da360; case 30u: goto L_001da360; case 31u: goto L_001da3e4; case 32u: goto L_001da3ec; case 33u: goto L_001da3f4; case 34u: goto L_001da3fc; default: break; } }
    goto L_001da360;
L_001da338:;
    r0 = 0xa5u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = 0x1au;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x16u;
L_001da350:;
    _cfg_wr32((r4 + 0x10u), r0);
    goto L_001dabcc;
L_001da358:;
    r0 = 0x34u;
L_001da35c:;
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
L_001da360:;
    r0 = _cfg_rd32((r4 + 0x5e4u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001da288; }
L_001da370:;
    /* nop/hint */
    r0 = __h18_call_0029e48c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r6);
    /* nop/hint */
    goto L_001dabcc;
L_001da384:;
    r0 = 0x35u;
    goto L_001da35c;
L_001da38c:;
    r0 = 0x36u;
    goto L_001da35c;
L_001da394:;
    r0 = 0x37u;
    goto L_001da35c;
L_001da39c:;
    r0 = 0x38u;
    goto L_001da35c;
L_001da3a4:;
    r0 = 0x39u;
    goto L_001da35c;
L_001da3ac:;
    r0 = 0x3au;
    goto L_001da35c;
L_001da3b4:;
    r0 = 0x3bu;
    goto L_001da35c;
L_001da3bc:;
    r0 = 0x40u;
    goto L_001da35c;
L_001da3c4:;
    r0 = 0x45u;
    goto L_001da35c;
L_001da3cc:;
    r0 = 0x43u;
    goto L_001da35c;
L_001da3d4:;
    r0 = 0x44u;
    goto L_001da35c;
L_001da3dc:;
    r0 = 0x46u;
    goto L_001da35c;
L_001da3e4:;
    r0 = 0x47u;
    goto L_001da35c;
L_001da3ec:;
    r0 = 0x48u;
    goto L_001da35c;
L_001da3f4:;
    r0 = 0x49u;
    goto L_001da35c;
L_001da3fc:;
    r0 = 0x4au;
    goto L_001da35c;
L_001da404:;
    r0 = 0x41u;
    goto L_001da35c;
L_001da40c:;
    r0 = 0x42u;
    goto L_001da35c;
L_001da414:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001da42c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001da4e8; }
    goto L_001da578;
L_001da42c:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001da484; }
    r0 = __h18_call_0029e41c(r0, r1, r2, r3);
    r3 = (r4) + (0x10u);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001da578;
L_001da484:;
    /* nop/hint */
    r0 = __h18_call_0029e3d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4bu, N, Z, C, V);
    r1 = r0;
    if (Z) { goto L_001da578; }
    r0 = r4;
    r0 = __h18_call_001d03a4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x594u));
    r1 = _cfg_rd16s(r0);
    (void)_cfg_sub_f(r1, 0xc8u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001da4d4; }
    r0 = __h18_call_002891c8(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x28u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001da4e0;
L_001da4d4:;
    r1 = (r0) + (0x6u);
    r0 = 0x28u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
L_001da4e0:;
    _cfg_wr32((r4 + 0x14u), r8);
    goto L_001da578;
L_001da4e8:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x594u));
    r0 = _cfg_rd16s(r0);
    (void)_cfg_sub_f(r0, 0xc8u, N, Z, C, V);
    if (N != V) { goto L_001da50c; }
    r1 = _cfg_rd8((r4 + 0x6u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001da53c; }
L_001da50c:;
    (void)_cfg_sub_f(r0, 0x17u, N, Z, C, V);
    if (Z) { goto L_001da520; }
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    if (Z) { goto L_001da530; }
    goto L_001da558;
L_001da520:;
    r0 = _cfg_rd8((r4 + 0x7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001da53c; }
    goto L_001da558;
L_001da530:;
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001da558; }
L_001da53c:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = 0x19u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r1 = (r4) + (0x10u);
    r0 = 0x15u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    goto L_001da578;
L_001da558:;
    r0 = 0xbdu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = 0x17u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r1 = (r4) + (0x10u);
    r0 = 0x62u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
L_001da578:;
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0033534c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001dabcc; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0027fbbc(r0, r1, r2, r3);
    r1 = 0x41a00000u;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_001dabcc; }
    s[0] = s[20];
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_00287298(r0, r1, r2, r3);
    s[0] = s[18];
    r0 = _cfg_rd32((r4 + 0x30u));
    goto L_001dabb0;
L_001da5bc:;
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0025a268(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001da5e4; }
    s[1] = s[17];
    s[0] = s[18];
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = 0x0u;
    r0 = __h18_call_0020fe84(r0, r1, r2, r3);
L_001da5e4:;
    r1 = 0x2u;
    r0 = 0x6u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001da62c; }
    r1 = 0x2u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001da62c; }
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001da65c; }
L_001da62c:;
    r0 = _cfg_rd32((r4 + 0x550u));
    r1 = 0x40c00000u;
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x38u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_001dabcc; }
    r0 = (r4) + (0x10u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r9);
    }
    _cfg_wr8((r4 + 0x55cu), r8);
    goto L_001dabcc;
L_001da65c:;
    r0 = _cfg_rd32((r4 + 0x550u));
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = __h18_call_0026394c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001da694; }
    r1 = _cfg_rd32((r4 + 0x560u));
    r0 = (r4) + ((r1 << 2u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r0 = __h18_call_00263910(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001da718; }
L_001da694:;
    r0 = _cfg_rd32((r4 + 0x550u));
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x3cu));
    r0 = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x38u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r5 = s[0];
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (N != V) { goto L_001da6d8; }
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001da6d8; }
    r1 = 0x8u;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
L_001da6d8:;
    (void)_cfg_sub_f(r5, 0xb4u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x56cu), r8); }
    if (Z) { r0 = _cfg_rd32((r4 + 0x568u)); }
    if (Z) { goto L_001da6fc; }
    r0 = (r5) - (0x100u);
    r0 = _cfg_sub_f(r0, 0x3fu, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x578u), r8); }
    if (Z) { r0 = _cfg_rd32((r4 + 0x574u)); }
    if (!Z) { goto L_001da704; }
L_001da6fc:;
    r0 = __h18_call_002b2cec(r0, r1, r2, r3);
    goto L_001dabcc;
L_001da704:;
    (void)_cfg_sub_f(r5, 0x144u, N, Z, C, V);
    if (Z) { goto L_001da72c; }
    r0 = (r5) - (0x100u);
    r0 = _cfg_sub_f(r0, 0x7fu, N, Z, C, V);
    if (!Z) { goto L_001dabcc; }
L_001da718:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r4) + (0x10u);
    r0 = (r0) + (0x1u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    goto L_001dabcc;
L_001da72c:;
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0029bb8c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001dabcc;
L_001da740:;
    r0 = _cfg_rd8((r4 + 0x55cu));
    r2 = 0xffu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001da778; }
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001da718;
L_001da778:;
    r1 = 0x14u;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0x14u;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001da718;
L_001da7a0:;
    /* nop/hint */
    r0 = __h18_call_00282d98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001dabcc; }
    r0 = __h18_call_0028d850(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e41c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002638fc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x30u));
    /* nop/hint */
    r0 = __h18_call_0029bb8c(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x56cu), r9);
    _cfg_wr8((r4 + 0x578u), r9);
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r1 + 0x594u));
    r0 = _cfg_rd16s(r0);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = _cfg_rd32((r1 + 0x594u));
    r0 = _cfg_rd8s((r0 + 0x2u));
    _cfg_wr32((r4 + 0x1cu), r0);
    r1 = _cfg_rd32((r1 + 0x594u));
    r0 = 0x0u;
L_001da80c:;
    r2 = (r0) + ((r0 << 3u));
    r2 = (r10) + ((r2 << 2u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_001da824; }
    _cfg_wr8((r4 + 0x9u), r0);
    goto L_001da830;
L_001da824:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (N != V) { goto L_001da80c; }
L_001da830:;
    r0 = r4;
    r0 = __h18_call_002fbfcc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x560u));
    r5 = (r4) + (0x560u);
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = (r4) + (0x10u);
    r0 = (r4) + ((r0 << 2u));
    _cfg_wr32((r0 + 0x34u), r9);
    r0 = _cfg_rd8((r4 + 0x9u));
    r0 = (r0) + ((r0 << 3u));
    r0 = (r10) + ((r0 << 2u));
    r0 = _cfg_rd8s((r0 + 0x5u));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = 0x3u;
    r0 = __h18_call_002b85bc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001dabcc;
L_001da890:;
    r0 = _cfg_rd32((r4 + 0x560u));
    r1 = 0x7u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001da968; }
    r0 = 0x1d9c90u;
    r0 = __h18_call_0029a2d0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x38u), r0);
L_001da8ac:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x10u), r0);
L_001da8b8:;
    r0 = _cfg_rd32((r4 + 0x560u));
    r5 = (r4) + (0x560u);
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001dabcc; }
    r0 = _cfg_rd32((r4 + 0x560u));
    r1 = 0x1u;
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x34u));
    r1 = _cfg_rd32(r0);
    r1 = (r1) & ~(0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r8);
    r0 = _cfg_rd8((r4 + 0x55cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001da97c; }
    r1 = 0x2u;
    r0 = r4;
    r0 = __h18_call_00263bb4(r0, r1, r2, r3);
    r0 = 0x78u;
    s[0] = s[18];
    _cfg_wr8((r4 + 0x554u), r8);
    _cfg_wr32((r4 + 0x558u), r0);
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = 0x1au;
    r0 = __h18_call_002a5a48(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001da718;
L_001da968:;
    r0 = 0x1da170u;
    r0 = __h18_call_0029a2d0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x34u), r0);
    /* nop/hint */
    goto L_001da8ac;
L_001da97c:;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00263bb4(r0, r1, r2, r3);
    s[0] = s[18];
    _cfg_wr8((r4 + 0x554u), r8);
    _cfg_wr32((r4 + 0x558u), r9);
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = 0x1au;
    r0 = __h18_call_002a5a48(r0, r1, r2, r3);
    r1 = 0x14u;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r1 = 0x14u;
    r0 = 0x1u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001da718;
L_001da9c4:;
    /* nop/hint */
    r0 = __h18_call_00282d98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001dabcc; }
    r0 = _cfg_rd8((r4 + 0x55cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001da9f0; }
    r0 = _cfg_rd32((r4 + 0x558u));
    (void)_cfg_sub_f(r0, 0x87u, N, Z, C, V);
    if (N != V) { goto L_001dabcc; }
L_001da9f0:;
    r1 = (r4) + (0x10u);
    r0 = 0x14u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    goto L_001dabcc;
L_001daa00:;
    r0 = _cfg_rd32(r11);
    r0 = _cfg_rd8((r0 + 0x9u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001daa6c; }
    r0 = (r0) + ((r0 << 3u));
    r0 = (r10) + ((r0 << 2u));
    r0 = (r0) + (0x6u);
L_001daa1c:;
    r2 = r0;
    r1 = 0x3ff040u;
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = sp;
    /* nop/hint */
    r0 = __h18_call_00263978(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = 0x18u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x5u;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = 0xbdu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002638fc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r9);
    /* nop/hint */
    goto L_001dabcc;
L_001daa6c:;
    /* nop/hint */
    r0 = __h18_call_002891c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001daa1c;
L_001daa80:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001dabcc; }
    r0 = (r4) + (0x10u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002cf2d8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001dabcc;
L_001daaac:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001dabcc; }
    r3 = (r4) + (0x10u);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001dabcc;
L_001daaf4:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_001dabcc; }
    r1 = 0x1u;
    r0 = 0x21u;
    r0 = __h18_call_0029c0fc(r0, r1, r2, r3);
    r0 = 0x10000a8u;
    _cfg_wr8((r4 + 0x55cu), r9);
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002638dc(r0, r1, r2, r3);
    r0 = 0x57u;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r2 = (r4) + (0x10u);
    r0 = 0x8u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = _cfg_rd8((r4 + 0x554u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dab70; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0029b0fc(r0, r1, r2, r3);
    s[1] = s[17];
    s[0] = s[20];
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = 0x13u;
    r0 = __h18_call_0020fe84(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x554u), r9);
L_001dab70:;
    r1 = 0xffu;
    r0 = 0x0u;
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x56cu), r9);
    _cfg_wr8((r4 + 0x578u), r9);
    _cfg_wr8((r4 + 0x584u), r9);
    r1 = 0x0u;
    r0 = r4;
    _cfg_wr8((r4 + 0x590u), r9);
    r0 = __h18_call_00263bb4(r0, r1, r2, r3);
    s[0] = s[20];
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = 0x13u;
    r0 = __h18_call_002a5a48(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r4 + 0x30u));
L_001dabb0:;
    r0 = __h18_call_0029bda8(r0, r1, r2, r3);
    goto L_001dabcc;
L_001dabb8:;
    /* nop/hint */
    r0 = __h18_call_00282d98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001dac7c; }
L_001dabcc:;
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00297920(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0x554u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dafa4; }
    r0 = _cfg_rd32((r4 + 0x558u));
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x158u);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    _cfg_wr32((r4 + 0x558u), r0);
    if (!Z && (N == V)) { goto L_001dac6c; }
    r0 = (r0) - (0x3cu);
    s[0] = r0;
    s[19] = 0x42200000u;
    s[1] = s[16];
    s[2] = s[19];
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = 0x3f19999au;
    r0 = __h18_call_0026e97c(r0, r1, r2, r3);
    s[3] = s[16];
    s[2] = s[0];
    s[1] = s[0];
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0026389c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[2] = s[19];
    s[1] = 0x3e99999au;
    r0 = (r0) - (0x3cu);
    s[0] = r0;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = 0x3dcccccdu;
    r0 = __h18_call_0026e97c(r0, r1, r2, r3);
    s[2] = s[0];
    s[1] = s[0];
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0026385c(r0, r1, r2, r3);
L_001dac6c:;
    r0 = _cfg_rd32((r4 + 0x558u));
    (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V);
    if (!Z) { goto L_001daf10; }
    goto L_001daefc;
L_001dac7c:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dac90; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x28u), r9);
L_001dac90:;
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001daca4; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x20u), r9);
L_001daca4:;
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dacb8; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x24u), r9);
L_001dacb8:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001daccc; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r9);
L_001daccc:;
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a7604(r0, r1, r2, r3);
    r6 = _cfg_rd32(r11);
    /* nop/hint */
    r0 = __h18_call_002a5058(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dad18; }
    r0 = __h18_call_00288990(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dad14; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001dad14:;
    _cfg_wr32((r6 + 0x30u), r9);
L_001dad18:;
    r5 = 0x0u;
L_001dad1c:;
    r7 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r7 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dad4c; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r7 + 0x34u));
    /* nop/hint */
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x34u), r9);
L_001dad4c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (N != V) { goto L_001dad1c; }
    r5 = 0x0u;
L_001dad5c:;
    r7 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r7 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dad8c; }
    r1 = _cfg_rd32((r6 + 0x550u));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { r0 = __h18_call_0029c56c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r7 + 0x3cu));
    /* nop/hint */
    r0 = __h18_call_002637b4(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x3cu), r9);
L_001dad8c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_001dad5c; }
    r0 = __h18_call_002a7bd4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00291be8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00291a5c(r0, r1, r2, r3);
    r5 = 0x0u;
L_001dadb8:;
    r0 = (r5) + ((r5 << 1u));
    r7 = (r6) + ((r0 << 2u));
    r8 = (r7) + (0x400u);
    r0 = _cfg_rd32((r7 + 0x568u));
    r8 = (r8) + (0x168u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001daddc; }
    r0 = __h18_call_002c2430(r0, r1, r2, r3);
    _cfg_wr32(r8, r9);
L_001daddc:;
    r0 = _cfg_rd32((r7 + 0x564u));
    r8 = (r7) + (0x400u);
    r8 = (r8) + (0x164u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dadf8; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r8, r9);
L_001dadf8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001dadb8; }
    r0 = 0x1u;
    r0 = __h18_call_002a7540(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dae78; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r1;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r0 = 0xfu;
    /* nop/hint */
    r0 = __h18_call_0029c650(r0, r1, r2, r3);
    r4 = _cfg_rd32(r11);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001dae60; }
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
L_001dae60:;
    r0 = 0x0u;
    r0 = __h18_call_002e28d4(r0, r1, r2, r3);
    sp = (sp) + (0x8cu);
    r0 = (~(0x0u));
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
L_001dae78:;
    /* nop/hint */
    r0 = __h18_call_00208a70(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x9u));
    r0 = (r0) + ((r0 << 3u));
    r1 = (r10) + ((r0 << 2u));
    r0 = _cfg_rd16s(r1);
    (void)_cfg_sub_f(r0, 0xc8u, N, Z, C, V);
    if (N != V) { goto L_001daeb8; }
    r1 = (r0) - (0xc8u);
    _cfg_wr16(sp, r1);
    r0 = 0x5u;
    _cfg_wr16((sp + 0x2u), r0);
    r2 = 0x4u;
    r1 = sp;
    r0 = 0xeu;
    goto L_001daed0;
L_001daeb8:;
    r2 = _cfg_rd8s((r1 + 0x3u));
    r1 = _cfg_rd8s((r1 + 0x2u));
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x6u;
L_001daed0:;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    goto L_001dae60;
L_001daefc:;
    r0 = 0x10001fcu;
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x584u), r8);
    r0 = _cfg_rd32((r4 + 0x580u));
    r0 = __h18_call_002b2cec(r0, r1, r2, r3);
L_001daf10:;
    r0 = _cfg_rd32((r4 + 0x558u));
    (void)_cfg_sub_f(r0, 0x7bu, N, Z, C, V);
    if (!Z) { goto L_001daf30; }
    r0 = 0x10000a9u;
    r0 = __h18_call_002bf9e8(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x590u), r8);
    r0 = _cfg_rd32((r4 + 0x58cu));
    r0 = __h18_call_002b2cec(r0, r1, r2, r3);
L_001daf30:;
    r0 = _cfg_rd32((r4 + 0x558u));
    (void)_cfg_sub_f(r0, 0x87u, N, Z, C, V);
    if (!Z) { goto L_001daf60; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0029b0fc(r0, r1, r2, r3);
    s[0] = s[18];
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = 0x1au;
    r0 = __h18_call_002a5a48(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0029bda8(r0, r1, r2, r3);
L_001daf60:;
    r0 = _cfg_rd32((r4 + 0x558u));
    (void)_cfg_sub_f(r0, 0x88u, N, Z, C, V);
    if (N != V) { goto L_001dafa4; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0025a268(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001dafa4; }
    s[1] = s[17];
    s[0] = s[18];
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = 0x0u;
    r0 = __h18_call_0020fe84(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = r4;
    r0 = __h18_call_00263bb4(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x554u), r9);
L_001dafa4:;
    sp = (sp) + (0x8cu);
    r0 = 0x0u;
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
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

#if 0
// Partial semantic draft retained for future reconstruction; deliberately not compiled.

void Ui_TerminalSceneRender_Draft(TerminalSceneWork* work, void* camera_ctx) {
    (void)camera_ctx;
    if (work == nullptr) {
        return;
    }

    // Terminal Room 3D Scene Controller:
    // 1. Coordinates 3D terminal portal vortex animation ("terminal/terminal2.bam").
    // 2. Evaluates stereoscopic camera paths ("terminal/terminal.bccam").
    // 3. Displays fast-travel list of unlocked Tokyo districts (Shinjuku, Shibuya, Ikebukuro, Ginza).
    work->portal_rotation_angle += 0.05f;
}

#endif

} // namespace smt4::ui
