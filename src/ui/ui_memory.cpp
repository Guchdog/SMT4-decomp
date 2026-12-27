#include "ui/ui_memory.h"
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


extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_0020fe74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0020fe74"); // 0x0020fe74
extern "C" u32 __h18_call_0023c22c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023c22c"); // 0x0023c22c
extern "C" u32 __h18_call_0023c274(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023c274"); // 0x0023c274
extern "C" u32 __h18_call_0023c2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023c2b0"); // 0x0023c2b0
extern "C" u32 __h18_call_0023c318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023c318"); // 0x0023c318
extern "C" u32 __h18_call_0023c3a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023c3a8"); // 0x0023c3a8
extern "C" u32 __h18_call_0023c4c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023c4c4"); // 0x0023c4c4
extern "C" u32 __h18_call_0023c584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023c584"); // 0x0023c584
extern "C" u32 __h18_call_0023c6c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023c6c0"); // 0x0023c6c0
extern "C" u32 __h18_call_0023c71c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023c71c"); // 0x0023c71c
extern "C" u32 __h18_call_0023c748(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023c748"); // 0x0023c748
extern "C" u32 __h18_call_0023c794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023c794"); // 0x0023c794
extern "C" u32 __h18_call_0023c7e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023c7e0"); // 0x0023c7e0
extern "C" u32 __h18_call_0023c840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023c840"); // 0x0023c840
extern "C" u32 __h18_call_0023c85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023c85c"); // 0x0023c85c
extern "C" u32 __h18_call_0023ce64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023ce64"); // 0x0023ce64
extern "C" u32 __h18_call_0023cfec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023cfec"); // 0x0023cfec
extern "C" u32 __h18_call_0023eb7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023eb7c"); // 0x0023eb7c
extern "C" u32 __h18_call_0023f640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023f640"); // 0x0023f640
extern "C" u32 __h18_call_002406ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002406ac"); // 0x002406ac
extern "C" u32 __h18_call_0024511c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024511c"); // 0x0024511c
extern "C" u32 __h18_call_00245198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245198"); // 0x00245198
extern "C" u32 __h18_call_00245394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245394"); // 0x00245394
extern "C" u32 __h18_call_002453e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002453e4"); // 0x002453e4
extern "C" u32 __h18_call_00246e5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00246e5c"); // 0x00246e5c
extern "C" u32 __h18_call_00248728(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00248728"); // 0x00248728
extern "C" u32 __h18_call_00250800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250800"); // 0x00250800
extern "C" u32 __h18_call_00256b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256b04"); // 0x00256b04
extern "C" u32 __h18_call_00256b80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256b80"); // 0x00256b80
extern "C" u32 __h18_call_00263910(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_CheckState"); // 0x00263910
extern "C" u32 __h18_call_0026c120(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0026c120"); // 0x0026c120
extern "C" u32 __h18_call_0027de38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027de38"); // 0x0027de38
extern "C" u32 __h18_call_0027e1a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027e1a0"); // 0x0027e1a0
extern "C" u32 __h18_call_0027e854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027e854"); // 0x0027e854
extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00295eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295eac"); // 0x00295eac
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_0029c68c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c68c"); // 0x0029c68c
extern "C" u32 __h18_call_0029c6dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c6dc"); // 0x0029c6dc
extern "C" u32 __h18_call_0029cee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cee4"); // 0x0029cee4
extern "C" u32 __h18_call_0029e8e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8e8"); // 0x0029e8e8
extern "C" u32 __h18_call_002a0f50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0f50"); // 0x002a0f50
extern "C" u32 __h18_call_002b6e40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b6e40"); // 0x002b6e40
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002bf9e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf9e4"); // 0x002bf9e4
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002d8da8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d8da8"); // 0x002d8da8
extern "C" u32 __h18_call_002e10a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e10a4"); // 0x002e10a4
extern "C" u32 __h18_call_00336974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00336974"); // 0x00336974
extern "C" u32 __h18_call_00338294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00338294"); // 0x00338294
extern "C" u32 __h18_call_00338938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00338938"); // 0x00338938
extern "C" u32 __h18_call_0034417c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0034417c"); // 0x0034417c
extern "C" u32 __h18_call_00344390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00344390"); // 0x00344390
extern "C" u32 __h18_call_00344830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00344830"); // 0x00344830
extern "C" u32 __h18_call_00344f2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00344f2c"); // 0x00344f2c
extern "C" u32 __h18_call_00394938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00394938"); // 0x00394938
extern "C" u32 __h18_call_00394968(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00394968"); // 0x00394968
extern "C" u32 __h18_call_00394dd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00394dd8"); // 0x00394dd8
extern "C" u32 __h18_call_003ade84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ade84"); // 0x003ade84
extern "C" u32 __h18_call_003ae328(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ae328"); // 0x003ae328
extern "C" u32 __h18_call_003ae638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003ae638"); // 0x003ae638
extern "C" u32 __h18_call_003ae794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ae794"); // 0x003ae794
extern "C" u32 __h18_call_003af184(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003af184"); // 0x003af184
extern "C" u32 __h18_call_003bcfd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bcfd8"); // 0x003bcfd8
extern "C" u32 __h18_call_003bf7d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bf7d0"); // 0x003bf7d0
extern "C" u32 __h18_call_003c0234(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c0234"); // 0x003c0234
extern "C" u32 __h18_call_003c03a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c03a4"); // 0x003c03a4
extern "C" u32 __h18_call_003c0460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c0460"); // 0x003c0460
extern "C" u32 __h18_call_003c05b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c05b8"); // 0x003c05b8
extern "C" u32 __h18_call_003c0644(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c0644"); // 0x003c0644
extern "C" u32 __h18_call_003c0f98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c0f98"); // 0x003c0f98
extern "C" u32 __h18_call_003c163c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003c163c"); // 0x003c163c
extern "C" u32 __h18_call_003c16c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003c16c4"); // 0x003c16c4
extern "C" u32 __h18_call_003c1c54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003c1c54"); // 0x003c1c54
extern "C" u32 __h18_call_003d0590(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003d0590"); // 0x003d0590
extern "C" u32 __h18_call_003d15b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003d15b4"); // 0x003d15b4
extern "C" u32 __h18_call_003d664c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d664c"); // 0x003d664c
extern "C" u32 __h18_call_003d6870(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003d6870"); // 0x003d6870
extern "C" u32 __h18_call_003d701c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d701c"); // 0x003d701c
extern "C" u32 __h18_call_003d71c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d71c4"); // 0x003d71c4
extern "C" u32 __h18_call_003d7238(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d7238"); // 0x003d7238
extern "C" u32 __h18_call_003d88cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d88cc"); // 0x003d88cc
extern "C" u32 __h18_call_003d9a94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003d9a94"); // 0x003d9a94
extern "C" u32 __h18_call_003d9d24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d9d24"); // 0x003d9d24
extern "C" u32 __h18_call_003d9dcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d9dcc"); // 0x003d9dcc
extern "C" u32 __h18_call_003da1a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003da1a0"); // 0x003da1a0
extern "C" u32 __h18_call_003dd378(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003dd378"); // 0x003dd378
extern "C" u32 __h18_call_003de984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003de984"); // 0x003de984


namespace smt4::ui {

// DECOMP_FUNC(0x00345194, 7068)
extern "C" u32 __h18_lift_00345194(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Ui_MemoryArenaAllocate");
extern "C" u32 __h18_lift_00345194(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 40u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x30u);
    r0 = _cfg_rd32((sp + 0x38u));
    r6 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00346d10; }
L_003451b0:;
    r0 = _cfg_rd8s((r6 + 0x4u));
    r8 = _cfg_rd32((r6 + 0xcu));
    (void)_cfg_sub_f(r0, 0x21u, N, Z, C, V);
    if (Z) { goto L_003451e0; }
    if (N == V) { goto L_003451d4; }
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V); }
    if (!Z) { goto L_003451f8; }
    goto L_003451e0;
L_003451d4:;
    (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2bu, N, Z, C, V); }
    if (!Z) { goto L_003451f8; }
L_003451e0:;
    r1 = _cfg_rd32((r6 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003451f8; }
    r1 = _cfg_rd32((r1 + 0x54u));
    _cfg_logic_f((r1) & (0x7u), N, Z);
    if (!Z) { goto L_00346d04; }
L_003451f8:;
    r1 = _cfg_rd16s(r6);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00345214; }
    r0 = (r1) - (0x1u);
    _cfg_wr16(r6, r0);
    r6 = r8;
    goto L_00346d08;
L_00345214:;
    r1 = _cfg_rd16s((r6 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00346cbc; }
    r1 = _cfg_rd8((r6 + 0x5u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_00346d04; }
    (void)_cfg_sub_f(r0, 0x35u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0034530c; case 1u: goto L_003453cc; case 2u: goto L_003453e4; case 3u: goto L_0034549c; case 4u: goto L_003454f8; case 5u: goto L_0034559c; case 6u: goto L_00345658; case 7u: goto L_00345690; case 8u: goto L_003456a8; case 9u: goto L_00345738; case 10u: goto L_00346c94; case 11u: goto L_00345780; case 12u: goto L_00345824; case 13u: goto L_003458ec; case 14u: goto L_0034594c; case 15u: goto L_003459dc; case 16u: goto L_00345bbc; case 17u: goto L_00345c1c; case 18u: goto L_00345c64; case 19u: goto L_00345c64; case 20u: goto L_00345d34; case 21u: goto L_00345db8; case 22u: goto L_00345dd0; case 23u: goto L_00345f2c; case 24u: goto L_00345f48; case 25u: goto L_00345f98; case 26u: goto L_00345fb0; case 27u: goto L_0034608c; case 28u: goto L_003460ac; case 29u: goto L_003460e8; case 30u: goto L_00346218; case 31u: goto L_00346c94; case 32u: goto L_00346298; case 33u: goto L_003462b4; case 34u: goto L_003462b4; case 35u: goto L_0034635c; case 36u: goto L_00346374; case 37u: goto L_003463b0; case 38u: goto L_00346498; case 39u: goto L_0034658c; case 40u: goto L_003466d4; case 41u: goto L_00346730; case 42u: goto L_00346748; case 43u: goto L_00346850; case 44u: goto L_00346870; case 45u: goto L_00346894; case 46u: goto L_00346918; case 47u: goto L_00346aac; case 48u: goto L_00346b54; case 49u: goto L_00346b8c; case 50u: goto L_00346bf8; case 51u: goto L_00346c3c; case 52u: goto L_00346c88; default: break; } }
    goto L_00346c94;
L_0034530c:;
    r0 = _cfg_rd32((r6 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034534c; }
    r0 = _cfg_rd32((r6 + 0x40u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00345334; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003453a0; }
L_00345334:;
    r0 = 0x4342c8u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x634u));
    r1 = (r1) & ~(0x8000000u);
    _cfg_wr32((r0 + 0x634u), r1);
    goto L_00346490;
L_0034534c:;
    r1 = _cfg_rd32((r6 + 0x28u));
    r0 = _cfg_rd16s((r6 + 0x4au));
    s[0] = 0x0u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x435d18u;
    s[1] = s[0];
    r3 = _cfg_rd16s((r6 + 0x48u));
    r2 = _cfg_rd16s((r6 + 0x26u));
    r1 = _cfg_rd16s((r6 + 0x24u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023c85c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00346c94; }
    r2 = _cfg_rd32((r6 + 0x2cu));
    _cfg_wr32((r6 + 0x40u), r0);
    r1 = 0x1u;
    r0 = (r2) + (0x1u);
    _cfg_wr16((r6 + 0x2u), r1);
    _cfg_wr32((r6 + 0x2cu), r0);
    goto L_00346c94;
L_003453a0:;
    r0 = _cfg_rd8((r6 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00345630; }
    r0 = 0x4342c8u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x634u));
    r1 = (r1) | (0x8000000u);
    _cfg_wr32((r0 + 0x634u), r1);
    goto L_00345630;
L_003453c4:;
    _cfg_wr16((r6 + 0x2u), r0);
    goto L_00346c94;
L_003453cc:;
    r0 = _cfg_rd32((sp + 0x38u));
    r1 = r6;
    r0 = __h18_call_00344390(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_003453e4:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd16s((r1 + 0x62u));
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00346c94; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_00346c94; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    r1 = _cfg_rd16s((r0 + 0x6eu));
    r0 = _cfg_rd32((r6 + 0x28u));
    if (!Z) { r1 = 0x4u; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r3 = 0x0u; }
    if (Z) { goto L_00345454; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r3 = 0x1u; }
    if (Z) { goto L_00345454; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r3 = 0x0u; }
    if (Z) { goto L_00345478; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r3 = 0x1u; }
    if (Z) { goto L_00345478; }
    goto L_00346c94;
L_00345454:;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = 0x439ca8u;
    r2 = _cfg_rd32((r6 + 0x4cu));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003ade84(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00345478:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = 0x439ca8u;
    r2 = _cfg_rd32((r6 + 0x4cu));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003ade84(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_0034549c:;
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x3000u);
    r1 = _cfg_rd32((r0 + 0x28u));
    _cfg_logic_f((r1) & (0x8000u), N, Z);
    if (!Z) { r1 = (r1) & ~(0x8000u); }
    if (!Z) { _cfg_wr32((r0 + 0x28u), r1); }
    if (!Z) { goto L_00346c94; }
    r1 = (r1) | (0x2u);
    _cfg_wr32((r0 + 0x28u), r1);
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x59cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00346c94; }
    r0 = _cfg_rd32((r0 + 0x594u));
    r1 = _cfg_rd32((r6 + 0x8u));
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_00394dd8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_003454f8:;
    r0 = _cfg_rd32((r6 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00346c94; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r6 + 0x20u));
    r3 = _cfg_rd8s((r6 + 0x21u));
    r1 = _cfg_rd8s((r6 + 0x22u));
    s[2] = r2;
    s[0] = 0x3f000000u;
    s[3] = r3;
    s[4] = r1;
    s[1] = 0x3c23d70au;
    r4 = _cfg_rd32((r6 + 0x4cu));
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[2] = s[0];
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[4] = s[0];
    r12 = _cfg_rd32((r6 + 0x28u));
    r1 = (r12) - (r4);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[5]) * _cfg_f32(s[1])));
    s[5] = s[0];
    s[4] = _cfg_u32(_cfg_f32(s[4]) - (_cfg_f32(s[3]) * _cfg_f32(s[1])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - (_cfg_f32(s[6]) * _cfg_f32(s[1])));
    s[1] = r1;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    s[0] = s[3];
    r0 = __h18_call_0023c840(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4cu));
    r1 = _cfg_rd32((r6 + 0x28u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    _cfg_wr32((r6 + 0x4cu), r0);
    if (Z || (N != V)) { goto L_00346c94; }
    goto L_00345630;
L_0034559c:;
    r0 = _cfg_rd32((r6 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00346c94; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x28u));
    r2 = _cfg_rd32((r6 + 0x4cu));
    r4 = r0;
    r0 = 0x4398d4u;
    r1 = (r1) - (r2);
    s[0] = r1;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = _cfg_rd16s((r0 + 0x8cu));
    r0 = __h18_call_002e10a4(r0, r1, r2, r3);
    s[3] = 0x3f000000u;
    s[1] = _cfg_rd32((r0 + 0xb8u));
    s[0] = _cfg_rd32((r0 + 0xbcu));
    s[2] = _cfg_rd32((r0 + 0xc0u));
    s[6] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[7] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r0 = r4;
    s[5] = _cfg_u32(_cfg_f32(s[6]) / _cfg_f32(s[16]));
    s[5] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[0] = s[5];
    s[4] = _cfg_u32(_cfg_f32(s[7]) / _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    r0 = __h18_call_0023c840(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r6 + 0x4cu), r0);
    r1 = _cfg_rd32((r6 + 0x28u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_00346c94; }
L_00345630:;
    r0 = 0x1u;
    goto L_003453c4;
L_00345658:;
    r0 = _cfg_rd32((r6 + 0x18u));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_00346c94; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    r1 = _cfg_rd16s((r0 + 0x6eu));
    r2 = _cfg_rd32((r6 + 0x28u));
    if (!Z) { r1 = 0x4u; }
L_00345678:;
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003af184(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00345690:;
    r0 = _cfg_rd32((sp + 0x38u));
    r1 = r6;
    r0 = __h18_call_00344f2c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_003456a8:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd16s((r1 + 0x62u));
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00346c94; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_00346c94; }
    _cfg_logic_f((r1) & (0xau), N, Z);
    if (Z) { goto L_00346c94; }
    _cfg_logic_f((r1) & (0x20u), N, Z);
    r1 = _cfg_rd16s((r0 + 0x6eu));
    r0 = _cfg_rd32((r6 + 0x28u));
    if (!Z) { r1 = 0x4u; }
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { r2 = 0xbu; }
    if (!Z) { goto L_00345678; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { r2 = 0xcu; }
    if (!Z) { goto L_00345678; }
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { r2 = 0xau; }
    if (!Z) { goto L_00345678; }
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (!Z) { r2 = 0xdu; }
    if (!Z) { goto L_00345678; }
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (!Z) { r2 = 0xeu; }
    if (!Z) { goto L_00345678; }
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (!Z) { r2 = 0x16u; }
    if (!Z) { goto L_00345678; }
    goto L_00346c94;
L_00345738:;
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = 0x0u;
    r2 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16s((r0 + 0x62u)); }
    r0 = _cfg_rd32((r6 + 0x28u));
    r3 = _cfg_rd32((r6 + 0x4cu));
    s[0] = 0x0u;
    if (!Z) { r2 = r1; }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r0 = 0x435d18u;
    s[1] = s[0];
    r3 = 0x4u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023c85c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00345780:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16s((r6 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003457c4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003457f0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00345630; }
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002453e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00346490; }
    goto L_00345630;
L_003457c4:;
    r0 = _cfg_rd32((r6 + 0x4cu));
    r1 = 0x0u;
    r0 = (r0) & (0xffu);
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd32((r6 + 0x28u));
    r2 = _cfg_rd16s((r6 + 0x26u));
    r0 = r4;
    r0 = __h18_call_0024511c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    goto L_0034581c;
L_003457f0:;
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_00245198(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00345630; }
    r2 = _cfg_rd32((r6 + 0x28u));
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_00245394(r0, r1, r2, r3);
    r0 = 0x2u;
L_0034581c:;
    _cfg_wr16((r6 + 0x24u), r0);
    goto L_00345630;
L_00345824:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd8s((r6 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00345870; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0034589c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003458b8; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00345630; }
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_002453e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00346490; }
    goto L_00345630;
L_00345870:;
    r0 = _cfg_rd32((r6 + 0x4cu));
    r1 = 0x1u;
    r0 = (r0) & (0xffu);
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd32((r6 + 0x28u));
    r2 = _cfg_rd16s((r6 + 0x26u));
    r0 = r4;
    r0 = __h18_call_0024511c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    goto L_003458e4;
L_0034589c:;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00245198(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (!Z) { _cfg_wr8((r6 + 0x20u), r0); }
    if (Z) { goto L_00345630; }
L_003458b8:;
    r0 = _cfg_rd32((r6 + 0x50u));
    r1 = _cfg_rd32((r6 + 0x2cu));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((r6 + 0x50u), r0);
    if (!C) { goto L_00345630; }
    r2 = _cfg_rd16s((r6 + 0x24u));
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00245394(r0, r1, r2, r3);
    r0 = 0x3u;
L_003458e4:;
    _cfg_wr8((r6 + 0x20u), r0);
    goto L_00345630;
L_003458ec:;
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x2000u);
    r0 = _cfg_add_f(r0, 0x460u, N, Z, C, V);
    if (Z) { goto L_00346c94; }
    r2 = 0x3884u;
    r1 = 0x0u;
    r3 = (r2) + (0x4u);
    _cfg_wr32((r2 + r0), r1);
    _cfg_wr32((r3 + r0), r1);
    r3 = _cfg_rd32((r6 + 0x30u));
    r2 = (r0) + (0x3800u);
    r1 = (r0) + (0x3000u);
    _cfg_wr32((r2 + 0x8cu), r3);
    r3 = _cfg_rd32((r6 + 0x28u));
    r1 = (r1) + (0x890u);
    r0 = (r0) + (0x3800u);
    _cfg_wr32(r1, r3);
    r3 = _cfg_rd32((r2 + 0x8cu));
    r0 = (r0) + (0x98u);
    _cfg_wr32((r2 + 0x94u), r3);
    r1 = _cfg_rd32(r1);
    _cfg_wr32(r0, r1);
    goto L_00346c94;
L_0034594c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x140u), N, Z);
    if (!Z) { goto L_003459fc; }
    r0 = _cfg_rd16s((r6 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00345980; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00345bb4; }
    goto L_003459bc;
L_00345980:;
    r0 = _cfg_rd32((r6 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003459a0; }
    r1 = _cfg_rd32((r6 + 0x18u));
    r0 = __h18_call_003c0644(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003459ac;
L_003459a0:;
    r0 = _cfg_rd32((r6 + 0x4cu));
    r1 = 0x1u;
    r0 = __h18_call_0027de38(r0, r1, r2, r3);
L_003459ac:;
    r0 = _cfg_rd16((r6 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r6 + 0x24u), r0);
    goto L_00345bb4;
L_003459bc:;
    /* nop/hint */
    r0 = __h18_call_002b6e40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00345bb4; }
    goto L_003459fc;
L_003459d4:;
    _cfg_wr16((r6 + 0x2u), r1);
    goto L_00346c94;
L_003459dc:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r9 = r0;
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x140u), N, Z);
    if (Z) { goto L_00345a04; }
L_003459fc:;
    r1 = 0x0u;
    goto L_003459d4;
L_00345a04:;
    r0 = _cfg_rd16s((r6 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00345a1c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00345bb4; }
    goto L_00345ba0;
L_00345a1c:;
    r0 = 0x43427cu;
    r4 = 0x0u;
    r7 = r4;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003d0590(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    r10 = r0;
    r5 = 0x0u;
    r11 = 0x1u;
    if (Z) { goto L_00345a80; }
    r0 = _cfg_rd32((r6 + 0x28u));
    r0 = __h18_call_0023c7e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r10, 0x1u, N, Z, C, V); }
    if (Z) { goto L_00346c94; }
    (void)_cfg_sub_f(r10, 0x2u, N, Z, C, V);
    if (Z) { goto L_00345ac0; }
    (void)_cfg_sub_f(r10, 0x3u, N, Z, C, V);
    if (Z) { goto L_00345ad0; }
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00345ae8; }
L_00345a74:;
    r4 = r1; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_00345adc; }
    goto L_00345ae8;
L_00345a80:;
    r5 = 0x43427cu;
    r4 = 0x25u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_003d15b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = _cfg_rd32(r5);
    if (Z || (N != V)) { r7 = 0x1u; }
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x20u));
    r2 = r10;
    r1 = _cfg_rd16s((r0 + 0x6eu));
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0023c794(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00345b88;
L_00345ac0:;
    r1 = _cfg_rd16((r0 + 0x6u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00345adc; }
    goto L_00345a74;
L_00345ad0:;
    r1 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00345a74; }
L_00345adc:;
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r4 = r1; }
L_00345ae8:;
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r5 = _cfg_rd32((r6 + 0x18u)); }
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { r5 = _cfg_rd32((r6 + 0x18u)); }
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_00345b70; }
    r1 = _cfg_rd32((r6 + 0x18u));
    r9 = (r9) + (0x1fc0u);
    r0 = 0x0u;
    r2 = _cfg_rd32(r9);
    r3 = _cfg_rd16s((r1 + 0x6eu));
L_00345b18:;
    r1 = (r0) + ((r0 << 4u));
    r1 = (r1) + ((r0 << 6u));
    r1 = (r2) + ((r1 << 3u));
    r12 = _cfg_rd16s((r1 + 0x6eu));
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (Z) { goto L_00345b54; }
    r12 = _cfg_rd32(r1);
    _cfg_logic_f((r12) & (0x1u), N, Z);
    if (Z) { goto L_00345b68; }
    _cfg_logic_f((r12) & (0x40u), N, Z);
    if (!Z) { goto L_00345b68; }
    r1 = (r1) + (0x100u);
    r1 = _cfg_rd16((r1 + 0xc6u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (Z) { goto L_00345b68; }
L_00345b54:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00345b18; }
    r4 = 0x21u;
    goto L_00345b88;
L_00345b68:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_00345b88; }
L_00345b70:;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_003c0644(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00345b94;
L_00345b88:;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0027de38(r0, r1, r2, r3);
L_00345b94:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00346c94; }
    goto L_003459ac;
L_00345ba0:;
    /* nop/hint */
    r0 = __h18_call_002b6e40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003459fc; }
L_00345bb4:;
    r1 = 0x1u;
    goto L_003459d4;
L_00345bbc:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x140u), N, Z);
    if (!Z) { goto L_003459fc; }
    r0 = _cfg_rd16s((r6 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00345c00; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00345bb4; }
    r0 = __h18_call_002b6e40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00345bb4; }
    goto L_003459fc;
L_00345c00:;
    r0 = _cfg_rd32((r6 + 0x28u));
    r1 = _cfg_rd32((r6 + 0x4cu));
    r2 = 0x1u;
    r0 = __h18_call_003c05b8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003459ac;
L_00345c1c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0x44a0u;
    r1 = _cfg_rd32((r1 + r0));
    _cfg_logic_f((r1) & (0x140u), N, Z);
    if (!Z) { goto L_00346490; }
    r1 = _cfg_rd32((r6 + 0x28u));
    r0 = (r0) + (0x1fc0u);
    r0 = _cfg_rd32(r0);
    r2 = (r1) + ((r1 << 4u));
    r1 = (r2) + ((r1 << 6u));
    r2 = 0x1u;
    r0 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r6 + 0x4cu));
    r0 = __h18_call_003c0460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00345c64:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd16s((r0 + 0x62u));
    r0 = r4;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00346c94; }
    r1 = _cfg_rd8s((r6 + 0x4u));
    (void)_cfg_sub_f(r1, 0x12u, N, Z, C, V);
    if (Z) { goto L_00345ca4; }
    (void)_cfg_sub_f(r1, 0x13u, N, Z, C, V);
    if (Z) { goto L_00345da4; }
    goto L_00346c94;
