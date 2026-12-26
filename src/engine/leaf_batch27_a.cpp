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
static inline u32 _cfg_ssub8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = (((a >> (i * 8u)) & 0xFFu) - ((b >> (i * 8u)) & 0xFFu)) & 0xFFu;
        r |= (s << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uqsub16(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 2u; ++i) {
        u32 x = (a >> (i * 16u)) & 0xFFFFu;
        u32 y = (b >> (i * 16u)) & 0xFFFFu;
        r |= ((x > y ? (x - y) : 0u) << (i * 16u));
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

extern "C" u32 __h18_call_002b74c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b74c4"); // 0x002b74c4
extern "C" u32 __h18_call_002b7510(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b7510"); // 0x002b7510
extern "C" u32 __h18_call_002b756c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b756c"); // 0x002b756c
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_002c0110(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0110"); // 0x002c0110


extern "C" u32 __h18_call_0012730c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0012730c"); // 0x0012730c
extern "C" u32 __h18_call_00127cd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00127cd8"); // 0x00127cd8
extern "C" u32 __h18_call_0013c104(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013c104"); // 0x0013c104
extern "C" u32 __h18_call_0013d460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013d460"); // 0x0013d460
extern "C" u32 __h18_call_0013d938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013d938"); // 0x0013d938
extern "C" u32 __h18_call_001537c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001537c4"); // 0x001537c4
extern "C" u32 __h18_call_0015c000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015c000"); // 0x0015c000


extern "C" u32 __h18_call_002a7f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a7f04"); // 0x002a7f04
extern "C" u32 __h18_call_002acbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002acbd8"); // 0x002acbd8
extern "C" u32 __h18_call_002b5498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5498"); // 0x002b5498
extern "C" u32 __h18_call_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000"); // 0x002c0000
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4


extern "C" u32 __h18_call_00288990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00288990"); // 0x00288990
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0


extern "C" u32 __h18_call_001539a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001539a4"); // 0x001539a4
extern "C" u32 __h18_call_002861f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Task_func_002861f8"); // 0x002861f8
extern "C" u32 __h18_call_002915e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002915e4"); // 0x002915e4
extern "C" u32 __h18_call_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb648"); // 0x002bb648
extern "C" u32 __h18_call_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb6b8"); // 0x002bb6b8
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30


extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c


extern "C" u32 __h18_call_0011ba54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0011ba54"); // 0x0011ba54
extern "C" u32 __h18_call_0011ba80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0011ba80"); // 0x0011ba80
extern "C" u32 __h18_call_0011bab0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0011bab0"); // 0x0011bab0
extern "C" u32 __h18_call_0011d2dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d2dc"); // 0x0011d2dc
extern "C" u32 __h18_call_0011d2ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d2ec"); // 0x0011d2ec
extern "C" u32 __h18_call_0011d300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d300"); // 0x0011d300
extern "C" u32 __h18_call_0011d30c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d30c"); // 0x0011d30c
extern "C" u32 __h18_call_0011d49c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d49c"); // 0x0011d49c
extern "C" u32 __h18_call_0011d81c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d81c"); // 0x0011d81c
extern "C" u32 __h18_call_001270c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001270c4"); // 0x001270c4
extern "C" u32 __h18_call_00139ae0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00139ae0"); // 0x00139ae0
extern "C" u32 __h18_call_001466bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001466bc"); // 0x001466bc
extern "C" u32 __h18_call_0014dab4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014dab4"); // 0x0014dab4
extern "C" u32 __h18_call_002adb54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002adb54"); // 0x002adb54
extern "C" u32 __h18_call_002adb84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002adb84"); // 0x002adb84
extern "C" u32 __h18_call_002adc74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adc74"); // 0x002adc74
extern "C" u32 __h18_call_002b5d0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5d0c"); // 0x002b5d0c
extern "C" u32 __h18_call_002b5e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5e10"); // 0x002b5e10
extern "C" u32 __h18_call_002bb360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb360"); // 0x002bb360
extern "C" u32 __h18_call_002bb450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb450"); // 0x002bb450
extern "C" u32 __h18_call_002bb480(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb480"); // 0x002bb480
extern "C" u32 __h18_call_002bb608(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb608"); // 0x002bb608
extern "C" u32 __h18_call_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb648"); // 0x002bb648
extern "C" u32 __h18_call_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb6b8"); // 0x002bb6b8
extern "C" u32 __h18_call_002bbcdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbcdc"); // 0x002bbcdc
extern "C" u32 __h18_call_002bbd10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bbd10"); // 0x002bbd10
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002c0f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c0f28"); // 0x002c0f28
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4
extern "C" u32 __h18_call_002c153c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c153c"); // 0x002c153c
extern "C" u32 __h18_call_002c1570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c1570"); // 0x002c1570
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8"); // 0x002c41e8
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002c5624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5624"); // 0x002c5624
extern "C" u32 __h18_call_002c5fbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5fbc"); // 0x002c5fbc


extern "C" u32 __h18_call_0014720c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014720c"); // 0x0014720c
extern "C" u32 __h18_call_00147244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147244"); // 0x00147244
extern "C" u32 __h18_call_00147264(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147264"); // 0x00147264
extern "C" u32 __h18_call_00147288(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00147288"); // 0x00147288
extern "C" u32 __h18_call_001537c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001537c4"); // 0x001537c4
extern "C" u32 __h18_call_0015a3f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a3f4"); // 0x0015a3f4
extern "C" u32 __h18_call_0028efe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028efe0"); // 0x0028efe0
extern "C" u32 __h18_call_0028f134(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028f134"); // 0x0028f134
extern "C" u32 __h18_call_0028f15c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028f15c"); // 0x0028f15c
extern "C" u32 __h18_call_0029025c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029025c"); // 0x0029025c
extern "C" u32 __h18_call_002906a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002906a8"); // 0x002906a8
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_00297724(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00297724"); // 0x00297724
extern "C" u32 __h18_call_002977b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002977b0"); // 0x002977b0
extern "C" u32 __h18_call_0029f248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f248"); // 0x0029f248
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_002b6e78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e78"); // 0x002b6e78
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4
extern "C" u32 __h18_call_002bd46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd46c"); // 0x002bd46c
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360


extern "C" u32 __h18_call_002b73a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b73a4"); // 0x002b73a4
extern "C" u32 __h18_call_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b740c"); // 0x002b740c
extern "C" u32 __h18_call_00321ba0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00321ba0"); // 0x00321ba0


extern "C" u32 __h18_call_0010aec8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ComWin_GetResult"); // 0x0010aec8
extern "C" u32 __h18_call_001130bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001130bc"); // 0x001130bc
extern "C" u32 __h18_call_00113150(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00113150"); // 0x00113150
extern "C" u32 __h18_call_0011d020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d020"); // 0x0011d020
extern "C" u32 __h18_call_001240c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001240c0"); // 0x001240c0
extern "C" u32 __h18_call_001289d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001289d8"); // 0x001289d8
extern "C" u32 __h18_call_00129a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00129a24"); // 0x00129a24
extern "C" u32 __h18_call_00130de4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00130de4"); // 0x00130de4
extern "C" u32 __h18_call_00139f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139f84"); // 0x00139f84
extern "C" u32 __h18_call_0013bd80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013bd80"); // 0x0013bd80
extern "C" u32 __h18_call_0013e658(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013e658"); // 0x0013e658
extern "C" u32 __h18_call_0014d390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d390"); // 0x0014d390
extern "C" u32 __h18_call_002aac10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aac10"); // 0x002aac10
extern "C" u32 __h18_call_002ac614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac614"); // 0x002ac614
extern "C" u32 __h18_call_002ac6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac6d0"); // 0x002ac6d0
extern "C" u32 __h18_call_002aca0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aca0c"); // 0x002aca0c
extern "C" u32 __h18_call_002b4ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4ddc"); // 0x002b4ddc
extern "C" u32 __h18_call_002b4e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4e44"); // 0x002b4e44
extern "C" u32 __h18_call_002bb170(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb170"); // 0x002bb170
extern "C" u32 __h18_call_002c55e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c55e4"); // 0x002c55e4


extern "C" u32 __h18_call_0010aee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ComWin_Reset"); // 0x0010aee4
extern "C" u32 __h18_call_0011c368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011c368"); // 0x0011c368
extern "C" u32 __h18_call_0011c380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011c380"); // 0x0011c380
extern "C" u32 __h18_call_00126480(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00126480"); // 0x00126480
extern "C" u32 __h18_call_00126774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00126774"); // 0x00126774
extern "C" u32 __h18_call_00147cf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147cf8"); // 0x00147cf8
extern "C" u32 __h18_call_00147d5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00147d5c"); // 0x00147d5c
extern "C" u32 __h18_call_00147ee8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147ee8"); // 0x00147ee8
extern "C" u32 __h18_call_0014809c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014809c"); // 0x0014809c
extern "C" u32 __h18_call_001481e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001481e4"); // 0x001481e4
extern "C" u32 __h18_call_002a4cb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4cb4"); // 0x002a4cb4
extern "C" u32 __h18_call_002ad4d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad4d0"); // 0x002ad4d0
extern "C" u32 __h18_call_002ade34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ade34"); // 0x002ade34
extern "C" u32 __h18_call_002b5820(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5820"); // 0x002b5820
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c



extern "C" u32 Camp_Calc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028ab8c
extern "C" u32 PlaceWin_SetPos(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026385c
extern "C" u32 PlaceWin_SetScale(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026389c
extern "C" u32 battle_func_002bf2b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf2b4
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 camp_func_0026bc28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026bc28
extern "C" u32 camp_func_0028a5d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028a5d0
extern "C" u32 engine_func_00128f34(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00128f34
extern "C" u32 engine_func_0013a5dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0013a5dc
extern "C" u32 engine_func_0014056c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014056c
extern "C" u32 engine_func_001428a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001428a0
extern "C" u32 engine_func_0014c168(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014c168
extern "C" u32 engine_func_0014d448(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014d448
extern "C" u32 engine_func_00152298(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00152298
extern "C" u32 engine_func_0015647c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015647c
extern "C" u32 engine_func_001597f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001597f8
extern "C" u32 engine_func_00159a44(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00159a44
extern "C" u32 engine_func_0015beb4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015beb4
extern "C" u32 engine_func_0026715c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026715c
extern "C" u32 engine_func_00287d54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00287d54
extern "C" u32 engine_func_002a7ebc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7ebc
extern "C" u32 engine_func_002ac8e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ac8e4
extern "C" u32 engine_func_002aca0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aca0c
extern "C" u32 engine_func_002bb360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb360
extern "C" u32 engine_func_002bb7b0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb7b0
extern "C" u32 engine_func_002bce38(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bce38
extern "C" u32 engine_func_002bd3fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd3fc
extern "C" u32 engine_func_002bdc08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdc08
extern "C" u32 engine_func_002bf774(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf774
extern "C" u32 engine_func_002bf798(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf798
extern "C" u32 engine_func_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf86c
extern "C" u32 engine_func_002c00d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c00d4
extern "C" u32 engine_func_002c2430(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2430
extern "C" u32 engine_func_002c24e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c24e4
extern "C" u32 engine_func_002c32f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c32f0
extern "C" u32 engine_func_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3b48
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002f503c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002f503c
extern "C" u32 func_001220c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001220c4
extern "C" u32 func_0013a00c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0013a00c
extern "C" u32 func_0013a5d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0013a5d0
extern "C" u32 func_0014c368(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014c368
extern "C" u32 func_001531f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001531f4
extern "C" u32 func_00153a14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00153a14
extern "C" u32 func_0015616c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015616c
extern "C" u32 func_00156208(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00156208
extern "C" u32 func_001596dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001596dc
extern "C" u32 func_0015976c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015976c
extern "C" u32 func_00159960(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00159960
extern "C" u32 func_001599b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001599b8
extern "C" u32 func_0021f5bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0021f5bc
extern "C" u32 func_002a22a8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a22a8
extern "C" u32 func_002a3418(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a3418
extern "C" u32 func_002b4ea0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b4ea0
extern "C" u32 func_002b4eb8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b4eb8
extern "C" u32 func_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb5b4
extern "C" u32 func_002bfc88(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bfc88
extern "C" u32 func_002bfcb4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bfcb4
extern "C" u32 func_002c00e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c00e8
extern "C" u32 func_002c3714(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3714
extern "C" u32 func_002c3724(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3724
extern "C" u32 func_002cb75c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002cb75c
extern "C" u32 func_00354fbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00354fbc
extern "C" u32 func_00355058(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00355058
extern "C" u32 script_vm_func_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0019dfbc
extern "C" u32 script_vm_func_002671d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002671d8
extern "C" u32 script_vm_func_00287990(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00287990
extern "C" u32 script_vm_func_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291a5c
extern "C" u32 script_vm_func_00291be8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291be8
extern "C" u32 script_vm_func_002971e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002971e4
extern "C" u32 script_vm_func_002990bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002990bc
extern "C" u32 script_vm_func_002a755c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a755c
extern "C" u32 script_vm_func_002b6700(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6700
extern "C" u32 script_vm_func_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ba8
extern "C" u32 ui_func_00113708(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00113708
extern "C" u32 ui_func_00127e7c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00127e7c
extern "C" u32 ui_func_0014c8cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014c8cc
extern "C" u32 ui_func_0015459c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0015459c
extern "C" u32 ui_func_0025ccb8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025ccb8
extern "C" u32 ui_func_002acd38(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002acd38
extern "C" u32 ui_func_002b2530(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2530
extern "C" u32 ui_func_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bcf58
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3ba8
extern "C" u32 ui_func_002c5f58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5f58


// Batch 27 A: exact ARM encodings preserve bounded post-return literal data.

// DECOMP_FUNC(0x00105914, 160)
extern "C" u32 engine_func_00105914(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r7 = r4;
    r6 = 0x4d92f0u;
L_00105924:;
    r5 = (r6) + ((r4 << 3u));
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00105950; }
    r1 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = (r1) - (0x1u); }
    if (!Z && (N == V)) { _cfg_wr32(r5, r0); }
    if (!Z && (N == V)) { goto L_00105950; }
    r0 = engine_func_002c24e4(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r7);
L_00105950:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x40u, N, Z, C, V);
    if (N != V) { goto L_00105924; }
    r8 = 0x4d94f0u;
    r4 = 0x0u;
L_00105964:;
    r6 = (r8) + ((r4 << 3u));
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010599c; }
    r1 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00105990; }
    r0 = engine_func_002c2430(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x4u), r7);
    /* nop */
    goto L_0010599c;
L_00105990:;
    r0 = _cfg_rd32(r6);
    r0 = (r0) - (0x1u);
    _cfg_wr32(r6, r0);
L_0010599c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x40u, N, Z, C, V);
    if (N != V) { goto L_00105964; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010c534, 160)
extern "C" u32 engine_func_0010c534(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    r5 = 0x0u;
    if (!Z) { goto L_0010c5c8; }
    r3 = 0x4e1f68u;
    r2 = (r3) + ((r0 << 2u));
    r2 = (r2) + (0x1000u);
    r4 = _cfg_rd32((r2 + 0x210u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010c5c8; }
    r2 = _cfg_rd8((r4 + 0xcu));
    _cfg_logic_f((r2) & (0x6u), N, Z);
    if (Z) { goto L_0010c5c8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_0010c5c8; }
    _cfg_logic_f((r2) & (0x10u), N, Z);
    if (!Z) { goto L_0010c598; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = engine_func_002bdc08(r0, r1, r2, r3); }
    r0 = _cfg_rd8((r4 + 0xcu));
    r0 = (r0) | (0x10u);
    _cfg_wr8((r4 + 0xcu), r0);
L_0010c598:;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010c5b4; }
    r0 = func_001220c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z && (N == V)) { goto L_0010c5c8; }
L_0010c5b4:;
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0xcu), r1);
    r5 = r1;
    _cfg_wr32((r4 + 0x8u), r0);
L_0010c5c8:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011bac0, 160)
extern "C" u32 __h18_lift_0011bac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0011bac0");
extern "C" u32 __h18_lift_0011bac0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x20u);
    r4 = r0;
    r0 = (sp) + (0x30u);
    { u32 _b = r0;
    r6 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    r0 = (sp) + (0x10u);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = (sp) + (0xcu);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = __h18_call_001270c4(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { r5 = _cfg_rd32((sp + 0xcu)); }
    if (Z) { r0 = 0x0u; }
    r1 = 0x11bb10u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r3 = 0x0u;
    r2 = r3;
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_002b5e10(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_0011bb54; }
    r1 = _cfg_rd32(r5);
    r0 = r5;
    r1 = _cfg_rd32((r1 + 0x30u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = r4;
    r1 = 0x11bb50u;
    r2 = (r4 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
L_0011bb54:;
    sp = (sp) + (0x20u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00121168, 160)
extern "C" u32 __h18_lift_00121168(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00121168");
extern "C" u32 __h18_lift_00121168(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    s[1] = _cfg_rd32((r0 + 0xcu));
    r2 = 0x409c6a7fu;
    s[0] = 0x409c6a7fu;
    s[2] = _cfg_u32(static_cast<float>(s[1]));
    r4 = _cfg_rd32((r0 + 0x38u));
    r1 = s[2];
    s[2] = 0x3e517e1du;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z && (N == V)) { s[1] = _cfg_u32(static_cast<float>(s[1])); }
    if (Z || (N != V)) { s[1] = s[0]; }
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = s[1];
    s[1] = _cfg_rd32((r0 + 0x14u));
    s[3] = _cfg_u32(static_cast<float>(s[1]));
    r1 = (r1) + ((r1 << 2u));
    r1 = (r1 << 7u);
    r3 = s[3];
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = _cfg_u32(static_cast<float>(s[1])); }
    r3 = (r0) + (0x3cu);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r2 = s[0];
    r2 = (r2) + ((r2 << 2u));
    r5 = (r1) + ((r2 << 7u));
    r2 = _cfg_rd8((r0 + 0x10du));
    r0 = (r3 << 2u);
    r3 = (r5) + ((r4 << 2u));
    r0 = (r0) + (r3);
    r0 = (r0) + ((r12 << 2u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = (r0) * (r2);
    r0 = (r0) + (0x20u);
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x001219f8, 160)
extern "C" u32 __h18_lift_001219f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001219f8");
extern "C" u32 __h18_lift_001219f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00121a94; }
L_00121a0c:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00121a58; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r5 = (r0) - (0x58u);
    r0 = r5;
    r0 = __h18_call_002b4e44(r0, r1, r2, r3);
    r3 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00121a44; }
    r2 = _cfg_rd32((r5 + 0x10u));
    r1 = 0x1u;
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00121a44:;
    r0 = r5;
    r0 = __h18_call_002b4ddc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00121a0c;
L_00121a58:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00121a8c; }
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = (r4) + (0x10u);
    r5 = (r1) - (0x58u);
    r0 = __h18_call_002bb170(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_00130de4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00121a58;
L_00121a8c:;
    r0 = 0x0u;
    _cfg_wr8(r4, r0);
L_00121a94:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00123858, 160)
extern "C" u32 __h18_lift_00123858(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00123858");
extern "C" u32 __h18_lift_00123858(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r4 = 0x4c6290u;
    r6 = r5;
    r0 = _cfg_rd32((r4 + 0x17cu));
    r1 = _cfg_rd32((r4 + 0x178u));
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00123888; }
    r0 = __h18_call_001240c0(r0, r1, r2, r3);
    r5 = r0;
    r6 = r1;
L_00123888:;
    r0 = _cfg_rd8((r4 + 0x11u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001238f0; }
    r0 = (r4) + (0x178u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_001238dc; }
    r0 = __h18_call_001240c0(r0, r1, r2, r3);
    r3 = r0;
    r2 = _cfg_rd32((r4 + 0x178u));
    r0 = _cfg_rd32((r4 + 0x17cu));
    r3 = _cfg_sub_f(r3, r5, N, Z, C, V);
    r1 = (r1) - (r6) - (C ? 0u : 1u);
    r2 = _cfg_sub_f(r2, r3, N, Z, C, V);
    { u32 _sa = (r0), _sb = (r1), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r0 = static_cast<u32>(_sw); N = (r0 >> 31) != 0; Z = (r0 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r0)) >> 31) != 0); }
    if (N == V) { goto L_001238dc; }
    r0 = _cfg_rd32((r4 + 0x170u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001238f0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3);
L_001238dc:;
    /* nop/hint */
    r0 = __h18_call_00129a24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00123888;
L_001238f0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001578a8, 160)
extern "C" u32 engine_func_001578a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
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
    r5 = r0;
    r6 = (r0) + ((r4 << 4u));
    r0 = (r6) + (0x24u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r7 = r2;
    { u32 _a = (r0 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_001578dc; }
    r1 = r4;
    r0 = r5;
    r0 = func_002b4eb8(r0, r1, r2, r3);
L_001578dc:;
    s[16] = 0x3f800000u;
    r0 = (r6) + (0x24u);
    r1 = 0x0u;
    s[0] = s[16];
    r0 = func_002a22a8(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r4)));
    r6 = r0;
    r0 = func_002a3418(r0, r1, r2, r3);
    r0 = (r4) + ((r4 << 1u));
    r5 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r5 + 0x64u));
    r5 = (r5 + 0x64u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00157924; }
    r1 = 0x15c454u;
    r2 = r4;
    r0 = r6;
    r0 = func_002b4ea0(r0, r1, r2, r3);
L_00157924:;
    r0 = r5;
    r1 = (r5) + (0x4u);
    r2 = (r7) + (0x4u);
    r0 = engine_func_002bf774(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0018b290, 160)
extern "C" u32 __h18_lift_0018b290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0018b290");
extern "C" u32 __h18_lift_0018b290(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r4) + (0x1fu);
    r0 = _cfg_rd8((r0 + r1));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0018b2c0; case 1u: goto L_0018b2d8; case 2u: goto L_0018b2c0; case 3u: goto L_0018b2d8; default: break; } }
    goto L_0018b2fc;
L_0018b2c0:;
    r0 = r4;
    r0 = __h18_call_002977b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0018b2f0; }
    goto L_0018b2fc;
L_0018b2d8:;
    r0 = r4;
    r0 = __h18_call_00297724(r0, r1, r2, r3);
    s[1] = 0x0u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_0018b2fc; }
L_0018b2f0:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) + (0x1u);
    goto L_0018b320;
L_0018b2fc:;
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32((r4 + 0xbcu));
    r3 = 0x2u;
    r12 = _cfg_rd32((r4 + 0xb8u));
    r1 = (r3) + ((r1 << 2u));
    r2 = 0x18u;
    r0 = _cfg_rd16((r0 + r1));
    r0 = (r2) + ((r0 << 5u));
    r0 = _cfg_rd32((r12 + r0));
L_0018b320:;
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x001921f8, 160)
extern "C" u32 engine_func_001921f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r5 = 0x43da10u;
    r4 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00192288; }
    r0 = _cfg_rd32(r4);
    r0 = ui_func_002b2530(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x1u;
    if (!Z) { goto L_0019228c; }
    r1 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019228c; }
    r4 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00192288; }
    r1 = (~(0x0u));
    _cfg_wr8((r4 + 0xcu), r0);
    _cfg_wr32((r5 + 0x4u), r1);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019227c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00192278; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00192278:;
    _cfg_wr32((r4 + 0x18u), r6);
L_0019227c:;
    r0 = _cfg_rd32(r5);
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r5, r6);
L_00192288:;
    r0 = r6;
L_0019228c:;
    r0 = (r0) ^ (0x1u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00198e7c, 160)
extern "C" u32 script_vm_func_00198e7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16((r0 + 0x5au));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00198ea0; }
    r0 = script_vm_func_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00198f10; }
L_00198ea0:;
    r0 = _cfg_rd16((r4 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00198ebc; }
    r0 = script_vm_func_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00198f10; }
L_00198ebc:;
    r0 = _cfg_rd16((r4 + 0x5eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00198ed8; }
    r0 = script_vm_func_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00198f10; }
L_00198ed8:;
    r0 = _cfg_rd16((r4 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00198ef4; }
    r0 = script_vm_func_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00198f10; }
L_00198ef4:;
    r0 = _cfg_rd16((r4 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00198f14; }
    r0 = script_vm_func_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00198f14; }
L_00198f10:;
    r5 = 0x1u;
L_00198f14:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001078d8, 164)
extern "C" u32 read_input_state_0011c5ec(u32 handle, u8* state) __asm__("func_0011c5ec");
extern "C" void func_001078d8() {
    auto* input_global = reinterpret_cast<u32*>(0x004650a0);
    const u32 available = read_input_state_0011c5ec(
        input_global[0], reinterpret_cast<u8*>(0x004e3c28)) != 0;
    input_global[1] = available;

    auto* counters = reinterpret_cast<u32*>(0x004e3c58);
    const auto* mappings = reinterpret_cast<const u32*>(0x004099c0);
    const auto* state_words = reinterpret_cast<const u32*>(0x004e3c28);
    for (u32 index = 0; index < 31; ++index) {
        if (mappings[index * 2] != 0) {
            counters[index] = 0;
            continue;
        }
        if (static_cast<s32>(available) <= 0) continue;
        if ((state_words[0] & mappings[index * 2 + 1]) == 0) {
            counters[index] = 0;
        } else {
            counters[index] = counters[index] + 1u;
        }
    }
}

// DECOMP_FUNC(0x00129404, 164)
extern "C" u32 engine_func_00129404(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r7 = _cfg_rd32((sp + 0x18u));
    r0 = r1;
    r0 = engine_func_00128f34(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00129454; }
    r1 = r7;
    r0 = r6;
    r0 = engine_func_0013a5dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129454; }
    r2 = r0;
    r0 = _cfg_rd32(r4);
    r1 = (r0) & (0xffu);
    r0 = 0x4e6f64u;
    r0 = engine_func_0015647c(r0, r1, r2, r3);
L_00129454:;
    r1 = _cfg_rd16((r4 + 0x1eu));
    r2 = 0xcu;
    r1 = (r1) & ~(0x3u);
    r1 = (r1) | (0x1u);
    _cfg_wr16((r4 + 0x1eu), r1);
    r0 = _cfg_rd8(r5);
    r1 = (r1) & ~(0xcu);
    r2 = (r2) & ((r0 << 2u));
    r1 = (r1) | (r2);
    _cfg_wr16((r4 + 0x1eu), r1);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = r1; }
    r1 = _cfg_rd16((r4 + 0x6cu));
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = (r1) | (0x2u);
    _cfg_wr16((r4 + 0x6cu), r0);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014e760, 164)
extern "C" u32 __h18_lift_0014e760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014e760");
extern "C" u32 __h18_lift_0014e760(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r12 = 0x409780u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    sp = (sp) - (0x74u);
    lr = (r12) + (0x78u);
    r0 = (r1) | ((r0 << 16u));
    { u32 _b = lr;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    lr = (r12) + (0x98u);
    r1 = (((r3 >> 3u)) >= 32u ? 0u : ((r1) >> (((r3 >> 3u)) & 31u)));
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
    { u32 _b = lr;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    lr = (sp) + (0x20u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    }
    lr = (r12) + (0xb0u);
    s[2] = _cfg_rd32((r12 + 0xc0u));
    { u32 _b = lr;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    lr = (r12) + (0xc8u);
    { u32 _b = lr;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    lr = (sp) + (0x38u);
    _cfg_wr32((sp + 0x48u), s[2]);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    lr = (sp) + (0x50u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    }
    s[4] = _cfg_rd32((r12 + 0xe4u));
    r12 = (r12) + (0xd0u);
    { u32 _b = r12;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r12 = (sp) + (0x58u);
    _cfg_wr32((sp + 0x6cu), s[4]);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    _cfg_wr32((sp + 0x40u), r0);
    r0 = _cfg_rd32((sp + (r2 << 2u)));
    _cfg_wr32((sp + 0x68u), r2);
    _cfg_wr32((sp + 0x4cu), r1);
    r0 = (r0) | (0x2200u);
    _cfg_wr32((sp + 0x44u), r0);
    r2 = 0x1u;
    r1 = 0x38u;
    r0 = (sp) + (0x38u);
    r0 = __h18_call_002ade34(r0, r1, r2, r3);
    sp = (sp) + (0x74u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014fe08, 164)
extern "C" u32 __h18_lift_0014fe08(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("func_0014fe08");
extern "C" u32 __h18_lift_0014fe08(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    sp = (sp) - (0x24u);
    r4 = r1;
    r9 = r0;
    r0 = (sp) + (0x40u);
    r5 = r2;
    { u32 _b = r0;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r6 = r3;
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r2 = (sp) + (0x1cu);
    r1 = (sp) + (0x18u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = (sp) + (0x14u);
    r2 = (sp) + (0x10u);
    r1 = (sp) + (0x8u);
    r0 = r9;
    r0 = __h18_call_001539a4(r0, r1, r2, r3);
    r9 = r0;
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    r0 = (r9) & (0x80000000u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_0014fea4; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { { u32 _a = (sp + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); } }
    if (!Z) { { u32 _a = r4; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); } }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((sp + 0x10u)); }
    if (!Z) { _cfg_wr8(r5, r0); }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((sp + 0x14u)); }
    if (!Z) { _cfg_wr8(r6, r0); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((sp + 0x18u)); }
    if (!Z) { _cfg_wr8(r7, r0); }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x1cu)); }
    if (!Z) { _cfg_wr32(r8, r0); }
    r0 = 0x1u;
L_0014fea4:;
    sp = (sp) + (0x24u);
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

// DECOMP_FUNC(0x0015f470, 164)
extern "C" u32 func_0015f470(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r6 = r2;
    r0 = func_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015f510; }
    r1 = (r4) + (0x1300u);
    r2 = _cfg_rd16((r6 + 0x12u));
    r0 = _cfg_rd16((r1 + 0x1au));
    r1 = _cfg_rd16((r1 + 0x1cu));
    r0 = (r0) & (0x1u);
    r1 = (r1) + ((r1 << 1u));
    r0 = (r0) + ((r0 << 1u));
    r1 = (r4) + ((r1 << 5u));
    r1 = (r1) + ((r5 << 2u));
    r1 = (r1) + (0x1000u);
    r0 = (r4) + ((r0 << 5u));
    r1 = _cfg_rd32((r1 + 0x170u));
    r0 = (r0) + ((r5 << 2u));
    r0 = (r0) + (0x1000u);
    r1 = _cfg_rd16((r1 + 0x8u));
    r0 = _cfg_rd32((r0 + 0xb0u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_0015f50c; }
    _cfg_wr16((r0 + 0xbeu), r2);
    r12 = _cfg_rd8s((r6 + 0x10u));
    r2 = _cfg_rd16((r0 + 0xbcu));
    r3 = 0x2u;
    r3 = (r3) & ((r12 << 1u));
    r2 = (r2) & ~(0x2u);
    r2 = (r2) | (r3);
    _cfg_wr16((r0 + 0xbcu), r2);
    r2 = _cfg_rd32((r6 + 0x4u));
    r2 = _cfg_ror32(r2, _cfg_ror32(r2, 16u));
    _cfg_wr32((r0 + 0xb0u), r2);
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x8u);
    _cfg_wr32(r0, r1);
L_0015f50c:;
    r0 = 0x1u;
L_0015f510:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a9f6c, 164)
extern "C" u32 __h18_lift_001a9f6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001a9f6c");
extern "C" u32 __h18_lift_001a9f6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = _cfg_rd32((r0 + 0x1cu));
    r2 = (r0) + (0x1fu);
    r2 = _cfg_rd8((r1 + r2));
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (!C) { switch (r2) { case 0u: goto L_001a9f94; case 1u: goto L_001a9fa8; case 2u: goto L_001a9fbc; case 3u: goto L_001a9fd8; default: break; } }
    goto L_001a9ff4;
L_001a9f94:;
    r1 = (r0) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x38u));
    r2 = (0x0u) - (r2);
    _cfg_wr32((r1 + 0x38u), r2);
    goto L_001a9ff4;
L_001a9fa8:;
    r1 = (r0) + ((r1 << 2u));
    s[0] = _cfg_rd32((r1 + 0x38u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r1 + 0x38u), s[0]);
    goto L_001a9ff4;
L_001a9fbc:;
    r2 = (r0) + ((r1 << 2u));
    r1 = 0x4c4744u;
    r2 = _cfg_rd32((r2 + 0x38u));
    r3 = _cfg_rd32((r1 + (r2 << 2u)));
    r3 = (0x0u) - (r3);
    _cfg_wr32((r1 + (r2 << 2u)), r3);
    goto L_001a9ff4;
L_001a9fd8:;
    r2 = (r0) + ((r1 << 2u));
    r1 = 0x4c4d44u;
    r2 = _cfg_rd32((r2 + 0x38u));
    r1 = (r1) + ((r2 << 2u));
    s[0] = _cfg_rd32(r1);
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32(r1, s[0]);
L_001a9ff4:;
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x18u), r1);
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00126f24, 168)
extern "C" u32 __h18_lift_00126f24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00126f24");
extern "C" u32 __h18_lift_00126f24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x20u);
    r5 = r0;
    lr = (sp) + (0x38u);
    r4 = r3;
    { u32 _b = lr;
    r0 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r8 = _cfg_rd32(_b + 8u);
    }
    lr = (sp) + (0x44u);
    r6 = _cfg_rd32((sp + 0x4cu));
    { u32 _b = lr;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    lr = (sp) + (0x10u);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x18u), r1);
    _cfg_wr32((sp + 0x8u), r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    }
    r3 = r8;
    r2 = r7;
    r1 = (sp) + (0x10u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002adc74(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00126fc4; }
    r0 = 0x10u;
    (void)_cfg_sub_f(r0, (r4 >> 14u), N, Z, C, V);
    if (Z) { r0 = ((r4) & 0xFFFFu); }
    if (Z) { (void)_cfg_sub_f(r0, 0x8cu, N, Z, C, V); }
    r1 = _cfg_rd32((sp + 0xcu));
    if (!Z) { r2 = 0x0u; }
    if (Z) { r2 = 0x1u; }
    r3 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002b5e10(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00126fc4; }
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x30u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = r4;
L_00126fc4:;
    sp = (sp) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00128708, 168)
extern "C" u32 engine_func_00128708(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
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
    r0 = 0x476634u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00128774; }
    r0 = 0x476634u;
    r0 = engine_func_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00128774; }
    r1 = 0x4efd6cu;
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    r0 = (r1) + (0x10u);
    _cfg_wr32(r1, s[1]);
    _cfg_wr32((r1 + 0x4u), s[0]);
    _cfg_wr32((r1 + 0x8u), s[0]);
    _cfg_wr32((r1 + 0xcu), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = (r1) + (0x24u);
    _cfg_wr32((r1 + 0x18u), s[0]);
    _cfg_wr32((r1 + 0x1cu), s[0]);
    _cfg_wr32((r1 + 0x20u), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = 0x476634u;
    _cfg_wr32((r1 + 0x2cu), s[0]);
    r0 = r0;
L_00128774:;
    r1 = 0x4efd6cu;
    lr = (r4) + (0x18u);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r5 = _cfg_rd32(_b + 12u);
    r6 = _cfg_rd32(_b + 16u);
    r7 = _cfg_rd32(_b + 20u);
    r8 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r5);
    _cfg_wr32(_b + 16u, r6);
    _cfg_wr32(_b + 20u, r7);
    _cfg_wr32(_b + 24u, r8);
    _cfg_wr32(_b + 28u, r12);
    }
    r0 = (r1) + (0x20u);
    r1 = _cfg_rd32((r1 + 0x2cu));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r4 + 0x44u), r1);
    r4 = (r4) + (0x38u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001375fc, 168)
extern "C" __attribute__((naked)) void engine_func_001375fc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d03f0 @ push {r4, r5, r6, r7, r8, sb}\n"
        ".inst 0xe3a07000 @ mov r7, #0\n"
        ".inst 0xe59fc088 @ ldr ip, [pc, #0x88]\n"
        ".inst 0xe59f4088 @ ldr r4, [pc, #0x88]\n"
        ".inst 0xe5cc7013 @ strb r7, [ip, #0x13]\n"
        ".inst 0xe59c609c @ ldr r6, [ip, #0x9c]\n"
        ".inst 0xe5945000 @ ldr r5, [r4]\n"
        ".inst 0xe5968004 @ ldr r8, [r6, #4]\n"
        ".inst 0xe0458008 @ sub r8, r5, r8\n"
        ".inst 0xe3180008 @ tst r8, #8\n"
        ".inst 0xe586800c @ str r8, [r6, #0xc]\n"
        ".inst 0x0a000007 @ beq #0x13764c\n"
        ".inst 0xe59f6068 @ ldr r6, [pc, #0x68]\n"
        ".inst 0xe5966000 @ ldr r6, [r6]\n"
        ".inst 0xe1560005 @ cmp r6, r5\n"
        ".inst 0x9a000003 @ bls #0x13764c\n"
        ".inst 0xe59f805c @ ldr r8, [pc, #0x5c]\n"
        ".inst 0xe2859008 @ add sb, r5, #8\n"
        ".inst 0xe8850180 @ stm r5, {r7, r8}\n"
        ".inst 0xe5849000 @ str sb, [r4]\n"
        ".inst 0xe59c5168 @ ldr r5, [ip, #0x168]\n"
        ".inst 0xe5805000 @ str r5, [r0]\n"
        ".inst 0xe59c009c @ ldr r0, [ip, #0x9c]\n"
        ".inst 0xe5944000 @ ldr r4, [r4]\n"
        ".inst 0xe59c5168 @ ldr r5, [ip, #0x168]\n"
        ".inst 0xe5900004 @ ldr r0, [r0, #4]\n"
        ".inst 0xe0440000 @ sub r0, r4, r0\n"
        ".inst 0xe0400005 @ sub r0, r0, r5\n"
        ".inst 0xe5810000 @ str r0, [r1]\n"
        ".inst 0xe59c016c @ ldr r0, [ip, #0x16c]\n"
        ".inst 0xe5820000 @ str r0, [r2]\n"
        ".inst 0xe5bc009c @ ldr r0, [ip, #0x9c]!\n"
        ".inst 0xe59c10d0 @ ldr r1, [ip, #0xd0]\n"
        ".inst 0xe5900020 @ ldr r0, [r0, #0x20]\n"
        ".inst 0xe0400001 @ sub r0, r0, r1\n"
        ".inst 0xe5830000 @ str r0, [r3]\n"
        ".inst 0xe8bd03f0 @ pop {r4, r5, r6, r7, r8, sb}\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x004c6290 @ bounded tail data\n"
        ".word 0x004652a0 @ bounded tail data\n"
        ".word 0x004652a4 @ bounded tail data\n"
        ".word 0x0008025e @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001509b8, 168)
extern "C" u32 ui_func_001509b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = _cfg_rd8((r0 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001509dc; }
    r0 = ui_func_0015459c(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x12u), r0);
L_001509dc:;
    r1 = (r5) + (0x60u);
    r7 = 0x4652a0u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32(r7);
    r6 = r2;
    r0 = ui_func_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = (r6) & ~(0x3u);
    r2 = 0x30u;
    r0 = (r0) + (r1);
    r1 = (r5) + (0x30u);
    _cfg_wr32(r7, r0);
    r0 = ui_func_002acd38(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x30u);
    _cfg_wr32(r7, r0);
    r0 = _cfg_rd32((r5 + 0x2cu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    r1 = (r0) & (0x2u);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (((r1 >> 1u)) >= 32u ? 0u : ((r1) >> (((r1 >> 1u)) & 31u)));
    r2 = _cfg_rd32((r0 + 0x14u));
    if (!Z) { r2 = (r2) | (0x80u); }
    if (Z) { r2 = (r2) & ~(0x80u); }
    _cfg_wr32((r0 + 0x14u), r2);
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r0 + 0x14u));
    if (!Z) { r1 = (r1) | (0x100u); }
    if (Z) { r1 = (r1) & ~(0x100u); }
    _cfg_wr32((r0 + 0x14u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001582a8, 168)
extern "C" u32 func_001582a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = 0x0u;
    _cfg_wr32((r0 + 0x60u), r1);
    r4 = 0x473540u;
    _cfg_wr8((r0 + 0x74u), r2);
    _cfg_wr32((r0 + 0x78u), r3);
    r5 = 0x1u;
    _cfg_wr8((r0 + 0x56u), r12);
    _cfg_wr8((r0 + 0xcu), r5);
    r3 = _cfg_rd16(r4);
    r2 = (r0) + (0x1c00u);
    r6 = (r0) + (0x7cu);
    r5 = (r3) + (0x1u);
    _cfg_wr16((r2 + 0x58u), r3);
    _cfg_wr16(r4, r5);
    _cfg_wr32((r1 + 0x10u), r0);
    _cfg_wr32((r1 + 0x18u), r6);
    r3 = _cfg_rd8((r0 + 0xc4u));
    r4 = r1;
    _cfg_wr8((r1 + 0x1cu), r3);
    r3 = _cfg_rd32((r0 + 0xd0u));
    _cfg_wr32((r1 + 0x20u), r3);
    r3 = _cfg_rd8((r0 + 0xc5u));
    _cfg_wr8((r1 + 0x24u), r3);
    r3 = _cfg_rd32((r0 + 0xc8u));
    _cfg_wr32((r1 + 0x28u), r3);
    r0 = _cfg_rd32((r0 + 0xccu));
    _cfg_wr32((r1 + 0x2cu), r0);
    r0 = _cfg_rd16((r2 + 0x58u));
    _cfg_wr16((r1 + 0x30u), r0);
    r0 = _cfg_rd32((r1 + 0x14u));
    _cfg_wr32(r1, r0);
    _cfg_wr32((r1 + 0x50u), r12);
    _cfg_wr32((r1 + 0x7cu), r1);
    _cfg_wr32((r1 + 0x78u), r1);
    r0 = engine_func_002bb360(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = (r4) + (0x60u);
    r0 = engine_func_0015beb4(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015e0fc, 168)
extern "C" u32 engine_func_0015e0fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x56u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_0015e1a0; }
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r4 + 0x50u), r0);
    r0 = _cfg_rd8((r4 + 0x10u));
    _cfg_wr8((r4 + 0x54u), r0);
    r0 = _cfg_rd32((r4 + 0x3cu));
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = (r0) + ((r0 << 2u));
    r0 = (r1) + (0x1fu);
    r3 = (r0) & ~(0x1fu);
    r0 = _cfg_rd8((r4 + 0x55u));
    r2 = (((r2 << 7u)) >= 32u ? 0u : ((r2) << (((r2 << 7u)) & 31u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_0015e164; }
L_0015e14c:;
    r5 = r3 + (r2 * r1);
    r12 = (r4) + ((r1 << 2u));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    _cfg_wr32((r12 + 0x1cu), r5);
    if (!Z) { goto L_0015e14c; }
L_0015e164:;
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x40u), r5);
    { u32 _a = (r4 + 0x14u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = engine_func_002c3b48(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x55u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_0015e198; }
L_0015e184:;
    r2 = (r4) + ((r0 << 2u));
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r2 + 0x2cu), r5);
    if (!Z) { goto L_0015e184; }
L_0015e198:;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x56u), r0);
L_0015e1a0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a95f4, 168)
extern "C" u32 script_vm_func_001a95f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = script_vm_func_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_001a9694; }
    r0 = script_vm_func_00291be8(r0, r1, r2, r3);
    r0 = script_vm_func_00291a5c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a9634; }
    r0 = script_vm_func_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r5);
L_001a9634:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a9648; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r5);
L_001a9648:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a965c; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r5);
L_001a965c:;
    r0 = _cfg_rd8((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a9690; }
    r0 = 0x0u;
    r0 = script_vm_func_00287990(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    r0 = script_vm_func_00287990(r0, r1, r2, r3);
    r0 = 0x44d1c8u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r0);
    r0 = battle_func_002c45b8(r0, r1, r2, r3);
L_001a9690:;
    r0 = (~(0x0u));
L_001a9694:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010f5c8, 172)
extern "C" u32 __h18_lift_0010f5c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0010f5c8");
extern "C" u32 __h18_lift_0010f5c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c1570(r0, r1, r2, r3);
    r1 = 0x8a067f9u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0010f5e8; }
    r1 = 0x10f5e4u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
