#include "ui/ui_scene_extras.h"
#include "engine/asd_symbols.h"
#include "engine/asd_model.h"
#include "engine/map_runtime.h"
#include "script/script_vm_extras.h"
#include <cmath>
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

extern "C" u32 __h18_call_0018f554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0018f554"); // 0x0018f554
extern "C" u32 __h18_call_001db28c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001db28c"); // 0x001db28c
extern "C" u32 __h18_call_0020f564(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0020f564"); // 0x0020f564
extern "C" u32 __h18_call_00211b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00211b44"); // 0x00211b44
extern "C" u32 __h18_call_00211b6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00211b6c"); // 0x00211b6c
extern "C" u32 __h18_call_00221a60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00221a60"); // 0x00221a60
extern "C" u32 __h18_call_002273f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002273f0"); // 0x002273f0
extern "C" u32 __h18_call_00227414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227414"); // 0x00227414
extern "C" u32 __h18_call_0023abc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023abc0"); // 0x0023abc0
extern "C" u32 __h18_call_0024504c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024504c"); // 0x0024504c
extern "C" u32 __h18_call_0024df14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024df14"); // 0x0024df14
extern "C" u32 __h18_call_0024df5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024df5c"); // 0x0024df5c
extern "C" u32 __h18_call_0024df94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024df94"); // 0x0024df94
extern "C" u32 __h18_call_0024dfa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024dfa4"); // 0x0024dfa4
extern "C" u32 __h18_call_002573ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002573ec"); // 0x002573ec
extern "C" u32 __h18_call_002580a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002580a8"); // 0x002580a8
extern "C" u32 __h18_call_002582e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002582e8"); // 0x002582e8
extern "C" u32 __h18_call_0025a378(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0025a378"); // 0x0025a378
extern "C" u32 __h18_call_0025a434(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025a434"); // 0x0025a434
extern "C" u32 __h18_call_0025cdf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0025cdf8"); // 0x0025cdf8
extern "C" u32 __h18_call_0025ce6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025ce6c"); // 0x0025ce6c
extern "C" u32 __h18_call_0025ce8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025ce8c"); // 0x0025ce8c
extern "C" u32 __h18_call_0025cec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025cec4"); // 0x0025cec4
extern "C" u32 __h18_call_00282944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282944"); // 0x00282944
extern "C" u32 __h18_call_002829f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002829f0"); // 0x002829f0
extern "C" u32 __h18_call_00287d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287d54"); // 0x00287d54
extern "C" u32 __h18_call_0028d4f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d4f0"); // 0x0028d4f0
extern "C" u32 __h18_call_0028d58c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d58c"); // 0x0028d58c
extern "C" u32 __h18_call_0028fde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028fde4"); // 0x0028fde4
extern "C" u32 __h18_call_00292c7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00292c7c"); // 0x00292c7c
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00297004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297004"); // 0x00297004
extern "C" u32 __h18_call_00297f40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00297f40"); // 0x00297f40
extern "C" u32 __h18_call_0029abc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029abc0"); // 0x0029abc0
extern "C" u32 __h18_call_0029ac70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0029ac70"); // 0x0029ac70
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002ad5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ad5a0"); // 0x002ad5a0
extern "C" u32 __h18_call_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8"); // 0x002ad6d8
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b6a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b6a98"); // 0x002b6a98
extern "C" u32 __h18_call_002b6c80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b6c80"); // 0x002b6c80
extern "C" u32 __h18_call_002b6f74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b6f74"); // 0x002b6f74
extern "C" u32 __h18_call_002b70f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b70f0"); // 0x002b70f0
extern "C" u32 __h18_call_002b7118(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7118"); // 0x002b7118
extern "C" u32 __h18_call_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b740c"); // 0x002b740c
extern "C" u32 __h18_call_002b902c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b902c"); // 0x002b902c
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002ba520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ba520"); // 0x002ba520
extern "C" u32 __h18_call_002bcff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bcff0"); // 0x002bcff0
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
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_002c1774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1774"); // 0x002c1774
extern "C" u32 __h18_call_002c17d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c17d4"); // 0x002c17d4
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002f3590(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002f3590"); // 0x002f3590
extern "C" u32 __h18_call_003d58c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d58c4"); // 0x003d58c4
extern "C" u32 __h18_call_003d5d1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003d5d1c"); // 0x003d5d1c
extern "C" u32 __h18_call_003d6300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d6300"); // 0x003d6300
extern "C" u32 __h18_call_003d64cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d64cc"); // 0x003d64cc
extern "C" u32 __h18_call_003d6a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d6a48"); // 0x003d6a48
extern "C" u32 __h18_call_003d6b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d6b64"); // 0x003d6b64
extern "C" u32 __h18_call_003d704c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d704c"); // 0x003d704c



namespace smt4::ui {

TalkOverlayFlags g_TalkOverlayFlags{};                 // 0x0049FB1C (BSS)
EffMenuScene g_EffMenuScene{};                         // 0x004D8F40 (BSS)
EffMenuScroll g_EffMenuScroll{};                       // 0x004D9290 (BSS)
EffMenuAnimConfig g_EffMenuAnimConfig{};               // 0x004D92B4 (BSS)
// 0x0044FCA8 (.data image): +0x04=0x00A8, +0x08=0x0050,
// +0x10=0x00000014, +0x14=0x0044F9A8, +0x18=0x00000008.
AsdUiObject g_EffMenuObjectA = {
    {0x00, 0x00, 0x00, 0x00, 0xA8, 0x00, 0x00, 0x00,
     0x50, 0x00, 0x00, 0x00},                           // pad_00: +0x04/+0x08
    0,                                                  // field_0c
    0x14u,                                              // flags_10 (0x0044FCA8+0x10)
    reinterpret_cast<u32*>(0x0044F9A8u),                // table_14 (0x0044FCA8+0x14)
    {0x08, 0x00, 0x00, 0x00},                           // pad_18: +0x18=0x08
    nullptr,                                            // user_1c
    {},                                                 // pad_20
    nullptr,                                            // child_34
};
// 0x0044F970 (.data image): +0x04=0x00000168, +0x08=0x00000008,
// flags_10 is zero, +0x14=0x00463EF0, +0x18=0x00000004.
AsdUiObject g_EffMenuObjectB = {
    {0x00, 0x00, 0x00, 0x00, 0x68, 0x01, 0x00, 0x00,
     0x08, 0x00, 0x00, 0x00},                           // pad_00: +0x04/+0x08
    0,                                                  // field_0c
    0u,                                                 // flags_10
    reinterpret_cast<u32*>(0x00463EF0u),                // table_14
    {0x04, 0x00, 0x00, 0x00},                           // pad_18: +0x18=0x04
    nullptr,                                            // user_1c
    {},                                                 // pad_20
    nullptr,                                            // child_34
};
// 0x004342C8 (.data), observed words:
//   +00 0, +04 0x3E19999A (0.15f), +08 0x3DCCCCCD (0.1f), +0C 5,
//   +10 0, +14 0.0f, +18 -1, +1C 5, +20 -1, +24 5.
ResultAnimConfig g_ResultAnim = {
    0u, 0.15f, 0.1f, 5, 0, 0.0f, -1, 5, -1, 5,
};
f32 g_ResultOrigin[3] = {0.0f, 0.0f, 0.0f};            // 0x00493530 (.data)
TalkAnimRow* g_TalkAnimRows =                           // 0x00447E58 (.data)
    reinterpret_cast<TalkAnimRow*>(0x004BB7B0u);        // observed pointer
// 0x00407FC0: 4096-byte .rodata palette transcribed byte-for-byte from
// code.bin (256 rows of four floats; row 0 starts { 0, 1, ... }).
UiColorEntry g_UiColorTable[256] = {
#include "ui_color_table.inc"
};

namespace {
// Aliases to the owners of the shared addresses.  Keeping one definition per
// binary address avoids a second symbol for the map IF work (0x00447A78), the
// script camera slot (0x004474F4), the shared map state (0x0049F91C), the
// effect-editor singleton (0x0044EA80) and the projection tables (0x004B5D30).
inline TalkWork*& TalkWorkSlot() {
    return *reinterpret_cast<TalkWork**>(&engine::g_MapIfWork);
}
inline TalkCamera*& TalkCameraSlot() {
    return *reinterpret_cast<TalkCamera**>(&script::g_ScriptCameraWork);
}
inline UiWindowState& UiWindowSlot() {
    return *reinterpret_cast<UiWindowState*>(engine::g_MapRuntimeState);
}
inline EffMenuWork& EffMenuState() {
    return *reinterpret_cast<EffMenuWork*>(&engine::g_EffectEditor);
}
inline f32* QuadTableBase() {
    return reinterpret_cast<f32*>(&engine::g_MapIfProjectionTables);
}
// 0x004B6FC0: the detail-ring output quad written by the loop at
// 0x001E9260 (`sl = fp + 0xC60`, where fp = 0x004B6360).  This is a separate
// object from the 0xC90-byte g_MapIfProjectionTables at 0x004B5D30, so model
// it as its own block instead of pointer arithmetic past that object.
struct DetailRingOutputBlock {
    f32 points[4][3];                                   // four transformed points
};
static_assert(sizeof(DetailRingOutputBlock) == 0x30);
DetailRingOutputBlock g_UiDetailRingOutput{};           // 0x004B6FC0
inline f32* DetailRingOutputBase() {
    return &g_UiDetailRingOutput.points[0][0];
}
} // namespace

namespace {

extern "C" {
    extern u8* g_AsdGpuState;                                                   // 0x0044EA00

    // Common UI helpers (canonical spellings used by the other UI TUs).
    void* UiGpu_SetViewportParams(s32 a0, s32 a1);                              // 0x002C5F7C
    void* UiGpu_SetRenderMode(s32 a0, s32 a1, s32 a2);                          // 0x002C5FA4
    s32   UiAnimSprite_GetPosX(const UiAnimSprite* sprite);                     // 0x002BEF7C
    s32   UiAnimSprite_GetPosY(const UiAnimSprite* sprite);                     // 0x002BEF70
    void  UiSprite_DrawNode(u32 screen, u32 group, u32 node,
                            s32 x, s32 y, s32 prio);                            // 0x002BF460
    void  UiSprite_DrawPanel(u32 screen, u32 group, u32 panel,
                             s32 x, s32 y, s32 prio);                           // 0x002BF558
    void  UiFont_FormatString(char* dst, const char* fmt, ...);                 // 0x002BE7FC
    void  UiFont_DrawText(u32 font_id, u32 rgba, const char* text,
                          f32 x, f32 y, f32 scale_x, f32 rot, f32 scale_y);     // 0x002BE77C
    void  UiFont_DrawFormatted(u32 screen, s32 x, s32 y, s32 mode, s32 width,
                               s32 prio, const char* fmt, s32 value);           // 0x002BE16C
    void  UiSprite_SetGlobalAlpha(f32 alpha);                                   // 0x002BF710
    s32   UiTouch_GetRegionTouchState(s16 handle);                              // 0x0029D8FC
    s32   UiListCursor_GetRowCount(const UiListCursor* cursor);                 // 0x0029F0F4
    s32   UiListCursor_GetSelectedRow(const UiListCursor* cursor);              // 0x0029F248
    s32   UiListCursor_GetScrollOffset(const UiListCursor* cursor);             // 0x0029F260
    void  UiSkill_DrawItemIconAndCount(s32 item_id, s32 x, s32 y,
                                       s32 prio, s32 a4);                       // 0x002B6A98
    // 0x002B6F74 reads both trailing words from the stack: +0x00 is the
    // integer draw-bars gate (`cmp r4,#0`, 0x002B7000), +0x04 the row offset.
    void  UiParty_DrawDemonBars(s16 demon_id, s32 x, s32 y, s32 prio,
                                s32 draw_bars, s32 a5);                         // 0x002B6F74
    const char* Quest_GetObjectiveName(u16 entry_id);                           // 0x002BE828
    void  Quest_DrawObjectiveIcon(u16 entry_id, s32 x, s32 y, s32 prio);        // 0x002BE548
    void* Battle_GetTalkEntry(u32 id);                                          // 0x002B9364

    // Effect-menu helpers (0x00243E8C call graph).
    void* AsdMem_Alloc(u32 align, u32 line, u32 zero_flag, u32 size, u32 flag); // 0x002C4B84
    void* AsdWork_Alloc(u32 a0, u32 a1, u32 a2, u32 size, u32 a4, u32 a5);      // 0x002C34A4
    void  UiEffectList_Push(void* node, u32 type);                              // 0x002573EC
    void  EffMenu_DrawQuadRect(s32 a, s32 b, s32 c, s32 d,
                               u32 color0, u32 color1);                          // 0x00282944
    void  EffMenu_DrawQuadBar(s32 a, s32 b, s32 c, s32 d,
                              f32 s0, f32 s1);                                   // 0x002829F0
    int   UiInput_Trigger(u32 id);                                              // 0x002B902C
    int   UiInput_Trigger3(u32 id);                                             // 0x002C17D4
    u8    UiInput_Reset(u32 id);                                                // 0x0024DF94
    int   UiInput_Trigger2(u32 id);                                             // 0x002BFFBC
    void  UiText_Draw(u32 a0, u32 a1, u32 a2, const char* fmt, ...);            // 0x0024DF14
    void  AsdUiObject_Update(void* object);                                     // 0x0024DF5C
    void* AsdUiObject_CreateAndReset(void* object);                             // 0x0024DFA4

    // Battle command helpers (0x002F150C call graph).
    void* Battle_GetTalkUnit(u16 id);                                           // 0x002B087C
    u8*   Camp_GetGlobalWork();                                                 // 0x002A8A08
    void* Camp_GetActorRecord(s32 index);                                       // 0x002A89E4
    s32   Battle_CommandState(void* work, s32 mode);                            // 0x00297F40
    void* Ui_GetGlobalWork();                                                   // 0x00293C98
    void  UiSkill_DrawRowIcon(u16 slot, s32 x, s32 y, s32 prio);                // 0x002B6C80
    void  UiSkill_DrawRowIconAlt(u16 id, s32 x, s32 y, s32 prio);               // 0x002B70F0
    s32   UiText_MeasureWidth(const char* text, s32 mode);                      // 0x002B7118
    const char* Ui_GetRowName(s32 id);                                          // 0x002BCFF0
    s32   UiRow_GetValue(s32 id);                                               // 0x0028FDE4
    s16   UiRow_GetGroupIcon(u16 id);                                           // 0x0024504C
    const char* Ui_GetGroupName(u32 group);                                     // 0x0025CDF8
    s32   UiParty_GetSpareId(void* work, s32 index);                            // 0x0028D58C
    s32   UiParty_GetSpareIdAlt(void* work);                                    // 0x0028D4F0
    bool  Battle_CheckFlag(s32 id);                                             // 0x002931CC
    s32   Battle_ScriptRowA();                                                  // 0x0025CEC4
    bool  Battle_ScriptRowB();                                                  // 0x0025CE8C
    s32   Battle_ScriptRowC();                                                  // 0x0025CE6C
    s32   Party_GetDemonActiveIndex(s16 demon_id);                              // 0x0029ABC0
    s32   Party_GetDemonOrderNumber(s16 demon_id, s32 flag);                    // 0x0029AC70

    // Result-panel helpers (0x003D7630 call graph).
    f32   UiMath_Ease(s32 mode, s32 duration, s32 elapsed);                     // 0x00227414
    f32   ui_func_002b740c(f32 angle);                                                // 0x002B740C
    f32   ui_func_002820a4(f32 y, f32 x);                                           // 0x002820A4
    s32   ui_func_00297004(s32 min, s32 max);                                 // 0x00297004
    void  UiMath_SinCos(f32* out_sin, f32* out_cos, f32 angle);                 // 0x002AD5A0
    void  Matrix_TransformPoint(f32* out, const void* matrix, const f32* in);   // 0x002AD6D8
    void  Matrix_FromEuler(void* dst, u32 mode, f32 x, f32 y, f32 z);           // 0x00292C7C
    void  Effect_SetScale(void* work, f32 a, f32 b);                            // 0x002C1774
    void  Effect_SetAlphaScale(void* work, s32 a1, f32 a, f32 b, f32 c);        // 0x001DB28C
    void  UiObject_UpdateBounds(void* object);                                  // 0x002580A8
    void  UiObject_GetSize(void* object, f32* w, f32* h);                       // 0x0023ABC0
    bool  UiObject_IsReady(void* object);                                       // 0x002273F0
    void* UiScene_GetFocus();                                                   // 0x002582E8 (returns global)
    void  UiMath_ApplyMatrixA(f32* vec);                                        // 0x00211B44
    void  UiMath_ApplyMatrixB(f32* vec);                                        // 0x00211B6C
    void  UiMath_ScaleCurrent(f32 scale);                                       // 0x00221A60
    void* UiScene_GetTransform(void* scene);                                    // 0x0018F554
    void  Result_DrawEffect(ResultWork* work, void* effect, const f32* pos,
                            f32* p1, f32* p2, f32* p3);                         // 0x003D5D1C
    void  Result_UpdateSpin(ResultWork* work, s32 mode);                        // 0x003D64CC
    void  Result_UpdateFade(ResultWork* work, s32 mode);                        // 0x003D58C4
    void  Result_UpdateSlide(ResultWork* work);                                 // 0x003D6A48
    void  Result_UpdateBars(ResultWork* work);                                  // 0x003D6300
    void  Result_UpdatePanel(ResultWork* work);                                 // 0x003D704C
    void  Result_UpdateScale(ResultWork* work);                                 // 0x003D6B64
    void  Result_StartShake(ResultWork* work, s32 a, s32 b, f32 v);             // 0x003D86C0
    void  Title_DrawQuad(u32 object, u32 a, u32 b, u32 c,
                               f32 s0, f32 s1, f32 s2, f32 s3,
                               f32 s4, f32 s5, f32 s6, f32 s7,
                               f32 s8, f32 s9, f32 s10, f32 s11,
                               f32 s12, f32 s13, f32 s14, f32 s15,
                               f32 t0, f32 t1, f32 t2, f32 t3);             // 0x002BA520
    void  UiSpriteStack_Build(void* object, f32 a, f32 b, f32 c, f32 d);       // 0x0025A434
    void  Ui_DrawModel(void* gpu_state, void* model);                          // 0x002C1D3C
    f32   UiCamera_GetAngle();                                                  // 0x002F3590
    void  Battle_ClearTargets();                                                // 0x0020F564
    bool  Camp_CheckTransfer(s32 type, s32 bit);                                // 0x0025A378
    void  TalkMode_UpdateA();                                                   // 0x001F9EC0
    void  TalkMode_UpdateB();                                                   // 0x001B3DA8
    void  TalkMode_UpdateC();                                                   // 0x001B4238

}

// ---------------------------------------------------------------------------
// Shared primitives
// ---------------------------------------------------------------------------

/** 0x24C GPU viewport ring push.  The listing advances the cursor
 *  (`ldr r1,[r4]` / `add r2,r1,#1` / `str r2,[r4]`, 0x001E846C..0x001E8480)
 *  and writes the value at `8+(cursor+1)*4` (`add r3,r4,r2,lsl #2` /
 *  `str r0,[r3,#8]`, 0x001E8474..0x001E8484).  The previous value is read
 *  from `8+cursor*4` and the `+0x1C` callback runs when `+0x18` is set or the
 *  value changed (0x001E8488..0x001E84A4). */
void GpuModeSlotPush(u32 slot_offset, u32 value) {
    u8* slot = g_AsdGpuState + 0x1000 + slot_offset;
    const u32 cursor = *reinterpret_cast<u32*>(slot);      // 0x001E846C
    const u32 next = cursor + 1;                          // 0x001E8470
    const u32 old = *reinterpret_cast<u32*>(slot + 8 + cursor * 4);
    *reinterpret_cast<u32*>(slot) = next;                 // 0x001E8478/80
    *reinterpret_cast<u32*>(slot + 8 + next * 4) = value; // 0x001E8484
    if (slot[0x18] != 0 || old != value) {
        reinterpret_cast<void (*)(u32)>(*reinterpret_cast<u32*>(slot + 0x1C))(value);
        slot[0x18] = 0;
    }
}

/** 0x2AC GPU render-mode ring set.  These sites do NOT advance or store the
 *  cursor: `ldr r1,[rX]` / `add r2,rX,r1,lsl #2` / `ldr r1,[r2,#8]` /
 *  `str r0,[r2,#8]` (0x001E8B44..0x1E8B50, 0x001E8BE4..0x1E8BF0,
 *  0x001E8C5C, 0x001E8CFC, 0x001E8D94, 0x001E8E34; 0x002F18A8..0x2F18B4,
 *  0x002F1920..0x2F192C, 0x002F1A48..0x2F1A54, 0x002F1AC0..0x2F1ACC,
 *  0x002F1BA8..0x002F1BB4, 0x002F1C18..0x002F1C24).  Only the hook test
 *  remains. */
void GpuModeSlotSet(u32 slot_offset, u32 value) {
    u8* slot = g_AsdGpuState + 0x1000 + slot_offset;
    const u32 cursor = *reinterpret_cast<u32*>(slot);
    u32* entry = reinterpret_cast<u32*>(slot + 8 + cursor * 4);
    const u32 old = *entry;
    *entry = value;
    if (slot[0x18] != 0 || old != value) {
        reinterpret_cast<void (*)(u32)>(*reinterpret_cast<u32*>(slot + 0x1C))(value);
        slot[0x18] = 0;
    }
}

/** Pop one slot from the same ring (0x001E8E8C..0x001E8ECC). */
void GpuModeSlotPop(u32 slot_offset) {
    u8* slot = g_AsdGpuState + 0x1000 + slot_offset;
    u32 cursor = *reinterpret_cast<u32*>(slot);
    u32* top = reinterpret_cast<u32*>(slot + 8 + cursor * 4);
    const u32 old = *top;
    --cursor;
    *reinterpret_cast<u32*>(slot) = cursor;
    const u32 value = *reinterpret_cast<u32*>(slot + 8 + cursor * 4);
    if (slot[0x18] != 0 || old != value) {
        reinterpret_cast<void (*)(u32)>(*reinterpret_cast<u32*>(slot + 0x1C))(value);
        slot[0x18] = 0;
    }
}

/** 0x00287D54: sqrt((s3-s0)^2 + (s4-s1)^2 + (s5-s2)^2). */
f32 Distance3(f32 ax, f32 ay, f32 az, f32 bx, f32 by, f32 bz) {
    const f32 dx = bx - ax;
    const f32 dy = by - ay;
    const f32 dz = bz - az;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

/** 0x00227414 with the three modes selected by r0 (0x00227418..0x002274B4):
 *  0 = elapsed/duration, 1 = sin ramp, 2 = (1-cos) ramp, others = 0. */
f32 Ease(s32 mode, s32 duration, s32 elapsed) {
    if (duration == 0 || mode < 0 || mode > 2) {
        return 0.0f;
    }
    if (mode == 0) {
        return static_cast<f32>(elapsed) / static_cast<f32>(duration);
    }
    if (mode == 1) {
        const f32 t = static_cast<f32>(elapsed) * 1.570796f /
                      static_cast<f32>(duration);
        return ui_func_002b740c(t * 1.5707964f);
    }
    const f32 t = static_cast<f32>(elapsed) * 1.570796f /
                  static_cast<f32>(duration);
    return 1.0f + ui_func_002b740c(t + 4.7123889f);
}

/** 0x00297004: inclusive LCG range helper.  The listing swaps r0/r1 when
 *  min > max, multiplies [0x004651C0] by 0x41C64E6D and adds 0x3039
 *  (0x00297008..0x00297050). */
s32 RandomInclusive(s32 min, s32 max) {
    if (min > max) {
        const s32 tmp = min;
        min = max;
        max = tmp;
    }
    return ui_func_00297004(min, max);
}

/** Typed offset helpers keep every access traceable to its listing offset. */
inline f32* F32At(void* base, u32 offset) {
    return reinterpret_cast<f32*>(static_cast<u8*>(base) + offset);
}
inline s32* I32At(void* base, u32 offset) {
    return reinterpret_cast<s32*>(static_cast<u8*>(base) + offset);
}
inline u32* U32At(void* base, u32 offset) {
    return reinterpret_cast<u32*>(static_cast<u8*>(base) + offset);
}
inline u16* U16At(void* base, u32 offset) {
    return reinterpret_cast<u16*>(static_cast<u8*>(base) + offset);
}
inline s16* S16At(void* base, u32 offset) {
    return reinterpret_cast<s16*>(static_cast<u8*>(base) + offset);
}
inline u8* U8At(void* base, u32 offset) {
    return static_cast<u8*>(base) + offset;
}

// ---------------------------------------------------------------------------
// 0x002F150C: battle command ring
// ---------------------------------------------------------------------------

/** The layout node used by the 0x002BF6D0 helper.  `+0x08/+0x0A` are the
 *  signed anchor (`ldrsh r1,[r0,#8]` / `ldrsh r1,[r0,#0xa]`, 0x002F1844) and
 *  `+0x0C` points at the width word (`ldr r2,[r4,#0xc]; ldrsh r2,[r2]`,
 *  0x002F1D34..0x002F1D3C). */
struct CommandLayoutNode {
    u8  pad_00[0x08];
    s16 x;
    s16 y;
    const s16* width;
};
static_assert(offsetof(CommandLayoutNode, x) == 0x08);
static_assert(offsetof(CommandLayoutNode, y) == 0x0A);
static_assert(offsetof(CommandLayoutNode, width) == 0x0C);

namespace {

/** Draw the centered command caption at node 0x12E using the formatted
 *  buffer.  Mirrors 0x002F205C..0x002F20A4 (and the identical copies in the
 *  state-7 path at 0x002F2314). */
void Command_DrawCaption(const char* text, s32 ex, s32 ey) {
    const CommandLayoutNode* node =
        static_cast<const CommandLayoutNode*>(UiLayout_GetNode(0x15, 0x12E));
    UiFont_DrawText(3, 0x72E027FFu, text,
                    static_cast<f32>(node->x + ex),
                    static_cast<f32>(node->y + ey),
                    0.0f, 0.0f, 1.0f);
}

/** Formatted value under the caption (node 0x129, format "%d"). */
void Command_DrawValue(s32 value, s32 ex, s32 ey) {
    const CommandLayoutNode* node =
        static_cast<const CommandLayoutNode*>(UiLayout_GetNode(0x15, 0x129));
    UiFont_DrawFormatted(2, node->x + ex, node->y + ey, 1, 4, 0xC9, "%d", value);
}

/** Highlight overlay used by the two list variants:
 *  alpha -> mode slot 0x2AC push -> DrawNode(0x19D/0x124) -> mode slot pop. */
void Command_DrawSelection(BattleCommandWork* work, u32 node_id, s32 x, s32 y,
                           s32 prio) {
    UiSprite_SetGlobalAlpha(work->alpha_124c);
    GpuModeSlotSet(0x2AC, reinterpret_cast<u32>(UiGpu_SetRenderMode(6, 1, 0)));
    UiSprite_DrawNode(2, 0x15, node_id, x, y, prio);
    GpuModeSlotSet(0x2AC, reinterpret_cast<u32>(UiGpu_SetRenderMode(6, 7, 0)));
    UiSprite_SetGlobalAlpha(1.0f);
}

} // namespace
} // namespace

// The four ledger entry points below live at smt4::ui scope so that their
// declarations in ui_scene_extras.h bind to these definitions.

// DECOMP_FUNC(0x002f150c, 4204)
extern "C" u32 __h18_lift_002f150c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002f150c");
extern "C" u32 __h18_lift_002f150c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r0;
    r0 = (r0) + (0x1000u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = (r0) + (0x1a0u);
    sp = (sp) - (0x5cu);
    r5 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r9) + (0x1000u);
    r0 = (r0) + (0x2b8u);
    r6 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r8 = (r0) + (r4);
    r0 = r6;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r7 = (r0) + (r5);
    r0 = 0x0u;
    r1 = 0xabu;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = r0;
    r2 = 0x4u;
    r1 = 0x19u;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r5 = 0xb5u;
    r3 = r8;
    r2 = 0x110u;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = 0xb6u;
    r3 = r8;
    r2 = (r4) + (0x5bu);
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = (r4) + (0x5cu);
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = (r4) + (0x5du);
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = 0x114u;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = (r4) + (0x5fu);
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = (r4) + (0x60u);
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = (r4) + (0x61u);
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = 0x118u;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = 0xb7u;
    r3 = r8;
    r2 = (r4) + (0x62u);
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = (r4) + (0x63u);
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = (r4) + (0x64u);
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = 0x11cu;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0xbbu;
    r2 = (r0) + (0x62u);
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r8;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r11 = (r9) + (0x5700u);
    r0 = _cfg_rd16s((r11 + 0x38u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    r0 = 0xc3u;
    r3 = r8;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r7);
    if (Z) { goto L_002f17d8; }
    r2 = (r0) + (0x5eu);
    r1 = 0x15u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_002f174c:;
    r0 = (r9) + (0x5400u);
    r0 = (r0) + (0x358u);
    r1 = 0x0u;
    _cfg_wr32((sp + 0x50u), r0);
    _cfg_wr32((sp + 0x8u), r1);
    r0 = _cfg_rd32(r0);
    s[17] = 0x3f800000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002f1c68; }
    s[16] = s[17];
    r0 = (r9) + (0x1000u);
    r0 = (r0) + (0x22cu);
    _cfg_wr32((sp + 0xcu), r0);
L_002f1780:;
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 3u));
    r5 = (r9) + ((r0 << 2u));
    r10 = (r5) + (0x5700u);
    r0 = _cfg_rd8((r10 + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f1c4c; }
    r0 = _cfg_rd16((r10 + 0x60u));
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_002f1b20; }
    r0 = _cfg_rd8((r11 + 0x5fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f17f4; }
    r1 = 0x1a0u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    goto L_002f1840;
L_002f17d8:;
    r2 = 0x122u;
    r1 = 0x15u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002f174c;
L_002f17f4:;
    r0 = 0x5780u;
    r0 = _cfg_rd32((r0 + r5));
    r1 = (r0) - (0x100u);
    r1 = (r1) - (0x3bu);
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (C && !Z) { r0 = (r0) - (0x100u); }
    if (C && !Z) { r0 = (r0) - (0x59u); }
    if (C && !Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (C && !Z) { goto L_002f1830; }
    r1 = 0x19eu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    goto L_002f1840;
L_002f1830:;
    r1 = 0x19fu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
L_002f1840:;
    r1 = 0xc9u;
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x9u;
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = _cfg_rd8((r10 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f1958; }
    r0 = _cfg_rd32((sp + 0xcu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r6 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r6 = (r6) + (0x1000u);
    r6 = (r6) + (0x2acu);
    r1 = _cfg_rd32(r6);
    r2 = (r6) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_002f18d8; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r0);
L_002f18d8:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0xceu;
    r2 = (r1) + (0xcfu);
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
    r4 = _cfg_rd32(r0);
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
    if (Z) { goto L_002f1950; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_002f1950:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_002f1958:;
    r0 = (r5) + (0x4000u);
    r0 = (r0) + (0x1780u);
    r4 = 0x0u;
    _cfg_wr32((sp + 0x54u), r0);
L_002f1968:;
    r0 = _cfg_rd8((r11 + 0x5fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f1990; }
    r1 = (r4) + (0x100u);
    r1 = (r1) + (0xa1u);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    goto L_002f19e4;
L_002f1990:;
    r0 = _cfg_rd32((sp + 0x54u));
    r0 = _cfg_rd32(r0);
    r1 = (r0) - (0x100u);
    r1 = (r1) - (0x3bu);
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (C && !Z) { r0 = (r0) - (0x100u); }
    if (C && !Z) { r0 = (r0) - (0x59u); }
    if (C && !Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (C && !Z) { goto L_002f19d0; }
    r1 = (r4) + (0x100u);
    r1 = (r1) + (0x3bu);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    goto L_002f19e4;
L_002f19d0:;
    r1 = (r4) + (0x100u);
    r1 = (r1) + (0x4au);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
L_002f19e4:;
    r0 = (r9) + ((r4 << 1u));
    r2 = _cfg_rd16s((r5 + 0xau));
    r1 = _cfg_rd16s((r5 + 0x8u));
    r0 = (r0) + (0x3400u);
    r2 = (r2) + (r7);
    r0 = _cfg_rd16((r0 + 0xf8u));
    r1 = (r1) + (r8);
    r3 = 0xd3u;
    r0 = __h18_call_002b6c80(r0, r1, r2, r3);
    r0 = _cfg_rd8((r10 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f1af8; }
    r0 = _cfg_rd32((sp + 0xcu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r6 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r6 = (r6) + (0x1000u);
    r6 = (r6) + (0x2acu);
    r1 = _cfg_rd32(r6);
    r2 = (r6) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_002f1a78; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r6 + 0x18u), r0);
L_002f1a78:;
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = 0xd8u;
    r2 = 0x124u;
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
    r5 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_002f1af0; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_002f1af0:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_002f1af8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_002f1968; }
    goto L_002f1c4c;
L_002f1b20:;
    r5 = (r5) + (0x4000u);
    r5 = (r5) + (0x1780u);
    r0 = 0x15u;
    r1 = _cfg_rd32(r5);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = 0x0u;
    _cfg_wr32(sp, r6);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd16s((r10 + 0x60u));
    r2 = (r2) + (r7);
    r1 = (r1) + (r8);
    r3 = 0xc9u;
    r0 = __h18_call_002b6a98(r0, r1, r2, r3);
    r0 = _cfg_rd8((r10 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f1c4c; }
    r0 = _cfg_rd32((sp + 0xcu));
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r10 = 0x44ea00u;
    r5 = r0;
    r2 = 0x0u;
    r1 = 0x1u;
    r4 = _cfg_rd32(r10);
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
    if (Z) { goto L_002f1bd4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002f1bd4:;
    r0 = _cfg_rd16s((r5 + 0xau));
    r1 = 0xceu;
    r2 = 0x124u;
    r0 = (r0) + (r7);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r5 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = _cfg_rd32(r10);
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
    if (Z) { goto L_002f1c44; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_002f1c44:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_002f1c4c:;
    r0 = _cfg_rd32((sp + 0x50u));
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((sp + 0x8u), r0);
    if (N != V) { goto L_002f1780; }
L_002f1c68:;
    r5 = (r9) + (0x3400u);
    r5 = (r5) + (0xcu);
    r4 = 0x0u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r5 = (r6) + (r0);
    r1 = 0x1u;
    r0 = r9;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    r10 = 0x11eu;
    s[16] = 0x0u;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r11 = (r10) | (_cfg_asr32(r10, 4u));
    if (Z) { goto L_002f1d9c; }
    r1 = 0x1u;
    r0 = r9;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002f2154; }
    r1 = 0x1u;
    r0 = r9;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002f22bc; }
    r1 = 0x1u;
    r0 = r9;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002f2430; }
    r1 = 0x1u;
    r0 = r9;
    r0 = __h18_call_00297f40(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002f1d90; }
    r1 = (0x2f1d14u) + (0x288u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x11cu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x3u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002b7118(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd16s((r4 + 0x8u));
    r2 = _cfg_rd16s(r2);
    r0 = (r2) - (r0);
    r0 = (r0) + ((r0 >> 31u));
    r4 = (r1) + (_cfg_asr32(r0, 1u));
    r1 = (r10) + (0x10u);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = (r8) + (r4);
    s[0] = r0;
    r1 = (r1) + (r7);
    s[1] = r1;
    s[2] = s[16];
    s[4] = s[17];
    r1 = 0x72e027ffu;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r2 = (sp) + (0x10u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[3] = s[2];
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_002f1d90:;
    sp = (sp) + (0x5cu);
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
L_002f1d9c:;
    r6 = 0xc3u;
    r3 = r8;
    r2 = r10;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = r11;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r11 = (r9) + (0x3000u);
    r0 = _cfg_rd32((r11 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f1e64; }
    r0 = 0x0u;
    r6 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32((r11 + 0x5cu));
    r0 = (r0) + (0x9100u);
    r0 = (r0) + (0x7u);
    r0 = _cfg_rd8s((r1 + r0));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r10 = r0;
    if (Z) { goto L_002f1fc0; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_002f2020; }
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r5)));
    r0 = r4;
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x2f1e48u) + (0x160u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002f2058;
L_002f1e64:;
    r0 = 0x1u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r6 = r0;
    _cfg_wr32(sp, r0);
    if (Z) { goto L_002f1e84; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_002f1eac; }
    goto L_002f1ee8;
L_002f1e84:;
    r2 = (0x2f1e8cu) + (0x120u);
    r1 = (0x2f1e90u) + (0x118u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r5 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0025cec4(r0, r1, r2, r3);
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r6 = 0x0u;
    goto L_002f205c;
L_002f1eac:;
    /* nop/hint */
    r0 = __h18_call_0025ce8c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002f1ee8; }
    r2 = (0x2f1ec8u) + (0xecu);
    r1 = (0x2f1eccu) + (0xdcu);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r5 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_0025ce6c(r0, r1, r2, r3);
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r6 = 0x0u;
    goto L_002f205c;
L_002f1ee8:;
    r4 = 0x2u;
    r0 = __h18_call_0025ce8c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x1u; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_002f1f4c; }
    r0 = (r5) - (r4);
    r0 = (r0) + (0x1u);
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = r4;
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x2f1f30u) + (0x78u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0029ac70(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002f2058;
L_002f1f4c:;
    r0 = _cfg_rd32((r11 + 0x5cu));
    r1 = (r5) - (r4);
    r4 = 0x341cu;
    r0 = (r9) + ((r0 << 4u));
    r0 = (r0) + ((r1 << 1u));
    r4 = _cfg_rd16s((r0 + r4));
    r0 = r4;
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x2f1f78u) + (0x30u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0029ac70(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002f2058;
L_002f1fc0:;
    r0 = _cfg_rd16((r10 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0xau));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002f1ff0; }
    r2 = (0x2f1fdcu) - (0x30u);
    r1 = (0x2f1fe0u) - (0x38u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002f2000;
L_002f1ff0:;
    r2 = (0x2f1ff8u) - (0x44u);
    r1 = (0x2f1ffcu) - (0x54u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_002f2000:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { goto L_002f205c; }
    r0 = _cfg_rd16((r10 + 0x46u));
    r0 = __h18_call_0024504c(r0, r1, r2, r3);
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r6 = 0x0u;
    goto L_002f205c;
L_002f2020:;
    r0 = _cfg_rd32((r11 + 0x5cu));
    r4 = 0x341au;
    r0 = (r9) + ((r0 << 4u));
    r0 = (r0) + ((r5 << 1u));
    r4 = _cfg_rd16s((r0 + r4));
    r0 = r4;
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x2f2048u) - (0xa0u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0029abc0(r0, r1, r2, r3);
L_002f2058:;
    r5 = r0;
L_002f205c:;
    r1 = 0x12eu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[2] = s[16];
    r1 = (r1) + (r7);
    r0 = (r0) + (r8);
    s[1] = r1;
    s[0] = r0;
    s[4] = s[17];
    s[3] = s[2];
    r1 = 0x72e027ffu;
    r2 = (sp) + (0x10u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x12fu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002f20ec; }
    r1 = 0x0u;
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0xc9u;
    r2 = (r1) + (r7);
    r1 = (r0) + (r8);
    r0 = r4;
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002f2108;
L_002f20ec:;
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0xc9u;
    r2 = (r1) + (r7);
    r1 = (r0) + (r8);
    r0 = r4;
    r0 = __h18_call_002b70f0(r0, r1, r2, r3);
L_002f2108:;
    r1 = 0x129u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = 0x4u;
    r4 = (sp) + (0x4u);
    r3 = (0x2f2124u) + (0x300u);
    r1 = 0xc9u;
    _cfg_wr32(sp, r2);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r5);
    }
    r3 = 0x1u;
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r1) + (r7);
    r1 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    sp = (sp) + (0x5cu);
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
L_002f2154:;
    r4 = 0xc3u;
    r3 = r8;
    r2 = r10;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r8;
    r2 = r11;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r4);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_002f21cc; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r5;
    /* nop/hint */
    r0 = __h18_call_0028d58c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002f21e0;
L_002f21cc:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0028d4f0(r0, r1, r2, r3);
L_002f21e0:;
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = r4;
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x2f21f8u) - (0x250u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x12eu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd16s((r0 + 0x8u));
    s[2] = s[16];
    r0 = (r1) + (r7);
    r1 = (r2) + (r8);
    s[1] = r0;
    s[0] = r1;
    s[4] = s[17];
    s[3] = s[2];
    r1 = 0x72e027ffu;
    r2 = (sp) + (0x10u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x12fu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr32(sp, r5);
    _cfg_wr32((sp + 0x4u), r5);
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0xc9u;
    r2 = (r1) + (r7);
    r1 = (r0) + (r8);
    r0 = r4;
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    r1 = 0x129u;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x4u;
    r3 = (0x2f2290u) + (0x194u);
    r2 = 0xc9u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r5);
    }
    r3 = 0x1u;
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r1) + (r7);
    r1 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    sp = (sp) + (0x5cu);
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
L_002f22bc:;
    r0 = 0xc3u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r8;
    r2 = r10;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r9) + ((r5 << 1u));
    r4 = 0x3480u;
    r1 = 0x0u;
    r4 = _cfg_rd16s((r0 + r4));
    r0 = r4;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x2f2300u) - (0x358u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0028fde4(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x12eu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[2] = s[16];
    r1 = (r1) + (r7);
    r0 = (r0) + (r8);
    s[1] = r1;
    s[0] = r0;
    s[4] = s[17];
    s[3] = s[2];
    r1 = 0x72e027ffu;
    r2 = (sp) + (0x10u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x12fu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0xc9u;
    r2 = (r1) + (r7);
    r1 = (r0) + (r8);
    r0 = r4;
    r0 = __h18_call_002be548(r0, r1, r2, r3);
    r6 = 0x12du;
    r0 = 0x15u;
    r1 = r6;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = (0x2f23a4u) + (0x88u);
    r4 = 0xc9u;
    r2 = 0x1u;
    _cfg_wr32((sp + 0x8u), r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    }
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0x1u;
    r2 = (r1) + (r7);
    r1 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    r1 = r6;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x4u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r1 = (sp) + (0x8u);
    r2 = (0x2f23ecu) + (0x38u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = 0x1u;
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r2 = (r1) + (r7);
    r1 = (r0) + (r8);
    r0 = 0x2u;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    sp = (sp) + (0x5cu);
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
L_002f2430:;
    r0 = 0xc3u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r8;
    r2 = r10;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    if (Z) { r6 = 0x0u; }
    if (Z) { r4 = r6; }
    if (Z) { goto L_002f249c; }
    r0 = (r5) & (0xffu);
    r0 = __h18_call_0025cdf8(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x2f248cu) + (0xe8u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002f24ec;
L_002f249c:;
    r0 = (r4) + (0x2eu);
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002f24e0; }
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (!Z) { r6 = (r6) + (0x1u); }
    if (!Z) { goto L_002f24e0; }
    r0 = (r4) & (0xffu);
    r0 = __h18_call_0025cdf8(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x2f24d0u) + (0xa4u);
    r0 = (sp) + (0x10u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002f24ec;
L_002f24e0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_002f249c; }
L_002f24ec:;
    r1 = 0x12eu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r0 + 0x8u));
    s[2] = s[16];
    r0 = (r2) + (r7);
    r1 = (r1) + (r8);
    s[1] = r0;
    s[0] = r1;
    s[4] = s[17];
    s[3] = s[2];
    r1 = 0x72e027ffu;
    r2 = (sp) + (0x10u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r1 = 0x12fu;
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r3 = 0xc9u;
    r2 = (r1) + (r7);
    r1 = (r0) + (r8);
    r0 = (~(0x2u));
    r0 = __h18_call_002b6f74(r0, r1, r2, r3);
    sp = (sp) + (0x5cu);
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
#if 0
// Original partial readable draft retained for reconstruction; not compiled.
void ui_func_002f150c(BattleCommandWork* work) {
    // Anchor sprites: 0x11A0 then 0x12B8; the two positions are summed into
    // (ex, ey) at 0x002F1528..0x002F1558.
    const s32 x0 = UiAnimSprite_GetPosX(&work->sprite_11a0);
    const s32 y0 = UiAnimSprite_GetPosY(&work->sprite_11a0);
    const s32 x1 = UiAnimSprite_GetPosX(&work->sprite_12b8);
    const s32 y1 = UiAnimSprite_GetPosY(&work->sprite_12b8);
    const s32 ex = x1 + x0;                                  // r8
    const s32 ey = y1 + y0;                                  // r7

    // Fixed command-ring chrome.  Every id below is the literal loaded before
    // the corresponding 0x002BF460/0x002BF558 call in 0x002F1578..0x002F1710.
    UiSprite_DrawPanel(2, 0x19, 4, 0, 0, 0xAB);              // 0x002F1578
    UiSprite_DrawNode(2, 0x15, 0x110, ex, ey, 0xB5);         // 0x002F1598
    UiSprite_DrawNode(2, 0x15, 0x111, ex, ey, 0xB6);         // 0x002F15B8
    UiSprite_DrawNode(2, 0x15, 0x112, ex, ey, 0xB6);         // 0x002F15D4
    UiSprite_DrawNode(2, 0x15, 0x113, ex, ey, 0xB6);         // 0x002F15F0
    UiSprite_DrawNode(2, 0x15, 0x114, ex, ey, 0xB6);         // 0x002F160C
    UiSprite_DrawNode(2, 0x15, 0x115, ex, ey, 0xB6);         // 0x002F1628
    UiSprite_DrawNode(2, 0x15, 0x116, ex, ey, 0xB6);         // 0x002F1644
    UiSprite_DrawNode(2, 0x15, 0x117, ex, ey, 0xB6);         // 0x002F1660
    UiSprite_DrawNode(2, 0x15, 0x118, ex, ey, 0xB6);         // 0x002F167C
    UiSprite_DrawNode(2, 0x15, 0x119, ex, ey, 0xB7);         // 0x002F169C
    UiSprite_DrawNode(2, 0x15, 0x11A, ex, ey, 0xB7);         // 0x002F16B8
    UiSprite_DrawNode(2, 0x15, 0x11B, ex, ey, 0xB7);         // 0x002F16D4
    UiSprite_DrawNode(2, 0x15, 0x11C, ex, ey, 0xB5);         // 0x002F16F0
    UiSprite_DrawNode(2, 0x15, 0x11D, ex, ey, 0xBB);         // 0x002F1710

    // Touch region at work+0x5738: state 1/2 selects the pressed variant
    // (0x002F1718..0x002F1738).
    const s16 touch_handle = *reinterpret_cast<const s16*>(
        reinterpret_cast<const u8*>(work) + 0x5738);
    const s32 touch = UiTouch_GetRegionTouchState(touch_handle);
    if (touch == 1 || touch == 2) {
        UiSprite_DrawNode(2, 0x15, 0x122, ex, ey, 0xC3);     // 0x002F17D8
    } else {
        UiSprite_DrawNode(2, 0x15, 0x121, ex, ey, 0xC3);     // 0x002F1748
    }

    // Row loop.  Count at work+0x5758, records at work+0x5700, stride 0x2C
    // (0x002F1760..0x002F178C).
    const s32 count = work->count_5758;
    for (s32 i = 0; i < count; ++i) {
        // Slot arithmetic exactly as in the listing: work + i*0x2C, then the
        // record fields at +0x5700+0x60/+0x78/+0x88 (0x002F178C..0x002F17A0).
        u8* const entry = reinterpret_cast<u8*>(work) + 0x5700 + i * 0x2C;
        const u16 entry_id = *reinterpret_cast<const u16*>(entry + 0x60);
        if (entry[0x78] == 0) {                              // 0x002F1794
            continue;
        }
        void* unit = Battle_GetTalkUnit(entry_id);           // 0x002F17A0
        const u8 unit_flags = *reinterpret_cast<const u8*>(
            static_cast<const u8*>(unit) + 3);
        if ((unit_flags & 1) != 0) {                         // 0x002F17AC
            // Icon anchor: variant 0x1A0, otherwise 0x19E for the two id
            // ranges and 0x19F for everything else (0x002F17B4..0x002F1838).
            u32 node_id;
            if (work->variant_575f != 0) {
                node_id = 0x1A0;
            } else {
                const u32 value = *reinterpret_cast<const u32*>(
                    reinterpret_cast<const u8*>(work) + 0x5780 + i * 0x2C);
                if (value - 0x13B <= 4 || value - 0x159 <= 3) {
                    node_id = 0x19E;
                } else {
                    node_id = 0x19F;
                }
            }
            const CommandLayoutNode* node =
                static_cast<const CommandLayoutNode*>(
                    UiLayout_GetNode(0x15, node_id));
            UiSprite_DrawPanel(2, 0x15, 9, node->x + ex, node->y + ey, 0xC9);

            // 0x002F18D8: the 0x19D selection quad uses the icon node's
            // anchor, not the raw ring origin.
            if (entry[0x88] != 0) {                          // 0x002F1868
                Command_DrawSelection(work, 0x19D,
                                      node->x + ex, node->y + ey, 0xCE);
            }

            // Five party-slot icons under the row (0x002F1958..0x002F1B00).
            for (s32 j = 0; j < 5; ++j) {
                u32 id;
                if (work->variant_575f != 0) {
                    id = static_cast<u32>(0x1A1 + j);        // 0x002F1974
                } else {
                    const u32 value = *reinterpret_cast<const u32*>(
                        reinterpret_cast<const u8*>(work) + 0x5780 + i * 0x2C);
                    if (value - 0x13B <= 4 || value - 0x159 <= 3) {
                        id = static_cast<u32>(0x13B + j);    // 0x002F19B4
                    } else {
                        id = static_cast<u32>(0x14A + j);    // 0x002F19D0
                    }
                }
                const CommandLayoutNode* slot_node =
                    static_cast<const CommandLayoutNode*>(
                        UiLayout_GetNode(0x15, id));
                const u16 slot = work->party_ids_34f8[j];
                UiSkill_DrawRowIcon(slot, slot_node->x + ex,
                                    slot_node->y + ey, 0xD3);
                if (entry[0x88] != 0) {                      // 0x002F1A08
                    Command_DrawSelection(work, 0x124,
                                          slot_node->x + ex,
                                          slot_node->y + ey, 0xD8);
                }
            }
        } else {
            // Unavailable row: draw the generic icon at the id from +0x80
            // (0x002F1B20..0x002F1B54), then a single 0x124 marker at that
            // node's anchor (0x002F1BD4), with no party-slot loop.
            const u32 id = *reinterpret_cast<const u32*>(
                reinterpret_cast<const u8*>(work) + 0x5780 + i * 0x2C);
            const CommandLayoutNode* node =
                static_cast<const CommandLayoutNode*>(UiLayout_GetNode(0x15, id));
            UiSkill_DrawItemIconAndCount(entry_id, node->x + ex,
                                         node->y + ey, 0xC9, 0);
            if (entry[0x88] != 0) {                          // 0x002F1B58
                node = static_cast<const CommandLayoutNode*>(
                    UiLayout_GetNode(0x15, id));             // 0x002F1B80
                Command_DrawSelection(work, 0x124,
                                      node->x + ex, node->y + ey, 0xCE);
            }
        }
    }

    // Scroll cursor: work+0x340C, scroll + selected gives the absolute row
    // (0x002F1C68..0x002F1C90).
    UiListCursor* cursor = work->cursor_340c;
    const s32 scroll = UiListCursor_GetScrollOffset(cursor);
    const s32 selected = UiListCursor_GetSelectedRow(cursor);
    const s32 row = scroll + selected;                       // r5
    const s32 state = Battle_CommandState(work, 1);          // 0x002F1C94

    if (state == 1) {
        // Attack/command page (0x002F1D9C..0x002F2148).  The second id is
        // `0x11E | (0x11E >> 4)` = 0x11F (0x002F1C98..0x002F1CA8).
        UiSprite_DrawNode(2, 0x15, 0x11E, ex, ey, 0xC3);
        UiSprite_DrawNode(2, 0x15, 0x11F, ex, ey, 0xC3);

        const s32 actor = *reinterpret_cast<const s32*>(
            reinterpret_cast<const u8*>(work) + 0x305C);     // [fp+0x5C]
        char text[0x40] = {};
        s32 value = 0;                                       // r5
        s32 bars = 1;                                        // r6
        s32 target_id = 0;                                   // r4
        // 0x002F1DE8/0x002F1E64: the stack draw-bars gate is 0 on the actor
        // path and 1 on the non-actor path (both paths keep r6 = 1).
        const s32 draw_bars_gate = (actor == 0) ? 1 : 0;

        if (actor != 0) {
            // Actor path: the camp work holds a row byte at +0x9107+actor
            // which 0x002A89E4 turns into the actor record.
            u8* camp = Camp_GetGlobalWork();                 // 0x002F1DF4
            const s8 actor_row = *reinterpret_cast<const s8*>(
                camp + 0x9107 + actor);                      // 0x002F1DFC
            void* const record = Camp_GetActorRecord(actor_row); // 0x002F1E08
            if (row == 0) {
                // 0x002F1FC0..0x002F201C: talk-entry category selects the
                // caption, then the record's +0x46 id drives the icon.
                const u16 talk_id = *reinterpret_cast<const u16*>(
                    static_cast<const u8*>(record) + 0x46);
                const u8* talk = static_cast<const u8*>(
                    Battle_GetTalkEntry(talk_id));
                UiFont_FormatString(text, talk[0x0A] == 1 ? "Shoot" : "Attack");
                value = 0;
                if (record != nullptr) {
                    target_id = UiRow_GetGroupIcon(talk_id);
                    bars = 0;
                }
            } else {
                // 0x002F1E18..0x002F1F48: flags bit 0x40 selects the plain
                // row id, otherwise the indexed +0x341A table.
                const void* global = Ui_GetGlobalWork();
                const u32 flags = *reinterpret_cast<const u32*>(
                    static_cast<const u8*>(global) + 0x44A8);
                if ((flags & 0x40) != 0) {
                    target_id = row;
                } else {
                    target_id = *reinterpret_cast<const s16*>(
                        reinterpret_cast<const u8*>(work) + 0x341A +
                        actor * 0x10 + row * 2);
                }
                UiFont_FormatString(text, "%s", Ui_GetRowName(target_id));
                value = Party_GetDemonActiveIndex(static_cast<s16>(target_id));
            }
        } else if (row == 0) {
            UiFont_FormatString(text, "Attack");             // 0x002F1E90
            target_id = Battle_ScriptRowA();                 // 0x002F1E9C
            bars = 0;                                        // 0x002F1EA4
        } else if (row == 1) {
            if (Battle_ScriptRowB()) {                       // 0x002F1EB0
                UiFont_FormatString(text, "Shoot");          // 0x002F1ECC
                target_id = Battle_ScriptRowC();             // 0x002F1ED8
                bars = 0;
            } else {
                // Fall through to the generic indexed path with r4 = 1.
                const s32 base = 1;
                const void* global = Ui_GetGlobalWork();
                const u32 flags = *reinterpret_cast<const u32*>(
                    static_cast<const u8*>(global) + 0x44A8);
                if ((flags & 0x40) != 0) {
                    target_id = row - base + 1;              // 0x002F1F18
                } else {
                    target_id = *reinterpret_cast<const s16*>(
                        reinterpret_cast<const u8*>(work) + 0x341C +
                        (row - base) * 2);                   // 0x002F1F60
                }
                UiFont_FormatString(text, "%s", Ui_GetRowName(target_id));
                value = Party_GetDemonOrderNumber(
                    static_cast<s16>(target_id), 1);
            }
        } else {
            // 0x002F1EE8..0x002F1F90: r4 is 1 or 2 depending on the script
            // row-B query, and the indexed table is +0x341C.
            const s32 base = Battle_ScriptRowB() ? 2 : 1;
            const void* global = Ui_GetGlobalWork();
            const u32 flags = *reinterpret_cast<const u32*>(
                static_cast<const u8*>(global) + 0x44A8);
            if ((flags & 0x40) != 0) {
                target_id = row - base + 1;                  // 0x002F1F10
            } else {
                target_id = *reinterpret_cast<const s16*>(
                    reinterpret_cast<const u8*>(work) + 0x341C +
                    (row - base) * 2);                       // 0x002F1F60
            }
            UiFont_FormatString(text, "%s", Ui_GetRowName(target_id));
            value = Party_GetDemonOrderNumber(static_cast<s16>(target_id), 1);
        }

        Command_DrawCaption(text, ex, ey);                   // 0x002F205C
        const CommandLayoutNode* icon =
            static_cast<const CommandLayoutNode*>(UiLayout_GetNode(0x15, 0x12F));
        if (bars != 0) {
            UiParty_DrawDemonBars(static_cast<s16>(target_id),
                                  icon->x + ex, icon->y + ey, 0xC9,
                                  draw_bars_gate, 0);
        } else {
            UiSkill_DrawRowIconAlt(static_cast<u16>(target_id),
                                   icon->x + ex, icon->y + ey, 0xC9);
        }
        Command_DrawValue(value, ex, ey);                    // 0x002F2108
        return;
    }

    if (state == 2) {
        // Skill/item page (0x002F2154..0x002F22B8), same 0x11E/0x11F pair.
        UiSprite_DrawNode(2, 0x15, 0x11E, ex, ey, 0xC3);
        UiSprite_DrawNode(2, 0x15, 0x11F, ex, ey, 0xC3);

        const void* global = Ui_GetGlobalWork();
        s32 target_id;
        const u32 flags = *reinterpret_cast<const u32*>(
            static_cast<const u8*>(global) + 0x44A8);
        if ((flags & 0x40) != 0) {
            // 0x002F21B0 reloads the work pointer before the id lookup.
            target_id = UiParty_GetSpareId(
                const_cast<void*>(Ui_GetGlobalWork()), row);
        } else {
            // 0x002F21CC
            target_id = UiParty_GetSpareIdAlt(
                const_cast<void*>(Ui_GetGlobalWork()));
        }
        char text[0x40] = {};
        UiFont_FormatString(text, "%s", Ui_GetRowName(target_id));
        Command_DrawCaption(text, ex, ey);
        const CommandLayoutNode* icon =
            static_cast<const CommandLayoutNode*>(UiLayout_GetNode(0x15, 0x12F));
        UiParty_DrawDemonBars(static_cast<s16>(target_id),
                              icon->x + ex, icon->y + ey, 0xC9, 0, 0);
        Command_DrawValue(0, ex, ey);
        return;
    }

    if (state == 7) {
        // Enemy/row page (0x002F22BC..0x002F2410).
        UiSprite_DrawNode(2, 0x15, 0x11E, ex, ey, 0xC3);
        const s16 target_id = work->row_ids_3480[row];
        char text[0x40] = {};
        UiFont_FormatString(text, "%s", Quest_GetObjectiveName(
            static_cast<u16>(target_id)));
        const s32 value = UiRow_GetValue(target_id);
        Command_DrawCaption(text, ex, ey);

        const CommandLayoutNode* icon =
            static_cast<const CommandLayoutNode*>(UiLayout_GetNode(0x15, 0x12F));
        Quest_DrawObjectiveIcon(static_cast<u16>(target_id),
                                icon->x + ex, icon->y + ey, 0xC9);

        const CommandLayoutNode* mark =
            static_cast<const CommandLayoutNode*>(UiLayout_GetNode(0x15, 0x12D));
        UiFont_DrawFormatted(2, mark->x + ex, mark->y + ey, 1, 1, 0xC9,
                             "*", 0);
        UiFont_DrawFormatted(2, mark->x + ex, mark->y + ey, 1, 4, 0xC9,
                             "%d", value);
        return;
    }

    if (state == 3) {
        // Group page (0x002F2430..0x002F2570).
        UiSprite_DrawNode(2, 0x15, 0x11E, ex, ey, 0xC3);
        const void* global = Ui_GetGlobalWork();
        const u32 flags = *reinterpret_cast<const u32*>(
            static_cast<const u8*>(global) + 0x44A8);
        char text[0x40] = {};
        if ((flags & 0x1000) != 0) {
            UiFont_FormatString(text, "%s",
                                Ui_GetGroupName(static_cast<u32>(row) & 0xFF));
        } else {
            s32 found = 0;                                   // r6
            for (s32 g = 0; g < 6; ++g) {                    // r4
                if (!Battle_CheckFlag(g + 0x2E)) {
                    continue;
                }
                if (found != row) {
                    ++found;
                    continue;
                }
                UiFont_FormatString(text, "%s",
                                    Ui_GetGroupName(static_cast<u32>(g) & 0xFF));
                break;
            }
        }
        Command_DrawCaption(text, ex, ey);
        const CommandLayoutNode* icon =
            static_cast<const CommandLayoutNode*>(UiLayout_GetNode(0x15, 0x12F));
        // 0x002F2560: mvn r0,#2 -> -3, not -2.
        UiParty_DrawDemonBars(-3, icon->x + ex, icon->y + ey, 0xC9, 0, 0);
        return;
    }

    if (state == 11) {
        // "Analyze" label centered inside node 0x11C (0x002F1D0C..0x002F1D90).
        char text[0x40] = {};
        UiFont_FormatString(text, "Analyze");
        const CommandLayoutNode* node =
            static_cast<const CommandLayoutNode*>(UiLayout_GetNode(0x15, 0x11C));
        const s32 width = UiText_MeasureWidth(text, 3);
        s32 offset = *node->width - width;
        offset += static_cast<u32>(offset) >> 31;
        const s32 cx = ex + node->x + (offset >> 1);
        const CommandLayoutNode* anchor =
            static_cast<const CommandLayoutNode*>(UiLayout_GetNode(0x15, 0x12E));
        UiFont_DrawText(3, 0x72E027FFu, text,
                        static_cast<f32>(cx),
                        static_cast<f32>(ey + anchor->y),
                        0.0f, 0.0f, 1.0f);
        return;
    }
}
#endif

// ---------------------------------------------------------------------------
// 0x00243E8C: effect-menu option-row renderer (effMenu.cpp)
// ---------------------------------------------------------------------------

namespace {

/** List node allocated through 0x002C34A4 and linked by 0x002573EC.  The
 *  listing stores the node type at +0x04 and up to six words at +0x08
 *  (0x00244904..0x00244924 and the identical blocks at 0x0024496C..0x00244990,
 *  0x00244A00..0x00244A0C, 0x00244B3C..0x00244B5C, 0x00244C88..0x00244CB0,
 *  0x00244CDC..0x00244CFC and 0x00244D38..0x00244E54). */
struct EffMenuListNode {
    u32 field_00;
    u32 type_04;                    // +0x04: 4 (bar) or 6 (sprite)
    u32 field_08[6];                // +0x08..+0x1C
};
static_assert(offsetof(EffMenuListNode, type_04) == 0x04);
static_assert(offsetof(EffMenuListNode, field_08) == 0x08);

void EffMenu_PushNode(u32 type, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f) {
    // 0x002448F8..0x00244900 stores [sp]=0x10 (a4) and [sp+4]=1 (flag).
    EffMenuListNode* node = static_cast<EffMenuListNode*>(
        AsdWork_Alloc(0x10000, 0x100, 0, 0x68, 0x10, 1));
    node->type_04 = type;
    node->field_08[0] = a;
    node->field_08[1] = b;
    node->field_08[2] = c;
    node->field_08[3] = d;
    node->field_08[4] = e;
    node->field_08[5] = f;
    UiEffectList_Push(node, 3);
}

/** Color word expansion used by the three-bar loop at 0x00244A98..0x00244AFC:
 *  v | v<<16 | 0xFF000000 | v<<8. */
u32 EffMenu_ExpandColor(u32 value) {
    return (value | (value << 16)) | (0xFF000000u | (value << 8));
}

/** Clamp a float loaded from the scene to [0,1] (0x0024461C..0x00244688). */
f32 Clamp01(f32 value) {
    if (value < 0.0f) {
        return 0.0f;
    }
    if (value > 1.0f) {
        return 1.0f;
    }
    return value;
}

} // namespace

// DECOMP_FUNC(0x00243e8c, 4216)
extern "C" u32 __h18_lift_00243e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00243e8c");
extern "C" u32 __h18_lift_00243e8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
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
    sp -= 48u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r4);
    _cfg_wr32(sp + 16u, r5);
    _cfg_wr32(sp + 20u, r6);
    _cfg_wr32(sp + 24u, r7);
    _cfg_wr32(sp + 28u, r8);
    _cfg_wr32(sp + 32u, r9);
    _cfg_wr32(sp + 36u, r10);
    _cfg_wr32(sp + 40u, r11);
    _cfg_wr32(sp + 44u, lr);
    r4 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x38u);
    r0 = _cfg_rd32((sp + 0x58u));
    s[19] = 0x0u;
    s[18] = 0x3f800000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { s[16] = s[19]; }
    r0 = 0x400001u;
    _cfg_wr32((sp + 0x30u), r0);
    if (Z || (N != V)) { goto L_00243ec8; }
    s[0] = _cfg_rd32((sp + 0x58u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[18]) / _cfg_f32(s[0]));
L_00243ec8:;
    s[2] = _cfg_rd32((r4 + 0x4u));
    r2 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x8u), s[2]);
    _cfg_wr32((sp + 0x1cu), s[19]);
    r0 = _cfg_rd8(r4);
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r6 = 0x1u;
    if (Z) { goto L_00243fa8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr8(r4, r0); }
    if (Z) { goto L_00243fc8; }
L_00243f00:;
    r1 = _cfg_rd32((r4 + 0x8u));
    r7 = 0x44ea80u;
    r0 = (sp) + (0x1cu);
    r3 = (r0) + ((r6 << 2u));
    _cfg_wr32((r2 + (r6 << 2u)), r1);
    _cfg_wr32(r3, s[18]);
    r3 = _cfg_rd32((r7 + 0x50u));
    r0 = 0x4d8f40u;
    (void)_cfg_sub_f(r3, r6, N, Z, C, V);
    if (C && !Z) { _cfg_wr32((r7 + 0x50u), r6); }
    r5 = _cfg_rd32((r7 + 0x50u));
    r3 = (r4) + (0x18u);
    r2 = _cfg_rd32((r2 + (r5 << 2u)));
    r2 = (r2) | (0xff000000u);
    _cfg_wr32((r7 + 0x5cu), r2);
    r2 = (sp) + (0x1cu);
    r9 = (r2) + ((r5 << 2u));
    r2 = _cfg_rd32(r9);
    _cfg_wr32((r7 + 0x84u), r2);
    s[3] = _cfg_rd32(r4);
    s[4] = _cfg_rd32((r4 + 0x10u));
    { u32 _b = r3;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    }
    r3 = (r0) + (0x368u);
    _cfg_wr32((r0 + 0x350u), s[3]);
    _cfg_wr32((r0 + 0x354u), s[2]);
    _cfg_wr32((r0 + 0x358u), r1);
    _cfg_wr32((r0 + 0x35cu), s[0]);
    _cfg_wr32((r0 + 0x360u), s[4]);
    _cfg_wr32((r0 + 0x364u), s[1]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
    r1 = _cfg_rd32((r4 + 0x20u));
    _cfg_wr32((r0 + 0x370u), r1);
    r1 = _cfg_rd32((sp + 0x54u));
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r1 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r0 + 0x380u), r1);
    r0 = (r0) + (0x374u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = _cfg_rd8((r7 + 0x9u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00244018; }
    goto L_00244000;
L_00243fa8:;
    _cfg_wr32((sp + 0xcu), s[0]);
    r0 = _cfg_rd32((r4 + 0x10u));
    r6 = 0x2u;
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    _cfg_wr32((sp + 0x20u), r0);
    if (!Z && (N == V)) { _cfg_wr32((sp + 0x20u), s[18]); }
    if (!Z && (N == V)) { _cfg_wr32((r4 + 0x10u), s[18]); }
    goto L_00243f00;
L_00243fc8:;
    _cfg_wr32((sp + 0xcu), s[0]);
    r0 = _cfg_rd32((r4 + 0x10u));
    r6 = 0x3u;
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x10u), s[1]);
    r1 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    _cfg_wr32((sp + 0x24u), r1);
    if (!Z && (N == V)) { _cfg_wr32((sp + 0x20u), s[18]); }
    if (!Z && (N == V)) { _cfg_wr32((r4 + 0x10u), s[18]); }
    (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32((sp + 0x24u), s[18]); }
    if (!Z && (N == V)) { _cfg_wr32((r4 + 0x18u), s[18]); }
    goto L_00243f00;
L_00244000:;
    r0 = 0x44fca8u;
    r0 = __h18_call_0024dfa4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x44f970u; }
    if (Z) { r0 = __h18_call_0024dfa4(r0, r1, r2, r3); }
L_00244018:;
    r0 = _cfg_rd32((r7 + 0x4cu));
    r8 = 0x4d92b4u;
    r10 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002445fc; }
    r0 = _cfg_rd32((r7 + 0x58u));
    r11 = 0x400003u;
    s[17] = 0x41200000u;
    s[20] = 0x42c80000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00244058; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002442bc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_002445fc; }
    goto L_00244544;
L_00244058:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024417c; }
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (Z) { goto L_0024417c; }
    r0 = 0x3u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0024409c; }
    r0 = 0x3u;
    r0 = __h18_call_0024df94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002440b4; }
