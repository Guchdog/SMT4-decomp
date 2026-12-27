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

extern "C" u32 __h18_call_002bdd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bdd20"); // 0x002bdd20
extern "C" u32 __h18_call_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10"); // 0x002c6c10
extern "C" u32 __h18_call_002a4588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4588"); // 0x002a4588
extern "C" u32 __h18_call_0014f464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014f464"); // 0x0014f464
extern "C" u32 __h18_call_002b5058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5058"); // 0x002b5058
extern "C" u32 __h18_call_0014dbc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014dbc4"); // 0x0014dbc4
extern "C" u32 __h18_call_0011d6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d6b8"); // 0x0011d6b8
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4
extern "C" u32 __h18_call_002bb608(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb608"); // 0x002bb608
extern "C" u32 __h18_call_002bb5c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5c4"); // 0x002bb5c4
extern "C" u32 __h18_call_00129af4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00129af4"); // 0x00129af4
extern "C" u32 __h18_call_0011d4ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d4ac"); // 0x0011d4ac
extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4
extern "C" u32 __h18_call_002bb54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb54c"); // 0x002bb54c
extern "C" u32 __h18_call_0012a6ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012a6ec"); // 0x0012a6ec
extern "C" u32 __h18_call_0011d610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d610"); // 0x0011d610
extern "C" u32 __h18_call_002358dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002358dc"); // 0x002358dc


extern "C" u32 __h18_call_0015a3f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a3f4"); // 0x0015a3f4
extern "C" u32 __h18_call_0015beb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015beb4"); // 0x0015beb4
extern "C" u32 __h18_call_0015c6bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015c6bc"); // 0x0015c6bc
extern "C" u32 __h18_call_002525d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002525d4"); // 0x002525d4
extern "C" u32 __h18_call_00269594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00269594"); // 0x00269594
extern "C" u32 __h18_call_002a17e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a17e4"); // 0x002a17e4
extern "C" u32 __h18_call_002a6410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6410"); // 0x002a6410
extern "C" u32 __h18_call_002a7ebc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7ebc"); // 0x002a7ebc
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002bb270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb270"); // 0x002bb270
extern "C" u32 __h18_call_002bb360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb360"); // 0x002bb360
extern "C" u32 __h18_call_002bd620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bd620"); // 0x002bd620
extern "C" u32 __h18_call_002bf774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf774"); // 0x002bf774
extern "C" u32 __h18_call_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0a6c"); // 0x002c0a6c
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_0038a164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038a164"); // 0x0038a164
extern "C" u32 __h18_call_0038a344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038a344"); // 0x0038a344


extern "C" u32 __h18_call_0012c54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012c54c"); // 0x0012c54c
extern "C" u32 __h18_call_0013af78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013af78"); // 0x0013af78
extern "C" u32 __h18_call_0013af88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013af88"); // 0x0013af88
extern "C" u32 __h18_call_0015354c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015354c"); // 0x0015354c
extern "C" u32 __h18_call_0022fbc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022fbc0"); // 0x0022fbc0
extern "C" u32 __h18_call_0022fc8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fc8c"); // 0x0022fc8c
extern "C" u32 __h18_call_0022fc98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fc98"); // 0x0022fc98
extern "C" u32 __h18_call_0022fcc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fcc8"); // 0x0022fcc8
extern "C" u32 __h18_call_0022fcf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fcf8"); // 0x0022fcf8
extern "C" u32 __h18_call_0022fd54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fd54"); // 0x0022fd54
extern "C" u32 __h18_call_0022fe4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fe4c"); // 0x0022fe4c
extern "C" u32 __h18_call_002329dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002329dc"); // 0x002329dc
extern "C" u32 __h18_call_00232a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00232a48"); // 0x00232a48
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_00245bb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245bb8"); // 0x00245bb8
extern "C" u32 __h18_call_00256750(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00256750"); // 0x00256750
extern "C" u32 __h18_call_00276550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276550"); // 0x00276550
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_002ae474(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ae474"); // 0x002ae474
extern "C" u32 __h18_call_002ae49c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ae49c"); // 0x002ae49c
extern "C" u32 __h18_call_002b5b38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5b38"); // 0x002b5b38
extern "C" u32 __h18_call_002b7354(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7354"); // 0x002b7354
extern "C" u32 __h18_call_002b737c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b737c"); // 0x002b737c
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002ba5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ba5f8"); // 0x002ba5f8
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_002d16b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonFlash_func_002d16b8"); // 0x002d16b8


extern "C" u32 __h18_call_0020fe3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020fe3c"); // 0x0020fe3c
extern "C" u32 __h18_call_002335c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002335c0"); // 0x002335c0
extern "C" u32 __h18_call_002533fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002533fc"); // 0x002533fc
extern "C" u32 __h18_call_0025be50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025be50"); // 0x0025be50
extern "C" u32 __h18_call_0025c508(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0025c508"); // 0x0025c508
extern "C" u32 __h18_call_00265da4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00265da4"); // 0x00265da4
extern "C" u32 __h18_call_00287d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287d54"); // 0x00287d54
extern "C" u32 __h18_call_002912ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002912ac"); // 0x002912ac
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002bd020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd020"); // 0x002bd020
extern "C" u32 __h18_call_002be744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002be744"); // 0x002be744
extern "C" u32 __h18_call_002bf6c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6c8"); // 0x002bf6c8
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8


extern "C" u32 __h18_call_0013af78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013af78"); // 0x0013af78
extern "C" u32 __h18_call_0013af88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013af88"); // 0x0013af88
extern "C" u32 __h18_call_002ba5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ba5f8"); // 0x002ba5f8


extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_00384180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00384180"); // 0x00384180


extern "C" u32 __h18_call_002272d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdListBox_func_002272d0"); // 0x002272d0
extern "C" u32 __h18_call_0022737c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022737c"); // 0x0022737c
extern "C" u32 __h18_call_00227394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227394"); // 0x00227394
extern "C" u32 __h18_call_00229c68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00229c68"); // 0x00229c68
extern "C" u32 __h18_call_0022a4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022a4ec"); // 0x0022a4ec
extern "C" u32 __h18_call_0022a53c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a53c"); // 0x0022a53c
extern "C" u32 __h18_call_002475e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002475e4"); // 0x002475e4
extern "C" u32 __h18_call_0025c524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025c524"); // 0x0025c524
extern "C" u32 __h18_call_00262b40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00262b40"); // 0x00262b40
extern "C" u32 __h18_call_00263408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdListBox_func_00263408"); // 0x00263408
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_0027e628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e628"); // 0x0027e628
extern "C" u32 __h18_call_0027e668(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e668"); // 0x0027e668
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_003db168(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003db168"); // 0x003db168
extern "C" u32 __h18_call_003db7a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003db7a8"); // 0x003db7a8
extern "C" u32 __h18_call_003dc334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003dc334"); // 0x003dc334


extern "C" u32 __h18_call_0011d0e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d0e4"); // 0x0011d0e4
extern "C" u32 __h18_call_0011d11c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d11c"); // 0x0011d11c
extern "C" u32 __h18_call_0011d664(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d664"); // 0x0011d664
extern "C" u32 __h18_call_0011d7a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d7a8"); // 0x0011d7a8
extern "C" u32 __h18_call_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlActionReflect_func_00226b2c"); // 0x00226b2c
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002a69b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a69b0"); // 0x002a69b0
extern "C" u32 __h18_call_002acd38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002acd38"); // 0x002acd38
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bb480(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb480"); // 0x002bb480
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002bb4c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb4c0"); // 0x002bb4c0
extern "C" u32 __h18_call_002bb4d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb4d4"); // 0x002bb4d4
extern "C" u32 __h18_call_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb648"); // 0x002bb648
extern "C" u32 __h18_call_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb6b8"); // 0x002bb6b8
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002be16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002be16c"); // 0x002be16c
extern "C" u32 __h18_call_002c1320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1320"); // 0x002c1320
extern "C" u32 __h18_call_002c25f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c25f0"); // 0x002c25f0
extern "C" u32 __h18_call_00352288(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00352288"); // 0x00352288
extern "C" u32 __h18_call_00353160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00353160"); // 0x00353160


extern "C" u32 __h18_call_00205a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00205a90"); // 0x00205a90
extern "C" u32 __h18_call_00237a94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00237a94"); // 0x00237a94
extern "C" u32 __h18_call_002573ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002573ec"); // 0x002573ec
extern "C" u32 __h18_call_002874e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002874e4"); // 0x002874e4
extern "C" u32 __h18_call_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a5c"); // 0x00291a5c
extern "C" u32 __h18_call_00295b9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295b9c"); // 0x00295b9c
extern "C" u32 __h18_call_002b6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6d94"); // 0x002b6d94
extern "C" u32 __h18_call_002b6e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e10"); // 0x002b6e10
extern "C" u32 __h18_call_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e60"); // 0x002b6e60
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360


extern "C" u32 __h18_call_001382cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001382cc"); // 0x001382cc
extern "C" u32 __h18_call_00144900(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00144900"); // 0x00144900
extern "C" u32 __h18_call_00146964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00146964"); // 0x00146964
extern "C" u32 __h18_call_0028ebd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028ebd8"); // 0x0028ebd8
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bcff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bcff0"); // 0x002bcff0
extern "C" u32 __h18_call_002bd258(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd258"); // 0x002bd258
extern "C" u32 __h18_call_002be7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002be7f4"); // 0x002be7f4
extern "C" u32 __h18_call_002c3628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3628"); // 0x002c3628
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c541c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c541c"); // 0x002c541c


extern "C" u32 __h18_call_002107c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002107c4"); // 0x002107c4
extern "C" u32 __h18_call_00215a60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00215a60"); // 0x00215a60
extern "C" u32 __h18_call_0022cb04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_0022cb04"); // 0x0022cb04
extern "C" u32 __h18_call_0026abe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("StatusDown_SetSubIdsA"); // 0x0026abe0
extern "C" u32 __h18_call_0026ac34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ac34"); // 0x0026ac34
extern "C" u32 __h18_call_002874e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002874e4"); // 0x002874e4
extern "C" u32 __h18_call_00289984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289984"); // 0x00289984
extern "C" u32 __h18_call_00289b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CommonBg_func_00289b4c"); // 0x00289b4c
extern "C" u32 __h18_call_00289fc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_00289fc0"); // 0x00289fc0
extern "C" u32 __h18_call_0028c2a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_Init"); // 0x0028c2a8
extern "C" u32 __h18_call_0028d974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ButtonHelp_Init"); // 0x0028d974
extern "C" u32 __h18_call_0028dc54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028dc54"); // 0x0028dc54
extern "C" u32 __h18_call_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a5c"); // 0x00291a5c
extern "C" u32 __h18_call_00291be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291be8"); // 0x00291be8
extern "C" u32 __h18_call_00292eb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00292eb0"); // 0x00292eb0
extern "C" u32 __h18_call_002972e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002972e8"); // 0x002972e8
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_0029a3c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029a3c4"); // 0x0029a3c4
extern "C" u32 __h18_call_0029ad98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029ad98"); // 0x0029ad98
extern "C" u32 __h18_call_0029cb94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029cb94"); // 0x0029cb94
extern "C" u32 __h18_call_0029ea28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ea28"); // 0x0029ea28
extern "C" u32 __h18_call_0029eb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029eb14"); // 0x0029eb14
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a497c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a497c"); // 0x002a497c
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002aa2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002aa2b0"); // 0x002aa2b0
extern "C" u32 __h18_call_002ae2b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ae2b4"); // 0x002ae2b4
extern "C" u32 __h18_call_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aea7c"); // 0x002aea7c
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002b0824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b0824"); // 0x002b0824
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002bd610(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd610"); // 0x002bd610
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c4e28"); // 0x002c4e28
extern "C" u32 __h18_call_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ab8"); // 0x002c5ab8
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4


extern "C" u32 __h18_call_0010b510(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("GuestWin_HandlePrompt"); // 0x0010b510
extern "C" u32 __h18_call_0014bd7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014bd7c"); // 0x0014bd7c
extern "C" u32 __h18_call_0020610c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0020610c"); // 0x0020610c
extern "C" u32 __h18_call_002392e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002392e0"); // 0x002392e0
extern "C" u32 __h18_call_00239564(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239564"); // 0x00239564
extern "C" u32 __h18_call_00287300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287300"); // 0x00287300
extern "C" u32 __h18_call_0028c0a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c0a8"); // 0x0028c0a8
extern "C" u32 __h18_call_0028c0b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c0b8"); // 0x0028c0b8
extern "C" u32 __h18_call_0028c0ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c0ec"); // 0x0028c0ec
extern "C" u32 __h18_call_0028c124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c124"); // 0x0028c124
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_002912ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002912ac"); // 0x002912ac
extern "C" u32 __h18_call_002981b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002981b8"); // 0x002981b8
extern "C" u32 __h18_call_002a5a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a5a54"); // 0x002a5a54
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8



extern "C" u32 __h18_call_001076d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001076d8"); // 0x001076d8
extern "C" u32 __h18_call_0010a748(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ComWin_Init"); // 0x0010a748
extern "C" u32 __h18_call_0010af84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("InfoWin_Init"); // 0x0010af84
extern "C" u32 __h18_call_0010b350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("GuestWin_Init"); // 0x0010b350
extern "C" u32 __h18_call_0010e5bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0010e5bc"); // 0x0010e5bc
extern "C" u32 __h18_call_0010ec4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0010ec4c"); // 0x0010ec4c
extern "C" u32 __h18_call_0010ec5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010ec5c"); // 0x0010ec5c
extern "C" u32 __h18_call_00128e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00128e44"); // 0x00128e44
extern "C" u32 __h18_call_00138878(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00138878"); // 0x00138878
extern "C" u32 __h18_call_0013ab88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013ab88"); // 0x0013ab88
extern "C" u32 __h18_call_0013ae84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013ae84"); // 0x0013ae84
extern "C" u32 __h18_call_0013af78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013af78"); // 0x0013af78
extern "C" u32 __h18_call_0013af88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013af88"); // 0x0013af88
extern "C" u32 __h18_call_00146f44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146f44"); // 0x00146f44
extern "C" u32 __h18_call_00146f88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146f88"); // 0x00146f88
extern "C" u32 __h18_call_00146fd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00146fd8"); // 0x00146fd8
extern "C" u32 __h18_call_00147020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147020"); // 0x00147020
extern "C" u32 __h18_call_00147074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147074"); // 0x00147074
extern "C" u32 __h18_call_001470e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001470e0"); // 0x001470e0
extern "C" u32 __h18_call_00147128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147128"); // 0x00147128
extern "C" u32 __h18_call_001471b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001471b4"); // 0x001471b4
extern "C" u32 __h18_call_00151d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00151d94"); // 0x00151d94
extern "C" u32 __h18_call_00151f64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00151f64"); // 0x00151f64
extern "C" u32 __h18_call_001557b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001557b0"); // 0x001557b0
extern "C" u32 __h18_call_0015d5f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0015d5f4"); // 0x0015d5f4
extern "C" u32 __h18_call_001a9f2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001a9f2c"); // 0x001a9f2c
extern "C" u32 __h18_call_001ae31c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001ae31c"); // 0x001ae31c
extern "C" u32 __h18_call_001e1774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001e1774"); // 0x001e1774
extern "C" u32 __h18_call_001ee948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001ee948"); // 0x001ee948
extern "C" u32 __h18_call_002072d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002072d0"); // 0x002072d0
extern "C" u32 __h18_call_00219744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00219744"); // 0x00219744
extern "C" u32 __h18_call_00220e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00220e60"); // 0x00220e60
extern "C" u32 __h18_call_002273ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002273ac"); // 0x002273ac
extern "C" u32 __h18_call_0022a4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022a4ec"); // 0x0022a4ec
extern "C" u32 __h18_call_0022a53c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a53c"); // 0x0022a53c
extern "C" u32 __h18_call_0022a594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a594"); // 0x0022a594
extern "C" u32 __h18_call_0022cc38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022cc38"); // 0x0022cc38
extern "C" u32 __h18_call_0022d33c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022d33c"); // 0x0022d33c
extern "C" u32 __h18_call_0022e290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_0022e290"); // 0x0022e290
extern "C" u32 __h18_call_00230c80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00230c80"); // 0x00230c80
extern "C" u32 __h18_call_00231318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231318"); // 0x00231318
extern "C" u32 __h18_call_002313d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002313d4"); // 0x002313d4
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_00233600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_00233600"); // 0x00233600
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_00237a94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00237a94"); // 0x00237a94
extern "C" u32 __h18_call_0023f1d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023f1d0"); // 0x0023f1d0
extern "C" u32 __h18_call_0024bc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024bc58"); // 0x0024bc58
extern "C" u32 __h18_call_0024bd00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024bd00"); // 0x0024bd00
extern "C" u32 __h18_call_002509d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002509d8"); // 0x002509d8
extern "C" u32 __h18_call_00252630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00252630"); // 0x00252630
extern "C" u32 __h18_call_002546c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002546c4"); // 0x002546c4
extern "C" u32 __h18_call_002568f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002568f4"); // 0x002568f4
extern "C" u32 __h18_call_00256ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256ad8"); // 0x00256ad8
extern "C" u32 __h18_call_00256b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256b04"); // 0x00256b04
extern "C" u32 __h18_call_00256b80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00256b80"); // 0x00256b80
extern "C" u32 __h18_call_00257bf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00257bf0"); // 0x00257bf0
extern "C" u32 __h18_call_00257c84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00257c84"); // 0x00257c84
extern "C" u32 __h18_call_00259b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259b70"); // 0x00259b70
extern "C" u32 __h18_call_00259d6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00259d6c"); // 0x00259d6c
extern "C" u32 __h18_call_0025c524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025c524"); // 0x0025c524
extern "C" u32 __h18_call_0025c550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdListBox_func_0025c550"); // 0x0025c550
extern "C" u32 __h18_call_0025c7c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025c7c4"); // 0x0025c7c4
extern "C" u32 __h18_call_00262b40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00262b40"); // 0x00262b40
extern "C" u32 __h18_call_00263140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00263140"); // 0x00263140
extern "C" u32 __h18_call_00264670(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00264670"); // 0x00264670
extern "C" u32 __h18_call_00266704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00266704"); // 0x00266704
extern "C" u32 __h18_call_002668cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002668cc"); // 0x002668cc
extern "C" u32 __h18_call_00266c58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00266c58"); // 0x00266c58
extern "C" u32 __h18_call_0026f25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f25c"); // 0x0026f25c
extern "C" u32 __h18_call_0027054c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027054c"); // 0x0027054c
extern "C" u32 __h18_call_00276c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276c24"); // 0x00276c24
extern "C" u32 __h18_call_0027b524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("02d_func_0027b524"); // 0x0027b524
extern "C" u32 __h18_call_0027d9b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027d9b8"); // 0x0027d9b8
extern "C" u32 __h18_call_0027da20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027da20"); // 0x0027da20
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_002900b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002900b0"); // 0x002900b0
extern "C" u32 __h18_call_002911ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002911ec"); // 0x002911ec
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00294180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294180"); // 0x00294180
extern "C" u32 __h18_call_00296de0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdText_func_00296de0"); // 0x00296de0
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_00297920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297920"); // 0x00297920
extern "C" u32 __h18_call_00298fec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00298fec"); // 0x00298fec
extern "C" u32 __h18_call_00299224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299224"); // 0x00299224
extern "C" u32 __h18_call_0029a2d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2d0"); // 0x0029a2d0
extern "C" u32 __h18_call_0029c650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c650"); // 0x0029c650
extern "C" u32 __h18_call_0029dcd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029dcd4"); // 0x0029dcd4
extern "C" u32 __h18_call_0029e3d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e3d0"); // 0x0029e3d0
extern "C" u32 __h18_call_0029e41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e41c"); // 0x0029e41c
extern "C" u32 __h18_call_0029e468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e468"); // 0x0029e468
extern "C" u32 __h18_call_0029edfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029edfc"); // 0x0029edfc
extern "C" u32 __h18_call_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0f4"); // 0x0029f0f4
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_002a0c54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a0c54"); // 0x002a0c54
extern "C" u32 __h18_call_002a0dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0dd4"); // 0x002a0dd4
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0fac"); // 0x002a0fac
extern "C" u32 __h18_call_002a0fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a0fc4"); // 0x002a0fc4
extern "C" u32 __h18_call_002a497c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a497c"); // 0x002a497c
extern "C" u32 __h18_call_002a69b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a69b0"); // 0x002a69b0
extern "C" u32 __h18_call_002a6d28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d28"); // 0x002a6d28
extern "C" u32 __h18_call_002a6d58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d58"); // 0x002a6d58
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a84bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a84bc"); // 0x002a84bc
extern "C" u32 __h18_call_002a8608(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a8608"); // 0x002a8608
extern "C" u32 __h18_call_002a8674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a8674"); // 0x002a8674
extern "C" u32 __h18_call_002a86e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a86e4"); // 0x002a86e4
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4"); // 0x002aa7f4
extern "C" u32 __h18_call_002ac2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetSubTable"); // 0x002ac2f4
extern "C" u32 __h18_call_002acd38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002acd38"); // 0x002acd38
extern "C" u32 __h18_call_002ad8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad8a8"); // 0x002ad8a8
extern "C" u32 __h18_call_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aea7c"); // 0x002aea7c
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002af854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002af854"); // 0x002af854
extern "C" u32 __h18_call_002b49d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b49d8"); // 0x002b49d8
extern "C" u32 __h18_call_002b5b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5b44"); // 0x002b5b44
extern "C" u32 __h18_call_002b7354(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7354"); // 0x002b7354
extern "C" u32 __h18_call_002b737c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b737c"); // 0x002b737c
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b9220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9220"); // 0x002b9220
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002ba5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ba5f8"); // 0x002ba5f8
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c"); // 0x002bd25c
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bdb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdb2c"); // 0x002bdb2c
extern "C" u32 __h18_call_002be744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002be744"); // 0x002be744
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002bf6c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6c8"); // 0x002bf6c8
extern "C" u32 __h18_call_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bf9e8"); // 0x002bf9e8
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c153c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c153c"); // 0x002c153c
extern "C" u32 __h18_call_002c1570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c1570"); // 0x002c1570
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c1ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1ffc"); // 0x002c1ffc
extern "C" u32 __h18_call_002c20a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c20a8"); // 0x002c20a8
extern "C" u32 __h18_call_002c2210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2210"); // 0x002c2210
extern "C" u32 __h18_call_002c25f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c25f0"); // 0x002c25f0
extern "C" u32 __h18_call_002c2bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2bd0"); // 0x002c2bd0
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c32f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c32f8"); // 0x002c32f8
extern "C" u32 __h18_call_002c3344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3344"); // 0x002c3344
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c4bf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c4bf0"); // 0x002c4bf0
extern "C" u32 __h18_call_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4c00"); // 0x002c4c00
extern "C" u32 __h18_call_002c4c2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("message_func_002c4c2c"); // 0x002c4c2c
extern "C" u32 __h18_call_002c4e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c4e28"); // 0x002c4e28
extern "C" u32 __h18_call_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ab8"); // 0x002c5ab8
extern "C" u32 __h18_call_002c5b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c5b04"); // 0x002c5b04
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_002ceca8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ceca8"); // 0x002ceca8
extern "C" u32 __h18_call_002d5854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002d5854"); // 0x002d5854
extern "C" u32 __h18_call_002df584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002df584"); // 0x002df584
extern "C" u32 __h18_call_002e70b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002e70b0"); // 0x002e70b0
extern "C" u32 __h18_call_002ef664(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("MobiclipCtrlProcess_func_002ef664"); // 0x002ef664
extern "C" u32 __h18_call_002fc16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002fc16c"); // 0x002fc16c
extern "C" u32 __h18_call_0033a06c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033a06c"); // 0x0033a06c
extern "C" u32 __h18_call_0033a250(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033a250"); // 0x0033a250
extern "C" u32 __h18_call_0033a9b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0033a9b4"); // 0x0033a9b4
extern "C" u32 __h18_call_0034ebc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034ebc8"); // 0x0034ebc8
extern "C" u32 __h18_call_0034f27c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f27c"); // 0x0034f27c
extern "C" u32 __h18_call_0034f698(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f698"); // 0x0034f698
extern "C" u32 __h18_call_0034fdd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034fdd8"); // 0x0034fdd8
extern "C" u32 __h18_call_003505bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003505bc"); // 0x003505bc
extern "C" u32 __h18_call_00350804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00350804"); // 0x00350804
extern "C" u32 __h18_call_00350824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00350824"); // 0x00350824
extern "C" u32 __h18_call_00350cc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00350cc8"); // 0x00350cc8
extern "C" u32 __h18_call_00350cd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00350cd4"); // 0x00350cd4
extern "C" u32 __h18_call_00350de0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00350de0"); // 0x00350de0
extern "C" u32 __h18_call_00351d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351d54"); // 0x00351d54
extern "C" u32 __h18_call_003db004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003db004"); // 0x003db004
extern "C" u32 __h18_call_003f59f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f59f0"); // 0x003f59f0
extern "C" u32 __h18_call_003f5dc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f5dc8"); // 0x003f5dc8
extern "C" u32 __h18_call_003f61d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f61d8"); // 0x003f61d8
extern "C" u32 __h18_call_003f62d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f62d0"); // 0x003f62d0
extern "C" u32 __h18_call_003f65e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f65e8"); // 0x003f65e8
extern "C" u32 __h18_call_003f6b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f6b2c"); // 0x003f6b2c


// Batch 43 C: 100 fully decoded ARM TODO functions, preserved byte-for-byte.

// DECOMP_FUNC(0x002ade34, 224)
extern "C" u32 __h18_lift_002ade34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ade34");
extern "C" u32 __h18_lift_002ade34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r8 = r0;
    r5 = 0x4c6290u;
    r7 = 0x4652a0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r4 = _cfg_rd32((r5 + 0x9cu));
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32((r4 + 0x4u));
    r1 = (r0) - (r1);
    _cfg_wr32((r4 + 0xcu), r1);
    if (Z) { goto L_002ade84; }
    r2 = r6;
    r1 = r8;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = (r6) & ~(0x3u);
    r0 = (r0) + (r1);
    _cfg_wr32(r7, r0);
L_002ade80:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002ade84:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002bdd20(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002ade80; }
    r1 = _cfg_rd32((r4 + 0x20u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r7 = 0x1u;
    r1 = ((r1 << 3u)) - (r1);
    r1 = (r0) + ((r1 << 2u));
    _cfg_wr8(r1, r7);
    _cfg_wr32((r1 + 0x8u), r6);
    _cfg_wr32((r1 + 0x4u), r8);
    r0 = _cfg_rd32((r1 + 0xcu));
    r0 = (r0) | (0x2u);
    _cfg_wr32((r1 + 0xcu), r0);
    r0 = __h18_call_0013af78(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = _cfg_rd32((r5 + 0xa0u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z) { goto L_002adf04; }
    r0 = _cfg_rd8((r5 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002adf04; }
    r0 = _cfg_rd8((r5 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8((r5 + 0x11u), r7); }
    if (Z) { r0 = __h18_call_002ba5f8(r0, r1, r2, r3); }
L_002adf04:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0013af88(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x002f5094, 224)
extern "C" u32 __h18_lift_002f5094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002f5094");
extern "C" u32 __h18_lift_002f5094(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b737c(r0, r1, r2, r3);
    r1 = 0x4729e0u;
    r0 = 0x4729e4u;
    r2 = 0xf0065u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32(r1);
    r3 = _cfg_rd32(r0);
    _cfg_wr32((r1 + (r3 << 2u)), r4);
    r3 = _cfg_rd32(r0);
    r3 = (r1) + ((r3 << 2u));
    _cfg_wr32((r3 + 0x4u), r2);
    r2 = _cfg_rd32(r0);
    r3 = (r2) + (0x2u);
    _cfg_wr32(r0, r3);
    if (Z) { goto L_002f5154; }
    r12 = 0x44ea00u;
    lr = 0x11ecu;
    r2 = _cfg_rd32(r12);
    r2 = (r2) + (0x140u);
    lr = _cfg_rd32((lr + r2));
    r2 = (r2) + ((lr << 2u));
    r2 = (r2) + (0x1000u);
    lr = 0xf0066u;
    r2 = _cfg_rd32((r2 + 0x1f4u));
    _cfg_wr32((r1 + (r3 << 2u)), r2);
    r2 = _cfg_rd32(r0);
    r2 = (r1) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x4u), lr);
    r2 = _cfg_rd32(r0);
    r3 = (r2) + (0x2u);
    _cfg_wr32(r0, r3);
    r2 = _cfg_rd32(r12);
    r12 = 0x11ecu;
    r2 = (r2) + (0x160u);
    r12 = _cfg_rd32((r12 + r2));
    r2 = (r2) + ((r12 << 2u));
    r2 = (r2) + (0x1000u);
    r12 = (lr) | (_cfg_asr32(lr, 17u));
    r2 = _cfg_rd32((r2 + 0x1f4u));
    _cfg_wr32((r1 + (r3 << 2u)), r2);
    r2 = _cfg_rd32(r0);
    r1 = (r1) + ((r2 << 2u));
    _cfg_wr32((r1 + 0x4u), r12);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (0x2u);
    _cfg_wr32(r0, r1);
L_002f5154:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002b7354(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00384ce8, 224)
extern "C" u32 __h18_lift_00384ce8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00384ce8");
extern "C" u32 __h18_lift_00384ce8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x44ea00u;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r4 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r7 = 0x0u;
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
    if (Z) { goto L_00384d54; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_00384d54:;
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_00384180(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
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
    if (Z) { goto L_00384db0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_00384db0:;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c1abc(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00105338, 228)
extern "C" u32 __h18_lift_00105338(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00105338");
extern "C" u32 __h18_lift_00105338(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x49f91cu;
    r3 = 0x708u;
    r2 = _cfg_rd32((r1 + 0x220u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    _cfg_wr32((r1 + 0x220u), r2);
    if (Z || (N != V)) { goto L_001053e4; }
    r3 = 0x0u;
    _cfg_wr32((r1 + 0x220u), r3);
    r1 = (r0) + (0x800u);
    r2 = 0x40u;
    r1 = (r1) + (0x3d8u);
L_00105370:;
    r3 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r3, 0xffu, N, Z, C, V); }
    if (!Z) { r3 = (r3) - (0x1u); }
    if (!Z) { _cfg_wr8(r1, r3); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_00105370; }
    r1 = 0x0u;
    r3 = 0x80u;
L_00105398:;
    r2 = (r0) + (r1);
    r1 = (r1) + (0x1u);
    r12 = _cfg_rd8((r2 + 0xc18u));
    r2 = (r2 + 0xc18u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r12 = (r12) - (0x1u); }
    if (!Z) { _cfg_wr8(r2, r12); }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00105398; }
    r1 = 0x0u;
    r2 = 0x10u;
L_001053c0:;
    r3 = (r0) + ((r1 << 1u));
    r3 = (r3) + (0xd00u);
    r1 = (r1) + (0x1u);
    r12 = _cfg_rd16s((r3 + 0x5cu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = (r12) - (0x1u); }
    if (!Z && (N == V)) { _cfg_wr16((r3 + 0x5cu), r12); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001053c0; }
L_001053e4:;
    r1 = 0x0u;
    r2 = 0x30u;
L_001053ec:;
    r3 = (r0) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    r12 = _cfg_rd32((r3 + 0xe60u));
    r3 = (r3 + 0xe60u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = (r12) - (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32(r3, r12); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001053ec; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0010b510(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0022db5c, 228)
extern "C" u32 __h18_lift_0022db5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022db5c");
extern "C" u32 __h18_lift_0022db5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x3cu);
    r4 = r0;
    r0 = (sp) + (0x58u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    r7 = r1;
    if (Z) { goto L_0022dc08; }
    r1 = (r2) + (0x400u);
    r1 = (r1) + (0x2fu);
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002bf6c8(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x497u;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002bf6c8(r0, r1, r2, r3);
L_0022dba0:;
    r3 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r5 + 0xau));
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r5 + 0x8u));
    r6 = (r2) + (r0);
    r5 = (r1) + (r3);
    r2 = r7;
    r1 = (0x22dbc4u) + (0x74u);
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = 0x7u;
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), s[17]);
    _cfg_wr32((sp + 0xcu), s[16]);
    r0 = (sp) + (0x18u);
    r2 = 0x0u;
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x10u), r0);
    r3 = r6;
    r2 = r5;
    r1 = 0x0u;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_00230c80(r0, r1, r2, r3);
    sp = (sp) + (0x3cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_0022dc08:;
    r1 = (r2) + (0x400u);
    r1 = (r1) + (0xeu);
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002bf6c8(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x489u;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002bf6c8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0022dba0;
    return r0;
};

// DECOMP_FUNC(0x0025bd6c, 228)
extern "C" u32 __h18_lift_0025bd6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025bd6c");
extern "C" u32 __h18_lift_0025bd6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r6 = r0;
    r0 = (r2) + ((r2 << 5u));
    r0 = (r0) + ((r2 << 7u));
    r11 = r1;
    r7 = 0x4d9880u;
    r12 = 0x4d9d88u;
    r5 = 0x0u;
    r3 = (r7) + (0xa10u);
    r1 = (r12) + (0xa10u);
    r4 = r5;
    r7 = (r7) + ((r0 << 2u));
    r8 = (r12) + ((r0 << 2u));
    r9 = (r3) + ((r0 << 2u));
    r10 = (r1) + ((r0 << 2u));
L_0025bda8:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025bdd0; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z) { goto L_0025bde0; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { goto L_0025bdf0; }
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (!Z) { r5 = (~(0x0u)); }
    if (!Z) { goto L_0025be28; }
    goto L_0025be00;
L_0025bdd0:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r0) + ((r4 << 4u));
    r0 = (r7) + ((r0 << 2u));
    goto L_0025be0c;
L_0025bde0:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r0) + ((r4 << 4u));
    r0 = (r8) + ((r0 << 2u));
    goto L_0025be0c;
L_0025bdf0:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r0) + ((r4 << 4u));
    r0 = (r9) + ((r0 << 2u));
    goto L_0025be0c;
L_0025be00:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r0) + ((r4 << 4u));
    r0 = (r10) + ((r0 << 2u));
L_0025be0c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x4u);
    if (!Z) { goto L_0025be28; }
    r1 = r11;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025be40; }
L_0025be28:;
    r0 = (r4) + (0x1u);
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0025bda8; }
L_0025be38:;
    r0 = r5;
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
L_0025be40:;
    r5 = r4;
    goto L_0025be38;
    return r0;
};

// DECOMP_FUNC(0x00291b04, 228)
extern "C" u32 __h18_lift_00291b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291b04");
extern "C" u32 __h18_lift_00291b04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x5a0u);
    r0 = _cfg_rd32((r0 + 0x5a0u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00291b28; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32(r4, r6);
L_00291b28:;
    r0 = _cfg_rd32((r5 + 0x598u));
    r4 = (r5) + (0x400u);
    r4 = (r4) + (0x198u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00291b44; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r6);
L_00291b44:;
    r0 = _cfg_rd32((r5 + 0x59cu));
    r4 = (r5) + (0x400u);
    r4 = (r4) + (0x19cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00291b60; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r6);
L_00291b60:;
    r0 = 0x0u;
    r0 = __h18_call_0029a3c4(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00292eb0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x1eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_00291bb4; }
L_00291b90:;
    r1 = r4;
    r0 = 0x1du;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00291b90; }
    r0 = 0x1du;
    r0 = __h18_call_002aea7c(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x1eu), r6);
L_00291bb4:;
    r0 = _cfg_rd8((r5 + 0x1du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r5 + 0x1du), r6); }
    r0 = _cfg_rd8((r5 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00291be0; }
    r0 = __h18_call_00291a5c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002874e4(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x1cu), r6);
L_00291be0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    return __h18_call_00291be8(r0, r1, r2, r3);
};

// DECOMP_FUNC(0x003a858c, 228)
extern "C" u32 __h18_lift_003a858c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a858c");
extern "C" u32 __h18_lift_003a858c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0029e468(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a85c4; }
    r0 = __h18_call_0029e41c(r0, r1, r2, r3);
    r0 = 0x2du;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = 0x2u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_003a85c0:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003a85c4:;
    /* nop */
    r0 = __h18_call_0029e3d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4bu, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a85c0; }
    r1 = 0x43d9c8u;
    r0 = (~(0x0u));
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = 0x5a8u;
    r0 = _cfg_rd16((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a865c; }
    r0 = __h18_call_002a0fac(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0xfu));
    r0 = (r0 + 0xfu);
    r2 = (r1) & (0x7fu);
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x6u; }
    if (Z) { goto L_003a8640; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { r1 = 0x4u; }
    if (Z) { goto L_003a8640; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { r1 = 0x16u; }
    if (Z) { goto L_003a8640; }
    (void)_cfg_sub_f(r2, 0x7u, N, Z, C, V);
    if (Z) { r1 = 0x18u; }
    if (Z) { goto L_003a8640; }
    r2 = (r1) & ~(0x7fu);
    r2 = (r2) | (0x1u);
    r1 = 0x6u;
    _cfg_wr8(r0, r2);
L_003a8640:;
    r0 = _cfg_rd8(r0);
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { r0 = (r1) + (0x1u); }
    if (!Z) { r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0))); }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x1a8u);
    r0 = __h18_call_0022e290(r0, r1, r2, r3);
L_003a865c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0022d33c(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0015e4a8, 232)
extern "C" u32 __h18_lift_0015e4a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015e4a8");
extern "C" u32 __h18_lift_0015e4a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r7 = r0;
    r0 = _cfg_rd8((r1 + 0x1au));
    r8 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015e500; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x1bu), r0);
    r2 = _cfg_rd32((r4 + 0x8u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015e550; }
L_0015e4dc:;
    r1 = _cfg_rd32((r4 + (r0 << 2u)));
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    if (!Z) { goto L_0015e4f0; }
    _cfg_wr32((r4 + (r0 << 2u)), r8);
L_0015e4ec:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0015e4f0:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0015e4dc; }
    goto L_0015e550;
L_0015e500:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015e550; }
L_0015e510:;
    r6 = _cfg_rd32((r4 + (r5 << 2u)));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015e540; }
    (void)_cfg_sub_f(r6, r7, N, Z, C, V);
    if (Z) { goto L_0015e53c; }
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0015a3f4(r0, r1, r2, r3);
    r0 = r6;
    /* nop/hint */
    r0 = __h18_call_002bd620(r0, r1, r2, r3);
L_0015e53c:;
    _cfg_wr32((r4 + (r5 << 2u)), r8);
L_0015e540:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0015e510; }
L_0015e550:;
    _cfg_wr8((r4 + 0x17u), r8);
    _cfg_wr8((r4 + 0x15u), r8);
    _cfg_wr32((r4 + 0x8u), r8);
    r0 = __h18_call_002bb270(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_0015c6bc(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr8((r4 + 0x14u), r8);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015e4ec; }
    r2 = _cfg_rd32((r4 + 0x10u));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0x3u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0017fdb4, 232)
extern "C" u32 __h18_lift_0017fdb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0017fdb4");
extern "C" u32 __h18_lift_0017fdb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_0034ebc8(r0, r1, r2, r3);
    r0 = __h18_call_00351d54(r0, r1, r2, r3);
    r0 = __h18_call_003f6b2c(r0, r1, r2, r3);
    r0 = __h18_call_003f5dc8(r0, r1, r2, r3);
    r0 = __h18_call_003f59f0(r0, r1, r2, r3);
    r0 = __h18_call_003f62d0(r0, r1, r2, r3);
    r0 = __h18_call_003f65e8(r0, r1, r2, r3);
    r0 = __h18_call_003f61d8(r0, r1, r2, r3);
    r0 = 0x4c3828u;
    r0 = _cfg_rd32((r0 + 0x30u));
    r4 = r0;
    r0 = 0x4c3828u;
    r0 = __h18_call_002a0fc4(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x4c3880u;
    r0 = _cfg_rd32((r0 + 0x30u));
    r4 = r0;
    r0 = 0x4c3880u;
    r0 = __h18_call_002a0fc4(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x4c38d8u;
    r0 = _cfg_rd32((r0 + 0x30u));
    r4 = r0;
    r0 = 0x4c38d8u;
    r0 = __h18_call_002a0fc4(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x4c3930u;
    r0 = _cfg_rd32((r0 + 0x30u));
    r4 = r0;
    r0 = 0x4c3930u;
    r0 = __h18_call_002a0fc4(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x4c3988u;
    r0 = _cfg_rd32((r0 + 0x30u));
    r4 = r0;
    r0 = 0x4c3988u;
    r0 = __h18_call_002a0fc4(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x4c39e0u;
    r0 = _cfg_rd32((r0 + 0x30u));
    r4 = r0;
    r0 = 0x4c39e0u;
    r0 = __h18_call_002a0fc4(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0022b1f8, 232)
extern "C" u32 __h18_lift_0022b1f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022b1f8");
extern "C" u32 __h18_lift_0022b1f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x11u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022b260; }
    r0 = 0x16u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022b278; }
    r0 = 0x40cu;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022b290; }
    r0 = 0x76u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16s((r4 + 0x3cu));
    if (Z) { goto L_0022b2a8; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_0022b2c4; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_0022b2d0; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x43u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_0022b260:;
    r0 = _cfg_rd16((r4 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_0022b2c4; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x40u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_0022b278:;
    r0 = _cfg_rd16((r4 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_0022b2c4; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xd3u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_0022b290:;
    r0 = _cfg_rd16s((r4 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_0022b2c4; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_0022b2d0; }
    goto L_0022b2b8;
L_0022b2a8:;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_0022b2c4; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_0022b2d0; }
L_0022b2b8:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x41u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_0022b2c4:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xe8u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_0022b2d0:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xe9u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0022dc40, 232)
extern "C" u32 __h18_lift_0022dc40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022dc40");
extern "C" u32 __h18_lift_0022dc40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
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
    r4 = r0;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r10 = r1;
    s[1] = 0x3b800000u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = (0x100u) - (r0);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    if (Z) { goto L_0022dcf4; }
    r1 = (r2) + (0x400u);
    r1 = (r1) + (0x2fu);
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002bf6c8(r0, r1, r2, r3);
    r5 = 0x499u;
    r6 = 0x3u;
    r7 = (~(0x0u));
L_0022dc8c:;
    r8 = _cfg_rd16s((r0 + 0x8u));
    r9 = _cfg_rd16s((r0 + 0xau));
    r0 = ((r10) & 0xFFFFu);
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r10 = r0;
    r1 = r5;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002bf6c8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd16s((r0 + 0x8u));
    s[2] = s[16];
    r12 = (r1) + (r9);
    s[0] = r12;
    r0 = (r0) + (r8);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r3 = r10;
    r2 = r7;
    r1 = r6;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r0;
    r0 = (r4) + (0xc8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[4] = 0x3f800000u;
    s[3] = 0x0u;
    return __h18_call_002be744(r0, r1, r2, r3);
L_0022dcf4:;
    r1 = (r2) + (0x400u);
    r1 = (r1) + (0xeu);
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002bf6c8(r0, r1, r2, r3);
    r5 = 0x48bu;
    r6 = 0x2u;
    r7 = 0xffu;
    goto L_0022dc8c;
    return r0;
};

// DECOMP_FUNC(0x0023f2f0, 232)
extern "C" u32 __h18_lift_0023f2f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0023f2f0");
extern "C" u32 __h18_lift_0023f2f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x14u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0023f3c0; }
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0023f3bc; }
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0023f3bc; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_0033a9b4(r0, r1, r2, r3);
    r0 = __h18_call_00252630(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_00219744(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002072d0(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_001e1774(r0, r1, r2, r3);
    r0 = 0x4342c8u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002273ac(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x4u));
    r6 = 0x6u;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0023f3c4; }
    r0 = 0x17u;
    r0 = (r0) + (0x800u);
    r5 = r0;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x17u;
    r0 = __h18_call_002ef664(r0, r1, r2, r3);
    r2 = 0x1u;
    _cfg_wr32((r4 + 0x18u), r0);
    r1 = r2;
    r0 = r5;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r0 = 0x5u;
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023f3c4; }
L_0023f3bc:;
    r0 = 0x0u;
L_0023f3c0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0023f3c4:;
    r0 = r4;
    _cfg_wr32(r4, r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0023f1d0(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x002ba860, 232)
extern "C" u32 __h18_lift_002ba860(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ba860");
extern "C" u32 __h18_lift_002ba860(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r5 = 0x44e334u;
    r2 = 0x2010000u;
    r6 = 0x101u;
    r12 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r0) - (r2);
    if (Z) { goto L_002ba8f0; }
    if (!Z && (N == V)) { goto L_002ba8a0; }
    r0 = _cfg_sub_f(r0, (r6 << 16u), N, Z, C, V);
    if (Z) { goto L_002ba8cc; }
    (void)_cfg_sub_f(r0, 0x10000u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x20000u, N, Z, C, V); }
    if (Z) { goto L_002ba904; }
    goto L_002ba8f0;
L_002ba8a0:;
    (void)_cfg_sub_f(r1, 0x10000u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x20000u, N, Z, C, V); }
    if (!Z) { goto L_002ba8f0; }
    r3 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002ba8f0; }
    r0 = (r4) + (0x3cu);
    r1 = r6;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    goto L_002ba8ec;
L_002ba8cc:;
    r3 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ba8f0; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ba8f0; }
L_002ba8e0:;
    r2 = _cfg_rd32((r4 + 0x40u));
    r1 = r6;
    r0 = 0x10000u;
L_002ba8ec:;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_002ba8f0:;
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32((r4 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002ba904:;
    r3 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002ba924; }
    r0 = (r4) + (0x3cu);
    r1 = r6;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_002ba924:;
    r3 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r5); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002ba8f0; }
    goto L_002ba8e0;
    return r0;
};

// DECOMP_FUNC(0x0013a480, 236)
extern "C" u32 __h18_lift_0013a480(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013a480");
extern "C" u32 __h18_lift_0013a480(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r0 = (r0) + (0x4u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = 0x4e6f64u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_002a86e4(r0, r1, r2, r3);
    r5 = 0x0u;
L_0013a4a0:;
    r0 = 0x4e6f64u;
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r5)));
    r1 = r6;
    r7 = (r4) + ((r6 << 2u));
    s[0] = _cfg_rd32((r7 + 0xcu));
    r0 = __h18_call_002a8674(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0013a4d8; }
    r0 = (r4) + (r6);
    r0 = _cfg_rd8((r0 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x0u; }
    if (Z) { goto L_0013a4dc; }
L_0013a4d8:;
    r2 = 0x1u;
L_0013a4dc:;
    r0 = 0x4e6f64u;
    r1 = r6;
    r0 = __h18_call_002a8608(r0, r1, r2, r3);
    r0 = (r4) + (r6);
    r1 = r6;
    r2 = _cfg_rd8s((r0 + 0x24u));
    r0 = 0x4e6f64u;
    r0 = __h18_call_00147074(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0013a4a0; }
    r1 = _cfg_rd8((r4 + 0x2u));
    r0 = 0x4e6f64u;
    r0 = __h18_call_001470e0(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x1u));
    r0 = 0x4e6f64u;
    r0 = __h18_call_00146fd8(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x28u));
    r0 = 0x4e6f64u;
    r0 = __h18_call_00147020(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x27u));
    r0 = 0x4e6f64u;
    r0 = __h18_call_001471b4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x2au));
    r0 = 0x4e6f64u;
    r0 = __h18_call_00146f88(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x32u));
    r0 = 0x4e6f64u;
    r0 = __h18_call_00147128(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x2cu), r0);
    r1 = _cfg_rd8((r4 + 0x3u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = 0x4e6f64u;
    return __h18_call_00146f44(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x002873f0, 244)
extern "C" u32 __h18_lift_002873f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002873f0");
extern "C" u32 __h18_lift_002873f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x5800u);
    r4 = (r4) + (0x1bcu);
    r5 = r0;
    r0 = _cfg_rd32(r4);
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00287418; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r6);
L_00287418:;
    /* nop/hint */
    r0 = __h18_call_00205a90(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (~(0x0u));
    r0 = __h18_call_00295b9c(r0, r1, r2, r3);
    r4 = 0x0u;
L_00287430:;
    r0 = (r5) + ((r4 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x410u);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00287454; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r1 = 0x1u;
    r0 = __h18_call_00295b9c(r0, r1, r2, r3);
L_00287454:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00287430; }
    r0 = __h18_call_002b6e10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002874a4; }
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r0 = (r0) + (0x600u);
    r4 = _cfg_rd16((r0 + 0x6u));
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r0 = (r0) + (0x600u);
    r1 = r4;
    r0 = _cfg_rd16s((r0 + 0x4u));
    r0 = __h18_call_002b6d94(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x5au));
    r1 = 0x0u;
    r0 = (r0) + (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_00295b9c(r0, r1, r2, r3);
L_002874a4:;
    r5 = (r5) + (0x5700u);
    r4 = 0x0u;
    r0 = _cfg_rd16s((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002874d0; }
L_002874b8:;
    /* nop/hint */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x14u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002874b8; }
L_002874d0:;
    _cfg_wr16((r5 + 0x14u), r6);
    r0 = __h18_call_00291a5c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    /* nop/hint */
    r0 = r0;
    return __h18_call_002874e4(r0, r1, r2, r3);
};

// DECOMP_FUNC(0x002c9e88, 244)
extern "C" u32 __h18_lift_002c9e88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c9e88");
extern "C" u32 __h18_lift_002c9e88(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x439ca8u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = __h18_call_0025c508(r0, r1, r2, r3); }
    r5 = 0x435ce8u;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c9f64; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c9f40; }
    r0 = (r4) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x4u; }
    if (Z) { goto L_002c9f08; }