L_00345ca4:;
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (Z) { goto L_00345cec; }
    r0 = r4;
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd32((r6 + 0x4cu));
    if (Z) { goto L_00345cd8; }
    r0 = __h18_call_003c163c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00345cd8:;
    /* nop/hint */
    r0 = __h18_call_003c1c54(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00345cec:;
    _cfg_logic_f((r1) & (0x20u), N, Z);
    r1 = _cfg_rd16s((r0 + 0x6eu));
    r0 = 0x439ca8u;
    if (!Z) { r1 = 0x4u; }
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003ae328(r0, r1, r2, r3);
    r0 = _cfg_rd16((r6 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00346c94; }
    r0 = 0x4342c8u;
    s[0] = 0x3f000000u;
    s[2] = 0x41200000u;
    s[1] = s[0];
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003d701c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00345d34:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd16s((r1 + 0x62u));
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_00346c94; }
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x110u), N, Z);
    if (Z) { goto L_00345da4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r7 = (r0) + (0x1c00u);
    r4 = 0x0u;
    r7 = (r7) + (0x298u);
L_00345d70:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00345d94; }
    r1 = _cfg_rd32(r7);
    r2 = (r0) + ((r0 << 2u));
    r0 = (r2) + ((r0 << 6u));
    r0 = (r1) + ((r0 << 2u));
    r0 = __h18_call_0027e854(r0, r1, r2, r3);