L_0024409c:;
    r0 = 0x7u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002440e0; }
    goto L_002440cc;
L_002440b4:;
    r0 = 0x4u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00244144; }
    goto L_00244124;
L_002440cc:;
    r0 = 0x18u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002440ec; }
L_002440e0:;
    s[0] = _cfg_rd32((r7 + 0x84u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[16]) * _cfg_f32(s[17])));
    goto L_00244174;
L_002440ec:;
    r0 = 0x8u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00244118; }
    r0 = 0x1cu;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = _cfg_rd32((r7 + 0x84u)); }
    if (Z) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16])); }
    if (Z) { goto L_00244174; }
L_00244118:;
    s[0] = _cfg_rd32((r7 + 0x84u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[16]) * _cfg_f32(s[20])));
    goto L_00244174;
L_00244124:;
    r0 = 0x4u;
    r0 = __h18_call_0024df94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0024417c; }
L_00244144:;
    r0 = 0x7u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0024416c; }
    r0 = 0x18u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002441c0; }
L_0024416c:;
    s[0] = _cfg_rd32((r7 + 0x84u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[16]) * _cfg_f32(s[17])));
L_00244174:;
    _cfg_wr32((r7 + 0x84u), s[0]);
    _cfg_wr32((sp + 0x30u), r11);