L_002c9ed8:;
    r2 = _cfg_rd32(r0);
    r3 = (r1) + ((r1 << 2u));
    r3 = (r3) + ((r1 << 6u));
    r1 = (r1) + (0x1u);
    r2 = (r2) + ((r3 << 2u));
    r3 = _cfg_rd32((r2 + 0x50u));
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r3) & (0x80u), N, Z); }
    if (!Z) { r3 = (r3) & ~(0x8u); }
    if (!Z) { _cfg_wr32((r2 + 0x50u), r3); }
    (void)_cfg_sub_f(r1, 0x36u, N, Z, C, V);
    if (N != V) { goto L_002c9ed8; }
L_002c9f08:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_002c9f40; }
L_002c9f1c:;
    r2 = _cfg_rd32(r0);
    r3 = (r1) + ((r1 << 2u));
    r3 = (r3) + ((r1 << 6u));
    r1 = (r1) + (0x1u);
    r2 = (r2) + ((r3 << 2u));
    (void)_cfg_sub_f(r1, 0x6du, N, Z, C, V);
    r3 = _cfg_rd32((r2 + 0x68u));
    _cfg_wr32((r2 + 0x64u), r3);
    if (N != V) { goto L_002c9f1c; }
L_002c9f40:;
    r0 = (r4) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r2 = _cfg_rd32(r0);
    r2 = (r2) & ~(0x80000u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
L_002c9f64:;
    r0 = _cfg_rd32((r4 + 0x58u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003d9854, 244)
extern "C" u32 __h18_lift_003d9854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003d9854");
extern "C" u32 __h18_lift_003d9854(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r1;
    r7 = r0;
    r6 = _cfg_rd8s((r2 + 0x4u));
    r4 = _cfg_rd8s((r2 + 0x5u));
    r0 = 0x3e8u;
    r8 = (r6) - (0x30u);
    r3 = _cfg_rd8s((r2 + 0x6u));
    r0 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r8))) * (static_cast<s32>(static_cast<s16>(r0))));
    r8 = (r4) + ((r4 << 3u));
    r8 = (r8) + ((r4 << 4u));
    r3 = (r3) + ((r3 << 2u));
    r0 = (r0) + ((r8 << 2u));
    r1 = _cfg_rd8s((r2 + 0x7u));
    r0 = (r0) - (0x12c0u);
    r0 = (r0) + ((r3 << 1u));
    r0 = (r0) - (0x210u);
    r1 = (r1) + (r0);
    r12 = _cfg_rd16((r2 + 0x8u));
    r0 = (r5) + (0x1c00u);
    r6 = _cfg_rd32((r2 + 0xcu));
    r0 = (r0) + (0x2a4u);
    s[0] = 0x0u;
    r4 = (r12) + (r2);
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[0]);
    r2 = 0x0u;
    _cfg_wr32((r0 + 0x18u), r2);
    r2 = (r1) - (0x400u);
    r2 = _cfg_sub_f(r2, 0x4cu, N, Z, C, V);
    if (!Z) { goto L_003d98f0; }
    r1 = r4;
    r2 = 0x118u;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r4 = (r4) + (0x118u);
L_003d98f0:;
    r0 = 0xaaaaaaabu;
    r3 = (r6) - (0x118u);
    r2 = _cfg_rd32((r7 + 0x4u));
    r1 = r4;
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r3)); r3 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r0 = (((r0 >> 4u)) >= 32u ? 0u : ((r0) >> (((r0 >> 4u)) & 31u)));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!C) { r0 = r2; }
    r2 = 0x1fbcu;
    r3 = (r0) + ((r0 << 1u));
    r0 = _cfg_rd32((r2 + r5));
    r2 = (((r3 << 3u)) >= 32u ? 0u : ((r2) << (((r3 << 3u)) & 31u)));
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_0033a250(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0033a06c(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003df708, 244)
extern "C" u32 __h18_lift_003df708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003df708");
extern "C" u32 __h18_lift_003df708(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    sp = (sp) - (0xcu);
    r5 = r0;
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r6 = r2;
    r7 = r3;
    r2 = (r0) | (r1); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_003df740; }
    sp = (sp) + (0xcu);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    r1 = 0xe0a13882u;
    return __h18_call_002bad80(r0, r1, r2, r3);
L_003df740:;
    /* nop/hint */
    r0 = __h18_call_00353160(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (Z) { goto L_003df768; }
    r1 = r0;
    sp = (sp) + (0xcu);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_002bad80(r0, r1, r2, r3);
L_003df768:;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = 0x1u;
    { u32 _a = r4; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00352288(r0, r1, r2, r3);
    r1 = 0xd880803bu;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003df798; }
    sp = (sp) + (0xcu);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    r1 = 0xd8813889u;
    return __h18_call_002bad80(r0, r1, r2, r3);
L_003df798:;
    r1 = 0xd900803eu;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003df7b8; }
    sp = (sp) + (0xcu);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    r1 = 0xd8e1389bu;
    return __h18_call_002bad80(r0, r1, r2, r3);
L_003df7b8:;
    r1 = r0;
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003df7d4; }
    sp = (sp) + (0xcu);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_002bad80(r0, r1, r2, r3);
L_003df7d4:;
    sp = (sp) + (0xcu);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    r1 = 0x0u;
    return __h18_call_002bad80(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0015c310, 248)
extern "C" u32 __h18_lift_0015c310(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("engine_func_0015c310");
extern "C" u32 __h18_lift_0015c310(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[320];
    _cfg_zero_sp(sp_buf, 320u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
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
    r6 = r0;
    r5 = r1;
    r8 = r2;
    r7 = _cfg_rd32((sp + 0x20u));
    r9 = r3;
    r0 = (r0) + (0x8cu);
    r0 = __h18_call_002a17e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r10 = 0x0u;
    if (Z) { r0 = r10; }
    if (!Z) { r4 = r0; }
    if (Z) { goto L_0015c364; }
    r1 = 0x50u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002a7ebc(r0, r1, r2, r3);
    r1 = 0x421974u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x48u), r10);
    _cfg_wr32((r0 + 0x4cu), r10);
L_0015c364:;
    r4 = r0;
    _cfg_wr32((r0 + 0x44u), r6);
    _cfg_wr32((r0 + 0x18u), r6);
    { u32 _a = (r4 + 0x3cu); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((r6 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015c3d8; }
    r0 = (r0) & (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r1 = 0x0u;
    if (!Z) { goto L_0015c39c; }
    r2 = _cfg_rd32(r5);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x1cu), r2);
L_0015c39c:;
    r2 = _cfg_rd32((r6 + 0x20u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!C || Z) { goto L_0015c3d8; }
L_0015c3a8:;
    r2 = _cfg_rd32((r5 + (r1 << 2u)));
    r3 = (r4) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r3 + 0x1cu), r2);
    r2 = _cfg_rd32((r5 + (r1 << 2u)));
    r12 = (r4) + ((r1 << 2u));
    r0 = (r0) + (0x2u);
    _cfg_wr32((r12 + 0x1cu), r2);
    r2 = _cfg_rd32((r6 + 0x20u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C && !Z) { goto L_0015c3a8; }
L_0015c3d8:;
    r0 = (r6) + (0x80u);
    r1 = (r6) + (0x84u);
    r2 = (r4) + (0x48u);
    r0 = __h18_call_002bf774(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bb360(r0, r1, r2, r3);
    r2 = (r7) & (0xffu);
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_0015beb4(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0014dac8, 252)
extern "C" u32 __h18_lift_0014dac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014dac8");
extern "C" u32 __h18_lift_0014dac8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r6 = r1;
    r0 = (r0) + (0x30u);
L_0014dad8:;
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r0, r1); r3 = 0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0014dad8; }
    _cfg_wr32(sp, r1);
L_0014daf0:;
    r5 = (r4) + (0x14u);
    r0 = r5;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { goto L_0014db74; }
    r2 = (r4) + (0x20u);
    r3 = r1;
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (r2) + (r3);
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + (r1 << 2u)), r6);
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r1);
    r1 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0014db4c; }
    r1 = 0x1u;
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a4588(r0, r1, r2, r3);
L_0014db4c:;
    r0 = r5;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = (r4) + (0x30u);