L_00345d94:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x32u, N, Z, C, V);
    if (N != V) { goto L_00345d70; }
    goto L_00346c94;
L_00345da4:;
    r0 = _cfg_rd32((r6 + 0x14u));
    r0 = __h18_call_0027e854(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00345db8:;
    r0 = _cfg_rd32((sp + 0x38u));
    r1 = r6;
    r0 = __h18_call_00344830(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00345dd0:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((r6 + 0x28u));
    r9 = 0x4342c8u;
    r1 = _cfg_rd16((r6 + 0x26u));
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = _cfg_rd32(r9);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x1u; }
    r1 = _cfg_rd32((r0 + 0x760u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00345e5c; }
    r2 = 0x0u;
    r1 = r4;
    r0 = __h18_call_00256b80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00345e5c; }
    r0 = 0x44a0u;
    r0 = _cfg_rd32((r0 + r4));
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    if (Z) { goto L_00345e50; }
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_003d7238(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00345e5c; }
L_00345e50:;
    r1 = _cfg_rd32((r6 + 0x8u));
    r0 = 0x0u;
    r0 = __h18_call_00256b04(r0, r1, r2, r3);
L_00345e5c:;
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { goto L_00345ec8; }
    r0 = (r4) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r3 = 0x1u;
    r2 = _cfg_rd32(r0);
    r5 = 0x0u;
    r2 = (r2) | (0x80u);
    _cfg_wr32(r0, r2);
    _cfg_wr32(sp, r3);
    r1 = _cfg_rd32((r6 + 0x8u));
    r2 = (~(0x0u));
    r0 = r3;
    r0 = __h18_call_0023c748(r0, r1, r2, r3);
    r4 = (r4) + (0x4400u);
    r4 = (r4) + (0xa4u);
    r0 = _cfg_rd32(r4);
    r0 = (r0) & (0x2u);
    r0 = (r0) | (r5); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00346c94; }
    r1 = _cfg_rd32((r6 + 0x8u));
    r0 = 0x0u;
    r0 = __h18_call_0023c71c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00345ec8:;
    r0 = r4;
    r0 = __h18_call_00336974(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r6 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = (~(0x0u)); }
    if (Z) { goto L_00345f08; }
    r4 = (r4) + (0x4400u);
    r4 = (r4) + (0xa4u);
    r1 = _cfg_rd32(r4);
    r1 = (r1) & (0x2u);
    r0 = r1; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00345f08; }
    r1 = _cfg_rd32((r6 + 0x8u));
    r0 = 0x0u;
    r0 = __h18_call_0023c71c(r0, r1, r2, r3);