L_0024417c:;
    r0 = 0x5u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00244218; }
    goto L_002441f8;
L_002441c0:;
    r0 = 0x8u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002441ec; }
    r0 = 0x1cu;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = _cfg_rd32((r7 + 0x84u)); }
    if (Z) { s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[16])); }
    if (Z) { goto L_00244174; }
L_002441ec:;
    s[0] = _cfg_rd32((r7 + 0x84u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[16]) * _cfg_f32(s[20])));
    goto L_00244174;
L_002441f8:;
    r0 = 0x5u;
    r0 = __h18_call_0024df94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00244230; }
L_00244218:;
    r0 = _cfg_rd32((r7 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r0) - (0x1u); }
    if (Z || (N != V)) { goto L_002445fc; }
L_00244228:;
    _cfg_wr32((r7 + 0x50u), r0);
    goto L_002445fc;
L_00244230:;
    r0 = 0x6u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00244264; }
    r0 = 0x6u;
    r0 = __h18_call_0024df94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00244280; }
L_00244264:;
    r0 = _cfg_rd32((r7 + 0x50u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (C) { r0 = _cfg_rd32((r7 + 0x58u)); }
    r0 = (r0) + (0x1u);
    if (!C) { goto L_00244228; }
L_00244278:;
    _cfg_wr32((r7 + 0x58u), r0);
    goto L_002445fc;
L_00244280:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002442b4; }
    r0 = 0x0u;
    r0 = __h18_call_0024df94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002445fc; }
L_002442b4:;
    _cfg_wr32((r7 + 0x4cu), r10);
    goto L_002445fc;
L_002442bc:;
    r0 = 0x3u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002442f0; }
    r0 = 0x3u;
    r0 = __h18_call_0024df94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00244308; }
L_002442f0:;
    r0 = 0x7u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00244334; }
    goto L_00244320;
L_00244308:;
    r0 = 0x4u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002443dc; }
    goto L_002443bc;
L_00244320:;
    r0 = 0x18u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00244354; }
L_00244334:;
    r0 = _cfg_rd32((r7 + 0x54u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { s[0] = _cfg_rd32((r8 + 0x8u)); }
    if (!Z) { s[0] = _cfg_rd32((r8 + 0xcu)); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[16]) * _cfg_f32(s[17])));
    if (Z) { goto L_00244394; }
L_0024434c:;
    _cfg_wr32((r8 + 0xcu), s[0]);
    goto L_00244398;
L_00244354:;
    r0 = 0x8u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0024437c; }
    r0 = 0x1cu;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002443a0; }
L_0024437c:;
    r0 = _cfg_rd32((r7 + 0x54u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { s[0] = _cfg_rd32((r8 + 0x8u)); }
    if (!Z) { s[0] = _cfg_rd32((r8 + 0xcu)); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[16]) * _cfg_f32(s[20])));
    if (!Z) { goto L_0024434c; }
L_00244394:;
    _cfg_wr32((r8 + 0x8u), s[0]);
L_00244398:;
    _cfg_wr32((sp + 0x30u), r11);
    goto L_002445fc;
L_002443a0:;
    r0 = _cfg_rd32((r7 + 0x54u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_rd32((r8 + 0xcu)); }
    if (Z) { s[0] = _cfg_rd32((r8 + 0x8u)); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    if (!Z) { goto L_0024434c; }
    goto L_00244394;
L_002443bc:;
    r0 = 0x4u;
    r0 = __h18_call_0024df94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002443f4; }
L_002443dc:;
    r0 = 0x7u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00244420; }
    goto L_0024440c;
L_002443f4:;
    r0 = 0x5u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002444bc; }
    goto L_0024449c;
L_0024440c:;
    r0 = 0x18u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0024443c; }
L_00244420:;
    r0 = _cfg_rd32((r7 + 0x54u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { s[0] = _cfg_rd32((r8 + 0x8u)); }
    if (!Z) { s[0] = _cfg_rd32((r8 + 0xcu)); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[16]) * _cfg_f32(s[17])));
    if (Z) { goto L_00244394; }
    goto L_0024434c;
L_0024443c:;
    r0 = 0x8u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00244464; }
    r0 = 0x1cu;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00244480; }
L_00244464:;
    r0 = _cfg_rd32((r7 + 0x54u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { s[0] = _cfg_rd32((r8 + 0x8u)); }
    if (!Z) { s[0] = _cfg_rd32((r8 + 0xcu)); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[16]) * _cfg_f32(s[20])));
    if (!Z) { goto L_0024434c; }
    goto L_00244394;
L_00244480:;
    r0 = _cfg_rd32((r7 + 0x54u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_rd32((r8 + 0xcu)); }
    if (Z) { s[0] = _cfg_rd32((r8 + 0x8u)); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[16]));
    if (!Z) { goto L_0024434c; }
    goto L_00244394;
L_0024449c:;
    r0 = 0x5u;
    r0 = __h18_call_0024df94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002444d8; }
L_002444bc:;
    r0 = _cfg_rd32((r7 + 0x54u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r7 + 0x58u)); }
    if (Z) { _cfg_wr32((r7 + 0x54u), r10); }
    if (!Z) { r0 = (r0) - (0x1u); }
    if (Z) { goto L_002445fc; }
    goto L_00244278;
L_002444d8:;
    r0 = 0x6u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0024450c; }
    r0 = 0x6u;
    r0 = __h18_call_0024df94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002445fc; }
L_0024450c:;
    r0 = _cfg_rd32((r7 + 0x54u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { _cfg_wr32((r7 + 0x54u), r0); }
    if (Z) { goto L_002445fc; }
    r1 = _cfg_rd32((r7 + 0x58u));
    r0 = 0x44fca8u;
    r1 = (r1) + (0x1u);
    _cfg_wr32((r7 + 0x58u), r1);
    _cfg_wr32((r0 + 0xcu), r10);
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) & ~(0x10u);
    _cfg_wr32((r0 + 0x10u), r1);
    goto L_002445fc;
L_00244544:;
    r0 = 0x5u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00244578; }
    r0 = 0x5u;
    r0 = __h18_call_0024df94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r11 = 0x0u; }
    if (Z) { goto L_002445a0; }
L_00244578:;
    r1 = 0x44fca8u;
    r0 = _cfg_rd32((r1 + 0x10u));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_002445fc; }
    r2 = _cfg_rd32((r7 + 0x58u));
    r0 = (r0) | (0x10u);
    r2 = (r2) - (0x1u);
    _cfg_wr32((r7 + 0x58u), r2);
    _cfg_wr32((r1 + 0x10u), r0);
    goto L_002445fc;
L_002445a0:;
    r0 = 0x6u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002445d4; }
    r0 = 0x6u;
    r0 = __h18_call_0024df94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002445fc; }
L_002445d4:;
    r1 = 0x44fca8u;
    r0 = _cfg_rd32((r1 + 0x10u));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_002445fc; }
    _cfg_wr32((r7 + 0x58u), r11);
    _cfg_wr32((r7 + 0x54u), r10);
    r0 = (r0) | (0x10u);
    _cfg_wr32((r7 + 0x50u), r11);
    _cfg_wr32((r1 + 0x10u), r0);
    goto L_00244610;
L_002445fc:;
    r0 = _cfg_rd32((r7 + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { _cfg_wr32((r7 + 0x50u), r0); }
    if (N != V) { goto L_0024461c; }
L_00244610:;
    r0 = _cfg_rd32((r7 + 0x50u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (C && !Z) { _cfg_wr32((r7 + 0x50u), r6); }
L_0024461c:;
    s[0] = _cfg_rd32((r7 + 0x84u));
    r0 = s[0];
    _cfg_vcmp_f(s[0], s[19], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { _cfg_wr32((r7 + 0x84u), s[19]); }
    if (!C) { goto L_0024463c; }
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32((r7 + 0x84u), s[18]); }
L_0024463c:;
    s[0] = _cfg_rd32((r8 + 0x8u));
    r0 = s[0];
    _cfg_vcmp_f(s[0], s[19], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { _cfg_wr32((r8 + 0x8u), s[19]); }
    if (!C) { goto L_00244664; }
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = s[18]; }
    if (Z || (N != V)) { s[0] = r0; }
    _cfg_wr32((r8 + 0x8u), s[0]);
L_00244664:;
    s[0] = _cfg_rd32((r8 + 0xcu));
    r0 = s[0];
    _cfg_vcmp_f(s[0], s[19], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { _cfg_wr32((r8 + 0xcu), s[19]); }
    if (!C) { goto L_0024468c; }
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = s[18]; }
    if (Z || (N != V)) { s[0] = r0; }
    _cfg_wr32((r8 + 0xcu), s[0]);
L_0024468c:;
    s[1] = _cfg_rd32((r8 + 0x8u));
    s[0] = _cfg_rd32((r8 + 0xcu));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_002446e4; }
    r3 = 0x44fca8u;
    r1 = 0x8u;
    r2 = 0x4d92bcu;
    r0 = _cfg_rd32((r3 + 0xcu));
    r3 = _cfg_rd32((r3 + 0x14u));
    r0 = (r0) + ((r0 << 1u));
    r0 = (r1) + ((r0 << 3u));
    r0 = _cfg_rd32((r3 + r0));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (Z) { goto L_00244714; }
    r0 = _cfg_rd32((r7 + 0x58u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002446e0; }
    r0 = _cfg_rd32((r7 + 0x54u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00244714; }
L_002446e0:;
    _cfg_wr32((r8 + 0x8u), s[0]);
L_002446e4:;
    r0 = 0x4d9290u;
    r2 = (r6) - (0x1u);
    r1 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { goto L_0024472c; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    s[0] = 0x3f000000u;
    if (Z) { _cfg_wr32((r0 + 0x10u), s[0]); }
    if (Z) { goto L_0024472c; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_0024471c; }
    goto L_0024472c;
L_00244714:;
    _cfg_wr32((r8 + 0xcu), s[1]);
    goto L_002446e4;
L_0024471c:;
    s[1] = _cfg_rd32((r0 + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[18]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x18u), s[0]);
L_0024472c:;
    r0 = 0x4d8f40u;
    r1 = _cfg_rd32((sp + 0x54u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r2 = (r0) + (0x374u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r11 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r11);
    _cfg_wr32(_b + 12u, r12);
    }
    r1 = (r0) + (0x350u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r0 = _cfg_rd32((r0 + 0x370u));
    _cfg_wr32((r4 + 0x20u), r0);
    if (Z) { r0 = _cfg_rd32((r7 + 0x5cu)); }
    if (Z) { _cfg_wr32((r4 + 0x4u), r0); }
    if (Z) { goto L_002447c4; }
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r7 + 0x5cu)); }
    if (Z) { _cfg_wr32((r4 + 0x8u), r0); }
    if (Z) { goto L_002447c4; }
    r1 = _cfg_rd32((r7 + 0x5cu));
    r0 = (r4) + ((r5 << 3u));
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    _cfg_wr32((r0 + 0x4u), r1);
    s[0] = _cfg_rd32((r7 + 0x84u));
    _cfg_wr32((r0 + 0x8u), s[0]);
    if (!C || Z) { goto L_002447c4; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (!C || Z) { goto L_002447b0; }
    s[1] = _cfg_rd32(r0);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { _cfg_wr32(r0, s[0]); }
    if (!Z && (N == V)) { _cfg_wr32((r9 - 0x4u), s[0]); }
    goto L_002447c4;
L_002447b0:;
    s[1] = _cfg_rd32((r0 + 0x10u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { _cfg_wr32((r0 + 0x10u), s[0]); }
    if (!Z && (N == V)) { _cfg_wr32((r9 + 0x4u), s[0]); }
L_002447c4:;
    s[0] = _cfg_rd32((sp + 0x58u));
    r4 = 0x44ea80u;
    r0 = (sp) + (0x8u);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = _cfg_rd32((r4 + 0x5cu));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r3 = 0xb0u;
    _cfg_wr32((r0 + (r5 << 2u)), r1);
    s[0] = _cfg_rd32((r4 + 0x84u));
    r2 = 0xc8u;
    _cfg_wr32(r9, s[0]);
    r1 = 0x8u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = 0xa0u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    _cfg_wr32((r4 + 0x88u), s[0]);
    s[0] = _cfg_rd32((r8 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x8cu), s[0]);
    s[0] = _cfg_rd32((r8 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x90u), s[0]);
    r0 = __h18_call_002829f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = r0;
    r0 = 0x44fca8u;
    /* nop/hint */
    r0 = __h18_call_0024df5c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = (r4) + (0xef0u); }
    if (Z) { r0 = __h18_call_0024df5c(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = r0;
    r0 = 0x80808080u;
    r1 = 0xff000000u;
    r3 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0xb8u;
    r1 = r3;
    r0 = 0xa8u;
    r0 = __h18_call_00282944(r0, r1, r2, r3);
    s[17] = 0x43380000u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r11 = 0x10u;
    r4 = 0x0u;
    if (!C || Z) { goto L_002449a0; }
L_00244894:;
    r0 = (sp) + (0x1cu);
    r0 = (r0) + ((r4 << 2u));
    r1 = (sp) + (0x8u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r2 = (r1) + ((r4 << 2u));
    r0 = _cfg_rd32((r1 + (r4 << 2u)));
    r1 = _cfg_rd32((r2 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[17]));
    r9 = (r1) | (0xff000000u);
    r8 = (r0) | (0xff000000u);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r1 = s[0];
    r0 = s[1];
    r5 = (r1) + (0xa8u);
    r0 = (r0) + (0xa8u);
    r7 = (r0) - (r5);
    r1 = 0x26du;
    r0 = (0x2448e8u) + (0x1d0u);
    r0 = r0;
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0x8u);
    r3 = 0x4u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r11);
    }
    r2 = (r0) + (0x10u);
    _cfg_wr32((r0 + 0x4u), r3);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r11);
    }
    r1 = 0x3u;
    { u32 _a = (r0 + 0x18u); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = __h18_call_002573ec(r0, r1, r2, r3);
    r0 = 0x44ea80u;
    r1 = _cfg_rd32((r0 + 0x50u));
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x58u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00244c58; }
    r1 = 0x295u;
    r7 = (~(0x0u));
    r0 = (0x244950u) + (0x168u);
    r0 = r0;
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r3 = 0x6u;
    r8 = (r0) + (0xcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r5);
    }
    r1 = 0xcu;
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r8 = (r0) + (0x14u);
    r2 = 0x24u;
    r1 = 0x3u;
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r7);
    }
L_00244990:;
    r0 = __h18_call_002573ec(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!C) { goto L_00244894; }
L_002449a0:;
    r0 = 0x44ea80u;
    r0 = _cfg_rd32((r0 + 0x50u));
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_002449c0; }
    r0 = 0x44ea80u;
    r0 = _cfg_rd32((r0 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00244d00; }
L_002449c0:;
    r4 = 0x160u;
    r1 = 0x295u;
    r0 = 0x4093d8u;
    r5 = 0xcu;
    r6 = r4;
    r7 = 0x24u;
    r8 = (~(0x0u));
    r0 = r0;
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r2 = (r0) + (0x4u);
    r1 = 0x6u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r5);
    _cfg_wr32(_b + 12u, r6);
    _cfg_wr32(_b + 16u, r7);
    _cfg_wr32(_b + 20u, r8);
    }
    r1 = 0x3u;