L_0010f5e8:;
    r0 = 0x407fb3u;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = 0x407fb3u;
    r0 = 0x44e644u;
    r3 = 0x0u;
    r0 = __h18_call_002c153c(r0, r1, r2, r3);
    r1 = 0x10f60cu;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bbd10(r0, r1, r2, r3); }
    r0 = 0x44e640u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = __h18_call_0011ba54(r0, r1, r2, r3);
    r0 = 0x44e640u;
    r1 = (r0) + (0x8u);
    _cfg_wr32(r1, r0);
    r0 = (r1) + (0x0u);
    r0 = __h18_call_0011bab0(r0, r1, r2, r3);
    r4 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002bbcdc(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_0011ba80(r0, r1, r2, r3);
    r1 = 0x10f654u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_0010f660; }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002bbd10(r0, r1, r2, r3);
L_0010f660:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00110744, 172)
extern "C" u32 __h18_lift_00110744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00110744");
extern "C" u32 __h18_lift_00110744(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x18u);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_002c5624(r0, r1, r2, r3); }
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r0 = __h18_call_002bb450(r0, r1, r2, r3);
    r0 = __h18_call_0011d81c(r0, r1, r2, r3);
    r1 = 0x11076cu;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    r0 = __h18_call_002bb608(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001107e4; }
    r0 = __h18_call_002bb450(r0, r1, r2, r3);
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { goto L_001107e4; }
    r0 = 0x62u;
    r0 = __h18_call_002bb480(r0, r1, r2, r3);
    r0 = __h18_call_0011d300(r0, r1, r2, r3);
    r12 = 0x44e370u;
    r3 = 0x0u;
    r1 = (sp) + (0x8u);
    { u32 _b = r12;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32(sp, r3);
    r3 = (sp) + (0x10u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r1 = r0;
    r2 = 0x1000u;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002c0f28(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = __h18_call_0011d49c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = __h18_call_0011d2dc(r0, r1, r2, r3);
    r0 = __h18_call_0011d2ec(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_0011d30c(r0, r1, r2, r3);
L_001107e4:;
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00119cc8, 172)
extern "C" u32 engine_func_00119cc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x4e1f68u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r6 = (r2) + (0x1000u);
    if (Z) { r0 = 0x0u; }
    r1 = 0x0u;
    if (Z) { _cfg_wr32((r6 + 0x218u), r0); }
    if (Z) { goto L_00119d6c; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (C) { goto L_00119d68; }
    r0 = ((r0 << 4u)) - (r0);
    r7 = (r2) + ((r0 << 2u));
    r0 = _cfg_rd8((r7 + 0x6ceu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00119d68; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r7) + (0x400u); }
    if (!Z) { r4 = 0x0u; }
    if (!Z) { r5 = (r5) + (0x294u); }
    if (Z) { goto L_00119d58; }
L_00119d18:;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = engine_func_002bdc08(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00119d18; }
    r1 = _cfg_rd8((r5 + 0x3bu));
    r0 = 0x40u;
    _cfg_wr8((r5 + 0x38u), r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00119d58; }
    r1 = _cfg_rd32((r5 + 0x34u));
    r0 = r5;
    r0 = engine_func_002bd3fc(r0, r1, r2, r3);
L_00119d58:;
    r0 = (r7) + (0x400u);
    r0 = (r0) + (0x294u);
    r1 = 0x1u;
    _cfg_wr32((r6 + 0x218u), r0);
L_00119d68:;
    r0 = r1;
L_00119d6c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00120660, 172)
extern "C" __attribute__((naked)) void engine_func_00120660() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d47f0 @ push {r4, r5, r6, r7, r8, sb, sl, lr}\n"
        ".inst 0xe3a06000 @ mov r6, #0\n"
        ".inst 0xe1a08000 @ mov r8, r0\n"
        ".inst 0xe1a04006 @ mov r4, r6\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe5907018 @ ldr r7, [r0, #0x18]\n"
        ".inst 0xe3570000 @ cmp r7, #0\n"
        ".inst 0xc59f9084 @ ldrgt sb, [pc, #0x84]\n"
        ".inst 0xc3a0a000 @ movgt sl, #0\n"
        ".inst 0xda00001d @ ble #0x120700\n"
        ".inst 0xe5980000 @ ldr r0, [r8]\n"
        ".inst 0xe5b0101c @ ldr r1, [r0, #0x1c]!\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x10800001 @ addne r0, r0, r1\n"
        ".inst 0x01a0000a @ moveq r0, sl\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000004 @ beq #0x1206b8\n"
        ".inst 0xe0800204 @ add r0, r0, r4, lsl #4\n"
        ".inst 0xe5b01028 @ ldr r1, [r0, #0x28]!\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x01a0000a @ moveq r0, sl\n"
        ".inst 0x10800001 @ addne r0, r0, r1\n"
        ".inst 0xe3a05000 @ mov r5, #0\n"
        ".inst 0xe5901000 @ ldr r1, [r0]\n"
        ".inst 0xe3510102 @ cmp r1, #0x80000000\n"
        ".inst 0x0a000002 @ beq #0x1206d4\n"
        ".inst 0xe3510101 @ cmp r1, #0x40000000\n"
        ".inst 0x1a000007 @ bne #0x1206f0\n"
        ".inst 0xea000003 @ b #0x1206e4\n"
        ".inst 0xe5991000 @ ldr r1, [sb]\n"
        ".inst 0xe12fff31 @ blx r1\n"
        ".inst 0xe1855000 @ orr r5, r5, r0\n"
        ".inst 0xea000002 @ b #0x1206f0\n"
        ".inst 0xe5991004 @ ldr r1, [sb, #4]\n"
        ".inst 0xe12fff31 @ blx r1\n"
        ".inst 0xe1855000 @ orr r5, r5, r0\n"
        ".inst 0xe2844001 @ add r4, r4, #1\n"
        ".inst 0xe1540007 @ cmp r4, r7\n"
        ".inst 0xe1866005 @ orr r6, r6, r5\n"
        ".inst 0xbaffffe1 @ blt #0x120688\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xe8bd87f0 @ pop {r4, r5, r6, r7, r8, sb, sl, pc}\n"
        ".word 0x004734c0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00126e30, 172)
extern "C" u32 __h18_lift_00126e30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00126e30");
extern "C" u32 __h18_lift_00126e30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r5 = 0x44d0f8u;
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (C) { goto L_00126ec8; }
    r0 = 0x4c40f8u;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = ((r4 << 3u)) - (r4);
    r4 = (r0) + ((r1 << 4u));
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x28" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r2 = (r4) + (0x68u);
    { u32 _a = r2; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r4 + 0x40u));
    r0 = __h18_call_00147244(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = 0x1u;
    r0 = __h18_call_00147264(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = (r4) + (0x8u);
    r0 = __h18_call_001537c4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r4 + 0x3cu));
    r0 = __h18_call_0014720c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    s[0] = 0x3f800000u;
    r0 = __h18_call_002bd46c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    s[0] = 0x3fc00000u;
    r0 = __h18_call_00147288(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = __h18_call_0015a3f4(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = 0x4c40f8u;
    return __h18_call_002c3a24(r0, r1, r2, r3);
L_00126ec8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x0014bf04, 172)
extern "C" u32 func_0014bf04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4216e8u;
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x30u), s[1]);
    _cfg_wr32((r0 + 0x34u), s[1]);
    _cfg_wr32((r0 + 0x38u), s[0]);
    _cfg_wr32((r0 + 0x3cu), s[0]);
    _cfg_wr32((r0 + 0x40u), s[0]);
    _cfg_wr32((r0 + 0x44u), s[0]);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x48u), s[0]);
    _cfg_wr32((r0 + 0x4cu), r1);
    _cfg_wr32((r0 + 0x50u), r1);
    _cfg_wr32((r0 + 0x54u), r1);
    _cfg_wr32((r0 + 0x58u), s[1]);
    _cfg_wr32((r0 + 0x5cu), s[1]);
    _cfg_wr32((r0 + 0x60u), s[0]);
    _cfg_wr32((r0 + 0x64u), s[0]);
    _cfg_wr32((r0 + 0x68u), s[0]);
    _cfg_wr32((r0 + 0x6cu), r1);
    _cfg_wr32((r0 + 0x70u), r1);
    _cfg_wr32((r0 + 0x74u), s[0]);
    _cfg_wr32((r0 + 0x78u), s[0]);
    _cfg_wr32((r0 + 0x7cu), r1);
    _cfg_wr32((r0 + 0x80u), r1);
    _cfg_wr8((r0 + 0x84u), r1);
    _cfg_wr32((r0 + 0xa0u), s[0]);
    _cfg_wr32((r0 + 0xa4u), s[0]);
    _cfg_wr32((r0 + 0xa8u), r1);
    _cfg_wr32((r0 + 0xacu), r1);
    _cfg_wr32((r0 + 0xd4u), r1);
    _cfg_wr32((r0 + 0xd8u), r1);
    _cfg_wr32((r0 + 0xdcu), r1);
    _cfg_wr32((r0 + 0xe0u), r1);
    _cfg_wr32((r0 + 0xe4u), r1);
    _cfg_wr32((r0 + 0xe8u), r1);
    _cfg_wr32((r0 + 0xecu), r1);
    _cfg_wr32((r0 + 0xf0u), r1);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011b4a8, 176)