L_00345f08:;
    r3 = 0x1u;
    _cfg_wr32(sp, r5);
    r1 = _cfg_rd32((r6 + 0x8u));
    r2 = r7;
    r0 = r3;
    r0 = __h18_call_0023c748(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00345f2c:;
    r0 = 0x4342c8u;
    r1 = _cfg_rd32((r6 + 0x28u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003d664c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00345f48:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r6 + 0x24u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00345f6c; }
    r1 = r0;
    r0 = 0x4342c8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003d6870(r0, r1, r2, r3);
L_00345f6c:;
    r0 = _cfg_rd16((r6 + 0x26u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00346c94; }
    r0 = 0x4342c8u;
    r2 = _cfg_rd32((r6 + 0x28u));
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003d88cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00345f98:;
    r0 = 0x4342c8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003d71c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00345fb0:;
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034603c; }
L_00345fc0:;
    r2 = _cfg_rd8s((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_00345ff4; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00346008; }
    (void)_cfg_sub_f(r2, 0x7u, N, Z, C, V);
    if (Z) { goto L_0034601c; }
    goto L_00346034;
L_00345ff4:;
    r0 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (Z) { goto L_00345630; }
    goto L_00346034;
L_00346008:;
    r0 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (Z) { goto L_00345630; }
    goto L_00346034;
L_0034601c:;
    r2 = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x28u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_00345630; }
L_00346034:;
    r0 = r1; _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00345fc0; }
L_0034603c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x2f00u);
    r0 = _cfg_rd8s((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00345630; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0023f640(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r3 = r0;
    r2 = 0x0u;
    r1 = _cfg_rd32((r6 + 0x8u));
    r0 = r2;
    r0 = __h18_call_0023c6c0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346490;
L_0034608c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x2c00u);
    r0 = (r0) + (0x304u);
    r1 = _cfg_rd8(r0);
    r1 = (r1) - (0x1u);
    _cfg_wr8(r0, r1);
    goto L_00346c94;
L_003460ac:;
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { goto L_00346c94; }
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd32((r6 + 0x28u));
    r2 = _cfg_rd32((r6 + 0x4cu));
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_003c0234(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_003460e8:;
    r0 = _cfg_rd32((r6 + 0x28u));
    r2 = _cfg_rd32((r6 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r6 + 0x14u));
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_003bcfd8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((r6 + 0x4cu));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r6 + 0x28u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00346c94; }
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0xau), N, Z);
    if (Z) { goto L_003461a4; }
    r0 = r5;
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00346188; }
    r0 = 0x0u;
    r1 = 0x1u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x8u), r0);
    r1 = _cfg_rd32((r6 + 0x8u));
    r2 = 0x10001d3u;
    r3 = r0;
    r0 = __h18_call_00250800(r0, r1, r2, r3);