L_00244a0c:;
    r0 = __h18_call_002573ec(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0x1cu), s[19]);
    r1 = _cfg_rd32((sp + 0x54u));
    r3 = _cfg_rd32((sp + 0x54u));
    r2 = 0x80808080u;
    r5 = 0xff000000u;
    r1 = _cfg_rd32(r1);
    _cfg_wr32((sp + 0xcu), r1);
    r3 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((sp + 0x10u), r1);
    r1 = _cfg_rd32((sp + 0x54u));
    _cfg_wr32((sp + 0x20u), r3);
    r3 = 0x10u;
    r1 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((sp + 0x14u), r0);
    r0 = 0xa8u;
    _cfg_wr32((sp + 0x24u), r1);
    _cfg_wr32((sp + 0x28u), s[18]);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = 0xb8u;
    r1 = 0x2cu;
    r0 = __h18_call_00282944(r0, r1, r2, r3);
    r4 = 0x0u;
    r9 = 0x2cu;
L_00244a74:;
    r2 = (sp) + (0x1cu);
    r2 = (r2) + ((r4 << 2u));
    r0 = (sp) + (0x8u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = 0xff000000u;
    r3 = _cfg_rd32((r0 + (r4 << 2u)));
    r12 = (r0) + ((r4 << 2u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[17]));
    r2 = (r3) | ((r3 << 16u));
    goto L_00244ae0;
L_00244ae0:;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r0 = _cfg_rd32((r12 + 0x4u));
    r12 = (r1) | ((r3 << 8u));
    r7 = (r2) | (r12);
    r3 = (r0) | ((r0 << 16u));
    r0 = (r1) | ((r0 << 8u));
    r8 = (r3) | (r0);
    r0 = s[0];
    r1 = s[1];
    r5 = (r0) + (0xa8u);
    r0 = (r1) + (0xa8u);
    r6 = (r0) - (r5);
    r1 = 0x26du;
    r0 = (0x244b20u) - (0x68u);
    r0 = r0;
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r2 = (r0) + (0x4u);
    r1 = 0x4u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r9);
    }
    r2 = (r0) + (0x10u);
    r1 = 0x3u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r11);
    }
    r2 = (r0) + (0x18u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_002573ec(r0, r1, r2, r3);
    r0 = 0x44ea80u;
    r1 = _cfg_rd32((r0 + 0x54u));
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x58u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_00244da8; }
    r1 = 0x295u;
    r6 = (~(0x0u));
    r0 = (0x244b88u) - (0xd0u);
    r0 = r0;
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r3 = 0x6u;
    r7 = (r0) + (0xcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r5);
    }
    r1 = 0x28u;
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r7 = (r0) + (0x14u);
    r2 = 0x40u;
    r1 = 0x3u;
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r6);
    }
L_00244bc8:;
    r0 = __h18_call_002573ec(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (!C) { goto L_00244a74; }
    r4 = 0x160u;
    r1 = 0x295u;
    r0 = 0x4093d8u;
    r5 = 0x28u;
    r6 = r4;
    r7 = 0x40u;
    r8 = (~(0x0u));
    r0 = r0;
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r2 = (r0) + (0x4u);
    r1 = 0x6u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r5);
    _cfg_wr32(_b + 12u, r6);
    _cfg_wr32(_b + 16u, r7);
    _cfg_wr32(_b + 20u, r8);
    }
    r1 = 0x3u;
    r0 = __h18_call_002573ec(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x58u));
    r3 = (0x244c34u) + (0x2c0u);
    r2 = 0x8u;
    _cfg_wr32(sp, r0);
    r1 = 0x44u;
    r0 = 0xa4u;
    r0 = __h18_call_0024df14(r0, r1, r2, r3);
    r0 = r10;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00244e78; }
    goto L_00244e58;
L_00244c58:;
    r7 = (r5) - (0x1u);
    r1 = 0x295u;
    r8 = r7;
    r0 = (0x244c6cu) - (0x1b4u);
    r0 = r0;
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r1 = 0xff00ff00u;
    r2 = (r0) + (0xcu);
    r9 = 0x24u;
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr32((r0 + 0x8u), r7);
    r7 = 0x6u;
    r1 = 0xcu;
    _cfg_wr32((r0 + 0x4u), r7);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    }
    r1 = 0x3u;
    r0 = __h18_call_002573ec(r0, r1, r2, r3);
    r1 = 0x295u;
    r0 = (0x244cc0u) - (0x208u);
    r0 = r0;
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r2 = 0xff00ff00u;
    r3 = (r0) + (0xcu);
    r1 = 0xcu;
    _cfg_wr32((r0 + 0x18u), r2);
    _cfg_wr32((r0 + 0x8u), r5);
    _cfg_wr32((r0 + 0x4u), r7);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r9);
    }
    r1 = 0x3u;
    goto L_00244990;
L_00244d00:;
    r6 = 0x161u;
    r9 = 0xff00ff00u;
    r0 = 0x4093d8u;
    r4 = 0xcu;
    r5 = 0x24u;
    r1 = (r6) + (0x134u);
    r0 = r0;
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r8 = 0x6u;
    r2 = (r0) + (0xcu);
    _cfg_wr32((r0 + 0x8u), r6);
    _cfg_wr32((r0 + 0x4u), r8);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = (r0) + (0x14u);
    r1 = 0x3u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002573ec(r0, r1, r2, r3);
    r4 = 0x160u;
    r1 = 0x295u;
    r0 = 0x4093d8u;
    r5 = 0xcu;
    r6 = r4;
    r7 = 0x24u;
    r0 = r0;
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r2 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x4u), r8);
    r1 = 0x3u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    _cfg_wr32(_b + 12u, r7);
    _cfg_wr32(_b + 16u, r9);
    }
    goto L_00244a0c;
L_00244da8:;
    r6 = (r5) - (0x1u);
    r1 = 0x295u;
    r7 = r6;
    r0 = (0x244dbcu) - (0x304u);
    r0 = r0;
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r1 = 0xff00ff00u;
    _cfg_wr32((r0 + 0x8u), r6);
    r6 = 0x6u;
    _cfg_wr32((r0 + 0x18u), r1);
    r1 = 0x40u;
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x4u), r6);
    r8 = 0x28u;
    _cfg_wr32((r0 + 0x10u), r7);
    r1 = 0x3u;
    _cfg_wr32((r0 + 0xcu), r8);
    r0 = __h18_call_002573ec(r0, r1, r2, r3);
    r1 = 0x295u;
    r0 = (0x244e14u) - (0x35cu);
    r0 = r0;
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r1 = 0xff00ff00u;
    _cfg_wr32((r0 + 0x8u), r5);
    r2 = 0x40u;
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr32((r0 + 0x14u), r2);
    _cfg_wr32((r0 + 0x10u), r5);
    _cfg_wr32((r0 + 0x4u), r6);
    r1 = 0x3u;
    _cfg_wr32((r0 + 0xcu), r8);
    goto L_00244bc8;
L_00244e58:;
    r0 = 0x1u;
    r0 = __h18_call_0024df94(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00244ea4; }
L_00244e78:;
    r0 = 0x44ea80u;
    r1 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { _cfg_wr32((r0 + 0x4cu), r1); }
    if (Z) { goto L_00244ee4; }
L_00244e90:;
    r0 = 0x44fca8u;
    r0 = _cfg_rd32((r0 + 0x10u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_00244ed0; }
    goto L_00244ec4;
L_00244ea4:;
    r0 = 0x44ea80u;
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00244e90; }
    r0 = 0x44f970u;
    r0 = _cfg_rd32((r0 + 0x10u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_00244ed0; }
L_00244ec4:;
    r0 = _cfg_rd32((sp + 0x30u));
    r0 = (r0) | (0x2u);
    _cfg_wr32((sp + 0x30u), r0);
L_00244ed0:;
    r0 = _cfg_rd32((sp + 0x30u));
    sp = (sp) + (0x38u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    sp = (sp) + (0xcu);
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
L_00244ee4:;
    r0 = _cfg_rd32((sp + 0x30u));
    r0 = (r0) & ~(0x1u);
    _cfg_wr32((sp + 0x30u), r0);
    goto L_00244e90;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}
#if 0
// Original partial readable draft retained for reconstruction; not compiled.
s32 ui_func_00243e8c(EffMenuItemState* item, EffMenuSlot* slot, s32 count) {
    u32 result_flags = 0x00400001u;                       // [sp+0x30]
    f32 step;                                             // s16
    if (count > 0) {
        step = 1.0f / static_cast<f32>(count);            // 0x00243EBC
    } else {
        step = 0.0f;                                      // 0x00243EAC
    }

    f32 field_04 = item->field_04;                        // s2 / [sp+8]
    f32 field_0c = item->field_0c;                        // s0 / [sp+0xC]
    f32 field_14 = item->field_14;                        // s1 / [sp+0x10]
    // [sp+8] is the colour/position stack and [sp+0x1C] the value stack.
    // 0x00243EC8/D0: colour[0] = field_04; 0x00243ED4: value[0] = 0.
    u32 colors[8] = {};                                   // [sp+8]
    colors[0] = *reinterpret_cast<const u32*>(&field_04);
    f32 values[8] = {};                                   // [sp+0x1C]
    values[0] = 0.0f;

    s32 span = 1;                                         // r6
    switch (item->state) {                                // 0x00243ED8
    case 1:
        // 0x00243FA8..0x00243FC4: [sp+0xC] = field_0C, [sp+0x20] = field_10
        // (value[1]), then the >1.0 clamp.
        colors[1] = *reinterpret_cast<const u32*>(&field_0c);
        values[1] = item->field_10;
        span = 2;
        if (item->field_10 > 1.0f) {
            values[1] = 1.0f;
            item->field_10 = 1.0f;
        }
        break;
    case 2:
        // 0x00243FC8..0x00243FFC: [sp+0xC]=field_0C, [sp+0x10]=field_14,
        // [sp+0x20]=field_10 (value[1]), [sp+0x24]=field_18 (value[2]).
        colors[1] = *reinterpret_cast<const u32*>(&field_0c);
        colors[2] = *reinterpret_cast<const u32*>(&field_14);
        values[1] = item->field_10;
        values[2] = item->field_18;
        span = 3;
        if (item->field_10 > 1.0f) {
            values[1] = 1.0f;
            item->field_10 = 1.0f;
        }
        if (item->field_18 > 1.0f) {
            values[2] = 1.0f;
            item->field_18 = 1.0f;
        }
        break;
    default:
        item->state = 0;                                  // 0x00243EF4
        break;
    }

    // Common prologue (0x00243F00..0x00243F98).
    const u32 field_08 = item->field_08;
    colors[span] = field_08;
    values[span] = 1.0f;
    if (EffMenuState().column_50 > span) {
        EffMenuState().column_50 = span;
    }
    const s32 column = EffMenuState().column_50;           // r5
    EffMenuState().color_5c = colors[column] | 0xFF000000u;
    const f32 current = values[column];                   // [sb]
    EffMenuState().value_84 = current;                     // 0x00243F48

    // Copy the row state into the scene buffer (0x00243F4C..0x00243F80).
    g_EffMenuScene.state_350[0] = *reinterpret_cast<f32*>(&item->state);
    g_EffMenuScene.state_350[1] = field_04;
    g_EffMenuScene.state_350[2] = *reinterpret_cast<const f32*>(&field_08);
    g_EffMenuScene.state_350[3] = field_0c;
    g_EffMenuScene.state_350[4] = item->field_10;
    g_EffMenuScene.state_350[5] = field_14;
    g_EffMenuScene.state_350[6] = item->field_18;
    g_EffMenuScene.state_350[7] = item->field_1c;
    g_EffMenuScene.field_370 = item->field_20;
    g_EffMenuScene.slot_374[0] = slot->word[0];
    g_EffMenuScene.slot_374[1] = slot->word[1];
    g_EffMenuScene.slot_374[2] = slot->word[2];
    g_EffMenuScene.slot_374[3] = slot->word[3];

    // 0x00243F98..0x00244014
    if (EffMenuState().field_09 == 0) {
        AsdUiObject_CreateAndReset(&g_EffMenuObjectA);
        if (EffMenuState().mode_4c == 1) {
            AsdUiObject_CreateAndReset(&g_EffMenuObjectB);
        }
    }

    const bool mode_zero = EffMenuState().mode_4c == 0;     // 0x00244024

    if (mode_zero) {
        const s32 page = EffMenuState().page_58;           // 0x0024402C
        if (page == 0) {
            // ---- page 0: three columns, value bar -------------------------
            if (column != 0 && column != span) {          // 0x00244058
                if (UiInput_Trigger(3)) {                   // 0x0024406C
                    goto page0_right;                        // 0x00244078 -> 0x0024409C
                }
                {
                    const u8 prev = UiInput_Reset(3);     // 0x00244080
                    if (UiInput_Trigger(prev)) {
                        goto page0_right;
                    }
                }
                if (UiInput_Trigger(4)) {                   // 0x002440B4
                    goto page0_left;
                }
                {
                    const u8 prev = UiInput_Reset(4);     // 0x00244124
                    if (UiInput_Trigger(prev)) {
                        goto page0_left;
                    }
                    goto page0_updown;
                }
            page0_left:
                if (UiInput_Trigger3(7)) {
                    EffMenuState().value_84 -= step * 20.0f;
                    result_flags = 0x00400003u;
                    goto page_done;
                }
                if (UiInput_Trigger3(0x18)) {
                    EffMenuState().value_84 -= step * 20.0f;
                    result_flags = 0x00400003u;
                    goto page_done;
                }
                if (UiInput_Trigger3(8)) {
                    EffMenuState().value_84 -= step * 100.0f;
                    result_flags = 0x00400003u;
                    goto page_done;
                }
                if (UiInput_Trigger3(0x1C)) {
                    EffMenuState().value_84 -= step * 100.0f;
                    result_flags = 0x00400003u;
                    goto page_done;
                }
                EffMenuState().value_84 -= step;
                result_flags = 0x00400003u;
                goto page_done;
            page0_right:
                if (UiInput_Trigger3(7)) {
                    EffMenuState().value_84 += step * 20.0f;
                    result_flags = 0x00400003u;
                    goto page_done;
                }
                if (UiInput_Trigger3(0x18)) {
                    EffMenuState().value_84 += step * 20.0f;
                    result_flags = 0x00400003u;
                    goto page_done;
                }
                if (UiInput_Trigger3(8)) {                  // 0x002440EC
                    EffMenuState().value_84 += step * 100.0f;
                    result_flags = 0x00400003u;
                    goto page_done;
                }
                if (UiInput_Trigger3(0x1C)) {                // 0x00244100
                    EffMenuState().value_84 += step * 100.0f;
                    result_flags = 0x00400003u;
                    goto page_done;
                }
                EffMenuState().value_84 += step;
                result_flags = 0x00400003u;
                goto page_done;
            }

        page0_updown:
            if (UiInput_Trigger(5)) {                       // 0x0024417C
                if (EffMenuState().column_50 > 0) {
                    --EffMenuState().column_50;            // 0x00244220
                }
                goto page_done;
            }
            {
                const u8 prev = UiInput_Reset(5);         // 0x002441FC
                if (UiInput_Trigger(prev)) {
                    if (EffMenuState().column_50 > 0) {
                        --EffMenuState().column_50;
                    }
                    goto page_done;
                }
            }
            if (UiInput_Trigger(6)) {                       // 0x00244234
                if (EffMenuState().column_50 >= span) {
                    ++EffMenuState().page_58;              // 0x00244274
                }
                goto page_done;
            }
            {
                const u8 prev = UiInput_Reset(6);         // 0x00244248
                if (!UiInput_Trigger(prev)) {
                    goto page_done;
                }
            }
            if (UiInput_Trigger2(0)) {                  // 0x00244284
                EffMenuState().mode_4c = 1;                // 0x002442B4
                goto page_done;
            }
            {
                const u8 prev = UiInput_Reset(0);         // 0x00244298
                if (UiInput_Trigger2(prev)) {
                    EffMenuState().mode_4c = 1;
                }
            }
        } else if (page == 1) {
            // ---- page 1: two sub-columns, 0..1000 value -------------------
            if (UiInput_Trigger(3)) {                       // 0x002442C0
                goto page1_right;
            }
            {
                const u8 prev = UiInput_Reset(3);         // 0x002442D4
                if (UiInput_Trigger(prev)) {
                    goto page1_right;
                }
            }
            if (UiInput_Trigger(4)) {                       // 0x0024430C
                goto page1_left;
            }
            {
                const u8 prev = UiInput_Reset(4);         // 0x002443C0
                if (UiInput_Trigger(prev)) {
                    goto page1_left;
                }
                goto page1_updown;
            }
        page1_left:
            if (UiInput_Trigger3(7)) {
                if (EffMenuState().field_54 == 1) {
                    EffMenuAnimConfig& a = g_EffMenuAnimConfig;
                    a.field_08 += step * 20.0f;
                } else {
                    g_EffMenuAnimConfig.field_0c += step * 20.0f;
                }
                result_flags = 0x00400003u;
                goto page_done;
            }
            if (UiInput_Trigger3(0x18)) {
                if (EffMenuState().field_54 == 1) {
                    g_EffMenuAnimConfig.field_08 += step * 20.0f;
                } else {
                    g_EffMenuAnimConfig.field_0c += step * 20.0f;
                }
                result_flags = 0x00400003u;
                goto page_done;
            }
            if (UiInput_Trigger3(8)) {
                if (EffMenuState().field_54 == 1) {
                    g_EffMenuAnimConfig.field_08 += step * 100.0f;
                } else {
                    g_EffMenuAnimConfig.field_0c += step * 100.0f;
                }
                result_flags = 0x00400003u;
                goto page_done;
            }
            if (UiInput_Trigger3(0x1C)) {
                if (EffMenuState().field_54 == 1) {
                    g_EffMenuAnimConfig.field_08 += step * 100.0f;
                } else {
                    g_EffMenuAnimConfig.field_0c += step * 100.0f;
                }
                result_flags = 0x00400003u;
                goto page_done;
            }
            if (EffMenuState().field_54 == 1) {
                g_EffMenuAnimConfig.field_08 += step;
            } else {
                g_EffMenuAnimConfig.field_0c += step;
            }
            result_flags = 0x00400003u;
            goto page_done;
        page1_right:
            if (UiInput_Trigger3(7)) {
                if (EffMenuState().field_54 == 1) {
                    g_EffMenuAnimConfig.field_08 -= step * 20.0f;
                } else {
                    g_EffMenuAnimConfig.field_0c -= step * 20.0f;
                }
                result_flags = 0x00400003u;
                goto page_done;
            }
            if (UiInput_Trigger3(0x18)) {
                if (EffMenuState().field_54 == 1) {
                    g_EffMenuAnimConfig.field_08 -= step * 20.0f;
                } else {
                    g_EffMenuAnimConfig.field_0c -= step * 20.0f;
                }
                result_flags = 0x00400003u;
                goto page_done;
            }
            if (UiInput_Trigger3(8)) {
                if (EffMenuState().field_54 == 1) {
                    g_EffMenuAnimConfig.field_08 -= step * 100.0f;
                } else {
                    g_EffMenuAnimConfig.field_0c -= step * 100.0f;
                }
                result_flags = 0x00400003u;
                goto page_done;
            }
            if (UiInput_Trigger3(0x1C)) {
                if (EffMenuState().field_54 == 1) {
                    g_EffMenuAnimConfig.field_08 -= step * 100.0f;
                } else {
                    g_EffMenuAnimConfig.field_0c -= step * 100.0f;
                }
                result_flags = 0x00400003u;
                goto page_done;
            }
            if (EffMenuState().field_54 == 1) {
                g_EffMenuAnimConfig.field_08 -= step;
            } else {
                g_EffMenuAnimConfig.field_0c -= step;
            }
            result_flags = 0x00400003u;
            goto page_done;

        page1_updown:
            if (UiInput_Trigger(5)) {                       // 0x0024449C
                if (EffMenuState().field_54 == 2) {
                    EffMenuState().field_54 = 1;
                } else {
                    --EffMenuState().page_58;
                }
                goto page_done;
            }
            {
                const u8 prev = UiInput_Reset(5);         // 0x002444A0
                if (UiInput_Trigger(prev)) {
                    if (EffMenuState().field_54 == 2) {
                        EffMenuState().field_54 = 1;
                    } else {
                        --EffMenuState().page_58;
                    }
                    goto page_done;
                }
            }
            if (UiInput_Trigger(6)) {                       // 0x002444D8
                if (EffMenuState().field_54 == 1) {
                    EffMenuState().field_54 = 2;
                } else {
                    ++EffMenuState().page_58;
                    g_EffMenuObjectA.field_0c = 1;        // 0x00244530
                    g_EffMenuObjectA.flags_10 &= ~0x10u;
                }
                goto page_done;
            }
            {
                const u8 prev = UiInput_Reset(6);         // 0x002444F0
                if (UiInput_Trigger(prev)) {
                    if (EffMenuState().field_54 == 1) {
                        EffMenuState().field_54 = 2;
                    } else {
                        ++EffMenuState().page_58;
                        g_EffMenuObjectA.field_0c = 1;
                        g_EffMenuObjectA.flags_10 &= ~0x10u;
                    }
                }
            }
        } else if (page == 2) {
            // ---- page 2: confirm / cancel ---------------------------------
            if (UiInput_Trigger(5)) {                       // 0x00244548
                goto page2_confirm;
            }
            {
                const u8 prev = UiInput_Reset(5);         // 0x0024455C
                if (UiInput_Trigger(prev)) {
                    goto page2_confirm;
                }
            }
            if (UiInput_Trigger(6)) {                       // 0x002445A4
                goto page2_accept;
            }
            {
                const u8 prev = UiInput_Reset(6);         // 0x002445B8
                if (UiInput_Trigger(prev)) {
                    goto page2_accept;
                }
            }
            goto page_done;

        page2_confirm:
            // 0x00244578..0x0024459C: gated by object A's 0x20 bit.
            if ((g_EffMenuObjectA.flags_10 & 0x20u) == 0) {
                goto page_done;
            }
            --EffMenuState().page_58;
            g_EffMenuObjectA.flags_10 |= 0x10u;
            goto page_done;

        page2_accept:
            // 0x002445D4..0x002445F8: gated by object A's 0x20 bit.
            if ((g_EffMenuObjectA.flags_10 & 0x20u) == 0) {
                goto page_done;
            }
            EffMenuState().page_58 = 0;
            EffMenuState().field_54 = 1;
            EffMenuState().column_50 = 0;
            g_EffMenuObjectA.flags_10 |= 0x10u;
            goto clamp_common;
        }
    }

page_done:
clamp_common:
    // ---- common clamp/tail (0x002445FC..0x0024472C) ------------------------
    if (EffMenuState().column_50 < 0) {
        EffMenuState().column_50 = 0;
    } else if (EffMenuState().column_50 > span) {
        EffMenuState().column_50 = span;
    }

    EffMenuState().value_84 = Clamp01(EffMenuState().value_84);   // 0x0024461C
    g_EffMenuAnimConfig.field_08 = Clamp01(g_EffMenuAnimConfig.field_08);
    g_EffMenuAnimConfig.field_0c = Clamp01(g_EffMenuAnimConfig.field_0c);

    if (g_EffMenuAnimConfig.field_08 > g_EffMenuAnimConfig.field_0c) {
        const u32 index = static_cast<u32>(g_EffMenuObjectA.field_0c) * 3u;
        const u32 value = g_EffMenuObjectA.table_14[2u + index * 2u];
        if (value == reinterpret_cast<u32>(&g_EffMenuAnimConfig.field_08) ||
            (EffMenuState().page_58 == 1 && EffMenuState().field_54 == 1)) {
            g_EffMenuAnimConfig.field_08 = g_EffMenuAnimConfig.field_0c;
        }
    } else if (g_EffMenuAnimConfig.field_08 < g_EffMenuAnimConfig.field_0c) {
        g_EffMenuAnimConfig.field_0c = g_EffMenuAnimConfig.field_08;
    }

    if (g_EffMenuScroll.column != span - 1) {                  // 0x002446E4
        if (g_EffMenuScroll.column == 1) {
            g_EffMenuScroll.field_10 = 0.5f;
        } else if (g_EffMenuScroll.column == 2) {
            g_EffMenuScroll.field_18 =
                (g_EffMenuScroll.field_10 + 1.0f) * 0.5f;
        }
    }

    // ---- copy the scene back into the caller's item/slot -------------------
    slot->word[0] = g_EffMenuScene.slot_374[0];                // 0x00244730
    slot->word[1] = g_EffMenuScene.slot_374[1];
    slot->word[2] = g_EffMenuScene.slot_374[2];
    slot->word[3] = g_EffMenuScene.slot_374[3];
    *reinterpret_cast<f32*>(&item->state) = g_EffMenuScene.state_350[0];
    item->field_04 = g_EffMenuScene.state_350[1];
    item->field_08 = *reinterpret_cast<const u32*>(&g_EffMenuScene.state_350[2]);
    item->field_0c = g_EffMenuScene.state_350[3];
    item->field_10 = g_EffMenuScene.state_350[4];
    item->field_14 = g_EffMenuScene.state_350[5];
    item->field_18 = g_EffMenuScene.state_350[6];
    item->field_1c = g_EffMenuScene.state_350[7];
    item->field_20 = g_EffMenuScene.field_370;

    const s32 column2 = EffMenuState().column_50;               // r5
    if (column2 == 0) {
        item->field_04 = *reinterpret_cast<const f32*>(
            &EffMenuState().color_5c);
    } else if (column2 == span) {
        item->field_08 = EffMenuState().color_5c;
    } else {
        u8* entry = reinterpret_cast<u8*>(item) + column2 * 8;
        *reinterpret_cast<u32*>(entry + 4) = EffMenuState().color_5c;
        *reinterpret_cast<f32*>(entry + 8) = EffMenuState().value_84;
        if (span > 2) {
            if (column2 > 1) {
                if (*reinterpret_cast<f32*>(entry) >
                    EffMenuState().value_84) {
                    *reinterpret_cast<f32*>(entry) = EffMenuState().value_84;
                    *reinterpret_cast<f32*>(entry - 4) = EffMenuState().value_84;
                }
            } else if (EffMenuState().value_84 >
                       *reinterpret_cast<f32*>(entry + 0x10)) {
                *reinterpret_cast<f32*>(entry + 0x10) =
                    EffMenuState().value_84;
                *reinterpret_cast<f32*>(entry + 4) = EffMenuState().value_84;
            }
        }
    }

    // ---- scale the three values by the item count (0x002447C4..0x0024482C) --
    const f32 count_f = static_cast<f32>(count);
    colors[column2] = EffMenuState().color_5c;
    values[column2] = EffMenuState().value_84;
    EffMenuState().field_88 =
        static_cast<s32>(EffMenuState().value_84 * count_f);
    EffMenuState().field_8c =
        static_cast<s32>(g_EffMenuAnimConfig.field_08 * count_f);
    EffMenuState().field_90 =
        static_cast<s32>(g_EffMenuAnimConfig.field_0c * count_f);

    EffMenu_DrawQuadBar(0xA0, 8, 0xC8, 0xB0,
                        static_cast<f32>(EffMenuState().field_90),
                        static_cast<f32>(EffMenuState().field_88));

    AsdUiObject_Update(&g_EffMenuObjectA);                     // 0x00244840
    if (EffMenuState().mode_4c == 1) {
        AsdUiObject_Update(&g_EffMenuObjectB);                 // 0x00244850
    }

    EffMenu_DrawQuadRect(0xA8, 0x10, 0xB8, 0x10,
                         0x80808080u, 0xFF000000u);             // 0x0024487C

    // ---- per-value bars (0x00244880..0x0024499C) --------------------------
    for (s32 i = 0; i < span; ++i) {
        const f32 a = values[i] * 184.0f;
        const f32 b = values[i + 1] * 184.0f;
        const s32 x = static_cast<s32>(a) + 0xA8;
        const s32 width = static_cast<s32>(b) - x + 0xA8;
        const u32 color0 = (colors[i] | 0xFF000000u);
        const u32 color1 = (colors[i + 1] | 0xFF000000u);
        EffMenu_PushNode(4, static_cast<u32>(x), 0x10,
                         static_cast<u32>(width), 0x10, color0, color1);
    }

    // ---- selection highlight when the value column is active --------------
    // 0x00244928: the loop counter is r4 == span after the first loop.
    const bool selected_last = (span == EffMenuState().column_50) &&
                               (EffMenuState().page_58 == 0);
    if (selected_last) {
        // 0x00244C58..0x00244CFC: two marker quads at (span-1, span).
        EffMenu_PushNode(6, static_cast<u32>(span - 1), 0x0C,
                         static_cast<u32>(span - 1), 0x24,
                         0xFF00FF00u, 0);
        EffMenu_PushNode(6, static_cast<u32>(span), 0x0C,
                         static_cast<u32>(span), 0x24,
                         0xFF00FF00u, 0);
    }

    // 0x002449A0: re-tests the same condition; after the 0x00244C58 path the
    // counter has advanced, so both node groups are emitted.
    if (selected_last) {
        // 0x00244D00..0x00244D58
        EffMenu_PushNode(6, 0x161, 0x0C, 0x161, 0x24, 0xFF00FF00u, 0);
        // 0x00244D5C..0x00244DA4
        EffMenu_PushNode(6, 0x160, 0x0C, 0x160, 0x24, 0xFF00FF00u, 0);
    } else {
        // 0x002449C0..0x00244A0C
        EffMenu_PushNode(6, 0x160, 0x0C, 0x160, 0x24, 0xFFFFFFFFu, 0);
    }

    // ---- secondary three-bar gauge (0x00244A10..0x00244BD4) ----------------
    colors[0] = 0;
    values[0] = 0.0f;
    EffMenu_DrawQuadRect(0xA8, 0x2C, 0xB8, 0x10,
                         0x80808080u, 0xFF000000u);
    for (s32 i = 0; i < 3; ++i) {
        const f32 a = values[i] * 184.0f;
        const f32 b = values[i + 1] * 184.0f;
        const s32 x = static_cast<s32>(a) + 0xA8;
        const s32 width = static_cast<s32>(b) - x + 0xA8;
        const u32 raw0 = colors[i];
        const u32 raw1 = colors[i + 1];
        EffMenu_PushNode(4, static_cast<u32>(x), 0x2C,
                         static_cast<u32>(width), 0x10,
                         EffMenu_ExpandColor(raw0),
                         EffMenu_ExpandColor(raw1));
        // 0x00244B60..0x00244B74: page 1's active sub-column gets two extra
        // marker quads in addition to the bar above.
        if (i == EffMenuState().field_54 && EffMenuState().page_58 == 1) {
            // 0x00244DA8..0x00244D58
            EffMenu_PushNode(6, 0x161, 0x0C, 0x161, 0x24,
                             0xFF00FF00u, 0);
            // 0x00244D5C..0x00244DA4
            EffMenu_PushNode(6, 0x160, 0x0C, 0x160, 0x24,
                             0xFF00FF00u, 0);
        }
    }

    // ---- slider chrome (0x00244BD8..0x00244C40) ----------------------------
    EffMenu_PushNode(6, 0x160, 0x28, 0x160, 0x40, 0xFFFFFFFFu, 0);
    UiText_Draw(0xA4, 0x44, 8, "0%15d", count);

    if (UiInput_Trigger2(1)) {                              // 0x00244C44
        goto input_done;
    }
    {
        const u8 id = UiInput_Reset(1);                        // 0x00244E5C
        if (UiInput_Trigger2(id)) {
            goto input_done;
        }
        if (EffMenuState().mode_4c == 0) {
            goto check_object_a;
        }
        if ((g_EffMenuObjectB.flags_10 & 8u) != 0) {
            result_flags |= 2u;
        }
        goto return_flags;
    }

input_done:
    if (EffMenuState().mode_4c != 0) {
        EffMenuState().mode_4c = 0;
        goto check_object_a;
    }
    result_flags &= ~1u;

check_object_a:
    if ((g_EffMenuObjectA.flags_10 & 8u) != 0) {
        result_flags |= 2u;
    }

return_flags:
    return static_cast<s32>(result_flags);
}
#endif

// ---------------------------------------------------------------------------
// 0x003D7630: battle-result panel state machine
// ---------------------------------------------------------------------------

// DECOMP_FUNC(0x003d7630, 4308)
extern "C" u32 __h18_lift_003d7630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003d7630");
extern "C" u32 __h18_lift_003d7630(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[336];
    _cfg_zero_sp(sp_buf, 336u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 336));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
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
    r4 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0xccu);
    r0 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d86a8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003d7664; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    if (Z) { goto L_003d86ac; }
    goto L_003d86a8;