extern "C" u32 ui_func_0011b4a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x138u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = ui_func_00127e7c(r0, r1, r2, r3);
    r0 = (r0) - (0x138u);
    r1 = (r0) + (0x12000u);
    r1 = (r1) + (0xa20u);
    r3 = 0x0u;
    r12 = 0x1u;
    _cfg_wr8(r1, r3);
    r2 = 0xffu;
    _cfg_wr8((r1 + 0x1u), r12);
    _cfg_wr8((r1 + 0x2u), r2);
    _cfg_wr8((r1 + 0x3u), r2);
    _cfg_wr32((r1 + 0x4u), r3);
    r1 = (r0) + (0x12800u);
    r1 = (r1) + (0x228u);
    _cfg_wr8(r1, r3);
    _cfg_wr8((r1 + 0x1u), r12);
    _cfg_wr8((r1 + 0x2u), r2);
    _cfg_wr8((r1 + 0x3u), r2);
    _cfg_wr32((r1 + 0x4u), r3);
    r1 = (r0) + (0x12000u);
    r1 = (r1) + (0xa30u);
    _cfg_wr8(r1, r3);
    _cfg_wr8((r1 + 0x1u), r12);
    _cfg_wr8((r1 + 0x2u), r2);
    _cfg_wr8((r1 + 0x3u), r2);
    _cfg_wr32((r1 + 0x4u), r3);
    r1 = (r0) + (0x12800u);
    r1 = (r1) + (0x238u);
    r12 = 0x2u;
    _cfg_wr8(r1, r3);
    _cfg_wr8((r1 + 0x1u), r12);
    _cfg_wr8((r1 + 0x2u), r2);
    _cfg_wr8((r1 + 0x3u), r2);
    _cfg_wr32((r1 + 0x4u), r3);
    r1 = (r0) + (0x10000u);
    r1 = (r1) + (0x2a40u);
    _cfg_wr8(r1, r3);
    _cfg_wr8((r1 + 0x1u), r12);
    _cfg_wr8((r1 + 0x2u), r2);
    _cfg_wr8((r1 + 0x3u), r2);
    _cfg_wr32((r1 + 0x4u), r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00125fd4, 176)
extern "C" u32 AsdGxCommandList_func_00125fd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x14u));
    sp = (sp) - (0xcu);
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00125ff8; }
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r5);
L_00125ff8:;
    r2 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00126078; }
    r0 = _cfg_rd32((r4 + 0x10u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32((sp + 0x8u), r5);
    r3 = _cfg_rd32((r4 + 0xcu));
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = engine_func_001428a0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = 0x4098e0u;
    r1 = 0xd3u;
    r0 = r0;
    r0 = 0x10u;
    r1 = 0x1u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = 0x100u;
    r3 = _cfg_rd32((r4 + 0x18u));
    r2 = 0x0u;
    r0 = r1;
    r0 = engine_func_002bf798(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x18u));
    r2 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32((r4 + 0x14u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32(sp, r2);
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r0 = engine_func_001428a0(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    return battle_func_002bf2b4(r0, r1, r2, r3);
L_00126078:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00137b38, 176)
extern "C" __attribute__((naked)) void engine_func_00137b38() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0098 @ ldr r0, [pc, #0x98]\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe590c000 @ ldr ip, [r0]\n"
        ".inst 0xe35c0000 @ cmp ip, #0\n"
        ".inst 0x03a04000 @ moveq r4, #0\n"
        ".inst 0x0a00001f @ beq #0x137bd0\n"
        ".inst 0xe3a03fd2 @ mov r3, #0x348\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe3a01c01 @ mov r1, #0x100\n"
        ".inst 0xe3a00801 @ mov r0, #0x10000\n"
        ".inst 0xe12fff3c @ blx ip\n"
        ".inst 0xe1b04000 @ movs r4, r0\n"
        ".inst 0x0a000018 @ beq #0x137bd0\n"
        ".inst 0xe3a01fd2 @ mov r1, #0x348\n"
        ".inst 0xeb0633ee @ bl #0x2c4b30\n"
        ".inst 0xe59fc060 @ ldr ip, [pc, #0x60]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xed9f0a17 @ vldr s0, [pc, #0x5c]\n"
        ".inst 0xeddf0a17 @ vldr s1, [pc, #0x5c]\n"
        ".inst 0xe3a03004 @ mov r3, #4\n"
        ".inst 0xe1a01000 @ mov r1, r0\n"
        ".inst 0xe3a0543f @ mov r5, #0x3f000000\n"
        ".inst 0xe0806080 @ add r6, r0, r0, lsl #1\n"
        ".inst 0xe0842200 @ add r2, r4, r0, lsl #4\n"
        ".inst 0xe0847186 @ add r7, r4, r6, lsl #3\n"
        ".inst 0xe2877004 @ add r7, r7, #4\n"
        ".inst 0xe2800001 @ add r0, r0, #1\n"
        ".inst 0xe8871008 @ stm r7, {r3, ip}\n"
        ".inst 0xe3500010 @ cmp r0, #0x10\n"
        ".inst 0xed820a64 @ vstr s0, [r2, #0x190]\n"
        ".inst 0xed820a63 @ vstr s0, [r2, #0x18c]\n"
        ".inst 0xed820a62 @ vstr s0, [r2, #0x188]\n"
        ".inst 0xedc20a65 @ vstr s1, [r2, #0x194]\n"
        ".inst 0xe0842106 @ add r2, r4, r6, lsl #2\n"
        ".inst 0xe582128c @ str r1, [r2, #0x28c]\n"
        ".inst 0xe5825288 @ str r5, [r2, #0x288]\n"
        ".inst 0xe5821290 @ str r1, [r2, #0x290]\n"
        ".inst 0xbaffffef @ blt #0x137b90\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".word 0x0044e330 @ bounded tail data\n"
        ".word 0x00001406 @ bounded tail data\n"
        ".word 0x00000000 @ bounded tail data\n"
        ".word 0x3f800000 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00140060, 176)
extern "C" u32 __h18_lift_00140060(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00140060");
extern "C" u32 __h18_lift_00140060(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x15u));
    sp = (sp) - (0x10u);
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001400e8; }
    r5 = 0x1u;
    _cfg_wr8((r4 + 0x14u), r5);
    r0 = __h18_call_002bb360(r0, r1, r2, r3);
    r0 = __h18_call_0014dab4(r0, r1, r2, r3);
    r2 = _cfg_rd32(r4);
    r0 = (~(0x0u));
    r1 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = 0x0u;
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = r4;
    _cfg_wr8((r4 + 0x4u), r5);
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r5 = r4;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001400dc; }
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    _cfg_wr32(r5, r6);
L_001400dc:;
    r1 = (~(0x0u));
    _cfg_wr32((r4 + 0x10u), r1);
    _cfg_wr8((r4 + 0x15u), r6);
L_001400e8:;
    r0 = r4;
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00140104; }
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    _cfg_wr32(r4, r6);
L_00140104:;
    sp = (sp) + (0x10u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00155a80, 176)
extern "C" u32 __h18_lift_00155a80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155a80");
extern "C" u32 __h18_lift_00155a80(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x0u; }
    if (Z) { goto L_00155b2c; }
L_00155a98:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    r5 = r0;
    if (Z) { goto L_00155b08; }
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = (r1) | (r0); _cfg_logic_f(r2, N, Z);
    if (Z) { _cfg_wr32(r6, r7); }
    if (Z) { _cfg_wr32((r6 + 0x4u), r7); }
    if (Z) { goto L_00155ae0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r1 + 0x18u), r0); }
    if (Z) { _cfg_wr32((r0 + 0x14u), r7); }
    if (Z) { _cfg_wr32(r6, r0); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r0 + 0x14u), r1); }
    if (Z) { _cfg_wr32((r1 + 0x18u), r7); }
    if (Z) { _cfg_wr32((r6 + 0x4u), r1); }
L_00155ae0:;
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155b04; }
L_00155af0:;
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x18u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00155af0; }
L_00155b04:;
    _cfg_wr32((r6 + 0x8u), r1);
L_00155b08:;
    r1 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x8u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r4 = r5; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (!Z) { goto L_00155a98; }
L_00155b2c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00198f1c, 176)
extern "C" u32 __h18_lift_00198f1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00198f1c");
extern "C" u32 __h18_lift_00198f1c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x1u;
    r6 = 0x43dd50u;
    r4 = _cfg_rd32(r6);
    _cfg_wr8((r4 + 0x5f3u), r0);
    r0 = (r4) + (0x660u);
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x660u);
    r0 = __h18_call_0029f248(r0, r1, r2, r3);
    r0 = (r0) + (r5);
    r0 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x700u);
    r5 = _cfg_rd16((r0 + 0x8au));
    r0 = r5;
    r0 = __h18_call_0028f15c(r0, r1, r2, r3);
    r0 = __h18_call_002b6e78(r0, r1, r2, r3);
    r0 = __h18_call_0028f134(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_0029025c(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = (r4) + (0x264u);
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_0028efe0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x5b4u));
    r1 = 0x3u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00198fc4; }
    r0 = 0x9eu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = __h18_call_002906a8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0xcu;
    r2 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r0 + 0x8u), r2);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = (r0 + 0x4u);
    r2 = 0x0u;
    _cfg_wr32((r0 + 0xcu), r2);
L_00198fc4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001fb24c, 176)
extern "C" u32 __h18_lift_001fb24c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001fb24c");
extern "C" u32 __h18_lift_001fb24c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x447e88u;
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x194u));
    r0 = __h18_call_00288990(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x194u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fb27c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001fb27c:;
    r0 = _cfg_rd32(r4);
    r5 = 0x0u;
    _cfg_wr32((r0 + 0x194u), r5);
    r0 = _cfg_rd32((r0 + 0x164u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fb2a0; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x164u), r5);
L_001fb2a0:;
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x174u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fb2bc; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x174u), r5);
L_001fb2bc:;
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x178u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fb2d8; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x178u), r5);
L_001fb2d8:;
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x17cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fb2f4; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x17cu), r5);
L_001fb2f4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010938c, 180)
extern "C" u32 ui_func_0010938c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x0u;
    r0 = func_002c00e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x1u;
    if (!Z) { _cfg_wr8((r4 + 0xf2du), r5); }
    if (!Z) { goto L_00109434; }
    r1 = _cfg_rd8((r4 + 0xf28u));
    r0 = (r4) + (0xf00u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00109434; }
    r1 = _cfg_rd8((r0 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r0 + 0x2du)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00109434; }
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = ui_func_002c3ba8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0x200u;
    _cfg_wr32((r1 + 0x14u), r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r1 + 0x18u), r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0x0u;
    r0 = func_002bfcb4(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xf2au), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = r0;
    r0 = func_002bfc88(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x14u));
    r1 = _cfg_asr32(r1, (_cfg_asr32(r1, 1u)) >= 32u ? 31u : (_cfg_asr32(r1, 1u)));
    _cfg_wr32((r0 + 0x14u), r1);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = _cfg_asr32(r1, (_cfg_asr32(r1, 1u)) >= 32u ? 31u : (_cfg_asr32(r1, 1u)));
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr8((r4 + 0xf2cu), r5);
L_00109434:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00127220, 180)
extern "C" u32 __h18_lift_00127220(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00127220");
extern "C" u32 __h18_lift_00127220(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    r4 = r0;
    r5 = 0x44e650u;
    r0 = 0xcu;
    r3 = 0x2u;
    r2 = _cfg_rd32((r5 + 0x10u));
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x10u), r2);
    r2 = 0x7u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002adb84(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_001272bc; }
    r8 = r4;
    { u32 _a = (sp + 0x8u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    r0 = 0x4d431cu;
    r4 = _cfg_rd32((r5 + 0x10u));
    r0 = __h18_call_002b5d0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012728c; }
    r1 = 0x4209f8u;
    _cfg_wr32(r0, r1);
    { u32 _a = (r0 + 0x8u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    _cfg_wr32((r0 + 0x4u), r4);
L_0012728c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0xd8604659u; }
    if (!Z) { r4 = 0x0u; }
    _cfg_wr32(r8, r0);
    r0 = (r4 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_001272bc; }
    r0 = _cfg_rd32((r5 + 0x10u));
    { u32 _a = (sp + 0x8u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    _cfg_wr32(sp, r0);
    r0 = sp;
    r0 = __h18_call_002adb54(r0, r1, r2, r3);
    r0 = r4;
L_001272bc:;
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001a0f4c, 180)
extern "C" u32 __h18_lift_001a0f4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001a0f4c");
extern "C" u32 __h18_lift_001a0f4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43ded0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_001a0fec; }
    r0 = _cfg_rd32((r5 + 0x2cu));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001a0fb8; }
L_001a0f70:;
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r6 + 0x4u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a0fa8; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r0 = __h18_call_002b756c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a0fa8; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = 0x1u;
    r0 = __h18_call_002b7510(r0, r1, r2, r3);
L_001a0fa8:;
    r0 = _cfg_rd32((r5 + 0x2cu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001a0f70; }
L_001a0fb8:;
    r4 = 0x0u;
L_001a0fbc:;
    r6 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r6 + 0x34u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001a0fe0; }
    r0 = _cfg_rd32((r6 + 0x34u));
    r1 = 0x1u;
    r0 = __h18_call_002b74c4(r0, r1, r2, r3);
L_001a0fe0:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xau, N, Z, C, V);
    if (N != V) { goto L_001a0fbc; }
L_001a0fec:;
    r0 = 0x2u;
    r0 = __h18_call_002c0110(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001db28c, 180)
extern "C" __attribute__((naked)) void ui_func_001db28c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xed2d8b02 @ vpush {d8}\n"
        ".inst 0xe2800028 @ add r0, r0, #0x28\n"
        ".inst 0xed9f8a26 @ vldr s16, [pc, #0x98]\n"
        ".inst 0xeef01a41 @ vmov.f32 s3, s2\n"
        ".inst 0xec800a02 @ vstmia r0, {s0, s1}\n"
        ".inst 0xee200a08 @ vmul.f32 s0, s0, s16\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0xeeb01a60 @ vmov.f32 s2, s1\n"
        ".inst 0x0ddf0a1e @ vldreq s1, [pc, #0x78]\n"
        ".inst 0x1ddf0a1e @ vldrne s1, [pc, #0x78]\n"
        ".inst 0xedc41a0c @ vstr s3, [r4, #0x30]\n"
        ".inst 0xedc40a0d @ vstr s1, [r4, #0x34]\n"
        ".inst 0xe28400a8 @ add r0, r4, #0xa8\n"
        ".inst 0xeb0370d3 @ bl #0x2b761c\n"
        ".inst 0xe3a01001 @ mov r1, #1\n"
        ".inst 0xe28400a8 @ add r0, r4, #0xa8\n"
        ".inst 0xeb038376 @ bl #0x2bc0b4\n"
        ".inst 0xe28410a8 @ add r1, r4, #0xa8\n"
        ".inst 0xe2840f56 @ add r0, r4, #0x158\n"
        ".inst 0xeb0371f0 @ bl #0x2b7aa8\n"
        ".inst 0xed940a0a @ vldr s0, [r4, #0x28]\n"
        ".inst 0xe284102c @ add r1, r4, #0x2c\n"
        ".inst 0xedd40a0d @ vldr s1, [r4, #0x34]\n"
        ".inst 0xee200a08 @ vmul.f32 s0, s0, s16\n"
        ".inst 0xec911a02 @ vldmia r1, {s2, s3}\n"
        ".inst 0xe28400e8 @ add r0, r4, #0xe8\n"
        ".inst 0xeb0370c6 @ bl #0x2b761c\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe28400e8 @ add r0, r4, #0xe8\n"
        ".inst 0xeb038369 @ bl #0x2bc0b4\n"
        ".inst 0xe5d40000 @ ldrb r0, [r4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000004 @ beq #0x1db32c\n"
        ".inst 0xecbd8b02 @ vpop {d8}\n"
        ".inst 0xe28410e8 @ add r1, r4, #0xe8\n"
        ".inst 0xe2840e4a @ add r0, r4, #0x4a0\n"
        ".inst 0xe8bd4010 @ pop {r4, lr}\n"
        ".inst 0xea037095 @ b #0x2b7584\n"
        ".inst 0xecbd8b02 @ vpop {d8}\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x3fd55555 @ bounded tail data\n"
        ".word 0x3faaaaab @ bounded tail data\n"
        ".word 0x3c8efa35 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0011d4ac, 184)