L_0014db58:;
    r1 = _cfg_rd32(r0);
    r1 = (r1) - (0x1u);
    _cfg_wr32(r0, r1); r3 = 0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0014db58; }
    _cfg_wr32(sp, r1);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0014db74:;
    r0 = r5;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = (r4) + (0xcu);
    /* nop/hint */
    r0 = __h18_call_0014f464(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0014daf0;
    r0 = (r0) + (0xb4u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = __h18_call_002b5058(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_0014dbc4(r0, r1, r2, r3);
    r0 = (r0) - (0xb4u);
    r4 = r0;
    r0 = __h18_call_002b5058(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r0;
    r1 = (~(0x0u));
    _cfg_wr32((r0 + 0x1cu), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001522dc, 252)
extern "C" u32 __h18_lift_001522dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001522dc");
extern "C" u32 __h18_lift_001522dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r0 = (((r1 >> 24u)) >= 32u ? 0u : ((r0) >> (((r1 >> 24u)) & 31u)));
    r7 = 0x2205u;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r6 = r1;
    if (Z) { goto L_00152314; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00152398; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00152390; }
    goto L_001523c0;
L_00152314:;
    r0 = _cfg_rd32((r5 + 0x3cu));
    r0 = __h18_call_002a6d58(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002a6d28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_00152390; }
    goto L_0015237c;
L_00152338:;
    r0 = _cfg_rd32((r5 + 0x3cu));
    r1 = (r4) | (0x2000000u);
    r0 = __h18_call_00151f64(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!C || Z) { r1 = _cfg_rd32((r0 + 0x4u)); }
    if (!C || Z) { (void)_cfg_sub_f(r6, r1, N, Z, C, V); }
    if (C && !Z) { r4 = (r4) + (0x1u); }
    if (C && !Z) { goto L_0015237c; }
    r1 = _cfg_rd16((r0 + 0x10u));
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0x14u)); }
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = (r0) + (r1); }
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + (r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0015237c:;
    r0 = _cfg_rd32((r5 + 0x3cu));
    r0 = __h18_call_001557b0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_00152338; }
L_00152390:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00152398:;
    r0 = _cfg_rd32((r5 + 0x3cu));
    r0 = __h18_call_00151f64(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x10u));
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r0 + 0x14u)); }
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = (r0) + (r1); }
    r1 = _cfg_rd32((r0 + 0x4u));
L_001523b8:;
    r0 = (r0) + (r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_001523c0:;
    r0 = _cfg_rd32((r5 + 0x3cu));
    r0 = __h18_call_00151d94(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x8u));
    /* nop */
    goto L_001523b8;
    return r0;
};

// DECOMP_FUNC(0x00230790, 252)
extern "C" u32 __h18_lift_00230790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00230790");
extern "C" u32 __h18_lift_00230790(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x860u));
    r1 = 0x407594u;
    sp = (sp) - (0x1cu);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_002307ec; }
    r2 = (r1) + (0x104u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = (r1) + (0x110u);
    r1 = _cfg_rd32((r1 + 0x118u));
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((sp + 0x14u), r1);
    { u32 _a = (sp + 0xcu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r1 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r1 = _cfg_rd8((r4 + 0x14u));
    if (Z) { goto L_00230800; }
    r5 = _cfg_rd8((sp + r0));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023084c; }
    goto L_0023086c;
L_002307ec:;
    r0 = _cfg_rd32(r1);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x864u));
    r5 = _cfg_rd8((sp + r0));
    goto L_00230878;
L_00230800:;
    r2 = (sp) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r5 = _cfg_rd8((r2 + r0));
    if (!Z) { goto L_00230830; }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_00230830; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00230878; }
L_00230830:;
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x86u; }
    if (Z) { goto L_00230878; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r5 = 0x87u; }
    goto L_00230878;
L_0023084c:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_0023086c; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00230878; }
L_0023086c:;
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x78u; }
L_00230878:;
    sp = (sp) + (0x1cu);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00253538, 252)
extern "C" u32 __h18_lift_00253538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253538");
extern "C" u32 __h18_lift_00253538(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0; _cfg_logic_f(r6, N, Z);
    sp = (sp) - (0xcu);
    r0 = 0x43e128u;
    r7 = 0x0u;
    r5 = _cfg_rd32(r0);
    _cfg_wr8((r5 + 0x21u), r7);
    if (Z) { goto L_002535a8; }
    r1 = 0x5au;
    r0 = (r5) + (0x15cu);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r4 = 0x0u;
L_00253568:;
    r0 = _cfg_rd8((r6 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002535b0; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5au, N, Z, C, V);
    if (N != V) { goto L_00253568; }
L_00253580:;
    r0 = 0x3u;
    r1 = (r5) + (0x15cu);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r5 + 0x1b8u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x3u;
    r0 = __h18_call_00296de0(r0, r1, r2, r3);
    r0 = 0x1eu;
    _cfg_wr32((r5 + 0x10u), r0);
L_002535a8:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_002535b0:;
    r2 = (r4) + (0x1u);
    r1 = r6;
    r0 = (r5) + (0x15cu);
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = 0x1u;
    (void)_cfg_sub_f(r4, 0x5bu, N, Z, C, V);
    _cfg_wr8((r5 + 0x21u), r0);
    if (Z || (N != V)) { _cfg_wr8((r5 + 0x22u), r7); }
    if (Z || (N != V)) { goto L_002535ec; }
    _cfg_wr8((r5 + 0x22u), r0);
    r0 = (r4) + ((r4 >> 31u));
    r0 = _cfg_asr32(r0, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
    r0 = ((r0 << 3u)) - (r0);
    r0 = (((r0 << 1u)) >= 32u ? 0u : ((r0) << (((r0 << 1u)) & 31u)));
    _cfg_wr32((r5 + 0x14u), r0);
L_002535ec:;
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r5) + (0xd0u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = (r5) + (0xd0u);
    /* nop */
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x14u));
    r2 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r5 + 0x18u), r0);
    r0 = (r0) + (r1);
    r0 = (r0) + (0x2au);
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    _cfg_wr32((r5 + 0x1cu), r0);
    if (Z) { r0 = 0x2u; }
    if (Z) { _cfg_wr32((r5 + 0x8u), r0); }
    goto L_00253580;
    return r0;
};

// DECOMP_FUNC(0x003ad5fc, 252)
extern "C" u32 __h18_lift_003ad5fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_003ad5fc");
extern "C" u32 __h18_lift_003ad5fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00289b4c(r0, r1, r2, r3);
    r0 = __h18_call_00289fc0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x1u;
    if (!Z) { goto L_003ad624; }
    _cfg_wr8((r5 + 0x1cu), r6);
    r0 = __h18_call_0028dc54(r0, r1, r2, r3);
    r0 = __h18_call_0028d974(r0, r1, r2, r3);
L_003ad624:;
    r0 = 0xdu;
    r0 = __h18_call_0022cb04(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x1du;
    if (Z) { _cfg_wr8((r5 + 0x1du), r6); }
    r0 = __h18_call_0022cb04(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ad674; }
    r0 = 0x1du;
    r0 = __h18_call_002c4e28(r0, r1, r2, r3);
    r4 = 0x0u;
L_003ad658:;
    r1 = r4;
    r0 = 0x1du;
    r0 = __h18_call_002c5ab8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003ad658; }
    _cfg_wr8((r5 + 0x1eu), r6);
L_003ad674:;
    /* nop/hint */
    r0 = __h18_call_0028c2a8(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0029a3c4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ea28(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r1 = (r5) + (0x400u);
    r2 = 0x0u;
    r1 = (r1) + (0x198u);
    r0 = (0x3ad6c0u) + (0x18u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r1 = (r5) + (0x400u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x0u;
    r1 = (r1) + (0x19cu);
    r0 = (0x3ad6d8u) + (0x10u);
    return __h18_call_00297704(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0013851c, 256)
extern "C" u32 __h18_lift_0013851c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0013851c");
extern "C" u32 __h18_lift_0013851c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r6 = 0x43da28u;
    r5 = _cfg_rd32((r6 + 0x4u));
L_0013852c:;
    r0 = ((r4 << 3u)) - (r4);
    r1 = 0x0u;
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x34u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd8((r0 + 0x494u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00138584; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_001385c4; }
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_001385e0; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_001385fc; }
    r1 = (r4) + (0x1fu);
    r0 = 0x12u;
    r0 = __h18_call_002aa2b0(r0, r1, r2, r3);
    r1 = (r5) + ((r4 << 1u));
    r1 = (r1) + (0x400u);
    _cfg_wr16((r1 + 0xacu), r0);
L_00138584:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0013852c; }
    r4 = 0x0u;
    r1 = (r5) + (0x400u);
    r0 = (r5) + (0x400u);
    _cfg_wr32((r5 + 0x4b8u), r4);
    r0 = (r0) + (0xbeu);
    _cfg_wr16((r1 + 0xbcu), r4);
    r0 = __h18_call_002ae2b4(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x4c6u), r4);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = 0x1u;
    _cfg_wr32((r0 + 0xcu), r4);
    r0 = (r0 + 0xcu);
    _cfg_wr32((r0 + 0x4u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001385c4:;
    r1 = 0x73u;
    r0 = 0x12u;
    r0 = __h18_call_002aa2b0(r0, r1, r2, r3);
    r1 = (r5) + ((r4 << 1u));
    r1 = (r1) + (0x400u);
    _cfg_wr16((r1 + 0xacu), r0);
    goto L_00138584;
L_001385e0:;
    r1 = 0x59u;
    r0 = 0x12u;
    r0 = __h18_call_002aa2b0(r0, r1, r2, r3);
    r1 = (r5) + ((r4 << 1u));
    r1 = (r1) + (0x400u);
    _cfg_wr16((r1 + 0xacu), r0);
    goto L_00138584;
L_001385fc:;
    r1 = 0x85u;
    r0 = 0x12u;
    r0 = __h18_call_002aa2b0(r0, r1, r2, r3);
    r1 = (r5) + ((r4 << 1u));
    r1 = (r1) + (0x400u);
    _cfg_wr16((r1 + 0xacu), r0);
    goto L_00138584;
    return r0;
};

// DECOMP_FUNC(0x00241c70, 256)
extern "C" u32 __h18_lift_00241c70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00241c70");
extern "C" u32 __h18_lift_00241c70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[1680];
    _cfg_zero_sp(sp_buf, 1680u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 1680));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43da90u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x610u);
    r4 = _cfg_rd32(r0);
    r0 = _cfg_rd8((r4 + 0xabu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00241ce8; }
    r0 = _cfg_rd8((r4 + 0xadu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00241cd8; }
    r0 = 0x50u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r4 + 0xacu));
    r1 = _cfg_rd8s((r4 + 0xadu));
    r4 = sp;
    r0 = r4;
    r0 = __h18_call_00257c84(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00241cd0; }
    r2 = _cfg_rd16((sp + 0x46u));
    r3 = r4;
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_0029dcd4(r0, r1, r2, r3);
L_00241cd0:;
    sp = (sp) + (0x610u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00241cd8:;
    sp = (sp) + (0x610u);
    r0 = 0x4fu;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_00241ce8:;
    /* nop */
    r0 = __h18_call_00263140(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8((r4 + 0x98u));
    if (Z) { goto L_00241d34; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00241d1c; }
    r0 = 0x4u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    sp = (sp) + (0x610u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00257bf0(r0, r1, r2, r3);
L_00241d1c:;
    r0 = 0x2u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    sp = (sp) + (0x610u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00257bf0(r0, r1, r2, r3);
L_00241d34:;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00241d54; }
    r0 = 0x3u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    sp = (sp) + (0x610u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00257bf0(r0, r1, r2, r3);
L_00241d54:;
    r0 = 0x1u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    sp = (sp) + (0x610u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00257bf0(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x002cee84, 256)
extern "C" u32 __h18_lift_002cee84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002cee84");
extern "C" u32 __h18_lift_002cee84(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r7 = r0;
    r8 = 0x43e2a8u;
    r2 = _cfg_rd32((r8 + 0x4u));
    r1 = (r2) + (0x88u);
L_002cee9c:;
    r0 = (r6) + ((r6 << 1u));
    r0 = (r0) + ((r6 << 4u));
    r0 = (r1) + ((r0 << 2u));
    r0 = (r0) + (0x24400u);
    r0 = (r0) + (0x38cu);
    r3 = _cfg_rd16((r0 + 0x34u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r0 + 0x48u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002ceed8; }
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0xcu, N, Z, C, V);
    if (N != V) { goto L_002cee9c; }
    r6 = 0xbu;
    goto L_002ceee4;
L_002ceed8:;
    (void)_cfg_add_f(r6, 0x1u, N, Z, C, V);
    if (Z) { r6 = 0xbu; }
    if (Z) { goto L_002ceef0; }
L_002ceee4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = r7; }
    if (Z) { goto L_002cef6c; }
L_002ceef0:;
    r4 = _cfg_sub_f(r6, 0x1u, N, Z, C, V);
    r5 = 0x0u;
    if (N) { goto L_002cef60; }
L_002ceefc:;
    (void)_cfg_sub_f(r4, 0xcu, N, Z, C, V);
    r0 = 0x0u;
    if (C) { goto L_002cef24; }
    r2 = _cfg_rd32((r8 + 0x4u));
    r0 = (r4) + ((r4 << 1u));
    r1 = (r0) + ((r4 << 4u));
    r0 = (r2) + (0x88u);
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0x24400u);
    r0 = (r0) + (0x38cu);
L_002cef24:;
    r1 = (r6) - (r5);
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    if (C) { goto L_002cef54; }
    r3 = _cfg_rd32((r8 + 0x4u));
    r2 = (r1) + ((r1 << 1u));
    r2 = (r2) + ((r1 << 4u));
    r1 = (r3) + (0x88u);
    r1 = (r1) + ((r2 << 2u));
    r1 = (r1) + (0x24400u);
    r1 = (r1) + (0x38cu);
    r2 = 0x4cu;
    r0 = __h18_call_002bd610(r0, r1, r2, r3);
L_002cef54:;
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    r5 = (r5) + (0x1u);
    if (!N) { goto L_002ceefc; }
L_002cef60:;
    r1 = _cfg_rd32((r8 + 0x4u));
    r0 = r7;
    r1 = (r1) + (0x88u);
L_002cef6c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = (r1) + (0x24400u);
    r1 = (r1) + (0x38cu);
    r2 = 0x4cu;
    return __h18_call_002bd610(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003c08d4, 256)
extern "C" u32 __h18_lift_003c08d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c08d4");
extern "C" u32 __h18_lift_003c08d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0x20u));
    r4 = r0;
    r0 = _cfg_rd32(r0);
    sp = (sp) - (0x80u);
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x2u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd8((r0 + 0x31u));
    r6 = 0x439b70u;
    r1 = 0x40182cu;
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0x30u)); }
    r2 = _cfg_rd32((r6 + (r0 << 2u)));
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = (r4) + (0x8u);
    r0 = sp;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x30u));
    r1 = 0x401810u;
    _cfg_wr32((r4 + 0xc8u), r0);
    r2 = _cfg_rd32((r6 + (r0 << 2u)));
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = (r4) + (0x14u);
    r0 = sp;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = 0x4017fcu;
    r2 = 0x0u;
    r1 = (r4) + (0xcu);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003db004(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x4342c8u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x760u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003c09a8; }
    r1 = _cfg_rd32(r4);
    r2 = 0x1u;
    r0 = __h18_call_00256b80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c09a8; }
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_00256b04(r0, r1, r2, r3);
L_003c09a8:;
    sp = (sp) + (0x80u);
    r1 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x1u;
    return __h18_call_00256ad8(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00156208, 260)
extern "C" u32 __h18_lift_00156208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00156208");
extern "C" u32 __h18_lift_00156208(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r1 = _cfg_rd16((r2 + 0x2u));
    r0 = (r0) + (r4);
    r5 = r2;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    _cfg_wr8((r0 + 0x6u), r1);
    r0 = __h18_call_002b5b38(r0, r1, r2, r3);
    r2 = r5;
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = r0;
    r3 = _cfg_rd16(r2);
    r12 = (r1) + ((r1 << 2u));
    r12 = (r12) + ((r1 << 3u));
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (!Z) { r3 = _cfg_rd16((r2 + 0x2u)); }
    r0 = (r0) + ((r12 << 2u));
    if (!Z) { _cfg_wr16((r0 + 0x2au), r3); }
    r3 = _cfg_rd16(r2);
    _cfg_logic_f((r3) & (0x4u), N, Z);
    if (Z) { goto L_001562cc; }
    r3 = _cfg_rd16((r2 + 0x6u));
    _cfg_wr16((r0 + 0x2eu), r3);
    r3 = _cfg_rd16((r2 + 0x1cu));
    _cfg_wr16((r0 + 0x44u), r3);
    r3 = _cfg_rd16((r2 + 0x1eu));
    _cfg_wr16((r0 + 0x46u), r3);
    r3 = _cfg_rd16((r2 + 0x20u));
    _cfg_wr16((r0 + 0x48u), r3);
    r3 = _cfg_rd16((r2 + 0x22u));
    _cfg_wr16((r0 + 0x4au), r3);
    r3 = _cfg_rd16((r2 + 0x24u));
    _cfg_wr16((r0 + 0x4cu), r3);
    r3 = _cfg_rd16((r2 + 0x26u));
    _cfg_wr16((r0 + 0x4eu), r3);
    r3 = _cfg_rd16((r2 + 0x28u));
    _cfg_wr16((r0 + 0x50u), r3);
    r3 = _cfg_rd16((r2 + 0x2au));
    _cfg_wr16((r0 + 0x52u), r3);
    r3 = _cfg_rd16((r2 + 0x2cu));
    _cfg_wr16((r0 + 0x54u), r3);
    r3 = _cfg_rd16((r2 + 0x2eu));
    _cfg_wr16((r0 + 0x56u), r3);
    r3 = _cfg_rd16((r2 + 0x30u));
    _cfg_wr16((r0 + 0x58u), r3);
    r3 = _cfg_rd16((r2 + 0x32u));
    _cfg_wr16((r0 + 0x5au), r3);
L_001562cc:;
    r3 = _cfg_rd16(r2);
    _cfg_logic_f((r3) & (0x2u), N, Z);
    if (Z) { goto L_00156300; }
    r3 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r0 + 0x30u), r3);
    r3 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r0 + 0x34u), r3);
    r3 = _cfg_rd32((r2 + 0x10u));
    _cfg_wr32((r0 + 0x38u), r3);
    r3 = _cfg_rd32((r2 + 0x14u));
    _cfg_wr32((r0 + 0x3cu), r3);
    r3 = _cfg_rd32((r2 + 0x18u));
    _cfg_wr32((r0 + 0x40u), r3);
L_00156300:;
    r0 = 0x4e6f64u;
    return __h18_call_0015354c(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00159f40, 260)
extern "C" u32 __h18_lift_00159f40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00159f40");
extern "C" u32 __h18_lift_00159f40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = 0x2u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r1 = 0x7fd8u;
    _cfg_wr8((r4 + 0x4u), r0);
    s[16] = 0x3f800000u;
    _cfg_wr32((r4 + 0x18u), r1);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x1cu), s[16]);
    _cfg_wr8((r4 + 0x5u), r0);
    _cfg_wr8((r4 + 0x7u), r0);
    r5 = r0;
    r1 = (r4) + (0xcu);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = r1;
    r0 = __h18_call_002a84bc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x64u), s[16]);
    _cfg_wr32((r4 + 0x20u), r5);
    r0 = s[16];
    _cfg_wr32((r4 + 0x24u), r5);
    _cfg_wr32((r4 + 0x28u), r5);
    _cfg_wr32((r4 + 0x2cu), r5);
    _cfg_wr32((r4 + 0x34u), r0);
    r0 = s[16];
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0x38u), r0);
    r0 = s[0];
    _cfg_wr32((r4 + 0x3cu), r0);
    r0 = s[0];
    _cfg_wr32((r4 + 0x40u), r0);
    r0 = s[0];
    _cfg_wr32((r4 + 0x44u), r0);
    r0 = s[0];
    _cfg_wr32((r4 + 0x48u), r0);
    r0 = s[0];
    _cfg_wr32((r4 + 0x4cu), r0);
    r0 = s[0];
    _cfg_wr32((r4 + 0x50u), r0);
    r0 = s[0];
    _cfg_wr32((r4 + 0x54u), r0);
    r0 = s[0];
    _cfg_wr32((r4 + 0x58u), r0);
    r0 = s[0];
    _cfg_wr32((r4 + 0x5cu), r0);
    r0 = s[0];
    _cfg_wr32((r4 + 0x60u), r0);
    _cfg_wr32((r4 + 0x30u), r5);
    r0 = _cfg_rd32((r4 + 0x68u));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0015d5f4(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003aba64, 260)
extern "C" u32 __h18_lift_003aba64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_003aba64");
extern "C" u32 __h18_lift_003aba64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00289b4c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x1cu), r0);
    r0 = __h18_call_00289fc0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x1u;
    if (!Z) { goto L_003aba94; }
    _cfg_wr8((r5 + 0x1cu), r6);
    r0 = __h18_call_0028dc54(r0, r1, r2, r3);
    r0 = __h18_call_0028d974(r0, r1, r2, r3);
L_003aba94:;
    r0 = 0xdu;
    r0 = __h18_call_0022cb04(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x1du;
    if (Z) { _cfg_wr8((r5 + 0x1du), r6); }
    r0 = __h18_call_0022cb04(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003abae4; }
    r0 = 0x1du;
    r0 = __h18_call_002c4e28(r0, r1, r2, r3);
    r4 = 0x0u;
L_003abac8:;
    r1 = r4;
    r0 = 0x1du;
    r0 = __h18_call_002c5ab8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003abac8; }
    _cfg_wr8((r5 + 0x1eu), r6);