L_003d7664:;
    r0 = _cfg_rd32((r4 + 0x634u));
    r6 = (r4) + (0x400u);
    r6 = (r6) + (0x234u);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003d76b0; }
    r5 = (r4) + (0x400u);
    r1 = _cfg_rd32((r4 + 0x63cu));
    r5 = (r5) + (0x23cu);
    r0 = r4;
    r0 = __h18_call_003d64cc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32((r4 + 0x638u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d76b0; }
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x1u);
    _cfg_wr32(r6, r0);
L_003d76b0:;
    r0 = _cfg_rd32((r4 + 0x634u));
    s[20] = 0x3f800000u;
    s[19] = 0x0u;
    _cfg_logic_f((r0) & (0x2u), N, Z);
    r5 = (r4) + (0x400u);
    if (Z) { goto L_003d7788; }
    r0 = _cfg_rd32((r4 + 0x64cu));
    s[16] = s[19];
    r7 = (r4) + (0x400u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[16] = 0x3e4ccccdu; }
    r7 = (r7) + (0x254u);
    if (Z) { goto L_003d76ec; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { s[16] = s[20]; }
L_003d76ec:;
    r1 = 0x64u;
    r0 = (~(0x63u));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    s[21] = 0x3c23d70au;
    r1 = 0x64u;
    r0 = (~(0x63u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    s[18] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    r1 = 0x64u;
    r0 = (~(0x63u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    s[17] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    _cfg_wr32((r5 + 0x240u), s[18]);
    _cfg_wr32((r5 + 0x244u), s[17]);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    _cfg_wr32((r5 + 0x248u), s[0]);
    r0 = _cfg_rd32((r4 + 0x654u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
    r1 = _cfg_rd32((r4 + 0x650u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d7788; }
    r0 = _cfg_rd32((r4 + 0x634u));
    s[21] = s[19];
    r0 = (r0) & ~(0x2u);
    _cfg_wr32(r6, r0);
    r0 = (r4) + (0x640u);
    _cfg_wr32((r0 + 0x8u), s[21]);
    _cfg_wr32((r0 + 0x4u), s[21]);
    _cfg_wr32(r0, s[21]);
L_003d7788:;
    r0 = _cfg_rd32((r4 + 0x634u));
    r10 = (r4) + (0x400u);
    r11 = (r4) + (0x400u);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    r10 = (r10) + (0x1acu);
    r11 = (r11) + (0x168u);
    if (Z) { goto L_003d77fc; }
    s[0] = _cfg_rd32(r10);
    s[1] = _cfg_rd32(r11);
    r7 = (r4) + (0x400u);
    r8 = (r4) + (0x400u);
    s[16] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r2 = _cfg_rd32((r4 + 0x668u));
    r0 = _cfg_rd32((r4 + 0x66cu));
    r1 = _cfg_rd32((r4 + 0x664u));
    r7 = (r7) + (0x268u);
    r8 = (r8) + (0x264u);
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r5 + 0x258u), s[0]);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
    r1 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d77fc; }
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x4u);
    _cfg_wr32(r6, r0);
L_003d77fc:;
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_003d7860; }
    s[0] = _cfg_rd32((r5 + 0x1dcu));
    s[1] = _cfg_rd32((r5 + 0x198u));
    r7 = (r4) + (0x400u);
    r8 = (r4) + (0x400u);
    s[16] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r2 = _cfg_rd32((r4 + 0x678u));
    r0 = _cfg_rd32((r4 + 0x67cu));
    r1 = _cfg_rd32((r4 + 0x674u));
    r7 = (r7) + (0x278u);
    r8 = (r8) + (0x274u);
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r5 + 0x270u), s[0]);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
    r1 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d7860; }
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x8u);
    _cfg_wr32(r6, r0);
L_003d7860:;
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003d78a4; }
    r7 = (r4) + (0x400u);
    r1 = _cfg_rd32((r4 + 0x684u));
    r7 = (r7) + (0x284u);
    r0 = r4;
    r0 = __h18_call_003d58c4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
    r1 = _cfg_rd32((r4 + 0x680u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d78a4; }
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x10u);
    _cfg_wr32(r6, r0);
L_003d78a4:;
    r0 = _cfg_rd32((r4 + 0x634u));
    s[21] = 0x4222f983u;
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_003d78f4; }
    r0 = _cfg_rd32((r4 + 0x694u));
    r8 = 0x4342c8u;
    r7 = (r4) + (0x400u);
    s[0] = r0;
    r7 = (r7) + (0x294u);
    s[1] = _cfg_rd32((r8 + 0x8u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r8 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x28cu), s[0]);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
L_003d78f4:;
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x80000u), N, Z);
    if (Z) { goto L_003d7980; }
    r0 = (r4) + (0xcu);
    r1 = _cfg_rd32((r4 + 0x72cu));
    r2 = _cfg_rd32((r4 + 0x728u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = 0x0u;
    s[16] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[17] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[18] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    r0 = (r4) + (0xcu);
    s[1] = _cfg_rd32((r4 + 0x14u));
    { u32 _b = r0;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[18]) * _cfg_f32(s[0])));
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x328u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[16]) * _cfg_f32(s[0])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[17]) * _cfg_f32(s[0])));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x728u), r0);
    _cfg_wr32((r4 + 0x8u), s[1]);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    if (Z || (N != V)) { goto L_003d7980; }
    r1 = (r4) + (0x18u);
    r3 = _cfg_rd32((r4 + 0x20u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r4 + 0x8u), r3);
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x80000u);
    _cfg_wr32(r6, r0);
L_003d7980:;
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x800000u), N, Z);
    if (!Z) { r0 = r4; }
    if (!Z) { r0 = __h18_call_003d6a48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x634u));
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x3e8u);
    _cfg_wr32((sp + 0xb4u), r1);
    r1 = (r4) + (0x800u);
    r1 = (r1) + (0x18u);
    _cfg_wr32((sp + 0xb0u), r1);
    r1 = (r4) + (0x840u);
    _cfg_wr32((sp + 0x7cu), r1);
    r1 = (r4) + (0x810u);
    _cfg_wr32((sp + 0x78u), r1);
    r1 = (r4) + (0x7e0u);
    _cfg_wr32((sp + 0x80u), r1);
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x3bcu);
    _cfg_wr32((sp + 0x84u), r1);
    r1 = (r4) + (0x400u);
    r9 = (r4) + (0x400u);
    r7 = (r4) + (0x400u);
    r1 = (r1) + (0x3a4u);
    _cfg_logic_f((r0) & (0x100u), N, Z);
    r9 = (r9) + (0x2e4u);
    r7 = (r7) + (0x18cu);
    _cfg_wr32((sp + 0xb8u), r1);
    if (!Z) { goto L_003d7d90; }
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { goto L_003d7a70; }
    r0 = (r4) + (0x400u);
    r1 = (r4) + (0x400u);
    r0 = (r0) + (0x29cu);
    r1 = (r1) + (0x29cu);
    _cfg_wr32((sp + 0x68u), r0);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r8 = (r4) + (0x6a0u);
    r0 = r3;
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r5 + 0x1dcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x298u), s[0]);
    r1 = _cfg_rd32(r8);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r8, r1);
    r0 = _cfg_rd32((sp + 0x68u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d7a70; }
    goto L_003d7a64;
L_003d7a64:;
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x200u);
    _cfg_wr32(r6, r0);
L_003d7a70:;
    r1 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (Z) { goto L_003d7adc; }
    _cfg_logic_f((r1) & (0x200000u), N, Z);
    r8 = (r4) + (0x6b0u);
    if (Z) { goto L_003d7f50; }
    s[0] = _cfg_rd32((r5 + 0x1ecu));
    s[1] = _cfg_rd32((r5 + 0x230u));
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x2acu);
    s[16] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r4 + 0x6b4u));
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r5 + 0x230u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[16]) * _cfg_f32(s[0])));
    _cfg_wr32((r5 + 0x2a8u), s[1]);
L_003d7ab4:;
    r0 = _cfg_rd32((r4 + 0x6b0u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r8, r0);
    r1 = _cfg_rd32((r4 + 0x6acu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d7adc; }
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x200000u);
    r0 = (r0) & ~(0x400u);
    _cfg_wr32(r6, r0);
L_003d7adc:;
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x800u), N, Z);
    if (Z) { goto L_003d7b48; }
    s[0] = _cfg_rd32((r5 + 0x1e8u));
    s[1] = _cfg_rd32((r5 + 0x22cu));
    r0 = (r4) + (0x400u);
    r1 = (r4) + (0x400u);
    s[16] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r0 = (r0) + (0x2bcu);
    r1 = (r1) + (0x2bcu);
    _cfg_wr32((sp + 0xbcu), r0);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r8 = (r4) + (0x6c0u);
    r0 = r3;
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r5 + 0x1a4u), s[0]);
    r1 = _cfg_rd32(r8);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r8, r1);
    r0 = _cfg_rd32((sp + 0xbcu));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d7b48; }
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x800u);
    _cfg_wr32(r6, r0);
L_003d7b48:;
    r0 = _cfg_rd32((r4 + 0x634u));
    r1 = (r4) + (0x400u);
    r8 = (r4) + (0x400u);
    r1 = (r1) + (0x2dcu);
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    r8 = (r8) + (0x2d8u);
    _cfg_wr32((sp + 0xbcu), r1);
    if (Z) { goto L_003d7bbc; }
    s[0] = _cfg_rd32(r10);
    s[1] = _cfg_rd32(r11);
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x2d8u);
    s[16] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r4 + 0x6e0u));
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x2ccu), s[0]);
    r0 = _cfg_rd32((sp + 0xbcu));
    r1 = _cfg_rd32((sp + 0xbcu));
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r1, r0);
    r1 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d7bbc; }
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x1000u);
    _cfg_wr32(r6, r0);
L_003d7bbc:;
    r0 = _cfg_rd32((r4 + 0x634u));
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x1c4u);
    _cfg_wr32((sp + 0xc8u), r1);
    r1 = (r4) + (0x6f0u);
    r8 = (r4) + (0x400u);
    _cfg_logic_f((r0) & (0x2000u), N, Z);
    r8 = (r8) + (0x2f4u);
    _cfg_wr32((sp + 0xc4u), r1);
    if (Z) { goto L_003d7c6c; }
    r0 = (r9) + (0x4u);
    s[2] = _cfg_rd32(r7);
    s[5] = _cfg_rd32(r9);
    s[1] = _cfg_rd32((r7 + 0x4u));
    s[0] = _cfg_rd32((r7 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    r1 = (r4) + (0x6f0u);
    r0 = _cfg_rd32((sp + 0xc8u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r4 + 0x6f8u));
    s[18] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[2]));
    s[17] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[16] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[0]));
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    s[1] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    r0 = (r5) + (0x2e4u);
    _cfg_wr32((r5 + 0x2ecu), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r0 = _cfg_rd32(r8);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r8, r0);
    r1 = _cfg_rd32((sp + 0xc4u));
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d7c6c; }
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x2000u);
    _cfg_wr32(r6, r0);
L_003d7c6c:;
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x8000u), N, Z);
    if (Z) { goto L_003d7d10; }
    r0 = _cfg_rd32((sp + 0xc8u));
    r1 = (r4) + (0x6f0u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    s[4] = _cfg_rd32(r0);
    s[2] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x8u));
    r0 = 0x493530u;
    s[5] = _cfg_rd32(r0);
    s[3] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[16] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    s[17] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[18] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r0 = _cfg_rd32((r4 + 0x6f8u));
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    s[1] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    r0 = 0x493530u;
    s[2] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32(r0);
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32(r9, s[1]);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r9 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r9 + 0x8u), s[0]);
    r0 = _cfg_rd32(r8);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r8, r0);
    r1 = _cfg_rd32((sp + 0xc4u));
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d7d10; }
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x8000u);
    _cfg_wr32(r6, r0);
L_003d7d10:;
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x10000u), N, Z);
    if (Z) { goto L_003d7d48; }
    r0 = r4;
    r0 = __h18_call_003d6300(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x718u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x718u), r1);
    r0 = _cfg_rd32((r4 + 0x714u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d7d48; }
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x10000u);
    _cfg_wr32(r6, r0);
L_003d7d48:;
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x20000u), N, Z);
    if (Z) { goto L_003d7d84; }
    r0 = r4;
    r0 = __h18_call_003d704c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x6dcu));
    r1 = _cfg_rd32((sp + 0xbcu));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r1, r0);
    r1 = _cfg_rd32((r4 + 0x6d8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d7d84; }
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x20000u);
    _cfg_wr32(r6, r0);
L_003d7d84:;
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { goto L_003d7f74; }
L_003d7d90:;
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { goto L_003d7de8; }
    r8 = 0x4342c8u;
    r2 = _cfg_rd32((r4 + 0x7a4u));
    r0 = _cfg_rd32((r8 + 0x10u));
    r1 = _cfg_rd32((r8 + 0xcu));
    s[16] = _cfg_rd32((r8 + 0x14u));
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r5 + 0x394u), s[0]);
    r0 = _cfg_rd32((sp + 0xb8u));
    r1 = _cfg_rd32((sp + 0xb8u));
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r1, r0);
    r1 = _cfg_rd32((r8 + 0xcu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d7de8; }
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x200u);
    _cfg_wr32(r6, r0);
L_003d7de8:;
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x400u), N, Z);
    if (Z) { goto L_003d7e44; }
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x3b8u);
    r0 = _cfg_rd32((r4 + 0x7c0u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    s[16] = _cfg_rd32((r5 + 0x1ecu));
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r5 + 0x3acu), s[0]);
    r0 = _cfg_rd32((sp + 0x84u));
    r1 = _cfg_rd32((sp + 0x84u));
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r1, r0);
    r1 = 0x4342c8u;
    r1 = _cfg_rd32((r1 + 0x18u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d7e44; }
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x400u);
    _cfg_wr32(r6, r0);
L_003d7e44:;
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x800u), N, Z);
    if (Z) { goto L_003d7ea8; }
    s[0] = _cfg_rd32((r5 + 0x1e8u));
    s[1] = _cfg_rd32((r5 + 0x22cu));
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x3dcu);
    s[16] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r4 + 0x7e4u));
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r5 + 0x3c4u), s[0]);
    r0 = _cfg_rd32((sp + 0x80u));
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x1u);
    r0 = _cfg_rd32((sp + 0x80u));
    _cfg_wr32(r0, r1);
    r0 = 0x4342c8u;
    r0 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d7ea8; }
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x800u);
    _cfg_wr32(r6, r0);
L_003d7ea8:;
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    if (Z) { goto L_003d7f0c; }
    s[0] = _cfg_rd32(r10);
    s[1] = _cfg_rd32(r11);
    r1 = (r4) + (0x800u);
    r1 = (r1) + (0xcu);
    s[16] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r4 + 0x814u));
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r5 + 0x3e8u), s[0]);
    r0 = _cfg_rd32((sp + 0x78u));
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x1u);
    r0 = _cfg_rd32((sp + 0x78u));
    _cfg_wr32(r0, r1);
    r0 = 0x4342c8u;
    r0 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d7f0c; }
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x1000u);
    _cfg_wr32(r6, r0);
L_003d7f0c:;
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x2000u), N, Z);
    if (Z) { goto L_003d7fbc; }
    r0 = r4;
    r0 = __h18_call_003d6b64(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x840u));
    r1 = (r0) + (0x1u);
    r0 = _cfg_rd32((sp + 0x7cu));
    _cfg_wr32(r0, r1);
    r0 = 0x4342c8u;
    r0 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d7fbc; }
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x2000u);
    _cfg_wr32(r6, r0);
    goto L_003d7fbc;
L_003d7f50:;
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x2acu);
    r0 = _cfg_rd32((r4 + 0x6b4u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r5 + 0x1ecu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x2a8u), s[0]);
    goto L_003d7ab4;
L_003d7f74:;
    _cfg_wr32((r5 + 0x394u), s[19]);
    _cfg_wr32((r5 + 0x3acu), s[19]);
    _cfg_wr32((r5 + 0x3d0u), s[19]);
    _cfg_wr32((r5 + 0x3c4u), s[19]);
    r0 = _cfg_rd32((sp + 0xb4u));
    _cfg_wr32((r0 + 0x8u), s[19]);
    _cfg_wr32((r0 + 0x4u), s[19]);
    _cfg_wr32(r0, s[19]);
    r0 = _cfg_rd32((sp + 0xb0u));
    _cfg_wr32((r0 + 0x8u), s[19]);
    _cfg_wr32((r0 + 0x4u), s[19]);
    _cfg_wr32(r0, s[19]);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x7a4u), r0);
    _cfg_wr32((r4 + 0x7bcu), r0);
    _cfg_wr32((r4 + 0x7e0u), r0);
    _cfg_wr32((r4 + 0x810u), r0);
    _cfg_wr32((r4 + 0x840u), r0);
L_003d7fbc:;
    _cfg_wr32((sp + 0x64u), s[19]);
    _cfg_wr32((sp + 0x60u), s[19]);
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x4000u), N, Z);
    if (Z) { goto L_003d8000; }
    r0 = __h18_call_002582e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002580a8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002582e8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0018f554(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (sp + 0x60u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_003d8000:;
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (Z) { goto L_003d8060; }
    r0 = (r4) + (0x30u);
    r0 = __h18_call_002580a8(r0, r1, r2, r3);
    r1 = (sp) + (0x60u);
    r2 = (sp) + (0x64u);
    r0 = (r4) + (0x30u);
    r0 = __h18_call_0023abc0(r0, r1, r2, r3);
    r0 = (r4) + (0x30u);
    /* nop/hint */
    r0 = __h18_call_002273f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d8060; }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r4 + 0x34u), r0);
    _cfg_wr32((r4 + 0x38u), r0);
    _cfg_wr32((r4 + 0x3cu), r0);
    _cfg_wr32((r4 + 0x40u), r0);
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x40000u);
    _cfg_wr32(r6, r0);
L_003d8060:;
    _cfg_wr32((sp + 0x8cu), s[19]);
    _cfg_wr32((sp + 0x88u), s[19]);
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0x400000u), N, Z);
    if (Z) { goto L_003d80c8; }
    r0 = (r4) + (0x44u);
    r0 = __h18_call_002580a8(r0, r1, r2, r3);
    r1 = (sp) + (0x88u);
    r2 = (sp) + (0x8cu);
    r0 = (r4) + (0x44u);
    r0 = __h18_call_0023abc0(r0, r1, r2, r3);
    r0 = (r4) + (0x44u);
    /* nop/hint */
    r0 = __h18_call_002273f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d80c8; }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x44u), r0);
    _cfg_wr32((r4 + 0x48u), r0);
    _cfg_wr32((r4 + 0x4cu), r0);
    _cfg_wr32((r4 + 0x50u), r0);
    _cfg_wr32((r4 + 0x54u), r0);
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) & ~(0x400000u);
    _cfg_wr32(r6, r0);