extern "C" u32 __h18_lift_0011d4ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d4ac");
extern "C" u32 __h18_lift_0011d4ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x34u);
    r4 = r0;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_00147cf8(r0, r1, r2, r3);
    r5 = 0x44e3b0u;
    r0 = r4;
    { u32 _a = (r5 + 0x90u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00147d5c(r0, r1, r2, r3);
    r0 = 0x4c642cu;
    r1 = _cfg_rd32((sp + 0x18u));
    r3 = (sp) + (0x10u);
    _cfg_wr32((r0 + 0x10u), r1);
    r1 = _cfg_rd32((sp + 0x28u));
    _cfg_wr32((r0 + 0x1cu), r1);
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    _cfg_wr8((r0 + 0x4u), r1);
    r0 = 0x4c642cu;
    r0 = __h18_call_0014809c(r0, r1, r2, r3);
    r5 = (r5) + (0x90u);
    lr = (sp) + (0x8u);
    { u32 _b = r5;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r2 = 0x4c642cu;
    r1 = 0x10u;
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = 0x44e368u;
    r3 = _cfg_rd32(r3);
    _cfg_wr32(sp, r3);
    r3 = 0x20u;
    r0 = __h18_call_002b5820(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_00147ee8(r0, r1, r2, r3);
    r0 = 0x4c642cu;
    r1 = 0x20u;
    r0 = __h18_call_001481e4(r0, r1, r2, r3);
    sp = (sp) + (0x34u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001500a0, 184)
extern "C" u32 func_001500a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r5 = r0;
    if (Z) { r1 = 0x1u; }
    r0 = (r1) + (0x3u);
    r8 = (r0) & ~(0x3u);
    r6 = r2;
    r0 = r5;
    r0 = r0;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (N != V) { goto L_0015010c; }
    r1 = _cfg_rd32((r5 + 0x28u));
    r3 = (r6) - (0x1u);
    r2 = (r1) + (r6);
    r2 = (r2) - (0x1u);
    r7 = (r2) & ~(r3);
    r2 = _cfg_rd32((r5 + 0x2cu));
    r6 = (r7) + (r8);
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (!C) { goto L_0015012c; }
    r2 = (r6) - (r1);
    r0 = r5;
    r0 = func_00153a14(r0, r1, r2, r3);
    r0 = r7;
    _cfg_wr32((r5 + 0x28u), r6);
    goto L_0015012c;
L_0015010c:;
    r3 = _cfg_rd32((r5 + 0x2cu));
    r2 = (0x0u) - (r6);
    r2 = (r2) - (0x1u);
    r1 = (r3) - (r8);
    r4 = (r1) & ~(r2);
    r1 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!C || Z) { goto L_00150134; }
L_0015012c:;
    r4 = r0;
    goto L_00150148;
L_00150134:;
    r2 = (r3) - (r4);
    r1 = r4;
    r0 = r5;
    r0 = func_00153a14(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x2cu), r4);
L_00150148:;
    r0 = r5;
    r0 = r0;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010527c, 188)
extern "C" u32 __h18_lift_0010527c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0010527c");
extern "C" u32 __h18_lift_0010527c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r6 = 0x4e39e0u;
    r7 = 0x402u;
    r0 = (r6) + (0x1bcu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + (0x1u);
    r0 = (r1) - (r0);
    r5 = (r0) - (0x1u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001052bc; }
L_001052a8:;
    r0 = r7;
    r0 = __h18_call_00113150(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001052a8; }
L_001052bc:;
    /* nop/hint */
    r0 = __h18_call_0010aec8(r0, r1, r2, r3);
    r0 = r7;
    /* nop/hint */
    r0 = __h18_call_00113150(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r6 + 0x1bcu), r0);
    r0 = _cfg_rd32((r6 + 0x1ccu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0010530c; }
    r2 = (r6) + (0x1c8u);
    r1 = (~(0x0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    if (Z) { r0 = 0x700u; }
    if (Z) { goto L_00105308; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x702u; }
    if (!Z) { goto L_0010530c; }
L_00105308:;
    r0 = __h18_call_001130bc(r0, r1, r2, r3);
L_0010530c:;
    r0 = 0x4e39e0u;
    r0 = _cfg_rd8((r0 + 0x1d0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00105328; }
    r0 = __h18_call_0011d020(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r6 + 0x1d0u), r0);
L_00105328:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011c184, 188)
extern "C" u32 __h18_lift_0011c184(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011c184");
extern "C" u32 __h18_lift_0011c184(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r12 = r5;
    r6 = r5;
    r10 = r5;
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r7 = 0xd7b634dbu;
    r3 = 0x431bde82u;
    r8 = _cfg_asr32(r4, 31u);
    { u64 _p = (static_cast<u64>(r2) * static_cast<u64>(r7)); lr = static_cast<u32>(_p); r11 = static_cast<u32>(_p >> 32); }
    r11 = r11 + (r5 * r7);
    lr = r11 + (r2 * r10);
    _cfg_wr32(sp, lr);
    { u64 _p = (static_cast<u64>(r4) * static_cast<u64>(r7)); r11 = static_cast<u32>(_p); lr = static_cast<u32>(_p >> 32); }
    r1 = _cfg_rd32((r1 + 0x4u));
    r7 = lr + (r8 * r7);
    lr = _cfg_rd32(sp);
    r10 = r7 + (r4 * r5);
    r7 = _cfg_add_f(r11, lr, N, Z, C, V);
    r9 = (r10) + (r5) + (C ? 1u : 0u);
    { u64 _p = (static_cast<u64>(r2) * static_cast<u64>(r3)); r10 = static_cast<u32>(_p); r11 = static_cast<u32>(_p >> 32); }
    r5 = r11 + (r5 * r3);
    r2 = r5 + (r2 * r12);
    { u64 _p = (static_cast<u64>(r4) * static_cast<u64>(r3)); r5 = static_cast<u32>(_p); r11 = static_cast<u32>(_p >> 32); }
    r3 = r11 + (r8 * r3);
    r12 = r3 + (r4 * r12);
    r4 = _cfg_add_f(r10, r7, N, Z, C, V);
    r2 = (r2) + (r6) + (C ? 1u : 0u);
    r4 = _cfg_asr32(r2, 31u);
    r2 = _cfg_add_f(r2, r9, N, Z, C, V);
    r3 = (r4) + (_cfg_asr32(r9, 31u)) + (C ? 1u : 0u);
    r2 = _cfg_add_f(r2, r5, N, Z, C, V);
    r3 = (r3) + (r12) + (C ? 1u : 0u);
    r5 = (r2 >> 18u);
    r4 = (r3 << 14u);
    r2 = _cfg_asr32(r3, 18u);
    r3 = (r1 >> 31u);
    r1 = (r5) | (r4);
    r1 = _cfg_add_f(r1, r3, N, Z, C, V);
    { u32 _b = r0;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = (r2) + (0x0u) + (C ? 1u : 0u);
    r1 = _cfg_add_f(r1, r3, N, Z, C, V);
    r2 = (r2) + (r12) + (C ? 1u : 0u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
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

// DECOMP_FUNC(0x001401cc, 188)
extern "C" u32 ui_func_001401cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r1;
    r0 = func_0014bf04(r0, r1, r2, r3);
    r1 = 0x4217e8u;
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0xf4u);
    r0 = ui_func_0014c8cc(r0, r1, r2, r3);
    r0 = (r0) - (0xf4u);
    _cfg_wr32((r0 + 0x258u), r4);
    r0 = (r0 + 0x258u);
    r0 = (r0) + (0x10u);
    r0 = engine_func_002a7ebc(r0, r1, r2, r3);
    r1 = 0x4217d4u;
    r4 = 0x0u;
    r2 = (~(0x0u));
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x1cu), r4);
    _cfg_wr32((r0 + 0x20u), r4);
    _cfg_wr32((r0 + 0x24u), r4);
    _cfg_wr32((r0 + 0x34u), r2);
    _cfg_wr32((r0 + 0x28u), r4);
    _cfg_wr32((r0 + 0x38u), r4);
    r0 = (r0 + 0x38u);
    r1 = 0x14c158u;
    r3 = 0x4u;
    r2 = 0x8u;
    r0 = (r0) + (0x4u);
    r0 = ui_func_002c5f58(r0, r1, r2, r3);
    r0 = (r0) + (0x20u);
    r0 = func_0014c368(r0, r1, r2, r3);
    r0 = (r0) - (0x2c4u);
    _cfg_wr32((r0 + 0x528u), r4);
    _cfg_wr8((r0 + 0x555u), r4);
    _cfg_wr32((r0 + 0x52cu), r4);
    _cfg_wr32((r0 + 0x530u), r4);
    _cfg_wr32((r0 + 0x540u), r4);
    _cfg_wr8((r0 + 0x550u), r4);
    _cfg_wr32((r0 + 0x534u), r4);
    _cfg_wr32((r0 + 0x544u), r4);
    _cfg_wr8((r0 + 0x551u), r4);
    _cfg_wr32((r0 + 0x538u), r4);
    _cfg_wr32((r0 + 0x548u), r4);
    _cfg_wr8((r0 + 0x552u), r4);
    _cfg_wr32((r0 + 0x53cu), r4);
    _cfg_wr32((r0 + 0x54cu), r4);
    _cfg_wr8((r0 + 0x553u), r4);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00147fe0, 188)
extern "C" u32 __h18_lift_00147fe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00147fe0");
extern "C" u32 __h18_lift_00147fe0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r5 = 0x1u;
    r0 = 0x465630u;
    r6 = 0x4e5290u;
    _cfg_wr8(r0, r5);
    r0 = _cfg_rd32(r6);
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x18" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r4 = 0x46563cu;
    r0 = (~(0x0u));
    r1 = r0;
    r3 = 0x0u;
    r2 = _cfg_rd32(r4);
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
    r0 = 0x46563cu;
    _cfg_wr8((r4 + 0x4u), r5);
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r5 = 0x46563cu;
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00148060; }
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    _cfg_wr32(r5, r7);
L_00148060:;
    r4 = 0x0u;
L_00148064:;
    r5 = (r6) + ((r4 << 2u));
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014807c; }
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    _cfg_wr32(r5, r7);
L_0014807c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00148064; }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0010a3e8, 192)
extern "C" u32 ui_func_0010a3e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x0u;
    r0 = func_002c00e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x1u;
    if (!Z) { _cfg_wr8((r4 + 0xf65u), r5); }
    if (!Z) { goto L_0010a49c; }
    r1 = _cfg_rd8((r4 + 0xf60u));
    r0 = (r4) + (0xf00u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010a49c; }
    r1 = _cfg_rd8((r0 + 0x64u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010a49c; }
    r1 = _cfg_rd8((r0 + 0x65u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r0 + 0x99u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0010a49c; }
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = ui_func_002c3ba8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0x200u;
    _cfg_wr32((r1 + 0x14u), r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r1 + 0x18u), r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = 0x0u;
    r0 = func_002bfcb4(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xf62u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = r0;
    r0 = func_002bfc88(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x14u));
    r1 = _cfg_asr32(r1, (_cfg_asr32(r1, 1u)) >= 32u ? 31u : (_cfg_asr32(r1, 1u)));
    _cfg_wr32((r0 + 0x14u), r1);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x18u));
    r1 = _cfg_asr32(r1, (_cfg_asr32(r1, 1u)) >= 32u ? 31u : (_cfg_asr32(r1, 1u)));
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr8((r4 + 0xf64u), r5);
L_0010a49c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012d444, 192)
extern "C" u32 __h18_lift_0012d444(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012d444");
extern "C" u32 __h18_lift_0012d444(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = r2;
    if (Z) { goto L_0012d464; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x800000u), N, Z);
    if (!Z) { r5 = r0; }
    if (!Z) { goto L_0012d468; }
L_0012d464:;
    r5 = 0x0u;
L_0012d468:;
    r0 = _cfg_rd32(r4);
    r2 = 0x4u;
    r1 = 0x3cu;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012d4e8; }
    r1 = 0x421218u;
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r5);
    }
    _cfg_wr32((r0 + 0xcu), r2);
    _cfg_wr32((r0 + 0x10u), r2);
    _cfg_wr32((r0 + 0x14u), r2);
    r3 = _cfg_rd32((r0 + 0x18u));
    _cfg_wr32((r0 + 0x1cu), r2);
    r3 = (r3) & (0xc0000000u);
    r3 = (r3) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0x18u), r3);
    _cfg_wr32((r0 + 0x20u), r2);
    _cfg_wr32((r0 + 0x24u), r2);
    r3 = _cfg_rd32((r0 + 0x28u));
    _cfg_wr32((r0 + 0x2cu), r2);
    r3 = (r3) & (0xc0000000u);
    r3 = (r3) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0x28u), r3);
    _cfg_wr32((r0 + 0x30u), r2);
    _cfg_wr32((r0 + 0x34u), r2);
    r2 = _cfg_rd32((r0 + 0x38u));
    r2 = (r2) & (0xc0000000u);
    r2 = (r2) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0x38u), r2);
L_0012d4e8:;
    r6 = r0;
    r2 = r5;
    r1 = r4;
    r0 = __h18_call_0013e658(r0, r1, r2, r3);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001404ac, 192)
extern "C" u32 engine_func_001404ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[284];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 284));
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
    r8 = r1;
    r5 = r0;
    r1 = (~(0x0u));
    r4 = _cfg_rd32((sp + 0x34u));
    r0 = 0x0u;
    _cfg_wr32((sp + 0x4u), r1);
    r9 = r2;
    _cfg_wr8((sp + 0xcu), r0);
    r6 = _cfg_rd32((sp + 0x30u));
    r0 = _cfg_rd32((r5 + 0x4u));
    r7 = r3;
    r2 = (sp) + (0x4u);
    r1 = r8;
    r0 = engine_func_00152298(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00140564; }
    r0 = _cfg_rd8((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00140524; }
    r3 = r7;
    r2 = r9;
    r1 = r8;
    r0 = r5;
    _cfg_wr32(sp, r4);
    r0 = engine_func_0014c168(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00140564; }
    goto L_00140560;
L_00140524:;
    _cfg_logic_f((r6) & (0x8u), N, Z);
    r1 = r8;
    if (Z) { goto L_00140560; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = engine_func_002aca0c(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r0;
    _cfg_wr32(sp, r2);
    r3 = r4;
    r2 = r7;
    r0 = r5;
    r0 = engine_func_002ac8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00140564; }
L_00140560:;
    r0 = 0x1u;
L_00140564:;
    sp = (sp) + (0x14u);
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

// DECOMP_FUNC(0x0015c454, 192)
extern "C" __attribute__((naked)) void func_0015c454() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4ff7 @ push {r0, r1, r2, r4, r5, r6, r7, r8, sb, sl, fp, lr}\n"
        ".inst 0xe20270ff @ and r7, r2, #0xff\n"
        ".inst 0xed2d8b02 @ vpush {d8}\n"
        ".inst 0xe24dd008 @ sub sp, sp, #8\n"
        ".inst 0xef000028 @ svc #0x28\n"
        ".inst 0xe59f209c @ ldr r2, [pc, #0x9c]\n"
        ".inst 0xe1a08000 @ mov r8, r0\n"
        ".inst 0xe59f0094 @ ldr r0, [pc, #0x94]\n"
        ".inst 0xe1a09001 @ mov sb, r1\n"
        ".inst 0xe0871087 @ add r1, r7, r7, lsl #1\n"
        ".inst 0xe5d25001 @ ldrb r5, [r2, #1]\n"
        ".inst 0xe0800101 @ add r0, r0, r1, lsl #2\n"
        ".inst 0xe2806064 @ add r6, r0, #0x64\n"
        ".inst 0xe5b04068 @ ldr r4, [r0, #0x68]!\n"
        ".inst 0xe3550002 @ cmp r5, #2\n"
        ".inst 0x13a0a002 @ movne sl, #2\n"
        ".inst 0x03a0a004 @ moveq sl, #4\n"
        ".inst 0xe1540000 @ cmp r4, r0\n"
        ".inst 0x1d9f8a1b @ vldrne s16, [pc, #0x6c]\n"
        ".inst 0x13a0b002 @ movne fp, #2\n"
        ".inst 0x0a00000c @ beq #0x15c4dc\n"
        ".inst 0xe58d5004 @ str r5, [sp, #4]\n"
        ".inst 0xe58db000 @ str fp, [sp]\n"
        ".inst 0xe5141004 @ ldr r1, [r4, #-4]\n"
        ".inst 0xeeb00a48 @ vmov.f32 s0, s16\n"
        ".inst 0xe2440004 @ sub r0, r4, #4\n"
        ".inst 0xe591c010 @ ldr ip, [r1, #0x10]\n"
        ".inst 0xe1a0100a @ mov r1, sl\n"
        ".inst 0xe1cd21d0 @ ldrd r2, r3, [sp, #0x10]\n"
        ".inst 0xe12fff3c @ blx ip\n"
        ".inst 0xe5944000 @ ldr r4, [r4]\n"
        ".inst 0xe2860004 @ add r0, r6, #4\n"
        ".inst 0xe1540000 @ cmp r4, r0\n"
        ".inst 0x1afffff2 @ bne #0x15c4a8\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xef000028 @ svc #0x28\n"
        ".inst 0xe0502008 @ subs r2, r0, r8\n"
        ".inst 0xe0c10009 @ sbc r0, r1, sb\n"
        ".inst 0xe59f1018 @ ldr r1, [pc, #0x18]\n"
        ".inst 0xe0811187 @ add r1, r1, r7, lsl #3\n"
        ".inst 0xe5a12290 @ str r2, [r1, #0x290]!\n"
        ".inst 0xe5810004 @ str r0, [r1, #4]\n"
        ".inst 0xe28dd008 @ add sp, sp, #8\n"
        ".inst 0xecbd8b02 @ vpop {d8}\n"
        ".inst 0xe28dd00c @ add sp, sp, #0xc\n"
        ".inst 0xe8bd8ff0 @ pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}\n"
        ".word 0x004ea168 @ bounded tail data\n"
        ".word 0x46ffb000 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0016e328, 192)
extern "C" __attribute__((naked)) void func_0016e328() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d5c00 @ push {sl, fp, ip, lr}\n"
        ".inst 0xe28fe080 @ add lr, pc, #0x80\n"
        ".inst 0xe28ee038 @ add lr, lr, #0x38\n"
        ".inst 0xe24f6fc9 @ sub r6, pc, #0x324\n"
        ".inst 0xe796710c @ ldr r7, [r6, ip, lsl #2]\n"
        ".inst 0xe086f007 @ add pc, r6, r7\n"
        ".inst 0xe92d5000 @ push {ip, lr}\n"
        ".inst 0xe28cc00a @ add ip, ip, #0xa\n"
        ".inst 0xe1a0800a @ mov r8, sl\n"
        ".inst 0xeb000039 @ bl #0x16e438\n"
        ".inst 0xe24f4f59 @ sub r4, pc, #0x164\n"
        ".inst 0xe7d44006 @ ldrb r4, [r4, r6]\n"
        ".inst 0xe1a0a008 @ mov sl, r8\n"
        ".inst 0xe52d4004 @ str r4, [sp, #-4]!\n"
        ".inst 0xe3140001 @ tst r4, #1\n"
        ".inst 0xe28fe00c @ add lr, pc, #0xc\n"
        ".inst 0x1affffee @ bne #0x16e328\n"
        ".inst 0xe24f6fd7 @ sub r6, pc, #0x35c\n"
        ".inst 0xe796710c @ ldr r7, [r6, ip, lsl #2]\n"
        ".inst 0xe086f007 @ add pc, r6, r7\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xe59d4000 @ ldr r4, [sp]\n"
        ".inst 0xe3140002 @ tst r4, #2\n"
        ".inst 0xe28fe00c @ add lr, pc, #0xc\n"
        ".inst 0x1affffe6 @ bne #0x16e328\n"
        ".inst 0xe24f6fdf @ sub r6, pc, #0x37c\n"
        ".inst 0xe796710c @ ldr r7, [r6, ip, lsl #2]\n"
        ".inst 0xe086f007 @ add pc, r6, r7\n"
        ".inst 0xe28bba01 @ add fp, fp, #0x1000\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe59d4000 @ ldr r4, [sp]\n"
        ".inst 0xe3140004 @ tst r4, #4\n"
        ".inst 0xe28fe00c @ add lr, pc, #0xc\n"
        ".inst 0x1affffdd @ bne #0x16e328\n"
        ".inst 0xe24f6e3a @ sub r6, pc, #0x3a0\n"
        ".inst 0xe796710c @ ldr r7, [r6, ip, lsl #2]\n"
        ".inst 0xe086f007 @ add pc, r6, r7\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xe49d4004 @ pop {r4}\n"
        ".inst 0xe3140008 @ tst r4, #8\n"
        ".inst 0xe28fe00c @ add lr, pc, #0xc\n"
        ".inst 0x1affffd5 @ bne #0x16e328\n"
        ".inst 0xe24f6d0f @ sub r6, pc, #0x3c0\n"
        ".inst 0xe796710c @ ldr r7, [r6, ip, lsl #2]\n"
        ".inst 0xe086f007 @ add pc, r6, r7\n"
        ".inst 0xe24bba01 @ sub fp, fp, #0x1000\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe8bd9000 @ pop {ip, pc}\n"
    );
}

// DECOMP_FUNC(0x00174928, 192)
extern "C" __attribute__((naked)) void func_00174928() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d5c00 @ push {sl, fp, ip, lr}\n"
        ".inst 0xe28fe080 @ add lr, pc, #0x80\n"
        ".inst 0xe28ee038 @ add lr, lr, #0x38\n"
        ".inst 0xe24f6fc9 @ sub r6, pc, #0x324\n"
        ".inst 0xe796710c @ ldr r7, [r6, ip, lsl #2]\n"
        ".inst 0xe086f007 @ add pc, r6, r7\n"
        ".inst 0xe92d5000 @ push {ip, lr}\n"
        ".inst 0xe28cc00a @ add ip, ip, #0xa\n"
        ".inst 0xe1a0800a @ mov r8, sl\n"
        ".inst 0xeb000039 @ bl #0x174a38\n"
        ".inst 0xe24f4f59 @ sub r4, pc, #0x164\n"
        ".inst 0xe7d44006 @ ldrb r4, [r4, r6]\n"
        ".inst 0xe1a0a008 @ mov sl, r8\n"
        ".inst 0xe52d4004 @ str r4, [sp, #-4]!\n"
        ".inst 0xe3140001 @ tst r4, #1\n"
        ".inst 0xe28fe00c @ add lr, pc, #0xc\n"
        ".inst 0x1affffee @ bne #0x174928\n"
        ".inst 0xe24f6fd7 @ sub r6, pc, #0x35c\n"
        ".inst 0xe796710c @ ldr r7, [r6, ip, lsl #2]\n"
        ".inst 0xe086f007 @ add pc, r6, r7\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xe59d4000 @ ldr r4, [sp]\n"
        ".inst 0xe3140002 @ tst r4, #2\n"
        ".inst 0xe28fe00c @ add lr, pc, #0xc\n"
        ".inst 0x1affffe6 @ bne #0x174928\n"
        ".inst 0xe24f6fdf @ sub r6, pc, #0x37c\n"
        ".inst 0xe796710c @ ldr r7, [r6, ip, lsl #2]\n"
        ".inst 0xe086f007 @ add pc, r6, r7\n"
        ".inst 0xe28bbb01 @ add fp, fp, #0x400\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe59d4000 @ ldr r4, [sp]\n"
        ".inst 0xe3140004 @ tst r4, #4\n"
        ".inst 0xe28fe00c @ add lr, pc, #0xc\n"
        ".inst 0x1affffdd @ bne #0x174928\n"
        ".inst 0xe24f6e3a @ sub r6, pc, #0x3a0\n"
        ".inst 0xe796710c @ ldr r7, [r6, ip, lsl #2]\n"
        ".inst 0xe086f007 @ add pc, r6, r7\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xe49d4004 @ pop {r4}\n"
        ".inst 0xe3140008 @ tst r4, #8\n"
        ".inst 0xe28fe00c @ add lr, pc, #0xc\n"
        ".inst 0x1affffd5 @ bne #0x174928\n"
        ".inst 0xe24f6d0f @ sub r6, pc, #0x3c0\n"
        ".inst 0xe796710c @ ldr r7, [r6, ip, lsl #2]\n"
        ".inst 0xe086f007 @ add pc, r6, r7\n"
        ".inst 0xe24bbb01 @ sub fp, fp, #0x400\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe8bd9000 @ pop {ip, pc}\n"
    );
}

// DECOMP_FUNC(0x0017af28, 192)
extern "C" __attribute__((naked)) void func_0017af28() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d5c00 @ push {sl, fp, ip, lr}\n"
        ".inst 0xe28fe080 @ add lr, pc, #0x80\n"
        ".inst 0xe28ee038 @ add lr, lr, #0x38\n"
        ".inst 0xe24f6fc9 @ sub r6, pc, #0x324\n"
        ".inst 0xe796710c @ ldr r7, [r6, ip, lsl #2]\n"
        ".inst 0xe086f007 @ add pc, r6, r7\n"
        ".inst 0xe92d5000 @ push {ip, lr}\n"
        ".inst 0xe28cc00a @ add ip, ip, #0xa\n"
        ".inst 0xe1a0800a @ mov r8, sl\n"
        ".inst 0xeb000039 @ bl #0x17b038\n"
        ".inst 0xe24f4f59 @ sub r4, pc, #0x164\n"
        ".inst 0xe7d44006 @ ldrb r4, [r4, r6]\n"
        ".inst 0xe1a0a008 @ mov sl, r8\n"
        ".inst 0xe52d4004 @ str r4, [sp, #-4]!\n"
        ".inst 0xe3140001 @ tst r4, #1\n"
        ".inst 0xe28fe00c @ add lr, pc, #0xc\n"
        ".inst 0x1affffee @ bne #0x17af28\n"
        ".inst 0xe24f6fd7 @ sub r6, pc, #0x35c\n"
        ".inst 0xe796710c @ ldr r7, [r6, ip, lsl #2]\n"
        ".inst 0xe086f007 @ add pc, r6, r7\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xe59d4000 @ ldr r4, [sp]\n"
        ".inst 0xe3140002 @ tst r4, #2\n"
        ".inst 0xe28fe00c @ add lr, pc, #0xc\n"
        ".inst 0x1affffe6 @ bne #0x17af28\n"
        ".inst 0xe24f6fdf @ sub r6, pc, #0x37c\n"
        ".inst 0xe796710c @ ldr r7, [r6, ip, lsl #2]\n"
        ".inst 0xe086f007 @ add pc, r6, r7\n"
        ".inst 0xe28bbb02 @ add fp, fp, #0x800\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe59d4000 @ ldr r4, [sp]\n"
        ".inst 0xe3140004 @ tst r4, #4\n"
        ".inst 0xe28fe00c @ add lr, pc, #0xc\n"
        ".inst 0x1affffdd @ bne #0x17af28\n"
        ".inst 0xe24f6e3a @ sub r6, pc, #0x3a0\n"
        ".inst 0xe796710c @ ldr r7, [r6, ip, lsl #2]\n"
        ".inst 0xe086f007 @ add pc, r6, r7\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xe49d4004 @ pop {r4}\n"
        ".inst 0xe3140008 @ tst r4, #8\n"
        ".inst 0xe28fe00c @ add lr, pc, #0xc\n"
        ".inst 0x1affffd5 @ bne #0x17af28\n"
        ".inst 0xe24f6d0f @ sub r6, pc, #0x3c0\n"
        ".inst 0xe796710c @ ldr r7, [r6, ip, lsl #2]\n"
        ".inst 0xe086f007 @ add pc, r6, r7\n"
        ".inst 0xe24bbb02 @ sub fp, fp, #0x800\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe8bd9000 @ pop {ip, pc}\n"
    );
}