L_003abae4:;
    /* nop/hint */
    r0 = __h18_call_0028c2a8(r0, r1, r2, r3);
    r0 = 0x8u;
    /* nop/hint */
    r0 = __h18_call_0029a3c4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029eb14(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ea28(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r1 = (r5) + (0x400u);
    r2 = 0x0u;
    r1 = (r1) + (0x198u);
    r0 = (0x3abb30u) + (0x18u);
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r1 = (r5) + (0x400u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = 0x0u;
    r1 = (r1) + (0x19cu);
    r0 = (0x3abb48u) + (0x10u);
    return __h18_call_00297704(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0012991c, 264)
extern "C" u32 __h18_lift_0012991c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0012991c");
extern "C" u32 __h18_lift_0012991c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r0 = 0x4e6c5cu;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r4 = 0x471a70u;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129948; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x4e6c5cu;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_00129948:;
    r5 = 0x1u;
    _cfg_wr8(r4, r5);
    r0 = _cfg_rd8((r4 + 0x3u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00129964; }
    r0 = __h18_call_002c1570(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x3u), r5);
L_00129964:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r6 = r0;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0x471a80u;
    r3 = 0x0u;
    r1 = r6;
    r0 = __h18_call_002c153c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = 0x40b5a4u;
    r2 = _cfg_rd8s((r4 + 0x2u));
    r1 = _cfg_rd32(r0);
    r0 = 0x471a84u;
    r0 = __h18_call_0013ae84(r0, r1, r2, r3);
    r0 = 0x431c40u;
    r2 = 0x0u;
    _cfg_wr32(r0, r2);
    r1 = (~(0x0u));
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32((r0 + 0x2cu), r2);
    _cfg_wr32((r0 + 0x30u), r2);
    _cfg_wr32((r0 + 0x34u), r2);
    _cfg_wr32((r0 + 0x38u), r2);
    _cfg_wr32((r0 + 0x3cu), r2);
    _cfg_wr32((r0 + 0x40u), r2);
    _cfg_wr32((r0 + 0x44u), r2);
    _cfg_wr8((r0 + 0x48u), r2);
    _cfg_wr32((r0 + 0x4cu), r2);
    _cfg_wr8((r0 + 0x50u), r2);
    _cfg_wr32((r0 + 0x58u), r2);
    _cfg_wr32((r0 + 0x5cu), r2);
    _cfg_wr32((r0 + 0x64u), r2);
    _cfg_wr32((r0 + 0x68u), r2);
    _cfg_wr32((r0 + 0x6cu), r2);
    _cfg_wr8((r0 + 0x70u), r5);
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = __h18_call_0013ab88(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x4e6c5cu;
    return __h18_call_002c3a24(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x001b3ca0, 264)
extern "C" u32 __h18_lift_001b3ca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001b3ca0");
extern "C" u32 __h18_lift_001b3ca0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4474f0u;
    r1 = 0x0u;
    r2 = (~(0x0u));
    s[3] = 0x42c80000u;
    r0 = _cfg_rd32((r0 + 0x4u));
    s[4] = 0x435c0000u;
    s[0] = 0x0u;
    s[5] = 0x442f0000u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xc4u), r1);
    _cfg_wr32((r0 + 0x208u), r2);
    _cfg_wr32((r0 + 0xc8u), s[3]);
    _cfg_wr32((r0 + 0x108u), s[4]);
    s[6] = 0x42280000u;
    _cfg_wr32((r0 + 0x148u), s[0]);
    _cfg_wr32((r0 + 0x188u), s[5]);
    _cfg_wr32((r0 + 0x1c8u), s[6]);
    s[1] = 0x3f800000u;
    _cfg_wr32((r0 + 0xacu), r1);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x98u), s[1]);
    _cfg_wr32((r0 + 0x20cu), s[0]);
    _cfg_wr32((r0 + 0x210u), s[0]);
    _cfg_wr32((r0 + 0x214u), s[0]);
    _cfg_wr32((r0 + 0x218u), s[0]);
    _cfg_wr8((r0 + 0x21cu), r1);
    _cfg_wr8((r0 + 0x2b0u), r1);
    _cfg_wr32((r0 + 0x294u), s[0]);
    _cfg_wr32((r0 + 0x298u), s[0]);
    _cfg_wr32((r0 + 0x29cu), s[0]);
    r2 = (r0) + (0x200u);
    _cfg_wr32((r0 + 0x2a0u), r1);
    _cfg_wr32((r0 + 0x2a4u), r1);
    _cfg_wr16((r2 + 0xa8u), r1);
    _cfg_wr16((r2 + 0xaau), r1);
    _cfg_wr16((r2 + 0xacu), r1);
    _cfg_wr16((r2 + 0xaeu), r1);
    s[2] = 0x42480000u;
    _cfg_wr32((r0 + 0x70u), s[0]);
    _cfg_wr32((r0 + 0x74u), s[2]);
    s[4] = 0x42200000u;
    _cfg_wr32((r0 + 0x78u), s[0]);
    _cfg_wr32((r0 + 0x64u), s[0]);
    _cfg_wr32((r0 + 0x7cu), s[4]);
    _cfg_wr32((r0 + 0x2bcu), s[0]);
    r2 = (r0) + (0x68u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    _cfg_wr8((r0 + 0xb0u), r1);
    _cfg_wr8((r0 + 0xb1u), r1);
    _cfg_wr16((r0 + 0xb2u), r1);
    _cfg_wr16((r0 + 0xb4u), r1);
    _cfg_wr32((r0 + 0xb8u), s[0]);
    r0 = (r0) + (0xbcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    return __h18_call_002df584(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00309770, 264)
extern "C" u32 __h18_lift_00309770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00309770");
extern "C" u32 __h18_lift_00309770(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00245bb8(r0, r1, r2, r3);
    r0 = __h18_call_002ae49c(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_00245bb8(r0, r1, r2, r3);
    r0 = __h18_call_002ae474(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002b737c(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r2 = 0x130cu;
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x120u);
    r2 = _cfg_rd32((r2 + r0));
    r1 = (r1) + ((r2 << 2u));
    r1 = (r1) + (0x1000u);
    r1 = _cfg_rd32((r1 + 0x1f4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00309828; }
    r1 = 0x11ecu;
    r0 = (r0) + (0x140u);
    r1 = _cfg_rd32((r1 + r0));
    r0 = (r0) + ((r1 << 2u));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x1f4u));
    r3 = ((r0) & 0xFFFFu);
    r1 = (r0 >> 16u);
    r0 = (r1) + ((r6 >> 16u));
    r2 = (r0) - (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = ((r6) & 0xFFFFu);
    if (N != V) { r2 = 0x0u; }
    if (N != V) { goto L_00309800; }
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (C) { r2 = (r5) - (0x1u); }
L_00309800:;
    r0 = (r3) + (r1);
    r1 = (r0) - (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_00309824; }
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (C) { r0 = (r4) - (0x1u); }
    if (!C) { r0 = (r0) - (0x1u); }
    r0 = (r0 << 16u);
L_00309824:;
    r0 = (r0) | (r2);
L_00309828:;
    r2 = 0x4729e0u;
    r1 = 0x4729e4u;
    r3 = 0xf0067u;
    r2 = _cfg_rd32(r2);
    r12 = _cfg_rd32(r1);
    _cfg_wr32((r2 + (r12 << 2u)), r0);
    r0 = _cfg_rd32(r1);
    r0 = (r2) + ((r0 << 2u));
    _cfg_wr32((r0 + 0x4u), r3);
    r0 = _cfg_rd32(r1);
    r0 = (r0) + (0x2u);
    _cfg_wr32(r1, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002b7354(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003a0e78, 264)
extern "C" u32 __h18_lift_003a0e78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a0e78");
extern "C" u32 __h18_lift_003a0e78(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = __h18_call_002a0dd4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a0e94; }
    r0 = __h18_call_002a0dd4(r0, r1, r2, r3);
    r0 = __h18_call_00297920(r0, r1, r2, r3);
L_003a0e94:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a0ee4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r7 = 0x0u;
    r8 = 0x12u;
    if (Z) { goto L_003a0f08; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003a0ee0; }
L_003a0eb8:;
    /* nop */
    r0 = __h18_call_002a0dd4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00294180(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a0ee0; }
L_003a0ed8:;
    _cfg_wr32((r4 + 0x4u), r8);
    r4 = (r4 + 0x4u);
    _cfg_wr32((r4 + 0x4u), r7);
L_003a0ee0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003a0ee4:;
    r1 = 0x1u;
    r0 = (r4) + (0x3a8u);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = 0x0u;
    r1 = 0x323232ffu;
    return __h18_call_0029f10c(r0, r1, r2, r3);
L_003a0f08:;
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x54u);
    r0 = r5;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r6;
    r0 = (r4) + (0x380u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a0ee0; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0xe00u);
    _cfg_wr32(r4, r0);
    r0 = __h18_call_002a0dd4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    if (!Z) { _cfg_wr32((r4 + 0x8u), r0); }
    if (Z) { goto L_003a0ed8; }
    goto L_003a0eb8;
    return r0;
};

// DECOMP_FUNC(0x001a13d8, 268)
extern "C" u32 __h18_lift_001a13d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001a13d8");
extern "C" u32 __h18_lift_001a13d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r1 = r2;
    r0 = 0x4c3b20u;
    r0 = __h18_call_00350de0(r0, r1, r2, r3);
    r0 = 0x4c3b20u;
    r1 = 0x0u;
    r0 = __h18_call_00350cd4(r0, r1, r2, r3);
    r0 = 0x4c3b20u;
    r1 = 0x0u;
    r0 = __h18_call_00350cc8(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x4c3b20u;
    r0 = __h18_call_00350824(r0, r1, r2, r3);
    r1 = 0x4c3a44u;
    r4 = r0;
    r2 = r0;
    r3 = 0x0u;
    r0 = (r1) + (0xcu);
    r0 = __h18_call_0034f27c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_002ad8a8(r0, r1, r2, r3); }
    r0 = 0x4c3b20u;
    r0 = _cfg_rd32((r0 + 0x548u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001a1480; }
    r0 = 0x4c3b20u;
    r0 = _cfg_rd32((r0 + 0x548u));
    r1 = r0;
    r0 = 0x4c3b20u;
    r0 = __h18_call_00350804(r0, r1, r2, r3);
    r1 = 0x10u;
    _cfg_wr32(sp, r1);
    r1 = 0x4c3a44u;
    r2 = r0;
    r3 = 0x1u;
    r0 = (r1) + (0xb4u);
    r0 = __h18_call_0034f698(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_002ad8a8(r0, r1, r2, r3); }
L_001a1480:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0xf4240u;
    r2 = _cfg_rd32((r4 + 0xcu));
    r3 = 0x0u;
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r1)); r0 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r0 = __h18_call_002b5b44(r0, r1, r2, r3);
    r5 = 0x44d020u;
    { u32 _a = (r5 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x4c3b20u;
    r1 = r4;
    r0 = __h18_call_003505bc(r0, r1, r2, r3);
    { u32 _a = (r5 + 0x8u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r2)); r12 = static_cast<u32>(_p); r4 = static_cast<u32>(_p >> 32); }
    r1 = r4 + (r1 * r2);
    _cfg_wr32((r5 + 0x8u), r12);
    r5 = (r5 + 0x8u);
    r0 = r1 + (r0 * r3);
    _cfg_wr32((r5 + 0x4u), r0);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x4c3b20u;
    return __h18_call_0034fdd8(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0024beac, 272)
// DECOMP_FUNC(0x0024beac, 132)
extern "C" u32 __h18_lift_0024beac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0024beac");
extern "C" u32 __h18_lift_0024beac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024befc; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0024bf04; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_0024bf24; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_0024bef4; }
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (Z) { goto L_0024bf0c; }
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (Z) { goto L_0024bf14; }
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (Z) { goto L_0024bf1c; }
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (Z) { goto L_0024bf24; }
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (!Z) { goto L_0024bf2c; }
L_0024bef4:;
    r1 = (0x24befcu) + (0x34u);
    return __h18_call_002be7f4(r0, r1, r2, r3);
L_0024befc:;
    r1 = (0x24bf04u) + (0x44u);
    return __h18_call_002be7f4(r0, r1, r2, r3);
L_0024bf04:;
    r1 = (0x24bf0cu) + (0x4cu);
    return __h18_call_002be7f4(r0, r1, r2, r3);
L_0024bf0c:;
    r1 = (0x24bf14u) + (0x5cu);
    return __h18_call_002be7f4(r0, r1, r2, r3);
L_0024bf14:;
    r1 = (0x24bf1cu) + (0x60u);
    return __h18_call_002be7f4(r0, r1, r2, r3);
L_0024bf1c:;
    r1 = (0x24bf24u) + (0x6cu);
    return __h18_call_002be7f4(r0, r1, r2, r3);
L_0024bf24:;
    r1 = (0x24bf2cu) + (0x80u);
    return __h18_call_002be7f4(r0, r1, r2, r3);
L_0024bf2c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011cc34, 276)
extern "C" u32 __h18_lift_0011cc34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011cc34");
extern "C" u32 __h18_lift_0011cc34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = r0;
    r0 = 0x4e6f14u;
    return __h18_call_00128e44(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0020d54c, 276)
extern "C" u32 __h18_lift_0020d54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020d54c");
extern "C" u32 __h18_lift_0020d54c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r2 = 0x7u;
    r0 = 0x447a78u;
    r7 = 0x49f91cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r5 = _cfg_rd32(r0);
    r0 = (r7) + (0x2c8u);
    r4 = (r5) + (0xc000u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0xc70u);
    r0 = __h18_call_0025be50(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r6 = 0x0u;
    r8 = 0x1u;
    s[16] = 0x0u;
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r6);
    _cfg_wr8(r4, r8);
    _cfg_wr8((r4 + 0x1u), r6);
    _cfg_wr8((r4 + 0x2u), r6);
    _cfg_wr32((r4 + 0x4u), r6);
    _cfg_wr32((r4 + 0x8u), r6);
    _cfg_wr32((r4 + 0xcu), s[16]);
    _cfg_wr32((r4 + 0x10u), s[16]);
    _cfg_wr32((r4 + 0x14u), s[16]);
    _cfg_wr32((r4 + 0x18u), s[16]);
    r0 = r4;
    _cfg_wr32((r4 + 0x1cu), r6);
    r0 = __h18_call_002533fc(r0, r1, r2, r3);
    r7 = (r7) + (0x2d0u);
    r4 = (r5) + (0xcc00u);
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x94u);
    r2 = 0x7u;
    r0 = __h18_call_0025be50(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r6);
    _cfg_wr8(r4, r8);
    _cfg_wr8((r4 + 0x1u), r6);
    _cfg_wr8((r4 + 0x2u), r6);
    _cfg_wr32((r4 + 0x4u), r6);
    _cfg_wr32((r4 + 0x8u), r6);
    _cfg_wr32((r4 + 0xcu), s[16]);
    _cfg_wr32((r4 + 0x10u), s[16]);
    _cfg_wr32((r4 + 0x14u), s[16]);
    _cfg_wr32((r4 + 0x18u), s[16]);
    _cfg_wr32((r4 + 0x1cu), r6);
    r0 = r4;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002533fc(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0024c62c, 276)
extern "C" u32 __h18_lift_0024c62c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024c62c");
extern "C" u32 __h18_lift_0024c62c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = 0x0u;
    _cfg_vcmp_f(s[1], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { _cfg_vcmp_f(s[0], s[16], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { s[0] = s[16]; }
    if (Z) { goto L_0024c69c; }
    _cfg_vcmp_f(s[1], s[16], N, Z, C, V);
    s[4] = 0x42800000u;
    s[5] = 0xc2800000u;
    s[2] = _cfg_u32((-_cfg_f32(s[0])));
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_0024c6d4; }
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_0024c6a4; }
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { s[3] = s[1]; }
    if (N == V) { s[1] = s[0]; }
    if (N != V) { s[3] = s[0]; }
    if (N != V) { s[16] = s[4]; }
    if (N == V) { goto L_0024c6c0; }
L_0024c690:;
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[3]));
    r0 = __h18_call_00237a94(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[0]));
L_0024c69c:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0024c6a4:;
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { s[3] = s[1]; }
    if (N == V) { s[1] = s[2]; }
    if (N != V) { s[3] = s[2]; }
    if (N != V) { s[16] = s[5]; }
    if (N == V) { goto L_0024c690; }
L_0024c6c0:;
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[3]));
    r0 = __h18_call_00237a94(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0024c6d4:;
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_0024c708; }
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { s[3] = s[1]; }
    if (N == V) { s[1] = s[0]; }
    if (N != V) { s[3] = s[0]; }
    if (N != V) { s[16] = s[4]; }
    if (N == V) { s[16] = 0x43000000u; }
    if (N == V) { goto L_0024c690; }
    goto L_0024c6c0;
L_0024c708:;
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { s[3] = s[1]; }
    if (N == V) { s[1] = s[2]; }
    if (N != V) { s[3] = s[2]; }
    if (N != V) { s[16] = s[5]; }
    if (N == V) { s[16] = 0xc3000000u; }
    if (N == V) { goto L_0024c6c0; }
    goto L_0024c690;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
};

// DECOMP_FUNC(0x0024eed4, 276)
extern "C" u32 __h18_lift_0024eed4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0024eed4");
extern "C" u32 __h18_lift_0024eed4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r6 = 0x2u;
    r0 = 0x43dfc0u;
    r4 = _cfg_rd32(r0);
    r7 = (r4) + ((r1 << 2u));
    r0 = _cfg_rd32((r7 + 0x630u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { goto L_0024ef80; }
    r1 = _cfg_rd32((r4 + 0x630u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x630u), r0); }
    r1 = _cfg_rd32((r4 + 0x634u));
    if (Z) { r6 = 0x3u; }
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x634u), r0); }
    r1 = _cfg_rd32((r4 + 0x638u));
    if (Z) { r6 = 0x3u; }
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x638u), r0); }
    r1 = _cfg_rd32((r4 + 0x63cu));
    if (Z) { r6 = 0x3u; }
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x63cu), r0); }
    r0 = _cfg_rd32((r7 + 0x630u));
    if (Z) { r6 = 0x3u; }
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024ef7c; }
    r0 = (r4) + (0x400u);
    r3 = _cfg_rd32((r7 + 0x630u));
    s[2] = _cfg_rd32((r0 + 0x1d8u));
    r0 = (r4) + (0x650u);
    r1 = _cfg_rd32((r4 + 0x5e0u));
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = r3;
    r2 = s[2];
    r0 = __h18_call_00138878(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (!Z) { r6 = 0x1u; }
L_0024ef7c:;
    _cfg_wr32((r7 + 0x630u), r5);
L_0024ef80:;
    r0 = 0x0u;
L_0024ef84:;
    r1 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r1 + 0x608u));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { goto L_0024efc0; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (N != V) { goto L_0024ef84; }
    r0 = 0x0u;
L_0024efa4:;
    r1 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r1 + 0x608u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0024efd8; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (N != V) { goto L_0024efa4; }
L_0024efc0:;
    r0 = _cfg_rd32((r4 + 0x5ecu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = r6; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0024efd8:;
    r0 = (r4) + ((r0 << 2u));
    _cfg_wr32((r0 + 0x608u), r5);
    goto L_0024efc0;
    return r0;
};

// DECOMP_FUNC(0x002bdc08, 276)
extern "C" u32 __h18_lift_002bdc08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bdc08");
extern "C" u32 __h18_lift_002bdc08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x8bu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_002bdd04; }
    r0 = _cfg_rd8((r4 + 0x85u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0x86u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002bdd04; }
    r0 = _cfg_rd32((r4 + 0x70u));
    r2 = _cfg_rd32((r4 + 0x6cu));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N == V) { s[0] = _cfg_rd32((r4 + 0x68u)); }
    if (N == V) { goto L_002bdc70; }
    s[1] = r0;
    s[3] = _cfg_rd32((r4 + 0x68u));
    s[0] = _cfg_rd32((r4 + 0x64u));
    s[2] = r2;
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
L_002bdc70:;
    s[1] = r1;
    if (N == V) { s[2] = _cfg_rd32((r4 + 0x68u)); }
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = 0x0u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    if (N == V) { goto L_002bdcb4; }
    s[3] = r0;
    s[5] = _cfg_rd32((r4 + 0x68u));
    s[2] = _cfg_rd32((r4 + 0x64u));
    s[4] = r2;
    s[5] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    s[4] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[2]));
L_002bdcb4:;
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x64u), s[2]);
    _cfg_wr32((r4 + 0x68u), s[1]);
    _cfg_wr32((r4 + 0x6cu), s[0]);
    _cfg_wr32((r4 + 0x70u), r5);
    _cfg_wr8((r4 + 0x98u), r5);
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = r4; }
    if (!Z) { r0 = __h18_call_0014bd7c(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x24u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x87u), r5);
    _cfg_wr8((r4 + 0x8bu), r5);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x8cu), r5);
    _cfg_wr8((r4 + 0x88u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002bdd04:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x10u));
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00311618, 276)
extern "C" u32 __h18_lift_00311618(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00311618");
extern "C" u32 __h18_lift_00311618(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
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
    r7 = r0;
    r9 = 0x43dd50u;
    r0 = 0x97eu;
    r5 = _cfg_rd32(r9);
    _cfg_wr16((r0 + r5), r7);
    r0 = r7;
    r0 = __h18_call_00299224(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r5) + (0x400u); }
    if (!Z) { r6 = (r5) + (0x400u); }
    if (!Z) { r8 = (r8) + (0x1fcu); }
    if (!Z) { r6 = (r6) + (0x2c4u); }
    _cfg_wr8((r5 + 0x5c4u), r0);
    r1 = 0x1u;
    if (Z) { r8 = (r5) + (0x660u); }
    if (Z) { r6 = (r5) + (0x700u); }
    if (Z) { r6 = (r6) + (0x8au); }
    r4 = 0x0u;
    r0 = r8;
    _cfg_wr8((r5 + 0x5f2u), r1);
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003116b8; }
L_00311678:;
    r0 = (r6) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_003116a0; }
    r1 = r4;
    r0 = r8;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003116b8;
L_003116a0:;
    r4 = (r4) + (0x1u);
    r0 = r8;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop */
    if (!Z && (N == V)) { goto L_00311678; }
L_003116b8:;
    /* nop */
    r0 = __h18_call_002509d8(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r7;
    r0 = __h18_call_002900b0(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = (r5) + (0x34u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = (r5) + (0x400u);
    r2 = 0x0u;
    r1 = 0x2u;
    r0 = (r0) + (0x94u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    r1 = 0x17u;
    r2 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r0 + 0x8u), r2);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = (r0 + 0x4u);
    r2 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r2);
    r0 = 0x1au;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    r0 = 0x100025cu;
    return __h18_call_002bf9e8(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003a2a68, 276)
extern "C" u32 __h18_lift_003a2a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a2a68");
extern "C" u32 __h18_lift_003a2a68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = __h18_call_0022fd54(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_0022fcf8(r0, r1, r2, r3);
    r0 = __h18_call_0022fcc8(r0, r1, r2, r3);
    r7 = 0x44e020u;
    r5 = (r4) + (0x800u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = (r5) + (0x64u);
    if (!Z) { goto L_003a2abc; }
    r6 = (r4) + (0x10000u);
    r6 = (r6) + (0x5d00u);
    r0 = _cfg_rd16s((r6 + 0x4cu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_003a2abc; }
    r0 = __h18_call_0022fc98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a2b2c; }
    goto L_003a2ae0;
L_003a2abc:;
    r0 = _cfg_rd32((r4 + 0x864u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r7 + (r0 << 3u)));
    _cfg_wr32(r5, r0);
    r0 = r4;
    r0 = __h18_call_0022fe4c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    /* nop/hint */
    return __h18_call_0022fc8c(r0, r1, r2, r3);
L_003a2ae0:;
    r0 = _cfg_rd16s((r6 + 0x4eu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a2b2c; }
    r0 = __h18_call_00276550(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a2b54; }
    r1 = 0x1u;
    r0 = (r4) + (0x3a8u);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002329dc(r0, r1, r2, r3);
    r0 = 0x11u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_003a2b28:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003a2b2c:;
    r0 = _cfg_rd32((r4 + 0x864u));
    r1 = 0x1u;
    r0 = (r7) + ((r0 << 3u));
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r5, r0);
    r0 = r4;
    r0 = __h18_call_0022fe4c(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    /* nop/hint */
    return __h18_call_0022fc8c(r0, r1, r2, r3);
L_003a2b54:;
    /* nop/hint */
    r0 = __h18_call_00256750(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a2b28; }
    r0 = __h18_call_00232a48(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0022fbc0(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003a90ec, 276)
extern "C" u32 __h18_lift_003a90ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a90ec");
extern "C" u32 __h18_lift_003a90ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0xfcu);
    sp = (sp) - (0x48u);
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002b9220(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r6;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = r5;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a91b4; }
    r0 = __h18_call_00231318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a91b4; }
    r0 = 0x0u;
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x2u;
    { u32 _a = (r4 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = r1;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x5a4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a91bc; }
    r4 = (r4) + (0xa400u);
    r4 = (r4) + (0x1b4u);
    r5 = 0x4022bcu;
    r1 = _cfg_rd32(r4);
    r0 = (sp) + (0x40u);
    r0 = __h18_call_0022cc38(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    r0 = 0x43d990u;
    r1 = 0x4022c4u;
    if (Z) { r2 = r5; }
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = 0x323232ffu;
    r0 = sp;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
L_003a91b4:;
    sp = (sp) + (0x48u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003a91bc:;
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x1a8u);
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r5) + ((r0 << 5u));
    r3 = 0x0u;
    r0 = _cfg_rd16((r0 + 0x4u));
    sp = (sp) + (0x48u);
    r1 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = ((r0) & 0xFFFFu);
    r0 = r3;
    return __h18_call_0029dcd4(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0011f7d8, 280)
extern "C" u32 __h18_lift_0011f7d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011f7d8");
extern "C" u32 __h18_lift_0011f7d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r4 = r1;
    r0 = _cfg_rd32(r0);
    sp = (sp) - (0x40u);
    r2 = 0x20u;
    r1 = 0x50u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = _cfg_rd32(r4);
    r3 = r4;
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, 0x20000004u, N, Z, C, V);
    if (Z) { goto L_0011f8d0; }
L_0011f814:;
    r2 = 0x40b794u;
    lr = (sp) + (0x20u);
    r12 = 0xf0u;
    r4 = 0x8058u;
    r6 = (r12) + (0x8800u);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    }
    r2 = 0x190u;
    r7 = 0x20000u;
    r8 = 0x30000u;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = (sp) + (0xcu);
    _cfg_wr16((sp + 0x8u), r4);
    _cfg_wr16((sp + 0xau), r6);
    _cfg_wr32((sp + 0x14u), r1);
    _cfg_wr32((sp + 0x18u), r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r12 = (sp) + (0x20u);
    _cfg_wr8((sp + 0x1cu), r1);
    r2 = _cfg_rd32((r3 + 0x1cu));
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32((r3 + 0x18u));
    _cfg_wr32((sp + 0x4u), r2);
    r2 = _cfg_rd32((r3 + 0x34u));
    r2 = (r12) + ((r2 << 1u));
    r2 = _cfg_rd16(r2);
    _cfg_wr16((sp + 0x8u), r2);
    r2 = _cfg_rd32((r3 + 0x30u));
    _cfg_wr16((sp + 0xau), r1);
    _cfg_wr32((sp + 0x10u), r1);
    r2 = (r2) & ~(0x3000000u);
    _cfg_wr32((sp + 0xcu), r2);
    r1 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r1, 0x20000009u, N, Z, C, V);
    if (!Z) { r1 = (r1) - (0x10u); }
    if (!Z) { r1 = _cfg_sub_f(r1, 0x20000001u, N, Z, C, V); }
    if (Z) { goto L_0011f8b4; }
    (void)_cfg_sub_f(r1, 0x10u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (Z) { _cfg_wr8((sp + 0x1cu), r1); }
L_0011f8b4:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011f8c8; }
    r2 = sp;
    r1 = r5;
    r0 = __h18_call_0012c54c(r0, r1, r2, r3);
L_0011f8c8:;
    sp = (sp) + (0x40u);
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
L_0011f8d0:;
    r2 = _cfg_rd32((r4 + 0x1cu));
    r3 = (r4) + (0x1cu);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r3) + (r2); }
    if (Z) { r3 = r1; }
    goto L_0011f814;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
};

// DECOMP_FUNC(0x001e32f0, 280)
extern "C" u32 __h18_lift_001e32f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001e32f0");
extern "C" u32 __h18_lift_001e32f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x2840u;
    r5 = 0x0u;
    r8 = 0x447e40u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32((r1 + r0));
    r2 = (r1) + ((r1 << 5u));
    r1 = (r2) + ((r1 << 7u));
    r6 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((r6 + 0x280u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001e33c4; }
    r9 = (~(0x1u));
    s[16] = 0x0u;
    s[17] = 0x3f800000u;
L_001e3330:;
    r0 = (r5) + ((r5 << 2u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = (r6) + ((r0 << 3u));
    if (Z) { goto L_001e33e0; }
    r1 = _cfg_rd32(r4);
    r7 = (r4) - (0x28u);
    r0 = (r1) | (0x1u);
    _cfg_wr32(r4, r0);
    r0 = (r4) - (0x24u);
    s[5] = _cfg_rd32((r4 - 0x1cu));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    r0 = (r4) + (0x4u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    r7 = (r7) + (0x4u);
    r0 = (r4) + (0x4u);
    /* vmrs apsr_nzcv, fpscr */
    { u32 _b = r7;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    if (!Z && (N == V)) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[6]));
    if (Z) { goto L_001e33ac; }
    s[4] = _cfg_u32(_cfg_f32(s[17]) / _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
L_001e33ac:;
    r4 = (r4) + (0x10u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
L_001e33b4:;
    r5 = (r5) + (0x1u);
    r0 = _cfg_rd32((r6 + 0x280u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001e3330; }
L_001e33c4:;
    r0 = _cfg_rd32(r8);
    r0 = (r0) + (0x2840u);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r0, r1);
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
L_001e33e0:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) | (r9);
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x10u), s[16]);
    _cfg_wr32((r4 + 0x14u), s[16]);
    _cfg_wr32((r4 + 0x18u), s[16]);
    goto L_001e33b4;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
};

// DECOMP_FUNC(0x0022dd28, 280)
extern "C" u32 __h18_lift_0022dd28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("script_vm_func_0022dd28");
extern "C" u32 __h18_lift_0022dd28(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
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
    r4 = r0;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r10 = r1;
    s[1] = 0x3b800000u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd32((sp + 0x30u));
    r0 = (0x100u) - (r0);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    if (Z) { goto L_0022de08; }
    r1 = (r2) + (0x400u);
    r1 = (r1) + (0x2fu);
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002bf6c8(r0, r1, r2, r3);
    r5 = 0x498u;
    r6 = 0x3u;
    r7 = (~(0x0u));
L_0022dd74:;
    r8 = _cfg_rd16s((r0 + 0x8u));
    r9 = _cfg_rd16s((r0 + 0xau));
    r0 = ((r10) & 0xFFFFu);
    r1 = 0x0u;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r11 = r0;
    r1 = 0x2u;
    r0 = __h18_call_002335c0(r0, r1, r2, r3);
    r10 = r0;
    r1 = r5;
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002bf6c8(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    r3 = _cfg_rd16s((r1 + 0x8u));
    r1 = _cfg_rd16s((r1 + 0xau));
    r2 = (r10) + ((r10 >> 31u));
    r0 = _cfg_rd16s(r0);
    r12 = (r1) + (r9);
    s[0] = r12;
    s[2] = s[16];
    r0 = (r0) + ((r0 >> 31u));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r8) + (_cfg_asr32(r0, 1u));
    r0 = (r0) + (r3);
    r0 = (r0) - (_cfg_asr32(r2, 1u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r0;
    r3 = r11;
    r2 = r7;
    r1 = r6;
    r0 = (r4) + (0xc8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    r12 = _cfg_rd32(sp + 32u);
    lr = _cfg_rd32(sp + 36u);
    sp += 40u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[4] = 0x3f800000u;
    s[3] = 0x0u;
    return __h18_call_002be744(r0, r1, r2, r3);
L_0022de08:;
    r1 = (r2) + (0x400u);
    r1 = (r1) + (0xeu);
    r0 = (r4) + (0xc8u);
    r0 = __h18_call_002bf6c8(r0, r1, r2, r3);
    r5 = 0x48au;
    r7 = 0x7a4c00ffu;
    r6 = 0x2u;
    goto L_0022dd74;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
};

// DECOMP_FUNC(0x00227ca8, 284)
extern "C" u32 __h18_lift_00227ca8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00227ca8");
extern "C" u32 __h18_lift_00227ca8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    (void)_cfg_sub_f(r2, 0xfu, N, Z, C, V);
    r7 = r1;
    r5 = _cfg_rd32((r0 + 0x20u));
    r0 = 0x7e38u;
    r1 = 0x7u;
    r8 = r3;
    r4 = (~(0x0u));
    r6 = r5;
    _cfg_wr32((r0 + r5), r1);
    if (!C) { switch (r2) { case 0u: goto L_00227da0; case 1u: goto L_00227d18; case 2u: goto L_00227d18; case 3u: goto L_00227d18; case 4u: goto L_00227d20; case 5u: goto L_00227d28; case 6u: goto L_00227d30; case 7u: goto L_00227d38; case 8u: goto L_00227d40; case 9u: goto L_00227da0; case 10u: goto L_00227da0; case 11u: goto L_00227da0; case 12u: goto L_00227da0; case 13u: goto L_00227da0; case 14u: goto L_00227d48; default: break; } }
    goto L_00227da0;
L_00227d18:;
    r4 = 0x1u;
    goto L_00227da0;
L_00227d20:;
    r4 = 0x9u;
    goto L_00227da0;
L_00227d28:;
    r4 = 0x8u;
    goto L_00227da0;
L_00227d30:;
    r4 = 0x5u;
    goto L_00227da0;
L_00227d38:;
    r4 = 0x3u;
    goto L_00227da0;
L_00227d40:;
    r4 = 0x7u;
    goto L_00227da0;
L_00227d48:;
    r4 = 0xbu;
    r0 = (r6) + (0x8u);
    r0 = __h18_call_0028c124(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00227d88; }
    r0 = (r6) + (0x2200u);
    r0 = __h18_call_0028c0ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00227d88; }
    r0 = (r6) + (0x8u);
    r0 = __h18_call_0028c0b8(r0, r1, r2, r3);
    r0 = (r6) + (0x2200u);
    /* nop/hint */
    r0 = __h18_call_0028c0a8(r0, r1, r2, r3);
L_00227d88:;
    r0 = (r5) + (0x2000u);
    r0 = (r0) + (0x460u);
    r0 = __h18_call_0020610c(r0, r1, r2, r3);
    r0 = 0x7e38u;
    r1 = 0xbu;
    _cfg_wr32((r0 + r5), r1);
L_00227da0:;
    r3 = r8;
    r2 = r4;
    r1 = r7;
    r0 = (r5) + (0x2000u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = (r0) + (0x460u);
    return __h18_call_002981b8(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0036e9d8, 284)
extern "C" u32 __h18_lift_0036e9d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0036e9d8");
extern "C" u32 __h18_lift_0036e9d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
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
    r4 = r1;
    r7 = r0;
    r0 = (r2 >> 16u);
    r12 = 0x2010000u;
    r3 = 0x44e330u;
    r0 = (r0 << 16u);
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    r2 = (r0) - (r12);
    r9 = 0x102u;
    r5 = _cfg_rd32((r1 + 0x14u));
    r12 = _cfg_rd32(r3);
    r8 = 0x0u;
    if (Z) { goto L_0036eac8; }
    if (N == V) { goto L_0036ea74; }
    r0 = (r0) + (0xff000000u);
    r0 = _cfg_sub_f(r0, 0x10000u, N, Z, C, V);
    if (!Z) { goto L_0036ea70; }
    r3 = r5;
    r2 = r7;
    r1 = r9;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x18u));
    r6 = r0;
    r0 = (r4) + (0x18u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r1) + (r0); }
    r1 = r8;
    r2 = r5;
    r0 = r6;
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_002c25f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x1cu), r6);
    r4 = (r4 + 0x1cu);
    r0 = 0x10000u;
    _cfg_wr32((r4 + 0x4u), r0);
