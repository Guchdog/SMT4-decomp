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

extern "C" u32 __h18_call_002458d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002458d4"); // 0x002458d4
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_0029ec14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ec14"); // 0x0029ec14
extern "C" u32 __h18_call_00374260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00374260"); // 0x00374260
extern "C" u32 __h18_call_002a1ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1ac8"); // 0x002a1ac8
extern "C" u32 __h18_call_002a1b98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1b98"); // 0x002a1b98
extern "C" u32 __h18_call_002b96f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b96f0"); // 0x002b96f0
extern "C" u32 __h18_call_002a7060(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a7060"); // 0x002a7060
extern "C" u32 __h18_call_00393a00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00393a00"); // 0x00393a00
extern "C" u32 __h18_call_00152434(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00152434"); // 0x00152434
extern "C" u32 __h18_call_00231300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231300"); // 0x00231300
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002348e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002348e0"); // 0x002348e0
extern "C" u32 __h18_call_002348a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002348a0"); // 0x002348a0
extern "C" u32 __h18_call_00234840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00234840"); // 0x00234840
extern "C" u32 __h18_call_00231d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00231d60"); // 0x00231d60
extern "C" u32 __h18_call_003c3084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003c3084"); // 0x003c3084
extern "C" u32 __h18_call_00231178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00231178"); // 0x00231178


extern "C" u32 __h18_call_00221d08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00221d08"); // 0x00221d08
extern "C" u32 __h18_call_0022cb88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022cb88"); // 0x0022cb88
extern "C" u32 __h18_call_0022e310(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022e310"); // 0x0022e310
extern "C" u32 __h18_call_00230a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00230a90"); // 0x00230a90
extern "C" u32 __h18_call_00230aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00230aa8"); // 0x00230aa8
extern "C" u32 __h18_call_002338c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_002338c4"); // 0x002338c4
extern "C" u32 __h18_call_0023ec74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023ec74"); // 0x0023ec74
extern "C" u32 __h18_call_0024c500(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024c500"); // 0x0024c500
extern "C" u32 __h18_call_00263978(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_ShowMessage"); // 0x00263978
extern "C" u32 __h18_call_0028ec74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0028ec74"); // 0x0028ec74
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_0029e8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8c0"); // 0x0029e8c0
extern "C" u32 __h18_call_0029e8e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8e8"); // 0x0029e8e8
extern "C" u32 __h18_call_0029ec6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029ec6c"); // 0x0029ec6c
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a1a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1a08"); // 0x002a1a08
extern "C" u32 __h18_call_002a2570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2570"); // 0x002a2570
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002fb058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002fb058"); // 0x002fb058
extern "C" u32 __h18_call_00316ef4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00316ef4"); // 0x00316ef4
extern "C" u32 __h18_call_003a442c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a442c"); // 0x003a442c
extern "C" u32 __h18_call_003ad828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ad828"); // 0x003ad828
extern "C" u32 __h18_call_003bc2d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bc2d4"); // 0x003bc2d4
extern "C" u32 __h18_call_003bca9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bca9c"); // 0x003bca9c


extern "C" u32 __h18_call_00229bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00229bd0"); // 0x00229bd0
extern "C" u32 __h18_call_0027e1a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0027e1a0"); // 0x0027e1a0
extern "C" u32 __h18_call_00282a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00282a90"); // 0x00282a90
extern "C" u32 __h18_call_0029b0e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetSubState"); // 0x0029b0e0
extern "C" u32 __h18_call_002b902c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b902c"); // 0x002b902c
extern "C" u32 __h18_call_002b91c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b91c4"); // 0x002b91c4
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30


extern "C" u32 __h18_call_00225fa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00225fa0"); // 0x00225fa0
extern "C" u32 __h18_call_0022651c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022651c"); // 0x0022651c
extern "C" u32 __h18_call_0023d39c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d39c"); // 0x0023d39c
extern "C" u32 __h18_call_002a5078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a5078"); // 0x002a5078
extern "C" u32 __h18_call_002a89cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a89cc"); // 0x002a89cc
extern "C" u32 __h18_call_002a8a58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a8a58"); // 0x002a8a58
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4
extern "C" u32 __h18_call_003e42c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e42c0"); // 0x003e42c0
extern "C" u32 __h18_call_003e4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e4450"); // 0x003e4450


extern "C" u32 __h18_call_00227154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00227154"); // 0x00227154
extern "C" u32 __h18_call_002406ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002406ac"); // 0x002406ac
extern "C" u32 __h18_call_00250800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250800"); // 0x00250800
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_002bd630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd630"); // 0x002bd630
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_0034c9f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034c9f4"); // 0x0034c9f4
extern "C" u32 __h18_call_0034cb1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034cb1c"); // 0x0034cb1c
extern "C" u32 __h18_call_0034cb7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034cb7c"); // 0x0034cb7c
extern "C" u32 __h18_call_0034d67c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034d67c"); // 0x0034d67c
extern "C" u32 __h18_call_0034d750(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034d750"); // 0x0034d750
extern "C" u32 __h18_call_00379f0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379f0c"); // 0x00379f0c
extern "C" u32 __h18_call_0037b7d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b7d4"); // 0x0037b7d4


extern "C" u32 __h18_call_00245e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00245e2c"); // 0x00245e2c
extern "C" u32 __h18_call_00255318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255318"); // 0x00255318
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_0029960c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029960c"); // 0x0029960c
extern "C" u32 __h18_call_002a8190(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8190"); // 0x002a8190
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002b5b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5b44"); // 0x002b5b44
extern "C" u32 __h18_call_002b5b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5b94"); // 0x002b5b94
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_0035fa18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035fa18"); // 0x0035fa18


extern "C" u32 __h18_call_002469c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002469c0"); // 0x002469c0
extern "C" u32 __h18_call_00246a4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246a4c"); // 0x00246a4c
extern "C" u32 __h18_call_00246a74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00246a74"); // 0x00246a74
extern "C" u32 __h18_call_0024972c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParts_func_0024972c"); // 0x0024972c
extern "C" u32 __h18_call_0024c60c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024c60c"); // 0x0024c60c
extern "C" u32 __h18_call_0024fe64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effParts_func_0024fe64"); // 0x0024fe64
extern "C" u32 __h18_call_00250440(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00250440"); // 0x00250440
extern "C" u32 __h18_call_0025c888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c888"); // 0x0025c888
extern "C" u32 __h18_call_00262bd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00262bd4"); // 0x00262bd4
extern "C" u32 __h18_call_002bcf50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bcf50"); // 0x002bcf50
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_002de8d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002de8d0"); // 0x002de8d0
extern "C" u32 __h18_call_002f31bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f31bc"); // 0x002f31bc


extern "C" u32 __h18_call_002b5f90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5f90"); // 0x002b5f90


extern "C" u32 __h18_call_0022602c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022602c"); // 0x0022602c
extern "C" u32 __h18_call_00226138(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00226138"); // 0x00226138
extern "C" u32 __h18_call_002b6030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b6030"); // 0x002b6030
extern "C" u32 __h18_call_002b626c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b626c"); // 0x002b626c
extern "C" u32 __h18_call_002b6410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b6410"); // 0x002b6410
extern "C" u32 __h18_call_002b646c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b646c"); // 0x002b646c
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_003570a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003570a4"); // 0x003570a4
extern "C" u32 __h18_call_003e2688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003e2688"); // 0x003e2688
extern "C" u32 __h18_call_003e2aa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e2aa4"); // 0x003e2aa4
extern "C" u32 __h18_call_003e2ba0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003e2ba0"); // 0x003e2ba0



extern "C" u32 AsdSequence_func_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c59b8
extern "C" u32 battle_func_00250800(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00250800
extern "C" u32 battle_func_002553ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002553ec
extern "C" u32 battle_func_00256ad8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00256ad8
extern "C" u32 battle_func_00256b04(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00256b04
extern "C" u32 battle_func_00256b80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00256b80
extern "C" u32 battle_func_0028ec78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028ec78
extern "C" u32 battle_func_00293074(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293074
extern "C" u32 battle_func_002931cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002931cc
extern "C" u32 battle_func_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf41c
extern "C" u32 camp_func_00256a50(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00256a50
extern "C" u32 camp_func_0028c850(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028c850
extern "C" u32 camp_func_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a89e4
extern "C" u32 camp_func_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a8a08
extern "C" u32 camp_func_002b9364(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b9364
extern "C" u32 camp_func_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4c00
extern "C" u32 engine_func_0021f480(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0021f480
extern "C" u32 engine_func_0022af30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022af30
extern "C" u32 engine_func_002310d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002310d8
extern "C" u32 engine_func_0023494c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023494c
extern "C" u32 engine_func_00246a4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00246a4c
extern "C" u32 engine_func_00259510(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00259510
extern "C" u32 engine_func_0028753c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028753c
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_002b5bcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b5bcc
extern "C" u32 engine_func_002bc300(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bc300
extern "C" u32 engine_func_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf86c
extern "C" u32 engine_func_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0bcc
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 engine_func_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b30
extern "C" u32 engine_func_002c583c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c583c
extern "C" u32 engine_func_002c5978(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5978
extern "C" u32 engine_func_002e0dd0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002e0dd0
extern "C" u32 func_00138e38(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00138e38
extern "C" u32 func_00206184(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00206184
extern "C" u32 func_0022a498(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022a498
extern "C" u32 func_00231060(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00231060
extern "C" u32 func_00250960(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00250960
extern "C" u32 func_0026f294(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026f294
extern "C" u32 func_002a260c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a260c
extern "C" u32 func_002a263c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a263c
extern "C" u32 func_002c5f50(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5f50
extern "C" u32 func_002c87d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c87d0
extern "C" u32 func_002d5544(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002d5544
extern "C" u32 func_002eba94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002eba94
extern "C" u32 func_0031f6a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0031f6a0
extern "C" u32 func_0034236c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0034236c
extern "C" u32 func_00356fa8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00356fa8
extern "C" u32 func_00357048(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00357048
extern "C" u32 func_003574f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003574f8
extern "C" u32 func_00376fe0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00376fe0
extern "C" u32 func_0037bf4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037bf4c
extern "C" u32 func_003e6b80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e6b80
extern "C" u32 func_003e6bec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e6bec
extern "C" u32 script_vm_func_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0019dfbc
extern "C" u32 script_vm_func_00242a80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00242a80
extern "C" u32 script_vm_func_002458d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002458d4
extern "C" u32 script_vm_func_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027eb98
extern "C" u32 script_vm_func_00287afc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00287afc
extern "C" u32 script_vm_func_00289770(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289770
extern "C" u32 script_vm_func_002897dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002897dc
extern "C" u32 script_vm_func_002897fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002897fc
extern "C" u32 script_vm_func_002b5b44(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b5b44
extern "C" u32 script_vm_func_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b66ec
extern "C" u32 script_vm_func_002b6700(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6700
extern "C" u32 script_vm_func_002bd9ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd9ec
extern "C" u32 shop_func_002ae64c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae64c
extern "C" u32 shop_func_002ae650(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae650
extern "C" u32 ui_func_0022602c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022602c
extern "C" u32 ui_func_00226138(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00226138
extern "C" u32 ui_func_0022af18(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022af18
extern "C" u32 ui_func_00243e8c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00243e8c
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bcf58
extern "C" u32 ui_func_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3b00
extern "C" u32 ui_func_00357a28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00357a28


extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 engine_func_00287590(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00287590
extern "C" u32 engine_func_002bcf50(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bcf50
extern "C" u32 engine_func_002e7e94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002e7e94
extern "C" u32 engine_func_002f3120(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002f3120
extern "C" u32 func_0021e354(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0021e354
extern "C" u32 ui_func_003226b0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003226b0
extern "C" u32 ui_func_00323c00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00323c00


extern "C" void PlaceWin_ShowMessage();
extern "C" void Status_GetSubState();
extern "C" void Tbb_GetGlobalSubTable();
extern "C" void Tbb_GetPayloadData();
extern "C" void Tbb_GetRowCount();
extern "C" void battle_func_00229bd0();
extern "C" void battle_func_0027e1a0();
extern "C" void battle_func_00282a90();
extern "C" void battle_func_002a5078();
extern "C" void battle_func_002ae3f0();
extern "C" void battle_func_002b087c();
extern "C" void battle_func_002c00b4();
extern "C" void camp_func_00152434();
extern "C" void camp_func_0022cb88();
extern "C" void camp_func_0022e310();
extern "C" void camp_func_00230aa8();
extern "C" void camp_func_00231d60();
extern "C" void camp_func_00234840();
extern "C" void camp_func_002348a0();
extern "C" void camp_func_002348e0();
extern "C" void camp_func_0023ec74();
extern "C" void camp_func_0029e8c0();
extern "C" void camp_func_0029e8e8();
extern "C" void camp_func_0029ec14();
extern "C" void camp_func_0029f10c();
extern "C" void camp_func_002a8190();
extern "C" void camp_func_002bb490();
extern "C" void camp_func_002bf6d0();
extern "C" void camp_func_003bc2d4();
extern "C" void camp_func_003bca9c();
extern "C" void effParts_func_0024972c();
extern "C" void effParts_func_0024fe64();
extern "C" void engine_func_00227154();
extern "C" void engine_func_002469c0();
extern "C" void engine_func_00246a74();
extern "C" void engine_func_0024c60c();
extern "C" void engine_func_00250440();
extern "C" void engine_func_0025c888();
extern "C" void engine_func_00262bd4();
extern "C" void engine_func_0029960c();
extern "C" void engine_func_002a8a58();
extern "C" u32 engine_func_002b5124(void*, void*);
extern "C" void engine_func_002b5148();
extern "C" void engine_func_002b626c();
extern "C" void engine_func_002b6410();
extern "C" u32 engine_func_002b96f0(u32 group, u32 subindex);
extern "C" void engine_func_002bb218();
extern "C" void engine_func_002bd630();
extern "C" void engine_func_002c3a24();
extern "C" void engine_func_002c3aa8();
extern "C" void engine_func_002c5ff4();
extern "C" void engine_func_002de8d0();
extern "C" void engine_func_002f31bc();
extern "C" void engine_func_002fb058();
extern "C" void engine_func_00316ef4();
extern "C" void engine_func_0034c9f4();
extern "C" void engine_func_0034cb1c();
extern "C" void engine_func_00374260();
extern "C" void func_00225fa0();
extern "C" void func_0022651c();
extern "C" void func_00231300();
extern "C" void func_0023d39c();
extern "C" void func_002406ac();
extern "C" void func_0024c500();
extern "C" void func_002a1a08();
extern "C" void func_002a1ac8();
extern "C" void func_002a1b98();
extern "C" void func_002a2570();
extern "C" void func_002a7060();
extern "C" void func_002a89cc();
extern "C" void func_002b5f90();
extern "C" void func_0034cb7c();
extern "C" void func_0034d67c();
extern "C" void func_0034d750();
extern "C" void func_0035fa18();
extern "C" void func_00379f0c();
extern "C" void func_0037b7d4();
extern "C" void func_003ad828();
extern "C" void func_003c3084();
extern "C" void func_003e42c0();
extern "C" void func_003e4450();
extern "C" void scrScriptProcess_func_002972f8();
extern "C" void script_vm_func_00221d08();
extern "C" void script_vm_func_00230a90();
extern "C" void script_vm_func_00245e2c();
extern "C" void script_vm_func_00255318();
extern "C" void script_vm_func_002b5b94();
extern "C" u32 script_vm_func_002b8b78(u32 request);
extern "C" void script_vm_func_002b91c4();
extern "C" void script_vm_func_002c0ba8();
extern "C" void shop_func_0028ec74();
extern "C" void shop_func_003a442c();
extern "C" void ui_func_00231178();
extern "C" void ui_func_00282b94();
extern "C" void ui_func_0029ec6c();
extern "C" void ui_func_002a0678();
extern "C" u32 ui_func_002a63f8(u32 group, u32 subindex);
extern "C" void ui_func_002b6030();
extern "C" void ui_func_002b646c();
extern "C" s32 ui_func_002b902c(u32 id);
extern "C" void ui_func_00393a00();
extern "C" void ui_func_003e2688();
extern "C" void ui_func_003e2ba0();
extern "C" void unite_func_002338c4();

// DECOMP_FUNC(0x00300538, 472)
extern "C" u32 ui_func_00300538(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[292];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 292));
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
    sp = (sp) - (0x6cu);
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x60u), r0);
    r0 = 0x1u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x64u), r0);
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = script_vm_func_0027eb98(r0, r1, r2, r3);
    r11 = 0x51eb851fu;
    r4 = 0x0u;
    r8 = r4;
    r9 = 0x1u;
    r10 = (~(0x0u));
    _cfg_wr32((sp + 0x54u), r0);
L_0030057c:;
    /* nop */
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r4) + ((r4 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r5 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003006e8; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_003006e8; }
    r0 = _cfg_rd16s((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003006e8; }
    r0 = _cfg_rd32((sp + 0x64u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003005dc; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003005fc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r6 = _cfg_rd32((sp + 0x60u)); }
    goto L_00300618;
L_003005dc:;
    r0 = 0x1b6u;
    r1 = _cfg_rd16s((r0 + r5));
    r0 = _cfg_rd32((sp + 0x60u));
    r0 = (r1) * (r0);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r11)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 5u)) >= 32u ? 31u : (_cfg_asr32(r0, 5u)));
    r6 = (r1) - (_cfg_asr32(r0, 31u));
    goto L_00300618;
L_003005fc:;
    r0 = 0x1b4u;
    r1 = _cfg_rd16s((r0 + r5));
    r0 = _cfg_rd32((sp + 0x60u));
    r0 = (r1) * (r0);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r11)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 5u)) >= 32u ? 31u : (_cfg_asr32(r0, 5u)));
    r6 = (r1) - (_cfg_asr32(r0, 31u));
L_00300618:;
    r7 = (r5) + (0x100u);
    r0 = _cfg_rd16s((r7 + 0xb4u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z || (N != V)) { r6 = (r0) - (0x1u); }
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = func_00250960(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = ui_func_00293c98(r0, r1, r2, r3);
    r2 = (r0) + (0x1c00u);
    r0 = _cfg_rd16s((r5 + 0x8u));
    r2 = (r2) + (0x298u);
    r1 = (sp) + (0x38u);
    r2 = _cfg_rd32(r2);
    r3 = (r0) + ((r0 << 2u));
    r0 = (r3) + ((r0 << 6u));
    _cfg_wr32((sp + 0x44u), r9);
    r2 = (r2) + ((r0 << 2u));
    r0 = (((r4 << 3u)) >= 32u ? 0u : ((r0) << (((r4 << 3u)) & 31u)));
    _cfg_wr32((sp + 0x34u), r0);
    _cfg_wr32((sp + 0x48u), r9);
    { u32 _a = (sp + 0x4cu); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    _cfg_wr32((sp + 0x40u), r8);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    _cfg_wr32((sp + 0x2cu), r0);
    _cfg_wr32((sp + 0x28u), r8);
    _cfg_wr32((sp + 0x30u), r0);
    { u32 _a = (sp + 0x20u); _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    _cfg_wr32((sp + 0x14u), r8);
    _cfg_wr32((sp + 0x18u), r8);
    _cfg_wr32((sp + 0x1cu), r8);
    r0 = _cfg_rd16s((r7 + 0xb6u));
    r3 = _cfg_rd16s((r7 + 0xb4u));
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0xcu), r3);
    r3 = 0x0u;
    r1 = _cfg_rd32((sp + 0x54u));
    r0 = r3;
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x8u), r10);
    r0 = battle_func_002553ec(r0, r1, r2, r3);
    r3 = 0x0u;
    _cfg_wr32((sp + 0x4u), r8);
    r2 = 0x1000185u;
    r1 = _cfg_rd32((sp + 0x54u));
    r0 = r3;
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x8u), r8);
    r0 = battle_func_00250800(r0, r1, r2, r3);
L_003006e8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0030057c; }
    sp = (sp) + (0x6cu);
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
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0030a878, 28)
extern "C" u32 func_0030a878(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x49f91cu + 0x28u)));
    u32 t1 = engine_func_00287590(t0, a1, a2, a3);
    return 0x1u;
}
// DECOMP_FUNC(0x0030a894, 24)
extern "C" u32 func_0030a894(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((0x49f91cu + 0x48u)) = static_cast<u32>(0x0u);
    return 0x1u;
}
// DECOMP_FUNC(0x0030a914, 76)
extern "C" u32 engine_func_0030a914(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_002c583c(r0, r1, r2, r3);
    r0 = engine_func_0028753c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030a954; }
    r0 = 0x49f91cu;
    r2 = 0x4u;
    r1 = _cfg_rd32((r0 + 0x2fcu));
    r1 = (r1) - (0xc8u);
    _cfg_wr16(sp, r1);
    r0 = _cfg_rd32((r0 + 0x300u));
    r1 = sp;
    _cfg_wr16((sp + 0x2u), r0);
    r0 = 0xeu;
    r0 = AsdSequence_func_002c59b8(r0, r1, r2, r3);
L_0030a954:;
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031c2f4, 32)
extern "C" u32 battle_func_0031c2f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x49f91cu + 0x74u)));
    u32 t1 = battle_func_0028df54(t0, a1, a2, a3);
    u32 t2 = func_0021e354(t1, 0u, 0u, 0u);
    return 0x1u;
}
// DECOMP_FUNC(0x0031c380, 68)
extern "C" u32 engine_func_0031c380(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = engine_func_00259510(r0, r1, r2, r3);
    r2 = 0x49f91cu;
    r12 = 0x1u;
    r1 = r0;
    r3 = (r2) + (0x100u);
    _cfg_wr8((r2 + 0xfeu), r12);
    r0 = (r2) + (0x104u);
    _cfg_wr16(r3, r4);
    r0 = engine_func_002bf86c(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031d624, 128)
extern "C" u32 script_vm_func_0031d624(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = 0x49fb1cu;
    r5 = _cfg_rd16s((r4 + 0x7au));
    r0 = func_002c87d0(r0, r1, r2, r3);
    r1 = 0x44cd88u;
    r2 = _cfg_rd32(r1);
    r1 = 0x447e70u;
    r2 = _cfg_rd32((r2 + 0x10u));
    r1 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r1 + 0x10u));
    r3 = (r2) + (r1);
    r1 = 0x447e58u;
    r2 = 0x55555556u;
    r0 = (r0) + (r3);
    r1 = _cfg_rd32(r1);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r0))); r0 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r0 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd16s((r4 + 0x7cu));
    r2 = (r2) - (_cfg_asr32(r2, 31u));
    r0 = (r0) + (r2);
    r0 = (r5) - (r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { r0 = r1; }
    r1 = 0x49f91cu;
    _cfg_wr32((r1 + 0x1c4u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031e984, 60)
extern "C" u32 ui_func_0031e984(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x8u;
    r4 = 0x44fca8u;
    r0 = _cfg_rd32((r0 + 0xcu));
    r2 = (r4) + (0x14u);
    r1 = (r4) - (0x180u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = (r0) + (0x24u);
    r2 = _cfg_rd32((r0 + 0x8cu));
    r0 = ui_func_00243e8c(r0, r1, r2, r3);
    r1 = (r4) - (0x300u);
    r4 = (r4) + (0x14u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031e9c0, 88)
extern "C" u32 engine_func_0031e9c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44f858u + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0xcu)));
    u32 t2 = (t1 + t0);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x14u)));
    u32 t4 = engine_func_00246a4c(t3, t2, a2, a3);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x14u)));
    u32 t6 = engine_func_002f3120(t5, t4, 0u, 0u);
    u32 t7 = (0x44f858u - 0x318u);
    *reinterpret_cast<u32*>((t7 + 0xcu)) = static_cast<u32>(0x0u);
    u32 t8 = engine_func_002bcf50(t6, t4, t7, 0u);
    *reinterpret_cast<u32*>((0x44ea80u + 0x38u)) = static_cast<u32>(0x44f858u);
    return 0x0u;
}
// DECOMP_FUNC(0x0031ea18, 384)
extern "C" u32 __h18_lift_0031ea18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0031ea18");
extern "C" u32 __h18_lift_0031ea18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x44ea80u;
    r7 = 0x44f858u;
    r1 = _cfg_rd32((r6 + 0xcu));
    r0 = _cfg_rd32((r7 + 0xcu));
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((r6 + 0x14u));
    r0 = __h18_call_00246a4c(r0, r1, r2, r3);
    r5 = r0;
    _cfg_wr32((r6 + 0x24u), r0);
    r0 = 0x4d8b40u;
    r2 = 0x90u;
    r1 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = 0x4d8ca0u;
    r2 = 0x80u;
    r1 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x90u));
    _cfg_wr32((r6 + 0x1cu), r0);
    r0 = r5;
    r0 = __h18_call_002469c0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V);
    if (Z) { goto L_0031ea9c; }
    r0 = _cfg_rd32((r6 + 0x1cu));
    r0 = __h18_call_0024c60c(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0xcu));
    r1 = r0;
    r2 = _cfg_rd32((r4 + 0x10u));
    r0 = r3;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
L_0031ea9c:;
    r1 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031eab8; }
    r3 = _cfg_rd16((r4 + 0x8u));
    r2 = _cfg_rd32((r4 + 0x10u));
    r0 = _cfg_rd32((r6 + 0x1cu));
    r0 = __h18_call_0024972c(r0, r1, r2, r3);
L_0031eab8:;
    r0 = _cfg_rd32((r6 + 0x1cu));
    r0 = __h18_call_0024fe64(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_00250440(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x18u), r4);
    r0 = _cfg_rd32((r5 + 0x90u));
    r8 = 0x44f4d4u;
    r12 = 0x0u;
    r5 = 0xdu;
    r1 = _cfg_rd16((r0 + 0x4u));
    r2 = _cfg_rd16((r0 + 0xcu));
    r4 = r12;
L_0031eaec:;
    r0 = _cfg_rd32((r8 + (r12 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0031eb28; }
L_0031eb00:;
    r9 = _cfg_rd16((r3 + 0x4u));
    (void)_cfg_sub_f(r9, r1, N, Z, C, V);
    if (Z) { r3 = _cfg_rd16((r3 + 0x8u)); }
    if (Z) { (void)_cfg_sub_f(r3, r2, N, Z, C, V); }
    if (!Z) { goto L_0031eb1c; }
    r0 = _cfg_rd32((r0 + 0x4u));
    goto L_0031eb3c;
L_0031eb1c:;
    r3 = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0 + 0x1cu);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0031eb00; }
L_0031eb28:;
    r0 = (r12) + (0x1u);
    r12 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r12, r5, N, Z, C, V);
    if (!C) { goto L_0031eaec; }
    r0 = r4;
L_0031eb3c:;
    _cfg_wr32((r6 + 0x38u), r0);
    _cfg_wr32((r0 + 0x34u), r7);
    r2 = (r6) + (0x54u);
    _cfg_wr32((r6 + 0x4cu), r4);
    r1 = 0x1u;
    _cfg_wr32((r6 + 0x50u), r4);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32((r6 + 0x60u), r4);
    _cfg_wr32((r6 + 0x64u), r4);
    _cfg_wr32((r6 + 0x68u), r4);
    r0 = _cfg_rd32((r6 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031eb7c; }
    r1 = 0x3u;
    r0 = __h18_call_00262bd4(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x20u), r4);