// DECOMP_FUNC(0x0011c404, 196)
extern "C" u32 __h18_lift_0011c404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011c404");
extern "C" u32 __h18_lift_0011c404(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x1cu);
    r4 = r0;
    r0 = (~(0x0u));
    r5 = r1;
    r1 = r0;
    { u32 _a = (sp + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32(r4);
    r2 = (sp) + (0xcu);
    r3 = (sp) + (0x10u);
    _cfg_wr32((sp + 0x4u), r2);
    _cfg_wr32(sp, r3);
    r0 = _cfg_rd32((r0 + 0x4u));
    r3 = (sp) + (0x8u);
    r2 = 0x1u;
    r1 = r5;
    r0 = __h18_call_0013bd80(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_0011c4c0; }
    r3 = _cfg_rd16s((r4 + 0x6u));
    r2 = _cfg_rd16s((r4 + 0x4u));
    r1 = _cfg_rd16s((r4 + 0x8u));
    r0 = _cfg_rd16s(r5);
    r0 = __h18_call_00139f84(r0, r1, r2, r3);
    _cfg_wr16(r5, r0);
    _cfg_wr16((r4 + 0x8u), r0);
    r3 = _cfg_rd16s((r4 + 0x6u));
    r2 = _cfg_rd16s((r4 + 0x4u));
    r1 = _cfg_rd16s((r4 + 0xau));
    r0 = _cfg_rd16s((r5 + 0x2u));
    r0 = __h18_call_00139f84(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x2u), r0);
    _cfg_wr16((r4 + 0xau), r0);
    r3 = _cfg_rd16s((r4 + 0x6u));
    r2 = _cfg_rd16s((r4 + 0x4u));
    r1 = _cfg_rd16s((r4 + 0xcu));
    r0 = _cfg_rd16s((r5 + 0x4u));
    r0 = __h18_call_00139f84(r0, r1, r2, r3);
    _cfg_wr16((r5 + 0x4u), r0);
    _cfg_wr16((r4 + 0xcu), r0);
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_001289d8(r0, r1, r2, r3);
    r0 = 0x1u;
L_0011c4c0:;
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00124b84, 196)
extern "C" u32 __h18_lift_00124b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00124b84");
extern "C" u32 __h18_lift_00124b84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = r1;
    s[2] = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r3 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[4] = s[0];
    s[17] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    r0 = _cfg_rd32((r0 + 0x54u));
    s[0] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    s[16] = s[0];
    if (!Z) { r0 = _cfg_rd8((r3 + 0x5cu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00124c34; }
    _cfg_vcmp_f(s[4], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00124bf4; }
    r0 = s[4];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z) { r0 = 0xffu; }
    if (Z) { goto L_00124bf4; }
    s[2] = 0x437f0000u;
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    s[2] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = s[2];
    r0 = (r0) & (0xffu);
L_00124bf4:;
    r1 = 0x464d48u;
    s[18] = s[0];
    s[0] = s[17];
    s[3] = _cfg_rd32((r3 + 0x58u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r2 = (r3) + (0x5cu);
    s[2] = s[18];
    r1 = (r1) | (r0);
    r0 = _cfg_rd32((r3 + 0x50u));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[17]));
    _cfg_vcmp_f(s[0], s[18], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[16] = s[0]; }
    s[0] = s[16];
L_00124c34:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00131350, 196)
extern "C" __attribute__((naked)) void func_00131350() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe3a06000 @ mov r6, #0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe24dd008 @ sub sp, sp, #8\n"
        ".inst 0xe1a07002 @ mov r7, r2\n"
        ".inst 0xe1a04006 @ mov r4, r6\n"
        ".inst 0xe5900010 @ ldr r0, [r0, #0x10]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xc3a08000 @ movgt r8, #0\n"
        ".inst 0xda000022 @ ble #0x131408\n"
        ".inst 0xe5950000 @ ldr r0, [r5]\n"
        ".inst 0xe5b01014 @ ldr r1, [r0, #0x14]!\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x10800001 @ addne r0, r0, r1\n"
        ".inst 0x01a00008 @ moveq r0, r8\n"
        ".inst 0xe7b01104 @ ldr r1, [r0, r4, lsl #2]!\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x10800001 @ addne r0, r0, r1\n"
        ".inst 0x01a00008 @ moveq r0, r8\n"
        ".inst 0xe5b0101c @ ldr r1, [r0, #0x1c]!\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x10800001 @ addne r0, r0, r1\n"
        ".inst 0x01a00008 @ moveq r0, r8\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a00000e @ bne #0x1313f4\n"
        ".inst 0xe5950000 @ ldr r0, [r5]\n"
        ".inst 0xe1a02007 @ mov r2, r7\n"
        ".inst 0xe5b01014 @ ldr r1, [r0, #0x14]!\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x10800001 @ addne r0, r0, r1\n"
        ".inst 0x01a00008 @ moveq r0, r8\n"
        ".inst 0xe7b01104 @ ldr r1, [r0, r4, lsl #2]!\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x10811000 @ addne r1, r1, r0\n"
        ".inst 0x01a01008 @ moveq r1, r8\n"
        ".inst 0xe1a0000d @ mov r0, sp\n"
        ".inst 0xeb003913 @ bl #0x13f838\n"
        ".inst 0xe5dd0004 @ ldrb r0, [sp, #4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x03866106 @ orreq r6, r6, #0x80000001\n"
        ".inst 0xe5950000 @ ldr r0, [r5]\n"
        ".inst 0xe2844001 @ add r4, r4, #1\n"
        ".inst 0xe5900010 @ ldr r0, [r0, #0x10]\n"
        ".inst 0xe1500004 @ cmp r0, r4\n"
        ".inst 0xcaffffdc @ bgt #0x13137c\n"
        ".inst 0xe28dd008 @ add sp, sp, #8\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
    );
}

extern "C" u32 __h18_call_002bb5b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb5b4"); // 0x002bb5b4
// DECOMP_FUNC(0x001563b8, 196)
extern "C" u32 __h18_lift_001563b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001563b8");
extern "C" u32 __h18_lift_001563b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r4 = r2;
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00156474; }
    r0 = 0x131au;
    r3 = 0x4u;
    r0 = _cfg_rd16((r0 + r5));
    r0 = (r0) & (0x1u);
    r0 = (r0) + ((r0 << 1u));
    r0 = (r5) + ((r0 << 5u));
    r0 = (r0) + ((r6 << 2u));
    r0 = (r0) + (0x1000u);
    r12 = _cfg_rd32((r0 + 0xb0u));
    r0 = (r4) - (0x2u);
    r2 = (r12) + (0x4u);
    r1 = (r12) + (0x2u);
L_00156404:;
    lr = _cfg_rd16((r0 + 0x2u));
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    _cfg_wr16((r1 + 0x2u), lr);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); lr = _cfg_rd16(_a); r0 = _wb; }
    _cfg_wr16((r1 + 0x4u), lr);
    r1 = (r1 + 0x4u);
    if (!Z) { goto L_00156404; }
    r0 = (r4) + (0xeu);
    r1 = (r2) + (0xeu);
    r3 = 0x4u;
L_00156428:;
    lr = _cfg_rd16((r0 + 0x2u));
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    _cfg_wr16((r1 + 0x2u), lr);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); lr = _cfg_rd16(_a); r0 = _wb; }
    _cfg_wr16((r1 + 0x4u), lr);
    r1 = (r1 + 0x4u);
    if (!Z) { goto L_00156428; }
    r1 = (r2) + (0x1eu);
    r0 = (r4) + (0x1eu);
    r2 = 0x4u;
L_0015644c:;
    r3 = _cfg_rd16((r0 + 0x2u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr16((r1 + 0x2u), r3);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r3 = _cfg_rd16(_a); r0 = _wb; }
    _cfg_wr16((r1 + 0x4u), r3);
    r1 = (r1 + 0x4u);
    if (!Z) { goto L_0015644c; }
    r0 = _cfg_rd32(r12);
    r0 = (r0) | (0xe000000u);
    _cfg_wr32(r12, r0);
    r0 = 0x1u;
L_00156474:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x001a9e68, 196)
extern "C" u32 __h18_lift_001a9e68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001a9e68");
extern "C" u32 __h18_lift_001a9e68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    s[1] = 0x3c8efa35u;
    r0 = (r1) + (0x4u);
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    sp = (sp) - (0xcu);
    s[2] = _cfg_rd32(r1);
    s[5] = 0x0u;
    s[16] = 0x3f800000u;
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    r5 = r2;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    _cfg_vcmp_f(s[0], s[5], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[0] = s[16]; }
    s[3] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32(sp, s[2]);
    s[2] = _cfg_rd32((r1 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x4u), s[2]);
    s[2] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x8u), s[0]);
    s[0] = 0x4222f983u;
    s[18] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = s[18];
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[17] = s[0];
    s[0] = s[18];
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[0]));
    s[1] = s[17];
    r2 = r5;
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_00321ba0(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = r4;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012b3b0, 200)
extern "C" __attribute__((naked)) void engine_func_0012b3b0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d47f0 @ push {r4, r5, r6, r7, r8, sb, sl, lr}\n"
        ".inst 0xe1a06001 @ mov r6, r1\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xeb004751 @ bl #0x13d110\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5960000 @ ldr r0, [r6]\n"
        ".inst 0xe3a02004 @ mov r2, #4\n"
        ".inst 0xe3a01f62 @ mov r1, #0x188\n"
        ".inst 0xe5903008 @ ldr r3, [r0, #8]\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xe12fff33 @ blx r3\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xe3a09000 @ mov sb, #0\n"
        ".inst 0x0a000013 @ beq #0x12b440\n"
        ".inst 0xe1a07004 @ mov r7, r4\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xe1a08001 @ mov r8, r1\n"
        ".inst 0xe1a04009 @ mov r4, sb\n"
        ".inst 0xe1a03005 @ mov r3, r5\n"
        ".inst 0xe1a02007 @ mov r2, r7\n"
        ".inst 0xeb062822 @ bl #0x2b5498\n"
        ".inst 0xe59f1060 @ ldr r1, [pc, #0x60]\n"
        ".inst 0xe5809148 @ str sb, [r0, #0x148]\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe5807174 @ str r7, [r0, #0x174]\n"
        ".inst 0xe5808178 @ str r8, [r0, #0x178]\n"
        ".inst 0xe5809170 @ str sb, [r0, #0x170]\n"
        ".inst 0xe5901008 @ ldr r1, [r0, #8]\n"
        ".inst 0xe2812f43 @ add r2, r1, #0x10c\n"
        ".inst 0xe5911114 @ ldr r1, [r1, #0x114]\n"
        ".inst 0xe892000c @ ldm r2, {r2, r3}\n"
        ".inst 0xe5801184 @ str r1, [r0, #0x184]\n"
        ".inst 0xe2801f5f @ add r1, r0, #0x17c\n"
        ".inst 0xe881000c @ stm r1, {r2, r3}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xe5902024 @ ldr r2, [r0, #0x24]\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe12fff32 @ blx r2\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a000002 @ beq #0x12b46c\n"
        ".inst 0xe1a01004 @ mov r1, r4\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xeb0047d0 @ bl #0x13d3b0\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe8bd87f0 @ pop {r4, r5, r6, r7, r8, sb, sl, pc}\n"
        ".word 0x00420da8 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0012b570, 200)
extern "C" __attribute__((naked)) void func_0012b570() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0xe1a07000 @ mov r7, r0\n"
        ".inst 0xe1a06002 @ mov r6, r2\n"
        ".inst 0xe1a05003 @ mov r5, r3\n"
        ".inst 0x0a000004 @ beq #0x12b59c\n"
        ".inst 0xe5910000 @ ldr r0, [r1]\n"
        ".inst 0xe59f209c @ ldr r2, [pc, #0x9c]\n"
        ".inst 0xe1d20000 @ bics r0, r2, r0\n"
        ".inst 0x01a04001 @ moveq r4, r1\n"
        ".inst 0x0a000000 @ beq #0x12b5a0\n"
        ".inst 0xe3a04000 @ mov r4, #0\n"
        ".inst 0xe5950000 @ ldr r0, [r5]\n"
        ".inst 0xe3a02004 @ mov r2, #4\n"
        ".inst 0xe3a01f62 @ mov r1, #0x188\n"
        ".inst 0xe5903008 @ ldr r3, [r0, #8]\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe12fff33 @ blx r3\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000e @ beq #0x12b5fc\n"
        ".inst 0xe1a01005 @ mov r1, r5\n"
        ".inst 0xe1a03006 @ mov r3, r6\n"
        ".inst 0xe1a02004 @ mov r2, r4\n"
        ".inst 0xeb0627b1 @ bl #0x2b5498\n"
        ".inst 0xe59f105c @ ldr r1, [pc, #0x5c]\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe5802148 @ str r2, [r0, #0x148]\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe5802170 @ str r2, [r0, #0x170]\n"
        ".inst 0xe2844f43 @ add r4, r4, #0x10c\n"
        ".inst 0xe5802174 @ str r2, [r0, #0x174]\n"
        ".inst 0xe5802178 @ str r2, [r0, #0x178]\n"
        ".inst 0xe894000e @ ldm r4, {r1, r2, r3}\n"
        ".inst 0xe2808f5f @ add r8, r0, #0x17c\n"
        ".inst 0xe888000e @ stm r8, {r1, r2, r3}\n"
        ".inst 0xe1a06000 @ mov r6, r0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe1a01005 @ mov r1, r5\n"
        ".inst 0xe5902024 @ ldr r2, [r0, #0x24]\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xe12fff32 @ blx r2\n"
        ".inst 0xe3570000 @ cmp r7, #0\n"
        ".inst 0x0a000002 @ beq #0x12b628\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xe1a00007 @ mov r0, r7\n"
        ".inst 0xeb065318 @ bl #0x2c028c\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".word 0x400000a2 @ bounded tail data\n"
        ".word 0x00420da8 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001379d8, 200)
extern "C" __attribute__((naked)) void engine_func_001379d8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe59f00ac @ ldr r0, [pc, #0xac]\n"
        ".inst 0xe590c000 @ ldr ip, [r0]\n"
        ".inst 0xe35c0000 @ cmp ip, #0\n"
        ".inst 0x03a04000 @ moveq r4, #0\n"
        ".inst 0x0a000025 @ beq #0x137a8c\n"
        ".inst 0xe3a03f73 @ mov r3, #0x1cc\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe3a01c01 @ mov r1, #0x100\n"
        ".inst 0xe3a00801 @ mov r0, #0x10000\n"
        ".inst 0xe12fff3c @ blx ip\n"
        ".inst 0xe1b04000 @ movs r4, r0\n"
        ".inst 0x0a00001e @ beq #0x137a8c\n"
        ".inst 0xe3a01f73 @ mov r1, #0x1cc\n"
        ".inst 0xeb063445 @ bl #0x2c4b30\n"
        ".inst 0xe59f0078 @ ldr r0, [pc, #0x78]\n"
        ".inst 0xe3a01c26 @ mov r1, #0x2600\n"
        ".inst 0xe5841004 @ str r1, [r4, #4]\n"
        ".inst 0xe5840008 @ str r0, [r4, #8]\n"
        ".inst 0xe5841000 @ str r1, [r4]\n"
        ".inst 0xed9f0a1a @ vldr s0, [pc, #0x68]\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe584000c @ str r0, [r4, #0xc]\n"
        ".inst 0xed840a0a @ vstr s0, [r4, #0x28]\n"
        ".inst 0xed840a09 @ vstr s0, [r4, #0x24]\n"
        ".inst 0xe2423ffa @ sub r3, r2, #0x3e8\n"
        ".inst 0xe584202c @ str r2, [r4, #0x2c]\n"
        ".inst 0xe5843014 @ str r3, [r4, #0x14]\n"
        ".inst 0xed840a08 @ vstr s0, [r4, #0x20]\n"
        ".inst 0xed840a07 @ vstr s0, [r4, #0x1c]\n"
        ".inst 0xe1a01002 @ mov r1, r2\n"
        ".inst 0xe1a00002 @ mov r0, r2\n"
        ".inst 0xed840a06 @ vstr s0, [r4, #0x18]\n"
        ".inst 0xe0812201 @ add r2, r1, r1, lsl #4\n"
        ".inst 0xe2811001 @ add r1, r1, #1\n"
        ".inst 0xe0842102 @ add r2, r4, r2, lsl #2\n"
        ".inst 0xe0813201 @ add r3, r1, r1, lsl #4\n"
        ".inst 0xe5825074 @ str r5, [r2, #0x74]\n"
        ".inst 0xe0842103 @ add r2, r4, r3, lsl #2\n"
        ".inst 0xe2800002 @ add r0, r0, #2\n"
        ".inst 0xe3500006 @ cmp r0, #6\n"
        ".inst 0xe2811001 @ add r1, r1, #1\n"
        ".inst 0xe5825074 @ str r5, [r2, #0x74]\n"
        ".inst 0xbafffff4 @ blt #0x137a60\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x0044e330 @ bounded tail data\n"
        ".word 0x00002901 @ bounded tail data\n"
        ".word 0x00000000 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00157460, 200)
extern "C" u32 __h18_lift_00157460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00157460");
extern "C" u32 __h18_lift_00157460(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x30u);
    s[0] = 0x0u;
    r5 = r0;
    _cfg_wr32((sp + 0x20u), s[0]);
    _cfg_wr32((sp + 0x10u), s[0]);
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x24u), s[0]);
    _cfg_wr32((sp + 0x14u), s[0]);
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x28u), s[0]);
    _cfg_wr32((sp + 0x18u), s[0]);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0x2cu), s[0]);
    _cfg_wr32((sp + 0x1cu), s[0]);
    _cfg_wr32((sp + 0xcu), s[0]);
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x24u), r0);
    _cfg_wr32((sp + 0x28u), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015751c; }
L_001574e4:;
    r6 = _cfg_rd32((r5 + (r4 << 2u)));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015750c; }
    r2 = sp;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_0015c000(r0, r1, r2, r3);
    r1 = sp;
    r0 = r6;
    r0 = __h18_call_001537c4(r0, r1, r2, r3);