L_00346188:;
    r0 = 0x439ca8u;
    r1 = _cfg_rd16s((r4 + 0x6eu));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003ae794(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_003461a4:;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_00346c94; }
    r0 = r5;
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003461e4; }
    r0 = 0x0u;
    r1 = 0x1u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x8u), r0);
    r1 = _cfg_rd32((r6 + 0x8u));
    r2 = 0x10001d3u;
    r3 = r0;
    r0 = __h18_call_00250800(r0, r1, r2, r3);
L_003461e4:;
    r0 = _cfg_rd32((r6 + 0x14u));
    r2 = 0x0u;
    r1 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023ce64(r0, r1, r2, r3);
    r0 = 0x439ca8u;
    r1 = r4;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003ae638(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00346218:;
    r0 = _cfg_rd32((sp + 0x38u));
    r1 = 0x44a8u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + r0));
    _cfg_logic_f((r1) & (0x8u), N, Z);
    if (!Z) { goto L_00346c94; }
    r1 = (r0) + (0x4900u);
    r0 = _cfg_rd16s((r6 + 0x24u));
    r2 = _cfg_rd16s((r1 + 0x68u));
    r0 = (r0) + (r2);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    _cfg_wr16((r1 + 0x68u), r0);
    r0 = _cfg_rd32((sp + 0x38u));
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd16s((r6 + 0x26u));
    r1 = (r1) + (0x4900u);
    r2 = _cfg_rd16s((r1 + 0x6au));
    r0 = (r0) + (r2);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    _cfg_wr16((r1 + 0x6au), r0);
    r0 = _cfg_rd32((r6 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00346c94; }
    r0 = _cfg_rd32((sp + 0x38u));
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00338294(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00346298:;
    r1 = _cfg_rd32((r6 + 0x8u));
    r2 = _cfg_rd32((r6 + 0x28u));
    r0 = 0x0u;
    r0 = __h18_call_003de984(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_003462b4:;
    r12 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd32((r12 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x2u), N, Z); }
    if (Z) { goto L_00346c94; }
    (void)_cfg_sub_f(r0, 0x21u, N, Z, C, V);
    r3 = 0x0u;
    if (!Z) { (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V); }
    r2 = r3;
    r4 = _cfg_rd16((r6 + 0x24u));
    if (Z) { r2 = _cfg_rd32((r6 + 0x28u)); }
    if (Z) { r3 = _cfg_rd32((r6 + 0x4cu)); }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00346308; }
    (void)_cfg_sub_f(r0, 0x21u, N, Z, C, V);
    if (Z) { goto L_00346350; }
    (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V);
    if (!Z) { goto L_00345bb4; }
    _cfg_logic_f((r1) & (0x2000u), N, Z);
    if (!Z) { goto L_00345bb4; }
    goto L_003459fc;
L_00346308:;
    (void)_cfg_sub_f(r0, 0x21u, N, Z, C, V);
    if (Z) { goto L_00346334; }
    (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V);
    if (!Z) { goto L_003459ac; }
    r0 = _cfg_rd32((sp + 0x38u));
    r1 = r12;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002406ac(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003459ac;
L_00346334:;
    r0 = _cfg_rd32((sp + 0x38u));
    r1 = r12;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003c16c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003459ac;
L_00346350:;
    _cfg_logic_f((r1) & (0x1000u), N, Z);
    if (!Z) { goto L_00345bb4; }
    goto L_003459fc;
L_0034635c:;
    r0 = _cfg_rd32((sp + 0x38u));
    r1 = r6;
    r0 = __h18_call_0034417c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00346374:;
    r0 = _cfg_rd32((r6 + 0x18u));
    r3 = 0x0u;
    r2 = _cfg_rd32((r6 + 0x28u));
    r1 = r3;
    r0 = _cfg_rd16s((r0 + 0x6eu));
    r0 = __h18_call_003c0f98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0023cfec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_003463b0:;
    r0 = _cfg_rd32((r6 + 0x14u));
    r2 = _cfg_rd32((r6 + 0x4cu));
    r1 = _cfg_rd16s((r0 + 0x62u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00346408; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_00346420; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00345630; }
    r2 = _cfg_rd32((r0 + 0x5cu));
    r0 = 0x435d18u;
    r1 = _cfg_rd16s((r6 + 0x24u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003dd378(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003464e8; }
    r0 = __h18_call_00263910(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003464e8; }
    goto L_0034647c;
L_00346408:;
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023c584(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r6 + 0x4cu), r0);
L_00346420:;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    r1 = _cfg_rd32((r6 + 0x8u));
    r2 = _cfg_rd32((r6 + 0x14u));
    r3 = r0;
    r0 = __h18_call_0023c4c4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd16s((r6 + 0x24u));
    r2 = _cfg_rd32((r0 + 0x5cu));
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023c3a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x28u));
    r1 = _cfg_rd32((r6 + 0x8u));
    r2 = 0x0u;
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0023c318(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4cu));
    r0 = (r0) + (0x1u);
    goto L_00346624;
L_0034647c:;
    r0 = _cfg_rd32((r6 + 0x14u));
    r0 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00345630; }
    goto L_003464e8;