L_0031eb7c:;
    r0 = 0x800000u;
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
// DECOMP_FUNC(0x0031eb98, 64)
extern "C" u32 ui_func_0031eb98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x8u;
    r4 = 0x44fca8u;
    r0 = _cfg_rd32((r0 + 0xcu));
    r2 = (r4) + (0x14u);
    r1 = (r4) - (0x180u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = (r0) + (0x50u);
    r2 = _cfg_rd32((r0 + 0xb8u));
    r0 = (r0) + (0x2cu);
    r0 = ui_func_00243e8c(r0, r1, r2, r3);
    r1 = (r4) - (0x300u);
    r4 = (r4) + (0x14u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031ecb0, 68)
extern "C" u32 script_vm_func_0031ecb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x43df98u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031ecec; }
    r0 = _cfg_rd32(r0);
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031ecec; }
    r0 = _cfg_rd32(r4);
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x164u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_0031ecec:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00321ce0, 172)
extern "C" u32 func_00321ce0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x98u));
    sp = (sp) - (0x8u);
    r6 = 0x1u;
    r5 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = 0xfffffeb6u;
    r3 = 0x4u;
    r1 = r5;
    r0 = (r4) + (0x90u);
    r0 = func_0026f294(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x9cu), r6); }
    if (!Z) { goto L_00321d28; }
    r0 = _cfg_rd32((r4 + 0x98u));
    r1 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x98u), r1);
L_00321d28:;
    r0 = _cfg_rd8((r4 + 0x9cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00321d7c; }
    r0 = 0x3u;
    _cfg_wr32((r4 + 0x104u), r0);
    r0 = 0x0u;
    r1 = 0x4u;
    _cfg_wr32((r4 + 0x48u), r0);
    _cfg_wr32((r4 + 0x110u), r1);
    _cfg_wr8((r4 + 0x4cu), r0);
    _cfg_wr32((r4 + 0x5cu), r0);
    _cfg_wr8((r4 + 0x60u), r0);
    _cfg_wr32((r4 + 0x70u), r0);
    _cfg_wr8((r4 + 0x74u), r0);
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr8((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x34u), r0);
    _cfg_wr8((r4 + 0x38u), r0);
    _cfg_wr8((r4 + 0x128u), r6);
    r5 = 0x2u;
    _cfg_wr8((r4 + 0x12au), r0);
L_00321d7c:;
    sp = (sp) + (0x8u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00323b58, 80)
extern "C" u32 engine_func_00323b58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44f858u + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0xcu)));
    u32 t2 = (t1 + t0);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x14u)));
    u32 t4 = engine_func_00246a4c(t3, t2, a2, a3);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x14u)));
    u32 t6 = engine_func_002e7e94(t5, t4, 0u, 0u);
    u32 t7 = (0x44f858u - 0x2e0u);
    *reinterpret_cast<u32*>((t7 + 0xcu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((0x44ea80u + 0xcu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((0x44f858u + 0xcu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((0x44ea80u + 0x38u)) = static_cast<u32>(0x44f858u);
    return 0x0u;
}
// DECOMP_FUNC(0x00323ba8, 60)
extern "C" u32 ui_func_00323ba8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x8u;
    r4 = 0x44fca8u;
    r0 = _cfg_rd32((r0 + 0xcu));
    r2 = (r4) + (0x14u);
    r1 = (r4) - (0x180u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = (r0) + (0x24u);
    r2 = _cfg_rd32((r0 + 0x8cu));
    r0 = ui_func_00243e8c(r0, r1, r2, r3);
    r1 = (r4) - (0x300u);
    r4 = (r4) + (0x14u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003240b4, 64)
extern "C" u32 engine_func_003240b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = engine_func_00259510(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x49f91cu;
    r2 = 0x1u;
    _cfg_wr8((r0 + 0x145u), r2);
    _cfg_wr32((r0 + 0x148u), r4);
    r0 = (r0 + 0x148u);
    r0 = (r0) + (0x4u);
    r0 = engine_func_002bf86c(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003240f4, 68)
extern "C" u32 engine_func_003240f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    if (t0 == 0x0u) { *reinterpret_cast<u8*>((0x49f91cu + 0x11cu)) = static_cast<u8>(0x0u); }
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((0x49f91cu + 0x11cu)) = static_cast<u8>(0x1u); }
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    if (t1 == 0x0u) { *reinterpret_cast<u8*>((0x49f91cu + 0x11du)) = static_cast<u8>(0x0u); }
    if (t1 != 0x0u) { *reinterpret_cast<u8*>((0x49f91cu + 0x11du)) = static_cast<u8>(0x1u); }
    return 0x1u;
}
// DECOMP_FUNC(0x0032490c, 500)
extern "C" u32 __h18_lift_0032490c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0032490c");
extern "C" u32 __h18_lift_0032490c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x44ea80u;
    r7 = 0x44f858u;
    r1 = _cfg_rd32((r6 + 0xcu));
    r0 = _cfg_rd32((r7 + 0xcu));
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((r6 + 0x14u));
    r0 = __h18_call_00246a4c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0x90u));
    r4 = r0;
    r0 = _cfg_rd32((r6 + 0x14u));
    r0 = __h18_call_002f31bc(r0, r1, r2, r3);
    r5 = r0;
    r1 = r4;
    _cfg_wr32((r6 + 0x24u), r0);
    r0 = __h18_call_002bcf50(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x98u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { r2 = r4; }
    if (Z) { goto L_0032496c; }
    r1 = _cfg_rd32((r4 + 0x94u));
    r0 = _cfg_rd32((r6 + 0x14u));
    r0 = __h18_call_002de8d0(r0, r1, r2, r3);
    r2 = r0;
L_0032496c:;
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = r5;
    r0 = __h18_call_0025c888(r0, r1, r2, r3);
    r0 = 0x4d8b40u;
    r2 = 0x90u;
    r1 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = 0x4d8ca0u;
    r2 = 0x80u;
    r1 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x90u));
    _cfg_wr32((r6 + 0x1cu), r0);
    r0 = r5;
    r0 = __h18_call_002469c0(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    r4 = r0;
    r0 = (r5) + (0x9cu);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1bu, N, Z, C, V);
    if (Z) { goto L_003249e0; }
    r0 = _cfg_rd32((r6 + 0x1cu));
    r0 = __h18_call_0024c60c(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0xcu));
    r1 = r0;
    r2 = _cfg_rd32((r4 + 0x10u));
    r0 = r3;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
L_003249e0:;
    r1 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003249fc; }
    r3 = _cfg_rd16((r4 + 0x8u));
    r2 = _cfg_rd32((r4 + 0x10u));
    r0 = _cfg_rd32((r6 + 0x1cu));
    r0 = __h18_call_0024972c(r0, r1, r2, r3);
L_003249fc:;
    r0 = _cfg_rd32((r6 + 0x1cu));
    r0 = __h18_call_0024fe64(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_00250440(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x18u), r4);
    r0 = _cfg_rd32((r5 + 0x90u));
    r8 = 0x44f4d4u;
    r2 = 0x0u;
    r5 = 0xdu;
    r1 = _cfg_rd16((r0 + 0x4u));
    r3 = _cfg_rd16((r0 + 0xcu));
    r4 = r2;
L_00324a30:;
    r0 = _cfg_rd32((r8 + (r2 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00324a6c; }
L_00324a44:;
    r9 = _cfg_rd16((r12 + 0x4u));
    (void)_cfg_sub_f(r9, r1, N, Z, C, V);
    if (Z) { r12 = _cfg_rd16((r12 + 0x8u)); }
    if (Z) { (void)_cfg_sub_f(r12, r3, N, Z, C, V); }
    if (!Z) { goto L_00324a60; }
    r0 = _cfg_rd32((r0 + 0x4u));
    goto L_00324a80;
L_00324a60:;
    r12 = _cfg_rd32((r0 + 0x1cu));
    r0 = (r0 + 0x1cu);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00324a44; }
L_00324a6c:;
    r0 = (r2) + (0x1u);
    r2 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r2, r5, N, Z, C, V);
    if (!C) { goto L_00324a30; }
    r0 = r4;
L_00324a80:;
    _cfg_wr32((r6 + 0x38u), r0);
    _cfg_wr32((r0 + 0x34u), r7);
    r0 = _cfg_rd32((r6 + 0x14u));
    r0 = __h18_call_00246a74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    if (C && !Z) { r1 = (r0) - (0x15u); }
    if (C && !Z) { _cfg_wr32((r6 + 0xcu), r1); }
    if (C && !Z) { r0 = 0x14u; }
    if (!C || Z) { r0 = (r0) - (0x1u); }
    if (!C || Z) { _cfg_wr32((r6 + 0xcu), r4); }
    _cfg_wr32((r7 + 0xcu), r0);
    r1 = (r6) + (0x54u);
    _cfg_wr32((r6 + 0x4cu), r4);
    r0 = 0x1u;
    _cfg_wr32((r6 + 0x50u), r4);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32((r6 + 0x60u), r4);
    _cfg_wr32((r6 + 0x64u), r4);
    _cfg_wr32((r6 + 0x68u), r4);
    r0 = _cfg_rd32((r6 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00324ae4; }
    r1 = 0x3u;
    r0 = __h18_call_00262bd4(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x20u), r4);
L_00324ae4:;
    r0 = 0x800000u;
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
// DECOMP_FUNC(0x00324b00, 60)
extern "C" u32 ui_func_00324b00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x8u;
    r4 = 0x44fca8u;
    r0 = _cfg_rd32((r0 + 0xcu));
    r2 = (r4) + (0x14u);
    r1 = (r4) - (0x240u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = (r0) + (0x24u);
    r2 = _cfg_rd32((r0 + 0x34u));
    r0 = ui_func_00243e8c(r0, r1, r2, r3);
    r1 = (r4) - (0x300u);
    r4 = (r4) + (0x14u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0032716c, 68)
extern "C" u32 ui_func_0032716c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x8u;
    r4 = 0x44fca8u;
    r0 = _cfg_rd32((r0 + 0xcu));
    r2 = (r4) + (0x14u);
    r1 = (r4) - (0x180u);
    r0 = (r0) + (0x1cu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = (r0) + (0x50u);
    r2 = _cfg_rd32((r0 + 0xb8u));
    r0 = (r0) + (0x2cu);
    r0 = ui_func_00243e8c(r0, r1, r2, r3);
    r1 = (r4) - (0x300u);
    r4 = (r4) + (0x14u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00328748, 68)
extern "C" u32 ui_func_00328748(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x8u;
    r4 = 0x44fca8u;
    r0 = _cfg_rd32((r0 + 0xcu));
    r2 = (r4) + (0x14u);
    r1 = (r4) - (0xc0u);
    r0 = (r0) + (0x44u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = (r0) + (0x50u);
    r2 = _cfg_rd32((r0 + 0xb8u));
    r0 = (r0) + (0x2cu);
    r0 = ui_func_00243e8c(r0, r1, r2, r3);
    r1 = (r4) - (0x300u);
    r4 = (r4) + (0x14u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003287ec, 180)
extern "C" u32 ui_func_003287ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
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
    r0 = 0x44f858u;
    r1 = _cfg_rd32((r5 + 0xcu));
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((r5 + 0x14u));
    r0 = engine_func_00246a4c(r0, r1, r2, r3);
    r1 = 0x4d8b40u;
    r2 = 0x90u;
    r0 = ui_func_002bcf58(r0, r1, r2, r3);
    r1 = 0x4d8b40u;
    r2 = 0x80u;
    r0 = (r1) + (0x160u);
    r0 = ui_func_002bcf58(r0, r1, r2, r3);
    r2 = 0x4d8b40u;
    r1 = 0x1u;
    _cfg_wr8((r5 + 0x6u), r1);
    r0 = 0x44f708u;
    r2 = _cfg_rd32((r2 + 0x68u));
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (Z) { goto L_0032886c; }
    r3 = (r0) + (0x14u);
    r2 = 0x3u;
    r1 = (r0) - (0x120u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x0u; }
    if (!Z && (N == V)) { _cfg_wr32((r0 + 0xcu), r1); }
    goto L_00328884;
L_0032886c:;
    r2 = 0x44f630u;
    r3 = 0x9u;
    { u32 _a = (r0 + 0x14u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r2 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r0 + 0xcu), r1); }
L_00328884:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003288a0, 112)
extern "C" u32 ui_func_003288a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44f858u + 0xcu)));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x14u)));
    u32 t3 = (t1 + t0);
    u32 t4 = engine_func_00246a4c(t2, t3, t0, a3);
    u32 t5 = ui_func_002bcf58(0x4d8b40u, t4, 0x90u, 0u);
    u32 t6 = ui_func_00323c00(0x4d8b40u, 0x1u, 0u, 0u);
    u32 t7 = ui_func_002bcf58(t4, 0x4d8b40u, 0x90u, 0u);
    u32 t8 = ((t6 & 0x1u) != 0u) ? ((t6 | 0x800000u)) : (t6);
    return t8;
}
// DECOMP_FUNC(0x00328930, 60)
extern "C" u32 ui_func_00328930(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = 0x8u;
    r4 = 0x44fca8u;
    r0 = _cfg_rd32((r0 + 0xcu));
    r2 = (r4) + (0x14u);
    r1 = (r4) - (0x180u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = (r0) + (0x24u);
    r2 = _cfg_rd32((r0 + 0x8cu));
    r0 = ui_func_00243e8c(r0, r1, r2, r3);
    r1 = (r4) - (0x300u);
    r4 = (r4) + (0x14u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00328c5c, 112)
extern "C" u32 ui_func_00328c5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44f858u + 0xcu)));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x14u)));
    u32 t3 = (t1 + t0);
    u32 t4 = engine_func_00246a4c(t2, t3, t0, a3);
    u32 t5 = ui_func_002bcf58(0x4d8b40u, t4, 0x90u, 0u);
    u32 t6 = ui_func_003226b0(0x4d8b40u, 0x1u, 0u, 0u);
    u32 t7 = ui_func_002bcf58(t4, 0x4d8b40u, 0x90u, 0u);
    u32 t8 = ((t6 & 0x1u) != 0u) ? ((t6 | 0x800000u)) : (t6);
    return t8;
}
// DECOMP_FUNC(0x00333ce0, 76)
extern "C" u32 script_vm_func_00333ce0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x15eu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { goto L_00333d1c; }
    r0 = script_vm_func_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00333d20; }
    r0 = _cfg_rd8((r0 + 0x6u));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { goto L_00333d1c; }
    r0 = 0x49f91cu;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_00333d20; }
L_00333d1c:;
    r0 = 0x0u;
L_00333d20:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00336dcc, 84)
extern "C" u32 func_00336dcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x0u;
L_00336dd0:;
    r2 = (r0) + ((r3 << 2u));
    r2 = (r2) + (0x4400u);
    r2 = (r2) + (0x5cu);
    r12 = _cfg_rd16s(r2);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (Z) { goto L_00336e04; }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00336e00; }
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x10u, N, Z, C, V);
    if (N != V) { goto L_00336dd0; }
    return r0;
L_00336e00:;
    _cfg_wr16(r2, r1);
L_00336e04:;
    r0 = _cfg_rd16((r2 + 0x2u));
    r1 = 0xffffu;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C) { r0 = (r0) + (0x1u); }
    if (!C) { _cfg_wr16((r2 + 0x2u), r0); }
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0033b9d4, 152)
extern "C" u32 script_vm_func_0033b9d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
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
    r7 = r1;
    r0 = _cfg_rd16((r0 + 0x46u));
    r6 = r2;
    r0 = camp_func_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16((r4 + 0x46u));
    r0 = script_vm_func_002458d4(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x51eb851fu;
    r2 = _cfg_rd32((r5 + 0x2cu));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r0)) * static_cast<s64>(static_cast<s32>(r1))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = (((r2 << 18u)) >= 32u ? 0u : ((r1) << (((r2 << 18u)) & 31u)));
    r2 = _cfg_asr32(r2, (_cfg_asr32(r0, 7u)) >= 32u ? 31u : (_cfg_asr32(r0, 7u)));
    r0 = (r2) - (_cfg_asr32(r0, 31u));
    r5 = (r0) + ((r1 >> 25u));
    r0 = 0x6u;
    r0 = battle_func_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x28u); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_0033ba60; }
L_0033ba34:;
    r0 = 0x63u;
    r0 = engine_func_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x0u)); }
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_0033ba54; }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0033ba54:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (N != V) { goto L_0033ba34; }
L_0033ba60:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0033ba6c, 188)
extern "C" u32 __h18_lift_0033ba6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033ba6c");
extern "C" u32 __h18_lift_0033ba6c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r2;
    r9 = _cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r10 = r0;
    if (Z || (N != V)) { goto L_0033bb1c; }
    r0 = _cfg_rd16((r10 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16((r10 + 0x46u));
    r0 = __h18_call_002458d4(r0, r1, r2, r3);
    r1 = 0x10624dd3u;
    r2 = _cfg_rd32((r4 + 0x2cu));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = (r2) & (0x7fu);
    r2 = _cfg_asr32(r0, 5u);
    r0 = (r2) - (_cfg_asr32(r0, 31u));
    r7 = (r0) + (r1);
    r0 = 0x5u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r7) + (0x1eu); }
    r6 = 0x0u;
L_0033bac4:;
    r0 = 0x63u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (~(0x0u)); }
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (N != V) { r5 = (r10) + (0x34u); }
    if (N != V) { r4 = 0x0u; }
    if (N == V) { goto L_0033bb10; }
L_0033bae4:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_0033bb04; }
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
L_0033bb04:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0033bae4; }
L_0033bb10:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r9, N, Z, C, V);
    if (N != V) { goto L_0033bac4; }
L_0033bb1c:;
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
    return r0;
}
// DECOMP_FUNC(0x00348e68, 512)
extern "C" u32 script_vm_func_00348e68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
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
    r5 = r0;
    r9 = r1;
    r0 = engine_func_002adf14(r0, r1, r2, r3);
    r7 = r0;
    r0 = engine_func_002adf14(r0, r1, r2, r3);
    r0 = (r0) + (0x800u);
    r10 = 0xffffu;
    r8 = _cfg_rd16((r0 + 0x40u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { r10 = (r7) + (0x800u); }
    if (Z) { r6 = 0x0u; }
    if (Z) { r10 = (r10) + (0x7au); }
    if (Z) { goto L_00348f54; }
    r0 = r8;
    r0 = script_vm_func_00287afc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00348f50; }
    r0 = r8;
    r0 = script_vm_func_002b6700(r0, r1, r2, r3);
    r7 = (r7) + (0x800u);
    r4 = r0;
    r7 = (r7) + (0x7au);
    r6 = 0x0u;
    r0 = engine_func_002c2b1c(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0x0u;
L_00348ed4:;
    r1 = (r4) + ((r0 << 3u));
    r3 = (r1) + (0x100u);
    r12 = _cfg_rd16((r3 + 0x6cu));
    (void)_cfg_sub_f(r12, 0x2u, N, Z, C, V);
    if (Z) { r3 = _cfg_rd16((r3 + 0x6eu)); }
    if (Z) { (void)_cfg_sub_f(r3, r5, N, Z, C, V); }
    if (!Z) { goto L_00349054; }
    r3 = (r7) + ((r0 << 1u));
    r12 = (r4) + ((r0 << 3u));
    r0 = _cfg_rd16((r3 + 0x2u));
    r12 = _cfg_rd32((r12 + 0x170u));
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    if (!C) { r6 = 0x1u; }
    r0 = (r0) + (r9);
    (void)_cfg_sub_f(r10, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_00349044; }
    r12 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr16((r3 + 0x2u), r12);
    if (Z) { goto L_00348f50; }
    r0 = _cfg_rd32((r1 + 0x170u));
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    r0 = (r2) + (0x1000u);
    if (C) { _cfg_wr16((r0 + 0x64u), r5); }
    if (!C) { _cfg_wr16((r0 + 0x66u), r5); }
L_00348f38:;
    /* nop */
    r0 = engine_func_002adf14(r0, r1, r2, r3);
    r0 = (r0) + ((r8 << 2u));
    r1 = _cfg_rd8((r0 + 0x202u));
    r1 = (r1) | (0x2u);
    _cfg_wr8((r0 + 0x202u), r1);
L_00348f50:;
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
L_00348f54:;
    r0 = ((r6 << 3u)) - (r6);
    r0 = (r7) + ((r0 << 1u));
    r0 = (r0) + (0x800u);
    r8 = _cfg_rd16((r0 + 0x42u));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_00349014; }
    r0 = r8;
    r0 = script_vm_func_002b6700(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x6u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00349014; }
    r4 = r0;
    r11 = 0x0u;
    r0 = engine_func_002c2b1c(r0, r1, r2, r3);
    r12 = r0;
    r0 = 0x0u;
L_00348f94:;
    r2 = (r4) + ((r0 << 3u));
    r1 = (r2) + (0x100u);
    r3 = _cfg_rd16((r1 + 0x6cu));
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd16((r1 + 0x6eu)); }
    if (Z) { (void)_cfg_sub_f(r1, r5, N, Z, C, V); }
    if (!Z) { goto L_00349034; }
    r1 = (r10) + ((r0 << 1u));
    r3 = (r4) + ((r0 << 3u));
    r0 = _cfg_rd16((r1 + 0x2u));
    r3 = _cfg_rd32((r3 + 0x170u));
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    r3 = 0xffffu;
    if (!C) { r11 = 0x1u; }
    r0 = (r0) + (r9);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_00349024; }
    r0 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    _cfg_wr16((r1 + 0x2u), r0);
    if (Z) { goto L_00349014; }
    r1 = _cfg_rd32((r2 + 0x170u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r1 = (r12) + (0x1000u);
    if (C) { _cfg_wr16((r1 + 0x64u), r5); }
    if (!C) { _cfg_wr16((r1 + 0x66u), r5); }
L_00348ffc:;
    /* nop */
    r0 = engine_func_002adf14(r0, r1, r2, r3);
    r0 = (r0) + ((r8 << 2u));
    r1 = _cfg_rd8((r0 + 0x202u));
    r1 = (r1) | (0x2u);
    _cfg_wr8((r0 + 0x202u), r1);
L_00349014:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00348f54; }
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
L_00349024:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    _cfg_wr16((r1 + 0x2u), r3);
    if (!Z) { goto L_00348ffc; }
    goto L_00349014;
L_00349034:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00348f94; }
    goto L_00349014;