L_003d80c8:;
    s[0] = s[19];
    r1 = 0x1u;
    s[1] = 0x42800000u;
    r0 = (sp) + (0x28u);
    _cfg_wr32((sp + 0x90u), s[0]);
    s[2] = s[0];
    _cfg_wr32((sp + 0x94u), s[20]);
    _cfg_wr32((sp + 0x98u), s[0]);
    r0 = __h18_call_00292c7c(r0, r1, r2, r3);
    r0 = (r4) + (0x580u);
    s[11] = _cfg_rd32((sp + 0x28u));
    s[2] = _cfg_rd32(r0);
    s[10] = _cfg_rd32((sp + 0x38u));
    s[9] = _cfg_rd32((sp + 0x48u));
    s[18] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[2]));
    s[16] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[2]));
    s[17] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[2]));
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[8] = _cfg_rd32((sp + 0x2cu));
    s[7] = _cfg_rd32((sp + 0x3cu));
    s[6] = _cfg_rd32((sp + 0x4cu));
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[5] = _cfg_rd32((sp + 0x30u));
    s[4] = _cfg_rd32((sp + 0x40u));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[8]) * _cfg_f32(s[1])));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[7]) * _cfg_f32(s[1])));
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[6]) * _cfg_f32(s[1])));
    s[3] = _cfg_rd32((sp + 0x50u));
    s[1] = 0x3cc90fdbu;
    r1 = (sp) + (0xb8u);
    r0 = (sp) + (0x7cu);
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[5]) * _cfg_f32(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[4]) * _cfg_f32(s[0])));
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    s[0] = _cfg_rd32((r5 + 0x19cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[18]));
    s[6] = _cfg_rd32((sp + 0xb8u));
    s[3] = _cfg_rd32((sp + 0x7cu));
    r0 = (r4) + (0x580u);
    s[4] = _cfg_u32(_cfg_f32(s[20]) - _cfg_f32(s[6]));
    s[8] = s[6];
    r3 = (sp) + (0x14u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[16]) * _cfg_f32(s[16])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[17]) * _cfg_f32(s[17])));
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[20]) / _cfg_f32(s[1]));
    s[5] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    s[7] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    s[17] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[5]));
    s[15] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[12] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[13] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[10] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[0]));
    s[7] = s[6];
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[4]) * _cfg_f32(s[17])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[4]) * _cfg_f32(s[16])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[4]) * _cfg_f32(s[15])));
    s[11] = s[12];
    s[14] = s[13];
    s[9] = s[10];
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) - (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[3]) * _cfg_f32(s[5])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) - (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) - (_cfg_f32(s[3]) * _cfg_f32(s[5])));
    _cfg_wr32((sp + 0x28u), s[8]);
    _cfg_wr32((sp + 0x2cu), s[11]);
    _cfg_wr32((sp + 0x30u), s[14]);
    _cfg_wr32((sp + 0x34u), s[19]);
    _cfg_wr32((sp + 0x38u), s[12]);
    _cfg_wr32((sp + 0x3cu), s[7]);
    _cfg_wr32((sp + 0x40u), s[9]);
    _cfg_wr32((sp + 0x44u), s[19]);
    _cfg_wr32((sp + 0x48u), s[13]);
    _cfg_wr32((sp + 0x4cu), s[10]);
    _cfg_wr32((sp + 0x50u), s[6]);
    _cfg_wr32((sp + 0x54u), s[19]);
    s[0] = _cfg_rd32(r0);
    s[4] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[3] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[0]));
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x168u);
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[11]) * _cfg_f32(s[4])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[7]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[10]) * _cfg_f32(s[4])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[14]) * _cfg_f32(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[9]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[6]) * _cfg_f32(s[1])));
    _cfg_wr32((sp + 0x8u), s[3]);
    _cfg_wr32((sp + 0xcu), s[2]);
    _cfg_wr32((sp + 0x10u), s[0]);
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
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x258u);
    s[1] = _cfg_rd32((sp + 0x14u));
    s[4] = _cfg_rd32(r0);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[4] = r1;
    _cfg_wr32((sp + 0x14u), s[1]);
    s[5] = _cfg_rd32((r0 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    s[5] = r2;
    _cfg_wr32((sp + 0x18u), s[4]);
    s[6] = _cfg_rd32((r0 + 0x8u));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[6]));
    _cfg_wr32((sp + 0x1cu), s[5]);
    r0 = _cfg_rd32((sp + 0xb4u));
    s[6] = _cfg_rd32(r0);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[6]));
    _cfg_wr32((sp + 0x14u), s[1]);
    s[6] = _cfg_rd32((r0 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[6]));
    _cfg_wr32((sp + 0x18u), s[4]);
    s[6] = _cfg_rd32((r0 + 0x8u));
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x2ccu);
    s[7] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[6]));
    _cfg_wr32((sp + 0x1cu), s[7]);
    s[5] = _cfg_rd32(r0);
    s[6] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[5]));
    _cfg_wr32((sp + 0x14u), s[6]);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[5] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x18u), s[5]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    r0 = (sp) + (0x8u);
    s[1] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x1cu), s[1]);
    s[4] = _cfg_rd32((r5 + 0x270u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0x1cu), s[1]);
    s[4] = _cfg_rd32((r5 + 0x394u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0x1cu), s[1]);
    s[4] = _cfg_rd32((r5 + 0x298u));
    s[4] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0x1cu), s[4]);
    s[1] = _cfg_rd32((r5 + 0x198u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x8u), s[3]);
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[6]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0xcu), s[2]);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    _cfg_wr32((sp + 0x10u), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r0 = _cfg_rd32((sp + 0xb0u));
    s[0] = _cfg_rd32(r0);
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x8u), s[0]);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0xcu), s[1]);
    s[2] = _cfg_rd32((r0 + 0x8u));
    r0 = (r4) + (0x640u);
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x10u), s[2]);
    s[3] = _cfg_rd32(r9);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x8u), s[0]);
    s[3] = _cfg_rd32((r9 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0xcu), s[1]);
    s[3] = _cfg_rd32((r9 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x10u), s[2]);
    s[3] = _cfg_rd32(r0);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x8u), s[0]);
    s[3] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0xcu), s[1]);
    s[3] = _cfg_rd32((r0 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x288u);
    _cfg_wr32((sp + 0x10u), s[2]);
    r1 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { goto L_003d83f4; }
    s[3] = _cfg_rd32(r0);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x8u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0xcu), s[0]);
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x10u), s[0]);
L_003d83f4:;
    r1 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r1) & (0x80u), N, Z);
    if (Z) { goto L_003d8424; }
    s[0] = _cfg_rd32(r0);
    s[0] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x14u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x18u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x1cu), s[0]);
L_003d8424:;
    r0 = (sp) + (0x8u);
    s[1] = _cfg_rd32((sp + 0x60u));
    s[0] = _cfg_rd32((sp + 0x88u));
    s[4] = _cfg_rd32((sp + 0x64u));
    r6 = (r4) + (0x400u);
    { u32 _b = r0;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x14u);
    r6 = (r6) + (0x364u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x8u), s[2]);
    s[5] = _cfg_rd32((sp + 0x8cu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[5]));
    _cfg_wr32((sp + 0xcu), s[3]);
    { u32 _b = r0;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    s[4] = _cfg_rd32(r6);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0x8u), s[2]);
    s[4] = _cfg_rd32((r6 + 0x4u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0xcu), s[3]);
    s[5] = _cfg_rd32((r6 + 0x8u));
    s[4] = _cfg_rd32((sp + 0x10u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((sp + 0x10u), s[4]);
    s[5] = _cfg_rd32(r4);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    _cfg_wr32((sp + 0x8u), s[2]);
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    goto L_003d84c4;
L_003d84c4:;
    _cfg_wr32((sp + 0xcu), s[2]);
    s[2] = _cfg_rd32((r4 + 0x8u));
    r8 = (r4) + (0x400u);
    r8 = (r8) + (0x338u);
    s[2] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x10u), s[2]);
    s[2] = _cfg_rd32(r4);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x14u), s[0]);
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x18u), s[1]);
    s[3] = _cfg_rd32((r4 + 0x8u));
    s[2] = _cfg_rd32((sp + 0x1cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x1cu), s[2]);
    s[3] = _cfg_rd32(r8);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x14u), s[0]);
    s[0] = _cfg_rd32((r8 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x18u), s[0]);
    s[0] = _cfg_rd32((r8 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x1cu), s[0]);
    r0 = _cfg_rd32((r4 + 0x634u));
    _cfg_logic_f((r0) & (0xc000000u), N, Z);
    if (Z) { goto L_003d8550; }
    s[1] = s[20];
    s[0] = _cfg_rd32((r5 + 0x164u));
    r0 = (r4) + (0x58u);
    r0 = __h18_call_002c1774(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003d8560;
L_003d8550:;
    s[1] = s[20];
    s[0] = _cfg_rd32((r5 + 0x160u));
    r0 = (r4) + (0x58u);
    r0 = __h18_call_002c1774(r0, r1, r2, r3);
L_003d8560:;
    s[0] = _cfg_rd32((r5 + 0x1a4u));
    s[1] = _cfg_rd32((r5 + 0x3c4u));
    _cfg_wr32((sp + 0x9cu), s[19]);
    _cfg_wr32((sp + 0xa0u), s[19]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r1 = (sp) + (0x9cu);
    r0 = (sp) + (0x90u);
    r3 = (sp) + (0x8u);
    r2 = (sp) + (0x14u);
    _cfg_wr32((sp + 0xa4u), s[0]);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (r4) + (0x58u);
    r0 = r4;
    r0 = __h18_call_003d5d1c(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r5 + 0x1a8u));
    s[1] = _cfg_rd32((r5 + 0x3acu));
    s[2] = _cfg_rd32((r5 + 0x2a8u));
    r1 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[1] = 0x3dcccccdu;
    r0 = (r4) + (0x58u);
    s[16] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[2] = 0x46c80000u;
    s[0] = s[16];
    r0 = __h18_call_001db28c(r0, r1, r2, r3);
    r0 = (sp) + (0x14u);
    /* nop/hint */
    r0 = __h18_call_00211b44(r0, r1, r2, r3);
    r0 = (sp) + (0x8u);
    /* nop/hint */
    r0 = __h18_call_00211b6c(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_00221a60(r0, r1, r2, r3);
    r9 = (sp) + (0x14u);
    r0 = (r4) + (0x400u);
    { u32 _b = r9;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = (r0) + (0x174u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r3 = (sp) + (0x8u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    s[0] = r0;
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = (r4) + (0x400u);
    s[1] = _cfg_rd32(r6);
    r0 = (r0) + (0x37cu);
    r4 = (r4) + (0x400u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r4 = (r4) + (0x388u);
    _cfg_wr32(r7, s[0]);
    s[0] = r1;
    s[1] = _cfg_rd32((r6 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r7 + 0x4u), s[0]);
    s[0] = r2;
    s[1] = _cfg_rd32((r6 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r7 + 0x8u), s[0]);
    s[1] = _cfg_rd32(r8);
    s[0] = _cfg_rd32((sp + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32(r0, s[0]);
    s[1] = _cfg_rd32((r8 + 0x4u));
    s[0] = _cfg_rd32((sp + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x4u), s[0]);
    s[1] = _cfg_rd32((r8 + 0x8u));
    s[0] = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[1] = _cfg_rd32(r6);
    s[0] = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32(r4, s[0]);
    s[1] = _cfg_rd32((r6 + 0x4u));
    s[0] = _cfg_rd32((sp + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x4u), s[0]);
    s[1] = _cfg_rd32((r6 + 0x8u));
    s[0] = _cfg_rd32((sp + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x8u), s[0]);
L_003d86a8:;
    r0 = 0x0u;
L_003d86ac:;
    sp = (sp) + (0xccu);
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
// Original partial readable draft retained for reconstruction; not compiled.
s32 ui_func_003d7630(ResultWork* work, s32 frame) {
    (void)frame;                                          // r1 is unused
    if (work->state_28 == 0) {                            // 0x003D7640
        return 0;
    }
    if (work->state_28 == 2) {
        return -1;                                        // 0x003D7658
    }
    if (work->state_28 != 1) {
        return 0;
    }

    // The listing writes `[r6]` (work+0x634) after every clear; binding a
    // reference keeps the sub-calls observing the same bits.
    u32& flags = work->flags_634;
    u8* const base = reinterpret_cast<u8*>(work);

    // ---- bit 0: spin timer (0x003D7664..0x003D76B0) ------------------------
    if ((flags & 1u) != 0) {
        Result_UpdateSpin(work, *I32At(work, 0x63C));
        const s32 t = *I32At(work, 0x63C) + 1;
        *I32At(work, 0x63C) = t;
        if (t > *I32At(work, 0x638)) {
            flags &= ~1u;
        }
    }

    // ---- bit 1: random jitter (0x003D76B4..0x003D7784) ---------------------
    if ((flags & 2u) != 0) {
        f32 amount;
        if (work->mode_64c == 0) {
            amount = 0.2f;                                // 0x3E4CCCCD
        } else if (work->mode_64c == 1) {
            amount = 1.0f;
        } else {
            amount = 0.0f;
        }
        const f32 rx = static_cast<f32>(RandomInclusive(-100, 100));
        const f32 ry = static_cast<f32>(RandomInclusive(-100, 100));
        const f32 rz = static_cast<f32>(RandomInclusive(-100, 100));
        *F32At(work, 0x640) = amount * rx * 0.01f;        // 0x003D7738
        *F32At(work, 0x644) = amount * ry * 0.01f;
        *F32At(work, 0x648) = amount * rz * 0.01f;
        const s32 t = work->timer_654 + 1;
        work->timer_654 = t;
        if (t > work->limit_650) {                        // 0x003D7760
            flags &= ~2u;
            *F32At(work, 0x640) = 0.0f;                   // 0x003D7778
            *F32At(work, 0x644) = 0.0f;
            *F32At(work, 0x648) = 0.0f;
        }
    }

    // ---- bit 2: X interpolation (0x003D7788..0x003D77FC) ------------------
    if ((flags & 4u) != 0) {
        const f32 delta = *F32At(work, 0x5AC) - *F32At(work, 0x568);
        const f32 e = UiMath_Ease(*I32At(work, 0x66C), *I32At(work, 0x664),
                                  *I32At(work, 0x668));
        *F32At(work, 0x658) = e * delta;                  // 0x003D77D4
        const s32 t = *I32At(work, 0x668) + 1;
        *I32At(work, 0x668) = t;
        if (t > *I32At(work, 0x664)) {
            flags &= ~4u;
        }
    }

    // ---- bit 3: Y interpolation (0x003D77FC..0x003D7860) ------------------
    if ((flags & 8u) != 0) {
        const f32 delta = *F32At(work, 0x5DC) - *F32At(work, 0x598);
        const f32 e = UiMath_Ease(*I32At(work, 0x67C), *I32At(work, 0x674),
                                  *I32At(work, 0x678));
        *F32At(work, 0x670) = e * delta;                  // 0x003D7838
        const s32 t = *I32At(work, 0x678) + 1;
        *I32At(work, 0x678) = t;
        if (t > *I32At(work, 0x674)) {
            flags &= ~8u;
        }
    }

    // ---- bit 4: fade timer (0x003D7860..0x003D78A4) -----------------------
    if ((flags & 0x10u) != 0) {
        Result_UpdateFade(work, *I32At(work, 0x684));
        const s32 t = *I32At(work, 0x684) + 1;
        *I32At(work, 0x684) = t;
        if (t > *I32At(work, 0x680)) {
            flags &= ~0x10u;
        }
    }

    // ---- bit 5: sine pulse (0x003D78A4..0x003D78F4) -----------------------
    if ((flags & 0x20u) != 0) {
        const f32 angle = static_cast<f32>(*I32At(work, 0x694)) *
                          g_ResultAnim.field_08 * 40.7436638f;
        *F32At(work, 0x68C) =
            ui_func_002b740c(angle) * g_ResultAnim.field_04;
        ++*I32At(work, 0x694);
    }

    // ---- bit 0x80000: slide-in interpolation (0x003D78F4..0x003D7980) -----
    if ((flags & 0x80000u) != 0) {
        // 0x003D790C: vldmia [work+0x0C] {s0..s5}, then
        //   s16 = s3-s0 = work[0x18]-work[0x0C]
        //   s17 = s4-s1 = work[0x1C]-work[0x10]
        //   s18 = s5-s2 = work[0x20]-work[0x14]
        const f32 dx = *F32At(work, 0x18) - *F32At(work, 0x0C);
        const f32 dy = *F32At(work, 0x1C) - *F32At(work, 0x10);
        const f32 dz = *F32At(work, 0x20) - *F32At(work, 0x14);
        const f32 e = UiMath_Ease(0, *I32At(work, 0x72C),
                                  *I32At(work, 0x728));
        // 0x003D7924..0x003D7958: interpolate from the +0x0C triple and
        // store X/Y/Z as work[0x00]/[0x04]/[0x08].
        *F32At(work, 0x00) = *F32At(work, 0x0C) + dx * e;
        *F32At(work, 0x04) = *F32At(work, 0x10) + dy * e;
        *F32At(work, 0x08) = *F32At(work, 0x14) + dz * e;
        const s32 t = *I32At(work, 0x728) + 1;
        *I32At(work, 0x728) = t;
        if (t > *I32At(work, 0x72C)) {
            *F32At(work, 0x00) = *F32At(work, 0x18);
            *F32At(work, 0x04) = *F32At(work, 0x1C);
            *F32At(work, 0x08) = *F32At(work, 0x20);
            flags &= ~0x80000u;
        }
    }

    // ---- bit 0x800000: slide update (0x003D7980..0x003D7990) --------------
    if ((flags & 0x800000u) != 0) {
        Result_UpdateSlide(work);
    }

    // Group pointers rebuilt at 0x003D7994..0x003D79F0.
    const u32 p_7e8 = 0x7E8;                              // [sp+0xB4]
    const u32 p_818 = 0x818;                              // [sp+0xB0]
    const u32 p_840 = 0x840;                              // [sp+0x7C]
    const u32 p_810 = 0x810;                              // [sp+0x78]
    const u32 p_7e0 = 0x7E0;                              // [sp+0x80]
    const u32 p_7bc = 0x7BC;                              // [sp+0x84]
    const u32 p_7a4 = 0x7A4;                              // [sp+0xB8]
    const u32 p_6e4 = 0x6E4;                              // sb
    const u32 p_58c = 0x58C;                              // r7

    if ((flags & 0x100u) == 0) {
        // ---- first animation group (0x003D79F4..0x003D7D84) ---------------
        if ((flags & 0x200u) != 0) {
            const f32 e = UiMath_Ease(*I32At(work, 0x6A4),
                                      *I32At(work, 0x69C),
                                      *I32At(work, 0x6A0));
            *F32At(work, 0x698) = e * *F32At(work, 0x5DC);
            const s32 t = *I32At(work, 0x6A0) + 1;
            *I32At(work, 0x6A0) = t;
            if (t > *I32At(work, 0x69C)) {
                flags &= ~0x200u;
            }
        }
        if ((flags & 0x400u) != 0) {
            if ((flags & 0x200000u) != 0) {
                const f32 delta = *F32At(work, 0x5EC) - *F32At(work, 0x630);
                const f32 e = UiMath_Ease(*I32At(work, 0x6B4),
                                          *I32At(work, 0x6AC),
                                          *I32At(work, 0x6B0));
                *F32At(work, 0x6A8) =
                    *F32At(work, 0x630) + delta * e;
                const s32 t = *I32At(work, 0x6B0) + 1;
                *I32At(work, 0x6B0) = t;
                if (t > *I32At(work, 0x6AC)) {
                    flags &= ~0x200000u;
                    flags &= ~0x400u;
                }
            } else {
                // 0x003D7F50: hold at the end position, then reuse the timer.
                const f32 e = UiMath_Ease(*I32At(work, 0x6B4),
                                          *I32At(work, 0x6AC),
                                          *I32At(work, 0x6B0));
                *F32At(work, 0x6A8) = e * *F32At(work, 0x5EC);
                const s32 t = *I32At(work, 0x6B0) + 1;
                *I32At(work, 0x6B0) = t;
                if (t > *I32At(work, 0x6AC)) {
                    flags &= ~0x200000u;
                    flags &= ~0x400u;
                }
            }
        }
        if ((flags & 0x800u) != 0) {
            const f32 delta = *F32At(work, 0x5E8) - *F32At(work, 0x62C);
            const f32 e = UiMath_Ease(*I32At(work, 0x6C4),
                                      *I32At(work, 0x6BC),
                                      *I32At(work, 0x6C0));
            *F32At(work, 0x5A4) = e * delta;
            const s32 t = *I32At(work, 0x6C0) + 1;
            *I32At(work, 0x6C0) = t;
            if (t > *I32At(work, 0x6BC)) {
                flags &= ~0x800u;
            }
        }
        if ((flags & 0x1000u) != 0) {
            const f32 delta = *F32At(work, 0x5AC) - *F32At(work, 0x568);
            const f32 e = UiMath_Ease(*I32At(work, 0x6E0),
                                      *I32At(work, 0x6D8),
                                      *I32At(work, 0x6DC));
            *F32At(work, 0x6CC) = e * delta;
            const s32 t = *I32At(work, 0x6DC) + 1;
            *I32At(work, 0x6DC) = t;
            if (t > *I32At(work, 0x6D8)) {
                flags &= ~0x1000u;
            }
        }
        if ((flags & 0x2000u) != 0) {
            const f32 dx = *F32At(work, p_58c) - *F32At(work, p_6e4);
            const f32 dy = *F32At(work, 0x590) - *F32At(work, 0x6E8);
            const f32 dz = *F32At(work, 0x594) - *F32At(work, 0x6EC);
            const f32 e = UiMath_Ease(*I32At(work, 0x6F8),
                                      *I32At(work, 0x6F0),
                                      *I32At(work, 0x6F4));
            *F32At(work, p_6e4) =
                (*F32At(work, 0x5C4) - dx) * e;
            *F32At(work, 0x6E8) =
                (*F32At(work, 0x5C8) - dy) * e;
            *F32At(work, 0x6EC) =
                (*F32At(work, 0x5CC) - dz) * e;
            const s32 t = *I32At(work, 0x6F4) + 1;
            *I32At(work, 0x6F4) = t;
            if (t > *I32At(work, 0x6F0)) {
                flags &= ~0x2000u;
            }
        }
        if ((flags & 0x8000u) != 0) {
            const f32 dx = *F32At(work, 0x5C4) - g_ResultOrigin[0];
            const f32 dy = *F32At(work, 0x5C8) - g_ResultOrigin[1];
            const f32 dz = *F32At(work, 0x5CC) - g_ResultOrigin[2];
            const f32 e = UiMath_Ease(*I32At(work, 0x6F8),
                                      *I32At(work, 0x6F0),
                                      *I32At(work, 0x6F4));
            *F32At(work, p_6e4) = g_ResultOrigin[0] + dx * e;
            *F32At(work, 0x6E8) = g_ResultOrigin[1] + dy * e;
            *F32At(work, 0x6EC) = g_ResultOrigin[2] + dz * e;
            const s32 t = *I32At(work, 0x6F4) + 1;
            *I32At(work, 0x6F4) = t;
            if (t > *I32At(work, 0x6F0)) {
                flags &= ~0x8000u;
            }
        }
        if ((flags & 0x10000u) != 0) {
            Result_UpdateBars(work);                       // 0x003D7D20
            const s32 t = *I32At(work, 0x718) + 1;
            *I32At(work, 0x718) = t;
            if (t > *I32At(work, 0x714)) {
                flags &= ~0x10000u;
            }
        }
        if ((flags & 0x20000u) != 0) {
            Result_UpdatePanel(work);                      // 0x003D7D58
            const s32 t = *I32At(work, 0x6DC) + 1;
            *I32At(work, 0x6DC) = t;
            if (t > *I32At(work, 0x6D8)) {
                flags &= ~0x20000u;
            }
        }
    } else {
        // ---- second animation group (0x003D7D90..0x003D7D84) --------------
        if ((flags & 0x200u) != 0) {
            const f32 e = UiMath_Ease(g_ResultAnim.field_10,
                                      g_ResultAnim.field_0c,
                                      *I32At(work, p_7a4));
            *F32At(work, 0x794) = e * g_ResultAnim.field_14;
            const s32 t = *I32At(work, 0x7A4) + 1;
            *I32At(work, 0x7A4) = t;
            if (t > g_ResultAnim.field_0c) {
                flags &= ~0x200u;
            }
        }
        if ((flags & 0x400u) != 0) {
            const f32 e = UiMath_Ease(*I32At(work, 0x7C0),
                                      *I32At(work, 0x7B8),
                                      *I32At(work, 0x7BC));
            *F32At(work, 0x7AC) = e * *F32At(work, 0x5EC);
            const s32 t = *I32At(work, p_7bc) + 1;
        *I32At(work, p_7bc) = t;
            if (t > g_ResultAnim.field_18) {
                flags &= ~0x400u;
            }
        }
        if ((flags & 0x800u) != 0) {
            const f32 delta = *F32At(work, 0x5E8) - *F32At(work, 0x62C);
            const f32 e = UiMath_Ease(*I32At(work, 0x7E4),
                                      *I32At(work, 0x7DC),
                                      *I32At(work, 0x7E0));
            *F32At(work, 0x7C4) = e * delta;
            const s32 t = *I32At(work, p_7e0) + 1;
        *I32At(work, p_7e0) = t;
            if (t > g_ResultAnim.field_1c) {
                flags &= ~0x800u;
            }
        }
        if ((flags & 0x1000u) != 0) {
            const f32 delta = *F32At(work, 0x5AC) - *F32At(work, 0x568);
            const f32 e = UiMath_Ease(*I32At(work, 0x814),
                                      *I32At(work, 0x80C),
                                      *I32At(work, 0x810));
            *F32At(work, p_7e8) = e * delta;
            const s32 t = *I32At(work, p_810) + 1;
        *I32At(work, p_810) = t;
            if (t > g_ResultAnim.field_20) {
                flags &= ~0x1000u;
            }
        }
        if ((flags & 0x2000u) != 0) {
            Result_UpdateScale(work);                      // 0x003D7F1C
            const s32 t = *I32At(work, p_840) + 1;
        *I32At(work, p_840) = t;
            if (t > g_ResultAnim.field_24) {
                flags &= ~0x2000u;
            }
        }
    }

    if ((flags & 0x100u) == 0) {
        // ---- reset the second-group values (0x003D7F74..0x003D7FB8) -------
        *F32At(work, 0x794) = 0.0f;
        *F32At(work, 0x7AC) = 0.0f;
        *F32At(work, 0x7D0) = 0.0f;
        *F32At(work, 0x7C4) = 0.0f;
        *F32At(work, p_7e8) = 0.0f;
        *F32At(work, 0x7EC) = 0.0f;
        *F32At(work, 0x7F0) = 0.0f;
        *F32At(work, p_818) = 0.0f;
        *F32At(work, 0x81C) = 0.0f;
        *F32At(work, 0x820) = 0.0f;
        work->field_7a4 = 0;
        work->field_7bc = 0;
        work->field_7e0 = 0;
        work->field_810 = 0;
        work->field_840 = 0;
    }

    // ---- object bounds probes (0x003D7FBC..0x003D80C4) --------------------
    f32 bound_w = 0.0f;                                   // [sp+0x60]
    f32 bound_h = 0.0f;                                   // [sp+0x64]
    f32 bound_w2 = 0.0f;                                  // [sp+0x88]
    f32 bound_h2 = 0.0f;                                  // [sp+0x8C]
    if ((flags & 0x4000u) != 0) {
        void* scene = UiScene_GetFocus();
        UiObject_UpdateBounds(scene);
        void* record = UiScene_GetTransform(UiScene_GetFocus());
        bound_w = *reinterpret_cast<const f32*>(record);
        bound_h = *reinterpret_cast<const f32*>(
            static_cast<const u8*>(record) + 4);
    }
    if ((flags & 0x40000u) != 0) {
        UiObject_UpdateBounds(base + 0x30);
        UiObject_GetSize(base + 0x30, &bound_w, &bound_h);
        if (UiObject_IsReady(base + 0x30)) {
            for (s32 i = 0; i < 5; ++i) {
                *I32At(work, 0x30 + i * 4) = 0;
            }
            flags &= ~0x40000u;
        }
    }
    if ((flags & 0x400000u) != 0) {
        UiObject_UpdateBounds(base + 0x44);
        UiObject_GetSize(base + 0x44, &bound_w2, &bound_h2);
        if (UiObject_IsReady(base + 0x44)) {
            for (s32 i = 0; i < 5; ++i) {
                *I32At(work, 0x44 + i * 4) = 0;
            }
            flags &= ~0x400000u;
        }
    }

    // ---- transform build (0x003D80C8..0x003D8260) -------------------------
    f32 m[12] = {};                                       // [sp+0x28]
    // The listing sets [sp+0x90..0x98] = {0,1,0}; the euler constructor only
    // consumes the three float arguments in s0..s2.
    f32 up[3] = {0.0f, 1.0f, 0.0f};                       // [sp+0x90]
    Matrix_FromEuler(m, 1, 0.0f, 64.0f, 0.0f);             // 0x003D80E8

    const f32 sx = work->scale_580[0];
    const f32 sy = work->scale_580[1];
    const f32 sz = work->scale_580[2];
    f32 vx = m[0] * sx + m[1] * sy + m[2] * sz;
    f32 vy = m[4] * sx + m[5] * sy + m[6] * sz;
    f32 vz = m[8] * sx + m[9] * sy + m[10] * sz;

    const f32 len = std::sqrt(vx * vx + vy * vy + vz * vz);
    const f32 inv = (len != 0.0f) ? (1.0f / len) : 0.0f;
    vx *= inv;
    vy *= inv;
    vz *= inv;

    // 0x003D8138..0x003D8218: sine/cos from the rotation angle at +0x59C,
    // then a Rodrigues matrix into m[].
    f32 sin_a = 0.0f;
    f32 cos_a = 1.0f;
    {
        const f32 angle = *F32At(work, 0x59C) * 0.024543693f *
                          40.7436638f;
        UiMath_SinCos(&sin_a, &cos_a, angle);
    }
    const f32 t = 1.0f - cos_a;
    const f32 xx = vx * vx;
    const f32 yy = vy * vy;
    const f32 zz = vz * vz;
    const f32 xy = vx * vy;
    const f32 xz = vx * vz;
    const f32 yz = vy * vz;
    f32 rot[12] = {};
    rot[0] = cos_a + t * xx;
    rot[1] = t * xy - sin_a * vz;
    rot[2] = t * xz + sin_a * vy;
    rot[4] = t * xy + sin_a * vz;
    rot[5] = cos_a + t * yy;
    rot[6] = t * yz - sin_a * vx;
    rot[8] = t * xz - sin_a * vy;
    rot[9] = t * yz + sin_a * vx;
    rot[10] = cos_a + t * zz;

    f32 scaled[3];
    scaled[0] = rot[0] * sx + rot[1] * sy + rot[2] * sz;
    scaled[1] = rot[4] * sx + rot[5] * sy + rot[6] * sz;
    scaled[2] = rot[8] * sx + rot[9] * sy + rot[10] * sz;

    f32 pos[3];                                            // [sp+0x14]
    pos[0] = *F32At(work, 0x568) + *F32At(work, 0x658);
    pos[1] = *F32At(work, 0x56C) + *F32At(work, 0x65C);
    pos[2] = *F32At(work, 0x570) + *F32At(work, 0x660);
    pos[0] += *F32At(work, p_7e8);
    pos[1] += *F32At(work, 0x7EC);
    pos[2] += *F32At(work, 0x7F0);
    pos[0] += *F32At(work, 0x6CC);
    pos[1] += *F32At(work, 0x6D0);
    pos[2] += *F32At(work, 0x6D4);
    pos[2] += *F32At(work, 0x670);
    pos[2] += *F32At(work, 0x794);
    pos[2] += *F32At(work, 0x698);

    const f32 scale = *F32At(work, 0x598);
    scaled[0] *= scale;
    scaled[1] *= scale;
    scaled[2] *= scale;

    f32 p8[3];                                             // [sp+8]
    p8[0] = scaled[0] + pos[0];
    p8[1] = scaled[1] + pos[1];
    p8[2] = scaled[2] + pos[2];
    p8[0] += *F32At(work, p_818);
    p8[1] += *F32At(work, 0x81C);
    p8[2] += *F32At(work, 0x820);
    p8[0] += *F32At(work, p_6e4);
    p8[1] += *F32At(work, 0x6E8);
    p8[2] += *F32At(work, 0x6EC);
    p8[0] += *F32At(work, 0x640);
    p8[1] += *F32At(work, 0x644);
    p8[2] += *F32At(work, 0x648);
    if ((flags & 0x40u) != 0) {
        p8[0] += *F32At(work, 0x688);
        p8[1] += *F32At(work, 0x68C);
        p8[2] += *F32At(work, 0x690);
    }
    if ((flags & 0x80u) != 0) {
        pos[0] += *F32At(work, 0x688);
        pos[1] += *F32At(work, 0x68C);
        pos[2] += *F32At(work, 0x690);
    }

    // 0x003D8424..0x003D8474: fold in the two bound sizes.
    p8[0] += bound_w;
    p8[1] += bound_h;
    p8[0] += bound_w2;
    p8[1] += bound_h2;
    pos[0] += bound_w;
    pos[1] += bound_h;
    pos[0] += bound_w2;
    pos[1] += bound_h2;

    p8[0] += *F32At(work, 0x764);
    p8[1] += *F32At(work, 0x768);
    p8[2] += *F32At(work, 0x76C);
    p8[0] += *F32At(work, 0x000);
    p8[1] += *F32At(work, 0x004);
    p8[2] += *F32At(work, 0x008);
    pos[0] += *F32At(work, 0x000);
    pos[1] += *F32At(work, 0x004);
    pos[2] += *F32At(work, 0x008);
    pos[0] += *F32At(work, 0x738);
    pos[1] += *F32At(work, 0x73C);
    pos[2] += *F32At(work, 0x740);

    // 0x003D8528..0x003D8560
    if ((flags & 0x0C000000u) != 0) {
        Effect_SetScale(base + 0x58, *F32At(work, 0x564), 1.0f);
    } else {
        Effect_SetScale(base + 0x58, *F32At(work, 0x560), 1.0f);
    }

    f32 effect_out[3] = {0.0f, 0.0f, 0.0f};                // [sp+0x9C]
    effect_out[2] = *F32At(work, 0x5A4) + *F32At(work, 0x7C4);

    Result_DrawEffect(work, base + 0x58, pos, p8, up,
                      effect_out);                        // 0x003D8594

    const f32 alpha = *F32At(work, 0x5A8) + *F32At(work, 0x7AC) +
                      *F32At(work, 0x6A8);
    // 0x003D85A4 sets r1=0 in addition to s0/s1/s2.
    Effect_SetAlphaScale(base + 0x58, 0, alpha, 0.1f, 100.0f); // 0x003D85C0

    UiMath_ApplyMatrixA(pos);                              // 0x003D85CC
    UiMath_ApplyMatrixB(p8);                               // 0x003D85D8
    UiMath_ScaleCurrent(alpha);                            // 0x003D85E4

    *F32At(work, 0x574) = pos[0];
    *F32At(work, 0x578) = pos[1];
    *F32At(work, 0x57C) = pos[2];
    *F32At(work, p_58c) = p8[0];
    *F32At(work, 0x590) = p8[1];
    *F32At(work, 0x594) = p8[2];

    *F32At(work, p_58c) -= *F32At(work, 0x764);            // 0x003D860C
    *F32At(work, 0x590) -= *F32At(work, 0x768);
    *F32At(work, 0x594) -= *F32At(work, 0x76C);
    *F32At(work, 0x77C) = pos[0] - *F32At(work, 0x738);
    *F32At(work, 0x780) = pos[1] - *F32At(work, 0x73C);
    *F32At(work, 0x784) = pos[2] - *F32At(work, 0x740);
    *F32At(work, 0x788) = p8[0] - *F32At(work, 0x764);
    *F32At(work, 0x78C) = p8[1] - *F32At(work, 0x768);
    *F32At(work, 0x790) = p8[2] - *F32At(work, 0x76C);

    return 0;                                             // 0x003D86A8
}
#endif

/** Tail routine inside the 0x003D7630 ledger span (0x003D86C0..0x003D8700).
 *  It arms the 0x800 shake bit and seeds the three vectors:
 *  +0x5E8 = s0, +0x6BC = r1, +0x6C4 = r2, +0x6B8 = 0,
 *  +0x62C = +0x5A4, +0x6C0 = 0 (0x003D86C0..0x003D86FC). */
void Result_BeginShake(ResultWork* work, s32 a, s32 b, f32 value) {
    *F32At(work, 0x5E8) = value;
    *I32At(work, 0x6BC) = a;
    *I32At(work, 0x6C4) = b;
    *F32At(work, 0x6B8) = 0.0f;
    const s32 seed = *I32At(work, 0x5A4);
    *I32At(work, 0x62C) = seed;
    *I32At(work, 0x6C0) = 0;
    *U32At(work, 0x634) |= 0x800u;
}

// ---------------------------------------------------------------------------
// 0x001E83FC: talk-target / model selection overlay
// ---------------------------------------------------------------------------

namespace {

/** 0x002BA520 wrapper.  Most quads repeat one model handle four times, but
 *  the case-1 primary quad (0x001E87BC..0x001E87DC) and the marker quads pass
 *  0xFFFFFFFF in all four handle registers. */
void TalkDrawQuad(u32 object, u32 a, u32 b, u32 c, const f32* m,
                  f32 s12, f32 s13, f32 s14, f32 s15,
                  f32 t0, f32 t1, f32 t2, f32 t3) {
    Title_DrawQuad(object, a, b, c,
                         m[0], m[1], m[2], m[3], m[4], m[5],
                         m[6], m[7], m[8], m[9], m[10], m[11],
                         s12, s13, s14, s15, t0, t1, t2, t3);
}

/** `ldr r0,[pc]=0x0044ea00; ldr r0,[r0]; bl 0x002c1d3c` pattern. */
void TalkSetModel(u32 model) {
    Ui_DrawModel(g_AsdGpuState, reinterpret_cast<void*>(model));
}

/** Plain "handle 0x080 + matrix 0x090" draw used by cases 1/2/3/4/5/6/18. */
void TalkDrawMain(const TalkTargetEntry* e) {
    TalkDrawQuad(e->handle_080, e->handle_080, e->handle_080,
                 e->handle_080, e->matrix_090,
                 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
}

/** 0x001E8A30: refresh the secondary model and the main quad. */
void TalkDrawSecondary(TalkTargetEntry* e, TalkRenderer* rend) {
    (void)rend;
    TalkSetModel(e->handle_188);
    TalkDrawMain(e);
}

/** 0x001E89E4: marker quad for the 0x180/0x18C pair. */
void TalkDrawMarker(TalkTargetEntry* e) {
    TalkDrawQuad(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu,
                 e->matrix_0c0, 0.0f, 0.0f, 0.0f, 1.0f,
                 static_cast<f32>(e->handle_180), 0.0f,
                 static_cast<f32>(e->handle_180), 1.0f);
}

/** Size of one 0x001E83FC target record and the table base offset. */
constexpr s32 kTalkEntryStride = 0x194;

/** Detail-card ring: builds the procedural palette matrix and transforms the
 *  four 12-byte points selected by `r6 + 3` (0x001E9250..0x001E9368).
 *  Register aliases at 0x001E9258..0x001E9260:
 *    sb = 0x004B5D30 (case 1/3 source)
 *    fp = 0x004B6360 (case 4 source)
 *    r8 = 0x004B6990 (case 0/2 source)
 *    sl = 0x004B6FC0 (destination block, sb + 0x1290)
 *  `r6` is zero, so `r5 = r6 + 3` selects case 3: read sb, write sl.  The
 *  loop branch at 0x001E9368 returns to 0x001E9264, so the selection is
 *  loop-invariant. */
void TalkDrawDetailRing(TalkWork* work, TalkRenderer* rend, s32 ex, s32 ey) {
    TalkSetModel(rend->handle_18);
    const f32 off_x = work->field_24;                     // s20
    const f32 off_y = work->field_28 + 130.0f;            // s21
    const f32 off_z = work->field_2c;                     // s19
    f32 angle = UiCamera_GetAngle() + work->field_b0;
    angle *= 0.7111111f;                                  // 0x3F360B61

    // 0x001E90C0..0x001E9118: |angle| wrapped down to [0, 65536) by the
    // 0x47800000 (65536.0f) constant.  The second wrap loop at 0x001E9100
    // operates on the zero in s0 and is dead in this build.
    const bool negative = angle < 0.0f;                   // movlo r5,#1
    f32 wrapped = std::fabs(angle);
    while (wrapped >= 65536.0f) {
        wrapped -= 65536.0f;                              // 0x001E90F0
    }

    // 0x001E911C..0x001E9170: index = trunc(|angle|), frac = |angle| - index;
    // palette rows 0 and (index & 0xFF) are the two endpoints.
    const u32 index = static_cast<u32>(wrapped);
    const f32 frac = wrapped - static_cast<f32>(index);
    const UiColorEntry& p0 = g_UiColorTable[0];
    const UiColorEntry& p = g_UiColorTable[index & 0xFF];

    // 0x001E9174..0x001E91CC: four-endpoint lerp.
    //   A (s6)  = p0.r + 0 * p0.b = p0.r   (s4 = 0, 0x001E9190)
    //   B (s2)  = p0.g + 0 * p0.a = p0.g   (s5 = 0, 0x001E91A0)
    //   C (s0)  = p.r  + frac * p.b
    //   D (s1)  = p.g  + frac * p.a
    //   E (s9)  = p0.r   (the +0.0 lerp leaves it unchanged)
    //   F (s7)  = p0.g
    const f32 a = p0.r;
    const f32 b = p0.g;
    const f32 c = p.r + frac * p.b;
    const f32 d = p.g + frac * p.a;
    const f32 e = p0.r;
    const f32 f = p0.g;

    // 0x001E91D0/0x001E91D8/0x001E91E0: vnegne.  The first and third are
    // conditioned on r4/ip, both zero here; the second mirrors the sign of
    // the input angle.
    const f32 cn = negative ? -c : c;

    // 0x001E91E4..0x001E9248: cross basis, stored as 12 words at [sp+8].
    f32 m[12] = {};
    m[0] = f * d;                                         // s11
    m[1] = b * e - a * f * cn;                            // s12
    m[2] = a * e + b * f * cn;                            // s10
    m[3] = 0.0f;
    m[4] = e * d;                                         // s7
    m[5] = b * f + a * e * cn;                            // s8
    m[6] = a * f - b * e * cn;                            // s5
    m[7] = 0.0f;
    m[8] = -cn;                                           // s13
    m[9] = a * d;                                         // s6
    m[10] = b * d;                                        // s1
    m[11] = 0.0f;

    // 0x001E9264..0x001E9314: `ldrlo pc,[pc,r5,lsl #2]` with r5 = 3.
    // Entries: 0/2 -> r8 (0x004B6990), 1/3 -> sb (0x004B5D30),
    //          4 -> fp (0x004B6360).
    constexpr u32 kBlockFloats = 0x630 / 4;               // 0x630-byte blocks
    f32* const base = QuadTableBase();
    const s32 selector = 3;                                // r5 = r6 + 3, r6 = 0
    const f32* src = base;                                 // case 3 -> sb
    switch (selector) {
    case 0:
    case 2: src = base + 2 * kBlockFloats; break;         // 0x004B6990 (sb + 0xC60)
    case 1:
    case 3: src = base; break;                             // 0x004B5D30
    case 4: src = base + kBlockFloats; break;              // 0x004B6360
    default: break;
    }
    f32* const dst = DetailRingOutputBase();               // 0x004B6FC0

    for (s32 i = 0; i < 4; ++i) {
        const f32* const in = src + i * 3;
        f32 point[3];
        point[0] = in[0];
        point[1] = in[1];
        point[2] = in[2] + 0.0f;                          // s18 == 0, 0x001E9324
        f32 out[3];
        Matrix_TransformPoint(out, m, point);              // 0x001E9338
        // 0x001E933C..0x001E9364: always write block sl (0x004B6FC0).
        dst[i * 3 + 0] = out[0] + off_x;
        dst[i * 3 + 1] = out[1] + off_y;
        dst[i * 3 + 2] = out[2] + off_z;
    }

    // 0x001E936C: final quad over the transformed block sl.
    TalkDrawQuad(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu,
                 dst,
                 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
    (void)ex;
    (void)ey;
}

} // namespace

// DECOMP_FUNC(0x001e83fc, 4380)
extern "C" u32 __h18_lift_001e83fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001e83fc");
extern "C" u32 __h18_lift_001e83fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[1312];
    _cfg_zero_sp(sp_buf, 1312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 1312));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
#endif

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
    r0 = 0x49f91cu;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0x4a0u);
    r1 = _cfg_rd32((r0 + 0x380u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = 0x447a78u;
    r6 = _cfg_rd32(r1);
    if (Z) { goto L_001e9404; }
    r1 = _cfg_rd8((r0 + 0x22u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e9404; }
    r0 = _cfg_rd8((r0 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e9404; }
    r7 = 0x4474f4u;
    r0 = _cfg_rd32(r7);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_001e9404; }
    r0 = 0x44ea00u;
    r8 = 0x0u;
    r1 = r8;
    r4 = _cfg_rd32(r0);
    r0 = 0x5u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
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
    if (Z) { goto L_001e84a8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_001e84a8:;
    r10 = 0x43520000u;
    r11 = 0x49fb1cu;
    s[20] = 0x3e800000u;
    r5 = 0x0u;
    r9 = (sp) + (0x288u);
    r7 = (sp) + (0x88u);
L_001e84c0:;
    r0 = 0x65u;
    r0 = (r5) * (r0);
    r4 = (r6) + ((r0 << 2u));
    { u32 _a = (r4 + 0x1d0u); u32 _wb = (r4 + 0x1d0u); r0 = _cfg_rd8(_a); r4 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r4 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r1 = _cfg_rd8((r4 + 0x42u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001e8630; }
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (Z) { goto L_001e8544; }
    if (N == V) { goto L_001e8510; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e8630; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0xau, N, Z, C, V); }
    if (!Z) { goto L_001e8588; }
    goto L_001e8544;
L_001e8510:;
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (Z) { goto L_001e8554; }
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (Z) { goto L_001e8564; }
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (Z) { goto L_001e8574; }
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r11 + 0x2au)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd8((r11 + 0x29u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001e8588; }
    goto L_001e8630;
L_001e8544:;
    r0 = _cfg_rd8((r11 + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e8588; }
    goto L_001e8630;
L_001e8554:;
    r0 = _cfg_rd8((r11 + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e8588; }
    goto L_001e8630;
L_001e8564:;
    r0 = _cfg_rd8((r11 + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e8588; }
    goto L_001e8630;
L_001e8574:;
    r0 = _cfg_rd8((r11 + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r11 + 0x29u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001e8630; }
L_001e8588:;
    r0 = (r4) + (0x90u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = (r4) + (0xacu);
    s[3] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    r0 = (r4) + (0xb4u);
    s[2] = _cfg_rd32((r4 + 0xa8u));
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[5]));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = 0x4474f4u;
    r0 = _cfg_rd32(r0);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[5]));
    r0 = (r0) + (0x4cu);
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[20]));
    s[4] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    s[5] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_001e873c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_001e873c; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (Z) { goto L_001e873c; }
    r0 = 0x43250000u;
    r1 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001e8630; }
L_001e8620:;
    r0 = (r9) + ((r8 << 2u));
    _cfg_wr32((r7 + (r8 << 2u)), r5);
    _cfg_wr32(r0, s[0]);
    r8 = (r8) + (0x1u);
L_001e8630:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x80u, N, Z, C, V);
    if (N != V) { goto L_001e84c0; }
    r10 = (r8) - (0x1u);
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (!Z && (N == V)) { lr = r9; }
    if (Z || (N != V)) { goto L_001e86b4; }
L_001e8650:;
    r2 = (r8) - (r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e86a8; }
    r1 = (lr) + ((r0 << 2u));
    r12 = r1;
    r3 = (r7) + ((r0 << 2u));
L_001e8668:;
    s[1] = _cfg_rd32(r12);
    s[0] = _cfg_rd32(r1);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_001e8698; }
    r9 = _cfg_rd32((r7 + (r0 << 2u)));
    r5 = _cfg_rd32(r3);
    _cfg_wr32(r3, r9);
    r9 = _cfg_rd32(r12);
    _cfg_wr32(r1, r9);
    _cfg_wr32((r7 + (r0 << 2u)), r5);
    _cfg_wr32(r12, s[0]);
L_001e8698:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x4u);
    r3 = (r3) + (0x4u);
    if (!Z) { goto L_001e8668; }
L_001e86a8:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r10, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001e8650; }
L_001e86b4:;
    r9 = 0x3c23d70au;
    s[16] = 0x3f800000u;
    s[17] = 0x0u;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_001e8e7c; }
L_001e86cc:;
    r1 = _cfg_rd32((r7 + (r5 << 2u)));
    r0 = 0x65u;
    r0 = (r1) * (r0);
    r0 = (r6) + ((r0 << 2u));
    r4 = (r0) + (0x1d0u);
    r0 = _cfg_rd16s((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001e8e70; case 1u: goto L_001e874c; case 2u: goto L_001e882c; case 3u: goto L_001e8918; case 4u: goto L_001e8978; case 5u: goto L_001e89d0; case 6u: goto L_001e8a88; case 7u: goto L_001e89d0; case 8u: goto L_001e8a88; case 9u: goto L_001e89d0; case 10u: goto L_001e8a88; case 11u: goto L_001e89d0; case 12u: goto L_001e8a88; case 13u: goto L_001e8978; case 14u: goto L_001e8af4; case 15u: goto L_001e8b04; case 16u: goto L_001e8b14; case 17u: goto L_001e8c18; case 18u: goto L_001e8d50; default: break; } }
    goto L_001e8e70;
L_001e873c:;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (N != V) { goto L_001e8630; }
    goto L_001e8620;
L_001e874c:;
    r0 = 0x447a78u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0x60u));
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x28u));
    r0 = (r0) + ((r0 >> 31u));
    r0 = _cfg_asr32(r0, 1u);
    r1 = _cfg_asr32(r0, 31u);
    r1 = (r0) + ((r1 >> 30u));
    r1 = (r1) & ~(0x3u);
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { s[19] = s[17]; }
    if (Z) { s[18] = s[17]; }
    if (Z) { goto L_001e87b8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { s[19] = s[17]; }
    if (Z) { s[18] = s[20]; }
    if (Z) { goto L_001e87b8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { s[19] = s[17]; }
    if (Z) { s[18] = 0x3f000000u; }
    if (Z) { goto L_001e87b8; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { s[19] = s[17]; }
    if (Z) { s[18] = 0x3f400000u; }
L_001e87b8:;
    r10 = (r4) + (0x90u);
    r3 = (~(0x0u));
    s[15] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[20]));
    s[13] = s[18];
    s[0] = _cfg_u32(_cfg_f32(s[19]) + _cfg_f32(s[16]));
    s[14] = s[19];
    s[12] = s[19];
    r2 = r3;
    r1 = r3;
    r0 = r3;
    _cfg_wr32((sp + 0xcu), s[15]);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0x4u), s[18]);
    _cfg_wr32(sp, s[0]);
    { u32 _b = r10;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    goto L_001e8910;
L_001e882c:;
    r0 = 0x447a78u;
    r10 = 0x44ea00u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0x68u));
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x84u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e8888; }
    s[15] = s[16];
    s[12] = s[17];
    r12 = (r4) + (0xf0u);
    r3 = r0;
    r2 = r3;
    _cfg_wr32((sp + 0xcu), s[15]);
    _cfg_wr32((sp + 0x8u), s[15]);
    _cfg_wr32((sp + 0x4u), s[12]);
    _cfg_wr32(sp, s[15]);
    s[14] = s[12];
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    s[13] = s[12];
    r1 = r2;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