L_0036ea70:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0036ea74:;
    (void)_cfg_sub_f(r2, 0x10000u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x20000u, N, Z, C, V); }
    if (!Z) { goto L_0036ea70; }
    r6 = (r0) & (0x30000u);
    r3 = r5;
    r2 = r7;
    r1 = r9;
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x18u));
    r7 = r0;
    r0 = (r4) + (0x18u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r1) + (r0); }
    r0 = r8;
    r2 = r5;
    r1 = r7;
    r0 = __h18_call_002a69b0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x1cu), r7);
    r4 = (r4 + 0x1cu);
    _cfg_wr32((r4 + 0x4u), r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0036eac8:;
    r0 = _cfg_rd32((r1 + 0x18u));
    r4 = (r1) + (0x18u);
    r1 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r0) + (r4); }
    r0 = r8;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_002c25f0(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003de984, 284)
extern "C" u32 __h18_lift_003de984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003de984");
extern "C" u32 __h18_lift_003de984(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r5 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r9 = 0x4c4c4cffu;
    r8 = 0x434290u;
    r6 = (r0) + (0x1c00u);
    r7 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r5)));
    r4 = 0x4u;
    r10 = 0x21u;
    r11 = 0x22u;
    r6 = (r6) + (0x298u);
L_003de9b8:;
    r1 = (r4) + ((r4 << 2u));
    r0 = _cfg_rd32(r6);
    r1 = (r1) + ((r4 << 6u));
    r5 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((r5 + 0x50u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x2u), N, Z); }
    if (!Z) { _cfg_logic_f((r0) & (0x10000u), N, Z); }
    if (Z) { goto L_003dea34; }
    r0 = _cfg_rd32((r5 + 0x64u));
    r3 = _cfg_rd32((sp + 0x14u));
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x18u));
    if (!Z) { goto L_003dea54; }
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r8);
    s[16] = _cfg_rd32((r5 + 0x68u));
    r2 = 0x0u;
    r1 = r7;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x5u));
    r1 = (r1) | (0x4u);
    _cfg_wr8((r0 + 0x5u), r1);
    _cfg_wr32((r0 + 0x14u), r5);
    _cfg_wr8((r0 + 0x4u), r10);
    r1 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr32((r0 + 0x4cu), s[16]);
L_003dea28:;
    r0 = _cfg_rd32((r5 + 0x50u));
    r0 = (r0) & ~(0x10000u);
    _cfg_wr32((r5 + 0x50u), r0);
L_003dea34:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x36u, N, Z, C, V);
    if (N != V) { goto L_003de9b8; }
    sp = (sp) + (0x8u);
    r0 = 0x1u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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
    return r0;
L_003dea54:;
    _cfg_wr32((sp + 0x4u), r0);
    r0 = 0xffu;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = r7;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x5u));
    r1 = (r1) | (0x4u);
    _cfg_wr8((r0 + 0x5u), r1);
    _cfg_wr32((r0 + 0x14u), r5);
    _cfg_wr8((r0 + 0x4u), r11);
    r1 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r0 + 0x28u), r1);
    r1 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x4cu), r1);
    goto L_003dea28;
    return r0;
};

// DECOMP_FUNC(0x00142ad0, 288)
extern "C" u32 __h18_lift_00142ad0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("battle_func_00142ad0");
extern "C" u32 __h18_lift_00142ad0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x1cu));
    r12 = 0x8057u;
    lr = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    r5 = (r0) - (r12);
    if (Z) { r0 = 0x3u; }
    if (Z) { goto L_00142b34; }
    if (N == V) { goto L_00142b18; }
    r0 = (r0) - (0x8000u);
    r0 = _cfg_sub_f(r0, 0x51u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_00142b34; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x4u; }
    if (Z) { goto L_00142b34; }
L_00142b14:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00142b18:;
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00142b34; }
    r0 = (r5) - (0xd00u);
    r0 = _cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (!Z) { goto L_00142b14; }
L_00142b34:;
    r12 = _cfg_rd32((r4 + 0x20u));
    r6 = _cfg_rd32((r4 + 0x18u));
    r5 = 0x3u;
    r7 = 0x38u;
    r12 = ((r12 << 3u)) - (r12);
    r0 = (r7) & ((r0 << 3u));
    r12 = (r6) + ((r12 << 2u));
    r6 = (r12) + (0x4u);
    _cfg_wr8(r12, r5);
    r5 = _cfg_rd32((r12 + 0x14u));
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr16((r12 + 0x10u), r3);
    r1 = _cfg_rd32((r12 + 0x10u));
    r2 = (r5) & ~(0x38u);
    r0 = (r0) | (r2);
    _cfg_wr16((r12 + 0xcu), r1);
    _cfg_wr16((r12 + 0x12u), lr);
    r1 = _cfg_rd32((r12 + 0x10u));
    r2 = (r0) & ~(0x7u);
    r0 = (r0 << 26u);
    r0 = (r2) | ((r0 >> 29u));
    r0 = (r0) & ~(0x7c0u);
    r1 = (r1 >> 16u);
    r0 = (r0) | (0x900u);
    _cfg_wr16((r12 + 0xeu), r1);
    _cfg_wr32((r12 + 0x14u), r0);
    r0 = __h18_call_0013af78(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x20u));
    r0 = 0x4c6290u;
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x20u), r1);
    r1 = _cfg_rd32((r0 + 0xa0u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { goto L_00142be0; }
    r1 = _cfg_rd8((r0 + 0x12u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00142be0; }
    r1 = _cfg_rd8((r0 + 0x11u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00142be0; }
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x11u), r1);
    r0 = __h18_call_002ba5f8(r0, r1, r2, r3);
L_00142be0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0013af88(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00202e38, 288)
extern "C" u32 __h18_lift_00202e38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00202e38");
extern "C" u32 __h18_lift_00202e38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x44de28u;
    r5 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r5 + 0x360u));
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    r7 = 0x0u;
    _cfg_wr32((r5 + 0x360u), r7);
    r0 = _cfg_rd8((r5 + 0x37au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00202e68; }
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
L_00202e68:;
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    r6 = _cfg_rd32((r4 + 0x4u));
    r4 = 0x0u;
L_00202e7c:;
    r1 = r4;
    r0 = 0x36u;
    r0 = __h18_call_002107c4(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xau, N, Z, C, V);
    if (!C) { goto L_00202e7c; }
    r0 = 0x3du;
    r0 = __h18_call_002a497c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00289984(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x248u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00202ebc; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x248u), r7);
L_00202ebc:;
    r0 = _cfg_rd32((r6 + 0x240u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00202ed0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x240u), r7);
L_00202ed0:;
    r0 = _cfg_rd32((r6 + 0x244u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00202ee4; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x244u), r7);
L_00202ee4:;
    r0 = 0x0u;
    r0 = __h18_call_0029a3c4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00292eb0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002972e8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x350u));
    r1 = 0x1u;
    _cfg_wr8((r5 + 0x4u), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00202f20; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x350u), r7);
L_00202f20:;
    r0 = _cfg_rd32((r5 + 0x37cu));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x380u));
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x384u));
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = 0x0u;
    return __h18_call_002c45b8(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003f64c8, 288)
extern "C" u32 __h18_lift_003f64c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f64c8");
extern "C" u32 __h18_lift_003f64c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x4u);
    r0 = r0;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r6 = r0;
    r7 = r1;
    sp = (sp) - (0x8u);
    r10 = 0x44e978u;
    r8 = r2;
    r5 = r3;
    r1 = _cfg_rd32(r10);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r10 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003f6508; }
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (N == V) { goto L_003f6514; }
L_003f6508:;
    r0 = 0x0u;
L_003f650c:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_003f6514:;
    r0 = 0x3cu;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_003f650c; }
    r1 = _cfg_rd32(r10);
    r9 = (((r5 << 2u)) >= 32u ? 0u : ((r9) << (((r5 << 2u)) & 31u)));
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x28u), r0);
    if (Z) { goto L_003f65ac; }
    r1 = _cfg_rd32(r10);
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x2cu), r0);
    if (Z) { goto L_003f65c4; }
    r0 = 0x1u;
    r9 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r5;
    r2 = r8;
    r1 = r7;
    r0 = r4;
    _cfg_wr32(sp, r9);
    r0 = __h18_call_001ae31c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003f65d4; }
    _cfg_wr32((r4 + 0x30u), r9);
    _cfg_wr32((r4 + 0x34u), r9);
    _cfg_wr32((r4 + 0x38u), r9);
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = 0x1u;
    _cfg_wr32(r6, r4);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_003f65ac:;
    r1 = _cfg_rd32((r10 + 0x4u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_003f65c4:;
    r1 = _cfg_rd32((r10 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_003f65ac;
L_003f65d4:;
    r1 = _cfg_rd32((r10 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_003f65c4;
    return r0;
};

// DECOMP_FUNC(0x0020148c, 292)
extern "C" u32 __h18_lift_0020148c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0020148c");
extern "C" u32 __h18_lift_0020148c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = (sp) + (0x10u);
    r12 = _cfg_rd32(r1);
    { u32 _b = r6;
    r5 = _cfg_rd32(_b + 0u);
    lr = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_rd32((sp + 0x18u));
    r12 = (r12) + (0x1u);
    _cfg_wr32(r1, r12);
    r6 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r6, r12, N, Z, C, V);
    if (N == V) { goto L_00201598; }
    r12 = 0x0u;
    s[0] = 0x0u;
    _cfg_wr32(r1, r12);
    _cfg_wr32(lr, s[0]);
    r12 = _cfg_rd8s(r2);
    r1 = 0x1u;
    (void)_cfg_sub_f(r12, 0x3u, N, Z, C, V);
    if (N != V) { r12 = (r12) + (0x1u); }
    if (N != V) { (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V); }
    if (N == V) { goto L_0020157c; }
L_002014dc:;
    r12 = _cfg_rd8s(r2);
    r5 = (r12) + (r1);
    r12 = (r12) + ((r12 << 1u));
    r6 = (r5) + ((r5 << 1u));
    r5 = (r0) + ((r12 << 3u));
    r12 = (r0) + ((r6 << 3u));
    r5 = _cfg_rd32((r5 + 0x50u));
    r12 = _cfg_rd32((r12 + 0x50u));
    r12 = (r12) - (r5);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    _cfg_wr32(r3, r12);
    if (Z || (N != V)) { goto L_00201580; }
    r3 = _cfg_rd8s(r2);
    r5 = (r3) + (r1);
    r12 = (r3) + ((r3 << 1u));
    r3 = (r5) + ((r5 << 1u));
    r12 = (r0) + ((r12 << 3u));
    r6 = (r0) + ((r3 << 3u));
    r3 = _cfg_rd32((r12 + 0x50u));
    r5 = _cfg_rd32((r6 + 0x50u));
    r12 = _cfg_rd32((r12 + 0x4cu));
    r6 = _cfg_rd32((r6 + 0x4cu));
    r3 = (r5) - (r3);
    s[0] = r3;
    r12 = (r6) - (r12);
    s[1] = r12;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    _cfg_wr32(lr, s[2]);
    r3 = _cfg_rd8s(r2);
    r3 = (r3) + (r1);
    r3 = (r3) + ((r3 << 1u));
    r0 = (r0) + ((r3 << 3u));
    s[0] = _cfg_rd32((r0 + 0x4cu));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32(r4, s[0]);
    r0 = _cfg_rd8(r2);
    r0 = (r0) + (r1);
    _cfg_wr8(r2, r0);
L_0020157c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00201580:;
    r12 = _cfg_rd8s(r2);
    r1 = (r1) + (0x1u);
    r12 = (r12) + (r1);
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002014dc; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00201598:;
    s[1] = _cfg_rd32(r4);
    s[0] = _cfg_rd32(lr);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002912ac(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
};

// DECOMP_FUNC(0x00212134, 292)
extern "C" u32 __h18_lift_00212134(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00212134");
extern "C" u32 __h18_lift_00212134(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = (sp) + (0x10u);
    r12 = _cfg_rd32(r1);
    { u32 _b = r6;
    r5 = _cfg_rd32(_b + 0u);
    lr = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_rd32((sp + 0x18u));
    r12 = (r12) + (0x1u);
    _cfg_wr32(r1, r12);
    r6 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r6, r12, N, Z, C, V);
    if (N == V) { goto L_00212240; }
    r12 = 0x0u;
    s[0] = 0x0u;
    _cfg_wr32(r1, r12);
    _cfg_wr32(lr, s[0]);
    r12 = _cfg_rd8s(r2);
    r1 = 0x1u;
    (void)_cfg_sub_f(r12, 0x3u, N, Z, C, V);
    if (N != V) { r12 = (r12) + (0x1u); }
    if (N != V) { (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V); }
    if (N == V) { goto L_00212224; }
L_00212184:;
    r12 = _cfg_rd8s(r2);
    r5 = (r12) + (r1);
    r12 = (r12) + ((r12 << 1u));
    r6 = (r5) + ((r5 << 1u));
    r5 = (r0) + ((r12 << 3u));
    r12 = (r0) + ((r6 << 3u));
    r5 = _cfg_rd32((r5 + 0x58u));
    r12 = _cfg_rd32((r12 + 0x58u));
    r12 = (r12) - (r5);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    _cfg_wr32(r3, r12);
    if (Z || (N != V)) { goto L_00212228; }
    r3 = _cfg_rd8s(r2);
    r5 = (r3) + (r1);
    r12 = (r3) + ((r3 << 1u));
    r3 = (r5) + ((r5 << 1u));
    r12 = (r0) + ((r12 << 3u));
    r6 = (r0) + ((r3 << 3u));
    r3 = _cfg_rd32((r12 + 0x58u));
    r5 = _cfg_rd32((r6 + 0x58u));
    r12 = _cfg_rd32((r12 + 0x54u));
    r6 = _cfg_rd32((r6 + 0x54u));
    r3 = (r5) - (r3);
    s[0] = r3;
    r12 = (r6) - (r12);
    s[1] = r12;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    _cfg_wr32(lr, s[2]);
    r3 = _cfg_rd8s(r2);
    r3 = (r3) + (r1);
    r3 = (r3) + ((r3 << 1u));
    r0 = (r0) + ((r3 << 3u));
    s[0] = _cfg_rd32((r0 + 0x54u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32(r4, s[0]);
    r0 = _cfg_rd8(r2);
    r0 = (r0) + (r1);
    _cfg_wr8(r2, r0);
L_00212224:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00212228:;
    r12 = _cfg_rd8s(r2);
    r1 = (r1) + (0x1u);
    r12 = (r12) + (r1);
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00212184; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00212240:;
    s[1] = _cfg_rd32(r4);
    s[0] = _cfg_rd32(lr);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002912ac(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
};

// DECOMP_FUNC(0x0021a154, 292)
extern "C" u32 __h18_lift_0021a154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0021a154");
extern "C" u32 __h18_lift_0021a154(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r6 = r0;
    r7 = r1;
    r5 = r2;
    r0 = 0x4093d8u;
    r8 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    sp = (sp) - (0x8u);
    r1 = 0x2a8u;
    r0 = r0;
    r9 = 0x1u;
    r10 = 0x10u;
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32((sp + 0x4u), r9);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r4 = r0;
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r12 = (r4) + (0x8u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    if (Z) { goto L_0021a1dc; }
    r0 = (r4) + (0x20u);
    { u32 _b = r5;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r5 = (r5) + (0x20u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r0 = (r4) + (0x40u);
    { u32 _b = r5;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    goto L_0021a1fc;
L_0021a1dc:;
    r0 = 0x4728f0u;
    r1 = (r4) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = (r0) + (0x20u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = (r4) + (0x40u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
L_0021a1fc:;
    r0 = 0x7u;
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x18u), s[16]);
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32((r4 + 0x1cu), r7);
    r0 = r4;
    _cfg_wr32((r4 + 0x60u), r8);
    r0 = __h18_call_002573ec(r0, r1, r2, r3);
    r1 = 0x2bau;
    r0 = 0x4093d8u;
    r0 = r0;
    r3 = 0x68u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    _cfg_wr32((sp + 0x4u), r9);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r5 = r0;
    r2 = 0x68u;
    r1 = r4;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r5;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x2u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_002573ec(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
};

// DECOMP_FUNC(0x002ad784, 292)
extern "C" u32 __h18_lift_002ad784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ad784");
extern "C" u32 __h18_lift_002ad784(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r6 = r0;
    r5 = 0x44e608u;
    r7 = 0x407f9cu;
    r8 = 0xd0401834u;
L_002ad79c:;
    r4 = 0x4d4280u;
    r0 = r4;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002ad7cc; }
    r0 = 0x44e608u;
    r1 = _cfg_rd32((r7 + 0x8u));
    r0 = __h18_call_001382cc(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (N) { goto L_002ad7d0; }
L_002ad7cc:;
    r0 = 0x0u;
L_002ad7d0:;
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_002ad814; }
    r1 = _cfg_rd32(r7);
    r0 = (r6) + (0xcu);
    r0 = __h18_call_00144900(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = r6;
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_00146964(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ad824; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = _cfg_rd32((r7 + 0x4u));
    _cfg_wr32(r5, r0);
    goto L_002ad824;
L_002ad814:;
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8(r6); }
    if (Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_002ad868; }
L_002ad824:;
    r0 = r4;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = _cfg_rd8(r6);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (Z) { goto L_002ad860; }
    r2 = 0x0u;
    r0 = sp;
    r1 = 0x1u;
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r2);
    r0 = __h18_call_002c541c(r0, r1, r2, r3);
    r0 = sp;
    /* nop/hint */
    r0 = __h18_call_002c3628(r0, r1, r2, r3);
L_002ad860:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002ad868:;
    r0 = 0x4c4b40u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002ad79c;
    return r0;
};

// DECOMP_FUNC(0x001cdffc, 296)
extern "C" u32 __h18_lift_001cdffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001cdffc");
extern "C" u32 __h18_lift_001cdffc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x1cu);
    r7 = r0;
    r0 = 0x44e140u;
    r6 = 0x8u;
    r5 = _cfg_rd32((r0 + 0x4u));
    r4 = (r5) + (0x1300u);
    r0 = _cfg_rd16s(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_001ce02c; }
    r0 = __h18_call_0029ad98(r0, r1, r2, r3);
    goto L_001ce058;
L_001ce02c:;
    /* nop/hint */
    if (Z || (N != V)) { goto L_001ce05c; }
    r0 = 0x1e66u;
    r0 = _cfg_rd8((r0 + r5));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001ce05c; }
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029cb94(r0, r1, r2, r3);
L_001ce058:;
    r6 = r0;
L_001ce05c:;
    r0 = (r5) + (0x1000u);
    r1 = r7;
    r0 = (r0) + (0x348u);
    r2 = (((r6 << 1u)) >= 32u ? 0u : ((r2) << (((r6 << 1u)) & 31u)));
    r7 = r0;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r1 = (r6) & (0xffu);
    r0 = r7;
    r0 = __h18_call_00215a60(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    r0 = _cfg_rd16s(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001ce110; }
    r5 = (r5) + (0x1e00u);
    r5 = (r5) + (0x66u);
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001ce110; }
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r1 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd16(r4); }
    if (Z) { r0 = __h18_call_002b0824(r0, r1, r2, r3); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x4bu)); }
    r3 = (sp) + (0x8u);
    r2 = r7;
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = 0x1u; }
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd16((r4 + 0x2u));
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_0026ac34(r0, r1, r2, r3);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    r0 = (sp) + (0x8u);
L_001ce104:;
    r0 = __h18_call_0026abe0(r0, r1, r2, r3);
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_001ce110:;
    r1 = (~(0x0u));
    r0 = 0x0u;
    goto L_001ce104;
    return r0;
};

// DECOMP_FUNC(0x00288774, 296)
extern "C" u32 __h18_lift_00288774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00288774");
extern "C" u32 __h18_lift_00288774(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = _cfg_sub_f(r2, 0x0u, N, Z, C, V);
    sp = (sp) - (0x54u);
    r5 = r3;
    if (N == V) { goto L_0028879c; }
    sp = (sp) + (0x54u);
    r1 = (0x288794u) + (0xe0u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = r3;
    return __h18_call_002be7f4(r0, r1, r2, r3);
L_0028879c:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0xdu, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V); }
    if (Z) { goto L_002887f0; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_00288810; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_00288834; }
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (Z) { goto L_00288854; }
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (!Z) { goto L_002887e8; }
    r0 = 0x4033e4u;
    r1 = (0x2887d8u) + (0xbcu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = r3;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r2 = _cfg_rd32((sp + (r2 << 2u)));
L_002887e4:;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_002887e8:;
    sp = (sp) + (0x54u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_002887f0:;
    r0 = ((r2) & 0xFFFFu);
    r0 = __h18_call_002bd258(r0, r1, r2, r3);
    r2 = r0;
    sp = (sp) + (0x54u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    r1 = (0x288810u) + (0x84u);
    return __h18_call_002be7f4(r0, r1, r2, r3);
L_00288810:;
    r1 = 0x0u;
    r0 = r2;
    r0 = __h18_call_0028ebd8(r0, r1, r2, r3);
    r2 = r0;
    sp = (sp) + (0x54u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    r1 = (0x288834u) + (0x60u);
    return __h18_call_002be7f4(r0, r1, r2, r3);
L_00288834:;
    r0 = r2;
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r2 = r0;
    sp = (sp) + (0x54u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    r1 = (0x288854u) + (0x40u);
    return __h18_call_002be7f4(r0, r1, r2, r3);
L_00288854:;
    r1 = 0x403390u;
    r2 = 0x54u;
    r0 = sp;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r2 = _cfg_rd32((sp + (r4 << 2u)));
    r1 = (0x288870u) + (0x24u);
    r0 = r5;
    goto L_002887e4;
    if (C && !Z) { 
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x826382" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x826382u, r0, r1, r2, r3);
#endif
 }
    if (V) { _cfg_wr32(r1, r8); r1 = (r1 + (r2 << 29u)); }
    if (N) { r9 = (r1) + ((r2 << 9u)); }
    if (!C || Z) { r9 = (r2) + ((r2 << 7u)); }
    if (C && !Z) { r8 = (r2) | (0x20800000u); }
    if (C && !Z) { _cfg_wr32(r2, r8); r2 = (r2 + (r2 << 19u)); }
    if (Z) { r9 = (r0) & ((r2 << 19u)); }
    return r0;
};

// DECOMP_FUNC(0x00290544, 296)
extern "C" u32 __h18_lift_00290544(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290544");
extern "C" u32 __h18_lift_00290544(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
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
    r4 = r1;
    r7 = r0;
    r9 = 0x43dd50u;
    r0 = 0x97eu;
    r5 = _cfg_rd32(r9);
    _cfg_wr16((r0 + r5), r7);
    r0 = r7;
    r0 = __h18_call_00299224(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x5c4u), r0);
    s[0] = 0x3e55cfabu;
    r1 = (r5) + (0x400u);
    r2 = 0x0u;
    _cfg_wr32((r1 + 0x1ecu), s[0]);
    r0 = (r5) + (0x400u);
    r1 = r2;
    r0 = (r0) + (0x8u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r10 = 0x0u;
    if (Z) { _cfg_wr8((r5 + 0x5f0u), r10); }
    if (Z) { goto L_0029062c; }
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x5f0u), r0);
    r0 = _cfg_rd8((r5 + 0x5c4u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r5) + (0x400u); }
    if (!Z) { r6 = (r5) + (0x400u); }
    if (!Z) { r8 = (r8) + (0x1fcu); }
    if (!Z) { r6 = (r6) + (0x2c4u); }
    if (Z) { r8 = (r5) + (0x660u); }
    if (Z) { r6 = (r5) + (0x700u); }
    if (Z) { r6 = (r6) + (0x8au); }
    r0 = r8;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0029061c; }
L_002905dc:;
    r0 = (r6) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_00290604; }
    r1 = r4;
    r0 = r8;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0029061c;
L_00290604:;
    r4 = (r4) + (0x1u);
    r0 = r8;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop */
    if (!Z && (N == V)) { goto L_002905dc; }
L_0029061c:;
    r2 = 0x0u;
    r1 = r2;
    r0 = (r5) + (0x34u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
L_0029062c:;
    /* nop */
    r0 = __h18_call_001ee948(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    r1 = 0x14u;
    r2 = _cfg_rd32((r0 + 0x4u));
    { u32 _b = r0;
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    r0 = _b + 8u;
    }
    _cfg_wr32((r0 + 0x8u), r10);
    r0 = 0x1au;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    r0 = 0x100025eu;
    return __h18_call_002bf9e8(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0029be68, 296)
extern "C" u32 __h18_lift_0029be68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029be68");
extern "C" u32 __h18_lift_0029be68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    r4 = r0;
    if (C) { r0 = 0x0u; }
    if (C) { goto L_0029bf70; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr16((r0 + 0x46u), r1);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r2 = r0;
    r0 = (r0) + (0x9100u);
    r5 = (~(0x0u));
    r1 = _cfg_rd8s((r0 + 0x8u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { r0 = 0x9108u; }
    if (Z) { _cfg_wr8((r0 + r2), r5); }
    if (Z) { goto L_0029bed0; }
    r1 = _cfg_rd8s((r0 + 0x9u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z) { r0 = 0x9109u; }
    if (Z) { _cfg_wr8((r0 + r2), r5); }
    if (Z) { goto L_0029bed0; }
    r0 = _cfg_rd8s((r0 + 0xau));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z) { r0 = 0x910au; }
    if (Z) { _cfg_wr8((r0 + r2), r5); }
L_0029bed0:;
    r0 = 0x0u;
L_0029bed4:;
    r1 = (r2) + (r0);
    r1 = (r1) + (0x9000u);
    r1 = _cfg_rd8s((r1 + 0xf0u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { goto L_0029bef8; }
    r0 = (r0) + (r2);
    r0 = (r0) + (0x9000u);
    _cfg_wr8((r0 + 0xf0u), r5);
    goto L_0029bf0c;
L_0029bef8:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0029bf0c; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0029bed4; }
L_0029bf0c:;
    /* nop */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r3 = 0x0u;
L_0029bf18:;
    r1 = (r0) + (r3);
    r12 = (r1) + (0x9000u);
    r1 = _cfg_rd8s((r12 + 0xf0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0029bf60; }
    r1 = (r3) + (0x1u);
    (void)_cfg_sub_f(r1, 0x18u, N, Z, C, V);
    if (N == V) { goto L_0029bf6c; }
L_0029bf38:;
    r2 = (r0) + (r1);
    r2 = (r2) + (0x9000u);
    r2 = _cfg_rd8s((r2 + 0xf0u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0029bf74; }
    r1 = (r1) + (r0);
    r1 = (r1) + (0x9000u);
    r2 = _cfg_rd8((r1 + 0xf0u));
    _cfg_wr8((r12 + 0xf0u), r2);
    _cfg_wr8((r1 + 0xf0u), r5);
L_0029bf60:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0029bf18; }
L_0029bf6c:;
    r0 = 0x1u;
L_0029bf70:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0029bf74:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0029bf38; }
    goto L_0029bf6c;
    return r0;
};

// DECOMP_FUNC(0x00291304, 300)
extern "C" u32 __h18_lift_00291304(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00291304");
extern "C" u32 __h18_lift_00291304(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = (sp) + (0x20u);
    { u32 _b = r5;
    r4 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r5 = (sp) + (0x18u);
    { u32 _b = r5;
    r12 = _cfg_rd32(_b + 0u);
    lr = _cfg_rd32(_b + 4u);
    }
    r5 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N == V) { goto L_002913fc; }
    r5 = _cfg_rd32(r1);
    r5 = (r5) + (0x1u);
    _cfg_wr32(r1, r5);
    r7 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    if (N == V) { goto L_00291418; }
    r5 = 0x0u;
    s[0] = 0x0u;
    _cfg_wr32(r1, r5);
    _cfg_wr32(lr, s[0]);
    _cfg_wr32(r12, s[0]);
    _cfg_wr32(r6, r5);
    r12 = _cfg_rd32(r2);
    r1 = 0x1u;
    (void)_cfg_sub_f(r12, 0x3u, N, Z, C, V);
    if (N != V) { r12 = (r12) + (0x1u); }
    if (N != V) { (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V); }
    if (N == V) { goto L_002913fc; }
L_0029136c:;
    r12 = _cfg_rd32(r2);
    r5 = (r12) + (r1);
    r6 = (r12) + ((r12 << 1u));
    r12 = (r5) + ((r5 << 1u));
    r5 = (r0) + ((r6 << 3u));
    r12 = (r0) + ((r12 << 3u));
    r5 = _cfg_rd32((r5 + 0x48u));
    r12 = _cfg_rd32((r12 + 0x48u));
    r12 = (r12) - (r5);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    _cfg_wr32(r3, r12);
    if (Z || (N != V)) { goto L_00291400; }
    r3 = _cfg_rd32(r2);
    r5 = (r3) + (r1);
    r12 = (r3) + ((r3 << 1u));
    r3 = (r5) + ((r5 << 1u));
    r12 = (r0) + ((r12 << 3u));
    r5 = (r0) + ((r3 << 3u));
    r3 = _cfg_rd32((r12 + 0x48u));
    s[0] = _cfg_rd32((r12 + 0x44u));
    r12 = _cfg_rd32((r5 + 0x48u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r3 = (r12) - (r3);
    s[1] = r3;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    _cfg_wr32(lr, s[2]);
    r3 = _cfg_rd32(r2);
    r3 = (r3) + ((r3 << 1u));
    r0 = (r0) + ((r3 << 3u));
    s[0] = _cfg_rd32((r0 + 0x44u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32(r4, s[0]);
    r0 = _cfg_rd32(r2);
    r0 = (r0) + (r1);
    _cfg_wr32(r2, r0);
L_002913fc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00291400:;
    r12 = _cfg_rd32(r2);
    r1 = (r1) + (0x1u);
    r12 = (r12) + (r1);
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0029136c; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00291418:;
    s[1] = _cfg_rd32(r4);
    s[0] = _cfg_rd32(lr);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = r12;
    return __h18_call_002912ac(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00210c0c, 304)
extern "C" u32 __h18_lift_00210c0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00210c0c");
extern "C" u32 __h18_lift_00210c0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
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
    r8 = 0xcccccccdu;
    sp = (sp) - (0x24u);
    r5 = 0x0u;
    r6 = r0;
    r7 = r3;
    r4 = 0x7u;
    r11 = r5;
    r10 = 0x20u;
    r9 = (sp) + (0x10u);
L_00210c34:;
    r0 = r6; _cfg_logic_f(r0, N, Z);
    r3 = (r4) & (0xffu);
    r2 = 0x1u;
    if (Z) { goto L_00210d1c; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { goto L_00210c78; }
L_00210c4c:;
    _cfg_logic_f((r3) & (0x1u), N, Z);
    r1 = (r3) - (0x1u);
    if (Z) { r2 = 0xau; }
    r1 = (r1 >> 1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00210c78; }
L_00210c60:;
    r2 = (r2) + ((r2 << 2u));
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r2 = (r2 << 1u);
    r2 = (r2) + ((r2 << 2u));
    r2 = (r2 << 1u);
    if (!Z) { goto L_00210c60; }
L_00210c78:;
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C && !Z) { goto L_00210d2c; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { goto L_00210cb8; }
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (Z) { { u64 _p = (static_cast<u64>(r8) * static_cast<u64>(r6)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); } }
    r1 = (r3) - (0x1u);
    if (Z) { r0 = (r0 >> 3u); }
    r1 = (r1 >> 1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00210cb8; }
L_00210ca0:;
    { u64 _p = (static_cast<u64>(r8) * static_cast<u64>(r0)); r2 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r0 = (r0 >> 3u);
    { u64 _p = (static_cast<u64>(r8) * static_cast<u64>(r0)); r2 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r0 = (r0 >> 3u);
    if (!Z) { goto L_00210ca0; }
L_00210cb8:;
    { u64 _p = (static_cast<u64>(r8) * static_cast<u64>(r0)); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r1 = (r1 >> 3u);
    r1 = (0x0u) - (r1);
    r1 = (r1) + ((r1 << 2u));
    r0 = (r0) + ((r1 << 1u));
    r2 = (r0) & (0xffu);
    (void)_cfg_sub_f(r2, 0xau, N, Z, C, V);
    if (Z) { goto L_00210d2c; }
L_00210cd8:;
    r1 = 0x4028e4u;
    r0 = (r9) + (r5);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
L_00210ce4:;
    r4 = (r4) - (0x1u);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    r5 = (r5) + (0x1u);
    if (N == V) { goto L_00210c34; }
    r0 = 0x5u;
    _cfg_wr8((r9 + r5), r11);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r9);
    }
    r4 = (sp) + (0x28u);
    r3 = 0x0u;
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r3;
    r0 = __h18_call_002be16c(r0, r1, r2, r3);
    sp = (sp) + (0x34u);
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
L_00210d1c:;
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (Z) { r2 = r11; }
    if (Z) { goto L_00210cd8; }
    goto L_00210c4c;
L_00210d2c:;
    _cfg_wr8((r9 + r5), r10);
    goto L_00210ce4;
    return r0;
};

// DECOMP_FUNC(0x00247214, 304)
extern "C" u32 __h18_lift_00247214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00247214");
extern "C" u32 __h18_lift_00247214(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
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
    r6 = r0;
    r8 = r1;
    r7 = r2;
    r4 = 0x439d20u;
    r9 = 0x1c7u;
    r5 = 0x0u;
L_00247230:;
    r1 = (r4) + (0x2u);
    r0 = r8;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0024725c; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r9, r5, N, Z, C, V);
    r4 = (r4) + (0x22u);
    if (!Z && (N == V)) { goto L_00247230; }
    goto L_002472e4;
L_0024725c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002472e4; }
    r5 = _cfg_rd8(r4);
    r4 = _cfg_rd8((r4 + 0x1u));
    r0 = 0x7u;
    r0 = __h18_call_002b49d8(r0, r1, r2, r3);
    r8 = r0;
    /* nop */
    r0 = __h18_call_0024bd00(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!C || Z) { r5 = 0x0u; }
    r1 = r5;
    r0 = r8;
    r0 = __h18_call_0024bc58(r0, r1, r2, r3);
    r5 = r0;
    /* nop */
    r0 = __h18_call_002546c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { r4 = 0x0u; }
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
L_002472c0:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (!Z) { r1 = 0x1u; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (0x1u) - (r1); }
    r2 = 0x67u;
    r1 = (r1) * (r2);
    r0 = (r0) + ((r1 << 2u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_002472e4:;
    r4 = 0x0u;
    r5 = r4;
    r0 = 0x7u;
    r0 = __h18_call_002b49d8(r0, r1, r2, r3);
    r8 = r0;
    /* nop */
    r0 = __h18_call_0024bd00(r0, r1, r2, r3);
    r1 = r4;
    r0 = r8;
    r0 = __h18_call_0024bc58(r0, r1, r2, r3);
    r4 = r0;
    /* nop */
    r0 = __h18_call_002546c4(r0, r1, r2, r3);
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002472c0;
    return r0;
};

// DECOMP_FUNC(0x0027fd54, 304)
extern "C" u32 __h18_lift_0027fd54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027fd54");
extern "C" u32 __h18_lift_0027fd54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = 0xcu;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    s[16] = s[0];
    s[17] = s[2];
    s[19] = s[1];
    s[20] = 0x40a00000u;
    s[4] = 0x41f00000u;
    s[3] = s[20];
    r0 = __h18_call_002568f4(r0, r1, r2, r3);
    s[18] = 0x42480000u;
    s[21] = 0x41c80000u;
    s[3] = s[20];
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[18]));
    s[4] = s[21];
    s[2] = s[17];
    s[1] = s[19];
    r0 = 0xau;
    r0 = __h18_call_002568f4(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[18]));
    s[4] = s[21];
    s[3] = s[20];
    s[2] = s[17];
    s[1] = s[19];
    r0 = 0xbu;
    r0 = __h18_call_002568f4(r0, r1, r2, r3);
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[18]));
    s[4] = s[21];
    s[3] = s[20];
    s[1] = s[19];
    s[0] = s[16];
    r0 = 0xau;
    r0 = __h18_call_002568f4(r0, r1, r2, r3);
    s[2] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[18]));
    s[4] = s[21];
    s[3] = s[20];
    s[1] = s[19];
    s[0] = s[16];
    r0 = 0xbu;
    r0 = __h18_call_002568f4(r0, r1, r2, r3);
    s[18] = 0x42200000u;
    s[4] = s[21];
    s[3] = s[20];
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[18]));
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[18]));
    s[1] = s[19];
    r0 = 0xcu;
    r0 = __h18_call_002568f4(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[18]));
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[18]));
    s[4] = s[21];
    s[3] = s[20];
    s[1] = s[19];
    r0 = 0xbu;
    r0 = __h18_call_002568f4(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[18]));
    s[2] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[18]));
    s[4] = s[21];
    s[3] = s[20];
    s[1] = s[19];
    r0 = 0xcu;
    r0 = __h18_call_002568f4(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[18]));
    s[2] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[18]));
    s[4] = s[21];
    s[3] = s[20];
    s[1] = s[19];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = 0xau;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002568f4(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x002df8d4, 304)