L_00349044:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr16((r3 + 0x2u), r10);
    if (!Z) { goto L_00348f38; }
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
L_00349054:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00348ed4; }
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
// DECOMP_FUNC(0x0034de5c, 220)
extern "C" u32 __h18_lift_0034de5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034de5c");
extern "C" u32 __h18_lift_0034de5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x94u);
    r0 = __h18_call_003570a4(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x47e554u;
    r0 = __h18_call_002b6030(r0, r1, r2, r3);
    r4 = r0;
    r0 = sp;
    r0 = __h18_call_002b646c(r0, r1, r2, r3);
    r0 = sp;
    r0 = __h18_call_002b6410(r0, r1, r2, r3);
    r5 = 0x0u;
    r1 = 0x2u;
    r0 = 0xeu;
    _cfg_wr8((sp + 0x18u), r1);
    _cfg_wr8((sp + 0x1du), r0);
    _cfg_wr8((sp + 0x2au), r5);
    r1 = r4;
    r0 = sp;
    _cfg_wr8((sp + 0x2bu), r5);
    _cfg_wr8((sp + 0x2cu), r5);
    r0 = __h18_call_002b626c(r0, r1, r2, r3);
    r2 = 0xf0201u;
    r4 = (r0) + (0x10u);
    r1 = (r2) + (0x1u);
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = (r0) + (0x4u);
    _cfg_wr32(r0, r5);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = 0x98u;
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x823f0203u;
    r3 = 0x803f0232u;
    r12 = (r4) + (0x98u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = r12;
    r1 = 0x0u;
    r2 = 0xcu;
L_0034def8:;
    r4 = (r0) + (0x4u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32((r0 + 0xcu), r5);
    _cfg_wr32((r0 + 0x10u), r5);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x14u);
    r1 = (r1) + (0x1u);
    _cfg_wr32(r0, r5);
    r0 = (r0 + 0x4u);
    if (!Z) { goto L_0034def8; }
    sp = (sp) + (0x94u);
    r0 = (r12) + (0x120u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00351208, 468)
extern "C" u32 __h18_lift_00351208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351208");
extern "C" u32 __h18_lift_00351208(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp = (sp) - (0x1cu);
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00351258; }
    r0 = _cfg_rd32((r4 + 0x144u));
    r1 = _cfg_rd32((r4 + 0x140u));
    r8 = 0xbad34aeeu;
    r9 = 0x0u;
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0035135c; }
    r0 = _cfg_rd32((r4 + 0x46cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r5 = 0x0u; }
    if (N == V) { goto L_00351268; }
    r0 = _cfg_rd32((r4 + 0x470u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r5 = 0x1u; }
    if (N == V) { goto L_00351268; }
L_00351258:;
    r0 = (~(0x0u));
    sp = (sp) + (0x1cu);
    r1 = r0;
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
L_00351268:;
    r0 = _cfg_rd32((r4 + 0x134u));
    r1 = _cfg_rd32((r4 + 0x130u));
    r2 = (r1) | (r0); _cfg_logic_f(r2, N, Z);
    if (Z) { r6 = 0x0u; }
    if (Z) { r7 = r6; }
    if (Z) { goto L_003512ac; }
    r2 = (r4) + ((r5 << 2u));
    r3 = (r4) + ((r5 << 7u));
    r2 = _cfg_rd32((r2 + 0x47cu));
    r12 = _cfg_asr32(r12, (_cfg_asr32(r2, 31u)) >= 32u ? 31u : (_cfg_asr32(r2, 31u)));
    r12 = (r2) + ((r12 >> 28u));
    r12 = (r12) & ~(0xfu);
    r2 = (r2) - (r12);
    r3 = (r3) + ((r2 << 3u));
    { u32 _a = (r3 + 0x30u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r6 = _cfg_sub_f(r2, r1, N, Z, C, V);
    r7 = (r3) - (r0) - (C ? 0u : 1u);
L_003512ac:;
    /* nop/hint */
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x28" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x28u, r0, r1, r2, r3);
#endif

    r11 = 0x0u;
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r8)); lr = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r2 = 0x3u;
    r12 = r11;
    _cfg_wr32(sp, r11);
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r2)); r10 = static_cast<u32>(_p); r11 = static_cast<u32>(_p >> 32); }
    r3 = _cfg_add_f(r3, r9, N, Z, C, V);
    r10 = (r10) + (r12) + (C ? 1u : 0u);
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r8)); r12 = static_cast<u32>(_p); r11 = static_cast<u32>(_p >> 32); }
    lr = _cfg_asr32(lr, (_cfg_asr32(r1, 31u)) >= 32u ? 31u : (_cfg_asr32(r1, 31u)));
    lr = r11 + (lr * r8);
    r11 = _cfg_rd32(sp);
    r1 = lr + (r1 * r11);
    { u64 _p = ((static_cast<u64>(r1) << 32) | static_cast<u64>(r12)) + (static_cast<u64>(r2) * static_cast<u64>(r0)); r12 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = 0x7u;
    r0 = _cfg_add_f(r12, r3, N, Z, C, V);
    _cfg_wr32(sp, r2);
    r1 = (r1) + (r10) + (C ? 1u : 0u);
    r12 = (sp) + (0x10u);
    { u32 _a = (sp + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0xe353f7cfu;
    r3 = 0x20c49ba5u;
    r0 = r12;
    r0 = __h18_call_002b5f90(r0, r1, r2, r3);
    r2 = _cfg_add_f(r0, r6, N, Z, C, V);
    r0 = (r1) + (r7) + (C ? 1u : 0u);
    r1 = (r4) + ((r5 << 2u));
    _cfg_wr32((r4 + 0x144u), r0);
    _cfg_wr32((r4 + 0x140u), r2);
    r1 = _cfg_rd32((r1 + 0x47cu));
    r3 = (r4) + ((r5 << 7u));
    r12 = _cfg_asr32(r12, (_cfg_asr32(r1, 31u)) >= 32u ? 31u : (_cfg_asr32(r1, 31u)));
    r12 = (r1) + ((r12 >> 28u));
    r12 = (r12) & ~(0xfu);
    r1 = (r1) - (r12);
    r3 = (r3) + ((r1 << 3u));
    r3 = (r3) + (0x30u);
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_sub_f(r2, r1, N, Z, C, V);
    r0 = (r0) - (r3) - (C ? 0u : 1u);
    _cfg_wr32((r4 + 0x13cu), r0);
    _cfg_wr32((r4 + 0x138u), r1);
L_0035135c:;
    /* nop/hint */
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x28" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x28u, r0, r1, r2, r3);
#endif

    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r8)); r6 = static_cast<u32>(_p); r5 = static_cast<u32>(_p >> 32); }
    r2 = 0x3u;
    lr = _cfg_asr32(lr, (_cfg_asr32(r1, 31u)) >= 32u ? 31u : (_cfg_asr32(r1, 31u)));
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r2)); r6 = static_cast<u32>(_p); r7 = static_cast<u32>(_p >> 32); }
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r8)); r12 = static_cast<u32>(_p); r7 = static_cast<u32>(_p >> 32); }
    r3 = 0x0u;
    lr = r7 + (lr * r8);
    r5 = _cfg_add_f(r5, r9, N, Z, C, V);
    r1 = lr + (r1 * r3);
    r6 = (r6) + (r3) + (C ? 1u : 0u);
    r3 = 0x20c49ba5u;
    { u64 _p = ((static_cast<u64>(r1) << 32) | static_cast<u64>(r12)) + (static_cast<u64>(r2) * static_cast<u64>(r0)); r12 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = 0x7u;
    r0 = _cfg_add_f(r12, r5, N, Z, C, V);
    r1 = (r1) + (r6) + (C ? 1u : 0u);
    r12 = (sp) + (0x8u);
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32(sp, r2);
    r2 = 0xe353f7cfu;
    r0 = r12;
    r0 = __h18_call_002b5f90(r0, r1, r2, r3);
    r4 = (r4) + (0x140u);
    { u32 _b = r4;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    sp = (sp) + (0x1cu);
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) - (r3) - (C ? 0u : 1u);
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
    return r0;
}
// DECOMP_FUNC(0x00353458, 288)
extern "C" u32 __h18_lift_00353458(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00353458");
extern "C" u32 __h18_lift_00353458(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 44u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, r5);
    _cfg_wr32(sp + 16u, r6);
    _cfg_wr32(sp + 20u, r7);
    _cfg_wr32(sp + 24u, r8);
    _cfg_wr32(sp + 28u, r9);
    _cfg_wr32(sp + 32u, r10);
    _cfg_wr32(sp + 36u, r11);
    _cfg_wr32(sp + 40u, lr);
    sp = (sp) - (0x24u);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_0035fa18(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00353560; }
    r0 = 0x0u;
    r4 = _cfg_rd32((sp + 0x14u));
    r3 = 0x1u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    r5 = _cfg_rd32((sp + 0x10u));
    r1 = 0x7b2u;
    r2 = r3;
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002b5b94(r0, r1, r2, r3);
    r3 = 0xf4240u;
    r2 = 0x0u;
    { u64 _p = (static_cast<u64>(r5) * static_cast<u64>(r3)); r1 = static_cast<u32>(_p); r12 = static_cast<u32>(_p >> 32); }
    r3 = r12 + (r4 * r3);
    r4 = 0xd7b634dbu;
    r2 = r3 + (r5 * r2);
    r12 = 0x0u;
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r4)); r8 = static_cast<u32>(_p); r7 = static_cast<u32>(_p >> 32); }
    { u64 _p = (static_cast<u64>(r2) * static_cast<u64>(r4)); r8 = static_cast<u32>(_p); r10 = static_cast<u32>(_p >> 32); }
    r3 = _cfg_rd32(r0);
    r7 = r7 + (r12 * r4);
    r9 = _cfg_asr32(r2, 31u);
    r5 = r12;
    r4 = r10 + (r9 * r4);
    _cfg_wr32(sp, r3);
    r11 = _cfg_rd32((r0 + 0x4u));
    r7 = r7 + (r1 * r5);
    r0 = 0x431bde82u;
    r5 = r4 + (r2 * r12);
    r4 = _cfg_add_f(r8, r7, N, Z, C, V);
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r0)); r6 = static_cast<u32>(_p); r7 = static_cast<u32>(_p >> 32); }
    r5 = (r5) + (r12) + (C ? 1u : 0u);
    r3 = r12;
    lr = r12;
    r12 = r7 + (r12 * r0);
    r4 = _cfg_add_f(r4, r6, N, Z, C, V);
    r1 = r12 + (r1 * r3);
    { u64 _p = (static_cast<u64>(r2) * static_cast<u64>(r0)); r12 = static_cast<u32>(_p); r7 = static_cast<u32>(_p >> 32); }
    r1 = (r1) + (lr) + (C ? 1u : 0u);
    r0 = r7 + (r9 * r0);
    lr = _cfg_asr32(r1, 31u);
    r3 = r0 + (r2 * r3);
    r1 = _cfg_add_f(r1, r5, N, Z, C, V);
    lr = (lr) + (_cfg_asr32(r5, 31u)) + (C ? 1u : 0u);
    r0 = _cfg_add_f(r12, r1, N, Z, C, V);
    r1 = (r3) + (lr) + (C ? 1u : 0u);
    r12 = (r0 >> 18u);
    r2 = (r2 >> 31u);
    r0 = (r12) | ((r1 << 14u));
    r2 = _cfg_add_f(r2, r0, N, Z, C, V);
    r0 = _cfg_rd32(sp);
    r1 = _cfg_asr32(r1, 18u);
    r1 = (r1) + (0x0u) + (C ? 1u : 0u);
    r0 = _cfg_add_f(r0, r2, N, Z, C, V);
    r2 = _cfg_rd32((sp + 0x28u));
    r1 = (r1) + (r11) + (C ? 1u : 0u);
    { u32 _a = r2; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x0u;
L_00353560:;
    sp = (sp) + (0x2cu);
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
    return r0;
}
// DECOMP_FUNC(0x003538c4, 16)
extern "C" u32 func_003538c4() {
    return *reinterpret_cast<const u32*>(0x44e5f0u);
}
// DECOMP_FUNC(0x00356b04, 56)
extern "C" u32 __h18_lift_00356b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356b04");
extern "C" u32 __h18_lift_00356b04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r1 = 0x8170000u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00356b34; }
    r0 = _cfg_rd8((r4 + 0x8u));
    _cfg_wr8(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00356b34:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00356c78, 56)
extern "C" u32 __h18_lift_00356c78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356c78");
extern "C" u32 __h18_lift_00356c78(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r1 = 0x80c0000u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00356ca8; }
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
L_00356ca8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00356d08, 44)
extern "C" u32 __h18_lift_00356d08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356d08");
extern "C" u32 __h18_lift_00356d08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r1 = 0x8080000u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00356d94, 56)
extern "C" u32 __h18_lift_00356d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356d94");
extern "C" u32 __h18_lift_00356d94(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r1 = 0x8040000u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00356dc4; }
    { u32 _a = (r4 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((r4 + 0x4u));
L_00356dc4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00356e50, 44)
extern "C" u32 __h18_lift_00356e50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356e50");
extern "C" u32 __h18_lift_00356e50(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_get_tls();
    r1 = 0x8020000u;
    _cfg_wr32((r4 + 0x80u), r1);
    r4 = (r4 + 0x80u);
    r0 = _cfg_rd32(r0);
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x32" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x32u, r0, r1, r2, r3);
#endif

    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x4u)); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00356fa8, 160)
extern "C" u32 func_00356fa8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x10040u;
    r12 = 0xe40100u;
    r2 = 0x0u;
    { u32 _a = r0; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = (r0 + 0x8u);
    r3 = (r12) - (0xe10000u);
    _cfg_wr32(r0, r12);
    r0 = (r0 + 0x4u);
    r12 = 0x1010000u;
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    r3 = 0xf0101u;
    _cfg_wr32(r0, r12);
    r0 = (r0 + 0x4u);
    r12 = 0xf40u;
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    r3 = 0x10104u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    { u32 _a = r0; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = (r0 + 0x8u);
    r3 = (r3) | (_cfg_asr32(r3, 8u));
    { u32 _a = r0; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = (r0 + 0x8u);
    r3 = 0xf0107u;
    _cfg_wr32(r0, r12);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    if (Z) { goto L_00357010; }
    r1 = 0x1u;
    r12 = (r3) + (0xau);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    r0 = _b + 8u;
    }
    r3 = (r12) & ~(r1);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    r0 = _b + 8u;
    }
L_00357010:;
    r1 = 0xfu;
    r3 = 0x80310112u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    r0 = _b + 8u;
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    r0 = _b + 8u;
    }
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00357048, 88)
extern "C" u32 func_00357048(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { goto L_00357068; }
    r1 = 0x200080u;
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
L_00357068:;
    r1 = 0xf008fu;
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    r3 = 0xf01c6u;
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r12 = 0x1u;
    _cfg_wr32(r0, r12);
    r0 = (r0 + 0x4u);
    r1 = (r3) & ~(_cfg_asr32(r1, 5u));
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003570a4, 236)
extern "C" u32 engine_func_003570a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r0 = func_00138e38(r0, r1, r2, r3);
    r2 = 0xf0201u;
    r4 = 0x0u;
    r5 = (r0) + (0x10u);
    _cfg_wr32((r0 + 0x4u), r2);
    r1 = (r2) + (0x1u);
    _cfg_wr32(r0, r4);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x8u), r4);
    r1 = 0x98u;
    r0 = r5;
    r0 = engine_func_002c4b30(r0, r1, r2, r3);
    r0 = 0x823f0203u;
    r12 = 0x803f0232u;
    r2 = 0x0u;
    _cfg_wr32((r5 + 0x4u), r0);
    r0 = (r5) + (0x98u);
    r1 = r0;
    r3 = 0xcu;
L_003570f4:;
    _cfg_wr32((r1 + 0x8u), r4);
    _cfg_wr32((r1 + 0xcu), r4);
    _cfg_wr32((r1 + 0x10u), r4);
    _cfg_wr32((r1 + 0x14u), r4);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x18u);
    r2 = (r2) + (0x1u);
    if (!Z) { goto L_003570f4; }
    r1 = 0x100e0u;
    _cfg_wr32((r0 + 0x120u), r4);
    r0 = (r0 + 0x120u);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = (r0 + 0x4u);
    r0 = (r0) + (0x4u);
    r1 = 0x1u;
    r0 = func_00357048(r0, r1, r2, r3);
    r1 = 0x1u;
    /* nop */
    r0 = func_003574f8(r0, r1, r2, r3);
    r1 = 0x10062u;
    _cfg_wr32(r0, r4);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = (r1) + (0xb6u);
    _cfg_wr32(r0, r4);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = (r1) - (0xd1u);
    _cfg_wr32(r0, r4);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = 0x1u;
    r0 = func_00356fa8(r0, r1, r2, r3);
    r1 = 0xf011bu;
    _cfg_wr32(r0, r4);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003574f8, 56)
extern "C" u32 func_003574f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00357514; }
    r2 = 0x200080u;
    r1 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    r0 = _b + 8u;
    }
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
L_00357514:;
    r1 = 0xf0080u;
    r2 = 0x13000u;
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035a52c, 120)
extern "C" u32 nn_sdk_func_0035a52c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = r1;
    r1 = 0x44e458u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x8u);
    r4 = (r1) + (0x18u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r12);
    }
    r4 = r0;
    _cfg_wr16((r1 + 0x4u), r2);
    _cfg_wr16((r1 + 0x6u), r3);
    r0 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035a568; }
    r1 = _cfg_rd8((r1 + 0x1u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0035a574; }
L_0035a568:;
    sp = (sp) + (0x8u);
    r0 = 0xc8a0a7fcu;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0035a574:;
    r1 = 0x44e459u;
    _cfg_wr32(sp, r3);
    r3 = r2;
    _cfg_wr32((sp + 0x4u), r1);
    r2 = r12;
    r1 = r4;
    r0 = engine_func_002b5bcc(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035b5cc, 304)
extern "C" u32 __h18_lift_0035b5cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035b5cc");
extern "C" u32 __h18_lift_0035b5cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = (r0) + (0x10u);
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    _cfg_wr32((r0 + 0x10u), r2);
    if (Z) { goto L_0035b6ec; }
    r4 = _cfg_rd32((r0 + 0xcu));
    r5 = 0xffffu;
    r7 = 0x0u;
    r3 = (r4) + ((r2 << 1u));
    r3 = _cfg_rd16(r3);
    r6 = (r3) - (0x30u);
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (C && !Z) { goto L_0035b688; }
    r3 = (r2) + (0x1u);
    r2 = ((r6) & 0xFFFFu);
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    _cfg_wr32((r0 + 0x10u), r3);
    if (Z) { goto L_0035b674; }
    r6 = (r4) + ((r3 << 1u));
    r6 = _cfg_rd16(r6);
    r6 = (r6) - (0x30u);
    (void)_cfg_sub_f(r6, 0x7u, N, Z, C, V);
    if (C && !Z) { goto L_0035b674; }
    r2 = (r5) & ((r2 << 3u));
    r3 = (r3) + (0x1u);
    r2 = (r2) | (r6);
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    r2 = ((r2) & 0xFFFFu);
    _cfg_wr32((r0 + 0x10u), r3);
    if (Z) { goto L_0035b674; }
    r12 = (r4) + ((r3 << 1u));
    r12 = _cfg_rd16(r12);
    r12 = (r12) - (0x30u);
    (void)_cfg_sub_f(r12, 0x7u, N, Z, C, V);
    if (C && !Z) { goto L_0035b674; }
    r2 = (r5) & ((r2 << 3u));
    r2 = (r2) | (r12);
    r3 = (r3) + (0x1u);
    r2 = ((r2) & 0xFFFFu);
    _cfg_wr32((r0 + 0x10u), r3);
L_0035b674:;
    r0 = _cfg_rd32(r1);
    _cfg_wr8((r0 + 0x8u), r7);
    r0 = _cfg_rd32(r1);
    _cfg_wr16((r0 + 0xau), r2);
    goto L_0035b6e0;
L_0035b688:;
    r3 = (r3) - (0x34u);
    (void)_cfg_sub_f(r3, 0x3u, N, Z, C, V);
    if (C && !Z) { goto L_0035b6ec; }
    r2 = (r2) + (0x1u);
    r3 = ((r6) & 0xFFFFu);
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    _cfg_wr32((r0 + 0x10u), r2);
    if (Z) { goto L_0035b6d0; }
    r12 = (r4) + ((r2 << 1u));
    r12 = _cfg_rd16(r12);
    r12 = (r12) - (0x30u);
    (void)_cfg_sub_f(r12, 0x7u, N, Z, C, V);
    if (C && !Z) { goto L_0035b6d0; }
    r4 = (r2) + (0x1u);
    r2 = (r5) & ((r3 << 3u));
    r2 = (r2) | (r12);
    _cfg_wr32((r0 + 0x10u), r4);
    r3 = ((r2) & 0xFFFFu);
L_0035b6d0:;
    r0 = _cfg_rd32(r1);
    _cfg_wr8((r0 + 0x8u), r7);
    r0 = _cfg_rd32(r1);
    _cfg_wr16((r0 + 0xau), r3);
L_0035b6e0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x0u;
    return r0;
L_0035b6ec:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x7u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035f4a0, 636)
extern "C" u32 __h18_lift_0035f4a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035f4a0");
extern "C" u32 __h18_lift_0035f4a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 40u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, r10);
    _cfg_wr32(sp + 32u, r11);
    _cfg_wr32(sp + 36u, lr);
    r4 = 0x0u;
    r5 = r4;
    r7 = (r1) - (0x1u);
    r9 = 0xff9eu;
    r8 = 0x4103e8u;
    r10 = (r9) | (_cfg_asr32(r9, 11u));
L_0035f4bc:;
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_0035f4d4; }
    r1 = (r0) + ((r4 << 1u));
    r0 = 0x0u;
    _cfg_wr16(r1, r0);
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
    return r0;
L_0035f4d4:;
    r3 = (r2) + ((r5 << 1u));
    r1 = _cfg_rd16(r3);
    (void)_cfg_sub_f(r1, 0x20u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x3000u, N, Z, C, V); }
    if (Z) { r5 = (r5) + (0x1u); }
    if (Z) { goto L_0035f4bc; }
    r12 = (r1) - (0xff00u);
    r12 = (r12) - (0x41u);
    (void)_cfg_sub_f(r12, 0x19u, N, Z, C, V);
    if (C && !Z) { r12 = (r1) - (0xff00u); }
    if (C && !Z) { r12 = (r12) - (0x21u); }
    if (C && !Z) { (void)_cfg_sub_f(r12, 0x19u, N, Z, C, V); }
    if (C && !Z) { r12 = (r1) - (0xf000u); }
    if (C && !Z) { r12 = (r12) - (0xf10u); }
    if (C && !Z) { (void)_cfg_sub_f(r12, 0x9u, N, Z, C, V); }
    if (C && !Z) { goto L_0035f528; }
    r3 = (r0) + ((r4 << 1u));
    r1 = (r1) + (0x120u);
    r5 = (r5) + (0x1u);
    _cfg_wr16(r3, r1);
    goto L_0035f57c;
L_0035f528:;
    r12 = (r1) - (0x3000u);
    r12 = (r12) - (0x41u);
    (void)_cfg_sub_f(r12, 0x55u, N, Z, C, V);
    if (C && !Z) { goto L_0035f584; }
    r12 = (r0) + ((r4 << 1u));
    r1 = (r1) + (0x60u);
    _cfg_wr16(r12, r1);
    r3 = _cfg_rd16(r12);
    r1 = 0x0u;
L_0035f54c:;
    r6 = (r8) + ((r1 << 2u));
    r6 = _cfg_rd16(r6);
    (void)_cfg_sub_f(r6, r3, N, Z, C, V);
    if (!Z) { goto L_0035f56c; }
    r1 = (r8) + ((r1 << 2u));
    r1 = _cfg_rd16((r1 + 0x2u));
    _cfg_wr16(r12, r1);
    goto L_0035f6ec;
L_0035f56c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    if (N != V) { goto L_0035f54c; }
    goto L_0035f6ec;
L_0035f57c:;
    r4 = (r4) + (0x1u);
    goto L_0035f4bc;
L_0035f584:;
    r12 = (r1) - (0x3000u);
    r12 = (r12) - (0xa1u);
    (void)_cfg_sub_f(r12, 0x59u, N, Z, C, V);
    if (C && !Z) { goto L_0035f5dc; }
    r12 = (r0) + ((r4 << 1u));
    _cfg_wr16(r12, r1);
    r3 = _cfg_rd16(r12);
    r1 = 0x0u;
L_0035f5a4:;
    r6 = (r8) + ((r1 << 2u));
    r6 = _cfg_rd16(r6);
    (void)_cfg_sub_f(r6, r3, N, Z, C, V);
    if (!Z) { goto L_0035f5c4; }
    r1 = (r8) + ((r1 << 2u));
    r1 = _cfg_rd16((r1 + 0x2u));
    _cfg_wr16(r12, r1);
    goto L_0035f5d0;
L_0035f5c4:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    if (N != V) { goto L_0035f5a4; }
L_0035f5d0:;
    r5 = (r5) + (0x1u);
    r4 = (r4) + (0x1u);
    goto L_0035f4bc;
L_0035f5dc:;
    r12 = (r1) - (0xff00u);
    r12 = (r12) - (0x66u);
    (void)_cfg_sub_f(r12, 0x39u, N, Z, C, V);
    if (C && !Z) { goto L_0035f6f4; }
    r3 = _cfg_rd16((r3 + 0x2u));
    (void)_cfg_sub_f(r3, r9, N, Z, C, V);
    if (!Z) { goto L_0035f644; }
    r12 = 0x410500u;
    r3 = (r0) + ((r4 << 1u));
    _cfg_wr32(sp, r3);
    r6 = 0x15u;
    r3 = 0x0u;
L_0035f60c:;
    r11 = (r12) + ((r3 << 2u));
    r11 = _cfg_rd16(r11);
    (void)_cfg_sub_f(r11, r1, N, Z, C, V);
    if (!Z) { goto L_0035f634; }
L_0035f61c:;
    r1 = (r12) + ((r3 << 2u));
    r5 = (r5) + (0x2u);
    r3 = _cfg_rd16((r1 + 0x2u));
    r1 = _cfg_rd32(sp);
    _cfg_wr16(r1, r3);
    goto L_0035f57c;
L_0035f634:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r6, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035f60c; }
    goto L_0035f67c;
L_0035f644:;
    (void)_cfg_sub_f(r3, r10, N, Z, C, V);
    if (!Z) { goto L_0035f67c; }
    r12 = 0x410554u;
    r3 = (r0) + ((r4 << 1u));
    _cfg_wr32(sp, r3);
    r6 = 0x5u;
    r3 = 0x0u;
L_0035f660:;
    r11 = (r12) + ((r3 << 2u));
    r11 = _cfg_rd16(r11);
    (void)_cfg_sub_f(r11, r1, N, Z, C, V);
    if (Z) { goto L_0035f61c; }
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r6, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035f660; }
L_0035f67c:;
    r12 = 0x410418u;
    r11 = (r0) + ((r4 << 1u));
    r6 = 0x3au;
    r3 = 0x0u;
L_0035f68c:;
    lr = (r12) + ((r3 << 2u));
    lr = _cfg_rd16(lr);
    (void)_cfg_sub_f(lr, r1, N, Z, C, V);
    if (!Z) { goto L_0035f6ac; }
    r1 = (r12) + ((r3 << 2u));
    r3 = _cfg_rd16((r1 + 0x2u));
    _cfg_wr16(r11, r3);
    goto L_0035f6b8;
L_0035f6ac:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r6, r3, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035f68c; }
L_0035f6b8:;
    r3 = _cfg_rd16(r11);
    r1 = 0x0u;
L_0035f6c0:;
    r12 = (r8) + ((r1 << 2u));
    r12 = _cfg_rd16(r12);
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z) { goto L_0035f6e0; }
    r1 = (r8) + ((r1 << 2u));
    r1 = _cfg_rd16((r1 + 0x2u));
    _cfg_wr16(r11, r1);
    goto L_0035f6ec;
L_0035f6e0:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    if (N != V) { goto L_0035f6c0; }
L_0035f6ec:;
    r5 = (r5) + (0x1u);
    goto L_0035f57c;
L_0035f6f4:;
    r3 = (r0) + ((r4 << 1u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr16(r3, r1);
    if (!Z) { goto L_0035f6ec; }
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
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0036136c, 92)
extern "C" u32 __h18_lift_0036136c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0036136c");
extern "C" u32 __h18_lift_0036136c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x407u;
    r4 = 0xc8a0cffcu;
    r5 = 0xe0a0cc08u;
L_00361380:;
    r0 = r6;
    r0 = __h18_call_002a8190(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { (void)_cfg_sub_f(r0, r4, N, Z, C, V); }
    if (Z) { goto L_003613b4; }
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_00361380; }
    r0 = 0x989680u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00361380;
L_003613b4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00361444, 264)
extern "C" u32 func_00361444(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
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
    _cfg_wr32(sp + 28u, r11);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    r2 = r0;
    if (!C || Z) { r0 = 0x3u; }
    if (!C || Z) { goto L_0036152c; }
    (void)_cfg_sub_f(r2, 0x13u, N, Z, C, V);
    r3 = (r2) | (0x1u);
    if (!C || Z) { goto L_00361528; }
    r4 = 0xaaaaaaabu;
    r7 = 0xcccccccdu;
    r5 = 0x49249249u;
    r8 = 0xba2e8ba3u;
    r9 = 0x4ec4ec4fu;
    r10 = 0xf0f0f0f1u;
    r1 = 0x0u;
L_00361480:;
    r0 = (r2) + (r1);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0036151c; }
    { u64 _p = (static_cast<u64>(r4) * static_cast<u64>(r0)); r6 = static_cast<u32>(_p); r12 = static_cast<u32>(_p >> 32); }
    r12 = (((r12 >> 1u)) >= 32u ? 0u : ((r12) >> (((r12 >> 1u)) & 31u)));
    r12 = (r12) - ((r12 << 2u));
    r12 = _cfg_add_f(r12, r0, N, Z, C, V);
    if (Z) { goto L_0036151c; }
    { u64 _p = (static_cast<u64>(r7) * static_cast<u64>(r0)); r6 = static_cast<u32>(_p); r12 = static_cast<u32>(_p >> 32); }
    r12 = (((r12 >> 2u)) >= 32u ? 0u : ((r12) >> (((r12 >> 2u)) & 31u)));
    r12 = (0x0u) - (r12);
    r12 = (r12) + ((r12 << 2u));
    r12 = _cfg_add_f(r12, r0, N, Z, C, V);
    if (Z) { goto L_0036151c; }
    r6 = 0x49249249u;
    r12 = 0x0u;
    { u64 _p = ((static_cast<u64>(r12) << 32) | static_cast<u64>(r6)) + (static_cast<u64>(r0) * static_cast<u64>(r5)); r6 = static_cast<u32>(_p); r12 = static_cast<u32>(_p >> 32); }
    r12 = (((r12 >> 1u)) >= 32u ? 0u : ((r12) >> (((r12 >> 1u)) & 31u)));
    r12 = (r12) - ((r12 << 3u));
    r12 = _cfg_add_f(r12, r0, N, Z, C, V);
    if (Z) { goto L_0036151c; }
    { u64 _p = (static_cast<u64>(r8) * static_cast<u64>(r0)); r11 = static_cast<u32>(_p); r6 = static_cast<u32>(_p >> 32); }
    r12 = (~(0xau));
    r6 = (((r6 >> 3u)) >= 32u ? 0u : ((r6) >> (((r6 >> 3u)) & 31u)));
    r12 = r0 + (r12 * r6);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036151c; }
    { u64 _p = (static_cast<u64>(r9) * static_cast<u64>(r0)); r11 = static_cast<u32>(_p); r6 = static_cast<u32>(_p >> 32); }
    r12 = (~(0xcu));
    r6 = (((r6 >> 2u)) >= 32u ? 0u : ((r6) >> (((r6 >> 2u)) & 31u)));
    r12 = r0 + (r12 * r6);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036151c; }
    { u64 _p = (static_cast<u64>(r10) * static_cast<u64>(r0)); r6 = static_cast<u32>(_p); r12 = static_cast<u32>(_p >> 32); }
    r12 = (((r12 >> 4u)) >= 32u ? 0u : ((r12) >> (((r12 >> 4u)) & 31u)));
    r12 = (0x0u) - (r12);
    r12 = (r12) + ((r12 << 4u));
    r12 = _cfg_add_f(r12, r0, N, Z, C, V);
    if (!Z) { goto L_0036152c; }