L_001e8888:;
    r0 = _cfg_rd32((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e88cc; }
    s[15] = s[16];
    s[12] = s[17];
    r12 = (r4) + (0x120u);
    r3 = r0;
    r2 = r3;
    _cfg_wr32((sp + 0xcu), s[15]);
    _cfg_wr32((sp + 0x8u), s[15]);
    _cfg_wr32((sp + 0x4u), s[12]);
    _cfg_wr32(sp, s[15]);
    s[14] = s[12];
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    s[13] = s[12];
    r1 = r2;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
L_001e88cc:;
    r1 = _cfg_rd32((r4 + 0x184u));
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[15] = s[16];
    s[12] = s[17];
    r12 = (r4) + (0x90u);
    _cfg_wr32((sp + 0xcu), s[15]);
    _cfg_wr32((sp + 0x8u), s[15]);
    _cfg_wr32((sp + 0x4u), s[12]);
    _cfg_wr32(sp, s[15]);
    r0 = _cfg_rd32((r4 + 0x80u));
    s[14] = s[12];
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    s[13] = s[12];
    r3 = r0;
    r2 = r0;
    r1 = r0;
L_001e8910:;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
    goto L_001e8e70;
L_001e8918:;
    r0 = 0x447a78u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0x4cu));
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[15] = s[16];
    s[12] = s[17];
    r10 = (r4) + (0x90u);
    _cfg_wr32((sp + 0xcu), s[15]);
    _cfg_wr32((sp + 0x8u), s[15]);
    _cfg_wr32((sp + 0x4u), s[12]);
    _cfg_wr32(sp, s[15]);
    r0 = _cfg_rd32((r4 + 0x80u));
    s[14] = s[12];
    { u32 _b = r10;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    s[13] = s[12];
    r3 = r0;
    r2 = r0;
    r1 = r0;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001e8e70;
L_001e8978:;
    r0 = 0x44ea00u;
    r1 = _cfg_rd32((r4 + 0x184u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[15] = s[16];
    s[12] = s[17];
    r10 = (r4) + (0x90u);
    _cfg_wr32((sp + 0xcu), s[15]);
    _cfg_wr32((sp + 0x8u), s[15]);
    _cfg_wr32((sp + 0x4u), s[12]);
    _cfg_wr32(sp, s[15]);
    r0 = _cfg_rd32((r4 + 0x80u));
    s[14] = s[12];
    { u32 _b = r10;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    s[13] = s[12];
    r3 = r0;
    r2 = r0;
    r1 = r0;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001e8e70;
L_001e89d0:;
    r1 = _cfg_rd32((r4 + 0x18cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x180u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r9, N, Z, C, V); }
    if (Z || (N != V)) { goto L_001e8a30; }
L_001e89e4:;
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[15] = s[16];
    s[12] = s[17];
    r10 = (r4) + (0xc0u);
    r3 = (~(0x0u));
    r2 = r3;
    _cfg_wr32((sp + 0xcu), s[15]);
    r0 = _cfg_rd32((r4 + 0x180u));
    s[14] = s[12];
    s[13] = s[12];
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0x4u), s[12]);
    _cfg_wr32(sp, r0);
    r1 = r3;
    { u32 _b = r10;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    r0 = r3;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
L_001e8a30:;
    r0 = 0x44ea00u;
    r1 = _cfg_rd32((r4 + 0x188u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[15] = s[16];
    s[12] = s[17];
    r10 = (r4) + (0x90u);
    _cfg_wr32((sp + 0xcu), s[15]);
    _cfg_wr32((sp + 0x8u), s[15]);
    _cfg_wr32((sp + 0x4u), s[12]);
    _cfg_wr32(sp, s[15]);
    r0 = _cfg_rd32((r4 + 0x80u));
    s[14] = s[12];
    { u32 _b = r10;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    s[13] = s[12];
    r3 = r0;
    r2 = r0;
    r1 = r0;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001e8e70;
L_001e8a88:;
    r0 = _cfg_rd8((r11 + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e8e70; }
    r1 = _cfg_rd32((r4 + 0x18cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e8a30; }
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[15] = s[16];
    s[12] = s[17];
    r10 = (r4) + (0xc0u);
    r3 = (~(0x0u));
    r2 = r3;
    _cfg_wr32((sp + 0xcu), s[15]);
    _cfg_wr32((sp + 0x8u), s[15]);
    _cfg_wr32((sp + 0x4u), s[12]);
    _cfg_wr32(sp, s[15]);
    s[14] = s[12];
    { u32 _b = r10;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    s[13] = s[12];
    r1 = r3;
    r0 = r3;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001e8a30;
L_001e8af4:;
    r0 = _cfg_rd8((r11 + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e8e70; }
    goto L_001e8978;
L_001e8b04:;
    r0 = _cfg_rd8((r11 + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e8e70; }
    goto L_001e8a30;
L_001e8b14:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x25u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x26u, N, Z, C, V); }
    if (Z) { goto L_001e8978; }
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r10 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r10 = (r10) + (0x1000u);
    r10 = (r10) + (0x2acu);
    r1 = _cfg_rd32(r10);
    r2 = (r10) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r10 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001e8b74; }
    r1 = _cfg_rd32((r10 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r10 + 0x18u), r0);
L_001e8b74:;
    r0 = 0x447a78u;
    r10 = 0x44ea00u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0x88u));
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[15] = s[16];
    s[12] = s[17];
    r12 = (r4) + (0x150u);
    _cfg_wr32((sp + 0xcu), s[15]);
    _cfg_wr32((sp + 0x8u), s[15]);
    _cfg_wr32((sp + 0x4u), s[12]);
    _cfg_wr32(sp, s[15]);
    r0 = _cfg_rd32((r4 + 0x80u));
    s[14] = s[12];
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    s[13] = s[12];
    r3 = r0;
    r2 = r0;
    r1 = r0;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
    r10 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r10 = (r10) + (0x1000u);
    r10 = (r10) + (0x2acu);
    r1 = _cfg_rd32(r10);
    r2 = (r10) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r10 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001e8978; }
    r1 = _cfg_rd32((r10 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r10 + 0x18u), r0);
    goto L_001e8978;
L_001e8c18:;
    r0 = _cfg_rd8((r11 + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r11 + 0x29u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001e8e70; }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x25u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x26u, N, Z, C, V); }
    if (Z) { goto L_001e8d2c; }
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r10 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r10 = (r10) + (0x1000u);
    r10 = (r10) + (0x2acu);
    r1 = _cfg_rd32(r10);
    r2 = (r10) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r10 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001e8c8c; }
    r1 = _cfg_rd32((r10 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r10 + 0x18u), r0);
L_001e8c8c:;
    r0 = 0x447a78u;
    r10 = 0x44ea00u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0x88u));
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[15] = s[16];
    s[12] = s[17];
    r12 = (r4) + (0x150u);
    _cfg_wr32((sp + 0xcu), s[15]);
    _cfg_wr32((sp + 0x8u), s[15]);
    _cfg_wr32((sp + 0x4u), s[12]);
    _cfg_wr32(sp, s[15]);
    r0 = _cfg_rd32((r4 + 0x80u));
    s[14] = s[12];
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    s[13] = s[12];
    r3 = r0;
    r2 = r0;
    r1 = r0;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
    r10 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r10 = (r10) + (0x1000u);
    r10 = (r10) + (0x2acu);
    r1 = _cfg_rd32(r10);
    r2 = (r10) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r10 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001e8d2c; }
    r1 = _cfg_rd32((r10 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r10 + 0x18u), r0);