L_0015750c:;
    r0 = _cfg_rd32((r5 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001574e4; }
L_0015751c:;
    sp = (sp) + (0x30u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x0018b1a4, 200)
extern "C" u32 __h18_lift_0018b1a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0018b1a4");
extern "C" u32 __h18_lift_0018b1a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x44ea00u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r6 = 0x0u;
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
    if (Z) { goto L_0018b208; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0018b208:;
    r0 = _cfg_rd32(r5);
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
    if (Z) { goto L_0018b24c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0018b24c:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001203d8, 204)
extern "C" __attribute__((naked)) void engine_func_001203d8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d47f0 @ push {r4, r5, r6, r7, r8, sb, sl, lr}\n"
        ".inst 0xe1a06001 @ mov r6, r1\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xeb003491 @ bl #0x12d638\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5960000 @ ldr r0, [r6]\n"
        ".inst 0xe3a02004 @ mov r2, #4\n"
        ".inst 0xe3a01f5b @ mov r1, #0x16c\n"
        ".inst 0xe5903008 @ ldr r3, [r0, #8]\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xe12fff33 @ blx r3\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xe3a09000 @ mov sb, #0\n"
        ".inst 0x0a000013 @ beq #0x120468\n"
        ".inst 0xe1a07004 @ mov r7, r4\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xe1a08001 @ mov r8, r1\n"
        ".inst 0xe1a04009 @ mov r4, sb\n"
        ".inst 0xe1a03005 @ mov r3, r5\n"
        ".inst 0xe1a02007 @ mov r2, r7\n"
        ".inst 0xeb065418 @ bl #0x2b5498\n"
        ".inst 0xe59f1060 @ ldr r1, [pc, #0x60]\n"
        ".inst 0xed9f0a18 @ vldr s0, [pc, #0x60]\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe2801f52 @ add r1, r0, #0x148\n"
        ".inst 0xe8810180 @ stm r1, {r7, r8}\n"
        ".inst 0xe5a09150 @ str sb, [r0, #0x150]!\n"
        ".inst 0xe5809004 @ str sb, [r0, #4]\n"
        ".inst 0xe2400e15 @ sub r0, r0, #0x150\n"
        ".inst 0xed800a56 @ vstr s0, [r0, #0x158]\n"
        ".inst 0xed800a57 @ vstr s0, [r0, #0x15c]\n"
        ".inst 0xed800a58 @ vstr s0, [r0, #0x160]\n"
        ".inst 0xe5809164 @ str sb, [r0, #0x164]\n"
        ".inst 0xe5809168 @ str sb, [r0, #0x168]\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xe5902024 @ ldr r2, [r0, #0x24]\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe12fff32 @ blx r2\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a000002 @ beq #0x120494\n"
        ".inst 0xe1a01004 @ mov r1, r4\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xeb00350f @ bl #0x12d8d4\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe8bd87f0 @ pop {r4, r5, r6, r7, r8, sb, sl, pc}\n"
        ".word 0x004213c4 @ bounded tail data\n"
        ".word 0x00000000 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0014f7ec, 204)
extern "C" u32 func_0014f7ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    sp = (sp) - (0x14u);
    r0 = _cfg_rd8((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014f8ac; }
    r0 = _cfg_rd8s((r5 + 0xdu));
    r4 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_0014f898; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    r6 = 0x0u;
    if (!Z) { goto L_0014f87c; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0014f87c; }
    r0 = 0x1u;
    _cfg_wr16((sp + 0x2u), r6);
    _cfg_wr16(sp, r0);
    r7 = _cfg_rd8s((r4 + 0xdu));
    r0 = engine_func_002bb7b0(r0, r1, r2, r3);
    r2 = sp;
    r1 = r7;
    r0 = func_0015616c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0xeu), r6); }
    r0 = _cfg_rd8((r4 + 0xeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0014f87c; }
    r0 = 0x4e8264u;
    r1 = _cfg_rd8((r0 + 0x19u));
    _cfg_wr8((r4 + 0xfu), r1);
L_0014f87c:;
    r6 = _cfg_rd8s((r4 + 0xdu));
    r0 = engine_func_002bb7b0(r0, r1, r2, r3);
    r2 = r6;
    r1 = 0x0u;
    r0 = func_001531f4(r0, r1, r2, r3);
    r0 = 0xffu;
    _cfg_wr8((r4 + 0xdu), r0);
L_0014f898:;
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
    _cfg_wr32((r5 + 0x4u), r0);
    _cfg_wr32((r5 + 0x8u), r0);
    _cfg_wr8((r5 + 0xcu), r0);
L_0014f8ac:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0014f8c8, 204)
extern "C" u32 func_0014f8c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    sp = (sp) - (0x34u);
    r0 = _cfg_rd8((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014f988; }
    r0 = _cfg_rd8s((r5 + 0xdu));
    r4 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_0014f974; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    r6 = 0x0u;
    if (!Z) { goto L_0014f958; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0014f958; }
    r0 = 0x1u;
    _cfg_wr16((sp + 0x2u), r6);
    _cfg_wr16(sp, r0);
    r7 = _cfg_rd8s((r4 + 0xdu));
    r0 = engine_func_002bb7b0(r0, r1, r2, r3);
    r2 = sp;
    r1 = r7;
    r0 = func_00156208(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0xeu), r6); }
    r0 = _cfg_rd8((r4 + 0xeu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0014f958; }
    r0 = 0x4e8264u;
    r1 = _cfg_rd8((r0 + 0x19u));
    _cfg_wr8((r4 + 0xfu), r1);
L_0014f958:;
    r6 = _cfg_rd8s((r4 + 0xdu));
    r0 = engine_func_002bb7b0(r0, r1, r2, r3);
    r2 = r6;
    r1 = 0x1u;
    r0 = func_001531f4(r0, r1, r2, r3);
    r0 = 0xffu;
    _cfg_wr8((r4 + 0xdu), r0);
L_0014f974:;
    r0 = 0x0u;
    _cfg_wr32(r5, r0);
    _cfg_wr32((r5 + 0x4u), r0);
    _cfg_wr32((r5 + 0x8u), r0);
    _cfg_wr8((r5 + 0xcu), r0);
L_0014f988:;
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001b1720, 204)
extern "C" u32 script_vm_func_001b1720(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r6 = r1;
    r0 = _cfg_rd16(r0);
    r0 = script_vm_func_002990bc(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16(r6);
    r4 = 0x0u;
    r0 = script_vm_func_002990bc(r0, r1, r2, r3);
    r1 = (r0) & ~(r7); _cfg_logic_f(r1, N, Z);
    if (!Z) { r4 = (~(0x0u)); }
    r0 = (r7) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_001b17ac; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001b17e4; }
    r0 = _cfg_rd16(r5);
    r0 = script_vm_func_002b6700(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r6);
    r0 = script_vm_func_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001b17e8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001b17e8; }
    r1 = _cfg_rd8((r4 + 0x6u));
    r0 = _cfg_rd8((r0 + 0x6u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (Z) { goto L_001b17a4; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { r4 = (~(0x0u)); }
    if (Z) { goto L_001b17e4; }
    goto L_001b17b4;
L_001b17a4:;
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_001b17b4; }
L_001b17ac:;
    r4 = 0x1u;
    goto L_001b17e4;
L_001b17b4:;
    r0 = _cfg_rd16(r5);
    r0 = script_vm_func_002b6700(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16(r6);
    r0 = script_vm_func_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    r4 = 0x0u;
    if (Z) { goto L_001b17e4; }
    r1 = _cfg_rd16((r5 + 0x4u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r4 = (r1) - (r0);
L_001b17e4:;
    r0 = r4;
L_001b17e8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001ebd24, 204)
extern "C" u32 script_vm_func_001ebd24(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (0xc00u);
    r0 = _cfg_rd32((r0 + 0xd38u));
    r6 = (r6) + (0x138u);
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001ebd50; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001ebde8; }
    goto L_001ebd9c;
L_001ebd50:;
    r0 = _cfg_rd32((r4 + 0xd28u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { goto L_001ebd80; }
    r0 = _cfg_rd8((r4 + 0xd60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0xd04u));
    if (!Z) { r1 = 0x12u; }
    if (Z) { r1 = 0x11u; }
    r0 = script_vm_func_002971e4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_001ebd8c;
L_001ebd80:;
    r0 = _cfg_rd32((r4 + 0xd04u));
    r1 = 0x10u;
    r0 = script_vm_func_002971e4(r0, r1, r2, r3);
L_001ebd8c:;
    r0 = _cfg_rd32((r4 + 0xd38u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r6, r0);
    goto L_001ebde8;
L_001ebd9c:;
    r0 = _cfg_rd32((r4 + 0xd04u));
    r0 = script_vm_func_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001ebde8; }
    r0 = 0x0u;
    r1 = 0x6u;
    _cfg_wr32((r4 + 0xd34u), r0);
    _cfg_wr32((r4 + 0xd2cu), r1);
    _cfg_wr32((r4 + 0xd38u), r0);
    r0 = camp_func_0026bc28(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = Camp_Calc(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    r0 = camp_func_0028a5d0(r0, r1, r2, r3);
    r5 = 0x2u;
L_001ebde8:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011ced4, 208)
extern "C" u32 __h18_lift_0011ced4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011ced4");
extern "C" u32 __h18_lift_0011ced4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r5 = 0x44e7e8u;
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0011cf14; }
    r0 = __h18_call_002c5fbc(r0, r1, r2, r3);
    r2 = 0x50005u;
    r0 = 0x4d4638u;
    r1 = 0x20u;
    r0 = __h18_call_00139ae0(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = __h18_call_001466bc(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8(r5, r0);
L_0011cf14:;
    r0 = 0x4d4638u;
    s[0] = 0x0u;
    s[1] = _cfg_rd32((r0 + 0x10u));
    r0 = s[0];
    _cfg_wr32((r4 + 0x48u), s[1]);
    _cfg_wr32((r4 + 0x4cu), s[0]);
    _cfg_wr32((r4 + 0x50u), s[0]);
    _cfg_wr32((r4 + 0x54u), s[0]);
    _cfg_wr32((r4 + 0x58u), s[0]);
    _cfg_wr32((r4 + 0x5cu), s[0]);
    _cfg_wr32(r4, s[0]);
    _cfg_wr32((r4 + 0x4u), s[0]);
    _cfg_wr32((r4 + 0x8u), s[0]);
    _cfg_wr32((r4 + 0xcu), s[0]);
    _cfg_wr32((r4 + 0x10u), s[0]);
    _cfg_wr32((r4 + 0x14u), s[0]);
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = s[0];
    _cfg_wr32((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x28u), r0);
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = s[0];
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r4 + 0x34u), r0);
    _cfg_wr32((r4 + 0x38u), r0);
    r0 = s[0];
    _cfg_wr32((r4 + 0x3cu), r0);
    _cfg_wr32((r4 + 0x40u), r0);
    _cfg_wr32((r4 + 0x44u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x00147860, 208)
extern "C" u32 __h18_lift_00147860(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00147860");
extern "C" u32 __h18_lift_00147860(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r5 = r0;
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r4 = 0x472a88u;
    sp = (sp) - (0x24u);
    r6 = r1;
    r8 = r3;
    r7 = r0;
    if (Z) { goto L_001478d8; }
    r3 = _cfg_rd32((r4 + 0x4u));
    lr = (sp) + (0x10u);
    r2 = _cfg_rd32((r3 + 0x18u));
    r9 = _cfg_rd32((r3 + 0xcu));
    r12 = _cfg_rd32(r3);
    { u32 _a = (r3 + 0x10u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r3 = _cfg_rd32((r3 + 0x1cu));
    _cfg_wr32((sp + 0xcu), r9);
    _cfg_wr32(sp, r12);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r0 = 0x5u;
    _cfg_wr8(sp, r0);
    r0 = (sp) + (0x4u);
    _cfg_wr8((sp + 0x3u), r7);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_002ad4d0(r0, r1, r2, r3);
    r1 = sp;
    r0 = (r0) + (0x58u);
    r0 = __h18_call_002a4cb4(r0, r1, r2, r3);
L_001478d8:;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_00147924; }
    r3 = _cfg_rd32((r4 + 0x4u));
    r9 = (sp) + (0x10u);
    r0 = _cfg_rd32(r3);
    r3 = (r3 + 0x10u);
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32(sp, r0);
    r0 = 0x1u;
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    _cfg_wr8(sp, r0);
    r0 = _cfg_rd8(r4);
    _cfg_wr32((sp + 0x1cu), r7);
    _cfg_wr8((sp + 0x3u), r0);
    r0 = (sp) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r8);
    }
    r0 = __h18_call_002ad4d0(r0, r1, r2, r3);
    r1 = sp;
    r0 = (r0) + (0x58u);
    r0 = __h18_call_002a4cb4(r0, r1, r2, r3);
L_00147924:;
    sp = (sp) + (0x24u);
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

// DECOMP_FUNC(0x00157640, 208)
extern "C" u32 func_00157640(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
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
    r6 = r1;
    r12 = r0;
    r5 = (r0) + ((r6 << 4u));
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r7 = r2;
    r0 = _cfg_rd8((r5 + 0x2a4u));
    r8 = r3;
    r4 = (r5) + (0x2a0u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_00157704; }
    r0 = (r5) + (0x24u);
    { u32 _a = (r0 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0015768c; }
    r1 = r6;
    r0 = r12;
    r0 = func_002b4eb8(r0, r1, r2, r3);
L_0015768c:;
    s[16] = 0x3f800000u;
    r0 = (r5) + (0x24u);
    r1 = 0x0u;
    s[0] = s[16];
    r0 = func_002a22a8(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r6)));
    r5 = r0;
    r0 = func_002a3418(r0, r1, r2, r3);
    r1 = r5;
    r0 = r7;
    r0 = func_001596dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00157704; }
    r1 = r8;
    r0 = r7;
    r0 = engine_func_001597f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00157704; }
    r1 = 0x1u;
    r0 = r7;
    r0 = func_0015976c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00157704; }
    r0 = 0x1u;
    _cfg_wr32(r4, r7);
    _cfg_wr8((r4 + 0x4u), r0);
L_00157704:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00157710, 208)
extern "C" u32 func_00157710(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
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
    r6 = r1;
    r12 = r0;
    r5 = (r0) + ((r6 << 4u));
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r7 = r2;
    r0 = _cfg_rd8((r5 + 0x2acu));
    r8 = r3;
    r4 = (r5) + (0x2a8u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_001577d4; }
    r0 = (r5) + (0x24u);
    { u32 _a = (r0 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0015775c; }
    r1 = r6;
    r0 = r12;
    r0 = func_002b4eb8(r0, r1, r2, r3);
L_0015775c:;
    s[16] = 0x3f800000u;
    r0 = (r5) + (0x24u);
    r1 = 0x0u;
    s[0] = s[16];
    r0 = func_002a22a8(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r6)));
    r5 = r0;
    r0 = func_002a3418(r0, r1, r2, r3);
    r1 = r5;
    r0 = r7;
    r0 = func_00159960(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001577d4; }
    r1 = r8;
    r0 = r7;
    r0 = engine_func_00159a44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001577d4; }
    r1 = 0x1u;
    r0 = r7;
    r0 = func_001599b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001577d4; }
    r0 = 0x1u;
    _cfg_wr32(r4, r7);
    _cfg_wr8((r4 + 0x4u), r0);
L_001577d4:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001d2e4c, 208)
extern "C" u32 script_vm_func_001d2e4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x447600u;
    r0 = 0x49f91cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r12 = 0x0u;
    r2 = _cfg_rd32(r2);
    s[0] = 0x0u;
    _cfg_wr8((r0 + 0x17cu), r12);
    _cfg_wr32((r0 + 0x180u), s[0]);
    _cfg_wr32((r0 + 0x184u), s[0]);
    r3 = (r0) + (0x100u);
    _cfg_wr32((r0 + 0x188u), s[0]);
    _cfg_wr32((r0 + 0x18cu), s[0]);
    _cfg_wr16((r3 + 0x94u), r12);
    _cfg_wr8((r0 + 0x198u), r12);
    _cfg_wr8((r0 + 0x199u), r12);
    _cfg_wr8((r0 + 0x19au), r12);
    _cfg_wr8((r0 + 0x1a0u), r12);
    _cfg_wr32((r0 + 0x1a4u), r12);
    _cfg_wr32((r0 + 0x1a8u), s[0]);
    _cfg_wr32((r0 + 0x1acu), s[0]);
    _cfg_wr32((r0 + 0x1b0u), s[0]);
    r1 = r12;
    _cfg_wr32((r0 + 0x1b4u), s[0]);
    r5 = 0xbu;
    r4 = (r2) + (0x3000u);
L_001d2eb0:;
    r0 = (r1) + ((r1 << 1u));
    r0 = (r2) + ((r0 << 7u));
    r3 = _cfg_rd8((r0 + 0x34u));
    r0 = (r0 + 0x34u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r0 + 0x174u)); }
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001d2efc; }
    (void)_cfg_sub_f(r3, 0xbu, N, Z, C, V);
    if (N == V) { goto L_001d2efc; }
    r3 = _cfg_rd8((r0 + 0x7du));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r3 = _cfg_rd32((r0 + 0x84u)); }
    if (Z) { (void)_cfg_sub_f(r3, 0x10u, N, Z, C, V); }
    if (!Z) { goto L_001d2efc; }
    r3 = _cfg_rd32((r4 + 0x3cu));
    r0 = (r0) + (0x84u);
    r3 = (r3) - (0x1u);
    _cfg_wr32((r4 + 0x3cu), r3);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r12);
    }
L_001d2efc:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x20u, N, Z, C, V);
    if (N != V) { goto L_001d2eb0; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00102438, 212)
extern "C" u32 __h18_lift_00102438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("crt_func_00102438");
extern "C" u32 __h18_lift_00102438(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r6 = r5;
    r7 = 0x4d9758u;
    r8 = 0x3u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[19] = 0x0u;
    s[18] = 0x3f800000u;
L_00102458:;
    r0 = (r5) + ((r5 << 2u));
    r4 = (r7) + ((r0 << 2u));
    r2 = _cfg_rd8((r4 + 0x10u));
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { s[17] = s[18]; }
    if (Z) { s[16] = s[19]; }
    r1 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r1);
    if (Z) { goto L_001024a8; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { s[17] = s[19]; }
    if (Z) { s[16] = s[18]; }
    if (Z) { goto L_001024a8; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32(r4, s[19]); }
    if (Z) { goto L_001024e8; }
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (Z) { _cfg_wr32(r4, s[18]); }
    if (Z) { goto L_001024e8; }
L_001024a8:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001024d8; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x4u), r6); }
    if (Z) { _cfg_wr8((r4 + 0x10u), r6); }
    if (Z) { goto L_001024d0; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x4u), r6); }
    if (Z) { _cfg_wr8((r4 + 0x10u), r8); }
L_001024d0:;
    _cfg_wr32(r4, s[16]);
    goto L_001024e8;
L_001024d8:;
    s[1] = s[16];
    s[0] = s[17];
    r0 = __h18_call_002c55e4(r0, r1, r2, r3);
    _cfg_wr32(r4, s[0]);
L_001024e8:;
    r0 = (r5) + (0x1u);
    r5 = (r0) & (0xffu);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (!C) { goto L_00102458; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00109fd4, 212)
extern "C" u32 ui_func_00109fd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0) + (0xf00u);
    r1 = _cfg_rd8((r0 + 0x60u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010a098; }
    r0 = _cfg_rd8((r0 + 0x63u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010a09c; }
    r0 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0010a098; }
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = ui_func_002c3ba8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0010a02c; }
    r1 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0010a098; }
L_0010a02c:;
    r1 = (r4) + (0x14u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = (r2) + (0x1u);
    if (Z || (N != V)) { r0 = (r0) + (0x1u); }
    _cfg_wr32((r4 + 0x18u), r2);
    if (Z || (N != V)) { _cfg_wr32((r4 + 0x10u), r0); }
    if (Z || (N != V)) { goto L_0010a090; }
    r0 = (r1) + (0x1u);
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    _cfg_wr32((r4 + 0x14u), r0);
    if (Z || (N != V)) { goto L_0010a090; }
    r0 = 0x43e278u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    _cfg_wr8((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x18u), r1);
    _cfg_wr8((r0 + 0xf60u), r1);
    _cfg_wr8((r0 + 0xf63u), r1);
    _cfg_wr8((r0 + 0xf64u), r1);
    _cfg_wr8((r0 + 0xf65u), r1);
    _cfg_wr8((r0 + 0xf98u), r1);
    goto L_0010a098;
L_0010a090:;
    r0 = 0x1u;
    r0 = ui_func_00113708(r0, r1, r2, r3);
L_0010a098:;
    r0 = 0x0u;
L_0010a09c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013f9b8, 212)
extern "C" u32 __h18_lift_0013f9b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_0013f9b8");
extern "C" u32 __h18_lift_0013f9b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[320];
    _cfg_zero_sp(sp_buf, 320u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r4 = (sp) + (0x28u);
    s[16] = s[0];
    { u32 _b = r4;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r9 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002b5498(r0, r1, r2, r3);
    r1 = 0x421468u;
    r4 = r0;
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x148u);
    r7 = r0;
    r0 = __h18_call_002acbd8(r0, r1, r2, r3);
    r1 = r0;
    r0 = r7;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r8 = 0x0u;
    r7 = (r4) + (0x178u);
    r0 = __h18_call_002acbd8(r0, r1, r2, r3);
    r1 = r0;
    r0 = r7;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r7 = (r4) + (0x1a8u);
    r0 = __h18_call_002a7f04(r0, r1, r2, r3);
    r1 = r0;
    r0 = r7;
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    r7 = (r4) + (0x1e8u);
    r0 = __h18_call_002a7f04(r0, r1, r2, r3);
    r1 = r0;
    r0 = r7;
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    r7 = (r4) + (0x228u);
    r0 = __h18_call_002acbd8(r0, r1, r2, r3);
    r1 = r0;
    r0 = r7;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r0 = r4;
    _cfg_wr32((r4 + 0x258u), r1);
    r1 = _cfg_rd8((r5 + 0x4u));
    _cfg_wr8((r4 + 0x25cu), r1);
    _cfg_wr32(r5, r8);
    r1 = _cfg_rd32(r6);
    _cfg_wr32((r4 + 0x260u), r1);
    r1 = _cfg_rd8((r6 + 0x4u));
    _cfg_wr8((r4 + 0x264u), r1);
    _cfg_wr32(r6, r8);
    _cfg_wr32((r4 + 0x268u), r8);
    _cfg_wr32((r4 + 0x26cu), r8);
    _cfg_wr32((r4 + 0x294u), s[16]);
    _cfg_wr8((r4 + 0x298u), r9);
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}

// DECOMP_FUNC(0x001455ec, 212)
extern "C" __attribute__((naked)) void engine_func_001455ec() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4030 @ push {r4, r5, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe24dd034 @ sub sp, sp, #0x34\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xeb05a2d9 @ bl #0x2ae16c\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00002a @ beq #0x1456b8\n"
        ".inst 0xe5941000 @ ldr r1, [r4]\n"
        ".inst 0xe5950008 @ ldr r0, [r5, #8]\n"
        ".inst 0xe5911008 @ ldr r1, [r1, #8]\n"
        ".inst 0xe590002c @ ldr r0, [r0, #0x2c]\n"
        ".inst 0xe591102c @ ldr r1, [r1, #0x2c]\n"
        ".inst 0xe5900220 @ ldr r0, [r0, #0x220]\n"
        ".inst 0xe5915220 @ ldr r5, [r1, #0x220]\n"
        ".inst 0xe5901000 @ ldr r1, [r0]\n"
        ".inst 0xe5911014 @ ldr r1, [r1, #0x14]\n"
        ".inst 0xe12fff31 @ blx r1\n"
        ".inst 0xe1a01000 @ mov r1, r0\n"
        ".inst 0xe5940008 @ ldr r0, [r4, #8]\n"
        ".inst 0xe5911004 @ ldr r1, [r1, #4]\n"
        ".inst 0xe0810300 @ add r0, r1, r0, lsl #6\n"
        ".inst 0xe2801020 @ add r1, r0, #0x20\n"
        ".inst 0xec900a08 @ vldmia r0, {s0, s1, s2, s3, s4, s5, s6, s7}\n"
        ".inst 0xec8d0a08 @ vstmia sp, {s0, s1, s2, s3, s4, s5, s6, s7}\n"
        ".inst 0xe590002c @ ldr r0, [r0, #0x2c]\n"
        ".inst 0xe891000e @ ldm r1, {r1, r2, r3}\n"
        ".inst 0xe58d002c @ str r0, [sp, #0x2c]\n"
        ".inst 0xe28d0020 @ add r0, sp, #0x20\n"
        ".inst 0xe880000e @ stm r0, {r1, r2, r3}\n"
        ".inst 0xe5950000 @ ldr r0, [r5]\n"
        ".inst 0xe590101c @ ldr r1, [r0, #0x1c]\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe12fff31 @ blx r1\n"
        ".inst 0xe5941004 @ ldr r1, [r4, #4]\n"
        ".inst 0xe5900004 @ ldr r0, [r0, #4]\n"
        ".inst 0xe0811081 @ add r1, r1, r1, lsl #1\n"
        ".inst 0xe0800201 @ add r0, r0, r1, lsl #4\n"
        ".inst 0xe1a0100d @ mov r1, sp\n"
        ".inst 0xeb05ea89 @ bl #0x2c00b4\n"
        ".inst 0xe5945000 @ ldr r5, [r4]\n"
        ".inst 0xe595400c @ ldr r4, [r5, #0xc]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a000005 @ beq #0x1456b4\n"
        ".inst 0xe5940008 @ ldr r0, [r4, #8]\n"
        ".inst 0xe1a01005 @ mov r1, r5\n"
        ".inst 0xebffffd0 @ bl #0x1455ec\n"
        ".inst 0xe5944018 @ ldr r4, [r4, #0x18]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x1afffff9 @ bne #0x14569c\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe28dd034 @ add sp, sp, #0x34\n"
        ".inst 0xe8bd8030 @ pop {r4, r5, pc}\n"
    );
}