L_0036151c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x64u, N, Z, C, V);
    if (!C) { goto L_00361480; }
L_00361528:;
    r0 = r3;
L_0036152c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 32u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0036840c, 208)
extern "C" u32 __h18_lift_0036840c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036840c");
extern "C" u32 __h18_lift_0036840c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = (r1) + (0x20u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    if (Z) { goto L_00368440; }
L_00368420:;
    r3 = _cfg_rd32(r2);
    r4 = _cfg_rd32((r0 + 0x6cu));
    s[0] = _cfg_rd32((r2 + 0x4u));
    r2 = (r2) + (0x8u);
    r3 = (r4) + ((r3 << 2u));
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    _cfg_wr32(r3, s[0]);
    if (!Z) { goto L_00368420; }
L_00368440:;
    r2 = (r1) + (0x30u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    if (Z) { goto L_00368470; }
L_00368450:;
    r3 = _cfg_rd32(r2);
    r4 = _cfg_rd32((r0 + 0x80u));
    s[0] = _cfg_rd32((r2 + 0x4u));
    r2 = (r2) + (0x8u);
    r3 = (r4) + ((r3 << 2u));
    (void)_cfg_sub_f(r2, r12, N, Z, C, V);
    _cfg_wr32(r3, s[0]);
    if (!Z) { goto L_00368450; }
L_00368470:;
    r1 = (r1) + (0x10u);
    r3 = 0x2aaaaaabu;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r12 = (r2) - (r1);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r3)) * static_cast<s64>(static_cast<s32>(r12))); r4 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r4 = _cfg_asr32(r2, 1u);
    r2 = (r4) - (_cfg_asr32(r2, 31u));
    r4 = (r2) + (0x1u);
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    r2 = 0x1u;
    if (Z || (N != V)) { goto L_003684d0; }
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r3)) * static_cast<s64>(static_cast<s32>(r12))); r12 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r12 = _cfg_asr32(r3, 1u);
    r3 = (r12) - (_cfg_asr32(r3, 31u));
    r12 = (r3) + (0x1u);
L_003684ac:;
    r3 = _cfg_rd32(r1);
    r4 = _cfg_rd32((r0 + 0x90u));
    s[0] = _cfg_rd32((r1 + 0x4u));
    r2 = (r2) + (0x1u);
    r3 = (r4) + ((r3 << 2u));
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    r1 = (r1) + (0xcu);
    _cfg_wr32(r3, s[0]);
    if (!Z && (N == V)) { goto L_003684ac; }
L_003684d0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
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
// DECOMP_FUNC(0x003744f8, 988)
extern "C" u32 __h18_lift_003744f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003744f8");
extern "C" u32 __h18_lift_003744f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r1 = (r2) + (0x20u);
    r9 = 0x0u;
    r10 = 0x4652a0u;
    _cfg_wr32((sp + 0x4u), r2);
    r4 = 0x804f02c0u;
    r2 = 0x80000015u;
    r0 = _cfg_rd32(r10);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    r0 = _b + 8u;
    }
    r0 = __h18_call_002a1a08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    r2 = 0x80000014u;
    r0 = (r0) + (0x18u);
    _cfg_wr32(r10, r0);
    r1 = _cfg_rd32((sp + 0x4u));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    r0 = _b + 8u;
    }
    r1 = (r1) + (0x10u);
    r0 = __h18_call_002a1a08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    lr = 0x101c2u;
    r7 = 0xf01d9u;
    r5 = (r0) + (0x18u);
    _cfg_wr32(r10, r5);
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = r9;
    r3 = _cfg_rd32((r0 + 0xa4u));
    r0 = 0x1u;
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (!Z && (N == V)) { r3 = 0x8u; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r8 = (r3) - (0x1u); }
    if (Z || (N != V)) { r8 = 0x0u; }
    _cfg_wr32(sp, r3);
    if (Z || (N != V)) { goto L_003745bc; }
    _cfg_logic_f((r3) & (0x1u), N, Z);
    r2 = 0x0u;
    if (!Z) { r2 = 0x1u; }
    r3 = _cfg_asr32(r3, 1u); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_003745bc; }
L_00374598:;
    r12 = (r2 << 2u);
    r4 = (r2) + (0x1u);
    r6 = (((r12) & 0xFFu) >= 32u ? 0u : ((r2) << ((r12) & 31u)));
    r12 = (r12) + (0x4u);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r1 = (r1) | (r6);
    r1 = (r1) | ((((r12 & 0xFFu) >= 32u) ? 0u : (r4 << (r12 & 31u))));
    r2 = (r2) + (0x2u);
    if (!Z) { goto L_00374598; }
L_003745bc:;
    r2 = (r5) + (0x8u);
    r6 = (r5) + (0x10u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, lr);
    }
    _cfg_wr32(r10, r6);
    r1 = _cfg_rd32((sp + 0x24u));
    r2 = _cfg_rd32((sp + 0x4u));
    r7 = 0xf01c0u;
    r1 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00374688; }
    r1 = _cfg_rd32((r1 + 0x8u));
    r4 = _cfg_rd32((r1 + 0xc8u));
    r1 = _cfg_rd32((r2 + 0xb4u));
    r2 = _cfg_rd32((r2 + 0xb0u));
    r3 = (r4) & (0xffu);
    r12 = (r1) & (0xffu);
    r3 = (r0) + ((r3 << 1u));
    r12 = (r0) + ((r12 << 1u));
    lr = (r4) & (0xff00u);
    r5 = (r4) & (0xff0000u);
    r4 = (r1) & (0xff00u);
    r3 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r3))) * (static_cast<s32>(static_cast<s16>(r12))));
    r12 = (r0) + ((lr >> 7u));
    lr = (r0) + ((r4 >> 7u));
    r1 = (r1) & (0xff0000u);
    r4 = (r0) + ((r5 >> 15u));
    r1 = (r0) + ((r1 >> 15u));
    r12 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r12))) * (static_cast<s32>(static_cast<s16>(lr))));
    r1 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r4))) * (static_cast<s32>(static_cast<s16>(r1))));
    r4 = (r2 << 8u);
    lr = (r2 << 16u);
    r3 = (r3 >> 10u);
    r2 = (r3) + ((r2) & 0xFFu);
    lr = (lr >> 24u);
    r3 = (lr) + ((r12 >> 10u));
    (void)_cfg_sub_f(r2, 0xffu, N, Z, C, V);
    r12 = 0xffu;
    if (C && !Z) { r2 = r12; }
    (void)_cfg_sub_f(r3, 0xffu, N, Z, C, V);
    r12 = 0xffu;
    if (C && !Z) { r3 = r12; }
    r4 = (r4 >> 24u);
    r2 = (r2 << 20u);
    r1 = (r4) + ((r1 >> 10u));
    r2 = (r2) | ((r3 << 10u));
    (void)_cfg_sub_f(r1, 0xffu, N, Z, C, V);
    r3 = 0xffu;
    if (C && !Z) { r1 = r3; }
    r1 = (r1) | (r2);
    goto L_003746a8;
L_00374688:;
    r1 = _cfg_rd32((r2 + 0xb0u));
    r3 = (r1 << 16u);
    r2 = (r1 << 24u);
    r12 = (r1 << 8u);
    r1 = (r3 >> 24u);
    r3 = (r2 >> 4u);
    r1 = (r3) | ((r1 << 10u));
    r1 = (r1) | ((r12 >> 24u));
L_003746a8:;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = (r6) + (0x8u);
    _cfg_wr32(r10, r2);
    r1 = _cfg_rd32(sp);
    r4 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003748b4; }
L_003746c4:;
    r0 = _cfg_rd32((sp + 0x24u));
    r2 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32((sp + 0x30u));
    r3 = 0x803f0140u;
    r0 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32((sp + 0x20u), r2);
    r2 = (r2) + (0xb4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    { u32 _b = r2;
    r10 = _cfg_rd32(_b + 0u);
    r11 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    lr = (r12) & (0xffu);
    r9 = (r12) & (0xff00u);
    r2 = _cfg_rd32((r0 + 0x8u));
    r5 = (r1) + ((lr << 1u));
    lr = (r11) & (0xffu);
    r9 = (r1) + ((r9 >> 7u));
    r6 = (r1) + ((lr << 1u));
    lr = _cfg_rd32((r2 + 0x104u));
    r12 = (r12) & (0xff0000u);
    r7 = (lr) & (0xffu);
    r8 = (lr) & (0xff00u);
    r7 = (r1) + ((r7 << 1u));
    r8 = (r1) + ((r8 >> 7u));
    lr = (lr) & (0xff0000u);
    r8 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r8))) * (static_cast<s32>(static_cast<s16>(r9))));
    r5 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r7))) * (static_cast<s32>(static_cast<s16>(r5))));
    lr = (r1) + ((lr >> 15u));
    r12 = (r1) + ((r12 >> 15u));
    r7 = (r10) & (0xffu);
    r12 = static_cast<u32>((static_cast<s32>(static_cast<s16>(lr))) * (static_cast<s32>(static_cast<s16>(r12))));
    lr = (r8 >> 10u);
    r5 = (r5 >> 10u);
    r8 = (r10) & (0xff0000u);
    r5 = (r5 << 20u);
    lr = (r5) | ((lr << 10u));
    r9 = (r1) + ((r8 >> 15u));
    r8 = _cfg_rd32((r2 + 0x100u));
    r5 = (r10) & (0xff00u);
    r0 = (lr) | ((r12 >> 10u));
    r10 = (r8) & (0xffu);
    r12 = (r11) & (0xff00u);
    r10 = (r1) + ((r10 << 1u));
    lr = (r11) & (0xff0000u);
    r6 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r10))) * (static_cast<s32>(static_cast<s16>(r6))));
    r10 = (r8) & (0xff00u);
    r11 = _cfg_rd32((r2 + 0x108u));
    r2 = _cfg_rd32((r2 + 0xfcu));
    r8 = (r8) & (0xff0000u);
    r12 = (r1) + ((r12 >> 7u));
    r10 = (r1) + ((r10 >> 7u));
    lr = (r1) + ((lr >> 15u));
    r8 = (r1) + ((r8 >> 15u));
    r12 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r10))) * (static_cast<s32>(static_cast<s16>(r12))));
    lr = static_cast<u32>((static_cast<s32>(static_cast<s16>(r8))) * (static_cast<s32>(static_cast<s16>(lr))));
    r10 = (r2) & (0xffu);
    r8 = (r2) & (0xff00u);
    r7 = (r1) + ((r7 << 1u));
    r5 = (r1) + ((r5 >> 7u));
    r10 = (r1) + ((r10 << 1u));
    r2 = (r2) & (0xff0000u);
    r8 = (r1) + ((r8 >> 7u));
    r1 = (r1) + ((r2 >> 15u));
    r2 = (r12 >> 10u);
    r7 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r10))) * (static_cast<s32>(static_cast<s16>(r7))));
    r12 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r8))) * (static_cast<s32>(static_cast<s16>(r5))));
    r6 = (r6 >> 10u);
    r1 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r1))) * (static_cast<s32>(static_cast<s16>(r9))));
    r5 = (r7 >> 10u);
    r6 = (r6 << 20u);
    r12 = (r12 >> 10u);
    r2 = (r6) | ((r2 << 10u));
    r5 = (r5 << 20u);
    r12 = (r5) | ((r12 << 10u));
    r2 = (r2) | ((lr >> 10u));
    r12 = (r12) | ((r1 >> 10u));
    if (Z) { goto L_00374818; }
    lr = (r11 << 16u);
    r1 = (r11 << 24u);
    lr = (lr >> 24u);
    r5 = (r11 << 8u);
    r1 = (r1 >> 4u);
    lr = (r1) | ((lr << 10u));
    r1 = (r5 >> 24u);
    goto L_00374874;
L_00374818:;
    r1 = _cfg_rd32((sp + 0x20u));
    r5 = (r11) & (0xffu);
    r7 = (r11) & (0xff00u);
    lr = _cfg_rd32((r1 + 0xc0u));
    r1 = 0x1u;
    r5 = (r1) + ((r5 << 1u));
    r6 = (lr) & (0xffu);
    r8 = (lr) & (0xff00u);
    r6 = (r1) + ((r6 << 1u));
    lr = (lr) & (0xff0000u);
    r5 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r5))) * (static_cast<s32>(static_cast<s16>(r6))));
    r6 = (r1) + ((r7 >> 7u));
    r7 = (r1) + ((r8 >> 7u));
    r8 = (r11) & (0xff0000u);
    r6 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r6))) * (static_cast<s32>(static_cast<s16>(r7))));
    r7 = (r1) + ((r8 >> 15u));
    r1 = (r1) + ((lr >> 15u));
    lr = (r5 >> 10u);
    r1 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r7))) * (static_cast<s32>(static_cast<s16>(r1))));
    r5 = (lr << 20u);
    lr = (r6 >> 10u);
    lr = (r5) | ((lr << 10u));
    r1 = (r1 >> 10u);
L_00374874:;
    lr = (lr) | (r1);
    r6 = 0x0u;
    r1 = (sp) + (0x8u);
    r3 = (r3) + ((r4 << 4u));
    _cfg_wr32((sp + 0x1cu), r6);
    r5 = 0x4652a0u;
    r7 = (sp) + (0x14u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, lr);
    }
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002a2570(r0, r1, r2, r3);
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32(sp);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (N != V) { goto L_003746c4; }
L_003748b4:;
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
    return r0;
}
// DECOMP_FUNC(0x003759dc, 432)
extern "C" u32 __h18_lift_003759dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003759dc");
extern "C" u32 __h18_lift_003759dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r1;
    sp = (sp) - (0x98u);
    r1 = 0x41057cu;
    r7 = (sp) + (0x70u);
    r8 = 0x804f02c0u;
    r0 = (r1) + (0x18u);
    r1 = _cfg_rd32((r1 + 0x2cu));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    r6 = _cfg_rd32(_b + 12u);
    r12 = _cfg_rd32(_b + 16u);
    }
    _cfg_wr32((sp + 0x84u), r1);
    r1 = (sp) + (0x70u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    _cfg_wr32(_b + 12u, r6);
    _cfg_wr32(_b + 16u, r12);
    }
    r3 = 0x0u;
    r7 = (r8) & ~((r8 << 15u));
    r0 = _cfg_rd32((r2 + 0x1cu));
    r6 = 0x4652a0u;
    r0 = (r0) & (0xffu);
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r12 = _cfg_rd32(r6);
    r0 = 0xa0080u;
    r1 = (r1) | (0x1000u);
    r4 = (r12) + (0x8u);
    _cfg_wr32((r12 + 0x4u), r0);
    _cfg_wr32(r12, r1);
    _cfg_wr32(r6, r4);
    _cfg_wr32((sp + 0x88u), r3);
    _cfg_wr32((sp + 0x8cu), r3);
    _cfg_wr32((sp + 0x90u), r3);
    r0 = _cfg_rd32((r5 + 0x14u));
    r4 = (r2) + (0x16cu);
    r0 = (r0) & ~(0x200u);
    _cfg_wr32((r5 + 0x14u), r0);
    r0 = _cfg_rd8((r2 + 0x191u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00375b4c; }
    r0 = _cfg_rd8((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00375af0; }
    r0 = (r4) + (0x10u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    }
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = (r0) & (0xffu);
    r0 = (sp) + (0x30u);
    r0 = __h18_call_00374260(r0, r1, r2, r3);
    r12 = (sp) + (0x30u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r12 = (sp) + (0x40u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r12 = (sp) + (0x10u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r12 = (sp) + (0x50u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r12 = (sp) + (0x20u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r12 = (r4) + (0x28u);
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r12 = (sp) + (0x10u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r12 = (r4) + (0x38u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r12 = (sp) + (0x20u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r12 = (r4) + (0x48u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r1 = 0x0u;
    _cfg_wr8((r4 + 0x24u), r1);
    goto L_00375b0c;
L_00375af0:;
    r0 = (r4) + (0x28u);
    r12 = (sp) + (0x20u);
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
    r0 = (r4) + (0x48u);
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
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
L_00375b0c:;
    r2 = 0x8000000bu;
    r1 = sp;
    s[0] = _cfg_rd32(r4);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x88u), s[0]);
    r0 = _cfg_rd32((r5 + 0x14u));
    r0 = (r0) | (0x200u);
    _cfg_wr32((r5 + 0x14u), r0);
    r0 = _cfg_rd32(r6);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = (r0) + (0x8u);
    r2 = 0xbf02c1u;
    r0 = __h18_call_002a1ac8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0x40u);
    _cfg_wr32(r6, r0);
L_00375b4c:;
    r2 = _cfg_rd32(r6);
    r0 = 0x8000000au;
    r1 = (sp) + (0x88u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = (r2) + (0x8u);
    r0 = __h18_call_002a1b98(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0x18u);
    _cfg_wr32(r6, r0);
    sp = (sp) + (0x98u);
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
// DECOMP_FUNC(0x0037ad60, 332)
extern "C" u32 __h18_lift_0037ad60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037ad60");
extern "C" u32 __h18_lift_0037ad60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r6 = _cfg_rd32((r0 + 0x4u));
    r7 = r2;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0037aea4; }
    r1 = _cfg_rd32(r5);
    r0 = (r4) + (0x2c4u);
    r0 = __h18_call_0037b7d4(r0, r1, r2, r3);
    r2 = (r4) + (0x284u);
    r1 = (r4) + (0x2c4u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = (r4) + (0x28cu);
    r1 = 0x37af98u;
    r3 = (r4) + (0x29cu);
    r0 = (r4) + (0x200u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r8 = (r4) + (0x25cu);
    r1 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((r4 + 0x294u), r1);
    r1 = _cfg_rd32(r5);
    _cfg_wr32((r4 + 0x298u), r1);
    r2 = _cfg_rd32((r5 + 0x8u));
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = (r4) + (0x2a4u);
    r2 = _cfg_rd32((r5 + 0xcu));
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = (r0) + (0xacu);
    r2 = _cfg_rd32((r5 + 0xcu));
    r2 = (r2) + (0x8u);
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = (r0) + (0xb4u);
    r2 = _cfg_rd32((r5 + 0xcu));
    r0 = (r0) + (0xbcu);
    r1 = _cfg_rd32((r2 + 0x10u));
    r2 = _cfg_rd32((r2 + 0x14u));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = _cfg_rd32((r5 + 0xcu));
    r2 = (r2) + (0x18u);
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = 0x1u;
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    _cfg_wr8((r4 + 0x554u), r0);
    r0 = r6;
    r0 = __h18_call_00379f0c(r0, r1, r2, r3);
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x7u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x184u));
    r2 = (r4) + (0x268u);
    r5 = r0;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x3au;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x18u), r2);
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r0 = (r0) + (0x1c4u);
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x528u));
    r2 = (r4) + (0x400u);
    r2 = (r2) + (0x128u);
    r1 = (r0) + (0x1u);
    r0 = r5;
    r5 = (r5) + (0x10u);
    _cfg_wr32((r4 + 0x528u), r1);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = r0;
    r0 = r6;
    r0 = __h18_call_002b5124(r0, r1, r2, r3);
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r0 = (r0) + (0x1c4u);
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = 0x1u;
L_0037aea4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0037b6c0, 144)
extern "C" u32 ui_func_0037b6c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r1;
    r0 = func_00376fe0(r0, r1, r2, r3);
    r1 = 0x4218c0u;
    r6 = 0x0u;
    r12 = 0x420870u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x110u), r6);
    _cfg_wr32((r0 + 0x114u), r6);
    _cfg_wr32((r0 + 0x118u), r6);
    _cfg_wr32((r0 + 0x11cu), r6);
    _cfg_wr32((r0 + 0x120u), r6);
    r1 = _cfg_rd32(r12);
    r2 = (r0) + (0x10cu);
    _cfg_wr32((r0 + 0x10cu), r1);
    r3 = _cfg_rd32((r12 + 0xcu));
    r12 = _cfg_rd32((r1 - 0x30u));
    r1 = 0xe7e3ffffu;
    _cfg_wr32((r2 + r12), r3);
    _cfg_wr32((r0 + 0x124u), r1);
    r0 = (r0 + 0x124u);
    r0 = (r0) + (0x8u);
    r0 = func_0037bf4c(r0, r1, r2, r3);
    r4 = (r0) - (0x12cu);
    _cfg_wr32((r0 + 0x44u), r6);
    _cfg_wr32((r0 + 0x48u), r6);
    r0 = (r0 + 0x48u);
    r1 = (~(0x0u));
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0x4u), r6);
    _cfg_wr8((r4 + 0x180u), r6);
    _cfg_wr8((r4 + 0x181u), r5);
    r0 = ui_func_002c3b00(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0037bf60, 100)
extern "C" u32 func_0037bf60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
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
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = 0x51455343u;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r1 + 0x8u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1000000u, N, Z, C, V); }
    if (!Z) { r0 = r4; }
    if (!Z) { goto L_0037bfbc; }
    r0 = r1;
    _cfg_wr32(r4, r1);
    r0 = func_003e6b80(r0, r1, r2, r3);
    r0 = (r0) + (0x8u);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32(r4);
    r0 = func_003e6bec(r0, r1, r2, r3);
    r0 = (r0) + (0x8u);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = r4;
L_0037bfbc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0037bfc4, 112)
extern "C" u32 func_0037bfc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { r2 = r0; }
    if (Z) { goto L_0037c028; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r2 = (((r0 << 1u)) >= 32u ? 0u : ((r2) << (((r0 << 1u)) & 31u))); }
    if (Z) { goto L_0037c028; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0037c028; }
    r3 = 0x49249249u;
    r2 = 0x0u;
    r12 = 0x49249249u;
    r1 = r3;
    { u64 _p = ((static_cast<u64>(r2) << 32) | static_cast<u64>(r3)) + (static_cast<u64>(r0) * static_cast<u64>(r1)); r3 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r3 = 0x0u;
    { u64 _p = ((static_cast<u64>(r3) << 32) | static_cast<u64>(r12)) + (static_cast<u64>(r0) * static_cast<u64>(r1)); r12 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r2 = (((r2 >> 2u)) >= 32u ? 0u : ((r2) >> (((r2 >> 2u)) & 31u)));
    r2 = (((r2 << 3u)) >= 32u ? 0u : ((r2) << (((r2 << 3u)) & 31u)));
    r1 = (((r3 >> 2u)) >= 32u ? 0u : ((r1) >> (((r3 >> 2u)) & 31u)));
    r1 = (r1) - ((r1 << 3u));
    r0 = _cfg_add_f(r0, (r1 << 1u), N, Z, C, V);
    if (Z) { goto L_0037c028; }
    r0 = (r0) + (0x1u);
    r0 = (r2) + ((r0 >> 1u));
    r2 = (r0) + (0x1u);
L_0037c028:;
    r0 = r2;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0038adcc, 276)
extern "C" u32 camp_func_0038adcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x10u);
    r5 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32((r0 + 0x8u), r5);
    _cfg_wr8((r0 + 0x414u), r2);
    r4 = r0;
    r2 = (r0) + (0x14u);
    r0 = 0x432fc8u;
    r0 = _cfg_rd32(r0);
    r0 = engine_func_0023494c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0x20u);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    _cfg_wr32(r4, r0);
    if (!Z) { goto L_0038aeb8; }
    r0 = (r0) | (0x10u);
    _cfg_wr32(r4, r0);
    r0 = 0x38a3f0u;
    _cfg_wr32((r4 + 0x418u), r5);
    _cfg_wr32((sp + 0x8u), r4);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x3ff77cu;
    r2 = r3;
    r1 = 0x2u;
    r0 = engine_func_002c5978(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
    r6 = 0x38a688u;
    _cfg_wr32((sp + 0xcu), r0);
    r0 = 0x3ff76cu;
    r3 = 0x0u;
    r2 = 0x1u;
    r1 = 0x82u;
    _cfg_wr32((sp + 0x8u), r4);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    r0 = camp_func_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r3 = 0x0u;
    r2 = 0x1u;
    _cfg_wr32((sp + 0xcu), r0);
    r0 = 0x3ff75cu;
    r1 = 0xe0u;
    _cfg_wr32((sp + 0x8u), r4);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r6);
    r0 = camp_func_002c4c00(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x38ac90u;
    _cfg_wr32((sp + 0x8u), r4);
    _cfg_wr32((sp + 0xcu), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = 0x3ff74cu;
    r3 = 0x0u;
    r2 = 0x1u;
    r1 = 0x160u;
    r0 = camp_func_002c4c00(r0, r1, r2, r3);
L_0038aeb8:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003932fc, 448)
extern "C" u32 func_003932fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x3ff04cu;
    r2 = 0x0u;
    r3 = 0x15u;
L_00393308:;
    r12 = (r0) + ((r2 << 3u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r2 = (r2) + (0x1u);
    _cfg_wr32((r12 + 0x10u), s[0]);
    _cfg_wr32((r12 + 0x14u), s[1]);
    s[0] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r12 + 0xb8u), s[0]);
    _cfg_wr32((r12 + 0xbcu), s[1]);
    s[0] = _cfg_rd32((r1 + 0x10u));
    s[1] = _cfg_rd32((r1 + 0x14u));
    r12 = (r12) + (0x160u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    if (!Z) { goto L_00393308; }
    { u32 _a = (r1 + 0x18u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x10u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x20u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x18u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x28u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x20u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x30u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x28u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x38u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x30u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x40u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x38u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x48u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x40u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x50u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x48u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x58u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x50u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x60u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x58u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x68u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x60u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x70u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x68u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x78u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x70u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x80u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x78u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x88u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x80u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x90u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x88u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x98u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x90u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0xa0u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x98u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0xa8u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xa0u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0xb0u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xa8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0xb8u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xc8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0xc0u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xe8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0xc0u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xf0u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0xc0u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xf8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = (r1) + (0xc0u);
    r2 = (r0) + (0x100u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0xc0u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r0 + 0x118u), r3);
    r3 = (r1) + (0xc0u);
    _cfg_wr32((r0 + 0x11cu), r12);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r0 + 0x120u), r3);
    r3 = (r1) + (0xc8u);
    _cfg_wr32((r0 + 0x124u), r12);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r0 + 0x190u), r3);
    r3 = (r1) + (0xc8u);
    _cfg_wr32((r0 + 0x194u), r12);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r2 + 0x98u), r3);
    r3 = (r1) + (0xc8u);
    _cfg_wr32((r2 + 0x9cu), r12);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r2 + 0xa0u), r3);
    r3 = (r1) + (0xc8u);
    _cfg_wr32((r2 + 0xa4u), r12);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r2 + 0xa8u), r3);
    r3 = (r1) + (0xc8u);
    _cfg_wr32((r2 + 0xacu), r12);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r2 + 0xc0u), r3);
    r3 = (r1) + (0xc8u);
    _cfg_wr32((r2 + 0xc4u), r12);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r2 + 0xc8u), r3);
    r3 = (r1) + (0xd0u);
    _cfg_wr32((r2 + 0xccu), r12);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = (r2) + (0xe8u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = _cfg_rd32((r1 + 0xdcu));
    r1 = _cfg_rd32((r1 + 0xd8u));
    _cfg_wr32((r0 + 0x1f8u), r1);
    _cfg_wr32((r0 + 0x1fcu), r2);
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003935ec, 252)
extern "C" u32 __h18_lift_003935ec(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("engine_func_003935ec");
extern "C" u32 __h18_lift_003935ec(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[320];
    _cfg_zero_sp(sp_buf, 320u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r0 = r2;
    r9 = r1;
    r1 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x44u);
    r2 = (sp) + (0x68u);
    s[16] = _cfg_rd32((sp + 0x74u));
    { u32 _b = r2;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r8 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002b96f0(r0, r1, r2, r3);
    r1 = 0x10624dd3u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32(r5);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r4))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r0, 6u);
    r0 = (r1) - (_cfg_asr32(r0, 31u));
    r1 = (~(0x7cu));
    r5 = (r2) + ((r0 << 5u));
    r0 = (r0) * (r1);
    _cfg_wr32((r5 + 0x8u), r3);
    r2 = _cfg_rd32((r5 + 0x4u));
    r3 = r8;
    r0 = (r4) + ((r0 << 3u));
    r1 = _cfg_rd32(r2);
    r0 = (r0) + ((r0 << 2u));
    r2 = r7;
    r6 = (r1) + ((r0 << 2u));
    r1 = r9;
    r4 = _cfg_rd32((r6 + 0xcu));
    _cfg_wr32(sp, s[16]);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002a7060(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003936c8; }
    r0 = _cfg_rd16((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003936ac; }
    r0 = _cfg_rd8((r4 + 0xcu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003936c8; }
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = (r0) | (0x8000u);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd16s(r4);
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd16s((r4 + 0x2u));
    _cfg_wr32((sp + 0x1cu), r0);
L_003936ac:;
    r0 = _cfg_rd16((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003936c8; }
    r0 = _cfg_rd16s(r4);
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd16s((r4 + 0x2u));
    _cfg_wr32((sp + 0x1cu), r0);
L_003936c8:;
    r2 = (sp) + (0x4u);
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_00393a00(r0, r1, r2, r3);
    sp = (sp) + (0x44u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003946f0, 52)
extern "C" u32 script_vm_func_003946f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x1au), r1);
    _cfg_wr16((r0 + 0x1cu), r1);
    _cfg_wr32((r0 + 0x1eu), r1);
    _cfg_wr32((r0 + 0x22u), r1);
    _cfg_wr32((r0 + 0x26u), r1);
    _cfg_wr32((r0 + 0x2au), r1);
    _cfg_wr32((r0 + 0x2eu), r1);
    _cfg_wr32((r0 + 0x32u), r1);
    r0 = 0x49f91cu;
    _cfg_wr32((r0 + 0x54u), r1);
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0039f00c, 484)
extern "C" u32 __h18_lift_0039f00c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0039f00c");
extern "C" u32 __h18_lift_0039f00c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = (r0) + (0x5800u);
    r7 = (r7) + (0x288u);
    r10 = 0x49f91cu;
    r0 = _cfg_rd32(r7);
    r8 = 0x0u;
    r9 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = r8;
    if (Z || (N != V)) { goto L_0039f110; }