L_001e8d2c:;
    r0 = _cfg_rd8((r11 + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e8e70; }
    r1 = _cfg_rd32((r4 + 0x18cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x180u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r9, N, Z, C, V); }
    if (Z || (N != V)) { goto L_001e8a30; }
    goto L_001e89e4;
L_001e8d50:;
    r0 = _cfg_rd8((r11 + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r11 + 0x29u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001e8e70; }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x25u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x26u, N, Z, C, V); }
    if (Z) { goto L_001e8e64; }
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r10 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r10 = (r10) + (0x1000u);
    r10 = (r10) + (0x2acu);
    r1 = _cfg_rd32(r10);
    r2 = (r10) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r10 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001e8dc4; }
    r1 = _cfg_rd32((r10 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r10 + 0x18u), r0);
L_001e8dc4:;
    r0 = 0x447a78u;
    r10 = 0x44ea00u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0x88u));
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[15] = s[16];
    s[12] = s[17];
    r12 = (r4) + (0x150u);
    _cfg_wr32((sp + 0xcu), s[15]);
    _cfg_wr32((sp + 0x8u), s[15]);
    _cfg_wr32((sp + 0x4u), s[12]);
    _cfg_wr32(sp, s[15]);
    r0 = _cfg_rd32((r4 + 0x80u));
    s[14] = s[12];
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    s[13] = s[12];
    r3 = r0;
    r2 = r0;
    r1 = r0;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
    r10 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r10 = (r10) + (0x1000u);
    r10 = (r10) + (0x2acu);
    r1 = _cfg_rd32(r10);
    r2 = (r10) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r10 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001e8e64; }
    r1 = _cfg_rd32((r10 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r10 + 0x18u), r0);
L_001e8e64:;
    r0 = _cfg_rd8((r11 + 0x2au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e8a30; }
L_001e8e70:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r8, N, Z, C, V);
    if (N != V) { goto L_001e86cc; }
L_001e8e7c:;
    r7 = 0x44ea00u;
    r0 = _cfg_rd32(r7);
    r5 = (r0) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r0 = _cfg_rd32(r5);
    r1 = (r0) - (0x1u);
    r2 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r5, r1);
    r1 = (r5) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r2, N, Z, C, V); }
    if (Z) { goto L_001e8ecc; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_001e8ecc:;
    r5 = _cfg_rd32(r7);
    r1 = 0x0u;
    r0 = 0x5u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r1 = _cfg_rd32(r5);
    r2 = (r1) + (0x1u);
    r3 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    r3 = (r5) + ((r2 << 2u));
    _cfg_wr32(r5, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001e8f20; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_001e8f20:;
    r0 = _cfg_rd8((r11 + 0x29u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r11 + 0x2au)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001e93bc; }
    r0 = _cfg_rd8((r6 + 0x16u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e9048; }
    r5 = 0x49f91cu;
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e9048; }
    r0 = 0x2u;
    _cfg_wr32((r6 + 0x4cu), r0);
    r0 = 0x447e58u;
    r2 = _cfg_rd32((r6 + 0x1ccu));
    s[1] = 0x43fa0000u;
    r3 = (r6) + (0x98u);
    r1 = _cfg_rd32(r0);
    r0 = ((r2 << 3u)) - (r2);
    r4 = (r6) + (0x3cu);
    r0 = (r1) + ((r0 << 3u));
    r1 = (r0) + (0x1cu);
    r0 = _cfg_rd32((r0 + 0x24u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    s[0] = 0xc3b40000u;
    s[3] = 0xc2280000u;
    s[2] = r2;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = (r6) + (0xa0u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((r6 + 0xacu), r0);
    s[2] = 0xc40e8000u;
    r0 = r4;
    _cfg_wr32((r4 + 0x6cu), s[1]);
    _cfg_wr32((r4 + 0x8cu), s[0]);
    _cfg_wr32((r4 + 0x180u), s[16]);
    s[1] = 0x43a80000u;
    s[0] = 0x44a80000u;
    r0 = __h18_call_0025a434(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x180u));
    (void)_cfg_sub_f(r9, r0, N, Z, C, V);
    if (N == V) { goto L_001e9048; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    r0 = 0x447a78u;
    r0 = _cfg_rd32((r0 + 0x4u));
    if (N == V) { goto L_001e8ffc; }
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001e9008;
L_001e8ffc:;
    r1 = _cfg_rd32((r0 + 0x74u));
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
L_001e9008:;
    s[15] = s[16];
    s[12] = s[17];
    r5 = (r4) + (0xc0u);
    r3 = (~(0x0u));
    r2 = r3;
    _cfg_wr32((sp + 0xcu), s[15]);
    r0 = _cfg_rd32((r4 + 0x180u));
    s[14] = s[12];
    s[13] = s[12];
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0x4u), s[12]);
    _cfg_wr32(sp, r0);
    r1 = r3;
    { u32 _b = r5;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    r0 = r3;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
L_001e9048:;
    r0 = _cfg_rd8((r6 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e93a4; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e93a4; }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x22u, N, Z, C, V);
    if (N == V) { goto L_001e93a4; }
    r0 = 0x447a78u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32((r0 + 0x18u));
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[19] = _cfg_rd32((r6 + 0x2cu));
    r6 = (r6) + (0x24u);
    s[18] = s[17];
    { u32 _b = r6;
    s[20] = _cfg_rd32(_b + 0u);
    s[21] = _cfg_rd32(_b + 4u);
    }
    s[22] = 0x43020000u;
    r0 = __h18_call_002f3590(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x74u));
    s[21] = _cfg_u32(_cfg_f32(s[21]) + _cfg_f32(s[22]));
    r0 = 0x47800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[1] = 0x3f360b61u;
    r6 = 0x0u;
    r12 = 0x0u;
    r4 = r6;
    r8 = r12;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_vcmp_f(s[0], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[22] = s[17];
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    if (!C) { r5 = 0x1u; }
    if (C) { r5 = 0x0u; }
    s[2] = 0x47800000u;
    s[0] = s[22];
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_001e9100; }
L_001e90f0:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_001e90f0; }
L_001e9100:;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_001e911c; }
L_001e910c:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_001e910c; }
L_001e911c:;
    s[2] = static_cast<u32>(_cfg_f32(s[17]));
    r3 = 0x407fc0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r0 = s[2];
    s[2] = static_cast<u32>(_cfg_f32(s[1]));
    r2 = ((r0) & 0xFFFFu);
    r0 = s[2];
    s[2] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = ((r0) & 0xFFFFu);
    s[3] = r1;
    r1 = (r1) & (0xffu);
    r1 = (r3) + ((r1 << 4u));
    r0 = s[2];
    s[2] = r2;
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    r2 = (r2) & (0xffu);
    r0 = ((r0) & 0xFFFFu);
    s[4] = r0;
    r0 = (r0) & (0xffu);
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    r2 = (r3) + ((r2 << 4u));
    r0 = (r3) + ((r0 << 4u));
    s[6] = _cfg_rd32(r2);
    s[5] = _cfg_u32(static_cast<float>(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[9] = _cfg_rd32(r0);
    s[8] = _cfg_rd32((r2 + 0x8u));
    s[7] = _cfg_rd32((r0 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[2]));
    r0 = (r0) + (0x8u);
    s[2] = _cfg_rd32((r2 + 0x4u));
    s[10] = _cfg_rd32((r2 + 0xcu));
    s[5] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[0] = _cfg_rd32(r1);
    r1 = (r1) + (0x8u);
    { u32 _b = r0;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x18u);
    { u32 _b = r1;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[4]) * _cfg_f32(s[8])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[4]) * _cfg_f32(s[10])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[11])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[5]) * _cfg_f32(s[13])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[5]) * _cfg_f32(s[14])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[12])));
    if (!Z) { s[6] = _cfg_u32((-_cfg_f32(s[6]))); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { s[9] = _cfg_u32((-_cfg_f32(s[9]))); }
    s[5] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[7]));
    s[8] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[7]));
    s[11] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[1]));
    s[13] = _cfg_u32((-_cfg_f32(s[0])));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[9]));
    s[4] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[9]));
    s[7] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[1]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[12] = s[3];
    s[10] = s[4];
    _cfg_wr32((sp + 0x2cu), s[6]);
    _cfg_wr32((sp + 0x30u), s[1]);
    s[12] = _cfg_u32((-_cfg_f32(s[12])) + (_cfg_f32(s[5]) * _cfg_f32(s[0])));
    s[5] = _cfg_u32((-_cfg_f32(s[5])) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[8]) * _cfg_f32(s[0])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[4]) * _cfg_f32(s[0])));
    _cfg_wr32((sp + 0x20u), s[5]);
    _cfg_wr32((sp + 0x10u), s[10]);
    _cfg_wr32((sp + 0x28u), s[13]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[7]);
    _cfg_wr32(_b + 4u, s[8]);
    }
    r0 = (sp) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[11]);
    _cfg_wr32(_b + 4u, s[12]);
    }
    _cfg_wr32((sp + 0x14u), r8);
    _cfg_wr32((sp + 0x24u), r8);
    _cfg_wr32((sp + 0x34u), r8);
    r8 = 0x4b6990u;
    r4 = 0x0u;
    r5 = (r6) + (0x3u);
    r9 = (r8) - (0xc60u);
    r11 = (r9) + (0x630u);
    r10 = (r11) + (0xc60u);
L_001e9264:;
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (!C) { switch (r5) { case 0u: goto L_001e92b8; case 1u: goto L_001e92dc; case 2u: goto L_001e92b8; case 3u: goto L_001e92dc; case 4u: goto L_001e92f8; default: break; } }
    goto L_001e9318;
L_001e92b8:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r8) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0x44u), r1);
    _cfg_wr32((sp + 0x40u), r2);
    _cfg_wr32((sp + 0x48u), r0);
    goto L_001e9318;
L_001e92dc:;
    r0 = (r4) + ((r4 << 1u));
    r1 = (r9) + ((r0 << 2u));
    r2 = _cfg_rd32(r1);
    { u32 _a = (r1 + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((sp + 0x40u), r2);
    { u32 _a = (sp + 0x44u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_001e9318;
L_001e92f8:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r11) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0x44u), r1);
    _cfg_wr32((sp + 0x40u), r2);
    _cfg_wr32((sp + 0x48u), r0);
L_001e9318:;
    s[0] = _cfg_rd32((sp + 0x48u));
    r0 = (r4) + ((r4 << 1u));
    r2 = (sp) + (0x40u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    r0 = (r10) + ((r0 << 2u));
    r6 = r0;
    r1 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x48u), s[0]);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[0] = _cfg_rd32(r6);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[20]));
    _cfg_wr32(r6, s[0]);
    s[0] = _cfg_rd32((r6 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[21]));
    _cfg_wr32((r6 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r6 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[19]));
    _cfg_wr32((r6 + 0x8u), s[0]);
    if (N != V) { goto L_001e9264; }
    s[15] = s[16];
    s[12] = s[22];
    r3 = (~(0x0u));
    r2 = r3;
    r1 = r3;
    _cfg_wr32((sp + 0xcu), s[15]);
    _cfg_wr32((sp + 0x8u), s[15]);
    _cfg_wr32((sp + 0x4u), s[12]);
    _cfg_wr32(sp, s[15]);
    s[14] = s[12];
    { u32 _b = r10;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    s[9] = _cfg_rd32(_b + 36u);
    s[10] = _cfg_rd32(_b + 40u);
    s[11] = _cfg_rd32(_b + 44u);
    }
    s[13] = s[12];
    r0 = r3;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
L_001e93a4:;
    r1 = 0x5u;
    r0 = 0x2u;
    r0 = __h18_call_0025a378(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_0020f564(r0, r1, r2, r3); }
L_001e93bc:;
    r0 = _cfg_rd32(r7);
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
    if (Z) { goto L_001e9404; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_001e9404:;
    sp = (sp) + (0x4a0u);
    r0 = 0x0u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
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
void ui_func_001e83fc() {
    UiWindowState* const win = &UiWindowSlot();
    TalkWork* const work = TalkWorkSlot();
    TalkCamera* const cam = TalkCameraSlot();
    if (win->enabled_380 == 0) {                          // 0x001E840C
        return;
    }
    if (win->field_22 != 0 || win->field_24 != 0) {        // 0x001E8420
        return;
    }
    if (cam->mode_00 == 3) {                              // 0x001E8440
        return;
    }

    // 0x001E844C..0x001E84A4: push viewport mode 5/0 onto ring slot 0x24C.
    GpuModeSlotPush(0x24C,
                   reinterpret_cast<u32>(UiGpu_SetViewportParams(5, 0)));

    s32 order[0x80] = {};                                  // [sp+0x88]
    f32 sort_key[0x80] = {};                               // [sp+0x288]
    s32 visible = 0;                                       // r8

    // ---- collection loop (0x001E84B4..0x001E8638) -------------------------
    for (s32 i = 0; i < 0x80; ++i) {
        TalkTargetEntry* const e =
            reinterpret_cast<TalkTargetEntry*>(
                reinterpret_cast<u8*>(work) + 0x1D0 + i * kTalkEntryStride);
        if (e->active_000 == 0 || e->kind_00c == 0 ||
            e->flag_042 == 0) {                            // 0x001E84CC..0x001E84E4
            continue;
        }

        bool include = true;
        switch (e->kind_00c) {
        case 0:
            include = false;
            break;
        case 6:
        case 8:
        case 10:
        case 12:
        case 14:
        case 15:
            include = g_TalkOverlayFlags.field_2a != 0;    // 0x001E852C
            break;
        case 17:
        case 18:
            include = (g_TalkOverlayFlags.field_2a != 0 ||
                       g_TalkOverlayFlags.field_29 != 0);  // 0x001E8574
            break;
        default:
            break;
        }
        if (!include) {
            continue;
        }

        // 0x001E8588..0x001E85DC: average of the four matrix columns.
        const f32* const m = e->matrix_090;
        const f32 px = (m[0] + m[3] + m[6] + m[9]) * 0.25f;
        const f32 py = (m[1] + m[4] + m[7] + m[10]) * 0.25f;
        const f32 pz = (m[2] + m[5] + m[8] + m[11]) * 0.25f;
        const f32 dist = Distance3(cam->pos_4c[0], cam->pos_4c[1],
                                   cam->pos_4c[2], px, py, pz);

        // 0x001E85E8..0x001E8638: special types require distance >= 210,
        // all others distance >= 200 (signed bit-pattern compares).
        bool keep;
        switch (e->type_014) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            keep = !(dist < 210.0f);                       // 0x001E873C
            break;
        default:
            keep = !(200.0f > dist);                       // 0x001E8610
            break;
        }
        if (!keep) {
            continue;
        }
        order[visible] = i;
        sort_key[visible] = dist;
        ++visible;
    }

    // ---- descending selection sort on the distance keys -------------------
    // 0x001E863C..0x001E86B0: ip stays at key[i] while r1 walks key[j]; the
    // swap executes when key[i] < key[j] (`vcmpe` + `bhs`).
    for (s32 i = 0; i < visible - 1; ++i) {
        for (s32 j = i; j < visible; ++j) {
            if (sort_key[i] < sort_key[j]) {
                const s32 tmp_i = order[i];
                order[i] = order[j];
                order[j] = tmp_i;
                const f32 tmp_f = sort_key[i];
                sort_key[i] = sort_key[j];
                sort_key[j] = tmp_f;
            }
        }
    }

    TalkRenderer* const rend = work->renderer_04;

    // ---- render loop (0x001E86C0..0x001E8E78) -----------------------------
    for (s32 vi = 0; vi < visible; ++vi) {
        TalkTargetEntry* const e =
            reinterpret_cast<TalkTargetEntry*>(
                reinterpret_cast<u8*>(work) + 0x1D0 +
                order[vi] * kTalkEntryStride);
        switch (e->kind_00c) {
        case 1: {
            // 0x001E874C..0x001E8914
            TalkSetModel(rend->handle_60);
            // 0x001E8764..0x001E8780: signed quarter-phase.
            s32 q = e->frame_028;
            q += static_cast<u32>(q) >> 31;
            q >>= 1;
            s32 qmod = q >> 31;
            qmod = q + (static_cast<u32>(qmod) >> 30);
            qmod &= ~3;
            q -= qmod;
            f32 ox = 0.0f;
            f32 oy = 0.0f;
            if (q == 1) {
                oy = 0.25f;
            } else if (q == 2) {
                oy = 0.5f;
            } else if (q == 3) {
                oy = 0.75f;
            }
            // 0x001E87BC..0x001E87F0: mvn r3,#0 then r2=r1=r0=r3, so all four
            // handle registers are 0xFFFFFFFF; matrix_090 is loaded at sl.
            TalkDrawQuad(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu,
                         0xFFFFFFFFu, e->matrix_090,
                         ox, oy, ox, oy + 0.25f,
                         ox + 1.0f, oy, ox + 1.0f, oy + 0.25f);
            if (e->handle_084 != 0) {
                TalkDrawQuad(e->handle_084, e->handle_084, e->handle_084,
                             e->handle_084, e->matrix_0f0,
                             0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
            }
            if (e->handle_088 != 0) {
                TalkDrawQuad(e->handle_088, e->handle_088, e->handle_088,
                             e->handle_088, e->matrix_120,
                             0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
            }
            TalkSetModel(e->handle_184);                   // 0x001E88CC
            TalkDrawMain(e);
            break;
        }
        case 2: {
            // 0x001E882C..0x001E88CC
            TalkSetModel(rend->handle_68);
            if (e->handle_084 != 0) {
                TalkDrawQuad(e->handle_084, e->handle_084, e->handle_084,
                             e->handle_084, e->matrix_0f0,
                             0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
            }
            if (e->handle_088 != 0) {
                TalkDrawQuad(e->handle_088, e->handle_088, e->handle_088,
                             e->handle_088, e->matrix_120,
                             0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
            }
            TalkSetModel(e->handle_184);
            TalkDrawMain(e);
            break;
        }
        case 3:
            // 0x001E8918..0x001E896C
            TalkSetModel(rend->handle_4c);
            TalkDrawMain(e);
            break;
        case 4:
        case 13:
            // 0x001E8978..0x001E89CC
            TalkSetModel(e->handle_184);
            TalkDrawMain(e);
            break;
        case 5:
        case 7:
        case 9:
        case 11:
            // 0x001E89D0..0x001E8A84
            if (e->flag_18c != 0 &&
                static_cast<s32>(e->handle_180) > static_cast<s32>(0x3C23D70Au)) {
                TalkSetModel(e->flag_18c);
                TalkDrawMarker(e);
            }
            TalkDrawSecondary(e, rend);
            break;
        case 6:
        case 8:
        case 10:
        case 12: {
            // 0x001E8A88..0x001E8AF0
            if (g_TalkOverlayFlags.field_2a == 0) {
                break;
            }
            if (e->flag_18c != 0) {
                TalkSetModel(e->flag_18c);
                TalkDrawQuad(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu,
                             0xFFFFFFFFu, e->matrix_0c0,
                             0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
            }
            TalkDrawSecondary(e, rend);
            break;
        }
        case 14:
            // 0x001E8AF4: gated on flag 0x2A, then the case-4 draw.
            if (g_TalkOverlayFlags.field_2a != 0) {
                TalkSetModel(e->handle_184);
                TalkDrawMain(e);
            }
            break;
        case 15:
            // 0x001E8B04: gated on flag 0x2A, then the secondary draw.
            if (g_TalkOverlayFlags.field_2a != 0) {
                TalkDrawSecondary(e, rend);
            }
            break;
        case 16:
            // 0x001E8B14..0x001E8C14
            if (e->type_014 == 0x25 || e->type_014 == 0x26) {
                TalkSetModel(e->handle_184);
                TalkDrawMain(e);
                break;
            }
            GpuModeSlotSet(0x2AC, reinterpret_cast<u32>(
                UiGpu_SetRenderMode(6, 1, 0)));
            TalkSetModel(rend->handle_88);
            TalkDrawQuad(e->handle_080, e->handle_080, e->handle_080,
                         e->handle_080, e->matrix_150,
                         0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
            GpuModeSlotSet(0x2AC, reinterpret_cast<u32>(
                UiGpu_SetRenderMode(6, 7, 0)));
            TalkSetModel(e->handle_184);
            TalkDrawMain(e);
            break;
        case 17: {
            // 0x001E8C18..0x001E8D4C
            if (g_TalkOverlayFlags.field_2a == 0 &&
                g_TalkOverlayFlags.field_29 == 0) {
                break;
            }
            if (e->type_014 != 0x25 && e->type_014 != 0x26) {
                GpuModeSlotSet(0x2AC, reinterpret_cast<u32>(
                    UiGpu_SetRenderMode(6, 1, 0)));
                TalkSetModel(rend->handle_88);
                TalkDrawQuad(e->handle_080, e->handle_080, e->handle_080,
                             e->handle_080, e->matrix_150,
                             0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
                GpuModeSlotSet(0x2AC, reinterpret_cast<u32>(
                    UiGpu_SetRenderMode(6, 7, 0)));
            }
            if (g_TalkOverlayFlags.field_2a == 0) {
                break;
            }
            if (e->flag_18c != 0 &&
                static_cast<s32>(e->handle_180) >
                    static_cast<s32>(0x3C23D70Au)) {
                TalkSetModel(e->flag_18c);
                TalkDrawMarker(e);
            } else {
                TalkDrawSecondary(e, rend);
            }
            break;
        }
        case 18: {
            // 0x001E8D50..0x001E8E6C
            if (g_TalkOverlayFlags.field_2a == 0 &&
                g_TalkOverlayFlags.field_29 == 0) {
                break;
            }
            if (e->type_014 != 0x25 && e->type_014 != 0x26) {
                GpuModeSlotSet(0x2AC, reinterpret_cast<u32>(
                    UiGpu_SetRenderMode(6, 1, 0)));
                TalkSetModel(rend->handle_88);
                TalkDrawQuad(e->handle_080, e->handle_080, e->handle_080,
                             e->handle_080, e->matrix_150,
                             0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
                GpuModeSlotSet(0x2AC, reinterpret_cast<u32>(
                    UiGpu_SetRenderMode(6, 7, 0)));
            }
            if (g_TalkOverlayFlags.field_2a != 0) {
                TalkDrawSecondary(e, rend);
            }
            break;
        }
        default:
            break;
        }
    }

    // ---- pop/push viewport mode (0x001E8E7C..0x001E8F20) ------------------
    GpuModeSlotPop(0x24C);
    GpuModeSlotPush(0x24C,
                   reinterpret_cast<u32>(UiGpu_SetViewportParams(5, 0)));

    if (g_TalkOverlayFlags.field_29 != 0 &&
        g_TalkOverlayFlags.field_2a != 0) {
        if (work->field_16 != 0 && win->busy_18 == 0) {
            // 0x001E8F40..0x001E8FC4: seed the detail-card header from the
            // selected 56-byte animation row.
            work->mode_4c = 2;
            // 0x00447E58 holds the observed 0x004BB7B0 pointer.  Keep the
            // defensive zero-row fallback for tests that clear the global.
            static const TalkAnimRow kZeroAnimRow{};
            const TalkAnimRow* const row = g_TalkAnimRows
                ? &g_TalkAnimRows[work->selected_1cc] : &kZeroAnimRow;
            work->field_98[0] = row->field_1c;
            work->field_98[1] = row->field_20;
            work->field_a0[0] = row->field_24;
            work->field_a0[1] = *reinterpret_cast<const u32*>(&row->field_1c);
            work->field_a0[2] = *reinterpret_cast<const u32*>(&row->field_20);
            work->field_ac = row->field_24;
            *F32At(work, 0xA8) = row->field_20 + 500.0f;   // 0x001E8F9C
            *F32At(work, 0xC8) = -360.0f;                  // 0xC3B40000
            *F32At(work, 0x1BC) = 1.0f;                    // 0x001E8FB4
            // 0x001E8FB8 loads s1 with 0x43A80000 (336.0f) and 0x001E8FBC
            // loads s0 with 0x44A80000 (1344.0f).  The register order is
            // therefore (s0,s1,s2,s3) = (1344, 336, -570, -42), which is what
            // 0x0025A434 consumes at 0x0025A450..0x0025A45C.
            UiSpriteStack_Build(work->field_3c, 1344.0f, 336.0f,
                                -570.0f, -42.0f);          // 0x001E8FC0

            // Dead-at-runtime guard kept verbatim: `cmp sb,r0` compares the
            // 0x3C23D70A constant (1.0e9 as an integer) with the 1.0f word.
            if (static_cast<s32>(0x3C23D70Au) <
                static_cast<s32>(*reinterpret_cast<const u32*>(&work->field_1bc))) {
                const u32 window_word =
                    *reinterpret_cast<const u32*>(&UiWindowSlot());
                const u32 model = (window_word < 0x64)
                                      ? rend->handle_20 : rend->handle_74;
                TalkSetModel(model);
                TalkDrawQuad(0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu,
                             0xFFFFFFFFu, F32At(work, 0xFC),
                             0.0f, 0.0f, 0.0f, 1.0f,
                             static_cast<f32>(work->field_1bc), 0.0f,
                             static_cast<f32>(work->field_1bc), 1.0f);
            }
        }

        if (work->field_20 != 0 && win->busy_18 == 0 &&
            *I32At(work, 0x50) < 0x22) {
            TalkDrawDetailRing(work, rend, 0, 0);          // 0x001E9048..0x001E93A4
        }

        // 0x001E93A4..0x001E93B8 is only reached when both flags survive the
        // 0x001E8F20/0x001E8F30 gate; the zero-flag path jumps to 0x001E93BC.
        if (Camp_CheckTransfer(2, 5)) {
            Battle_ClearTargets();
        }
    }

    GpuModeSlotPop(0x24C);                                 // 0x001E93BC
}
#endif

/** Second routine inside the 0x001E83FC ledger span (0x001E9414..0x001E9518).
 *  It gates on the word at `[0x00447E28]+0x24`, pushes viewport mode 5/0,
 *  runs the two 0x1F9EC0/0x1B3DA8 updates, pops the mode, then calls
 *  0x1B4238.  The three exclusion ranges are:
 *    value < 0x15, value >= 0x6E, (value-0x54) <= 0xB, value == 0x18.
 *  (0x001E9414..0x001E9508). */
s32 TalkOverlay_PollMode() {
    // 0x00447E28 is the canonical engine::g_MapMainWork pointer slot.
    const u8* const guard =
        reinterpret_cast<const u8*>(engine::g_MapMainWork);
    const s32 value = *reinterpret_cast<const s32*>(guard + 0x24);
    if (value < 0x15 || value >= 0x6E ||
        static_cast<u32>(value - 0x54) <= 0x0Bu || value == 0x18) {
        return 0;
    }
    GpuModeSlotPush(0x24C,
                   reinterpret_cast<u32>(UiGpu_SetViewportParams(5, 0)));
    TalkMode_UpdateA();                                    // 0x001E94A4
    TalkMode_UpdateB();                                    // 0x001E94B0
    GpuModeSlotPop(0x24C);                                 // 0x001E94B4
    TalkMode_UpdateC();                                    // 0x001E94FC
    return 0;
}

} // namespace smt4::ui