// DECOMP_FUNC(0x001d2058, 212)
extern "C" __attribute__((naked)) void engine_func_001d2058() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d43f0 @ push {r4, r5, r6, r7, r8, sb, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe24dd00c @ sub sp, sp, #0xc\n"
        ".inst 0xe1a09001 @ mov sb, r1\n"
        ".inst 0xe59f00ac @ ldr r0, [pc, #0xac]\n"
        ".inst 0xe0851085 @ add r1, r5, r5, lsl #1\n"
        ".inst 0xe0807181 @ add r7, r0, r1, lsl #3\n"
        ".inst 0xe59f10a4 @ ldr r1, [pc, #0xa4]\n"
        ".inst 0xe5976014 @ ldr r6, [r7, #0x14]\n"
        ".inst 0xe59f00a0 @ ldr r0, [pc, #0xa0]\n"
        ".inst 0xe2868030 @ add r8, r6, #0x30\n"
        ".inst 0xe1a00000 @ mov r0, r0\n"
        ".inst 0xe3a01001 @ mov r1, #1\n"
        ".inst 0xe3a00010 @ mov r0, #0x10\n"
        ".inst 0xe1cd00f0 @ strd r0, r1, [sp]\n"
        ".inst 0xe1a03008 @ mov r3, r8\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe3a01c01 @ mov r1, #0x100\n"
        ".inst 0xe3a00801 @ mov r0, #0x10000\n"
        ".inst 0xeb03c4fe @ bl #0x2c34a4\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1a01008 @ mov r1, r8\n"
        ".inst 0xeb03c6a4 @ bl #0x2c3b48\n"
        ".inst 0xe3e01000 @ mvn r1, #0\n"
        ".inst 0xe5841010 @ str r1, [r4, #0x10]\n"
        ".inst 0xed9f0a19 @ vldr s0, [pc, #0x64]\n"
        ".inst 0xe5845018 @ str r5, [r4, #0x18]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xed840a05 @ vstr s0, [r4, #0x14]\n"
        ".inst 0xe5840028 @ str r0, [r4, #0x28]\n"
        ".inst 0xe5840000 @ str r0, [r4]\n"
        ".inst 0xe5840004 @ str r0, [r4, #4]\n"
        ".inst 0xe5840008 @ str r0, [r4, #8]\n"
        ".inst 0xe584000c @ str r0, [r4, #0xc]\n"
        ".inst 0xed840a03 @ vstr s0, [r4, #0xc]\n"
        ".inst 0xe2840030 @ add r0, r4, #0x30\n"
        ".inst 0xe1a02006 @ mov r2, r6\n"
        ".inst 0xe1a01009 @ mov r1, sb\n"
        ".inst 0xe5840024 @ str r0, [r4, #0x24]\n"
        ".inst 0xeb03cfbe @ bl #0x2c5ff4\n"
        ".inst 0xe5971000 @ ldr r1, [r7]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x0a000002 @ beq #0x1d2110\n"
        ".inst 0xe1a00009 @ mov r0, sb\n"
        ".inst 0xe12fff31 @ blx r1\n"
        ".inst 0xe5840020 @ str r0, [r4, #0x20]\n"
        ".inst 0xe28dd00c @ add sp, sp, #0xc\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe8bd83f0 @ pop {r4, r5, r6, r7, r8, sb, pc}\n"
        ".word 0x00472480 @ bounded tail data\n"
        ".word 0x000001c2 @ bounded tail data\n"
        ".word 0x00410010 @ bounded tail data\n"
        ".word 0x3f800000 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0011d8e4, 216)
extern "C" __attribute__((naked)) void engine_func_0011d8e4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d47f0 @ push {r4, r5, r6, r7, r8, sb, sl, lr}\n"
        ".inst 0xe1a06001 @ mov r6, r1\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xeb00357d @ bl #0x12aef4\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5960000 @ ldr r0, [r6]\n"
        ".inst 0xe3a02004 @ mov r2, #4\n"
        ".inst 0xe3a01f5f @ mov r1, #0x17c\n"
        ".inst 0xe5903008 @ ldr r3, [r0, #8]\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xe12fff33 @ blx r3\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xe3a09000 @ mov sb, #0\n"
        ".inst 0x0a00000c @ beq #0x11d958\n"
        ".inst 0xe1a07004 @ mov r7, r4\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xe1a08001 @ mov r8, r1\n"
        ".inst 0xe1a04009 @ mov r4, sb\n"
        ".inst 0xe1a03005 @ mov r3, r5\n"
        ".inst 0xe1a02007 @ mov r2, r7\n"
        ".inst 0xeb065ed5 @ bl #0x2b5498\n"
        ".inst 0xe59f1070 @ ldr r1, [pc, #0x70]\n"
        ".inst 0xe5809148 @ str sb, [r0, #0x148]\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe5807174 @ str r7, [r0, #0x174]\n"
        ".inst 0xe5808178 @ str r8, [r0, #0x178]\n"
        ".inst 0xe5809170 @ str sb, [r0, #0x170]\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xe5902024 @ ldr r2, [r0, #0x24]\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe12fff32 @ blx r2\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a00000d @ beq #0x11d9b0\n"
        ".inst 0xe594100c @ ldr r1, [r4, #0xc]\n"
        ".inst 0xe284000c @ add r0, r4, #0xc\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x10911000 @ addsne r1, r1, r0\n"
        ".inst 0x11a00006 @ movne r0, r6\n"
        ".inst 0x0a000002 @ beq #0x11d99c\n"
        ".inst 0xe5902000 @ ldr r2, [r0]\n"
        ".inst 0xe592200c @ ldr r2, [r2, #0xc]\n"
        ".inst 0xe12fff32 @ blx r2\n"
        ".inst 0xe5960000 @ ldr r0, [r6]\n"
        ".inst 0xe1a01004 @ mov r1, r4\n"
        ".inst 0xe590200c @ ldr r2, [r0, #0xc]\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xe12fff32 @ blx r2\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe8bd87f0 @ pop {r4, r5, r6, r7, r8, sb, sl, pc}\n"
        ".word 0x00420ce4 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0011ff20, 216)
extern "C" __attribute__((naked)) void engine_func_0011ff20() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d47f0 @ push {r4, r5, r6, r7, r8, sb, sl, lr}\n"
        ".inst 0xe1a06001 @ mov r6, r1\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xeb003093 @ bl #0x12c188\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5960000 @ ldr r0, [r6]\n"
        ".inst 0xe3a02004 @ mov r2, #4\n"
        ".inst 0xe3a01f5f @ mov r1, #0x17c\n"
        ".inst 0xe5903008 @ ldr r3, [r0, #8]\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xe12fff33 @ blx r3\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xe3a09000 @ mov sb, #0\n"
        ".inst 0x0a00000c @ beq #0x11ff94\n"
        ".inst 0xe1a07004 @ mov r7, r4\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xe1a08001 @ mov r8, r1\n"
        ".inst 0xe1a04009 @ mov r4, sb\n"
        ".inst 0xe1a03005 @ mov r3, r5\n"
        ".inst 0xe1a02007 @ mov r2, r7\n"
        ".inst 0xeb065546 @ bl #0x2b5498\n"
        ".inst 0xe59f1070 @ ldr r1, [pc, #0x70]\n"
        ".inst 0xe5809148 @ str sb, [r0, #0x148]\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe5807174 @ str r7, [r0, #0x174]\n"
        ".inst 0xe5808178 @ str r8, [r0, #0x178]\n"
        ".inst 0xe5809170 @ str sb, [r0, #0x170]\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xe5902024 @ ldr r2, [r0, #0x24]\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe12fff32 @ blx r2\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a00000d @ beq #0x11ffec\n"
        ".inst 0xe594100c @ ldr r1, [r4, #0xc]\n"
        ".inst 0xe284000c @ add r0, r4, #0xc\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x10911000 @ addsne r1, r1, r0\n"
        ".inst 0x11a00006 @ movne r0, r6\n"
        ".inst 0x0a000002 @ beq #0x11ffd8\n"
        ".inst 0xe5902000 @ ldr r2, [r0]\n"
        ".inst 0xe592200c @ ldr r2, [r2, #0xc]\n"
        ".inst 0xe12fff32 @ blx r2\n"
        ".inst 0xe5960000 @ ldr r0, [r6]\n"
        ".inst 0xe1a01004 @ mov r1, r4\n"
        ".inst 0xe590200c @ ldr r2, [r0, #0xc]\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xe12fff32 @ blx r2\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe8bd87f0 @ pop {r4, r5, r6, r7, r8, sb, sl, pc}\n"
        ".word 0x00420f38 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0012d23c, 216)
extern "C" u32 __h18_lift_0012d23c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012d23c");
extern "C" u32 __h18_lift_0012d23c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r2 = 0x4u;
    r1 = 0x10u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r6 = r0;
    r4 = 0x0u;
    r0 = r5;
    r3 = _cfg_rd32((r1 + 0x8u));
    r2 = 0x4u;
    r1 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = r0;
    r2 = 0x20u;
L_0012d284:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr8(r0, r4);
    r0 = (r0 + 0x1u);
    if (!Z) { goto L_0012d284; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012d2b8; }
    _cfg_wr32(r1, r4);
    _cfg_wr32((r1 + 0x4u), r4);
    _cfg_wr32((r1 + 0x8u), r4);
    _cfg_wr32((r1 + 0xcu), r4);
    _cfg_wr32((r1 + 0x10u), r4);
    _cfg_wr32((r1 + 0x14u), r4);
    _cfg_wr32((r1 + 0x18u), r4);
    _cfg_wr32((r1 + 0x1cu), r4);
L_0012d2b8:;
    r3 = 0x4ead50u;
    r0 = 0x40000000u;
    _cfg_wr32(r1, r0);
    r12 = (r1) + (0x8u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r12 = (r1) + (0x14u);
    r3 = 0x4ead5cu;
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r1 + 0x4u), r4);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = r6; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0012d304; }
    r2 = 0x1u;
    _cfg_wr32((r0 + 0x4u), r5);
    _cfg_wr8((r0 + 0x8u), r2);
    r2 = 0x4211f4u;
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32(r0, r2);
L_0012d304:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0015ef34, 216)
extern "C" u32 __h18_lift_0015ef34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015ef34");
extern "C" u32 __h18_lift_0015ef34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x20u);
    r4 = (sp) + (0x40u);
    r5 = r0;
    { u32 _b = r4;
    r6 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r8 = _cfg_rd32(_b + 8u);
    r9 = _cfg_rd32(_b + 12u);
    r10 = _cfg_rd32(_b + 16u);
    }
    r0 = (r1) & ~(0xf00000u);
    r1 = (sp) + (0x10u);
    r4 = 0x4008cu;
    _cfg_wr32((sp + 0x1cu), r3);
    r12 = 0x1u;
    r0 = (r2) | ((r0 << 8u));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = r6;
    r3 = r7;
    r0 = (sp) + (0xcu);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r10);
    }
    r0 = __h18_call_002adc74(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0015efc8; }
    r0 = 0x10u;
    (void)_cfg_sub_f(r0, (r4 >> 14u), N, Z, C, V);
    if (Z) { r0 = ((r4) & 0xFFFFu); }
    if (Z) { (void)_cfg_sub_f(r0, 0x8cu, N, Z, C, V); }
    r1 = _cfg_rd32((sp + 0xcu));
    if (!Z) { r2 = 0x0u; }
    if (Z) { r2 = 0x1u; }
    r3 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002b5e10(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0015efc8; }
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x30u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = r4;
L_0015efc8:;
    r1 = (r0) & (0x3fc00u);
    r1 = (r1 >> 10u);
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_0015eff8; }
    r1 = (r0 << 22u);
    r1 = (r1 >> 22u);
    (void)_cfg_sub_f(r1, 0x258u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015eff8; }
    r2 = 0x259u;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0xc86044c8u; }
    if (!Z && (N == V)) { goto L_0015eff8; }
L_0015eff8:;
    sp = (sp) + (0x20u);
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

// DECOMP_FUNC(0x001db718, 220)
extern "C" u32 engine_func_001db718(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r4 = r0;
    r5 = r1;
    r7 = r2;
    r0 = _cfg_rd32((sp + 0x20u));
    r6 = r3;
    r2 = 0x0u;
    r1 = (sp) + (0x8u);
    r0 = engine_func_002c32f0(r0, r1, r2, r3);
    r2 = r0;
    r3 = _cfg_rd32((sp + 0x8u));
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = r4;
    r1 = r5;
    r0 = func_00355058(r0, r1, r2, r3);
    r6 = r0;
    r0 = func_002c3714(r0, r1, r2, r3);
    r1 = (r6) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r0 = r6;
    if (!N) { goto L_001db7a4; }
    r1 = (r0) & (0x3fc00u);
    r1 = (((r1 >> 10u)) >= 32u ? 0u : ((r1) >> (((r1 >> 10u)) & 31u)));
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_001db794; }
    r2 = (((r0 << 22u)) >= 32u ? 0u : ((r2) << (((r0 << 22u)) & 31u)));
    r2 = (((r2 >> 22u)) >= 32u ? 0u : ((r2) >> (((r2 >> 22u)) & 31u)));
    (void)_cfg_sub_f(r2, 0xc8u, N, Z, C, V);
    if (N != V) { goto L_001db794; }
    (void)_cfg_sub_f(r2, 0xdbu, N, Z, C, V);
    if (Z || (N != V)) { goto L_001db7e4; }
L_001db794:;
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (Z) { r2 = (((r0 << 22u)) >= 32u ? 0u : ((r2) << (((r0 << 22u)) & 31u))); }
    if (Z) { r2 = (((r2 >> 22u)) >= 32u ? 0u : ((r2) >> (((r2 >> 22u)) & 31u))); }
    goto L_001db7e4;
L_001db7a4:;
    /* nop */
    r0 = func_002c3724(r0, r1, r2, r3);
    r2 = r4;
    r3 = r5;
    r0 = func_00354fbc(r0, r1, r2, r3);
    r6 = r0;
    /* nop */
    r0 = func_002c3714(r0, r1, r2, r3);
    r0 = (r6) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    /* nop */
    if (N) { goto L_001db7dc; }
    r1 = 0x465228u;
    r0 = 0x1u;
    _cfg_wr8(r1, r0);
L_001db7dc:;
    r0 = r6;
    r0 = func_002c3714(r0, r1, r2, r3);
L_001db7e4:;
    sp = (sp) + (0xcu);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0013071c, 228)
extern "C" u32 engine_func_0013071c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[284];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 284));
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
    sp = (sp) - (0x24u);
    _cfg_logic_f((r3) & (0x1u), N, Z);
    r6 = r0;
    r5 = _cfg_rd32((sp + 0x40u));
    r4 = r1;
    r8 = r2;
    r7 = r3;
    r9 = 0x0u;
    if (Z) { goto L_0013076c; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r0 = engine_func_002aca0c(r0, r1, r2, r3);
    r1 = r0;
    r3 = r5;
    r2 = r8;
    r0 = r6;
    _cfg_wr32(sp, r9);
    r0 = engine_func_002ac8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001307f8; }
L_0013076c:;
    _cfg_logic_f((r7) & (0xcu), N, Z);
    if (Z) { goto L_001307f4; }
    r0 = (~(0x0u));
    _cfg_wr8((sp + 0x1cu), r9);
    _cfg_wr32((sp + 0x4u), r9);
    _cfg_wr8((sp + 0x1du), r9);
    _cfg_wr32((sp + 0x18u), r9);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    r0 = _cfg_rd32((r6 + 0x4u));
    r2 = (sp) + (0x4u);
    r1 = r4;
    r0 = engine_func_0014d448(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (!Z) { r9 = (sp) + (0x4u); }
    if (Z) { goto L_001307f8; }
L_001307b8:;
    r0 = (r9) + ((r4 << 2u));
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_001307e8; }
    r3 = r7;
    r2 = r8;
    r0 = r6;
    _cfg_wr32(sp, r5);
    r0 = engine_func_0014056c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001307f8; }
L_001307e8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (!C) { goto L_001307b8; }
L_001307f4:;
    r0 = 0x1u;
L_001307f8:;
    sp = (sp) + (0x24u);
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

// DECOMP_FUNC(0x0014636c, 228)
extern "C" u32 func_0014636c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x0u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    _cfg_wr32((r0 + 0x4u), r2);
    _cfg_wr32((r0 + 0x8u), r2);
    _cfg_wr32((r0 + 0x20u), r2);
    _cfg_wr32((r0 + 0x24u), r2);
    _cfg_wr32((r0 + 0x28u), r2);
    _cfg_wr32((r0 + 0x2cu), r2);
    _cfg_wr32((r0 + 0x30u), r2);
    _cfg_wr32((r0 + 0x34u), r2);
    _cfg_wr32((r0 + 0x38u), r2);
    _cfg_wr32((r0 + 0x3cu), r2);
    _cfg_wr32((r0 + 0x40u), r2);
    _cfg_wr32((r0 + 0x44u), r2);
    _cfg_wr32((r0 + 0x48u), r2);
    _cfg_wr32((r0 + 0x4cu), r2);
    _cfg_wr32((r0 + 0x50u), r2);
    _cfg_wr32((r0 + 0x54u), r2);
    _cfg_wr32((r0 + 0x58u), r2);
    _cfg_wr32((r0 + 0x5cu), r2);
    _cfg_wr32((r0 + 0x60u), r2);
    _cfg_wr32((r0 + 0x64u), r2);
    _cfg_wr32((r0 + 0x68u), r2);
    _cfg_wr32((r0 + 0x6cu), r2);
    _cfg_wr32((r0 + 0xbcu), r2);
    _cfg_wr32((r0 + 0xc0u), r2);
    _cfg_wr32((r0 + 0xc4u), r2);
    _cfg_wr32((r0 + 0xc8u), r2);
    _cfg_wr32((r0 + 0xccu), r2);
    _cfg_wr32((r0 + 0xdcu), r2);
    _cfg_wr32((r0 + 0xe8u), r2);
    r3 = (r0) + (0xecu);
    r12 = (~(0x0u));
    r4 = 0x420b9cu;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr32((r0 + 0xf8u), r2);
    _cfg_wr32((r0 + 0xb8u), r4);
    _cfg_wr32((r0 + 0xfcu), r2);
    _cfg_wr32((r0 + 0x100u), r2);
    _cfg_wr32((r0 + 0x104u), r2);
    _cfg_wr32((r0 + 0x108u), r2);
    _cfg_wr32((r0 + 0x118u), r2);
    _cfg_wr32((r0 + 0x124u), r2);
    r3 = (r0) + (0x128u);
    r1 = 0x420a3cu;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr32((r0 + 0xcu), r2);
    _cfg_wr32((r0 + 0xf4u), r4);
    _cfg_wr32((r0 + 0x10u), r2);
    _cfg_wr32((r0 + 0x14u), r2);
    _cfg_wr32((r0 + 0x18u), r2);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x1cu), r2);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00153468, 228)
extern "C" u32 __h18_lift_00153468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00153468");
extern "C" u32 __h18_lift_00153468(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r4 = r2;
    r0 = __h18_call_002bb5b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00153544; }
    r0 = 0x131eu;
    r1 = _cfg_rd16(r4);
    r2 = (r5) + ((r5 << 2u));
    r0 = _cfg_rd16((r0 + r6));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r0 = (r6) + ((r0 << 2u));
    r0 = (r0) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0xa0u));
    r3 = (r0) + (0x4u);
    if (Z) { goto L_001534b8; }
    r1 = _cfg_rd16((r4 + 0x2u));
    r12 = (r3) + ((r2 << 2u));
    _cfg_wr16((r12 + 0x2au), r1);
L_001534b8:;
    r1 = _cfg_rd16(r4);
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { goto L_001534f0; }
    r1 = _cfg_rd16((r4 + 0x6u));
    r12 = (r3) + ((r2 << 2u));
    _cfg_wr16((r12 + 0x2eu), r1);
    r1 = _cfg_rd16((r4 + 0xcu));
    _cfg_wr16((r12 + 0x34u), r1);
    r1 = _cfg_rd16((r4 + 0xeu));
    _cfg_wr16((r12 + 0x36u), r1);
    r1 = _cfg_rd16((r4 + 0x10u));
    _cfg_wr16((r12 + 0x38u), r1);
    r1 = _cfg_rd16((r4 + 0x12u));
    _cfg_wr16((r12 + 0x3au), r1);
L_001534f0:;
    r1 = _cfg_rd16(r4);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_00153508; }
    r1 = _cfg_rd32((r4 + 0x8u));
    r12 = (r3) + ((r2 << 2u));
    _cfg_wr32((r12 + 0x30u), r1);
L_00153508:;
    r1 = (r3) + ((r2 << 2u));
    r2 = _cfg_rd16(r4);
    r3 = _cfg_rd16((r1 + 0x28u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r2 = (r2) | (r3);
    _cfg_wr16((r1 + 0x28u), r2);
    if (Z) { r1 = _cfg_rd32(r0); }
    if (Z) { r1 = (r1) | (0x400u); }
    if (Z) { goto L_0015353c; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32(r0); }
    if (Z) { r1 = (r1) | (0x800u); }
    if (!Z) { goto L_00153540; }
L_0015353c:;
    _cfg_wr32(r0, r1);
L_00153540:;
    r0 = 0x1u;
L_00153544:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001e17d4, 228)
extern "C" u32 ui_func_001e17d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = (r0) + (0x30u);
    r1 = _cfg_rd32((r0 + 0xc8u));
    r4 = (r0) + (0xe4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e184c; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r5 + 0x94u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001e18b4; }
    r0 = _cfg_rd32((r5 + 0x9cu));
    r1 = 0x0u;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = func_002cb75c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001e18b4; }
    r0 = _cfg_rd32((r5 + 0x9cu));
    s[3] = _cfg_rd32((r4 + 0x10u));
    s[2] = _cfg_rd32((r4 + 0x14u));
    s[1] = _cfg_rd32((r4 + 0x18u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    s[0] = _cfg_rd32((r4 + 0x1cu));
    r1 = 0x0u;
    r0 = PlaceWin_SetScale(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x9cu));
    r1 = 0x0u;
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    return ui_func_0025ccb8(r0, r1, r2, r3);
L_001e184c:;
    r1 = _cfg_rd32((r5 + 0x94u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_001e189c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001e18b4; }
    r0 = _cfg_rd32((r5 + 0x9cu));
    r1 = 0x0u;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = func_0021f5bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001e18b4; }
    r0 = _cfg_rd32((r5 + 0x9cu));
    s[2] = _cfg_rd32((r4 + 0x14u));
    s[1] = _cfg_rd32((r4 + 0x18u));
    s[0] = _cfg_rd32((r4 + 0x1cu));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r1 = 0x0u;
    return PlaceWin_SetPos(r0, r1, r2, r3);
L_001e189c:;
    r0 = _cfg_rd32((r0 + 0x10cu));
    s[2] = _cfg_rd32((r4 + 0x14u));
    s[1] = _cfg_rd32((r4 + 0x18u));
    s[0] = _cfg_rd32((r4 + 0x1cu));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return engine_func_002f503c(r0, r1, r2, r3);
L_001e18b4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001fa75c, 228)
extern "C" u32 script_vm_func_001fa75c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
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
    r4 = 0x0u;
    r6 = 0x447e58u;
    r7 = 0x43480000u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[16] = s[2];
    s[17] = s[1];
    s[18] = s[0];
L_001fa77c:;
    r0 = _cfg_rd32(r6);
    r5 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r5 << 3u));
    r1 = _cfg_rd8((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001fa80c; }
    r0 = (r0) + (0x1cu);
    s[2] = s[16];
    s[1] = s[17];
    s[0] = s[18];
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = engine_func_00287d54(r0, r1, r2, r3);
    r0 = s[0];
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_001fa80c; }
    r1 = _cfg_rd32(r6);
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r1) + ((r0 << 3u));
    r0 = _cfg_rd16s((r0 + 0x14u));
    r0 = engine_func_0026715c(r0, r1, r2, r3);
    r2 = _cfg_rd32(r6);
    r1 = 0x1u;
    _cfg_wr8((r2 + 0xe0cu), r1);
    r1 = (r2) + ((r5 << 3u));
    _cfg_wr32((r2 + 0xe10u), r4);
    r1 = _cfg_rd16s((r1 + 0x12u));
    _cfg_wr32((r2 + 0xe14u), r1);
    r1 = (r0) + (0x8u);
    r0 = (r2) + (0xc00u);
    r0 = (r0) + (0x21cu);
    r0 = engine_func_002bf86c(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = r4;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return script_vm_func_002671d8(r0, r1, r2, r3);
L_001fa80c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x40u, N, Z, C, V);
    if (N != V) { goto L_001fa77c; }
    r1 = 0x0u;
    r0 = r1;
    r0 = script_vm_func_002671d8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r6);
    r0 = 0x0u;
    _cfg_wr8((r1 + 0xe0cu), r0);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00105f3c, 232)
extern "C" u32 __h18_lift_00105f3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00105f3c");
extern "C" u32 __h18_lift_00105f3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r8 = r4;
    r7 = 0x44e0b0u;
    r6 = 0x4c5404u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = 0x0u;
    s[17] = 0x3f800000u;
L_00105f5c:;
    r5 = _cfg_rd32((r6 + (r4 << 2u)));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00105fe4; }
    r0 = 0x1u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00105fe0; }
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00105fe0; }
    r0 = (r5) + (0xff000000u);
    r0 = (r0) - (0x6cu);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (C && !Z) { goto L_00105fb8; }
    r1 = _cfg_rd8(r7);
    r2 = 0x0u;
    r0 = r5;
    r0 = __h18_call_00126774(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00105fe0;
L_00105fb8:;
    r0 = (r5) + (0xff000000u);
    r0 = (r0) - (0x16cu);
    (void)_cfg_sub_f(r0, 0xfbu, N, Z, C, V);
    if (!C || Z) { s[1] = s[16]; }
    if (C && !Z) { goto L_00105fe0; }
    s[0] = s[17];
    r1 = _cfg_rd8(r7);
    r2 = 0x0u;
    r0 = r5;
    r0 = __h18_call_00126480(r0, r1, r2, r3);
L_00105fe0:;
    _cfg_wr32((r6 + (r4 << 2u)), r8);
L_00105fe4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V);
    if (N != V) { goto L_00105f5c; }
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0010600c; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0010aee4(r0, r1, r2, r3);
L_0010600c:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00132be0, 232)
extern "C" u32 __h18_lift_00132be0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00132be0");
extern "C" u32 __h18_lift_00132be0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = r2;
    r7 = r1;
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r0;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_logic_f((r5) & (0xau), N, Z);
    r6 = r0;
    if (Z) { goto L_00132c28; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00132cc0; }