L_0039f038:;
    r1 = (r5) + ((r5 << 1u));
    r1 = (r1) + ((r5 << 4u));
    r0 = _cfg_rd8s((r4 + 0x60u));
    r1 = (r4) + ((r1 << 2u));
    r6 = (r1) + (0xc00u);
    r6 = (r6) + (0x288u);
    r1 = _cfg_rd16s((r6 + 0x6u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0039f0c8; }
    r0 = _cfg_rd32((r10 + 0x3e0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0039f0fc; }
    r1 = _cfg_rd8((r6 + 0x5u));
    (void)_cfg_sub_f(r1, 0xffu, N, Z, C, V);
    if (Z) { goto L_0039f0d0; }
    (void)_cfg_sub_f(r1, 0xfeu, N, Z, C, V);
    if (Z) { goto L_0039f0e8; }
    r0 = _cfg_rd8((r6 + 0x4u));
    r0 = __h18_call_0024c500(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0039f0c8; }
    r0 = _cfg_rd16s((r6 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039f0ac; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0039f0c8; }
L_0039f0ac:;
    r0 = _cfg_rd16s((r6 + 0x32u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039f0fc; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0039f0fc; }
L_0039f0c8:;
    _cfg_wr16((r6 + 0x34u), r8);
    goto L_0039f100;
L_0039f0d0:;
    r0 = _cfg_rd16s((r6 + 0x2eu));
    r0 = __h18_call_00316ef4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0039f0fc; }
    goto L_0039f0c8;
L_0039f0e8:;
    r0 = _cfg_rd16s((r6 + 0x2eu));
    r0 = __h18_call_002fb058(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0039f0c8; }
L_0039f0fc:;
    _cfg_wr16((r6 + 0x34u), r9);
L_0039f100:;
    r0 = _cfg_rd32(r7);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0039f038; }
L_0039f110:;
    r7 = (r4) + (0x6000u);
    r5 = 0x0u;
    r0 = _cfg_rd32((r7 + 0x1b0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0039f1dc; }
L_0039f124:;
    r1 = (r5) + ((r5 << 1u));
    r1 = (r1) + ((r5 << 4u));
    r0 = _cfg_rd8s((r4 + 0x60u));
    r1 = (r4) + ((r1 << 2u));
    r6 = (r1) + (0x5000u);
    r6 = (r6) + (0xa90u);
    r1 = _cfg_rd16s((r6 + 0x6u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0039f1ac; }
    r0 = _cfg_rd32((r10 + 0x3e0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0039f1c8; }
    r1 = _cfg_rd8((r6 + 0x5u));
    (void)_cfg_sub_f(r1, 0xffu, N, Z, C, V);
    if (Z) { goto L_0039f1b4; }
    r0 = _cfg_rd8((r6 + 0x4u));
    r0 = __h18_call_0024c500(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0039f1ac; }
    r0 = _cfg_rd16s((r6 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039f190; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0039f1ac; }
L_0039f190:;
    r0 = _cfg_rd16s((r6 + 0x32u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039f1c8; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0039f1c8; }
L_0039f1ac:;
    _cfg_wr16((r6 + 0x34u), r8);
    goto L_0039f1cc;
L_0039f1b4:;
    r0 = _cfg_rd16s((r6 + 0x2eu));
    r0 = __h18_call_00316ef4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0039f1ac; }
L_0039f1c8:;
    _cfg_wr16((r6 + 0x34u), r9);
L_0039f1cc:;
    r0 = _cfg_rd32((r7 + 0x1b0u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0039f124; }
L_0039f1dc:;
    r4 = (r4) + (0x5800u);
    r4 = (r4) + (0x28cu);
    _cfg_wr8(r4, r8);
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
// DECOMP_FUNC(0x0039fa90, 268)
extern "C" u32 __h18_lift_0039fa90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0039fa90");
extern "C" u32 __h18_lift_0039fa90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = __h18_call_00152434(r0, r1, r2, r3);
    r4 = 0x1cu;
    r0 = r5;
    r0 = __h18_call_00231300(r0, r1, r2, r3);
    r1 = 0x44cf78u;
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r0 = r4;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r12 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r0 + 0xau));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r3 = _cfg_rd16((r0 + 0x4u)); }
    if (Z) { r0 = _cfg_rd16((r0 + 0x6u)); }
    if (!Z) { r0 = _cfg_rd16s((r12 + 0x2u)); }
    if (!Z) { r3 = _cfg_rd16s(r12); }
    if (Z) { r0 = (r0) & ~(0x8000u); }
    _cfg_wr32(sp, r0);
    if (Z) { r3 = (r3) & ~(0x8000u); }
    r0 = r5;
    r0 = __h18_call_002348e0(r0, r1, r2, r3);
    r4 = 0x1cu;
    r0 = r5;
    r0 = __h18_call_00231300(r0, r1, r2, r3);
    r1 = 0x44cf84u;
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r0 = r4;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r12 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r0 + 0xau));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r3 = _cfg_rd16((r0 + 0x4u)); }
    if (Z) { r0 = _cfg_rd16((r0 + 0x6u)); }
    if (!Z) { r0 = _cfg_rd16s((r12 + 0x2u)); }
    if (!Z) { r3 = _cfg_rd16s(r12); }
    if (Z) { r0 = (r0) & ~(0x8000u); }
    _cfg_wr32(sp, r0);
    if (Z) { r3 = (r3) & ~(0x8000u); }
    r0 = r5;
    r0 = __h18_call_002348a0(r0, r1, r2, r3);
    r4 = 0x1cu;
    r0 = r5;
    r0 = __h18_call_00231300(r0, r1, r2, r3);
    r1 = 0x44cf90u;
    r1 = _cfg_rd32((r1 + (r0 << 2u)));
    r0 = r4;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r12 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r0 + 0xau));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r3 = _cfg_rd16((r0 + 0x4u)); }
    if (Z) { r0 = _cfg_rd16((r0 + 0x6u)); }
    if (!Z) { r0 = _cfg_rd16s((r12 + 0x2u)); }
    if (!Z) { r3 = _cfg_rd16s(r12); }
    if (Z) { r0 = (r0) & ~(0x8000u); }
    _cfg_wr32(sp, r0);
    if (Z) { r3 = (r3) & ~(0x8000u); }
    r0 = r5;
    r0 = __h18_call_00234840(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0039fb9c, 424)
extern "C" u32 __h18_lift_0039fb9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039fb9c");
extern "C" u32 __h18_lift_0039fb9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0x24u);
    r5 = r1;
    r4 = r0;
    r0 = __h18_call_00231300(r0, r1, r2, r3);
    r7 = 0x44cf78u;
    r6 = 0x1u;
    r3 = 0x0u;
    r2 = r3;
    r1 = _cfg_rd32((r7 + (r0 << 2u)));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = _cfg_rd32((r4 + 0x64u));
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0x4u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0039fc00; }
    r0 = r4;
    r0 = __h18_call_00231300(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + (r0 << 2u)));
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = (r0) + (0x2u);
    r0 = _cfg_rd32((r4 + 0x64u));
    r2 = r3;
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
L_0039fc00:;
    r0 = r4;
    r0 = __h18_call_00231300(r0, r1, r2, r3);
    r7 = 0x44cf84u;
    r3 = 0x0u;
    r2 = r3;
    r1 = _cfg_rd32((r7 + (r0 << 2u)));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = _cfg_rd32((r4 + 0x64u));
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0x4u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0039fc54; }
    r0 = r4;
    r0 = __h18_call_00231300(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + (r0 << 2u)));
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = (r0) + (0x2u);
    r0 = _cfg_rd32((r4 + 0x64u));
    r2 = r3;
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
L_0039fc54:;
    r0 = r4;
    r0 = __h18_call_00231300(r0, r1, r2, r3);
    r7 = 0x44cf90u;
    r3 = 0x0u;
    r2 = r3;
    r1 = _cfg_rd32((r7 + (r0 << 2u)));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = _cfg_rd32((r4 + 0x64u));
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r0 = (sp) + (0x20u);
    _cfg_wr32(sp, r0);
    r3 = (sp) + (0x1cu);
    r2 = (sp) + (0x18u);
    r1 = (sp) + (0x14u);
    r0 = r4;
    r0 = __h18_call_003c3084(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00231300(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x4u));
    r0 = _cfg_rd32((r7 + (r0 << 2u)));
    _cfg_logic_f((r1) & (0x150u), N, Z);
    r2 = (r0) + (0x1u);
    if (Z) { goto L_0039fcc4; }
    r0 = r4;
    r0 = __h18_call_00231300(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + (r0 << 2u)));
    r2 = (r0) + (0x2u);
L_0039fcc4:;
    r0 = (sp) + (0x14u);
    r1 = 0x1u;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x1cu);
    { u32 _b = r0;
    r6 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = _cfg_rd32((r4 + 0x64u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[4] = _cfg_rd32((r0 + 0x4u));
    s[5] = _cfg_rd32((r0 + 0xcu));
    s[2] = _cfg_rd32(r0);
    s[3] = _cfg_rd32((r0 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((sp + 0x10u), r1);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    r1 = (sp) + (0x4u);
    _cfg_wr32((sp + 0xcu), r5);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r12);
    }
    s[1] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    _cfg_wr32(sp, s[0]);
    r1 = _cfg_rd32((r0 + 0x10u));
    r3 = s[1];
    r0 = 0x2u;
    r0 = __h18_call_00231178(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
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
// DECOMP_FUNC(0x003a0294, 160)
extern "C" u32 shop_func_003a0294(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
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
    r5 = r0;
    r6 = 0x0u;
    r4 = r1;
    r9 = _cfg_rd16(r0);
    r8 = _cfg_rd16(r1);
    r7 = r6;
    r0 = r9;
    r0 = shop_func_002ae64c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (!Z) { goto L_003a02d4; }
    r0 = r9;
    r0 = func_00231060(r0, r1, r2, r3);
    r6 = r0;
L_003a02d4:;
    r0 = r8;
    r0 = shop_func_002ae64c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (!Z) { goto L_003a02f8; }
    r0 = r8;
    r0 = func_00231060(r0, r1, r2, r3);
    r7 = r0;
L_003a02f8:;
    r0 = _cfg_sub_f(r6, r7, N, Z, C, V);
    if (!Z) { goto L_003a031c; }
    r0 = r5;
    r6 = r4;
    r0 = engine_func_002310d8(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = engine_func_002310d8(r0, r1, r2, r3);
    r0 = (r4) - (r0);
L_003a031c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    r1 = 0x3a095cu;
    r3 = 0x400u;
    r2 = 0x4u;
    return func_002c5f50(r0, r1, r2, r3);
    return r0;
}
// DECOMP_FUNC(0x003a0f80, 548)
extern "C" u32 __h18_lift_003a0f80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003a0f80");
extern "C" u32 __h18_lift_003a0f80(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    sp = (sp) - (0xcu);
    r0 = _cfg_rd32((r0 + 0x160u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r5 + 0x164u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a116c; }
    r1 = 0x0u;
    r0 = 0x2bu;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a116c; }
    r4 = (r5) + (0x14000u);
    r4 = (r4) + (0x1d40u);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a0fdc; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00221d08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a116c; }
L_003a0fdc:;
    r4 = (r5) + (0x15c00u);
    r4 = (r4) + (0x144u);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a100c; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00221d08(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a116c; }
L_003a100c:;
    r0 = (r5) + (0x160u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r5 + 0x168u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = (r5) + (0x160u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r5 + 0x16cu), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_0029e8e8(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r1;
    r0 = __h18_call_0029e8c0(r0, r1, r2, r3);
    r6 = _cfg_rd8((r5 + 0x14u));
    r8 = _cfg_rd32((r5 + 0x18u));
    r9 = (~(0x0u));
    r1 = 0x0u;
    r0 = sp;
    r0 = __h18_call_00230aa8(r0, r1, r2, r3);
    r7 = r0;
    r4 = 0x0u;
    r0 = sp;
    r0 = __h18_call_00230a90(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_003a10e0; }
L_003a10a0:;
    r0 = (r4) + ((r4 << 2u));
    r0 = (r0) + ((r4 << 3u));
    r0 = (r7) + ((r0 << 3u));
    r1 = _cfg_rd16((r0 + 0x24u));
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x20u)); }
    if (Z) { (void)_cfg_sub_f(r0, r8, N, Z, C, V); }
    if (!Z) { goto L_003a10c8; }
    r9 = r4;
    goto L_003a10e0;
L_003a10c8:;
    r4 = (r4) + (0x1u);
    r0 = sp;
    r0 = __h18_call_00230a90(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_003a10a0; }
L_003a10e0:;
    r1 = r9;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00230aa8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00263978(r0, r1, r2, r3);
    r4 = 0x3b7u;
    r7 = 0x0u;
    r8 = 0x1u;
    r6 = (r4) + (0xc7u);
L_003a1108:;
    r0 = r4;
    r0 = __h18_call_0028ec74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003a1144; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!C || Z) { goto L_003a1108; }
    r4 = 0x47fu;
    r6 = 0x79eu;
L_003a1130:;
    r0 = r4;
    r0 = __h18_call_0028ec74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1174; }
L_003a1144:;
    _cfg_wr32((r5 + 0x8u), r7);
    r0 = r5;
    _cfg_wr32((r5 + 0x4u), r8);
    r0 = __h18_call_003a442c(r0, r1, r2, r3);
    r0 = 0x75u;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r1 = 0x323232ffu;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
L_003a116c:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_003a1174:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!C || Z) { goto L_003a1130; }
    r5 = (r5) + (0x4u);
    r0 = 0x3u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003a63d0, 344)
extern "C" u32 engine_func_003a63d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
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
    r6 = r1;
    r8 = r0;
    r10 = r2;
    r9 = r3;
    r7 = 0x0u;
    r0 = shop_func_002ae650(r0, r1, r2, r3);
    r11 = 0xffffu;
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_003a6418; }
    (void)_cfg_sub_f(r6, r11, N, Z, C, V);
    if (Z) { goto L_003a6410; }
    r2 = 0x1u;
    r1 = r10;
    r0 = r6;
    r0 = func_0034236c(r0, r1, r2, r3);
L_003a6410:;
    r0 = r8;
L_003a6414:;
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
L_003a6418:;
    r0 = r8;
    r0 = camp_func_00256a50(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop */
    if (Z) { goto L_003a651c; }
    r1 = _cfg_rd16((r5 + 0x28u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16((r5 + 0x2cu));
    if (!Z) { r0 = _cfg_rd16((r5 + 0x2au)); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16((r5 + 0x2eu)); }
    if (!Z) { r0 = (r0) + (r1); }
    r1 = _cfg_rd16((r5 + 0x30u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16((r5 + 0x32u)); }
    if (!Z) { r0 = (r0) + (r1); }
    r1 = _cfg_rd16((r5 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16((r5 + 0x36u)); }
    if (!Z) { r0 = (r0) + (r1); }
    r1 = _cfg_rd16((r5 + 0x38u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16((r5 + 0x3au)); }
    if (!Z) { r0 = (r0) + (r1); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a6414; }
    r0 = (r0) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = engine_func_002c0bcc(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0x0u;
    r4 = r0;
L_003a649c:;
    r1 = (r5) + ((r4 << 2u));
    r3 = _cfg_rd16((r1 + 0x28u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a6510; }
    r1 = _cfg_rd16((r1 + 0x2au));
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003a6510; }
    r0 = (r5) + ((r4 << 2u));
    (void)_cfg_sub_f(r6, r11, N, Z, C, V);
    r7 = _cfg_rd16((r0 + 0x28u));
    if (Z) { goto L_003a64ec; }
    r2 = 0x1u;
    r1 = r10;
    r0 = r6;
    r0 = func_0034236c(r0, r1, r2, r3);
    r2 = r4;
    r1 = r8;
    r0 = r6;
    r0 = r0;
L_003a64ec:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a651c; }
    r2 = 0x1u;
    r1 = r4;
    r0 = r8;
    r0 = r0;
    /* nop */
    /* nop */
    goto L_003a651c;
L_003a6510:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_003a649c; }
L_003a651c:;
    r0 = r7;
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
// DECOMP_FUNC(0x003a6528, 112)
extern "C" u32 battle_func_003a6528(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = 0x3b7u;
    r5 = (r4) + (0xc7u);
L_003a6534:;
    r0 = r4;
    r0 = battle_func_0028ec78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003a6570; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C || Z) { goto L_003a6534; }
    r4 = 0x47fu;
    r5 = 0x79eu;
L_003a655c:;
    r0 = r4;
    r0 = battle_func_0028ec78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a6578; }
L_003a6570:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003a6578:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (!C || Z) { goto L_003a655c; }
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003a68e0, 708)
extern "C" u32 script_vm_func_003a68e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[292];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 292));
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
    sp = (sp) - (0x14u);
    r7 = 0x0u;
    r0 = script_vm_func_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x72u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { r10 = 0x0u; }
    if (!Z) { goto L_003a6b98; }
    r0 = 0x6bu;
    r0 = battle_func_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a6920; }
    r0 = 0x69u;
    r0 = battle_func_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a6928; }
L_003a6920:;
    r7 = 0x5u;
    goto L_003a6938;
L_003a6928:;
    r0 = 0x68u;
    r0 = battle_func_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x2u; }
L_003a6938:;
    r8 = r7;
    r0 = script_vm_func_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0xcu));
    r9 = 0x51eb851fu;
    r1 = (r0) - (0x200u);
    r1 = _cfg_sub_f(r1, 0xa6u, N, Z, C, V);
    if (Z) { r7 = (r7) + (0x2u); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a69b8; }
    r0 = script_vm_func_002b66ec(r0, r1, r2, r3);
    r4 = _cfg_rd16s((r0 + 0x1cu));
    /* nop */
    r0 = script_vm_func_002b66ec(r0, r1, r2, r3);
    r1 = (r4) * (r7);
    r0 = _cfg_rd16s((r0 + 0x2au));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r9)) * static_cast<s64>(static_cast<s32>(r1))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r2, (_cfg_asr32(r1, 5u)) >= 32u ? 31u : (_cfg_asr32(r1, 5u)));
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x0u; }
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { r0 = r4; }
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = script_vm_func_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x1cu));
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (!Z && (N == V)) { r4 = r1; }
    if (!Z && (N == V)) { goto L_003a69b4; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (N != V) { r4 = 0x1u; }
L_003a69b4:;
    _cfg_wr16((r0 + 0x2au), r4);
L_003a69b8:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a6a6c; }
    r0 = 0x6bu;
    r0 = battle_func_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a6a6c; }
    r5 = 0x3u;
    r0 = camp_func_002a8a08(r0, r1, r2, r3);
    r6 = (r0) + (0x9000u);
    r6 = (r6) + (0x108u);
    r4 = 0x0u;
L_003a69e8:;
    r0 = _cfg_rd8s((r6 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003a6a60; }
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { _cfg_logic_f((r1) & (0x400u), N, Z); }
    if (Z) { _cfg_logic_f((r1) & (0x4u), N, Z); }
    if (!Z) { goto L_003a6a60; }
    r1 = _cfg_rd16s((r0 + 0xeu));
    r2 = (r1) * (r8);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r9)) * static_cast<s64>(static_cast<s32>(r2))); r2 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r2, (_cfg_asr32(r3, 5u)) >= 32u ? 31u : (_cfg_asr32(r3, 5u)));
    r2 = (r2) - (_cfg_asr32(r3, 31u));
    r3 = _cfg_rd16s((r0 + 0x2au));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { r2 = 0x0u; }
    r2 = (r2) + (r3);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    r3 = r1;
    if (!Z && (N == V)) { r2 = r3; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    if (Z) { goto L_003a6a60; }
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003a6a5c; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (N != V) { r2 = 0x1u; }
    r1 = r2;
L_003a6a5c:;
    _cfg_wr16((r0 + 0x2au), r1);
L_003a6a60:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_003a69e8; }
L_003a6a6c:;
    r7 = 0x2u;
    r5 = 0x3u;
    r0 = camp_func_002a8a08(r0, r1, r2, r3);
    r6 = (r0) + (0x9000u);
    r6 = (r6) + (0x108u);
    r4 = 0x0u;
    r8 = sp;
    r11 = (r7) + (0x1c4u);
L_003a6a8c:;
    r0 = _cfg_rd8s((r6 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003a6b8c; }
    r0 = camp_func_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { _cfg_logic_f((r1) & (0x400u), N, Z); }
    if (Z) { _cfg_logic_f((r1) & (0x4u), N, Z); }
    if (!Z) { goto L_003a6b8c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32((sp + 0x8u), r10);
    _cfg_wr32((sp + 0xcu), r10);
    _cfg_wr32((sp + 0x10u), r10);
    if (Z) { goto L_003a6b0c; }
    r1 = _cfg_rd16((r0 + 0x34u));
    _cfg_wr16(sp, r1);
    r1 = _cfg_rd16((r0 + 0x36u));
    _cfg_wr16((sp + 0x2u), r1);
    r1 = _cfg_rd16((r0 + 0x38u));
    _cfg_wr16((sp + 0x4u), r1);
    r1 = _cfg_rd16((r0 + 0x3au));
    _cfg_wr16((sp + 0x6u), r1);
    r1 = _cfg_rd16((r0 + 0x3cu));
    _cfg_wr16((sp + 0x8u), r1);
    r1 = _cfg_rd16((r0 + 0x3eu));
    _cfg_wr16((sp + 0xau), r1);
    r1 = _cfg_rd16((r0 + 0x40u));
    _cfg_wr16((sp + 0xcu), r1);
    r1 = _cfg_rd16((r0 + 0x42u));
    _cfg_wr16((sp + 0xeu), r1);
L_003a6b0c:;
    r1 = 0x0u;
L_003a6b10:;
    r2 = (r8) + ((r1 << 1u));
    r2 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a6b80; }
    (void)_cfg_sub_f(r2, r11, N, Z, C, V);
    if (!Z) { goto L_003a6b80; }
    r12 = _cfg_rd16s((r0 + 0xeu));
    r3 = _cfg_rd16s((r0 + 0x2au));
    r1 = (r12) * (r7);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r9)) * static_cast<s64>(static_cast<s32>(r1))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r2, (_cfg_asr32(r1, 5u)) >= 32u ? 31u : (_cfg_asr32(r1, 5u)));
    r2 = (r2) - (_cfg_asr32(r1, 31u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { r2 = 0x0u; }
    r1 = (r3) + (r2);
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    r2 = r12;
    if (!Z && (N == V)) { r1 = r2; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    if (Z) { goto L_003a6b8c; }
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (!Z && (N == V)) { r3 = r12; }
    if (!Z && (N == V)) { goto L_003a6b78; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (N != V) { r3 = 0x1u; }
L_003a6b78:;
    _cfg_wr16((r0 + 0x2au), r3);
    goto L_003a6b8c;
L_003a6b80:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V);
    if (N != V) { goto L_003a6b10; }
L_003a6b8c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_003a6a8c; }
L_003a6b98:;
    sp = (sp) + (0x14u);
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
    return r0;
}
// DECOMP_FUNC(0x003a6ba4, 708)
extern "C" u32 __h18_lift_003a6ba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003a6ba4");
extern "C" u32 __h18_lift_003a6ba4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r7 = 0x0u;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x72u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { r10 = 0x0u; }
    if (!Z) { goto L_003a6e5c; }
    r0 = 0x67u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a6be4; }
    r0 = 0x65u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a6bec; }
L_003a6be4:;
    r7 = 0x5u;
    goto L_003a6bfc;
L_003a6bec:;
    r0 = 0x64u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x2u; }