extern "C" u32 __h18_lift_002df8d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002df8d4");
extern "C" u32 __h18_lift_002df8d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = 0x14u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    s[16] = s[0];
    s[17] = s[2];
    s[19] = s[1];
    s[20] = 0x0u;
    s[4] = 0x42480000u;
    s[3] = s[20];
    r0 = __h18_call_002568f4(r0, r1, r2, r3);
    s[18] = 0x428c0000u;
    s[21] = 0x42340000u;
    s[3] = s[20];
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[18]));
    s[4] = s[21];
    s[2] = s[17];
    s[1] = s[19];
    r0 = 0x16u;
    r0 = __h18_call_002568f4(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[18]));
    s[4] = s[21];
    s[3] = s[20];
    s[2] = s[17];
    s[1] = s[19];
    r0 = 0x13u;
    r0 = __h18_call_002568f4(r0, r1, r2, r3);
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[18]));
    s[4] = s[21];
    s[3] = s[20];
    s[1] = s[19];
    s[0] = s[16];
    r0 = 0x12u;
    r0 = __h18_call_002568f4(r0, r1, r2, r3);
    s[2] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[18]));
    s[4] = s[21];
    s[3] = s[20];
    s[1] = s[19];
    s[0] = s[16];
    r0 = 0x15u;
    r0 = __h18_call_002568f4(r0, r1, r2, r3);
    s[18] = 0x42700000u;
    s[4] = s[21];
    s[3] = s[20];
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[18]));
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[18]));
    s[1] = s[19];
    r0 = 0x14u;
    r0 = __h18_call_002568f4(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[18]));
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[18]));
    s[4] = s[21];
    s[3] = s[20];
    s[1] = s[19];
    r0 = 0x13u;
    r0 = __h18_call_002568f4(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[18]));
    s[2] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[18]));
    s[4] = s[21];
    s[3] = s[20];
    s[1] = s[19];
    r0 = 0x15u;
    r0 = __h18_call_002568f4(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[18]));
    s[2] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[18]));
    s[4] = s[21];
    s[3] = s[20];
    s[1] = s[19];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = 0x12u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002568f4(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003d6708, 304)
extern "C" u32 __h18_lift_003d6708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d6708");
extern "C" u32 __h18_lift_003d6708(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x4342c8u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    r12 = (r0) + (0x400u);
    r4 = (r0) + (0x400u);
    r3 = _cfg_rd32((r3 + 0x28u));
    r5 = 0x0u;
    r12 = (r12) + (0x1c4u);
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    r4 = (r4) + (0x234u);
    if (Z) { goto L_003d6778; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    s[3] = 0x0u;
    r3 = (r0) + (0x800u);
    r3 = (r3) + (0x18u);
    if (Z) { goto L_003d67b8; }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    _cfg_wr32((r3 + 0x8u), s[3]);
    _cfg_wr32((r3 + 0x4u), s[3]);
    _cfg_wr32(r3, s[3]);
L_003d6754:;
    r3 = (r0) + (0x800u);
    r3 = (r3) + (0x3cu);
    _cfg_wr32((r0 + 0x844u), r2);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd32((r0 + 0x634u));
    r0 = (r0) | (0x2000u);
    _cfg_wr32(r4, r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 24u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_003d6778:;
    r6 = (r0) + (0x68u);
    r3 = 0x493548u;
    { u32 _b = r6;
    r6 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r8 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r8);
    }
    r6 = (r0) + (0x800u);
    r6 = (r6) + (0x18u);
    r3 = (r3) - (0x18u);
    { u32 _b = r6;
    r6 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r8 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r8);
    }
    r6 = (r0) + (0x400u);
    r6 = (r6) + (0x3e8u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r3 = (r0) + (0x5f0u);
    { u32 _b = r6;
    r6 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r12);
    }
    goto L_003d6754;
L_003d67b8:;
    r7 = (r0) + (0x800u);
    r7 = (r7) + (0x18u);
    r6 = 0x493530u;
    { u32 _b = r7;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    r9 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r9);
    }
    r7 = (r6) + (0x0u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r12 = (r6) + (0xcu);
    { u32 _b = r7;
    r6 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r7 = _cfg_rd32((r7 + 0x8u));
    _cfg_wr32((r12 + 0x8u), r7);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r8);
    }
    r6 = (r0) + (0x400u);
    _cfg_wr32((r3 + 0x8u), s[3]);
    _cfg_wr32((r3 + 0x4u), s[3]);
    r6 = (r6) + (0x3e8u);
    _cfg_wr32(r3, s[3]);
    { u32 _b = r6;
    r6 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r3 = (r0) + (0x5f0u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r12);
    }
    r6 = (r0) + (0x800u);
    r6 = (r6) + (0x3cu);
    _cfg_wr32((r0 + 0x844u), r2);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = _cfg_rd32((r0 + 0x634u));
    r3 = (r3) | (0x2000u);
    _cfg_wr32(r4, r3);
    goto L_003d6754;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
};

// DECOMP_FUNC(0x001232f8, 308)
extern "C" u32 __h18_lift_001232f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001232f8");
extern "C" u32 __h18_lift_001232f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r5 = 0x0u;
    r7 = r1;
    r9 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00123418; }
    r6 = 0x4c6290u;
    r8 = 0x44e330u;
    r11 = 0x300u;
    r10 = 0x0u;
L_0012331c:;
    r12 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_00123344; }
    r3 = 0x44u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r4 = r0;
L_00123344:;
    r1 = 0x44u;
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r11);
    r0 = _cfg_rd32((r8 + 0x8u));
L_00123358:;
    r1 = (r0) & (0x1fu);
    r1 = (r6) + ((r1 << 2u));
    r3 = _cfg_rd32((r1 + 0x1cu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012339c; }
    r2 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z) { goto L_0012341c; }
    if (!C || Z) { goto L_001233b4; }
    r2 = (r0) & (0x1fu);
    _cfg_wr32((r7 + (r5 << 2u)), r0);
    r2 = (r6) + ((r2 << 2u));
    _cfg_wr32(r4, r0);
    r2 = _cfg_rd32((r2 + 0x1cu));
    _cfg_wr32((r4 + 0x40u), r2);
L_00123394:;
    _cfg_wr32((r1 + 0x1cu), r4);
    goto L_00123404;
L_0012339c:;
    r1 = (r0) & (0x1fu);
    _cfg_wr32((r7 + (r5 << 2u)), r0);
    _cfg_wr32(r4, r0);
    r1 = (r6) + ((r1 << 2u));
    _cfg_wr32((r4 + 0x40u), r10);
    goto L_00123394;
L_001233b4:;
    r2 = _cfg_rd32((r3 + 0x40u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_001233f4; }
L_001233c0:;
    r1 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_0012341c; }
    if (!C || Z) { goto L_001233e4; }
    _cfg_wr32((r7 + (r5 << 2u)), r0);
    _cfg_wr32(r4, r0);
    _cfg_wr32((r3 + 0x40u), r4);
    _cfg_wr32((r4 + 0x40u), r2);
    goto L_00123404;
L_001233e4:;
    r3 = r2;
    r2 = _cfg_rd32((r2 + 0x40u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001233c0; }
L_001233f4:;
    _cfg_wr32((r3 + 0x40u), r4);
    _cfg_wr32(r4, r0);
    r4 = (r4 + 0x40u);
    _cfg_wr32(r4, r10);
    _cfg_wr32((r7 + (r5 << 2u)), r0);
L_00123404:;
    r0 = (r0) + (0x1u);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r9, N, Z, C, V);
    _cfg_wr32((r8 + 0x8u), r0);
    if (N != V) { goto L_0012331c; }
L_00123418:;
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
L_0012341c:;
    r0 = (r0) + (0x1u);
    goto L_00123358;
    return r0;
}

// DECOMP_FUNC(0x0014299c, 308)
extern "C" u32 __h18_lift_0014299c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_0014299c");
extern "C" u32 __h18_lift_0014299c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[320];
    _cfg_zero_sp(sp_buf, 320u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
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
    r4 = r0;
    r0 = (sp) + (0x28u);
    r8 = 0x2u;
    { u32 _b = r0;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r0 = (sp) + (0x20u);
    r9 = _cfg_rd32((r4 + 0x20u));
    { u32 _b = r0;
    r7 = _cfg_rd32(_b + 0u);
    lr = _cfg_rd32(_b + 4u);
    }
    r0 = (r2 << 9u);
    r10 = _cfg_rd32((r4 + 0x18u));
    r2 = ((r9 << 3u)) - (r9);
    r0 = (r0 >> 9u);
    r2 = (r10) + ((r2 << 2u));
    (void)_cfg_sub_f(r7, 0x10u, N, Z, C, V);
    _cfg_wr8(r2, r8);
    r8 = (r2) + (0x4u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = _cfg_rd32((r2 + 0xcu));
    r1 = (r1 >> 23u);
    r1 = (r1 << 23u);
    r0 = (r0) | (r1);
    _cfg_wr32((r2 + 0xcu), r0);
    if (Z) { r0 = (r0) & ~(0x1800000u); }
    if (Z) { _cfg_wr32((r2 + 0xcu), r0); }
    if (Z) { goto L_00142a24; }
    (void)_cfg_sub_f(r7, 0x18u, N, Z, C, V);
    if (Z) { r0 = (r0) & ~(0x1800000u); }
    if (Z) { r0 = (r0) | (0x800000u); }
    if (Z) { goto L_00142a20; }
    (void)_cfg_sub_f(r7, 0x20u, N, Z, C, V);
    if (Z) { r0 = (r0) & ~(0x1800000u); }
    if (Z) { r0 = (r0) | (0x1000000u); }
    if (!Z) { goto L_00142a24; }
L_00142a20:;
    _cfg_wr32((r2 + 0xcu), r0);
L_00142a24:;
    r0 = _cfg_rd32((r2 + 0x18u));
    r1 = (r5 << 9u);
    (void)_cfg_sub_f(r12, 0x10u, N, Z, C, V);
    r1 = (r1 >> 9u);
    r0 = (r0 >> 23u);
    r0 = (r0 << 23u);
    r0 = (r0) | (r1);
    _cfg_wr32((r2 + 0x18u), r0);
    _cfg_wr32((r2 + 0x14u), r6);
    if (Z) { r0 = (r0) & ~(0x1800000u); }
    _cfg_wr32((r2 + 0x10u), lr);
    if (Z) { _cfg_wr32((r2 + 0x18u), r0); }
    if (Z) { goto L_00142a7c; }
    (void)_cfg_sub_f(r12, 0x18u, N, Z, C, V);
    if (Z) { r0 = (r0) & ~(0x1800000u); }
    if (Z) { r0 = (r0) | (0x800000u); }
    if (Z) { goto L_00142a78; }
    (void)_cfg_sub_f(r12, 0x20u, N, Z, C, V);
    if (Z) { r0 = (r0) & ~(0x1800000u); }
    if (Z) { r0 = (r0) | (0x1000000u); }
    if (!Z) { goto L_00142a7c; }
L_00142a78:;
    _cfg_wr32((r2 + 0x18u), r0);
L_00142a7c:;
    /* nop/hint */
    r0 = __h18_call_0013af78(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x20u));
    r0 = 0x4c6290u;
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x20u), r1);
    r1 = _cfg_rd32((r0 + 0xa0u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { goto L_00142ac4; }
    r1 = _cfg_rd8((r0 + 0x12u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00142ac4; }
    r1 = _cfg_rd8((r0 + 0x11u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00142ac4; }
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x11u), r1);
    r0 = __h18_call_002ba5f8(r0, r1, r2, r3);
L_00142ac4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_0013af88(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x001fde18, 308)
extern "C" u32 __h18_lift_001fde18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001fde18");
extern "C" u32 __h18_lift_001fde18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x49f91cu;
    sp = (sp) - (0x88u);
    r0 = _cfg_rd8((r0 + 0x228u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fde50; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = 0x404540u;
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd32((r4 + 0x2cu));
    r0 = (sp) + (0x8u);
    r3 = r2;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
L_001fde50:;
    r0 = 0x49f91cu;
    r1 = _cfg_rd8((r0 + 0x26u));
    r0 = 0x1u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fde88; }
    r3 = 0x18u;
    _cfg_wr32(sp, r0);
    r1 = 0x404560u;
    r2 = r3;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001fdebc;
L_001fde88:;
    r2 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r2, 0x29u, N, Z, C, V);
    if (Z) { goto L_001fded0; }
    (void)_cfg_sub_f(r2, 0x2au, N, Z, C, V);
    if (Z) { goto L_001fdef8; }
    (void)_cfg_sub_f(r2, 0x2bu, N, Z, C, V);
    if (Z) { goto L_001fdf1c; }
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = 0x404560u;
    r3 = r2;
    _cfg_wr32(sp, r0);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
L_001fdebc:;
    r1 = 0x0u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002a0c54(r0, r1, r2, r3);
    sp = (sp) + (0x88u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_001fded0:;
    r0 = 0x6u;
    r3 = 0x2u;
    _cfg_wr32(sp, r0);
    r1 = 0x404560u;
    r2 = r3;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001fdebc;
L_001fdef8:;
    r3 = 0xeu;
    _cfg_wr32(sp, r0);
    r1 = 0x404560u;
    r2 = r3;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001fdebc;
L_001fdf1c:;
    r3 = 0x24u;
    _cfg_wr32(sp, r0);
    r1 = 0x404560u;
    r2 = r3;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001fdebc;
    return r0;
};

// DECOMP_FUNC(0x0023610c, 308)
extern "C" u32 __h18_lift_0023610c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023610c");
extern "C" u32 __h18_lift_0023610c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r7 = r0;
    r5 = _cfg_rd32((r1 + 0x8u));
    r1 = (r2 >> 16u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = (r1 << 16u);
    if (!Z) { goto L_00236144; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r4);
    r0 = (r0) * (r2);
    r2 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) * (r2);
    r5 = (r0 >> 3u);
L_00236144:;
    r12 = 0x2010000u;
    r2 = 0x44e330u;
    r8 = 0x101u;
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    r3 = (r1) - (r12);
    r12 = _cfg_rd32(r2);
    r0 = 0x0u;
    if (Z) { goto L_0023621c; }
    if (N == V) { goto L_002361c8; }
    r0 = _cfg_sub_f(r1, (r8 << 16u), N, Z, C, V);
    if (!Z) { goto L_002361c4; }
    r3 = r5;
    r2 = r7;
    r1 = r8;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xcu));
    r6 = r0;
    r0 = (r4) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002361b8; }
    r1 = _cfg_add_f(r1, r0, N, Z, C, V);
    if (!Z) { r0 = r6; }
    if (Z) { goto L_002361b8; }
    r2 = r5;
    r0 = __h18_call_002acd38(r0, r1, r2, r3);
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_002c25f0(r0, r1, r2, r3);
L_002361b8:;
    _cfg_wr32((r4 + 0x18u), r6);
    r4 = (r4 + 0x18u);
    r0 = 0x10000u;
    _cfg_wr32((r4 + 0x4u), r0);
L_002361c4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002361c8:;
    (void)_cfg_sub_f(r3, 0x10000u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r3, 0x20000u, N, Z, C, V); }
    if (!Z) { goto L_002361c4; }
    r6 = (r1) & (0x30000u);
    r3 = r5;
    r2 = r7;
    r1 = r8;
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xcu));
    r7 = r0;
    r0 = (r4) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_add_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_00236210; }
    r2 = r5;
    r1 = r7;
    r0 = __h18_call_002a69b0(r0, r1, r2, r3);
L_00236210:;
    _cfg_wr32((r4 + 0x18u), r7);
    r4 = (r4 + 0x18u);
    _cfg_wr32((r4 + 0x4u), r6);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0023621c:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r4 = (r4 + 0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r1) + (r4); }
    r1 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c25f0(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x002b3b6c, 308)
extern "C" u32 __h18_lift_002b3b6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b3b6c");
extern "C" u32 __h18_lift_002b3b6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b3bc0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b3bc8; }
    r1 = _cfg_rd32((r1 + 0x8u));
    r3 = 0x40000001u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b3b98; }
    r0 = _cfg_rd32(r1);
    r0 = (r3) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (!Z) { r1 = 0x0u; }
L_002b3b98:;
    r0 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b3bb0; }
    r2 = _cfg_rd32(r0);
    r2 = (r3) & ~(r2); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = 0x0u; }
L_002b3bb0:;
    r1 = _cfg_rd32((r1 + 0x4cu));
    r0 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_002b3bc8; }
L_002b3bc0:;
    r0 = 0x1u;
    return r0;