L_00132c28:;
    _cfg_logic_f((r5) & (0x8u), N, Z);
    if (Z) { goto L_00132cbc; }
    r0 = 0x0u;
    _cfg_wr8((sp + 0x8u), r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr8((sp + 0x9u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = sp;
    r1 = r7;
    r0 = __h18_call_0014d390(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00132cc0; }
    r5 = _cfg_rd32(sp);
    r1 = r6;
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002ac6d0(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((sp + 0x8u), r0);
    _cfg_wr8((sp + 0x9u), r0);
    _cfg_wr8((sp + 0xau), r0);
    r3 = r0;
    _cfg_wr8((sp + 0xbu), r0);
    _cfg_wr8((sp + 0xcu), r0);
    r2 = r5;
    r1 = sp;
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002ac614(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00132cc0; }
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_002aac10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00132cc0; }
L_00132cbc:;
    r0 = 0x1u;
L_00132cc0:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00153830, 232)
extern "C" __attribute__((naked)) void func_00153830() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d40f0 @ push {r4, r5, r6, r7, lr}\n"
        ".inst 0xe2801038 @ add r1, r0, #0x38\n"
        ".inst 0xe2804048 @ add r4, r0, #0x48\n"
        ".inst 0xe891100e @ ldm r1, {r1, r2, r3, ip}\n"
        ".inst 0xe24dd034 @ sub sp, sp, #0x34\n"
        ".inst 0xe28de020 @ add lr, sp, #0x20\n"
        ".inst 0xe89400f0 @ ldm r4, {r4, r5, r6, r7}\n"
        ".inst 0xe88d100e @ stm sp, {r1, r2, r3, ip}\n"
        ".inst 0xe28d1010 @ add r1, sp, #0x10\n"
        ".inst 0xee014a10 @ vmov s2, r4\n"
        ".inst 0xe88100f0 @ stm r1, {r4, r5, r6, r7}\n"
        ".inst 0xe2801058 @ add r1, r0, #0x58\n"
        ".inst 0xee035a10 @ vmov s6, r5\n"
        ".inst 0xe891100e @ ldm r1, {r1, r2, r3, ip}\n"
        ".inst 0xee016a90 @ vmov s3, r6\n"
        ".inst 0xee057a90 @ vmov s11, r7\n"
        ".inst 0xee021a10 @ vmov s4, r1\n"
        ".inst 0xee032a90 @ vmov s7, r2\n"
        ".inst 0xe88e100e @ stm lr, {r1, r2, r3, ip}\n"
        ".inst 0xee043a90 @ vmov s9, r3\n"
        ".inst 0xee06ca10 @ vmov s12, ip\n"
        ".inst 0xed900a1a @ vldr s0, [r0, #0x68]\n"
        ".inst 0xeddd0a00 @ vldr s1, [sp]\n"
        ".inst 0xeddd2a01 @ vldr s5, [sp, #4]\n"
        ".inst 0xee211a00 @ vmul.f32 s2, s2, s0\n"
        ".inst 0xee600a80 @ vmul.f32 s1, s1, s0\n"
        ".inst 0xee222a00 @ vmul.f32 s4, s4, s0\n"
        ".inst 0xed9d4a02 @ vldr s8, [sp, #8]\n"
        ".inst 0xee622a80 @ vmul.f32 s5, s5, s0\n"
        ".inst 0xee233a00 @ vmul.f32 s6, s6, s0\n"
        ".inst 0xee633a80 @ vmul.f32 s7, s7, s0\n"
        ".inst 0xed9d5a03 @ vldr s10, [sp, #0xc]\n"
        ".inst 0xee244a00 @ vmul.f32 s8, s8, s0\n"
        ".inst 0xee611a80 @ vmul.f32 s3, s3, s0\n"
        ".inst 0xee644a80 @ vmul.f32 s9, s9, s0\n"
        ".inst 0xee255a00 @ vmul.f32 s10, s10, s0\n"
        ".inst 0xedcd0a00 @ vstr s1, [sp]\n"
        ".inst 0xee655a80 @ vmul.f32 s11, s11, s0\n"
        ".inst 0xed8d1a04 @ vstr s2, [sp, #0x10]\n"
        ".inst 0xee260a00 @ vmul.f32 s0, s12, s0\n"
        ".inst 0xed8d2a08 @ vstr s4, [sp, #0x20]\n"
        ".inst 0xedcd2a01 @ vstr s5, [sp, #4]\n"
        ".inst 0xed8d3a05 @ vstr s6, [sp, #0x14]\n"
        ".inst 0xedcd3a09 @ vstr s7, [sp, #0x24]\n"
        ".inst 0xed8d4a02 @ vstr s8, [sp, #8]\n"
        ".inst 0xedcd1a06 @ vstr s3, [sp, #0x18]\n"
        ".inst 0xedcd4a0a @ vstr s9, [sp, #0x28]\n"
        ".inst 0xed8d5a03 @ vstr s10, [sp, #0xc]\n"
        ".inst 0xedcd5a07 @ vstr s11, [sp, #0x1c]\n"
        ".inst 0xed8d0a0b @ vstr s0, [sp, #0x2c]\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe1a0200d @ mov r2, sp\n"
        ".inst 0xe20010ff @ and r1, r0, #0xff\n"
        ".inst 0xe59f0008 @ ldr r0, [pc, #8]\n"
        ".inst 0xeb000aaa @ bl #0x1563b8\n"
        ".inst 0xe28dd034 @ add sp, sp, #0x34\n"
        ".inst 0xe8bd80f0 @ pop {r4, r5, r6, r7, pc}\n"
        ".word 0x004e6f64 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001ab5f0, 232)
extern "C" u32 __h18_lift_001ab5f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("ui_func_001ab5f0");
extern "C" u32 __h18_lift_001ab5f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    r6 = r0;
    r0 = 0x0u;
    r10 = r1;
    r1 = 0x3u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x18u);
    r9 = r2;
    s[16] = _cfg_rd32((sp + 0x40u));
    s[17] = _cfg_rd32((sp + 0x4cu));
    r8 = _cfg_rd32((sp + 0x44u));
    r5 = _cfg_rd32((sp + 0x48u));
    _cfg_wr32((sp + 0x8u), r1);
    r2 = 0x304u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    r7 = r3;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = r0;
    r2 = r0;
    r1 = r0;
    r0 = 0x193024u;
    r0 = __h18_call_002861f8(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_001ab6c4; }
    r1 = 0x304u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r2 = 0x134u;
    r1 = r10;
    r0 = (r4) + (0x38u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r2 = 0xb0u;
    r1 = r9;
    r0 = (r4) + (0x16cu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x21cu), r7);
    _cfg_wr32((r4 + 0x220u), s[17]);
    _cfg_wr32((r4 + 0x224u), r6);
    r0 = (~(0x0u));
    _cfg_wr8((r4 + 0x22cu), r8);
    _cfg_wr32((r4 + 0x234u), r0);
    _cfg_wr32((r4 + 0x230u), r0);
    r1 = (r4) + (0x18u);
    _cfg_wr32(sp, r1);
    r3 = (r4) + (0xcu);
    r2 = (r4) + (0x30u);
    r1 = (r4) + (0x28u);
    r0 = (r4) + (0x16cu);
    r0 = __h18_call_002915e4(r0, r1, r2, r3);
    r0 = (r4) + (0x300u);
    _cfg_wr32((r4 + 0x228u), s[16]);
    _cfg_wr16((r0 + 0x2u), r5);
    _cfg_wr16(r0, r5);
L_001ab6c4:;
    sp = (sp) + (0x18u);
    r0 = r4;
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

// DECOMP_FUNC(0x001ab6d8, 232)
extern "C" u32 __h18_lift_001ab6d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("ui_func_001ab6d8");
extern "C" u32 __h18_lift_001ab6d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7);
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
    r6 = r0;
    r0 = 0x0u;
    r10 = r1;
    r1 = 0x3u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x18u);
    r9 = r2;
    s[16] = _cfg_rd32((sp + 0x40u));
    s[17] = _cfg_rd32((sp + 0x4cu));
    r8 = _cfg_rd32((sp + 0x44u));
    r5 = _cfg_rd32((sp + 0x48u));
    _cfg_wr32((sp + 0x8u), r1);
    r2 = 0x304u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    r7 = r3;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = r0;
    r2 = r0;
    r1 = r0;
    r0 = 0x193334u;
    r0 = __h18_call_002861f8(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_001ab7ac; }
    r1 = 0x304u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r2 = 0x134u;
    r1 = r10;
    r0 = (r4) + (0x38u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r2 = 0xb0u;
    r1 = r9;
    r0 = (r4) + (0x16cu);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x21cu), r7);
    _cfg_wr32((r4 + 0x220u), s[17]);
    _cfg_wr32((r4 + 0x224u), r6);
    r0 = (~(0x0u));
    _cfg_wr8((r4 + 0x22cu), r8);
    _cfg_wr32((r4 + 0x234u), r0);
    _cfg_wr32((r4 + 0x230u), r0);
    r1 = (r4) + (0x18u);
    _cfg_wr32(sp, r1);
    r3 = (r4) + (0xcu);
    r2 = (r4) + (0x30u);
    r1 = (r4) + (0x28u);
    r0 = (r4) + (0x16cu);
    r0 = __h18_call_002915e4(r0, r1, r2, r3);
    r0 = (r4) + (0x300u);
    _cfg_wr32((r4 + 0x228u), s[16]);
    _cfg_wr16((r0 + 0x2u), r5);
    _cfg_wr16(r0, r5);
L_001ab7ac:;
    sp = (sp) + (0x18u);
    r0 = r4;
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

// DECOMP_FUNC(0x0011bb60, 236)
extern "C" u32 __h18_lift_0011bb60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011bb60");
extern "C" u32 __h18_lift_0011bb60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r3;
    r4 = r0;
    r3 = _cfg_rd32((r1 + 0x4u));
    r6 = r2;
    r2 = 0x0u;
    r12 = (r3) & (0xffu); _cfg_logic_f(r12, N, Z);
    _cfg_wr8((r4 + 0x8u), r12);
    _cfg_wr32((r4 + 0x29cu), r2);
    r0 = (r1) + (0x8u);
    _cfg_wr32((r4 + 0x2a0u), r2);
    if (Z) { goto L_0011bbac; }
L_0011bb90:;
    { u32 _a = r0; u32 _wb = (r0 + 0x4u); r3 = _cfg_rd32(_a); r0 = _wb; }
    r7 = (r4) + ((r2 << 2u));
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    r3 = (r3) + (r1);
    r2 = (r2) + (0x1u);
    _cfg_wr32((r7 + 0xcu), r3);
    if (!Z) { goto L_0011bb90; }
L_0011bbac:;
    r2 = _cfg_rd32((r0 + 0x8u));
    r2 = (r2) + (r0);
    _cfg_wr32((r4 + 0x8cu), r2);
    r2 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r4 + 0x90u), r2);
    r1 = _cfg_rd32((r0 + 0x14u));
    r2 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = (r0) + (r2);
    if (!Z) { r2 = 0x0u; }
    _cfg_wr32((r4 + 0x294u), r1);
    if (Z) { goto L_0011bbf4; }
L_0011bbdc:;
    { u32 _a = r0; u32 _wb = (r0 + 0x8u); r3 = _cfg_rd32(_a); r0 = _wb; }
    r12 = (r4) + ((r2 << 2u));
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r2 = (r2) + (0x1u);
    _cfg_wr32((r12 + 0x94u), r3);
    if (!Z) { goto L_0011bbdc; }
L_0011bbf4:;
    r7 = _cfg_rd8((r4 + 0x298u));
    r0 = r4;
    r0 = __h18_call_00127cd8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x4u), r5);
    r0 = r4;
    if (N == V) { r1 = 0x3u; }
    _cfg_wr32(r4, r6);
    if (N == V) { _cfg_wr8((r0 + 0x298u), r1); }
    r3 = _cfg_rd32((r4 + 0x4u));
    r5 = r4;
    r2 = r6;
    r1 = (r4) + (0x2a4u);
    r0 = __h18_call_0012730c(r0, r1, r2, r3);
    r0 = (r0) - (r5);
    r0 = (r0) - (0x2a4u);
    r0 = _cfg_asr32(r0, 2u);
    _cfg_wr32((r5 + 0x364u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { _cfg_wr8((r4 + 0x298u), r7); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00130ff8, 236)
extern "C" u32 engine_func_00130ff8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_001310d8; }
L_00131010:;
    r0 = (r5) + ((r4 << 2u));
    r2 = (r0) + (0x284u);
    r1 = (r0) + (0x7cu);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r4)));
    r6 = r0;
    r0 = func_0013a00c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = r6;
    r0 = func_002b4ea0(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00131010; }
    r1 = 0x0u;
    r0 = r1;
    r4 = r1;
L_00131050:;
    r2 = (r5) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x2u);
    r3 = (r5) + ((r1 << 2u));
    _cfg_wr32((r2 + 0x84u), r4);
    (void)_cfg_sub_f(r0, 0x80u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    _cfg_wr32((r3 + 0x84u), r4);
    if (N != V) { goto L_00131050; }
    r0 = 0x472348u;
    s[0] = 0x3f800000u;
    _cfg_wr32((r5 + 0x88u), r0);
    r0 = (r0) + (0x4u);
    _cfg_wr32((r5 + 0x8cu), r0);
    r0 = (r0) + (0x4u);
    _cfg_wr32((r5 + 0x90u), r0);
    r0 = (r0) + (0x4u);
    _cfg_wr32((r5 + 0x94u), r0);
    r0 = (r0) + (0x4u);
    _cfg_wr32((r5 + 0x98u), r0);
    r0 = engine_func_002bce38(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = func_0013a5d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x1u;
    if (Z) { _cfg_wr8((r5 + 0x1u), r4); }
    if (Z) { goto L_001310d4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr8((r5 + 0x1u), r1); }
    if (Z) { goto L_001310d4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr8((r5 + 0x1u), r0); }
L_001310d4:;
    _cfg_wr8(r5, r1);
L_001310d8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00144eac, 236)
extern "C" u32 ui_func_00144eac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x4729b8u;
    r0 = _cfg_rd8(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r6 + 0x1u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00144f8c; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r2 = 0x4e2cu;
    r7 = 0x0u;
    r1 = (r0) + (0x4e00u);
    _cfg_wr16((r1 + 0x2u), r7);
    _cfg_wr32((r2 + r0), r7);
    r1 = _cfg_rd16s(r1);
    (void)_cfg_sub_f(r1, 0x40u, N, Z, C, V);
    if (N != V) { goto L_00144f5c; }
    r1 = (r0) + (0x138u);
    r2 = 0x138u;
    r0 = ui_func_002bcf58(r0, r1, r2, r3);
    r4 = 0x1u;
    r5 = r4;
L_00144f00:;
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = ((r4 << 3u)) - (r4);
    r1 = (r1) + ((r4 << 5u));
    r2 = 0x138u;
    r0 = (r0) + ((r1 << 3u));
    r1 = (r0) + (0x138u);
    r0 = ui_func_002bcf58(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = ((r4 << 3u)) - (r4);
    r1 = (r1) + ((r4 << 5u));
    r2 = 0x138u;
    r0 = (r0) + ((r1 << 3u));
    r1 = (r0) + (0x138u);
    r0 = ui_func_002bcf58(r0, r1, r2, r3);
    r5 = (r5) + (0x2u);
    (void)_cfg_sub_f(r5, 0x3fu, N, Z, C, V);
    r4 = (r4) + (0x1u);
    if (N != V) { goto L_00144f00; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = 0x3fu;
    r0 = (r0) + (0x4e00u);
    _cfg_wr16(r0, r1);
L_00144f5c:;
    r0 = _cfg_rd32((r6 + 0x4u));
    r2 = 0xffu;
    r1 = (r0) + (0x4e00u);
    r3 = _cfg_rd16s(r1);
    r12 = ((r3 << 3u)) - (r3);
    r3 = (r12) + ((r3 << 5u));
    _cfg_wr8((r0 + (r3 << 3u)), r7);
    r1 = _cfg_rd16s(r1);
    r3 = ((r1 << 3u)) - (r1);
    r1 = (r3) + ((r1 << 5u));
    r0 = (r0) + ((r1 << 3u));
    _cfg_wr8((r0 + 0x3u), r2);
L_00144f8c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00108b10, 240)
extern "C" u32 __h18_lift_00108b10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00108b10");
extern "C" u32 __h18_lift_00108b10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r0 = __h18_call_0011c368(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r4 = 0x4e3cd4u;
    r3 = r2;
    _cfg_wr32((sp + 0x8u), r2);
    _cfg_wr32((sp + 0xcu), r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (r4) + (0x8u);
    r1 = 0x0u;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd8((r4 + 0x10u));
    _cfg_wr8((r4 + 0x11u), r0);
    r0 = _cfg_rd8((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00108b70; }
    _cfg_wr32((r4 + 0x14u), r1);
    _cfg_wr8((r4 + 0x12u), r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0x13u), r1);
    if (Z) { _cfg_wr8((r4 + 0x10u), r1); }
    goto L_00108bc8;
L_00108b70:;
    r2 = 0x1u;
    _cfg_wr8((r4 + 0x10u), r2);
    _cfg_wr8((r4 + 0x12u), r1);
    r0 = _cfg_rd8((r4 + 0x13u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x14u), r0);
    if (Z) { goto L_00108ba8; }
    r3 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (Z || (N != V)) { _cfg_wr32((r4 + 0x14u), r1); }
    if (Z || (N != V)) { _cfg_wr8((r4 + 0x12u), r2); }
    goto L_00108bc8;
L_00108ba8:;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x12u), r2); }
    r3 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, r3, N, Z, C, V);
    if (N != V) { goto L_00108bc8; }
    _cfg_wr8((r4 + 0x13u), r2);
    _cfg_wr32((r4 + 0x14u), r1);
    _cfg_wr8((r4 + 0x12u), r2);
L_00108bc8:;
    r1 = 0x4e3cd4u;
    r0 = sp;
    r0 = __h18_call_0011c380(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00108bf0; }
    r0 = _cfg_rd16((r4 + 0x8u));
    _cfg_wr16(r4, r0);
    r0 = _cfg_rd16((r4 + 0xau));
    _cfg_wr16((r4 + 0x2u), r0);
L_00108bf0:;
    sp = (sp) + (0x10u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0012aaf4, 240)
extern "C" __attribute__((naked)) void engine_func_0012aaf4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d47f0 @ push {r4, r5, r6, r7, r8, sb, sl, lr}\n"
        ".inst 0xe1a06001 @ mov r6, r1\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xeb004910 @ bl #0x13cf50\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5960000 @ ldr r0, [r6]\n"
        ".inst 0xe3a02004 @ mov r2, #4\n"
        ".inst 0xe3a01f62 @ mov r1, #0x188\n"
        ".inst 0xe5903008 @ ldr r3, [r0, #8]\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xe12fff33 @ blx r3\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xe3a09000 @ mov sb, #0\n"
        ".inst 0x0a000012 @ beq #0x12ab80\n"
        ".inst 0xe1a07004 @ mov r7, r4\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xe1a08001 @ mov r8, r1\n"
        ".inst 0xe1a04009 @ mov r4, sb\n"
        ".inst 0xe1a03005 @ mov r3, r5\n"
        ".inst 0xe1a02007 @ mov r2, r7\n"
        ".inst 0xeb062a51 @ bl #0x2b5498\n"
        ".inst 0xe59f1088 @ ldr r1, [pc, #0x88]\n"
        ".inst 0xe5809148 @ str sb, [r0, #0x148]\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe5807174 @ str r7, [r0, #0x174]\n"
        ".inst 0xe5808178 @ str r8, [r0, #0x178]\n"
        ".inst 0xe5809170 @ str sb, [r0, #0x170]\n"
        ".inst 0xe5901008 @ ldr r1, [r0, #8]\n"
        ".inst 0xe1c12ddc @ ldrd r2, r3, [r1, #0xdc]\n"
        ".inst 0xe59110e4 @ ldr r1, [r1, #0xe4]\n"
        ".inst 0xe5801184 @ str r1, [r0, #0x184]\n"
        ".inst 0xe2801f5f @ add r1, r0, #0x17c\n"
        ".inst 0xe881000c @ stm r1, {r2, r3}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xe5902024 @ ldr r2, [r0, #0x24]\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe12fff32 @ blx r2\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a00000d @ beq #0x12abd8\n"
        ".inst 0xe594100c @ ldr r1, [r4, #0xc]\n"
        ".inst 0xe284000c @ add r0, r4, #0xc\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x10911000 @ addsne r1, r1, r0\n"
        ".inst 0x11a00006 @ movne r0, r6\n"
        ".inst 0x0a000002 @ beq #0x12abc4\n"
        ".inst 0xe5902000 @ ldr r2, [r0]\n"
        ".inst 0xe592200c @ ldr r2, [r2, #0xc]\n"
        ".inst 0xe12fff32 @ blx r2\n"
        ".inst 0xe5960000 @ ldr r0, [r6]\n"
        ".inst 0xe1a01004 @ mov r1, r4\n"
        ".inst 0xe590200c @ ldr r2, [r0, #0xc]\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xe12fff32 @ blx r2\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe8bd87f0 @ pop {r4, r5, r6, r7, r8, sb, sl, pc}\n"
        ".word 0x00420ca8 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0012b638, 240)
extern "C" u32 __h18_lift_0012b638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012b638");
extern "C" u32 __h18_lift_0012b638(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x1cu);
    r7 = r1;
    r8 = r0;
    r1 = _cfg_rd32((r0 + 0x4u));
    r3 = _cfg_rd32(r0);
    r3 = (r3) + (r1);
    r1 = (r1) - (0x1u);
    r3 = (r3) - (0x1u);
    r1 = (r3) & ~(r1);
    r1 = (r1) + (0x270u);
    _cfg_wr32(r0, r1);
    r1 = r7;
    r0 = __h18_call_0013d460(r0, r1, r2, r3);
    r6 = _cfg_rd32((r7 + 0xe0u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0012b720; }
    r11 = 0x10000002u;
    r9 = 0x0u;
    r10 = 0x1u;
L_0012b68c:;
    r1 = _cfg_rd32((r7 + 0xe4u));
    r0 = (r7) + (0xe4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1) + (r0); }
    r1 = _cfg_rd32((r7 + 0xc8u));
    if (Z) { r5 = r9; }
    r0 = (r7) + (0xc8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r1 = _cfg_rd32((r0 + (r4 << 2u)));
    r1 = _cfg_rd32((r5 + 0x30u));
    r0 = (r5) + (0x30u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    r1 = _cfg_rd32(r0);
    r0 = r8;
    r0 = __h18_call_0013d938(r0, r1, r2, r3);
    _cfg_wr8(sp, r10);
    r3 = (sp) + (0x8u);
    _cfg_wr8((sp + 0x1u), r10);
    _cfg_wr32((sp + 0x10u), r9);
    _cfg_wr32((sp + 0x14u), r9);
    _cfg_wr32((sp + 0x4u), r9);
    r2 = sp;
    r1 = r5;
    r0 = r8;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_0013c104(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_0012b68c; }
L_0012b720:;
    sp = (sp) + (0x1cu);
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

// DECOMP_FUNC(0x001324e8, 240)
extern "C" __attribute__((naked)) void func_001324e8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d47f0 @ push {r4, r5, r6, r7, r8, sb, sl, lr}\n"
        ".inst 0xe5900004 @ ldr r0, [r0, #4]\n"
        ".inst 0xe5916004 @ ldr r6, [r1, #4]\n"
        ".inst 0xe2809040 @ add sb, r0, #0x40\n"
        ".inst 0xe59000ac @ ldr r0, [r0, #0xac]\n"
        ".inst 0xe7802103 @ str r2, [r0, r3, lsl #2]\n"
        ".inst 0xe3a00002 @ mov r0, #2\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xeb064e40 @ bl #0x2c5e10\n"
        ".inst 0xe599106c @ ldr r1, [sb, #0x6c]\n"
        ".inst 0xe59fa0bc @ ldr sl, [pc, #0xbc]\n"
        ".inst 0xe7810104 @ str r0, [r1, r4, lsl #2]\n"
        ".inst 0xe1c60adc @ ldrd r0, r1, [r6, #0xac]\n"
        ".inst 0xe286407c @ add r4, r6, #0x7c\n"
        ".inst 0xe1500001 @ cmp r0, r1\n"
        ".inst 0x15900000 @ ldrne r0, [r0]\n"
        ".inst 0x15890000 @ strne r0, [sb]\n"
        ".inst 0xe1c609dc @ ldrd r0, r1, [r6, #0x9c]\n"
        ".inst 0xe1500001 @ cmp r0, r1\n"
        ".inst 0x15900000 @ ldrne r0, [r0]\n"
        ".inst 0x15890004 @ strne r0, [sb, #4]\n"
        ".inst 0xe8940090 @ ldm r4, {r4, r7}\n"
        ".inst 0xe59a5004 @ ldr r5, [sl, #4]\n"
        ".inst 0xe59a8000 @ ldr r8, [sl]\n"
        ".inst 0xe1540007 @ cmp r4, r7\n"
        ".inst 0x0a000009 @ beq #0x132578\n"
        ".inst 0xe08900c5 @ add r0, sb, r5, asr #1\n"
        ".inst 0xe3150001 @ tst r5, #1\n"
        ".inst 0x15902000 @ ldrne r2, [r0]\n"
        ".inst 0xe5941000 @ ldr r1, [r4]\n"
        ".inst 0x01a02008 @ moveq r2, r8\n"
        ".inst 0x17922008 @ ldrne r2, [r2, r8]\n"
        ".inst 0xe12fff32 @ blx r2\n"
        ".inst 0xe2844004 @ add r4, r4, #4\n"
        ".inst 0xe1540007 @ cmp r4, r7\n"
        ".inst 0x1afffff5 @ bne #0x132550\n"
        ".inst 0xe286408c @ add r4, r6, #0x8c\n"
        ".inst 0xe5ba8008 @ ldr r8, [sl, #8]!\n"
        ".inst 0xe8940090 @ ldm r4, {r4, r7}\n"
        ".inst 0xe59a5004 @ ldr r5, [sl, #4]\n"
        ".inst 0xe1540007 @ cmp r4, r7\n"
        ".inst 0x0a000009 @ beq #0x1325b8\n"
        ".inst 0xe08900c5 @ add r0, sb, r5, asr #1\n"
        ".inst 0xe3150001 @ tst r5, #1\n"
        ".inst 0x15902000 @ ldrne r2, [r0]\n"
        ".inst 0xe5941000 @ ldr r1, [r4]\n"
        ".inst 0x01a02008 @ moveq r2, r8\n"
        ".inst 0x17922008 @ ldrne r2, [r2, r8]\n"
        ".inst 0xe12fff32 @ blx r2\n"
        ".inst 0xe2844004 @ add r4, r4, #4\n"
        ".inst 0xe1540007 @ cmp r4, r7\n"
        ".inst 0x1afffff5 @ bne #0x132590\n"
        ".inst 0xe1c605dc @ ldrd r0, r1, [r6, #0x5c]\n"
        ".inst 0xe1500001 @ cmp r0, r1\n"
        ".inst 0x0a000002 @ beq #0x1325d0\n"
        ".inst 0xe5991080 @ ldr r1, [sb, #0x80]\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe5810000 @ str r0, [r1]\n"
        ".inst 0xe8bd87f0 @ pop {r4, r5, r6, r7, r8, sb, sl, pc}\n"
        ".word 0x00410338 @ bounded tail data\n"
    );
}