L_003a6bfc:;
    r8 = r7;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0xcu));
    r9 = 0x51eb851fu;
    r1 = (r0) - (0x200u);
    r1 = _cfg_sub_f(r1, 0xabu, N, Z, C, V);
    if (Z) { r7 = (r7) + (0x2u); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a6c7c; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r4 = _cfg_rd16s((r0 + 0x1eu));
    /* nop/hint */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = (r4) * (r7);
    r0 = _cfg_rd16s((r0 + 0x2cu));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r9)) * static_cast<s64>(static_cast<s32>(r1))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r1, 5u);
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x0u; }
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { r0 = r4; }
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x1eu));
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (!Z && (N == V)) { r4 = r1; }
    if (!Z && (N == V)) { goto L_003a6c78; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (N != V) { r4 = 0x1u; }
L_003a6c78:;
    _cfg_wr16((r0 + 0x2cu), r4);
L_003a6c7c:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a6d30; }
    r0 = 0x67u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a6d30; }
    r5 = 0x3u;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = (r0) + (0x9000u);
    r6 = (r6) + (0x108u);
    r4 = 0x0u;
L_003a6cac:;
    r0 = _cfg_rd8s((r6 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003a6d24; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { _cfg_logic_f((r1) & (0x400u), N, Z); }
    if (Z) { _cfg_logic_f((r1) & (0x4u), N, Z); }
    if (!Z) { goto L_003a6d24; }
    r1 = _cfg_rd16s((r0 + 0x10u));
    r2 = (r1) * (r8);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r9)) * static_cast<s64>(static_cast<s32>(r2))); r2 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r3, 5u);
    r2 = (r2) - (_cfg_asr32(r3, 31u));
    r3 = _cfg_rd16s((r0 + 0x2cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { r2 = 0x0u; }
    r2 = (r2) + (r3);
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    r3 = r1;
    if (!Z && (N == V)) { r2 = r3; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    if (Z) { goto L_003a6d24; }
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003a6d20; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (N != V) { r2 = 0x1u; }
    r1 = r2;
L_003a6d20:;
    _cfg_wr16((r0 + 0x2cu), r1);
L_003a6d24:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_003a6cac; }
L_003a6d30:;
    r7 = 0x2u;
    r5 = 0x3u;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = (r0) + (0x9000u);
    r6 = (r6) + (0x108u);
    r4 = 0x0u;
    r8 = sp;
    r11 = (r5) + (0x1c4u);
L_003a6d50:;
    r0 = _cfg_rd8s((r6 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003a6e50; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x44u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { _cfg_logic_f((r1) & (0x400u), N, Z); }
    if (Z) { _cfg_logic_f((r1) & (0x4u), N, Z); }
    if (!Z) { goto L_003a6e50; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32((sp + 0x8u), r10);
    _cfg_wr32((sp + 0xcu), r10);
    _cfg_wr32((sp + 0x10u), r10);
    if (Z) { goto L_003a6dd0; }
    r1 = _cfg_rd16((r0 + 0x34u));
    _cfg_wr16(sp, r1);
    r1 = _cfg_rd16((r0 + 0x36u));
    _cfg_wr16((sp + 0x2u), r1);
    r1 = _cfg_rd16((r0 + 0x38u));
    _cfg_wr16((sp + 0x4u), r1);
    r1 = _cfg_rd16((r0 + 0x3au));
    _cfg_wr16((sp + 0x6u), r1);
    r1 = _cfg_rd16((r0 + 0x3cu));
    _cfg_wr16((sp + 0x8u), r1);
    r1 = _cfg_rd16((r0 + 0x3eu));
    _cfg_wr16((sp + 0xau), r1);
    r1 = _cfg_rd16((r0 + 0x40u));
    _cfg_wr16((sp + 0xcu), r1);
    r1 = _cfg_rd16((r0 + 0x42u));
    _cfg_wr16((sp + 0xeu), r1);
L_003a6dd0:;
    r1 = 0x0u;
L_003a6dd4:;
    r2 = (r8) + ((r1 << 1u));
    r2 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a6e44; }
    (void)_cfg_sub_f(r2, r11, N, Z, C, V);
    if (!Z) { goto L_003a6e44; }
    r12 = _cfg_rd16s((r0 + 0x10u));
    r3 = _cfg_rd16s((r0 + 0x2cu));
    r1 = (r12) * (r7);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r9)) * static_cast<s64>(static_cast<s32>(r1))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r1, 5u);
    r2 = (r2) - (_cfg_asr32(r1, 31u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { r2 = 0x0u; }
    r1 = (r3) + (r2);
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    r2 = r12;
    if (!Z && (N == V)) { r1 = r2; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    if (Z) { goto L_003a6e50; }
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (!Z && (N == V)) { r3 = r12; }
    if (!Z && (N == V)) { goto L_003a6e3c; }
    (void)_cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (N != V) { r3 = 0x1u; }
L_003a6e3c:;
    _cfg_wr16((r0 + 0x2cu), r3);
    goto L_003a6e50;
L_003a6e44:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V);
    if (N != V) { goto L_003a6dd4; }
L_003a6e50:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    if (N != V) { goto L_003a6d50; }
L_003a6e5c:;
    sp = (sp) + (0x14u);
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
    return r0;
}
// DECOMP_FUNC(0x003a9dd4, 576)
extern "C" u32 __h18_lift_003a9dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003a9dd4");
extern "C" u32 __h18_lift_003a9dd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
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
    sp = (sp) - (0x58u);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x58u));
    r11 = 0x49f91cu;
    r0 = (r0) + (0xa400u);
    r0 = (r0) + (0x1b4u);
    _cfg_wr32((sp + 0x44u), r0);
    r0 = _cfg_rd32((sp + 0x58u));
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x1a8u);
    _cfg_wr32((sp + 0x48u), r0);
L_003a9e08:;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
L_003a9e10:;
    r0 = _cfg_rd32((sp + 0x44u));
    r3 = (sp) + (0x4u);
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003bc2d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x40u), r0);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((sp + 0x1cu), r0); }
    if (Z) { goto L_003a9f94; }
    goto L_003a9eec;
L_003a9e3c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a9eec; }
    r1 = (r0) + ((r0 << 1u));
    r0 = _cfg_rd32((sp + 0x40u));
    r0 = (r0) + ((r1 << 1u));
    r0 = _cfg_rd16((r0 + 0xau));
L_003a9e54:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a9f80; }
    r0 = __h18_call_003bca9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a9f6c; }
    r8 = r0;
    r9 = 0xfu;
    r5 = 0x0u;
L_003a9e78:;
    r0 = (r8) + ((r5 << 2u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a9f60; }
    r0 = __h18_call_0023ec74(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_003a9f60; }
L_003a9e98:;
    r0 = (r7) + ((r4 << 1u));
    r6 = _cfg_rd16((r0 + 0xcu));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a9f54; }
    r0 = r6;
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a9f54; }
    r0 = r6;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r10 = r0;
    r0 = r6;
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a9f54; }
    r1 = _cfg_rd32((r11 + 0x3e0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a9ef8; }
    goto L_003a9f18;
L_003a9eec:;
    r0 = _cfg_rd32((sp + 0x40u));
    r0 = _cfg_rd16((r0 + 0xeu));
    goto L_003a9e54;
L_003a9ef8:;
    r0 = _cfg_rd16((r0 + 0x16u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003a9f54; }
    r0 = _cfg_rd16(r10);
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a9f54; }
L_003a9f18:;
    r1 = _cfg_rd16(r10);
    r2 = 0x0u;
    r0 = (sp) + (0x20u);
    r0 = __h18_call_0022e310(r0, r1, r2, r3);
    r0 = _cfg_rd16(r10);
    r6 = 0x0u;
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = _cfg_rd32((r0 + 0x78u)); }
    r0 = 0x1u;
    _cfg_wr8((sp + 0x38u), r0);
    r0 = _cfg_rd32((sp + 0x48u));
    r1 = (sp) + (0x20u);
    _cfg_wr32((sp + 0x28u), r6);
    r0 = __h18_call_003ad828(r0, r1, r2, r3);
L_003a9f54:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_003a9e98; }
L_003a9f60:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r9, N, Z, C, V);
    if (N != V) { goto L_003a9e78; }
L_003a9f6c:;
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V);
    _cfg_wr32((sp + 0x1cu), r0);
    if (N != V) { goto L_003a9e3c; }
L_003a9f80:;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    _cfg_wr32((sp + 0x8u), r0);
    if (N != V) { goto L_003a9e10; }
L_003a9f94:;
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    _cfg_wr32((sp + 0x4u), r0);
    if (N != V) { goto L_003a9e08; }
    r2 = 0x1u;
    r0 = _cfg_rd32((sp + 0x58u));
    r1 = r2;
    r0 = __h18_call_0022cb88(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x58u));
    r2 = 0x5a8u;
    r4 = 0x1u;
    _cfg_wr32(sp, r4);
    _cfg_wr32((sp + 0x4u), r4);
    r2 = _cfg_rd16s((r0 + r2));
    r3 = 0x0u;
    r1 = 0xau;
    r0 = (r0) + (0x20u);
    r0 = __h18_call_002338c4(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x58u));
    r1 = 0x1u;
    r0 = (r0) + (0x20u);
    r0 = r0;
    r0 = _cfg_rd32((sp + 0x58u));
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x2du), r4);
    r0 = _cfg_rd32((sp + 0x58u));
    _cfg_wr8((r0 + 0x94u), r1);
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
    return r0;
}
// DECOMP_FUNC(0x003ae50c, 96)
extern "C" u32 func_003ae50c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r1;
    r6 = r2;
    r4 = _cfg_rd32((r0 + 0x20u));
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x460u);
    r0 = func_00206184(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ae548; }
    r0 = (r4) + (0x7e00u);
    r1 = _cfg_rd16((r0 + 0x4eu));
    _cfg_wr16(r5, r1);
    r0 = _cfg_rd16((r0 + 0x50u));
    _cfg_wr16(r6, r0);
L_003ae548:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003af31c, 100)
extern "C" u32 func_003af31c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32((r0 + 0x20u));
    r0 = (r4) + (0x8u);
    r0 = camp_func_0028c850(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003af34c; }
    r0 = (r4) + (0x2200u);
    r0 = func_0031f6a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_003af350; }
L_003af34c:;
    r0 = 0x0u;
L_003af350:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003ba3f8, 228)
extern "C" u32 script_vm_func_003ba3f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0xcu);
    r4 = r0;
    r0 = script_vm_func_002897fc(r0, r1, r2, r3);
    r1 = _cfg_rd8(r0);
    r5 = 0x0u;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_003ba42c; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_003ba454; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003ba4bc; }
    goto L_003ba490;
L_003ba42c:;
    r1 = (r0) + (0x4u);
    r2 = _cfg_rd8((r0 + 0x3u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    }
    r1 = _cfg_rd8((r0 + 0x2u));
    r0 = _cfg_rd8((r0 + 0x1u));
    r0 = script_vm_func_002897dc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) | (0x80000u);
    r0 = (r0) | (0x10u);
    goto L_003ba4b8;
L_003ba454:;
    r1 = (r0) + (0x4u);
    r2 = _cfg_rd8((r0 + 0x1u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    }
    r1 = _cfg_rd8((r0 + 0x2u));
    r0 = (r2) + (0x64u);
    r2 = (~(0x0u));
    r0 = script_vm_func_002897dc(r0, r1, r2, r3);
    r1 = 0x49f91cu;
    r0 = (~(0x0u));
    _cfg_wr32((r1 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) | (0x80000u);
    r0 = (r0) | (0x10u);
    _cfg_wr32((r4 + 0x20u), r0);
    goto L_003ba4bc;
L_003ba490:;
    _cfg_wr16(sp, r5);
    _cfg_wr16((sp + 0x2u), r5);
    _cfg_wr16((sp + 0x4u), r5);
    r0 = _cfg_rd8((r0 + 0x1u));
    r1 = sp;
    _cfg_wr16(sp, r0);
    r0 = (r4) + (0x42u);
    r0 = script_vm_func_002bd9ec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) | (0x10u);
L_003ba4b8:;
    _cfg_wr32((r4 + 0x20u), r0);
L_003ba4bc:;
    /* nop */
    r0 = script_vm_func_00289770(r0, r1, r2, r3);
    r4 = (r4) + (0x28u);
    r0 = 0x5u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003bbdb8, 264)
extern "C" u32 ui_func_003bbdb8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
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
    r5 = r0;
    r6 = r1;
    r4 = 0x0u;
    r3 = r4;
    r2 = 0xffu;
    r1 = 0x3u;
    r0 = 0x2u;
    r0 = func_002eba94(r0, r1, r2, r3);
    r0 = 0xe5cu;
    r0 = ui_func_00357a28(r0, r1, r2, r3);
    r2 = 0x43de3cu;
    r1 = 0x1200u;
    _cfg_wr32(sp, r1);
    r1 = (r2) - (0x84u);
    r3 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r1);
    r0 = engine_func_002e0dd0(r0, r1, r2, r3);
    r0 = 0x4cu;
    _cfg_wr32(sp, r0);
    r0 = 0x43ddf2u;
    r1 = _cfg_rd32((r5 + 0x8u));
    r3 = r6;
    r2 = 0xc80u;
    r0 = engine_func_0021f480(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (!N) { goto L_003bbe70; }
    r1 = 0xe0a1086cu;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r4 = 0x5u; }
    if (Z) { goto L_003bbe78; }
    r1 = 0xe0a1086du;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r4 = 0x9u; }
    if (Z) { goto L_003bbe78; }
    r1 = 0xc8e10865u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r1 = (r1) + (0x1u); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { r4 = 0x41u; }
    if (Z) { goto L_003bbe78; }
    r1 = 0xc8a10bf0u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r4 = 0x21u; }
    if (!Z) { r4 = 0x11u; }
    goto L_003bbe78;
L_003bbe70:;
    r0 = (r5) + (0xcu);
    r0 = func_002d5544(r0, r1, r2, r3);
L_003bbe78:;
    r0 = r4;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003bbf14, 156)
extern "C" u32 ui_func_003bbf14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = 0x0u;
    r6 = 0xc56u;
    r0 = r6;
    r0 = ui_func_00357a28(r0, r1, r2, r3);
    r5 = 0xababababu;
    r1 = r5;
    r0 = ui_func_0022af18(r0, r1, r2, r3);
    r0 = r6;
    r0 = ui_func_00357a28(r0, r1, r2, r3);
    r1 = r5;
    r0 = engine_func_0022af30(r0, r1, r2, r3);
    r6 = 0xbd3u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x1u; }
    r0 = r6;
    r0 = ui_func_00357a28(r0, r1, r2, r3);
    r5 = 0x112233u;
    r1 = r5;
    r0 = ui_func_0022af18(r0, r1, r2, r3);
    r0 = r6;
    r0 = ui_func_00357a28(r0, r1, r2, r3);
    r1 = r5;
    r0 = engine_func_0022af30(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0xe5cu;
    if (!Z) { r4 = 0x2u; }
    r0 = ui_func_00357a28(r0, r1, r2, r3);
    r1 = 0x43ddb8u;
    r1 = _cfg_rd32(r1);
    r0 = ui_func_0022af18(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003bce40, 88)
extern "C" u32 __h18_lift_003bce40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003bce40");
extern "C" u32 __h18_lift_003bce40(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_003bce8c; }
    r0 = _cfg_rd32((r4 + 0x38u));
    _cfg_logic_f((r0) & (0x7f0000u), N, Z);
    if (Z) { goto L_003bce8c; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x38u));
    r0 = _cfg_rd32(r0);
    r3 = 0x64u;
    r1 = 0x51eb851fu;
    r2 = (r2 << 9u);
    r2 = (r3) - ((r2 >> 25u));
    r0 = (r0) * (r2);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r0, 5u);
    r5 = (r1) - (_cfg_asr32(r0, 31u));
L_003bce8c:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003bf7d0, 2660)
extern "C" u32 __h18_lift_003bf7d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bf7d0");
extern "C" u32 __h18_lift_003bf7d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r10 = r2;
    r5 = 0x0u;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r9 = r0;
    r0 = r6;
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_003c0228; }
    r2 = _cfg_rd8s((r6 + 0x32u));
    r8 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bf85c; }
    (void)_cfg_add_f(r2, 0x5u, N, Z, C, V);
    if (Z) { goto L_003bfa5c; }
    (void)_cfg_add_f(r2, 0x6u, N, Z, C, V);
    if (Z) { goto L_003bfae0; }
    (void)_cfg_add_f(r2, 0x7u, N, Z, C, V);
    if (Z) { goto L_003bfb70; }
    (void)_cfg_add_f(r2, 0x9u, N, Z, C, V);
    if (Z) { goto L_003bfbfc; }
    r3 = r10;
    r1 = 0x7u;
    r0 = r4;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (0x0u) - (r0); }
    r5 = r0;
    r2 = _cfg_rd8s((r6 + 0x32u));
    r3 = r10;
    r1 = 0x8u;
    r0 = r4;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
L_003bf85c:;
    r2 = _cfg_rd8s((r6 + 0x34u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bf8bc; }
    (void)_cfg_add_f(r2, 0x5u, N, Z, C, V);
    if (Z) { goto L_003bfc50; }
    (void)_cfg_add_f(r2, 0x6u, N, Z, C, V);
    if (Z) { goto L_003bfcd4; }
    (void)_cfg_add_f(r2, 0x7u, N, Z, C, V);
    if (Z) { goto L_003bfd68; }
    r0 = _cfg_rd8s((r6 + 0x32u));
    (void)_cfg_add_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_003bfdf4; }
    r3 = r10;
    r1 = 0xbu;
    r0 = r4;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (0x0u) - (r0); }
    r5 = (r5) + (r0);
    r2 = _cfg_rd8s((r6 + 0x34u));
    r3 = r10;
    r1 = 0x9u;
    r0 = r4;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
L_003bf8bc:;
    r2 = _cfg_rd8s((r6 + 0x33u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bf908; }
    (void)_cfg_add_f(r2, 0x5u, N, Z, C, V);
    if (Z) { goto L_003bfe48; }
    (void)_cfg_add_f(r2, 0x6u, N, Z, C, V);
    if (Z) { goto L_003bfe90; }
    (void)_cfg_add_f(r2, 0x7u, N, Z, C, V);
    if (Z) { goto L_003bfee0; }
    r0 = _cfg_rd8s((r6 + 0x32u));
    (void)_cfg_add_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_003bff30; }
    r3 = r10;
    r1 = 0xau;
    r0 = r4;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (0x0u) - (r0); }
    r5 = (r5) + (r0);
L_003bf908:;
    r0 = _cfg_rd8((r6 + 0x35u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003bfa2c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x80u)); }
    if (Z) { r0 = r8; }
    r7 = (0x0u) - (r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x80u), r7); }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x82u)); }
    if (Z) { r0 = r8; }
    r7 = (0x0u) - (r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x82u), r7); }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x84u)); }
    if (Z) { r0 = r8; }
    r7 = (0x0u) - (r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x84u), r7); }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x86u)); }
    if (Z) { r0 = r8; }
    r7 = (0x0u) - (r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x86u), r7); }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x88u)); }
    if (Z) { r0 = r8; }
    r7 = (0x0u) - (r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x88u), r7); }
L_003bfa2c:;
    r0 = _cfg_rd8((r6 + 0x35u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003bff7c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x8cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003bff5c; }
    goto L_003bff7c;
L_003bfa5c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x80u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003bfa9c; }
    r5 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x80u), r8); }
L_003bfa9c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x82u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003bf85c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bf85c; }
    goto L_003bfbf4;
L_003bfae0:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bfb28; }
    r0 = _cfg_rd16s((r0 + 0x80u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003bfb28; }
    r5 = (0x0u) - (r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x80u), r8); }
L_003bfb28:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bf85c; }
    r0 = _cfg_rd16s((r0 + 0x82u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003bf85c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x80u), r8); }
    goto L_003bf85c;
L_003bfb70:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x80u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (N != V) { r0 = (0x0u) - (r0); }
    if (Z) { goto L_003bfbb4; }
    r5 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x80u), r8); }
L_003bfbb4:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x82u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003bf85c; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bf85c; }
L_003bfbf4:;
    _cfg_wr16((r0 + 0x82u), r8);
    goto L_003bf85c;
L_003bfbfc:;
    r0 = 0x7u;
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x80u), r7); }
    r0 = 0x8u;
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x82u), r7); }
    goto L_003bf85c;
L_003bfc50:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x88u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003bfc90; }
    r5 = (r5) + (r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x88u), r8); }
L_003bfc90:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x84u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003bf8bc; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bf8bc; }
    goto L_003bfdec;
L_003bfcd4:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bfd1c; }
    r0 = _cfg_rd16s((r0 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003bfd1c; }
    r5 = (r5) - (r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x88u), r8); }
L_003bfd1c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bf8bc; }
    r0 = _cfg_rd16s((r0 + 0x84u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003bf8bc; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bf8bc; }
    goto L_003bfdec;
L_003bfd68:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x88u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (N != V) { r0 = (0x0u) - (r0); }
    if (Z) { goto L_003bfdac; }
    r5 = (r5) + (r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x88u), r8); }
L_003bfdac:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x84u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003bf8bc; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bf8bc; }
L_003bfdec:;
    _cfg_wr16((r0 + 0x84u), r8);
    goto L_003bf8bc;
L_003bfdf4:;
    r0 = 0xbu;
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x88u), r7); }
    r0 = 0x9u;
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x84u), r7); }
    goto L_003bf8bc;
L_003bfe48:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x86u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003bf908; }
    r5 = (r5) + (r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bf908; }
    goto L_003bff28;
L_003bfe90:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bf908; }
    r0 = _cfg_rd16s((r0 + 0x86u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003bf908; }
    r5 = (r5) - (r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bf908; }
    goto L_003bff28;
L_003bfee0:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r0 + 0x86u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (N != V) { r0 = (0x0u) - (r0); }
    if (Z) { goto L_003bf908; }
    r5 = (r5) + (r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003bf908; }
L_003bff28:;
    _cfg_wr16((r0 + 0x86u), r8);
    goto L_003bf908;
L_003bff30:;
    r0 = 0xau;
    r0 = __h18_call_00245e2c(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x86u), r7); }
    goto L_003bf908;
L_003bff5c:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x3u; }
    if (!Z) { _cfg_wr16((r0 + 0x8cu), r1); }
L_003bff7c:;
    r0 = _cfg_rd32((r6 + 0x38u));
    _cfg_logic_f((r0) & (0x8000000u), N, Z);
    if (Z) { goto L_003bffac; }
    r0 = (r0 << 4u);
    r3 = r10;
    r2 = (r0 >> 31u);
    r1 = 0xeu;
    r0 = r4;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (0x0u) - (r0); }
    r5 = (r5) + (r0);
L_003bffac:;
    r0 = _cfg_rd32((r6 + 0x38u));
    _cfg_logic_f((r0) & (0x10000000u), N, Z);
    if (Z) { goto L_003bffdc; }
    r0 = (r0 << 3u);
    r3 = r10;
    r2 = (r0 >> 31u);
    r1 = 0xfu;
    r0 = r4;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (0x0u) - (r0); }
    r5 = (r5) + (r0);
L_003bffdc:;
    r0 = _cfg_rd32((r6 + 0x38u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { goto L_003c000c; }
    r0 = (r0 << 24u);
    r3 = r10;
    r2 = (r0 >> 31u);
    r1 = 0x10u;
    r0 = r4;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (0x0u) - (r0); }
    r5 = (r5) + (r0);
L_003c000c:;
    r0 = _cfg_rd32((r6 + 0x38u));
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { goto L_003c003c; }
    r0 = (r0 << 23u);
    r3 = r10;
    r2 = (r0 >> 31u);
    r1 = 0x11u;
    r0 = r4;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (0x0u) - (r0); }
    r5 = (r5) + (r0);
L_003c003c:;
    r0 = _cfg_rd32((r6 + 0x38u));
    _cfg_logic_f((r0) & (0x1000000u), N, Z);
    if (Z) { goto L_003c006c; }
    r0 = (r0 << 7u);
    r3 = r10;
    r2 = (r0 >> 31u);
    r1 = 0x12u;
    r0 = r4;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (0x0u) - (r0); }
    r5 = (r5) + (r0);
L_003c006c:;
    r0 = _cfg_rd32((r6 + 0x38u));
    _cfg_logic_f((r0) & (0x2000000u), N, Z);
    if (Z) { goto L_003c009c; }
    r0 = (r0 << 6u);
    r3 = r10;
    r2 = (r0 >> 31u);
    r1 = 0x13u;
    r0 = r4;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (0x0u) - (r0); }
    r5 = (r5) + (r0);
L_003c009c:;
    r0 = _cfg_rd8((r6 + 0x35u));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_003c00c0; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x96u), r8); }
L_003c00c0:;
    r0 = _cfg_rd8((r6 + 0x35u));
    r0 = (r0 >> 7u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003c00e4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr16((r0 + 0x98u), r8); }
L_003c00e4:;
    r0 = _cfg_rd32((r6 + 0x38u));
    _cfg_logic_f((r0) & (0x4000000u), N, Z);
    if (Z) { goto L_003c0114; }
    r0 = (r0 << 5u);
    r3 = r10;
    r2 = (r0 >> 31u);
    r1 = 0x14u;
    r0 = r4;
    r0 = __h18_call_00255318(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (0x0u) - (r0); }
    r5 = (r5) + (r0);
L_003c0114:;
    r0 = _cfg_rd8((r6 + 0x46u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c0134; }
    r1 = r4;
    r0 = r9;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r1 = _cfg_rd8((r6 + 0x46u));
    _cfg_wr32((r0 + 0xc4u), r1);
L_003c0134:;
    r0 = _cfg_rd8((r6 + 0x35u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003c0154; }
    r1 = (r9) + (0x4000u);
    r1 = (r1) + (0x4a0u);
    r2 = _cfg_rd32(r1);
    r2 = (r2) | (0x400u);
    _cfg_wr32(r1, r2);
L_003c0154:;
    r0 = _cfg_rd8((r6 + 0x4fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c0228; }
    r1 = r4;
    r0 = r9;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c0228; }
    r2 = _cfg_rd32(r0);
    r1 = 0x51eb851fu;
    _cfg_logic_f((r2) & (0x2u), N, Z);
    if (Z) { goto L_003c01c0; }
    r2 = _cfg_rd32((r0 + 0x278u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c0228; }
    r0 = (r0) + (0x100u);
    r2 = _cfg_rd16s((r2 + 0x1cu));
    r3 = _cfg_rd16s((r0 + 0xb6u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z) { goto L_003c0228; }
L_003c01a8:;
    r3 = _cfg_rd8((r6 + 0x4fu));
    r2 = (r2) * (r3);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r2))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r1, 5u);
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    goto L_003c0224;
L_003c01c0:;
    _cfg_logic_f((r2) & (0x8u), N, Z);
    if (Z) { goto L_003c01ec; }
    r2 = _cfg_rd32((r0 + 0x27cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c0228; }
    r0 = (r0) + (0x100u);
    r2 = _cfg_rd16s((r2 + 0xeu));
    r3 = _cfg_rd16s((r0 + 0xb6u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (Z) { goto L_003c01a8; }
    goto L_003c0228;
L_003c01ec:;
    _cfg_logic_f((r2) & (0x10u), N, Z);
    if (Z) { goto L_003c0228; }
    r2 = _cfg_rd32((r0 + 0x284u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c0228; }
    r0 = (r0) + (0x100u);
    r2 = _cfg_rd32((r2 + 0x4u));
    r3 = _cfg_rd16s((r0 + 0xb6u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z) { goto L_003c0228; }
    r3 = _cfg_rd8((r6 + 0x4fu));
    r2 = (r2) * (r3);
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r2)); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r1 = (r1 >> 5u);
L_003c0224:;
    _cfg_wr16((r0 + 0xb6u), r1);
L_003c0228:;
    r0 = r5;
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
// DECOMP_FUNC(0x003c1cdc, 100)
extern "C" u32 __h18_lift_003c1cdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003c1cdc");
extern "C" u32 __h18_lift_003c1cdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r4 = _cfg_rd8((r2 + 0xau));
    r12 = _cfg_rd16((r2 + 0x6u));
    r3 = 0x270fu;
    r12 = r12 + static_cast<u32>((static_cast<s32>(static_cast<s16>(r0))) * (static_cast<s32>(static_cast<s16>(r4))));
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (Z || (N != V)) { r12 = ((r12) & 0xFFFFu); }
    if (!Z && (N == V)) { r12 = r3; }
    _cfg_wr16(r1, r12);
    r12 = _cfg_rd16((r2 + 0x8u));
    r2 = _cfg_rd8((r2 + 0xbu));
    r0 = r12 + static_cast<u32>((static_cast<s32>(static_cast<s16>(r0))) * (static_cast<s32>(static_cast<s16>(r2))));
    r2 = ((r0 << 4u)) - (r0);
    r0 = 0x51eb851fu;
    r2 = (r2) + ((r2 << 1u));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r0)) * static_cast<s64>(static_cast<s32>(r2))); r2 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r0, 5u);
    r0 = (r2) - (_cfg_asr32(r0, 31u));
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (Z || (N != V)) { r3 = ((r0) & 0xFFFFu); }
    _cfg_wr16((r1 + 0x2u), r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003c1e6c, 184)