L_002b3bc8:;
    r0 = 0x0u;
    return r0;
    r0 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = 0x0u;
    r5 = 0x4c6290u;
    r4 = _cfg_rd32((r5 + 0xa0u));
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = ((r0 << 3u)) - (r0);
    r8 = (r1) + ((r0 << 2u));
    r0 = __h18_call_0013af78(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x28u), r0);
    r1 = _cfg_rd32((r4 + 0x38u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b3c3c; }
    r2 = _cfg_rd8((r8 + 0x1u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b3c34; }
    r2 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002b3c3c; }
    r2 = _cfg_rd8((r4 + 0x3cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b3c3c; }
L_002b3c34:;
    r6 = r1;
    r7 = r0;
L_002b3c3c:;
    r2 = _cfg_rd8((r8 + 0x2u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b3c7c; }
    _cfg_wr8((r5 + 0x12u), r1);
    _cfg_wr8((r5 + 0x18u), r1);
    _cfg_wr8((r5 + 0x11u), r1);
L_002b3c58:;
    /* nop/hint */
    r0 = __h18_call_0013af88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002b3c98; }
    r0 = r7;
    r12 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_002b3c7c:;
    r2 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N == V) { _cfg_wr8((r5 + 0x11u), r1); }
    if (N != V) { r0 = __h18_call_002ba5f8(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_002b3c58;
L_002b3c98:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d1ae8, 308)
extern "C" u32 __h18_lift_002d1ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d1ae8");
extern "C" u32 __h18_lift_002d1ae8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r2 = r1;
    r7 = 0x447060u;
    r1 = r6;
    r4 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r4 + 0x40u));
    r0 = __h18_call_0027da20(r0, r1, r2, r3);
    r0 = __h18_call_0027d9b8(r0, r1, r2, r3);
    r2 = _cfg_rd8((r0 + 0x2u));
    r1 = _cfg_rd8s((r0 + 0x1u));
    r5 = r0;
    r0 = _cfg_rd8s(r0);
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    _cfg_wr32((r4 + 0x48u), r6);
    r1 = 0x447e88u;
    s[0] = 0x43340000u;
    _cfg_wr32((r0 + 0x4u), r6);
    r0 = _cfg_rd16s((r5 + 0x4u));
    r1 = _cfg_rd32(r1);
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((r1 + 0x1cu), s[1]);
    r0 = _cfg_rd16s((r5 + 0x6u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((r1 + 0x20u), s[1]);
    r0 = _cfg_rd16s((r5 + 0x8u));
    s[1] = r0;
    r0 = (r1) + (0x1cu);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((r1 + 0x24u), s[1]);
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r0 = (r1) + (0x28u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    _cfg_wr32((r1 + 0x4cu), s[0]);
    _cfg_wr32((r1 + 0x50u), s[0]);
    r1 = (r1) + (0x34u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r0 = __h18_call_0027054c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r1 = _cfg_rd32((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x65u, N, Z, C, V);
    if (!Z) { r3 = 0x0u; }
    if (Z) { r3 = 0xau; }
    if (Z) { r2 = 0x65u; }
    if (!Z) { r2 = r3; }
    r0 = __h18_call_0027b524(r0, r1, r2, r3);
    r0 = __h18_call_00266c58(r0, r1, r2, r3);
    r0 = (r4) + (0xecu);
    r0 = __h18_call_00264670(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x40u));
    r2 = _cfg_rd32((r4 + 0x48u));
    r1 = (r0) - (0x64u);
    r0 = (r4) + (0xecu);
    r0 = __h18_call_002668cc(r0, r1, r2, r3);
    r0 = (r4) + (0xecu);
    r0 = __h18_call_00266704(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = 0x3u;
    r2 = _cfg_rd32((r0 + 0xccu));
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { goto L_002d1bf8; }
    r3 = (r0) + (0xccu);
    r2 = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0xd4u), r2);
L_002d1bf8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r2 = (~(0x0u));
    r1 = r2;
    r0 = r2;
    return __h18_call_00276c24(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003dc110, 308)
extern "C" u32 __h18_lift_003dc110(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dc110");
extern "C" u32 __h18_lift_003dc110(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x3000u);
    sp = (sp) - (0x80u);
    _cfg_wr32((r0 + 0x2cu), r1);
    r4 = r1;
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x400928u;
    r2 = r4;
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r8 = r0;
    r6 = 0x0u;
L_003dc150:;
    r0 = ((r6 << 3u)) - (r6);
    r7 = (r8) + ((r0 << 2u));
    r7 = (r7) + (0x2000u);
    r7 = (r7) + (0x318u);
    r3 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N == V) { r12 = _cfg_rd32((r7 + 0x4u)); }
    if (N == V) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (N == V) { r0 = 0x0u; }
    if (N != V) { goto L_003dc1dc; }
L_003dc178:;
    r1 = (r0) + ((r0 << 2u));
    r1 = (r5) + ((r1 << 3u));
    r1 = (r1) + (0x190u);
    r2 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { r1 = _cfg_rd32((r1 + 0x8u)); }
    if (N == V) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (N != V) { goto L_003dc1a4; }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r12, N, Z, C, V); }
    if (Z) { goto L_003dc1dc; }
L_003dc1a4:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003dc178; }
    r0 = 0x0u;
L_003dc1b4:;
    r1 = (r0) + ((r0 << 2u));
    r1 = (r5) + ((r1 << 3u));
    r4 = (r1) + (0x190u);
    r1 = _cfg_rd32((r1 + 0x1b4u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { _cfg_logic_f((r1) & (0x4u), N, Z); }
    if (Z) { goto L_003dc1f0; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003dc1b4; }
L_003dc1dc:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003dc150; }
    sp = (sp) + (0x80u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003dc1f0:;
    r1 = 0x7u;
    r0 = sp;
    r0 = __h18_call_0029a2d0(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32(r7);
    r3 = (r4) + (0x10u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32((r7 + 0x4u));
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((r7 + 0x8u));
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = (r7) + (0xcu);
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
    r0 = _cfg_rd32((r7 + 0x18u));
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) | (0x2u);
    _cfg_wr32((r4 + 0x24u), r0);
    goto L_003dc1dc;
    return r0;
};

// DECOMP_FUNC(0x00328440, 312)
extern "C" u32 __h18_lift_00328440(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00328440");
extern "C" u32 __h18_lift_00328440(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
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
    r1 = 0x0u;
    r12 = r1;
    r7 = 0x447060u;
    r6 = 0x49f08cu;
    r5 = _cfg_rd32(r7);
L_00328458:;
    r2 = (r0) + (r12);
    r4 = 0x4u;
    { u32 _a = r2; u32 _wb = (r2 - 0x8u); r3 = _cfg_rd8s(_a); r2 = _wb; }
    r2 = (r2) + (0x8u);
    (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r6 + r1), r3); }
    r3 = _cfg_rd8s((r2 + 0x8u));
    if (!Z) { r1 = (r1) + (0x1u); }
L_00328478:;
    { u32 _a = (r2 + 0x10u); u32 _wb = (r2 + 0x10u); r8 = _cfg_rd8s(_a); r2 = _wb; }
    (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r6 + r1), r3); }
    if (!Z) { r1 = (r1) + (0x1u); }
    r3 = _cfg_rd8s((r2 + 0x8u));
    (void)_cfg_sub_f(r8, 0x9u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r6 + r1), r8); }
    if (!Z) { r1 = (r1) + (0x1u); }
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00328478; }
    r2 = (r12) + (0x48u);
    r12 = (r12) + (0x1u);
    r2 = _cfg_rd8s((r0 + r2));
    (void)_cfg_sub_f(r2, 0x9u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r6 + r1), r2); }
    if (!Z) { r1 = (r1) + (0x1u); }
    (void)_cfg_sub_f(r12, 0x8u, N, Z, C, V);
    if (N != V) { goto L_00328458; }
    r0 = _cfg_rd32((r5 + 0xa9cu));
    r4 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x1u; }
    if (!Z && (N == V)) { r9 = 0x0u; }
    if (Z || (N != V)) { goto L_00328528; }
L_003284dc:;
    r0 = _cfg_rd8((r6 + r4));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0032852c; }
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00328508; }
    r1 = (r4) + ((r4 << 4u));
    r0 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd8((r0 + 0xb30u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r0 + 0xb30u), r9); }
L_00328508:;
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_00265da4(r0, r1, r2, r3);
L_00328514:;
    r0 = _cfg_rd32((r5 + 0xa9cu));
    r4 = (r4) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003284dc; }
L_00328528:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0032852c:;
    r0 = _cfg_rd32((r5 + 0xa9cu));
    r1 = r4;
    r0 = __h18_call_0020fe3c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00328558; }
    r1 = (r4) + ((r4 << 4u));
    r0 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd8((r0 + 0xb30u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8((r0 + 0xb30u), r8); }
L_00328558:;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00265da4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00328514;
    return r0;
};

// DECOMP_FUNC(0x0021a444, 316)
extern "C" u32 __h18_lift_0021a444(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonFlash_func_0021a444");
extern "C" u32 __h18_lift_0021a444(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r5 = r0;
    sp = (sp) - (0xcu);
    r0 = _cfg_rd32((r0 + 0x38u));
    r9 = 0x472608u;
    r1 = _cfg_rd32((r5 + 0x40u));
    r2 = ((r0 << 3u)) - (r0);
    r2 = (r9) + ((r2 << 2u));
    r2 = _cfg_rd32((r2 + 0xcu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0021a554; }
    r6 = ((r0) & 0xFFFFu);
    r8 = r1;
    r0 = ((r6 << 3u)) - (r6);
    r1 = 0xd4au;
    r0 = (r9) + ((r0 << 2u));
    r7 = _cfg_rd32((r0 + 0x18u));
    r0 = 0x4101ccu;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (r7) + (0x50u);
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r4 = r0;
    r2 = (~(0x0u));
    _cfg_wr32((r4 + 0x30u), r2);
    r0 = (r0) + (0x50u);
    r3 = (r4) + (0x34u);
    r2 = 0x472520u;
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x40u), r0);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r2 = (r4) + (0x20u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r2 = r7;
    _cfg_wr32(r4, r1);
    _cfg_wr32((r4 + 0x4u), r1);
    s[0] = 0x3f800000u;
    _cfg_wr32((r4 + 0x8u), r1);
    _cfg_wr32((r4 + 0xcu), r1);
    _cfg_wr32((r4 + 0xcu), s[0]);
    _cfg_wr32((r4 + 0x10u), r1);
    _cfg_wr32((r4 + 0x14u), r1);
    _cfg_wr32((r4 + 0x18u), r1);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x1cu), s[0]);
    r1 = r8;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x38u));
    r0 = ((r0 << 3u)) - (r0);
    r0 = (r9) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x3cu), r0);
    r0 = _cfg_rd32((r5 + 0x38u));
    r0 = ((r0 << 3u)) - (r0);
    r1 = _cfg_rd32((r9 + (r0 << 2u)));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0021a548:;
    sp = (sp) + (0xcu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0021a554:;
    r0 = ((r0) & 0xFFFFu);
    r2 = 0x0u;
    r0 = __h18_call_002d16b8(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    goto L_0021a548;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
};

// DECOMP_FUNC(0x002533fc, 316)
extern "C" u32 __h18_lift_002533fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002533fc");
extern "C" u32 __h18_lift_002533fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025344c; }
    r0 = 0x49f91cu;
    r1 = 0x0u;
    r0 = _cfg_rd8((r0 + 0x22u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00253454; }
    r0 = _cfg_rd32((r4 + 0x20u));
    r2 = _cfg_rd32(r0);
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (!Z) { goto L_0025344c; }
    r2 = (r2) | (0x2u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r1);
L_0025344c:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00253454:;
    r0 = _cfg_rd8((r4 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025344c; }
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x20u));
    if (Z) { goto L_00253498; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_002534b8; }
    r2 = (r1) & ~(0x2u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r1);
    goto L_002534b8;
L_00253498:;
    r2 = _cfg_rd32(r0);
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (!Z) { goto L_002534b8; }
    r2 = (r2) | (0x2u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r1);
L_002534b8:;
    r0 = _cfg_rd32((r4 + 0x20u));
    r2 = (r4) + (0xcu);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    s[16] = 0x0u;
    r0 = _cfg_rd32((r4 + 0x20u));
    s[1] = _cfg_rd32((r4 + 0x18u));
    s[0] = s[16];
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    s[2] = s[0];
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x38u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0025344c; }
    r0 = _cfg_rd32((r4 + 0x20u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00287300(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x002e70c0, 320)
extern "C" u32 __h18_lift_002e70c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e70c0");
extern "C" u32 __h18_lift_002e70c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x9cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00269594(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x54u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e71d8; }
    r0 = 0x1u;
    r0 = __h18_call_002525d4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x9cu));
    lr = _cfg_rd32((r4 + 0xa0u));
    r6 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r7 = 0x4dad80u; }
    if (!C || Z) { goto L_002e71d8; }
L_002e7108:;
    r2 = _cfg_rd32(lr);
    r0 = _cfg_rd32((r2 + 0xcu));
    r1 = (r0) + (0x18u);
    r12 = (r0) + (0x14u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r0 = r3;
L_002e7120:;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r8 = _cfg_rd32(r1); }
    if (!Z) { (void)_cfg_sub_f(r8, r2, N, Z, C, V); }
    if (!Z) { r1 = (r1) + (0x4u); }
    if (!Z) { goto L_002e7120; }
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_002e7198; }
    r1 = (r0) + (0x4u);
    r3 = (r3) - (r1);
    r8 = _cfg_asr32(r3, 2u);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002e7198; }
    r8 = (r3 << 29u); _cfg_logic_f(r8, N, Z);
    if (!N) { goto L_002e716c; }
    r8 = _cfg_rd32(r1);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r8, r2, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r8); r0 = (r0 + 0x4u); }
L_002e716c:;
    r3 = _cfg_asr32(r3, 3u); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_002e7198; }
L_002e7174:;
    r8 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r8, r2, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r8); r0 = (r0 + 0x4u); }
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r8 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r8, r2, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r8); r0 = (r0 + 0x4u); }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002e7174; }
L_002e7198:;
    r1 = _cfg_rd32((r12 + 0x8u));
    _cfg_wr32((r12 + 0x8u), r0);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xcu), r5); }
    r0 = _cfg_rd32(r7);
    lr = (lr) + (0x1cu);
    r0 = (r0) - (0x1u);
    _cfg_wr32(r7, r0);
    r0 = _cfg_rd32((r4 + 0x9cu));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (C && !Z) { goto L_002e7108; }
L_002e71d8:;
    r0 = _cfg_rd32((r4 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r4;
    if (!Z) { _cfg_wr32((r4 + 0x54u), r5); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002c4360(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00321ba0, 320)
extern "C" u32 __h18_lift_00321ba0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00321ba0");
extern "C" u32 __h18_lift_00321ba0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[2] = 0x3f800000u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x84u);
    { u32 _b = r1;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    s[7] = s[2];
    s[8] = s[2];
    s[9] = s[2];
    s[3] = 0x0u;
    s[12] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    s[11] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[4]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) - (_cfg_f32(s[6]) * _cfg_f32(s[6])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) - (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) - (_cfg_f32(s[5]) * _cfg_f32(s[5])));
    s[10] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x3cu), s[2]);
    s[1] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0xcu), s[3]);
    s[13] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[0]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[0]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[0]));
    s[7] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x1cu), s[3]);
    _cfg_wr32((sp + 0x2cu), s[3]);
    _cfg_wr32((sp + 0x38u), s[3]);
    _cfg_wr32((sp + 0x34u), s[3]);
    _cfg_wr32((sp + 0x30u), s[3]);
    r12 = (sp) + (0x24u);
    s[8] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[8]));
    s[9] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[9]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[13]));
    s[10] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[6]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[5]));
    s[7] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    _cfg_wr32(sp, s[8]);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r3 = r0;
    _cfg_wr32((sp + 0x4u), s[10]);
    if (Z) { r1 = sp; }
    _cfg_wr32((sp + 0x8u), s[6]);
    _cfg_wr32((sp + 0x10u), s[0]);
    _cfg_wr32((sp + 0x14u), s[9]);
    _cfg_wr32((sp + 0x18u), s[7]);
    _cfg_wr32((sp + 0x20u), s[5]);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    if (Z) { goto L_00321ca8; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_00321c90; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { r3 = 0x0u; }
    if (Z) { goto L_00321cb0; }
L_00321c84:;
    sp = (sp) + (0x84u);
    r0 = r3;
    sp += 4u;
    return r0;
L_00321c90:;
    r2 = r0;
    r1 = sp;
    r0 = (sp) + (0x40u);
    r0 = __h18_call_00259b70(r0, r1, r2, r3);
    r1 = (sp) + (0x40u);
    r0 = r3;
L_00321ca8:;
    r0 = __h18_call_00259d6c(r0, r1, r2, r3);
    goto L_00321c84;
L_00321cb0:;
    r1 = r0;
    r2 = sp;
    r0 = (sp) + (0x40u);
    r0 = __h18_call_00259b70(r0, r1, r2, r3);
    r1 = (sp) + (0x40u);
    r0 = r3;
    r0 = __h18_call_00259d6c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00321c84;
    return r0;
};

// DECOMP_FUNC(0x0011008c, 328)
extern "C" u32 __h18_lift_0011008c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0011008c");
extern "C" u32 __h18_lift_0011008c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    sp = (sp) - (0x14u);
    r7 = r0;
    r8 = r1;
    r9 = r2;
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r0 = (sp) + (0x10u);
    _cfg_wr32(sp, r0);
    r3 = (sp) + (0x4u);
    r2 = (sp) + (0xcu);
    r1 = (sp) + (0x8u);
    r0 = (~(0x0u));
    r0 = __h18_call_0011d6b8(r0, r1, r2, r3);
    r1 = 0x1100c8u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    r4 = _cfg_rd32((sp + 0x4u));
    r0 = __h18_call_002bb608(r0, r1, r2, r3);
    r6 = 0x44e360u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x1u;
    if (Z) { goto L_00110134; }
L_001100e8:;
    /* nop/hint */
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_002bb5c4(r0, r1, r2, r3);
    r1 = 0x110104u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    r0 = _cfg_rd8(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001101b4; }
    _cfg_wr8((r6 + 0x1u), r5);
    r0 = __h18_call_00129af4(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0011d4ac(r0, r1, r2, r3);
L_00110134:;
    /* nop/hint */
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00110150; }
    r0 = __h18_call_002bb54c(r0, r1, r2, r3);
    _cfg_wr8((r6 + 0x4u), r5);
L_00110150:;
    r0 = 0x0u;
    r0 = __h18_call_002bb4d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0012a6ec(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r2 = r9;
    r1 = r8;
    r0 = r7;
    r0 = __h18_call_0011d610(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x11018cu;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bb4c0(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_001101b4:;
    r0 = 0x989680u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001100e8;
    return r0;
}

// DECOMP_FUNC(0x001dcd28, 328)
extern "C" u32 __h18_lift_001dcd28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001dcd28");
extern "C" u32 __h18_lift_001dcd28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r1 = 0x12345678u;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = __h18_call_001076d8(r0, r1, r2, r3);
    r0 = __h18_call_002fc16c(r0, r1, r2, r3);
    r0 = 0x4d9228u;
    s[16] = 0x0u;
    s[1] = 0x42c80000u;
    s[0] = 0x44160000u;
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r0 + 0x4u), s[1]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[17] = 0x3f800000u;
    r0 = (r0) + (0xcu);
    r1 = 0x1u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    _cfg_wr32((r0 + 0x8u), s[16]);
    r0 = (r0) + (0xcu);
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    r0 = (r0) + (0xcu);
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    r0 = (r0) + (0xcu);
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    r0 = 0x4d8d20u;
    r0 = __h18_call_002c2210(r0, r1, r2, r3);
    r3 = 0x4d9234u;
    r2 = (r3) + (0xcu);
    r1 = (r3) - (0xcu);
    r0 = (r2) - (0x520u);
    r0 = __h18_call_002c20a8(r0, r1, r2, r3);
    r0 = 0x4d8d20u;
    s[3] = 0x3fd55555u;
    r1 = 0x1u;
    s[2] = 0x46c80000u;
    s[1] = 0x41a00000u;
    s[0] = 0x41f00000u;
    r0 = __h18_call_002c1ffc(r0, r1, r2, r3);
    r0 = 0x4d8d20u;
    r0 = __h18_call_00298fec(r0, r1, r2, r3);
    r1 = 0x44ea80u;
    r0 = 0x0u;
    s[1] = s[16];
    r2 = (r1) + (0xda0u);
    _cfg_wr32((r1 + 0x28u), r2);
    r2 = 0x4d8bd0u;
    _cfg_wr32((r1 + 0xcu), r0);
    s[0] = s[16];
    _cfg_wr8(r2, r0);
    _cfg_wr8((r1 + 0x8u), r0);
    _cfg_wr8((r1 + 0x7u), r0);
    _cfg_wr8((r1 + 0x9u), r0);
    _cfg_wr8((r1 + 0x1u), r0);
    r1 = (r2) + (0x40u);
    _cfg_wr32(r1, r0);
    _cfg_wr32((r1 + 0x4u), r0);
    _cfg_wr32((r1 + 0x8u), r0);
    _cfg_wr32((r1 + 0xcu), r0);
    _cfg_wr32((r1 + 0xcu), s[17]);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002e70b0(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00235794, 328)
extern "C" u32 __h18_lift_00235794(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235794");
extern "C" u32 __h18_lift_00235794(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = __h18_call_002358dc(r0, r1, r2, r3);
    s[16] = s[0];
    r0 = _cfg_rd32((r4 + 0xcu));
    r5 = 0x0u;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00235800; }
    r1 = _cfg_rd32((r4 + 0x10u));
    r0 = (r4) + (0x10u);
    s[0] = s[16];
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    { u32 _a = (r4 + 0x14u); u32 _wb = (r4 + 0x14u); r1 = _cfg_rd32(_a); r4 = _wb; }
    if (Z) { r0 = r5; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1) + (r4); }
    r0 = __h18_lift_00235794(r0, r1, r2, r3);
    s[17] = s[0];
    s[0] = s[16];
    r0 = r5;
    r0 = __h18_lift_00235794(r0, r1, r2, r3);
    s[1] = s[0];
    s[0] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[1]));
L_002357f8:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_00235800:;
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { goto L_002357f8; }
    s[0] = s[16];
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_00235828; }
    { u32 _a = (r4 + 0x14u); u32 _wb = (r4 + 0x14u); r0 = _cfg_rd32(_a); r4 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r0) + (r4); }
    goto L_00235888;
L_00235828:;
    r3 = _cfg_rd32((r4 + 0x10u));
    r1 = (r4) + (0x14u);
    r0 = r1;
    r2 = (r1) + ((r3 << 2u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C && !Z) { r12 = (r1) + ((r3 << 2u)); }
    if (!C || Z) { goto L_00235878; }
L_00235844:;
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r0); }
    if (Z) { r2 = r5; }
    s[1] = _cfg_rd32((r2 + 0x4u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_0023586c; }
    r5 = r2;
    goto L_00235888;
L_0023586c:;
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (C && !Z) { goto L_00235844; }
L_00235878:;
    r0 = (r1) + ((r3 << 2u));
    { u32 _a = (r0 - 0x4u); u32 _wb = (r0 - 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1) + (r0); }
L_00235888:;
    s[0] = _cfg_rd32(r5);
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[16] = s[0]; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { s[0] = _cfg_rd32((r5 + 0xcu)); }
    if (!Z) { goto L_002357f8; }
    r1 = (r0) & (0xe0u);
    r2 = (r0) & (0x1cu);
    r0 = (r1 >> 5u);
    r1 = (r2 >> 2u);
    r2 = 0x471bc0u;
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[0]));
    r1 = (r2) + ((r1 << 5u));
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r0 = (r5) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x00229ca4, 332)
extern "C" u32 __h18_lift_00229ca4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00229ca4");
extern "C" u32 __h18_lift_00229ca4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r7 = 0x435d48u;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    r6 = 0x434278u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00229d38; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r3 = 0x0u;
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x20u));
    r2 = _cfg_rd16s((r0 + 0x6eu));
    if (Z) { goto L_00229d20; }
    r0 = _cfg_rd32(r7);
    r1 = 0x3u;
    r0 = __h18_call_0027e668(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00229d38; }
L_00229cfc:;
    r0 = _cfg_rd32(r5);
    r2 = 0x3c7u;
    r3 = _cfg_rd32((r6 + 0x4u));
    r1 = 0x18u;
    r0 = _cfg_rd32((r0 + 0x84u));
    r0 = (r0) * (r2);
    r0 = (r3) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00229d20:;
    r0 = _cfg_rd32(r7);
    r1 = 0x7u;
    r0 = __h18_call_0027e668(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00229cfc; }
L_00229d38:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r4 = 0x0u;
    r0 = (r0) + (0x100u);
    r1 = _cfg_rd16s((r0 + 0x4cu));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_00229d5c; }
    (void)_cfg_sub_f(r1, 0xdu, N, Z, C, V);
    if (Z) { goto L_00229db0; }
    goto L_00229dd4;
L_00229d5c:;
    r0 = _cfg_rd16s((r0 + 0x4eu));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x4bu)); }
    r1 = 0x44a8u;
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    r0 = _cfg_rd32(r5);
    if (!Z) { r4 = 0x1u; }
    r1 = _cfg_rd32((r1 + r0));
    _cfg_logic_f((r1) & (0x800u), N, Z);
    if (!Z) { goto L_00229dd4; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00229dd4; }
    r2 = _cfg_rd32((r0 + 0x84u));
    r0 = 0x3c7u;
    r3 = _cfg_rd32((r6 + 0x4u));
    r1 = 0xcu;
    r0 = (r2) * (r0);
    r0 = (r3) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00229db0:;
    r2 = _cfg_rd32(r5);
    r0 = 0x3c7u;
    r3 = _cfg_rd32((r6 + 0x4u));
    r1 = 0x8u;
    r2 = _cfg_rd32((r2 + 0x84u));
    r0 = (r2) * (r0);
    r0 = (r3) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00229dd4:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_00229c68(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0024ffbc, 332)
extern "C" u32 __h18_lift_0024ffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024ffbc");
extern "C" u32 __h18_lift_0024ffbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025000c; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_00250070; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_00250008; }
    s[0] = _cfg_rd32((r0 + 0x30u));
    s[1] = _cfg_rd32(r1);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x30u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x34u));
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x34u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_rd32((r0 + 0x38u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
L_00250004:;
    _cfg_wr32((r0 + 0x38u), s[0]);
L_00250008:;
    return r0;
L_0025000c:;
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    _cfg_wr32((r0 + 0x3cu), s[1]);
    _cfg_wr32((r0 + 0x28u), s[1]);
    _cfg_wr32((r0 + 0x14u), s[1]);
    _cfg_wr32(r0, s[1]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x24u), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x2cu), s[0]);
    _cfg_wr32((r0 + 0x38u), s[0]);
    _cfg_wr32((r0 + 0x34u), s[0]);
    _cfg_wr32((r0 + 0x30u), s[0]);
    r2 = _cfg_rd32(r1);
    _cfg_wr32((r0 + 0x30u), r2);
    r2 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r0 + 0x34u), r2);
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r0 + 0x38u), r1);
    return r0;
L_00250070:;
    s[0] = _cfg_rd32((r1 + 0x4u));
    s[6] = _cfg_rd32((r0 + 0x10u));
    s[2] = _cfg_rd32((r1 + 0x8u));
    s[3] = _cfg_rd32((r0 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    s[1] = _cfg_rd32((r0 + 0x30u));
    s[4] = _cfg_rd32(r1);
    s[5] = _cfg_rd32(r0);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[5])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x30u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x4u));
    s[6] = _cfg_rd32((r0 + 0x14u));
    s[2] = _cfg_rd32((r1 + 0x8u));
    s[3] = _cfg_rd32((r0 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    s[1] = _cfg_rd32((r0 + 0x34u));
    s[4] = _cfg_rd32(r1);
    s[5] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[5])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x34u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[6] = _cfg_rd32((r0 + 0x18u));
    s[2] = _cfg_rd32((r1 + 0x8u));
    s[4] = _cfg_rd32(r1);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[6]));
    s[3] = _cfg_rd32((r0 + 0x28u));
    s[0] = _cfg_rd32((r0 + 0x38u));
    s[5] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[5])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    goto L_00250004;
    return r0;
};

// DECOMP_FUNC(0x003c60d8, 332)
extern "C" u32 __h18_lift_003c60d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c60d8");
extern "C" u32 __h18_lift_003c60d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r3 = 0x0u;
    r0 = _cfg_rd32((r1 + 0x5cu));
    r2 = r3;
    r1 = 0x73u;
    r0 = __h18_call_0025c7c4(r0, r1, r2, r3);
    r1 = 0x435be8u;
    r2 = 0x8u;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = __h18_call_0025c550(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0025c524(r0, r1, r2, r3);
    r1 = 0x400544u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_00262b40(r0, r1, r2, r3);
    r5 = 0x4342c8u;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x634u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r1) & (0x20u);
    r2 = (((r1 >> 5u)) >= 32u ? 0u : ((r2) >> (((r1 >> 5u)) & 31u)));
    r1 = 0x0u;
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x634u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r1) & (0x40u);
    r2 = (((r1 >> 6u)) >= 32u ? 0u : ((r2) >> (((r1 >> 6u)) & 31u)));
    r1 = 0x1u;
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x634u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r1) & (0x80u);
    r2 = (((r1 >> 7u)) >= 32u ? 0u : ((r2) >> (((r1 >> 7u)) & 31u)));
    r1 = 0x2u;
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r1 = 0x4342ccu;
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = 0xau;
    r2 = (~(0x9u));
    s[0] = _cfg_rd32(r1);
    r1 = 0x3u;
    r0 = __h18_call_0022a4ec(r0, r1, r2, r3);
    r1 = 0x4342d0u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = 0xau;
    r2 = 0x0u;
    s[0] = _cfg_rd32(r1);
    r1 = 0x4u;
    r0 = __h18_call_0022a4ec(r0, r1, r2, r3);
    r6 = 0x3e7u;
    r0 = _cfg_rd32(r5);
    r1 = 0x5u;
    r3 = r6;
    r7 = (_cfg_asr32(r6, 10u)) - (r6);
    s[0] = _cfg_rd32(r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = r7;
    r0 = __h18_call_0022a4ec(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r3 = r6;
    r2 = r7;
    r1 = 0x6u;
    s[0] = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a4ec(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r3 = r6;
    r2 = r7;
    r1 = 0x7u;
    s[0] = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0022a4ec(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003cf0c0, 332)
extern "C" u32 __h18_lift_003cf0c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003cf0c0");
extern "C" u32 __h18_lift_003cf0c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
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
    r4 = r1;
    r7 = r0;
    r5 = 0x1u;
    r0 = _cfg_rd32((r1 + 0x28u));
    r10 = 0x435d18u;
    sp = (sp) - (0x28u);
    r1 = (r0) + (0x100u);
    r9 = 0x0u;
    r0 = _cfg_rd16s((r1 + 0x4cu));
    r8 = _cfg_rd16s((r1 + 0x4eu));
    r6 = r5;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003cf160; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { goto L_003cf124; }
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { goto L_003cf1b0; }
    r0 = r8;
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = r0; }
    if (Z) { goto L_003cf1dc; }
L_003cf124:;
    r0 = r8;
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 << 23u);
    r0 = (r0 >> 28u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    r0 = _cfg_rd32((r4 + 0x20u));
    if (Z) { r6 = 0x0u; }
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2au), N, Z);
    if (!Z) { r5 = (r6) ^ (0x1u); }
    if (!Z) { goto L_003cf1c0; }
    goto L_003cf1b8;