L_00346490:;
    r0 = 0x0u;
    goto L_003453c4;
L_00346498:;
    r1 = _cfg_rd32((r6 + 0x14u));
    r0 = _cfg_rd32((r6 + 0x4cu));
    r4 = _cfg_rd16s((r1 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00346508; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00346530; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00345630; }
    r0 = 0x435d18u;
    r1 = r4;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003d9d24(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003464e8; }
    r0 = _cfg_rd32((r6 + 0x14u));
    r0 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00345630; }
L_003464e8:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x2c00u);
    r0 = (r0) + (0x304u);
    r1 = _cfg_rd8(r0);
    r1 = (r1) - (0x1u);
    _cfg_wr8(r0, r1);
    goto L_00346490;
L_00346508:;
    r5 = 0x435d18u;
    r1 = r4;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0023c584(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = r4;
    r0 = __h18_call_003da1a0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r6 + 0x4cu), r0);
L_00346530:;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    r1 = _cfg_rd32((r6 + 0x8u));
    r2 = _cfg_rd32((r6 + 0x14u));
    r3 = r0;
    r0 = __h18_call_0023c4c4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd16s((r6 + 0x24u));
    r2 = _cfg_rd32((r0 + 0x5cu));
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023c3a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x28u));
    r1 = _cfg_rd32((r6 + 0x8u));
    r2 = 0x0u;
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_0023c318(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346b18;
L_0034658c:;
    r0 = _cfg_rd32((r6 + 0x14u));
    r7 = 0x435d18u;
    r1 = _cfg_rd16s((r6 + 0x24u));
    r5 = _cfg_rd16s((r0 + 0x62u));
    r2 = _cfg_rd32((r0 + 0x5cu));
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_003dd378(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (Z) { goto L_00346490; }
    r1 = _cfg_rd32((r6 + 0x14u));
    r0 = _cfg_rd32((r1 + 0x50u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00346490; }
    r0 = _cfg_rd32((r6 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00346600; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0034662c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0034666c; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00345630; }
    r0 = r4;
    r0 = __h18_call_00263910(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00345630; }
    goto L_00346490;
L_00346600:;
    r0 = _cfg_rd32(r7);
    r1 = r5;
    r0 = __h18_call_0023c584(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd16s((r6 + 0x24u));
    r2 = _cfg_rd32((r0 + 0x5cu));
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0023c3a8(r0, r1, r2, r3);
    r0 = 0x1u;
L_00346624:;
    _cfg_wr32((r6 + 0x4cu), r0);
    goto L_00345630;
L_0034662c:;
    r0 = r4;
    r0 = __h18_call_00263910(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00345630; }
    r0 = r4;
    r0 = __h18_call_0020fe74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00346664; }
    r1 = 0x1u;
    s[0] = 0x0u;
    r0 = r4;
    r0 = __h18_call_0023eb7c(r0, r1, r2, r3);
L_00346664:;
    r0 = 0x2u;
    goto L_00346624;
L_0034666c:;
    r0 = _cfg_rd16((r1 + 0x58u));
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    r0 = r4;
    if (Z) { goto L_003466a4; }
    r0 = __h18_call_0020fe74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0034669c; }
    r1 = 0x2u;
    s[0] = 0x0u;
    r0 = r4;
    r0 = __h18_call_0023eb7c(r0, r1, r2, r3);
L_0034669c:;
    r0 = 0x3u;
    goto L_00346624;
L_003466a4:;
    /* nop/hint */
    r0 = __h18_call_00263910(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00345630; }
    r1 = 0x1u;
    s[0] = 0x0u;
    r0 = r4;
    r0 = __h18_call_0023eb7c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00345630;
L_003466d4:;
    r0 = _cfg_rd32((r6 + 0x14u));
    r7 = 0x5u;
    r9 = 0x0u;
    r4 = _cfg_rd16s((r0 + 0x60u));
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r3 = r9;
    r2 = r4;
    r1 = r7;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_0023c2b0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd16s((r1 + 0x62u));
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00346c94; }
    r2 = _cfg_rd32(r0);
    r2 = (r2) & ~(0x8000000u);
    _cfg_wr32(r0, r2);
    goto L_00346c94;
L_00346730:;
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003d9dcc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00346748:;
    r0 = _cfg_rd32((r6 + 0x18u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r6 + 0x28u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00346c94; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003467a4; }
    r0 = 0x1u;
    r3 = 0x0u;
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd32((r6 + 0x8u));
    r2 = r3;
    r0 = r3;
    r0 = __h18_call_0026c120(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_003467a4:;
    r0 = _cfg_rd32((r6 + 0x4cu));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00346814; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00345630; }
    r0 = 0x2254u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00345630; }
    r0 = 0x1u;
    r3 = 0x0u;
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd32((r6 + 0x8u));
    r2 = r3;
    r0 = r3;
    r0 = __h18_call_0026c120(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a0f50(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00346814:;
    r0 = _cfg_rd32((r6 + 0x28u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (Z) { goto L_0034682c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r1 = 0x2u; }
L_0034682c:;
    r0 = 0x2254u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x90u;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346b18;
L_00346850:;
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd32((r6 + 0x28u));
    r2 = 0x0u;
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_003bf7d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00346870:;
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd32((r6 + 0x28u));
    r2 = _cfg_rd32((r6 + 0x4cu));
    r3 = 0x0u;
    r0 = _cfg_rd16s((r0 + 0x62u));
    r0 = __h18_call_003c03a4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00346894:;
    r0 = _cfg_rd32((r6 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003468dc; }
    r0 = 0x1u;
    r1 = 0x4u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r6 + 0x14u));
    s[0] = 0x0u;
    r3 = 0x6u;
    r1 = _cfg_rd16s((r0 + 0x62u));
    r0 = 0x435d18u;
    s[1] = s[0];
    r2 = r1;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023c85c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_003468dc:;
    r0 = 0x0u;
    r1 = 0x4u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r6 + 0x14u));
    s[0] = 0x0u;
    r3 = 0x6u;
    r1 = _cfg_rd16s((r0 + 0x62u));
    r0 = 0x435d18u;
    s[1] = s[0];
    r2 = r1;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023c85c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00346918:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r7 = 0x43427cu;
    r5 = r0;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x24u), r0);
    r0 = _cfg_rd32((r6 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034696c; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    _cfg_wr32((r6 + 0x28u), r0);
    if (Z || (N != V)) { goto L_00345630; }
    goto L_00346c94;
L_0034696c:;
    r0 = (r5) + (0x1c00u);
    r4 = 0x0u;
    r0 = (r0) + (0x298u);
    r10 = r4;
    r11 = 0x1u;
    r7 = (r5) + (0x1fc0u);
    _cfg_wr32((sp + 0x28u), r0);
L_00346988:;
    r0 = _cfg_rd32(r7);
    r1 = (r4) + ((r4 << 4u));
    r1 = (r1) + ((r4 << 6u));
    r5 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00346a8c; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_00346a8c; }
    r0 = _cfg_rd32((r5 + 0xc8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00346a8c; }
    r1 = _cfg_rd16s((r5 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00346a8c; }
    r2 = (r5) + (0x100u);
    r3 = _cfg_rd16((r2 + 0xc6u));
    _cfg_logic_f((r3) & (0x8u), N, Z);
    if (!Z) { goto L_003469e8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003469e8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00346a8c; }
    goto L_00346a9c;
L_003469e8:;
    r9 = 0x1u;
L_003469ec:;
    r0 = (~(0x0u));
    r3 = (sp) + (0x18u);
    r2 = 0x9u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x14u), r10);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r10);
    _cfg_wr32(_b + 8u, r11);
    }
    r2 = (sp) + (0x8u);
    r3 = 0x0u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r2 = (r1) + ((r1 << 2u));
    _cfg_wr32(sp, r9);
    r0 = _cfg_rd32((sp + 0x28u));
    _cfg_wr32((sp + 0x10u), r10);
    r2 = (r2) + ((r1 << 6u));
    r1 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32(r0);
    r2 = (r0) + ((r2 << 2u));
    r0 = r3;
    r0 = __h18_call_0027e1a0(r0, r1, r2, r3);
    r3 = 0x0u;
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32(sp, r11);
    _cfg_wr32((sp + 0x8u), r10);
    r1 = _cfg_rd32((r6 + 0x8u));
    r2 = 0x10001c5u;
    r0 = r3;
    r0 = __h18_call_00250800(r0, r1, r2, r3);
    r3 = _cfg_rd32((r5 + 0xc8u));
    r2 = _cfg_rd16s((r5 + 0x6eu));
    r1 = _cfg_rd32((r6 + 0x8u));
    r0 = 0x0u;
    r0 = __h18_call_0023c274(r0, r1, r2, r3);
    r0 = 0x43427cu;
    r2 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd32((sp + 0x24u));
    r3 = r9;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023c22c(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x28u), r11);
    _cfg_wr16((r6 + 0x2u), r11);