extern "C" u32 __h18_lift_003c1e6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c1e6c");
extern "C" u32 __h18_lift_003c1e6c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r2;
    r7 = r1;
    r4 = r1;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x3u));
    r0 = (r4) - (r0);
    r6 = (r0) + (0x1u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r6 = 0x64u; }
    if (Z || (N != V)) { goto L_003c1eb8; }
    (void)_cfg_sub_f(r6, 0xau, N, Z, C, V);
    if (!Z && (N == V)) { r6 = 0xau; }
    r1 = 0x2u;
    r0 = 0x9u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r0 = (r0) + ((r6 << 1u));
    r6 = _cfg_rd16((r0 - 0x2u));
L_003c1eb8:;
    r8 = 0x51eb851fu;
    r9 = 0x0u;
L_003c1ec0:;
    (void)_cfg_sub_f(r4, 0x63u, N, Z, C, V);
    if (Z) { goto L_003c1f18; }
    r1 = 0x1u;
    r0 = 0x9u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x63u, N, Z, C, V);
    if (N != V) { r0 = (r0) + ((r4 << 2u)); }
    if (N == V) { r0 = r9; }
    if (N != V) { r0 = _cfg_rd32((r0 - 0x4u)); }
    r0 = (r0) * (r6);
    { u64 _p = (static_cast<u64>(r8) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_rd32(r5);
    r0 = (r0 >> 5u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C) { goto L_003c1f18; }
    r0 = (r1) - (r0);
    r4 = (r4) + (0x1u);
    _cfg_wr32(r5, r0);
    goto L_003c1ec0;
L_003c1f18:;
    r0 = (r4) - (r7);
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
// DECOMP_FUNC(0x003c1f24, 236)
extern "C" u32 __h18_lift_003c1f24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c1f24");
extern "C" u32 __h18_lift_003c1f24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 48u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, r5);
    _cfg_wr32(sp + 16u, r6);
    _cfg_wr32(sp + 20u, r7);
    _cfg_wr32(sp + 24u, r8);
    _cfg_wr32(sp + 28u, r9);
    _cfg_wr32(sp + 32u, r10);
    _cfg_wr32(sp + 36u, r11);
    _cfg_wr32(sp + 40u, r12);
    _cfg_wr32(sp + 44u, lr);
    r0 = r1;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r12 = _cfg_rd8((r0 + 0x25u));
    r3 = _cfg_rd8((r0 + 0x24u));
    r5 = _cfg_rd8((r0 + 0x26u));
    r1 = 0x0u;
    r12 = (r12 << 8u);
    r3 = (r3) | (r1);
    r6 = (r12) & (0xff00u);
    r7 = (r5 << 16u);
    r2 = _cfg_rd16((r0 + 0x16u));
    lr = _cfg_rd16((r0 + 0x14u));
    r8 = (r7) & (0xff0000u);
    r3 = (r3) | (r6);
    r4 = _cfg_rd8((r0 + 0x18u));
    r9 = _cfg_rd8((r0 + 0x27u));
    r6 = _cfg_rd8((r0 + 0x28u));
    r5 = _cfg_rd8((r0 + 0x19u));
    r7 = (r1) | ((lr << 16u));
    r0 = _cfg_rd8((r0 + 0x3u));
    r12 = (r1) | (r2);
    r10 = (r4 << 16u);
    r10 = (r10) & (0xff0000u);
    lr = lr + static_cast<u32>((static_cast<s32>(static_cast<s16>(r0))) * (static_cast<s32>(static_cast<s16>(r4))));
    r0 = r2 + (r0 * r5);
    r3 = (r3) | (r8);
    r8 = (r12) | (r10);
    r12 = (r7) & ~(0xffu);
    r2 = ((r0 << 4u)) - (r0);
    r0 = 0x51eb851fu;
    r7 = 0x270fu;
    r2 = (r2) + ((r2 << 1u));
    r1 = (r1 >> 16u);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r0)) * static_cast<s64>(static_cast<s32>(r2))); r2 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    (void)_cfg_sub_f(lr, r7, N, Z, C, V);
    if (Z || (N != V)) { lr = ((lr) & 0xFFFFu); }
    if (!Z && (N == V)) { lr = r7; }
    r1 = (r1 << 16u);
    lr = ((lr) & 0xFFFFu);
    r2 = _cfg_asr32(r0, 5u);
    r1 = (r1) | (lr);
    r0 = (r2) - (_cfg_asr32(r0, 31u));
    r2 = ((r1) & 0xFFFFu);
    r1 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    r3 = (r3) | ((r9 << 24u));
    r12 = (r12) | (r6);
    if (Z || (N != V)) { r7 = ((r0) & 0xFFFFu); }
    _cfg_wr32(r1, r3);
    r6 = (r8) | ((r5 << 24u));
    _cfg_wr32((r1 + 0x4u), r12);
    r0 = (r2) | ((r7 << 16u));
    _cfg_wr32((r1 + 0x8u), r6);
    _cfg_wr32((r1 + 0xcu), r0);
    sp = (sp) + (0x8u);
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
// DECOMP_FUNC(0x003c211c, 312)
extern "C" u32 __h18_lift_003c211c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c211c");
extern "C" u32 __h18_lift_003c211c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r6 = 0x0u;
    _cfg_wr8((r4 + 0x76u), r0);
    _cfg_wr32((r4 + 0x30u), r6);
    r1 = r6;
    r0 = 0x9u;
    _cfg_wr16((r4 + 0x72u), r6);
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = _cfg_rd8s(r0);
    _cfg_wr16((r4 + 0x12u), r1);
    r1 = _cfg_rd8s((r0 + 0x1u));
    _cfg_wr16((r4 + 0x14u), r1);
    r1 = _cfg_rd8s((r0 + 0x2u));
    _cfg_wr16((r4 + 0x16u), r1);
    r1 = _cfg_rd8s((r0 + 0x3u));
    _cfg_wr16((r4 + 0x18u), r1);
    r0 = _cfg_rd8s((r0 + 0x4u));
    r1 = 0x0u;
    _cfg_wr16((r4 + 0x1au), r0);
    r0 = 0x9u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r2 = _cfg_rd8((r0 + 0xcu));
    r1 = _cfg_rd8((r0 + 0xbu));
    r3 = _cfg_rd8((r0 + 0xau));
    r12 = (r6) & ~(0x1u);
    r1 = (r1) | (r12);
    r5 = (r2 << 16u);
    r2 = _cfg_rd8((r0 + 0x9u));
    r12 = _cfg_rd8((r0 + 0xdu));
    r0 = (r3 << 16u);
    r3 = (r5) & (0xff0000u);
    r0 = (r0) | (r6);
    r1 = (r1) | (r3);
    r2 = (r2) | (r0);
    r0 = (r1) | ((r12 << 24u));
    r1 = _cfg_rd8((r4 + 0x76u));
    r5 = (r0 << 8u);
    r12 = (r2 >> 16u);
    r5 = (r5 >> 24u);
    r2 = 0x270fu;
    r12 = r12 + static_cast<u32>((static_cast<s32>(static_cast<s16>(r1))) * (static_cast<s32>(static_cast<s16>(r5))));
    r3 = (r4) + (0xeu);
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (Z || (N != V)) { r12 = ((r12) & 0xFFFFu); }
    if (!Z && (N == V)) { r12 = r2; }
    _cfg_wr16(r3, r12);
    r12 = ((r0) & 0xFFFFu);
    r0 = (r0 >> 24u);
    r0 = r12 + static_cast<u32>((static_cast<s32>(static_cast<s16>(r1))) * (static_cast<s32>(static_cast<s16>(r0))));
    r1 = ((r0 << 4u)) - (r0);
    r0 = 0x51eb851fu;
    r1 = (r1) + ((r1 << 1u));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r0)) * static_cast<s64>(static_cast<s32>(r1))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r0, 5u);
    r0 = (r1) - (_cfg_asr32(r0, 31u));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (Z || (N != V)) { r2 = ((r0) & 0xFFFFu); }
    r0 = 0x0u;
    _cfg_wr16((r3 + 0x2u), r2);
    r0 = __h18_call_0029960c(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0x1cu));
    _cfg_wr16((r4 + 0x2au), r0);
    r0 = _cfg_rd16((r4 + 0x1eu));
    _cfg_wr16((r4 + 0x2cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003c7988, 268)
extern "C" u32 battle_func_003c7988(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = (r1) + (0x4000u);
    r5 = (r5) + (0x4a0u);
    r4 = r0;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x100000u), N, Z);
    if (Z) { goto L_003c79f8; }
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_003c79f8; }
    r0 = 0x4342c8u;
    r0 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r0 + 0x760u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003c79e0; }
    r2 = 0x1u;
    r0 = battle_func_00256b80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c79e0; }
    r1 = 0x0u;
    r0 = r1;
    r0 = battle_func_00256b04(r0, r1, r2, r3);
L_003c79e0:;
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = battle_func_00256ad8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) | (0x1u);
    _cfg_wr32((r4 + 0x4u), r0);
L_003c79f8:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = script_vm_func_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003c7a68; }
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x100000u), N, Z);
    if (Z) { goto L_003c7a48; }
    r0 = 0x0u;
    r0 = battle_func_00293074(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x20000000u), N, Z);
    if (Z) { goto L_003c7a48; }
    r0 = 0x439ca8u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = script_vm_func_00242a80(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r1 = (r1) & ~(0x20000000u);
    _cfg_wr32(r5, r1);
L_003c7a48:;
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
    r1 = _cfg_rd32(r5);
    r0 = 0x435d18u;
    r1 = (r1) & ~(0x100000u);
    _cfg_wr32(r5, r1);
    r0 = _cfg_rd32(r0);
    r0 = func_0022a498(r0, r1, r2, r3);
L_003c7a68:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = 0xffffu;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r0 = (r0) + (0x1u); }
    if (N != V) { _cfg_wr32((r4 + 0x28u), r0); }
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003ca558, 388)
extern "C" u32 __h18_lift_003ca558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ca558");
extern "C" u32 __h18_lift_003ca558(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 44u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r4);
    _cfg_wr32(sp + 12u, r5);
    _cfg_wr32(sp + 16u, r6);
    _cfg_wr32(sp + 20u, r7);
    _cfg_wr32(sp + 24u, r8);
    _cfg_wr32(sp + 28u, r9);
    _cfg_wr32(sp + 32u, r10);
    _cfg_wr32(sp + 36u, r11);
    _cfg_wr32(sp + 40u, lr);
    sp = (sp) - (0x34u);
    r6 = r0;
    r0 = 0x32u;
    r9 = 0x0u;
    r4 = r9;
    _cfg_wr32((sp + 0x24u), r0);
    _cfg_wr32((sp + 0x28u), r0);
    r0 = 0x5u;
    r11 = r9;
    _cfg_wr32((sp + 0x2cu), r0);
L_003ca584:;
    r0 = _cfg_rd32(r6);
    r1 = (r4) + ((r4 << 4u));
    r1 = (r1) + ((r4 << 6u));
    r0 = (r0) + (0x1fc0u);
    r0 = _cfg_rd32(r0);
    r5 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003ca6ac; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_003ca6ac; }
    r2 = _cfg_rd16s((r5 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003ca6ac; }
    r0 = (r5) + (0x100u);
    r3 = _cfg_rd32((sp + 0x24u));
    r12 = _cfg_rd16s((r0 + 0xb6u));
    r1 = 0x51eb851fu;
    r3 = (r12) * (r3);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r3))); r12 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r12 = _cfg_asr32(r3, 5u);
    r7 = _cfg_sub_f(r12, _cfg_asr32(r3, 31u), N, Z, C, V);
    r3 = _cfg_rd16s((r0 + 0xbau));
    r12 = _cfg_rd32((sp + 0x28u));
    if (Z) { r7 = (~(0x0u)); }
    r3 = (r3) * (r12);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r3))); r3 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r3 = _cfg_asr32(r1, 5u);
    r8 = _cfg_sub_f(r3, _cfg_asr32(r1, 31u), N, Z, C, V);
    if (Z) { r8 = (~(0x0u)); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003ca610; }
    r1 = _cfg_rd16((r0 + 0xc6u));
    _cfg_logic_f((r1) & (0x8u), N, Z);
    if (!Z) { r7 = 0x1u; }
L_003ca610:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003ca624; }
    r0 = _cfg_rd16((r0 + 0xc6u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (!Z) { r8 = 0x1u; }
L_003ca624:;
    r3 = 0x9u;
    r1 = (sp) + (0x8u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = 0x5u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r10 = (r9) + ((r9 << 2u));
    r1 = _cfg_rd32((sp + 0x38u));
    r3 = r2;
    r0 = r10;
    r0 = __h18_call_00282a90(r0, r1, r2, r3);
    r2 = 0x9u;
    r1 = (sp) + (0x1cu);
    r0 = 0x1u;
    _cfg_wr32((sp + 0x18u), r2);
    _cfg_wr32((sp + 0x14u), r10);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = (sp) + (0x8u);
    r3 = (~(0x0u));
    _cfg_wr32((sp + 0x10u), r10);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r11);
    }
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd16s((r5 + 0x8u));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r2 = (r1) + ((r1 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = (r2) + ((r1 << 6u));
    r2 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = _cfg_rd32((sp + 0x38u));
    r0 = __h18_call_0027e1a0(r0, r1, r2, r3);
    r9 = (r9) + (0x1u);
L_003ca6ac:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003ca584; }
    r2 = 0x0u;
    r1 = _cfg_rd32((sp + 0x38u));
    r3 = 0x1eu;
    r0 = r2;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_00229bd0(r0, r1, r2, r3);
    sp = (sp) + (0x3cu);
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
    return r0;
}
// DECOMP_FUNC(0x003d2058, 788)
extern "C" u32 __h18_lift_003d2058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003d2058");
extern "C" u32 __h18_lift_003d2058(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r5 = r0;
    r8 = 0x0u;
    r0 = r8;
    r1 = _cfg_rd32((r1 + 0x5a4u));
    r7 = (~(0x0u));
L_003d2074:;
    r2 = (r4) + (r0);
    r2 = _cfg_rd8((r2 + 0xbdu));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_003d208c; }
    r7 = r0;
    goto L_003d2098;
L_003d208c:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003d2074; }
L_003d2098:;
    r1 = 0x6du;
    r0 = (r4) + (0x38u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    r10 = 0x100016cu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r11 = 0x1u;
    r9 = 0x50u;
    r6 = (r4) + (0x38u);
    if (!Z) { goto L_003d20ec; }
    r0 = 0xcu;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003d20ec; }
    r0 = __h18_call_0029b0e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_003d21f0; }
L_003d20ec:;
    r0 = 0x3u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003d2114; }
    r0 = 0xcu;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d211c; }
L_003d2114:;
    r0 = r10;
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
L_003d211c:;
    r2 = _cfg_rd32(r5);
    r1 = 0x1u;
    r0 = r1;
    r2 = (r2) + (0x1c00u);
    r2 = (r2) + (0x298u);
    r2 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r2 + 0x50u));
    r3 = (r3) & ~(0x8u);
    _cfg_wr32((r2 + 0x50u), r3);
L_003d2140:;
    r12 = _cfg_rd32(r5);
    r3 = (r1) + ((r1 << 2u));
    r2 = (r1) + (0x1u);
    r12 = (r12) + (0x1c00u);
    r12 = (r12) + (0x298u);
    r3 = (r3) + ((r1 << 6u));
    r12 = _cfg_rd32(r12);
    r1 = (r2) + ((r2 << 2u));
    r3 = (r9) + ((r3 << 2u));
    r10 = (r1) + ((r2 << 6u));
    r1 = (r2) + (0x1u);
    r2 = _cfg_rd32((r12 + r3));
    r10 = (r9) + ((r10 << 2u));
    r0 = (r0) + (0x2u);
    r2 = (r2) & ~(0x8u);
    _cfg_wr32((r12 + r3), r2);
    r2 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    r2 = (r2) + (0x1c00u);
    r2 = (r2) + (0x298u);
    r2 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r2 + r10));
    r3 = (r3) & ~(0x8u);
    _cfg_wr32((r2 + r10), r3);
    if (N != V) { goto L_003d2140; }
    r0 = (r7) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N == V) { goto L_003d21cc; }
L_003d21b0:;
    r1 = (r4) + (r0);
    r1 = _cfg_rd8((r1 + 0xbdu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003d2300; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003d21b0; }
L_003d21cc:;
    r0 = 0x0u;
L_003d21d0:;
    r1 = (r4) + (r0);
    r1 = _cfg_rd8((r1 + 0xbdu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003d233c; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003d21d0; }
    goto L_003d2360;
L_003d21f0:;
    r0 = 0x4u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003d222c; }
    r0 = 0xdu;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003d222c; }
    r0 = __h18_call_0029b0e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x5a4u)); }
    if (N == V) { _cfg_wr8((r0 + r6), r11); }
    if (N == V) { goto L_003d2360; }
L_003d222c:;
    r0 = 0x4u;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003d2254; }
    r0 = 0xdu;
    r0 = __h18_call_002b902c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003d225c; }
L_003d2254:;
    r0 = r10;
    r0 = __h18_call_002b91c4(r0, r1, r2, r3);
L_003d225c:;
    r2 = _cfg_rd32(r5);
    r1 = 0x1u;
    r0 = r1;
    r2 = (r2) + (0x1c00u);
    r2 = (r2) + (0x298u);
    r2 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r2 + 0x50u));
    r3 = (r3) & ~(0x8u);
    _cfg_wr32((r2 + 0x50u), r3);
L_003d2280:;
    r3 = _cfg_rd32(r5);
    r12 = (r1) + ((r1 << 2u));
    r2 = (r1) + (0x1u);
    r3 = (r3) + (0x1c00u);
    r3 = (r3) + (0x298u);
    r12 = (r12) + ((r1 << 6u));
    r3 = _cfg_rd32(r3);
    r1 = (r2) + ((r2 << 2u));
    r12 = (r9) + ((r12 << 2u));
    r10 = (r1) + ((r2 << 6u));
    r1 = (r2) + (0x1u);
    r2 = _cfg_rd32((r3 + r12));
    r10 = (r9) + ((r10 << 2u));
    r0 = (r0) + (0x2u);
    r2 = (r2) & ~(0x8u);
    _cfg_wr32((r3 + r12), r2);
    r2 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    r2 = (r2) + (0x1c00u);
    r2 = (r2) + (0x298u);
    r2 = _cfg_rd32(r2);
    r3 = _cfg_rd32((r2 + r10));
    r3 = (r3) & ~(0x8u);
    _cfg_wr32((r2 + r10), r3);
    if (N != V) { goto L_003d2280; }
    r0 = (r7) - (0x1u);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003d2328; }
L_003d22f0:;
    r1 = (r4) + (r0);
    r1 = _cfg_rd8((r1 + 0xbdu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d231c; }
L_003d2300:;
    r0 = (r0) + (r4);
    r8 = 0x1u;
    r1 = _cfg_rd8((r0 + 0xbdu));
    _cfg_wr8((r1 + r6), r11);
    r0 = _cfg_rd8((r0 + 0xbdu));
    _cfg_wr32((r4 + 0x5a4u), r0);
    goto L_003d2360;
L_003d231c:;
    r0 = (r0) - (0x1u);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003d22f0; }
L_003d2328:;
    r0 = 0x6cu;
L_003d232c:;
    r1 = (r4) + (r0);
    r1 = _cfg_rd8((r1 + 0xbdu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d2354; }
L_003d233c:;
    r0 = (r0) + (r4);
    r1 = _cfg_rd8((r0 + 0xbdu));
    _cfg_wr8((r1 + r6), r11);
    r0 = _cfg_rd8((r0 + 0xbdu));
    _cfg_wr32((r4 + 0x5a4u), r0);
    goto L_003d2360;
L_003d2354:;
    r0 = (r0) - (0x1u);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003d232c; }
L_003d2360:;
    r0 = r8;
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
// DECOMP_FUNC(0x003dd208, 368)
extern "C" u32 __h18_lift_003dd208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003dd208");
extern "C" u32 __h18_lift_003dd208(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = (r0) + (0x3000u);
    r4 = r0;
    r0 = _cfg_rd32((r5 + 0x4cu));
    sp = (sp) - (0x10u);
    r0 = __h18_call_0034cb7c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dd334; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x48u));
    r1 = _cfg_rd16s((r1 + 0x62u));
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x0u;
    r1 = _cfg_rd32((r1 + 0xd8u));
    r8 = r0;
L_003dd248:;
    r3 = (r0) + ((r0 << 1u));
    r2 = (r4) + ((r3 << 4u));
    r2 = (r2) + (0x1000u);
    r3 = _cfg_rd32((r2 + 0x398u));
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (!Z) { goto L_003dd274; }
    r1 = (r0) + ((r0 << 1u));
    r0 = (r4) + ((r1 << 4u));
    r6 = (r0) + (0x1000u);
    r6 = (r6) + (0x398u);
    goto L_003dd290;
L_003dd274:;
    r2 = _cfg_rd32((r2 + 0x3c8u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_003dd33c; }
    r1 = (r0) + ((r0 << 1u));
    r0 = (r4) + ((r1 << 4u));
    r6 = (r0) + (0x1000u);
    r6 = (r6) + (0x3c8u);
L_003dd290:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r7 = r0;
    if (Z) { goto L_003dd2e8; }
    r0 = _cfg_rd32((r5 + 0x48u));
    r1 = (r6) + (0x8u);
    s[0] = _cfg_rd32((r0 + 0x40u));
    r0 = _cfg_rd32((r5 + 0x4cu));
    r0 = __h18_call_0034d67c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x48u));
    r0 = _cfg_rd32((r5 + 0x4cu));
    r1 = (r1) + (0xcu);
    r0 = __h18_call_0034c9f4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4cu));
    /* nop/hint */
    r0 = __h18_call_0034d750(r0, r1, r2, r3);
    r3 = 0x0u;
    r1 = _cfg_rd32((r5 + 0x48u));
    r2 = r3;
    r0 = r7;
    r0 = __h18_call_002406ac(r0, r1, r2, r3);
L_003dd2e8:;
    r0 = _cfg_rd32((r5 + 0x4cu));
    r0 = __h18_call_0034cb1c(r0, r1, r2, r3);
    r0 = 0x8u;
    _cfg_wr8((r5 + 0x40u), r0);
    r0 = r4;
    r0 = __h18_call_00227154(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x54u));
    r3 = 0x0u;
    r0 = _cfg_rd16s((r0 + 0x4u));
    _cfg_wr32(sp, r8);
    _cfg_wr32((sp + 0x4u), r8);
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V); }
    _cfg_wr32((sp + 0x8u), r8);
    if (Z) { goto L_003dd358; }
    r1 = 0x0u;
    r2 = 0x1000108u;
    r0 = r1;
    r0 = __h18_call_00250800(r0, r1, r2, r3);
L_003dd334:;
    sp = (sp) + (0x10u);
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
L_003dd33c:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (N != V) { goto L_003dd248; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003dd2e8;
L_003dd358:;
    r1 = 0x0u;
    r2 = 0x1000106u;
    r0 = r1;
    r0 = __h18_call_00250800(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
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
// DECOMP_FUNC(0x003e0eac, 104)
extern "C" u32 __h18_lift_003e0eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003e0eac");
extern "C" u32 __h18_lift_003e0eac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r0);
    r0 = 0x7cfc8400u;
    r3 = 0x395fu;
    r0 = _cfg_add_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (r3) + (C ? 1u : 0u);
    r2 = 0x5265c00u;
    r3 = 0x0u;
    r0 = __h18_call_002b5b44(r0, r1, r2, r3);
    r0 = 0x4a90be59u;
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r0)) * static_cast<s64>(static_cast<s32>(r2))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = 0x2aaaaaabu;
    r2 = _cfg_asr32(r0, 20u);
    r0 = (r2) - (_cfg_asr32(r0, 31u));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r1, 2u);
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    r1 = (r1) - ((r1 << 2u));
    r0 = (r0) + ((r1 << 3u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e0f14, 108)
extern "C" u32 ui_func_003e0f14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x7cfc8400u;
    r3 = 0x395fu;
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    r1 = (r2) + (r3) + (C ? 1u : 0u);
    r2 = 0x5265c00u;
    r3 = 0x0u;
    r0 = script_vm_func_002b5b44(r0, r1, r2, r3);
    r0 = 0x45e7b273u;
    r3 = 0x88888889u;
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r0)) * static_cast<s64>(static_cast<s32>(r2))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r2 = 0x0u;
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 14u)) >= 32u ? 31u : (_cfg_asr32(r0, 14u)));
    r0 = (r1) - (_cfg_asr32(r0, 31u));
    r1 = r0;
    { u64 _p = ((static_cast<u64>(r1) << 32) | static_cast<u64>(r2)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r3)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r2, (_cfg_asr32(r1, 5u)) >= 32u ? 31u : (_cfg_asr32(r1, 5u)));
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    r1 = (r1) - ((r1 << 4u));
    r0 = (r0) + ((r1 << 2u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e0f80, 108)
extern "C" u32 ui_func_003e0f80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x7cfc8400u;
    r3 = 0x395fu;
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    r1 = (r2) + (r3) + (C ? 1u : 0u);
    r2 = 0x5265c00u;
    r3 = 0x0u;
    r0 = script_vm_func_002b5b44(r0, r1, r2, r3);
    r0 = 0x10624dd3u;
    r3 = 0x88888889u;
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r0)) * static_cast<s64>(static_cast<s32>(r2))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r2 = 0x0u;
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 6u)) >= 32u ? 31u : (_cfg_asr32(r0, 6u)));
    r0 = (r1) - (_cfg_asr32(r0, 31u));
    r1 = r0;
    { u64 _p = ((static_cast<u64>(r1) << 32) | static_cast<u64>(r2)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r3)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r2, (_cfg_asr32(r1, 5u)) >= 32u ? 31u : (_cfg_asr32(r1, 5u)));
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    r1 = (r1) - ((r1 << 4u));
    r0 = (r0) + ((r1 << 2u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e1170, 12)
extern "C" u32 func_003e1170(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e7f0u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e2490, 260)
extern "C" u32 __h18_lift_003e2490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e2490");
extern "C" u32 __h18_lift_003e2490(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = (r1) + (r2);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0xcu), r1);
    r6 = 0x0u;
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr8((sp + 0x14u), r6);
    r0 = _cfg_rd32((r4 + 0x294u));
    r1 = 0x10244u;
    r2 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32(sp, r2); }
    _cfg_wr32((sp + 0x4u), r1);
    r0 = (sp) + (0x8u);
    r2 = 0x8u;
    r1 = sp;
    if (Z || (N != V)) { _cfg_wr32(sp, r6); }
    r0 = __h18_call_00226138(r0, r1, r2, r3);
    r0 = 0xf02d5u;
    r5 = (sp) + (0x8u);
    r2 = 0x8u;
    _cfg_wr32((sp + 0x1cu), r0);
    r1 = (sp) + (0x18u);
    r0 = r5;
    _cfg_wr32((sp + 0x18u), r6);
    r0 = __h18_call_00226138(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x290u));
    r2 = 0x2d6u;
    r3 = (r4) + (0x90u);
    _cfg_wr32(sp, r0);
    r0 = r4;
    r1 = r5;
    r0 = __h18_call_0022602c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x294u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32((sp + 0x20u), r6); }
    if (Z || (N != V)) { goto L_003e2560; }
    r0 = 0xf02a5u;
    r2 = 0x8u;
    r1 = (sp) + (0x20u);
    _cfg_wr32((sp + 0x24u), r0);
    r0 = r5;
    r0 = __h18_call_00226138(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x290u));
    r2 = 0x2a6u;
    r3 = (r4) + (0x90u);
    _cfg_wr32(sp, r0);
    r0 = r4;
    r1 = r5;
    r0 = __h18_call_0022602c(r0, r1, r2, r3);