L_003cf160:;
    r2 = _cfg_rd32((r4 + 0x20u));
    r1 = _cfg_rd32(r7);
    r0 = _cfg_rd32(r2);
    _cfg_logic_f((r0) & (0x2au), N, Z);
    if (!Z) { r5 = 0x0u; }
    r0 = sp;
    r0 = __h18_call_002475e4(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r2 = _cfg_rd32((r4 + 0x20u));
    r1 = _cfg_rd32(r7);
    r6 = ((r0) & 0xFFFFu);
    r0 = sp;
    r0 = __h18_call_002475e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    _cfg_wr32(sp, r6);
    r3 = 0x0u;
    r1 = (r0) & (0xffu);
    r0 = _cfg_rd32(r10);
    r2 = r5;
    r0 = __h18_call_003dc334(r0, r1, r2, r3);
L_003cf1b0:;
    sp = (sp) + (0x28u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_003cf1b8:;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { r5 = r6; }
L_003cf1c0:;
    r0 = _cfg_rd32(r10);
    sp = (sp) + (0x28u);
    r3 = r9;
    r2 = r5;
    r1 = r8;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_003db7a8(r0, r1, r2, r3);
L_003cf1dc:;
    r0 = _cfg_rd32((r4 + 0x20u));
    r3 = r9;
    r1 = r8;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    r0 = _cfg_rd32(r10);
    if (!Z) { r5 = 0x0u; }
    sp = (sp) + (0x28u);
    r2 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_003db168(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003de838, 332)
extern "C" u32 __h18_lift_003de838(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003de838");
extern "C" u32 __h18_lift_003de838(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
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
    sp = (sp) - (0xcu);
    r5 = r0;
    r7 = r3;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r10 = 0x434290u;
    r9 = 0x4c4c4cffu;
    r6 = (r0) + (0x1c00u);
    r8 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r5)));
    r4 = 0x4u;
    r11 = 0x22u;
    r6 = (r6) + (0x298u);
L_003de868:;
    r1 = (r4) + ((r4 << 2u));
    r0 = _cfg_rd32(r6);
    r1 = (r1) + ((r4 << 6u));
    r5 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((r5 + 0x50u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x2u), N, Z); }
    if (Z) { goto L_003de928; }
    r0 = _cfg_rd32((r5 + 0xf8u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_003de928; }
    r1 = _cfg_rd16s((r5 + 0x62u));
    r0 = _cfg_rd16s((r7 + 0x62u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_003de928; }
    r0 = _cfg_rd32((r7 + 0xf0u));
    r1 = _cfg_rd32((r5 + 0xf0u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003de8c0; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (N == V) { goto L_003de928; }
L_003de8c0:;
    s[0] = _cfg_rd32((r5 + 0x14u));
    s[1] = _cfg_rd32((r7 + 0x14u));
    r0 = _cfg_rd32((sp + 0x14u));
    r3 = _cfg_rd32((sp + 0x10u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_003de940; }
    _cfg_wr32((sp + 0x4u), r0);
    r0 = 0x0u;
    r2 = r0;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r10);
    r1 = r8;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x5u));
    r1 = (r1) | (0x4u);
    _cfg_wr8((r0 + 0x5u), r1);
    _cfg_wr32((r0 + 0x14u), r5);
    _cfg_wr8((r0 + 0x4u), r11);
    r1 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r0 + 0x28u), r1);
    r1 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x4cu), r1);
L_003de91c:;
    r0 = _cfg_rd32((r5 + 0x50u));
    r0 = (r0) | (0x10000u);
    _cfg_wr32((r5 + 0x50u), r0);
L_003de928:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x36u, N, Z, C, V);
    if (N != V) { goto L_003de868; }
    sp = (sp) + (0x1cu);
    r0 = 0x1u;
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
L_003de940:;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = r8;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x5u));
    r1 = (r1) | (0x4u);
    _cfg_wr8((r0 + 0x5u), r1);
    r1 = 0x21u;
    _cfg_wr32((r0 + 0x14u), r5);
    _cfg_wr8((r0 + 0x4u), r1);
    r1 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x28u), r1);
    r0 = (r0 + 0x28u);
    _cfg_wr32((r0 + 0x24u), r9);
    goto L_003de91c;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
};

// DECOMP_FUNC(0x0023e030, 336)
extern "C" u32 __h18_lift_0023e030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023e030");
extern "C" u32 __h18_lift_0023e030(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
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
    r4 = r0;
    r7 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x14u));
    r8 = 0x433158u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023e0cc; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = 0x0u;
    r0 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r9 = (~(0x0u)); }
    if (Z || (N != V)) { goto L_0023e0cc; }
L_0023e064:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r6 = (r0) + ((r5 << 5u));
    r0 = _cfg_rd32((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023e0b8; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0023e0a8; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r2 = _cfg_rd32((r6 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002a6410(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0023e0b0;
L_0023e0a8:;
    /* nop/hint */
    r0 = __h18_call_002c0a6c(r0, r1, r2, r3);
L_0023e0b0:;
    r6 = (r6) + (0x18u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r9);
    }
L_0023e0b8:;
    r5 = (r5) + (0x1u);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0023e064; }
L_0023e0cc:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023e11c; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    r0 = _cfg_rd32(r8);
    if (Z) { goto L_0023e168; }
    r0 = __h18_call_0038a164(r0, r1, r2, r3);
L_0023e0f0:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r7);
    _cfg_wr32((r4 + 0x14u), r7);
    _cfg_wr32((r4 + 0x18u), r7);
    _cfg_wr32((r4 + 0x1cu), r7);
    _cfg_wr32((r4 + 0x20u), r7);
    _cfg_wr32((r4 + 0x24u), r7);
    _cfg_wr32((r4 + 0x28u), r7);
    _cfg_wr8((r4 + 0x3cu), r7);
    _cfg_wr8((r4 + 0x3du), r7);
L_0023e11c:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023e130; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r7);
L_0023e130:;
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023e144; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), r7);
L_0023e144:;
    r0 = _cfg_rd32((r4 + 0x44u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023e160; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x44u), r7);
L_0023e160:;
    _cfg_wr32((r4 + 0x4u), r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0023e168:;
    /* nop/hint */
    r0 = __h18_call_0038a344(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0023e0f0;
    return r0;
};

// DECOMP_FUNC(0x00102848, 340)
extern "C" u32 __h18_lift_00102848(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00102848");
extern "C" u32 __h18_lift_00102848(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r1 = 0x0u;
    r0 = 0x5u;
    r0 = __h18_call_002c5b04(r0, r1, r2, r3);
    r0 = 0xeu;
    r0 = __h18_call_002c4e28(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x5u;
    r0 = __h18_call_002c5ab8(r0, r1, r2, r3);
    r4 = 0x0u;
L_00102874:;
    r1 = r4;
    r0 = 0xeu;
    r0 = __h18_call_002c5ab8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00102874; }
    r0 = __h18_call_002c4c2c(r0, r1, r2, r3);
    r4 = 0x43e188u;
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = __h18_call_002c4c2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    /* nop */
    r0 = __h18_call_002c4c2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r0);
    r3 = _cfg_rd32((r4 + 0x4u));
    r6 = 0x1u;
    r1 = 0x6u;
    r2 = 0xcu;
    _cfg_wr8((r3 + 0x9u), r6);
    r3 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr8((r3 + 0x9u), r1);
    _cfg_wr8((r0 + 0x9u), r2);
    r0 = __h18_call_0010af84(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0010a748(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0010b350(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = 0x10a954u;
    r5 = 0x0u;
    r3 = r5;
    r1 = _cfg_rd32(r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = r5;
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = 0xeau;
    r0 = (0x102914u) + (0x74u);
    r0 = __h18_call_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr8((r0 + 0xa10u), r6);
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr8((r1 + 0xa10u), r5);
    r1 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr8((r1 + 0xa10u), r5);
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = 0x100u;
    r0 = __h18_call_002c4bf0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x200u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_002c4bf0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = 0x100u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_002c4bf0(r0, r1, r2, r3);
    r0 = 0x10efb4u;
    /* nop */
    r0 = __h18_call_0010ec4c(r0, r1, r2, r3);
    r0 = 0x10edd4u;
    /* nop */
    r0 = __h18_call_0010e5bc(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r0 = 0x10f060u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0010ec5c(r0, r1, r2, r3);
    return r0;
};

extern "C" u32 __h18_call_0029ebdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ebdc"); // 0x0029ebdc
extern "C" u32 __h18_call_002941b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002941b4"); // 0x002941b4
extern "C" u32 __h18_call_00295b9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295b9c"); // 0x00295b9c
extern "C" u32 __h18_call_00294568(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00294568"); // 0x00294568
// DECOMP_FUNC(0x0029ef34, 340)
extern "C" u32 __h18_lift_0029ef34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ef34");
extern "C" u32 __h18_lift_0029ef34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dd68u;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, r10);
    _cfg_wr32(sp + 28u, lr);
    r5 = _cfg_rd32(r0);
    r0 = (r5) + (0x6000u);
    r0 = (r0) + (0x214u);
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd8((r5 + 0x420u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0029ef6c; }
    r0 = (r5) + (0x9000u);
    r0 = (r0) + (0x2d4u);
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    r7 = r0;
L_0029ef6c:;
    r4 = 0x0u;
    r0 = (r5) + ((r7 << 1u));
    r9 = r4;
    r6 = (r0) + (0x6200u);
L_0029ef7c:;
    r0 = (r5) + ((r4 << 1u));
    r8 = (r0) + (0x6600u);
    r0 = _cfg_rd16((r8 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16((r6 + 0x78u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_0029efdc; }
    r1 = _cfg_rd16((r6 + 0x7au));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16((r6 + 0x7cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (!Z) { r1 = _cfg_rd16((r6 + 0x7eu)); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_0029efdc; }
    r0 = _cfg_rd16s((r8 + 0x60u));
    r1 = 0x1u;
    r0 = __h18_call_002941b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0029efdc; }
    r0 = _cfg_rd16s((r8 + 0x60u));
    r1 = 0x1u;
    r0 = __h18_call_00295b9c(r0, r1, r2, r3);
    _cfg_wr16((r8 + 0x60u), r9);
L_0029efdc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0029ef7c; }
    r6 = 0x0u;
    r8 = (r5) + (0x6600u);
L_0029eff0:;
    r0 = (r7) + (r6);
    r0 = (r5) + ((r0 << 1u));
    r9 = (r0) + (0x6200u);
    r0 = _cfg_rd16((r9 + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16((r8 + 0x60u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_0029f054; }
    r1 = _cfg_rd16((r8 + 0x62u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16((r8 + 0x64u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_0029f054; }
    r1 = _cfg_rd16((r8 + 0x66u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_0029f054; }
L_0029f034:;
    r0 = (r5) + ((r4 << 1u));
    r0 = (r0) + (0x6600u);
    r0 = _cfg_rd16((r0 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029f064; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0029f034; }
L_0029f054:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0029eff0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0029f064:;
    r0 = _cfg_rd16s((r9 + 0x78u));
    r1 = 0x1u;
    r0 = __h18_call_00294568(r0, r1, r2, r3);
    r0 = _cfg_rd16((r9 + 0x78u));
    r1 = (r5) + ((r4 << 1u));
    r1 = (r1) + (0x6600u);
    _cfg_wr16((r1 + 0x60u), r0);
    goto L_0029f054;
    return r0;
}
;

// DECOMP_FUNC(0x00358874, 340)
extern "C" u32 __h18_lift_00358874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00358874");
extern "C" u32 __h18_lift_00358874(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp = (sp) - (0xcu);
    r0 = 0x4e62a8u;
    r6 = r1;
    r5 = r0;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00358920; }
    r7 = 0x0u;
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    r3 = r6;
    r12 = _cfg_rd32((r0 + 0x24u));
    if (Z) { goto L_00358938; }
    r2 = 0xcu;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_0035890c; }
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r4);
    r3 = 0x8u;
    r2 = 0xcu;
    r12 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r3 = (r4) + (0x21cu);
    r2 = (r4) + (0x1fcu);
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_00239564(r0, r1, r2, r3);
L_0035890c:;
    r0 = r5;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_00358920:;
    r4 = 0xc8810beau;
    r0 = r5;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_00358938:;
    r2 = 0xdu;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_0035890c; }
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r4);
    r3 = 0x8u;
    r2 = 0xdu;
    r12 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r3 = (r4) + (0x3ccu);
    r2 = (r4) + (0x3acu);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_00239564(r0, r1, r2, r3);
    _cfg_wr32(sp, r7);
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = 0x0u;
    r2 = r3;
    r12 = _cfg_rd32((r0 + 0x28u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r0 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = r4; }
    if (N == V) { r0 = __h18_call_002392e0(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_0035890c;
    return r0;
};

// DECOMP_FUNC(0x003c481c, 340)
extern "C" u32 __h18_lift_003c481c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c481c");
extern "C" u32 __h18_lift_003c481c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r1 + 0x5cu));
    r3 = 0x0u;
    sp = (sp) - (0x8u);
    r2 = r3;
    r1 = 0x73u;
    r0 = __h18_call_0025c7c4(r0, r1, r2, r3);
    r1 = 0x434d48u;
    r2 = 0x7u;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = __h18_call_0025c550(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0025c524(r0, r1, r2, r3);
    r1 = 0x400568u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_00262b40(r0, r1, r2, r3);
    r1 = 0x435e00u;
    r5 = 0x0u;
    r6 = 0xffu;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    r2 = _cfg_rd8(r1);
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r5;
    r1 = r5;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r1 = 0x435e01u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd8(r1);
    r3 = 0x0u;
    r1 = 0x1u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r1 = 0x435e02u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd8(r1);
    r3 = 0x0u;
    r1 = 0x2u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r1 = 0x435e03u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd8(r1);
    r3 = 0x0u;
    r1 = 0x3u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r1 = 0x435e04u;
    r0 = 0x78u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32(r1);
    r3 = 0x0u;
    r1 = 0x4u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r1 = 0x435e08u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = 0x1u;
    r2 = 0x0u;
    s[0] = _cfg_rd32(r1);
    r1 = 0x5u;
    r0 = __h18_call_0022a4ec(r0, r1, r2, r3);
    r1 = 0x435e20u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = 0x1u;
    r2 = 0x0u;
    s[0] = _cfg_rd32(r1);
    sp = (sp) + (0x8u);
    r1 = 0x6u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0022a4ec(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003d8d60, 340)
extern "C" u32 __h18_lift_003d8d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003d8d60");
extern "C" u32 __h18_lift_003d8d60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x8u);
    r4 = r0;
    r12 = r2;
    r0 = 0x4u;
    r6 = r1;
    _cfg_wr32(sp, r0);
    r3 = 0x20u;
    r2 = 0x10u;
    r1 = 0xebu;
    r0 = r12;
    r0 = __h18_call_00263408(r0, r1, r2, r3);
    r2 = 0x193b28u;
    r1 = 0x192990u;
    r5 = r0;
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = __h18_call_00227394(r0, r1, r2, r3);
    r2 = 0x10u;
    r1 = 0xcu;
    r0 = r5;
    r0 = __h18_call_0022737c(r0, r1, r2, r3);
    r1 = 0x400688u;
    r0 = r5;
    r0 = __h18_call_00262b40(r0, r1, r2, r3);
    r1 = 0x40067cu;
    r0 = r5;
    r0 = __h18_call_002272d0(r0, r1, r2, r3);
    r1 = 0x40066cu;
    r0 = r5;
    r0 = __h18_call_002272d0(r0, r1, r2, r3);
    r1 = 0x40065cu;
    r0 = r5;
    r0 = __h18_call_002272d0(r0, r1, r2, r3);
    r1 = 0x40064cu;
    r0 = r5;
    r0 = __h18_call_002272d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x10u));
    r0 = 0x1e98u;
    r2 = (r1) + ((r1 << 2u));
    r0 = _cfg_rd32((r0 + r6));
    r2 = (r2) + ((r1 << 6u));
    r4 = (r0) + ((r2 << 2u));
    r0 = r6;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r1 = 0x3e7u;
    r2 = 0x0u;
    r3 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = _cfg_rd16((r0 + 0x2u));
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r3 = 0x3e8u;
    r6 = (r3) - (0x7d0u);
    s[0] = _cfg_rd32((r4 + 0xcu));
    r2 = r6;
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_0022a4ec(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x10u));
    r3 = 0x3e8u;
    r2 = r6;
    r1 = 0x2u;
    r0 = r5;
    r0 = __h18_call_0022a4ec(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x14u));
    r3 = 0x3e8u;
    r2 = r6;
    r1 = 0x3u;
    r0 = r5;
    r0 = __h18_call_0022a4ec(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x1u;
    return __h18_call_0025c524(r0, r1, r2, r3);
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
};

// DECOMP_FUNC(0x00293074, 344)
extern "C" u32 __h18_lift_00293074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00293074");
extern "C" u32 __h18_lift_00293074(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x435d90u;
    r2 = 0x1004u;
    r1 = 0x525u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (r2), N, Z);
    r0 = r1;
    if (Z) { goto L_002930e8; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002930bc; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xe4u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_002930bc:;
    r0 = 0x10u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002930dc; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xb3u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_002930dc:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xb4u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_002930e8:;
    /* nop */
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00293108; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xe5u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_00293108:;
    r0 = 0x10u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x7fu;
    if (Z) { goto L_0029316c; }
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0029314c; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00293140; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x34u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_00293140:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x35u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_0029314c:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00293160; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xc6u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_00293160:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xacu;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_0029316c:;
    /* nop */
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002931a0; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00293194; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x36u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_00293194:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x37u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_002931a0:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002931b4; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xc7u;
    return __h18_call_002b8b78(r0, r1, r2, r3);
L_002931b4:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0xadu;
    return __h18_call_002b8b78(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x002c5644, 352)
extern "C" u32 __h18_lift_002c5644(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c5644");
extern "C" u32 __h18_lift_002c5644(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r8 = r2;
    r10 = r0;
    r11 = r1;
    r0 = __h18_call_0011d11c(r0, r1, r2, r3);
    r5 = 0xc8a0cff0u;
    r6 = 0xe0a0cc08u;
    r7 = 0xc8a0cc02u;
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_002c56c4; }
    r9 = 0x0u;
    r1 = r9;
    r0 = r9;
    r0 = __h18_call_002c1320(r0, r1, r2, r3);
    r0 = 0x9u;
    r0 = __h18_call_002bb480(r0, r1, r2, r3);
L_002c5684:;
    /* nop/hint */
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r0 = (r9) ^ (0x1u);
    /* nop/hint */
    r0 = __h18_call_0011d7a8(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    r0 = r4;
    if (!Z) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r4, r7, N, Z, C, V); }
    if (Z) { goto L_002c573c; }
    r1 = 0x2c56c0u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
L_002c56c4:;
    /* nop/hint */
    r0 = __h18_call_0011d0e4(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002bb4d4(r0, r1, r2, r3);
L_002c56d8:;
    /* nop/hint */
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r2 = r8;
    r1 = r11;
    r0 = r10;
    r0 = __h18_call_0011d664(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    r0 = r4;
    if (!Z) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r4, r7, N, Z, C, V); }
    if (Z) { goto L_002c5768; }
    r1 = 0x2c5718u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bb4c0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x3" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x3u, r0, r1, r2, r3);
#endif

    r0 = r4;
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
L_002c573c:;
    r3 = 0xf4240u;
    r1 = 0xau;
    r12 = 0x0u;
    r2 = _cfg_asr32(r1, 31u);
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r3)); r0 = static_cast<u32>(_p); r4 = static_cast<u32>(_p >> 32); }
    r2 = r4 + (r2 * r3);
    r1 = r2 + (r1 * r12);
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002c5684;
L_002c5768:;
    r12 = 0xf4240u;
    r1 = 0xau;
    r3 = 0x0u;
    r2 = _cfg_asr32(r1, 31u);
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r12)); r0 = static_cast<u32>(_p); r4 = static_cast<u32>(_p >> 32); }
    r2 = r4 + (r2 * r12);
    r1 = r2 + (r1 * r3);
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002c56d8;
    return r0;
};

// DECOMP_FUNC(0x00343094, 352)
extern "C" u32 __h18_lift_00343094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00343094");
extern "C" u32 __h18_lift_00343094(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r1;
    r7 = r0;
    r0 = 0x44ea00u;
    r5 = r2;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r8 = r3;
    r1 = 0x0u;
    r6 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[1] = 0x0u;
    r0 = _cfg_rd8((r7 + 0xe4u));
    s[0] = 0x41800000u;
    s[4] = s[1];
    s[3] = _cfg_rd32((r5 + 0x4u));
    s[2] = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034312c; }
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_rd32(r4);
    s[6] = _cfg_rd32((r4 + 0x4u));
    s[7] = s[1];
    s[6] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[6]));
    s[5] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[5] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[5])));
    r0 = s[5];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (N != V) { s[2] = s[0]; }
    s[5] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[8] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[5])));
    s[5] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[6])));
    s[6] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[8]));
    _cfg_vcmp_f(s[6], s[7], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[2] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[0])); }
    if (!C) { s[1] = 0xbf000000u; }
    goto L_00343174;
L_0034312c:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    s[0] = _cfg_rd32(r4);
    s[6] = _cfg_rd32((r4 + 0x4u));
    s[7] = s[1];
    s[6] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[6]));
    s[5] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[5] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[5])));
    r0 = s[5];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (N != V) { s[2] = s[0]; }
    s[5] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[8] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[5])));
    s[5] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[6])));
    s[6] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[8]));
    _cfg_vcmp_f(s[6], s[7], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5])); }
    if (!C) { s[1] = 0x3f000000u; }
L_00343174:;
    r6 = (0x100u) - (r6);
    s[0] = r6;
    s[17] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[3]));
    s[18] = 0x3b800000u;
    s[19] = 0x3f800000u;
    r1 = r8;
    r0 = r1;
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    s[5] = s[19];
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[18]));
    r0 = __h18_call_002d5854(r0, r1, r2, r3);
    s[2] = r6;
    s[1] = s[17];
    s[0] = s[16];
    s[5] = s[19];
    r1 = r8;
    r0 = r1;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[4] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[18]));
    { u32 _b = r5;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002d5854(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x003bb410, 352)
extern "C" u32 __h18_lift_003bb410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003bb410");
extern "C" u32 __h18_lift_003bb410(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r4 = 0x0u;
    r0 = (~(0x0u));
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x20u);
    _cfg_wr8((r5 + 0x630u), r4);
    _cfg_wr8((r5 + 0x631u), r4);
    _cfg_wr8((r5 + 0x632u), r4);
    _cfg_wr32((r5 + 0xc58u), r4);
    _cfg_wr32((r5 + 0xc60u), r0);
    _cfg_wr32((r5 + 0xc5cu), r4);
    _cfg_wr32((r5 + 0xc64u), r0);
    r1 = (r5) + (0xc00u);
    _cfg_wr32((r5 + 0xc68u), r0);
    r1 = (r1) + (0x74u);
    _cfg_wr32((r5 + 0xc6cu), r0);
    _cfg_wr32((r5 + 0xc70u), r0);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r0 = (r5) + (0x400u);
    _cfg_wr32((r5 + 0xc7cu), r4);
    _cfg_wr32((r5 + 0xc80u), r4);
    _cfg_wr32((r5 + 0xc84u), r4);
    _cfg_wr32((r5 + 0xc88u), r4);
    _cfg_wr32((r5 + 0xc8cu), r4);
    _cfg_wr32((r5 + 0xc90u), r4);
    _cfg_wr32((r5 + 0xc94u), r4);
    _cfg_wr32((r5 + 0xc98u), r4);
    _cfg_wr32((r5 + 0xc9cu), r4);
    _cfg_wr32((r5 + 0xca0u), r4);
    _cfg_wr32((r5 + 0xca4u), r4);
    _cfg_wr32((r5 + 0xca8u), r4);
    _cfg_wr32((r5 + 0xcacu), r4);
    r0 = (r0) + (0x234u);
    _cfg_wr32((r5 + 0xcb0u), r4);
    r7 = r0;
    _cfg_wr32((r5 + 0xcb4u), r4);
    r0 = __h18_call_002c3344(r0, r1, r2, r3);
    r1 = 0x404ed8u;
    r0 = 0x38u;
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x14u), r1);
    r2 = 0x18u;
    _cfg_wr32((sp + 0xcu), r4);
    _cfg_wr32((sp + 0x10u), r4);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = (r1) - (0x18u);
    r2 = 0xcu;
    r1 = (r3) - (0xcu);
    r0 = r7;
    _cfg_wr32((sp + 0x8u), r4);
    r0 = __h18_call_002c32f8(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r8 = 0x15u;
L_003bb4e8:;
    r0 = ((r4 << 3u)) - (r4);
    s[0] = s[16];
    r0 = (r0) + ((r0 << 2u));
    r3 = r7;
    r0 = (r5) + ((r0 << 2u));
    r6 = (r0) + (0x400u);
    r6 = (r6) + (0x254u);
    r2 = 0x0u;
    r1 = 0x2au;
    r0 = r6;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = r6;
    r0 = __h18_call_002af854(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xau, N, Z, C, V);
    if (N != V) { goto L_003bb4e8; }
    s[0] = s[16];
    r0 = (r5) + (0x800u);
    r3 = r7;
    r2 = 0x0u;
    r1 = 0x2au;
    r0 = (r0) + (0x3ccu);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    sp = (sp) + (0x20u);
    r0 = (r5) + (0xa8u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_00233600(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x0024195c, 356)
extern "C" u32 __h18_lift_0024195c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024195c");
extern "C" u32 __h18_lift_0024195c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x0u;
    r6 = 0x43daa8u;
    r5 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r5 + 0xd5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_002419bc; }
    r0 = _cfg_rd32((r5 + 0xcf4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0xcf8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0xd04u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002a755c(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r6, r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002419bc:;
    r0 = r4;
    r0 = __h18_call_0026f25c(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x20u));
    r4 = (r4) + (0x1u);
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { r1 = (r1) & ~(0x10u); }
    if (!Z) { _cfg_wr8((r0 + 0x20u), r1); }
    (void)_cfg_sub_f(r4, 0xcu, N, Z, C, V);
    if (N != V) { goto L_002419bc; }
    r0 = __h18_call_001a9f2c(r0, r1, r2, r3);
    r0 = 0x25u;
    /* nop */
    r0 = __h18_call_002a497c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00252630(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xcecu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0xcf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0xcf4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0xcf8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0xcfcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0xd00u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0xd04u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002a755c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0xd08u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002a755c(r0, r1, r2, r3); }
    r1 = 0x0u;
    r0 = 0x39u;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r0 = 0x39u;
    /* nop */
    r0 = __h18_call_002aea7c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002ceca8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0xa0u);
    r0 = __h18_call_00220e60(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0xfu;
    _cfg_wr32(r6, r7);
    r0 = __h18_call_0029c650(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = 0x2du;
    return __h18_call_002911ec(r0, r1, r2, r3);
    return r0;
};

// End of Batch 43 C.