L_00346a8c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_00346988; }
    goto L_00346c94;
L_00346a9c:;
    r9 = _cfg_rd16s((r2 + 0xb6u));
    (void)_cfg_add_f(r9, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003469ec; }
    goto L_00346a8c;
L_00346aac:;
    r0 = _cfg_rd32((r6 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00346af8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00346b28; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00345630; }
    r0 = __h18_call_0029c68c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00345630; }
    r0 = _cfg_rd32((r6 + 0x28u));
    r0 = __h18_call_00295eac(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029cee4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346490;
L_00346af8:;
    /* nop/hint */
    r0 = __h18_call_00248728(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00346b18; }
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
L_00346b18:;
    r0 = _cfg_rd32((r6 + 0x4cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r6 + 0x4cu), r0);
    goto L_00345630;
L_00346b28:;
    /* nop/hint */
    r0 = __h18_call_002d8da8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00345630; }
    r0 = _cfg_rd32((r6 + 0x28u));
    r1 = 0x0u;
    r0 = __h18_call_0029c6dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346b18;
L_00346b54:;
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x4900u);
    r2 = _cfg_rd16((r1 + 0x6cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd16((r1 + 0x6eu)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00346c94; }
    r1 = 0x49dcu;
    r1 = _cfg_rd32((r1 + r0));
    r0 = __h18_call_00246e5c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00346b8c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r6 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00346bc4; }
    r0 = _cfg_rd32((r6 + 0x2cu));
    r0 = __h18_call_00394938(r0, r1, r2, r3);
L_00346bac:;
    r1 = _cfg_rd16s((r6 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r4 = (r4) + (0x4800u); }
    if (!Z && (N == V)) { r4 = (r4) + (0x1e8u); }
    if (!Z && (N == V)) { _cfg_wr32(r4, r0); }
    goto L_00346c94;
L_00346bc4:;
    r1 = _cfg_rd32((r6 + 0x4cu));
    r0 = _cfg_rd32((r6 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00346be4; }
    r0 = __h18_call_00394968(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346bac;
L_00346be4:;
    /* nop/hint */
    r0 = __h18_call_002bf9e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346bac;
L_00346bf8:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4800u);
    r0 = (r0) + (0x1e4u);
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00346c94; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r1 = _cfg_rd32((r6 + 0x8u));
    r3 = r0;
    r0 = __h18_call_00250800(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00346c3c:;
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x80u), N, Z); }
    if (Z) { goto L_00346c94; }
    r1 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x20u), N, Z); }
    if (Z) { goto L_00346c94; }
    r0 = _cfg_rd32((sp + 0x38u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00338938(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00346c94;
L_00346c88:;
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003d9a94(r0, r1, r2, r3);
L_00346c94:;
    r0 = _cfg_rd8((r6 + 0x5u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00346cac; }
    r0 = _cfg_rd16((r6 + 0x2u));
    r0 = (r0) - (0x1u);
    _cfg_wr16((r6 + 0x2u), r0);
L_00346cac:;
    r0 = _cfg_rd16((r6 + 0x6u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r6 + 0x6u), r0);
    goto L_00346d04;
L_00346cbc:;
    r1 = _cfg_rd32((r6 + 0x10u));
    r0 = r6;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((sp + 0x38u)); }
    if (Z) { _cfg_wr32((r2 + 0x8u), r8); }
    if (!Z) { _cfg_wr32((r1 + 0xcu), r8); }
    r1 = _cfg_rd32((r0 + 0xcu));
    r2 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((sp + 0x38u)); }
    if (Z) { _cfg_wr32((r1 + 0xcu), r2); }
    if (!Z) { _cfg_wr32((r1 + 0x10u), r2); }
    r1 = _cfg_rd32((sp + 0x38u));
    r1 = _cfg_rd32((r1 + 0x4u));
    r2 = (r1) - (0x1u);
    r1 = _cfg_rd32((sp + 0x38u));
    _cfg_wr32((r1 + 0x4u), r2);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
L_00346d04:;
    r6 = r8;
L_00346d08:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003451b0; }
L_00346d10:;
    sp = (sp) + (0x30u);
    r0 = 0x0u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    sp += 40u;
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
// Original partial readable draft retained for reconstruction; not compiled.
void* Ui_MemoryArenaAllocate(UiMemoryArena* arena, u32 byte_size, u32 alignment) {
    if (arena == nullptr || arena->base_address == nullptr || byte_size == 0) {
        return nullptr;
    }

    // Aligns allocation offset to specified boundary
    u32 align_mask = (alignment > 0) ? (alignment - 1) : 3;
    u32 aligned_offset = (arena->current_offset + align_mask) & ~align_mask;

    if (aligned_offset + byte_size > arena->total_capacity) {
        return nullptr; // Arena out of memory
    }

    u8* ptr = reinterpret_cast<u8*>(arena->base_address) + aligned_offset;
    arena->current_offset = aligned_offset + byte_size;
    arena->allocation_count++;
    return ptr;
}
#endif

} // namespace smt4::ui