L_003e2560:;
    r1 = (sp) + (0x8u);
    r0 = r4;
    r0 = __h18_call_003e2aa4(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_rd32((sp + 0x8u));
    sp = (sp) + (0x28u);
    r0 = (r0) - (r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e2aa4, 252)
extern "C" u32 func_003e2aa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[276];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 276));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0x2cu);
    r7 = 0x0u;
    _cfg_wr32((sp + 0x8u), r7);
    _cfg_wr32((sp + 0xcu), r7);
    r5 = _cfg_rd32((r0 + 0x8cu));
    r4 = r0;
    r0 = 0xf02cbu;
    r6 = r1;
    (void)_cfg_sub_f(r5, 0x200u, N, Z, C, V);
    _cfg_wr32((sp + 0xcu), r0);
    if (C && !Z) { r5 = 0x200u; }
    r2 = 0x8u;
    r1 = (sp) + (0x8u);
    r0 = r6;
    r0 = ui_func_00226138(r0, r1, r2, r3);
    _cfg_wr32(sp, r5);
    r3 = _cfg_rd32((r4 + 0x88u));
    r2 = 0x2ccu;
    r1 = r6;
    r0 = r4;
    r0 = ui_func_0022602c(r0, r1, r2, r3);
    r5 = 0x4145f0u;
    r2 = 0x8u;
    r1 = (sp) + (0x10u);
    r0 = _cfg_rd32(r5);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = 0xf02bfu;
    _cfg_wr32((sp + 0x14u), r0);
    r0 = r6;
    r0 = ui_func_00226138(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x294u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32((sp + 0x18u), r7); }
    if (Z || (N != V)) { goto L_003e2b84; }
    r0 = 0xf029bu;
    r2 = 0x8u;
    r1 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = r6;
    r0 = ui_func_00226138(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8cu));
    r2 = 0x29cu;
    r1 = r6;
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd32((r4 + 0x88u));
    r0 = r4;
    r0 = ui_func_0022602c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r2 = 0x8u;
    r1 = (sp) + (0x20u);
    _cfg_wr32((sp + 0x20u), r0);
    r0 = 0xf028fu;
    _cfg_wr32((sp + 0x24u), r0);
    r0 = r6;
    r0 = ui_func_00226138(r0, r1, r2, r3);
L_003e2b84:;
    sp = (sp) + (0x2cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e2e40, 172)
extern "C" u32 __h18_lift_003e2e40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e2e40");
extern "C" u32 __h18_lift_003e2e40(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    r6 = r0;
    r0 = _cfg_rd32((sp + 0x28u));
    r5 = r1;
    r4 = _cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = (r0) + (r3);
    r1 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0x10244u;
    _cfg_wr32(sp, r3);
    if (N != V) { _cfg_wr32((sp + 0x10u), r1); }
    r2 = 0x1u;
    _cfg_wr32((sp + 0x4u), r3);
    r3 = sp;
    _cfg_wr8((sp + 0xcu), r1);
    if (N == V) { _cfg_wr32((sp + 0x10u), r2); }
    _cfg_wr32((sp + 0x14u), r0);
    r2 = 0x8u;
    r1 = (sp) + (0x10u);
    r0 = r3;
    r0 = __h18_call_00226138(r0, r1, r2, r3);
    r2 = r5;
    r1 = sp;
    r0 = r6;
    r0 = __h18_call_003e2ba0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003e2ec0; }
    r2 = r4;
    r1 = sp;
    r0 = r6;
    r0 = __h18_call_003e2ba0(r0, r1, r2, r3);
L_003e2ec0:;
    r3 = r4;
    r2 = r5;
    r1 = sp;
    r0 = r6;
    r0 = __h18_call_003e2688(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    sp = (sp) + (0x18u);
    r0 = (r0) - (r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e2fe4, 12)
extern "C" u32 func_003e2fe4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x473468u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e2ff0, 12)
extern "C" u32 func_003e2ff0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x44e808u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e36c0, 648)
extern "C" u32 engine_func_003e36c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[292];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 292));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r6 = 0x0u;
    sp = (sp) - (0x44u);
    r5 = r6;
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = (r0) - (0x8100u);
    r0 = _cfg_sub_f(r0, 0xa5u, N, Z, C, V);
    if (Z) { goto L_003e36fc; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r6 = 0x2u; }
    if (Z) { goto L_003e36fc; }
    r0 = (r0) - (0x700u);
    r0 = _cfg_sub_f(r0, 0x4bu, N, Z, C, V);
    if (Z) { r6 = 0x3u; }
L_003e36fc:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = 0x8057u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r1 = (r0) - (r1);
    if (Z) { r5 = 0x20000u; }
    if (Z) { goto L_003e3750; }
    if (N == V) { goto L_003e3734; }
    r0 = (r0) - (0x6000u);
    r0 = _cfg_sub_f(r0, 0x50u, N, Z, C, V);
    if (Z) { goto L_003e374c; }
    r0 = (r0) - (0x2000u);
    r0 = _cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { r5 = 0x40000u; }
    goto L_003e3750;
L_003e3734:;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_003e374c; }
    r0 = (r1) - (0xd00u);
    r0 = _cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { r5 = 0x30000u; }
    goto L_003e3750;
L_003e374c:;
    r5 = 0x2u;
L_003e3750:;
    r1 = 0xf0111u;
    r3 = _cfg_rd32((r4 + 0x18u));
    r0 = 0x40b71cu;
    r7 = 0xfffff000u;
    r8 = 0x4652a0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r2 = (r1) - (0x1u);
    r9 = (r1) | (_cfg_asr32(r1, 17u));
    r10 = (r1) - (0xa3u);
    r11 = (r1) + (0xau);
    if (Z) { goto L_003e3860; }
    r3 = (r0) + (0x48u);
    s[0] = _cfg_rd32((r0 + 0x38u));
    s[1] = _cfg_rd32((r0 + 0x40u));
    r0 = (r0) + (0x58u);
    { u32 _b = r3;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    s[4] = _cfg_rd32(_b + 8u);
    s[5] = _cfg_rd32(_b + 12u);
    }
    r3 = (sp) + (0x10u);
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x8u), s[1]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
    r3 = (sp) + (0x20u);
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
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0xcu), r2);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e37c8; }
    r0 = engine_func_002bc300(r0, r1, r2, r3);
    r0 = (((r0 >> 3u)) >= 32u ? 0u : ((r0) >> (((r0 >> 3u)) & 31u)));
L_003e37c8:;
    _cfg_wr32((sp + 0x10u), r0);
    r0 = 0x802f011cu;
    _cfg_wr32((sp + 0x14u), r0);
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e37e8; }
    r0 = engine_func_002bc300(r0, r1, r2, r3);
    r0 = (((r0 >> 3u)) >= 32u ? 0u : ((r0) >> (((r0 >> 3u)) & 31u)));
L_003e37e8:;
    _cfg_wr32((sp + 0x18u), r0);
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r7) + ((r1 << 12u));
    r1 = (r1) | (0x1000000u);
    r0 = (r0) | (r1);
    _cfg_wr32((sp + 0x1cu), r0);
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((sp + 0x24u), r10);
    _cfg_wr32((sp + 0x28u), r6);
    r1 = (r7) + ((r1 << 12u));
    r1 = (r1) | (0x1000000u);
    r0 = (r0) | (r1);
    _cfg_wr32((sp + 0x20u), r0);
    r0 = 0xf0116u;
    r1 = (sp) + (0x2cu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = sp;
    _cfg_wr32((sp + 0x34u), r9);
    r0 = _cfg_rd8((r4 + 0x1cu));
    _cfg_wr32((sp + 0x3cu), r11);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    _cfg_wr32((sp + 0x38u), r0);
    r0 = _cfg_rd32(r8);
    r0 = func_002a263c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003e3918;
L_003e3860:;
    r3 = (r0) + (0x18u);
    s[0] = _cfg_rd32(r0);
    s[1] = _cfg_rd32((r0 + 0x8u));
    r0 = (r0) + (0x20u);
    { u32 _b = r3;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    r3 = (sp) + (0x18u);
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x8u), s[1]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    r3 = (sp) + (0x20u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = (sp) + (0xcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    }
    _cfg_wr32((sp + 0x4u), r1);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32((sp + 0x14u), r9);
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e38b4; }
    r0 = engine_func_002bc300(r0, r1, r2, r3);
    r0 = (((r0 >> 3u)) >= 32u ? 0u : ((r0) >> (((r0 >> 3u)) & 31u)));
L_003e38b4:;
    _cfg_wr32((sp + 0x18u), r0);
    r0 = 0xf011du;
    _cfg_wr32((sp + 0x1cu), r0);
    { u32 _a = (r4 + 0x4u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r7) + ((r0 << 12u));
    r0 = (r0) | (0x1000000u);
    r0 = (r0) | (r1);
    _cfg_wr32((sp + 0x20u), r0);
    r0 = 0xf011eu;
    _cfg_wr32((sp + 0x24u), r0);
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((sp + 0x2cu), r10);
    r1 = (r7) + ((r1 << 12u));
    r1 = (r1) | (0x1000000u);
    r0 = (r0) | (r1);
    _cfg_wr32((sp + 0x28u), r0);
    r0 = _cfg_rd8((r4 + 0x1cu));
    _cfg_wr32((sp + 0x34u), r11);
    r1 = sp;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    _cfg_wr32((sp + 0x30u), r0);
    r0 = _cfg_rd32(r8);
    r0 = func_002a260c(r0, r1, r2, r3);
L_003e3918:;
    _cfg_wr32(r8, r0);
    sp = (sp) + (0x44u);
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
    return r0;
}
// DECOMP_FUNC(0x003e3950, 12)
extern "C" u32 func_003e3950(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x472210u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e3964, 408)
extern "C" u32 __h18_lift_003e3964(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_003e3964");
extern "C" u32 __h18_lift_003e3964(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x40u);
    r8 = r1;
    r0 = _cfg_rd32((r3 + 0x3cu));
    r5 = _cfg_rd32((sp + 0x58u));
    r7 = r2;
    _cfg_logic_f((r0) & (0x60u), N, Z);
    r4 = r3;
    if (Z) { goto L_003e3998; }
    r1 = r5;
    r0 = r8;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    goto L_003e3a94;
L_003e3998:;
    r1 = _cfg_rd32((r5 + 0x3cu));
    s[2] = _cfg_rd32((r3 + 0xcu));
    s[0] = _cfg_rd32((r3 + 0x1cu));
    s[1] = _cfg_rd32((r3 + 0x2cu));
    _cfg_wr32((sp + 0x30u), s[2]);
    r12 = (sp) + (0x34u);
    r0 = 0x200u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = r3;
    r3 = _cfg_rd32((r3 + 0x3cu));
    if (!Z) { r0 = 0x0u; }
    if (Z) { r0 = 0x1u; }
    r2 = 0x80u;
    r2 = (r2) & ~(r3); _cfg_logic_f(r2, N, Z);
    r6 = (r5) + (0x30u);
    if (Z) { goto L_003e3a00; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e3a4c; }
    r2 = r4;
    r1 = r5;
    r0 = r8;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003e3a94;
L_003e3a00:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e3a24; }
L_003e3a08:;
    r2 = (sp) + (0x30u);
    r1 = r5;
    r0 = r8;
    r0 = __h18_call_0023d39c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003e3a94;
L_003e3a24:;
    s[3] = _cfg_rd32(r6);
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x30u), s[2]);
    s[2] = _cfg_rd32((r6 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x34u), s[0]);
    s[0] = _cfg_rd32((r6 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x38u), s[0]);
    goto L_003e3a08;
L_003e3a4c:;
    r0 = sp;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    s[1] = _cfg_rd32(r6);
    s[0] = _cfg_rd32((sp + 0xcu));
    r2 = sp;
    r1 = r5;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = r8;
    _cfg_wr32((sp + 0xcu), s[0]);
    s[1] = _cfg_rd32((r6 + 0x4u));
    s[0] = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x1cu), s[0]);
    s[1] = _cfg_rd32((r6 + 0x8u));
    s[0] = _cfg_rd32((sp + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x2cu), s[0]);
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
L_003e3a94:;
    r1 = _cfg_rd32((r5 + 0x3cu));
    r0 = 0x200u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e3adc; }
    s[0] = _cfg_rd32((r5 + 0x30u));
    s[1] = _cfg_rd32((r4 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32(r7, s[0]);
    s[0] = _cfg_rd32((r5 + 0x34u));
    s[1] = _cfg_rd32((r4 + 0x34u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r7 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x38u));
    s[1] = _cfg_rd32((r4 + 0x38u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r7 + 0x8u), s[0]);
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
L_003e3adc:;
    r0 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32(r7, r0);
    r0 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32((r7 + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x38u));
    _cfg_wr32((r7 + 0x8u), r0);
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
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}
// DECOMP_FUNC(0x003e3afc, 892)
extern "C" u32 __h18_lift_003e3afc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_003e3afc");
extern "C" u32 __h18_lift_003e3afc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x10u);
    r5 = r3;
    r0 = _cfg_rd32((sp + 0x2cu));
    r7 = r2;
    r6 = _cfg_rd32((sp + 0x28u));
    r12 = _cfg_rd32((r5 + 0x3cu));
    r2 = _cfg_rd32((r0 + 0x3cu));
    r4 = r1;
    r3 = 0x200u;
    _cfg_logic_f((r12) & (0x60u), N, Z);
    r1 = r6;
    r2 = (r3) & ~(r2);
    if (Z) { goto L_003e3be8; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e3d1c; }
    s[0] = _cfg_rd32(r1);
    s[1] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32(r4, s[0]);
    s[0] = _cfg_rd32((r1 + 0x10u));
    s[1] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x10u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x20u));
    s[1] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x20u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((r0 + 0x34u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x14u));
    s[1] = _cfg_rd32((r0 + 0x34u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x14u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x24u));
    s[1] = _cfg_rd32((r0 + 0x34u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x24u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_rd32((r0 + 0x38u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x8u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x18u));
    s[1] = _cfg_rd32((r0 + 0x38u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[1] = _cfg_rd32((r0 + 0x38u));
    s[0] = _cfg_rd32((r1 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x28u), s[0]);
    r0 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd32((r1 + 0x1cu));
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = _cfg_rd32((r1 + 0x2cu));
    _cfg_wr32((r4 + 0x2cu), r0);
    goto L_003e3cd4;
L_003e3be8:;
    r3 = 0x80u;
    r3 = (r3) & ~(r12); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_003e3d30; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e3e20; }
    r2 = _cfg_rd32((r5 + 0xcu));
    r3 = _cfg_rd32((r5 + 0x1cu));
    r12 = _cfg_rd32((r5 + 0x2cu));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = sp;
    s[0] = _cfg_rd32(r1);
    s[1] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32(r4, s[0]);
    s[0] = _cfg_rd32((r1 + 0x10u));
    s[1] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x10u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x20u));
    s[1] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x20u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((r0 + 0x34u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x14u));
    s[1] = _cfg_rd32((r0 + 0x34u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x14u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x24u));
    s[1] = _cfg_rd32((r0 + 0x34u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x24u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_rd32((r0 + 0x38u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x8u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x18u));
    s[1] = _cfg_rd32((r0 + 0x38u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[1] = _cfg_rd32((r0 + 0x38u));
    s[0] = _cfg_rd32((r1 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x28u), s[0]);
    r0 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd32((r1 + 0x1cu));
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = _cfg_rd32((r1 + 0x2cu));
    r1 = r4;
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = r1;
    r0 = __h18_call_0023d39c(r0, r1, r2, r3);
    r2 = r5;
    r0 = r4;
    r1 = r4;
    r0 = __h18_call_0022651c(r0, r1, r2, r3);
L_003e3cd4:;
    r1 = _cfg_rd32((r6 + 0x3cu));
    r0 = 0x200u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e3e58; }
    s[0] = _cfg_rd32((r6 + 0x30u));
    s[1] = _cfg_rd32((r5 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32(r7, s[0]);
    s[0] = _cfg_rd32((r6 + 0x34u));
    s[1] = _cfg_rd32((r5 + 0x34u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r7 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r6 + 0x38u));
    s[1] = _cfg_rd32((r5 + 0x38u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r7 + 0x8u), s[0]);
    sp = (sp) + (0x10u);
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
L_003e3d1c:;
    r0 = r4;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003e3cd4;
L_003e3d30:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e3e04; }
    r2 = _cfg_rd32((r5 + 0xcu));
    r3 = _cfg_rd32((r5 + 0x1cu));
    r12 = _cfg_rd32((r5 + 0x2cu));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = sp;
    s[0] = _cfg_rd32(r1);
    s[1] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32(r4, s[0]);
    s[0] = _cfg_rd32((r1 + 0x10u));
    s[1] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x10u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x20u));
    s[1] = _cfg_rd32((r0 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x20u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((r0 + 0x34u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x14u));
    s[1] = _cfg_rd32((r0 + 0x34u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x14u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x24u));
    s[1] = _cfg_rd32((r0 + 0x34u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x24u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_rd32((r0 + 0x38u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x8u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x18u));
    s[1] = _cfg_rd32((r0 + 0x38u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[1] = _cfg_rd32((r0 + 0x38u));
    s[0] = _cfg_rd32((r1 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x28u), s[0]);
    r0 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd32((r1 + 0x1cu));
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = _cfg_rd32((r1 + 0x2cu));
    r1 = r4;
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = r1;
L_003e3dfc:;
    r0 = __h18_call_0023d39c(r0, r1, r2, r3);
    goto L_003e3cd4;
L_003e3e04:;
    r0 = _cfg_rd32((r5 + 0xcu));
    r2 = _cfg_rd32((r5 + 0x1cu));
    r3 = _cfg_rd32((r5 + 0x2cu));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = sp;
    r0 = r4;
    goto L_003e3dfc;
L_003e3e20:;
    r0 = _cfg_rd32((r5 + 0xcu));
    r2 = _cfg_rd32((r5 + 0x1cu));
    r3 = _cfg_rd32((r5 + 0x2cu));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = sp;
    r0 = r4;
    r0 = __h18_call_0023d39c(r0, r1, r2, r3);
    r2 = r5;
    r0 = r4;
    r1 = r4;
    r0 = __h18_call_0022651c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003e3cd4;
L_003e3e58:;
    r0 = _cfg_rd32((r5 + 0x30u));
    _cfg_wr32(r7, r0);
    r0 = _cfg_rd32((r5 + 0x34u));
    _cfg_wr32((r7 + 0x4u), r0);
    r0 = _cfg_rd32((r5 + 0x38u));
    _cfg_wr32((r7 + 0x8u), r0);
    sp = (sp) + (0x10u);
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
// DECOMP_FUNC(0x003e3e78, 760)
extern "C" u32 __h18_lift_003e3e78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_003e3e78");
extern "C" u32 __h18_lift_003e3e78(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x38u);
    r4 = r1;
    { u32 _a = (sp + 0x50u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_rd32((r3 + 0x3cu));
    r8 = r2;
    r5 = r3;
    _cfg_logic_f((r0) & (0x60u), N, Z);
    r1 = r6;
    if (Z) { goto L_003e3eac; }
    r0 = r4;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    goto L_003e3fd8;
L_003e3eac:;
    r0 = _cfg_rd32((r5 + 0xcu));
    r2 = _cfg_rd32((r5 + 0x1cu));
    r3 = _cfg_rd32((r5 + 0x2cu));
    r12 = (sp) + (0x28u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = 0x80u;
    r2 = _cfg_rd32((r5 + 0x3cu));
    r0 = (r0) & ~(r2); _cfg_logic_f(r0, N, Z);
    r2 = _cfg_rd32((r7 + 0x3cu));
    r0 = 0x200u;
    r0 = (r0) & ~(r2);
    if (Z) { goto L_003e4020; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e4128; }
    r0 = r4;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = (sp) + (0x4u);
    r1 = r4;
    r0 = __h18_call_002a89cc(r0, r1, r2, r3);
    r7 = (r7) + (0x30u);
    s[1] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_rd32(r7);
    r2 = (sp) + (0x28u);
    r1 = (sp) + (0x4u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    r0 = r2;
    _cfg_wr32((sp + 0x4u), s[1]);
    s[1] = _cfg_rd32((sp + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x10u), s[0]);
    s[1] = _cfg_rd32(r7);
    s[0] = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x1cu), s[0]);
    s[1] = _cfg_rd32((r7 + 0x4u));
    s[0] = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x8u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x4u));
    s[0] = _cfg_rd32((sp + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x14u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x4u));
    s[0] = _cfg_rd32((sp + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x20u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x8u));
    s[0] = _cfg_rd32((sp + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0xcu), s[0]);
    s[1] = _cfg_rd32((r7 + 0x8u));
    s[0] = _cfg_rd32((sp + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x18u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x8u));
    s[0] = _cfg_rd32((sp + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x24u), s[0]);
    r0 = __h18_call_002a8a58(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_rd32((sp + 0x28u));
    r2 = r5;
    r0 = r4;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r1 = r4;
    _cfg_wr32((r4 + 0xcu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[1] = _cfg_rd32((sp + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[1] = _cfg_rd32((sp + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x2cu), s[0]);
    r0 = __h18_call_0022651c(r0, r1, r2, r3);
L_003e3fd8:;
    r1 = _cfg_rd32((r6 + 0x3cu));
    r0 = 0x200u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e4150; }
    s[0] = _cfg_rd32((r6 + 0x30u));
    s[1] = _cfg_rd32((r5 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32(r8, s[0]);
    s[0] = _cfg_rd32((r6 + 0x34u));
    s[1] = _cfg_rd32((r5 + 0x34u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r6 + 0x38u));
    s[1] = _cfg_rd32((r5 + 0x38u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x8u), s[0]);
    sp = (sp) + (0x38u);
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
L_003e4020:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e4110; }
    r0 = r4;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r0 = (sp) + (0x4u);
    r1 = r4;
    r0 = __h18_call_002a89cc(r0, r1, r2, r3);
    r7 = (r7) + (0x30u);
    s[1] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_rd32(r7);
    r2 = (sp) + (0x28u);
    r1 = (sp) + (0x4u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    r0 = r2;
    _cfg_wr32((sp + 0x4u), s[1]);
    s[1] = _cfg_rd32((sp + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x10u), s[0]);
    s[1] = _cfg_rd32(r7);
    s[0] = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x1cu), s[0]);
    s[1] = _cfg_rd32((r7 + 0x4u));
    s[0] = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x8u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x4u));
    s[0] = _cfg_rd32((sp + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x14u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x4u));
    s[0] = _cfg_rd32((sp + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x20u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x8u));
    s[0] = _cfg_rd32((sp + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0xcu), s[0]);
    s[1] = _cfg_rd32((r7 + 0x8u));
    s[0] = _cfg_rd32((sp + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x18u), s[0]);
    s[1] = _cfg_rd32((r7 + 0x8u));
    s[0] = _cfg_rd32((sp + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x24u), s[0]);
    r0 = __h18_call_002a8a58(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_rd32((sp + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xcu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x1cu));
    s[1] = _cfg_rd32((sp + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[1] = _cfg_rd32((sp + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x2cu), s[0]);
    goto L_003e3fd8;
L_003e4110:;
    r2 = (sp) + (0x28u);
    r0 = r4;
    r0 = __h18_call_0023d39c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003e3fd8;
L_003e4128:;
    r2 = (sp) + (0x28u);
    r0 = r4;
    r0 = __h18_call_0023d39c(r0, r1, r2, r3);
    r2 = r5;
    r0 = r4;
    r1 = r4;
    r0 = __h18_call_0022651c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003e3fd8;
L_003e4150:;
    r0 = _cfg_rd32((r5 + 0x30u));
    _cfg_wr32(r8, r0);
    r0 = _cfg_rd32((r5 + 0x34u));
    _cfg_wr32((r8 + 0x4u), r0);
    r0 = _cfg_rd32((r5 + 0x38u));
    _cfg_wr32((r8 + 0x8u), r0);
    sp = (sp) + (0x38u);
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
// DECOMP_FUNC(0x003e4178, 12)
extern "C" u32 func_003e4178(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x471f00u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003e418c, 140)
extern "C" u32 __h18_lift_003e418c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_003e418c");
extern "C" u32 __h18_lift_003e418c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r2 = 0x1u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r4 = _cfg_rd32((r1 + 0x4u));
    r12 = _cfg_rd32((sp + 0x18u));
    r2 = (r2) & ~(r4); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_003e41c0; }
    r4 = _cfg_rd32((r1 + 0x44u));
    r4 = (r4) | (0x1cu);
    _cfg_wr32((r1 + 0x44u), r4);
    r2 = _cfg_rd32((r1 + 0x4u));
    r2 = (r2) | (0x1u);
    _cfg_wr32((r1 + 0x4u), r2);
L_003e41c0:;
    s[0] = _cfg_rd32(r12);
    r6 = (r0) + (0x8u);
    r4 = (r1) + (0x8u);
    s[16] = s[0];
    r5 = (r3) + (0x8u);
    r2 = r5;
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_003e4450(r0, r1, r2, r3);
    s[0] = s[16];
    r2 = r5;
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_003e42c0(r0, r1, r2, r3);
    s[0] = s[16];
    r2 = r5;
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_00225fa0(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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
