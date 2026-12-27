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

extern "C" u32 __h18_call_00249b0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249b0c"); // 0x00249b0c
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60


extern "C" u32 __h18_call_002c31e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31e8"); // 0x002c31e8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290


extern "C" u32 __h18_call_001c34e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001c34e8"); // 0x001c34e8
extern "C" u32 __h18_call_0023a15c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a15c"); // 0x0023a15c
extern "C" u32 __h18_call_0023a270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a270"); // 0x0023a270
extern "C" u32 __h18_call_0023a358(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023a358"); // 0x0023a358
extern "C" u32 __h18_call_0023a390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a390"); // 0x0023a390
extern "C" u32 __h18_call_0023b834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023b834"); // 0x0023b834
extern "C" u32 __h18_call_0023bb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023bb2c"); // 0x0023bb2c
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_002adb54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002adb54"); // 0x002adb54
extern "C" u32 __h18_call_002adb84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002adb84"); // 0x002adb84
extern "C" u32 __h18_call_002adc74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adc74"); // 0x002adc74
extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc
extern "C" u32 __h18_call_002b5d0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5d0c"); // 0x002b5d0c
extern "C" u32 __h18_call_002b5f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5f84"); // 0x002b5f84
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bc300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc300"); // 0x002bc300
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_0033b97c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033b97c"); // 0x0033b97c
extern "C" u32 __h18_call_003525b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003525b8"); // 0x003525b8
extern "C" u32 __h18_call_00352d98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00352d98"); // 0x00352d98
extern "C" u32 __h18_call_00353458(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00353458"); // 0x00353458
extern "C" u32 __h18_call_00353760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00353760"); // 0x00353760
extern "C" u32 __h18_call_003537e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003537e8"); // 0x003537e8
extern "C" u32 __h18_call_003541e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003541e8"); // 0x003541e8
extern "C" u32 __h18_call_00354378(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00354378"); // 0x00354378
extern "C" u32 __h18_call_003544d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003544d4"); // 0x003544d4
extern "C" u32 __h18_call_00354660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00354660"); // 0x00354660
extern "C" u32 __h18_call_0035f9ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035f9ec"); // 0x0035f9ec


extern "C" u32 __h18_call_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8"); // 0x002c41e8
extern "C" u32 __h18_call_0034e350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034e350"); // 0x0034e350
extern "C" u32 __h18_call_0034f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f260"); // 0x0034f260
extern "C" u32 __h18_call_003518d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003518d0"); // 0x003518d0
extern "C" u32 __h18_call_003f6228(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f6228"); // 0x003f6228


extern "C" u32 __h18_call_0023a784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a784"); // 0x0023a784
extern "C" u32 __h18_call_0034eb88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034eb88"); // 0x0034eb88



extern "C" u32 __h18_call_00126e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00126e28"); // 0x00126e28
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_001a969c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("qcMain_func_001a969c"); // 0x001a969c
extern "C" u32 __h18_call_00215ba0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00215ba0"); // 0x00215ba0
extern "C" u32 __h18_call_00215bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00215bd8"); // 0x00215bd8
extern "C" u32 __h18_call_00239c50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_00239c50"); // 0x00239c50
extern "C" u32 __h18_call_0023a784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a784"); // 0x0023a784
extern "C" u32 __h18_call_0023a8bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a8bc"); // 0x0023a8bc
extern "C" u32 __h18_call_0023aac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023aac0"); // 0x0023aac0
extern "C" u32 __h18_call_0023d448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d448"); // 0x0023d448
extern "C" u32 __h18_call_0023dd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023dd94"); // 0x0023dd94
extern "C" u32 __h18_call_0023f554(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023f554"); // 0x0023f554
extern "C" u32 __h18_call_00240e04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00240e04"); // 0x00240e04
extern "C" u32 __h18_call_0024511c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024511c"); // 0x0024511c
extern "C" u32 __h18_call_00245198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245198"); // 0x00245198
extern "C" u32 __h18_call_00245318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245318"); // 0x00245318
extern "C" u32 __h18_call_00245394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245394"); // 0x00245394
extern "C" u32 __h18_call_002453e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002453e4"); // 0x002453e4
extern "C" u32 __h18_call_00249950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249950"); // 0x00249950
extern "C" u32 __h18_call_00249a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00249a44"); // 0x00249a44
extern "C" u32 __h18_call_00249b0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249b0c"); // 0x00249b0c
extern "C" u32 __h18_call_0024c740(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024c740"); // 0x0024c740
extern "C" u32 __h18_call_0024ddb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024ddb0"); // 0x0024ddb0
extern "C" u32 __h18_call_0025452c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025452c"); // 0x0025452c
extern "C" u32 __h18_call_002553c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002553c0"); // 0x002553c0
extern "C" u32 __h18_call_00262664(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00262664"); // 0x00262664
extern "C" u32 __h18_call_00269e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00269e54"); // 0x00269e54
extern "C" u32 __h18_call_0026a02c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("UIQuest_func_0026a02c"); // 0x0026a02c
extern "C" u32 __h18_call_00273ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273ec4"); // 0x00273ec4
extern "C" u32 __h18_call_00273fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273fa4"); // 0x00273fa4
extern "C" u32 __h18_call_002741cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002741cc"); // 0x002741cc
extern "C" u32 __h18_call_00276088(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276088"); // 0x00276088
extern "C" u32 __h18_call_0027db78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027db78"); // 0x0027db78
extern "C" u32 __h18_call_0027dbb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbb8"); // 0x0027dbb8
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_00287afc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287afc"); // 0x00287afc
extern "C" u32 __h18_call_002890d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002890d0"); // 0x002890d0
extern "C" u32 __h18_call_00289640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00289640"); // 0x00289640
extern "C" u32 __h18_call_0028d498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d498"); // 0x0028d498
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_0028fde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028fde4"); // 0x0028fde4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00296bd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296bd8"); // 0x00296bd8
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_00297688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00297688"); // 0x00297688
extern "C" u32 __h18_call_00299224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299224"); // 0x00299224
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002a8ab0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a8ab0"); // 0x002a8ab0
extern "C" u32 __h18_call_002a9acc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdModel_func_002a9acc"); // 0x002a9acc
extern "C" u32 __h18_call_002acac4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002acac4"); // 0x002acac4
extern "C" u32 __h18_call_002adf14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002adf14"); // 0x002adf14
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002ae464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae464"); // 0x002ae464
extern "C" u32 __h18_call_002ae4c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ae4c4"); // 0x002ae4c4
extern "C" u32 __h18_call_002b0908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b0908"); // 0x002b0908
extern "C" u32 __h18_call_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b47cc"); // 0x002b47cc
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b8a80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b8a80"); // 0x002b8a80
extern "C" u32 __h18_call_002b8adc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b8adc"); // 0x002b8adc
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002bbd40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bbd40"); // 0x002bbd40
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002bf8d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf8d4"); // 0x002bf8d4
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c3b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3b44"); // 0x002c3b44
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_002c8604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c8604"); // 0x002c8604
extern "C" u32 __h18_call_002d1a9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d1a9c"); // 0x002d1a9c
extern "C" u32 __h18_call_003384ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003384ac"); // 0x003384ac
extern "C" u32 __h18_call_0033b590(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033b590"); // 0x0033b590
extern "C" u32 __h18_call_0033b5c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033b5c4"); // 0x0033b5c4
extern "C" u32 __h18_call_00349348(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00349348"); // 0x00349348
extern "C" u32 __h18_call_0034e828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034e828"); // 0x0034e828
extern "C" u32 __h18_call_0034ee20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034ee20"); // 0x0034ee20
extern "C" u32 __h18_call_00356cb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356cb0"); // 0x00356cb0
extern "C" u32 __h18_call_00356d34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356d34"); // 0x00356d34
extern "C" u32 __h18_call_0035eccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035eccc"); // 0x0035eccc


extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 battle_func_002a84bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a84bc
extern "C" u32 camp_func_002c3b44(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3b44
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002bd610(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd610
extern "C" u32 engine_func_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0bcc
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 func_00245318(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00245318
extern "C" u32 ui_func_0023e4d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023e4d4
extern "C" u32 ui_func_00282b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00282b94
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98


extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 battle_func_002b89fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b89fc
extern "C" u32 battle_func_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf41c
extern "C" u32 battle_func_00337594(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00337594
extern "C" u32 camp_func_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a8a08
extern "C" u32 engine_func_00289640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289640
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_002c583c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c583c
extern "C" u32 func_001c34e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001c34e8
extern "C" u32 func_0023d448(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023d448
extern "C" u32 func_00245888(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00245888
extern "C" u32 func_002892a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002892a0
extern "C" u32 func_003842f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003842f4
extern "C" u32 script_vm_func_002458d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002458d4
extern "C" u32 script_vm_func_002d4dac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002d4dac
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002c615c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c615c


extern "C" void AsdModel_func_002a9acc();
extern "C" void UIQuest_func_0026a02c();
extern "C" void battle_func_0023f554();
extern "C" void battle_func_00249950();
extern "C" void battle_func_00249b0c();
extern "C" void battle_func_002931cc();
extern "C" void battle_func_002ae3f0();
extern "C" void battle_func_002ae464();
extern "C" void battle_func_002b8a80();
extern "C" void battle_func_002bf8d4();
extern "C" void camp_func_00249a44();
extern "C" void camp_func_0024ddb0();
extern "C" void camp_func_002890d0();
extern "C" void camp_func_0028d498();
extern "C" void camp_func_0028fde4();
extern "C" void camp_func_00297688();
extern "C" void camp_func_002a89e4();
extern "C" void camp_func_002ae4c4();
extern "C" void camp_func_002b9364();
extern "C" void camp_func_002bf6d0();
extern "C" void camp_func_003384ac();
extern "C" void camp_func_0033b97c();
extern "C" void engine_func_0023a358();
extern "C" void engine_func_0023bb2c();
extern "C" void engine_func_002a8ab0();
extern "C" void engine_func_002adc74();
extern "C" void engine_func_002b47cc();
extern "C" void engine_func_002b5d0c();
extern "C" void engine_func_002bad80();
extern "C" void engine_func_002bc300();
extern "C" void engine_func_002bf86c();
extern "C" void engine_func_002c1f28();
extern "C" void engine_func_002c31e8();
extern "C" void engine_func_002c3290();
extern "C" void engine_func_002c41e8();
extern "C" void engine_func_002c4b30();
extern "C" void engine_func_002c5ff4();
extern "C" void engine_func_00349348();
extern "C" void engine_func_0034e350();
extern "C" void engine_func_0034e828();
extern "C" void engine_func_003518d0();
extern "C" void engine_func_003525b8();
extern "C" void engine_func_00352d98();
extern "C" void engine_func_00353760();
extern "C" void engine_func_003541e8();
extern "C" void engine_func_00354378();
extern "C" void engine_func_003544d4();
extern "C" void engine_func_00354660();
extern "C" void func_00126e28();
extern "C" void func_0023a15c();
extern "C" void func_0023a270();
extern "C" void func_0023a390();
extern "C" void func_0023a784();
extern "C" void func_0023a8bc();
extern "C" void func_0023aac0();
extern "C" void func_0023b834();
extern "C" void func_0023dd94();
extern "C" void func_0024511c();
extern "C" void func_00245198();
extern "C" void func_00245394();
extern "C" void func_002453e4();
extern "C" void func_0024c740();
extern "C" void func_00262664();
extern "C" void func_00269e54();
extern "C" void func_002acac4();
extern "C" void func_002adb54();
extern "C" void func_002adb84();
extern "C" void func_002b0908();
extern "C" void func_002bbd40();
extern "C" void func_002c8604();
extern "C" void func_0033b590();
extern "C" void func_0033b5c4();
extern "C" void func_0034eb88();
extern "C" void func_0034ee20();
extern "C" void func_0034f260();
extern "C" void func_00353458();
extern "C" void func_003537e8();
extern "C" void func_00356cb0();
extern "C" void func_00356d34();
extern "C" void func_0035eccc();
extern "C" void func_0035f9ec();
extern "C" void func_003f6228();
extern "C" void nn_sdk_func_00239c50();
extern "C" void qcMain_func_001a969c();
extern "C" s32 script_vm_func_0019dfbc(void* work);
extern "C" void script_vm_func_00215ba0();
extern "C" void script_vm_func_00215bd8();
extern "C" void script_vm_func_00240e04();
extern "C" void script_vm_func_0025452c();
extern "C" void script_vm_func_002553c0();
extern "C" void script_vm_func_00273ec4();
extern "C" void script_vm_func_00273fa4();
extern "C" void script_vm_func_002741cc();
extern "C" void script_vm_func_00276088();
extern "C" void script_vm_func_0027db78();
extern "C" void script_vm_func_0027dbb8();
extern "C" void script_vm_func_00287afc();
extern "C" void script_vm_func_00296bd8();
extern "C" void script_vm_func_002971e4();
extern "C" void script_vm_func_00299224();
extern "C" void script_vm_func_002b5f84();
extern "C" void script_vm_func_002b66ec();
extern "C" void script_vm_func_002b6700();
extern "C" u32 script_vm_func_002b8b78(u32 request);
extern "C" void script_vm_func_002c0ba8();
extern "C" void script_vm_func_002d1a9c();
extern "C" void ui_func_0027dca0();
extern "C" void ui_func_002b8adc();
extern "C" void ui_func_002bf460();

// DECOMP_FUNC(0x003001e8, 144)
extern "C" u32 __h18_lift_003001e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003001e8");
extern "C" u32 __h18_lift_003001e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r5;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00300270; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { goto L_0030022c; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00300270; }
    goto L_00300254;
L_0030022c:;
    r2 = _cfg_rd32(r0);
    r1 = 0x15u;
    r2 = (r2) | (0x20000u);
    _cfg_wr32(r0, r2);
    r2 = 0x1u;
    r0 = r5;
    r0 = __h18_call_002553c0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00300270;
L_00300254:;
    r2 = _cfg_rd32(r0);
    r1 = 0x15u;
    r2 = (r2) | (0x40000u);
    _cfg_wr32(r0, r2);
    r2 = 0x2u;
    r0 = r5;
    r0 = __h18_call_002553c0(r0, r1, r2, r3);
L_00300270:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00309e90, 260)
extern "C" u32 __h18_lift_00309e90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00309e90");
extern "C" u32 __h18_lift_00309e90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r1 = (sp) + (0x38u);
    r4 = r0;
    { u32 _b = r1;
    r7 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x6eu;
    r0 = _cfg_rd32((sp + 0x48u));
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32(sp, r2);
    r8 = (r0) - (0xbu);
    r0 = _cfg_rd32((r4 + 0x4u));
    r11 = r3;
    r6 = r2;
    r3 = (r0) + (r5);
    r10 = _cfg_rd32((sp + 0x44u));
    r2 = 0xf5u;
    r1 = 0x39u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    r11 = 0x6fu;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = _cfg_rd32((r4 + 0x4u));
    if (!Z) { r2 = 0xf3u; }
    if (Z) { r2 = 0xf1u; }
    r3 = (r0) + (r5);
    r1 = 0x39u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r2 = 0xf4u; }
    r3 = (r0) + (r5);
    if (Z) { r2 = 0xf2u; }
    r1 = 0x39u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0xf7u; }
    if (Z) { r7 = 0xf6u; }
    r1 = r7;
    r0 = 0x39u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd16s((r2 + 0x2u));
    r2 = _cfg_rd16s(r2);
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    r1 = (r0) + ((r1 >> 28u));
    r1 = _cfg_asr32(r1, (_cfg_asr32(r1, 4u)) >= 32u ? 31u : (_cfg_asr32(r1, 4u)));
    r3 = (r1) * (r8);
    r1 = r6 + (r1 * r10);
    r0 = (r0) - (r3);
    r3 = (sp) + (0x8u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = r7;
    r1 = 0x39u;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002b0908(r0, r1, r2, r3);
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
// DECOMP_FUNC(0x00309f94, 72)
extern "C" u32 __h18_lift_00309f94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00309f94");
extern "C" u32 __h18_lift_00309f94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x104u);
    r4 = r0;
    r5 = r1;
    r1 = 0x100u;
    r0 = sp;
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r2 = 0x100u;
    r1 = sp;
    r0 = r5;
    r0 = __h18_call_002acac4(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_0035eccc(r0, r1, r2, r3);
    sp = (sp) + (0x104u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0030a3d4, 84)
extern "C" u32 engine_func_0030a3d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = battle_func_002bf41c(t0, 0u, 0u, 0u);
    if (t2 != 0x0u) {
        u32 t3 = ui_func_002c0ac8(t0, 0u, 0u, 0u);
        u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0x10u)));
        u32 t5 = ui_func_002c615c(t4, t1, 0u, 0u);
        u32 t6 = (0x0u - t5);
        *reinterpret_cast<u32*>((t3 + 0x60u)) = static_cast<u32>(t6);
    }
    return 0x1u;
}
// DECOMP_FUNC(0x0030a498, 100)
extern "C" u32 __h18_lift_0030a498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0030a498");
extern "C" u32 __h18_lift_0030a498(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030a4bc; }
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_0030a4f8; }
    goto L_0030a4f4;
L_0030a4bc:;
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r6 = 0x7u;
    r5 = 0x14u;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r2 = r5;
    r1 = r6;
    r0 = __h18_call_002a8ab0(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r0 + 0x78u), r1);
L_0030a4f4:;
    r0 = 0x0u;
L_0030a4f8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0030a824, 68)
extern "C" u32 engine_func_0030a824(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_002c3b44(a1, 0x8cu, a2, a3);
    u32 t1 = engine_func_002bd610(a0, a1, 0xeu, 0u);
    u32 t2 = (a1 + 0x4cu);
    u32 t3 = (a0 + 0xeu);
    u32 t4 = engine_func_002bd610(t3, t2, 0x12u, 0u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x36u)));
    *reinterpret_cast<u8*>((a1 + 0x76u)) = static_cast<u8>(t5);
    return t5;
}
// DECOMP_FUNC(0x0030a8ac, 104)
extern "C" u32 __h18_lift_0030a8ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0030a8ac");
extern "C" u32 __h18_lift_0030a8ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002741cc(r0, r1, r2, r3);
    r0 = __h18_call_0027db78(r0, r1, r2, r3);
    r0 = __h18_call_002b8a80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030a8dc; }
    r0 = __h18_call_0027dbb8(r0, r1, r2, r3);
    r0 = __h18_call_0027db78(r0, r1, r2, r3);
    r0 = __h18_call_00273fa4(r0, r1, r2, r3);
    r0 = __h18_call_00273ec4(r0, r1, r2, r3);
    r0 = __h18_call_00276088(r0, r1, r2, r3);
    goto L_0030a90c;
L_0030a8dc:;
    /* nop */
    r0 = __h18_call_002b8adc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0030a90c; }
    r0 = __h18_call_0027dbb8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0027db78(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002d1a9c(r0, r1, r2, r3);
L_0030a90c:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0030b154, 84)
extern "C" u32 __h18_lift_0030b154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0030b154");
extern "C" u32 __h18_lift_0030b154(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x1u;
    if (Z) { goto L_0030b198; }
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xc6u));
    _cfg_logic_f((r0) & ((((r4 & 0xFFu) >= 32u) ? 0u : (r5 << (r4 & 31u)))), N, Z);
    if (Z) { goto L_0030b198; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0030b198:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0030b1a8, 96)
extern "C" u32 __h18_lift_0030b1a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0030b1a8");
extern "C" u32 __h18_lift_0030b1a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030b1f8; }
    r0 = (r0) + (0xccu);
    r2 = _cfg_rd16((r0 + 0xe8u));
    r1 = _cfg_rd16s((r0 + 0xeau));
    r0 = 0x64u;
    r0 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r2))) * (static_cast<s32>(static_cast<s16>(r0))));
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0030b1f8; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0030b1f8:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0030b208, 76)
extern "C" u32 __h18_lift_0030b208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0030b208");
extern "C" u32 __h18_lift_0030b208(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0030b244; }
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xccu));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x1u; }
    if (!Z && (N == V)) { r0 = 0x0u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    goto L_0030b24c;
L_0030b244:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
L_0030b24c:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0030b5a0, 56)
extern "C" u32 engine_func_0030b5a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(static_cast<u16>(t0));
    u32 t3 = script_vm_func_002458d4(t2, 0u, 0u, 0u);
    u32 t4 = (t3 + t1);
    u32 t5 = static_cast<u32>(static_cast<u16>(t0));
    u32 t6 = func_00245888(t5, t4, 0u, 0u);
    return 0x1u;
}
// DECOMP_FUNC(0x0030b660, 72)
extern "C" u32 __h18_lift_0030b660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030b660");
extern "C" u32 __h18_lift_0030b660(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r5;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x1u;
    r1 = _cfg_rd16((r1 + 0xfau));
    r0 = (r1) & ((((r4 & 0xFFu) >= 32u) ? 0u : (r0 << (r4 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0030b7e8, 64)
extern "C" u32 ui_func_0030b7e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = battle_func_00337594(t1, t0, 0u, 0u);
    if (t2 == 0x0u) return t2;
    u32 t3 = ui_func_00293c98(t2, 0u, 0u, 0u);
    u32 t4 = (t3 + 0x4400u);
    u32 t5 = (t4 + 0x54u);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>(t5));
    u32 t7 = battle_func_0028df54(t6, 0u, 0u, 0u);
    return 0x1u;
}
// DECOMP_FUNC(0x0030bc00, 92)
extern "C" u32 battle_func_0030bc00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x5400u);
    u32 t1 = (t0 + 0x358u);
    u32 t2 = (a0 + 0x3400u);
    u32 t3 = (t2 + 0xf8u);
    *reinterpret_cast<u32*>(t1) = static_cast<u32>(0x0u);
    u32 t4 = battle_func_002a84bc(t3, t3, a2, a3);
    u32 t5 = (a0 + 0x5700u);
    u32 t6 = (t5 + 0x5eu);
    *reinterpret_cast<u8*>(t6) = static_cast<u8>(0x0u);
    return t4;
}
// DECOMP_FUNC(0x0030be4c, 88)
extern "C" u32 __h18_lift_0030be4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0030be4c");
extern "C" u32 __h18_lift_0030be4c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002890d0(r0, r1, r2, r3);
    r0 = __h18_call_0028d498(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_002890d0(r0, r1, r2, r3);
    r0 = __h18_call_0028d498(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z) { goto L_0030bea0; }
    r0 = _cfg_rd16((r6 + 0x26u));
    r1 = _cfg_rd16((r7 + 0x26u));
    r0 = (r0) - (r1);
L_0030bea0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0030bea4, 104)
extern "C" u32 __h18_lift_0030bea4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0030bea4");
extern "C" u32 __h18_lift_0030bea4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r5 = r1;
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r1 = _cfg_rd8((r6 + 0x58u));
    r2 = _cfg_rd8((r0 + 0x58u));
    r0 = (r1 >> 4u);
    r0 = _cfg_sub_f(r0, (r2 >> 4u), N, Z, C, V);
    if (!Z) { goto L_0030bf08; }
    r0 = (r1) & (0xfu);
    r1 = (r2) & (0xfu);
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0030bf08; }
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x98u));
    r1 = _cfg_rd16((r4 + 0x98u));
    r0 = (r0) - (r1);
L_0030bf08:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00310658, 132)
extern "C" u32 __h18_lift_00310658(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00310658");
extern "C" u32 __h18_lift_00310658(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (0xc00u);
    r0 = _cfg_rd32((r0 + 0xd38u));
    r6 = (r6) + (0x138u);
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00310684; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003106d4; }
    goto L_003106ac;
L_00310684:;
    r0 = _cfg_rd32((r4 + 0xd04u));
    r1 = 0x1bu;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x3cu;
    /* nop */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xd38u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r6, r0);
    goto L_003106d4;
L_003106ac:;
    r0 = _cfg_rd32((r4 + 0xd04u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003106d4; }
    r0 = 0x6u;
    _cfg_wr32((r4 + 0xd2cu), r0);
    r4 = (r4 + 0xd2cu);
    r1 = 0x0u;
    r5 = 0x2u;
    _cfg_wr32((r4 + 0xcu), r1);
L_003106d4:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00310c78, 60)
extern "C" u32 __h18_lift_00310c78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00310c78");
extern "C" u32 __h18_lift_00310c78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r0);
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r0;
    r3 = r2;
    r0 = r4;
    _cfg_wr32(sp, r2);
    r0 = __h18_call_002bf8d4(r0, r1, r2, r3);
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00310cb4, 76)
extern "C" u32 __h18_lift_00310cb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00310cb4");
extern "C" u32 __h18_lift_00310cb4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00310cd8; }
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_00310cfc; }
    goto L_00310cf8;
L_00310cd8:;
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = 0x1u;
    r4 = 0xau;
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r2 = r4;
    r1 = r5;
    r0 = __h18_call_002a8ab0(r0, r1, r2, r3);
L_00310cf8:;
    r0 = 0x0u;
L_00310cfc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00311180, 56)
extern "C" u32 engine_func_00311180(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x2u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t3 = script_vm_func_002d4dac(t2, t1, t0, 0u);
    return 0x1u;
}
// DECOMP_FUNC(0x00311fcc, 92)
extern "C" u32 __h18_lift_00311fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00311fcc");
extern "C" u32 __h18_lift_00311fcc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00312018; }
    r0 = (r0) + ((r4 << 1u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0xf2u));
    _cfg_logic_f((r0) & (0xfc00u), N, Z);
    if (!Z) { r1 = 0x2u; }
    if (!Z) { (void)_cfg_sub_f(r1, (r0 >> 10u), N, Z, C, V); }
    if (!Z) { goto L_00312018; }
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00312018:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003125a4, 88)
extern "C" u32 __h18_lift_003125a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003125a4");
extern "C" u32 __h18_lift_003125a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x0u;
    r0 = __h18_call_0033b590(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003125e4; }
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002453e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003125e4:;
    r2 = r5;
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_00245394(r0, r1, r2, r3);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00312854, 116)
extern "C" u32 __h18_lift_00312854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00312854");
extern "C" u32 __h18_lift_00312854(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = ((r4) & 0xFFFFu);
    r0 = __h18_call_003384ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (~(0x0u)); }
    if (Z) { goto L_003128bc; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = (~(0x0u));
    if (Z) { r1 = _cfg_rd16((r0 + 0x2u)); }
    if (Z) { goto L_003128b8; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd16((r0 + 0x4u)); }
    if (Z) { goto L_003128b8; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd16((r0 + 0x6u)); }
    if (Z) { goto L_003128b8; }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd16((r0 + 0x8u)); }
L_003128b8:;
    r0 = r1;
L_003128bc:;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00312c2c, 72)
extern "C" u32 engine_func_00312c2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = ui_func_00293c98(t1, 0u, 0u, 0u);
    u32 t3 = func_00245318(t2, 0x9u, 0u, 0u);
    u32 t4 = Tbb_GetPayloadData(t3, 0u, 0u, 0u);
    u32 t5 = (t0 + (t0 << 0x1u));
    u32 t6 = (t4 + (t5 << 0x2u));
    u32 t7 = (t6 + (t1 << 0x1u));
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u16*>(t7));
    u32 t9 = battle_func_0028df54(t8, t5, 0u, 0u);
    return 0x1u;
}
// DECOMP_FUNC(0x00312dc8, 68)
extern "C" u32 camp_func_00312dc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = func_00245318(t0, 0x11u, 0u, 0u);
    u32 t2 = Tbb_GetPayloadData(t1, 0u, 0u, 0u);
    u32 t3 = Tbb_GetRowCount(t1, 0u, 0u, 0u);
    u32 t4 = (t3 - 0x1u);
    u32 t5 = static_cast<u32>(static_cast<u16>(t4));
    u32 t6 = engine_func_002c0bcc(t5, 0u, 0u, 0u);
    u32 t7 = (t2 + (t6 << 0x1u));
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u16*>(t7));
    u32 t9 = battle_func_0028df54(t8, 0u, 0u, 0u);
    return 0x1u;
}
// DECOMP_FUNC(0x003131e8, 200)
extern "C" u32 __h18_lift_003131e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003131e8");
extern "C" u32 __h18_lift_003131e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r4 = r1;
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r2 = _cfg_rd16((r5 + 0x26u));
    r1 = r0;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r2);
    r1 = _cfg_rd16((r1 + 0x26u));
    _cfg_wr32((sp + 0xcu), r0);
    r8 = sp;
    r7 = (sp) + (0x8u);
    r0 = r2;
    _cfg_wr32((sp + 0x8u), r1);
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x63u; }
    if (!Z) { r4 = 0x0u; }
    if (!Z) { goto L_00313260; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_0024c740(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x2cu));
L_00313260:;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x63u; }
    if (!Z) { r1 = 0x0u; }
    if (!Z) { goto L_00313290; }
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_0024c740(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2cu));
L_00313290:;
    r0 = _cfg_sub_f(r6, r5, N, Z, C, V);
    if (Z) { r0 = _cfg_sub_f(r4, r1, N, Z, C, V); }
    if (!Z) { goto L_003132a8; }
    r1 = r7;
    r0 = r8;
    r0 = __h18_call_00249950(r0, r1, r2, r3);
L_003132a8:;
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003132b0, 76)
extern "C" u32 __h18_lift_003132b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003132b0");
extern "C" u32 __h18_lift_003132b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_00249a44(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16((r5 + 0x26u));
    r0 = __h18_call_0024c740(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16((r4 + 0x26u));
    r0 = __h18_call_0024c740(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_003132f8; }
    r0 = _cfg_rd16((r4 + 0x26u));
    r1 = _cfg_rd16((r5 + 0x26u));
    r0 = (r0) - (r1);
L_003132f8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003132fc, 84)
extern "C" u32 __h18_lift_003132fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003132fc");
extern "C" u32 __h18_lift_003132fc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r5 = r1;
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x59u));
    r1 = _cfg_rd8((r6 + 0x59u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0031334c; }
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b47cc(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x98u));
    r1 = _cfg_rd16((r4 + 0x98u));
    r0 = (r0) - (r1);
L_0031334c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00313350, 76)
extern "C" u32 __h18_lift_00313350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00313350");
extern "C" u32 __h18_lift_00313350(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r5 = r1;
    r0 = __h18_call_0028fde4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_0028fde4(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_00313398; }
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_002ae4c4(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002ae4c4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x54u));
    r1 = _cfg_rd8((r4 + 0x54u));
    r0 = (r0) - (r1);
L_00313398:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003133c8, 84)
extern "C" u32 __h18_lift_003133c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003133c8");
extern "C" u32 __h18_lift_003133c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16(r0);
    r5 = r1;
    r0 = __h18_call_002ae4c4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002ae4c4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x55u));
    r1 = _cfg_rd8((r6 + 0x55u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00313418; }
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_002ae4c4(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002ae4c4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x54u));
    r1 = _cfg_rd8((r4 + 0x54u));
    r0 = (r0) - (r1);
L_00313418:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00316eac, 72)
extern "C" u32 __h18_lift_00316eac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00316eac");
extern "C" u32 __h18_lift_00316eac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = r1;
    if (Z) { goto L_00316ec8; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00316ee4; }
L_00316ec8:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00316eec; }
    r0 = r4;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00316eec; }
L_00316ee4:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00316eec:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00316ef4, 56)
extern "C" u32 __h18_lift_00316ef4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00316ef4");
extern "C" u32 __h18_lift_00316ef4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r1 = _cfg_asr32(r4, 31u);
    r2 = (r4) + ((r1 >> 27u));
    r1 = _cfg_asr32(r2, 5u);
    r2 = (r2) & ~(0x1fu);
    r0 = (r0) + ((r1 << 2u));
    r2 = (r4) - (r2);
    r0 = _cfg_rd32((r0 + 0xcd8u));
    r1 = 0x1u;
    r0 = (r0) & (((r2 >= 32u) ? 0u : (r1 << (r2 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00316f2c, 96)
extern "C" u32 script_vm_func_00316f2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<s32>(a0) >> (0x1fu));
    u32 t2 = (a0 + (t1 >> 0x1bu));
    u32 t3 = static_cast<u32>(static_cast<s32>(t2) >> (0x5u));
    u32 t4 = (t2 & ~(0x1fu));
    u32 t5 = (t0 + (t3 << 0x2u));
    u32 t6 = (a0 - t4);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t5 + 0xcd8u)));
    u32 t8 = (0x1u << t6);
    u32 t9 = (a1 == 0x0u) ? ((t7 & ~(t8))) : (t8);
    if (a1 == 0x0u) { *reinterpret_cast<u32*>((t5 + 0xcd8u)) = static_cast<u32>(t9); }
    if (a1 == 0x0u) return t9;
    u32 t10 = (t5 + 0xc00u);
    u32 t11 = (t10 + 0xd8u);
    u32 t12 = ((t7 & t9) == 0u) ? ((t9 | t7)) : (t9);
    if ((t7 & t9) == 0u) { *reinterpret_cast<u32*>(t11) = static_cast<u32>(t12); }
    return t12;
}
// DECOMP_FUNC(0x00316f8c, 56)
extern "C" u32 camp_func_00316f8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2cu, 0x2u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a0 >= t2) ? (0x0u) : (t2);
    u32 t4 = (a0 < t2) ? ((t1 + (a0 << 0x5u))) : (t3);
    return t4;
}
// DECOMP_FUNC(0x00316fc4, 56)
extern "C" u32 camp_func_00316fc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2fu, 0x2u, a2, a3);
    u32 t1 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t2 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t3 = (a0 >= t2) ? (0x0u) : (t2);
    u32 t4 = (a0 < t2) ? ((t1 + (a0 << 0x4u))) : (t3);
    return t4;
}
// DECOMP_FUNC(0x00317ed8, 72)
extern "C" u32 __h18_lift_00317ed8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00317ed8");
extern "C" u32 __h18_lift_00317ed8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_00317f14; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_00317f14; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (Z) { goto L_00317f14; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x4u; }
    if (!Z) { goto L_00317f18; }
L_00317f14:;
    r0 = __h18_call_002c8604(r0, r1, r2, r3);
L_00317f18:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00317f34, 76)
extern "C" u32 __h18_lift_00317f34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00317f34");
extern "C" u32 __h18_lift_00317f34(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x0u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((sp + 0x8u), r1);
    r1 = 0xcu;
    r0 = sp;
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = __h18_call_001a969c(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00318658, 124)
extern "C" u32 __h18_lift_00318658(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00318658");
extern "C" u32 __h18_lift_00318658(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x2u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x0u;
    r0 = __h18_call_0033b5c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003186b0; }
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_00245198(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003186b0:;
    r0 = (r4) & (0xffu);
    _cfg_wr32(sp, r0);
    r3 = r7;
    r2 = r5;
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_0024511c(r0, r1, r2, r3);
    r0 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031c314, 56)
extern "C" u32 engine_func_0031c314(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t2 = (t0 + (t1 << 0x1u));
    u32 t3 = (t2 + 0xd00u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u16*>((t3 + 0x5cu)));
    u32 t5 = (t4 == 0x0u) ? (0x1u) : (t4);
    u32 t6 = (t4 != 0x0u) ? (0x0u) : (t5);
    u32 t7 = battle_func_0028df54(t6, 0u, 0u, 0u);
    return 0x1u;
}
// DECOMP_FUNC(0x0031c3e0, 56)
extern "C" u32 engine_func_0031c3e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00289640(a0, a1, a2, a3);
    if (t0 == 0x0u) {
        u32 t1 = engine_func_002c583c(0x0u, 0u, 0u, 0u);
        u32 t2 = func_002892a0(t1, 0u, 0u, 0u);
        u32 t3 = func_003842f4(t2, 0u, 0u, 0u);
    }
    u32 t4 = battle_func_002b89fc(t0, 0u, 0u, 0u);
    u32 t5 = (t4 == 0x0u) ? (0x1u) : (t4);
    u32 t6 = (t4 != 0x0u) ? (0x0u) : (t5);
    return t6;
}
// DECOMP_FUNC(0x0031c418, 124)
extern "C" u32 __h18_lift_0031c418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0031c418");
extern "C" u32 __h18_lift_0031c418(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = ((r0) & 0xFFFFu);
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0031c468; }
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_00349348(r0, r1, r2, r3);
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_0031c490; }
    r0 = __h18_call_0026a02c(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_00215bd8(r0, r1, r2, r3);
L_0031c468:;
    /* nop */
    r0 = __h18_call_00215ba0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0031c490; }
    r0 = __h18_call_00296bd8(r0, r1, r2, r3);
    r0 = 0x90u;
    /* nop */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x1u;
L_0031c490:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031cc6c, 56)
extern "C" u32 engine_func_0031cc6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = (t1 + 0x4000u);
    u32 t3 = (t2 + 0x4a0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(t3));
    u32 t5 = (static_cast<s32>(t0) > static_cast<s32>(0x0u)) ? ((t4 | 0x80000u)) : (t4);
    u32 t6 = (static_cast<s32>(t0) <= static_cast<s32>(0x0u)) ? ((t5 & ~(0x80000u))) : (t5);
    *reinterpret_cast<u32*>(t3) = static_cast<u32>(t6);
    return 0x1u;
}
// DECOMP_FUNC(0x0031cd00, 72)
extern "C" u32 __h18_lift_0031cd00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0031cd00");
extern "C" u32 __h18_lift_0031cd00(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r4;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031cd38; }
    r0 = _cfg_rd32(r0);
    r0 = (r0) & (0x10000u); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    goto L_0031cd40;
L_0031cd38:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
L_0031cd40:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031cdb4, 76)
extern "C" u32 engine_func_0031cdb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = ui_func_00293c98(t1, 0u, 0u, 0u);
    u32 t3 = ui_func_00282b94(t2, t0, 0u, 0u);
    if (t3 != 0x0u) {
        u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(t3));
        u32 t5 = (static_cast<s32>(t1) > static_cast<s32>(0x0u)) ? ((t4 | 0x10000u)) : (t4);
        u32 t6 = (static_cast<s32>(t1) <= static_cast<s32>(0x0u)) ? ((t5 & ~(0x10000u))) : (t5);
        *reinterpret_cast<u32*>(t3) = static_cast<u32>(t6);
    }
    return 0x1u;
}
// DECOMP_FUNC(0x0031ce00, 60)
extern "C" u32 __h18_lift_0031ce00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0031ce00");
extern "C" u32 __h18_lift_0031ce00(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (~(0x0u));
    r0 = __h18_call_00297688(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_0031ce2c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r4 = 0x1u; }
    if (Z) { goto L_0031ce2c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r4 = 0x2u; }
L_0031ce2c:;
    r0 = r4;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031e438, 200)
extern "C" u32 __h18_lift_0031e438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0031e438");
extern "C" u32 __h18_lift_0031e438(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, lr);
    r4 = r0;
    r6 = r2;
    r8 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x2cu));
    r5 = r1;
    r7 = sp;
    r0 = _cfg_rd32((r0 + 0x8u));
    { u32 _a = (r0 + 0xd0u); u32 _wb = (r0 + 0xd0u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    _cfg_wr32(sp, r0);
    if (Z) { goto L_0031e4fc; }
    r0 = r1;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = r5;
    r0 = r7;
    r0 = __h18_call_002c31e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0031e4fc; }
    r1 = _cfg_rd32(sp);
    r0 = (r0) - (r1);
    r0 = (r0) - (0x1cu);
    r1 = _cfg_asr32(r0, 4u);
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0031e4fc; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    r2 = (r0) + (0x17cu);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!Z) { r8 = (r2) + ((r1 << 3u)); }
    if (!Z) { goto L_0031e4f8; }
    r0 = _cfg_rd32((r0 + 0x8u));
    { u32 _a = (r0 + 0xd0u); u32 _wb = (r0 + 0xd0u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r8 = 0x0u; }
    if (Z) { goto L_0031e4f8; }
    r0 = (r0) + ((r1 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (r1) + (r0); }
L_0031e4f8:;
    _cfg_wr8((r8 + 0x4u), r6);
L_0031e4fc:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031f0a0, 132)
extern "C" u32 __h18_lift_0031f0a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0031f0a0");
extern "C" u32 __h18_lift_0031f0a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    if (Z) { r4 = 0x7u; }
    if (Z) { goto L_0031f0d0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r4 = 0xau; }
    if (Z) { goto L_0031f0d0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r4 = 0xbu; }
L_0031f0d0:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0031f114; }
    r0 = (r0) + ((r4 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
    if (N != V) { r0 = 0x0u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0031f11c;
L_0031f114:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
L_0031f11c:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0031f4e8, 96)
extern "C" u32 engine_func_0031f4e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = ui_func_00293c98(t1, 0u, 0u, 0u);
    u32 t3 = ui_func_00282b94(t2, t0, 0u, 0u);
    if (t3 != 0x0u) {
        u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0x270u)));
        u32 t5 = (t3 + 0x270u);
        u32 t6 = (t3 + (t4 << 0x2u));
        *reinterpret_cast<u32*>((t6 + 0x258u)) = static_cast<u32>(t1);
        u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>(t5));
        u32 t8 = (t7 + 0x1u);
        *reinterpret_cast<u32*>(t5) = static_cast<u32>(t8);
        u32 t9 = (static_cast<s32>(t8) > static_cast<s32>(0x5u)) ? (0x0u) : (t8);
        if (static_cast<s32>(t8) > static_cast<s32>(0x5u)) { *reinterpret_cast<u32*>(t5) = static_cast<u32>(t9); }
    }
    return 0x1u;
}
// DECOMP_FUNC(0x00322cf0, 76)
extern "C" u32 __h18_lift_00322cf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00322cf0");
extern "C" u32 __h18_lift_00322cf0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x0u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((sp + 0x8u), r1);
    r1 = 0xcu;
    r0 = sp;
    { u32 _a = sp; _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    r0 = __h18_call_001a969c(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003230d4, 132)
extern "C" u32 __h18_lift_003230d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003230d4");
extern "C" u32 __h18_lift_003230d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    if (Z) { r4 = 0x7u; }
    if (Z) { goto L_00323104; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r4 = 0xau; }
    if (Z) { goto L_00323104; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r4 = 0xbu; }
L_00323104:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00323148; }
    r0 = (r0) + ((r4 << 1u));
    r0 = _cfg_rd16s((r0 + 0x72u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x1u; }
    if (!Z && (N == V)) { r0 = 0x0u; }
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00323150;
L_00323148:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
L_00323150:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003235b4, 68)
extern "C" u32 engine_func_003235b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = ui_func_00293c98(t1, 0u, 0u, 0u);
    u32 t3 = ui_func_00282b94(t2, t0, 0u, 0u);
    if (t3 != 0x0u) {
        u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0x274u)));
        u32 t5 = (t4 + t1);
        *reinterpret_cast<u32*>((t3 + 0x274u)) = static_cast<u32>(t5);
    }
    return 0x1u;
}
// DECOMP_FUNC(0x0032361c, 68)
extern "C" u32 camp_func_0032361c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = func_00245318(t1, 0xfu, 0u, 0u);
    u32 t3 = Tbb_GetPayloadData(t2, 0u, 0u, 0u);
    u32 t4 = Tbb_GetRowCount(t2, 0u, 0u, 0u);
    u32 t5 = (t3 + (t0 << 0x1u));
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u16*>(t5));
    u32 t7 = battle_func_0028df54(t6, 0u, 0u, 0u);
    return 0x1u;
}
// DECOMP_FUNC(0x0032405c, 88)
extern "C" u32 __h18_lift_0032405c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0032405c");
extern "C" u32 __h18_lift_0032405c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032408c; }
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_003240b0; }
    goto L_003240ac;
L_0032408c:;
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = 0x9u;
    /* nop */
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r2 = r4;
    r1 = r5;
    r0 = __h18_call_002a8ab0(r0, r1, r2, r3);
L_003240ac:;
    r0 = 0x0u;
L_003240b0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00324334, 136)
extern "C" u32 __h18_lift_00324334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00324334");
extern "C" u32 __h18_lift_00324334(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0x5u;
    r0 = __h18_call_00245318(r0, r1, r2, r3);
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    r1 = 0x0u;
    if (Z) { goto L_00324380; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { goto L_00324390; }
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003243ac; }
    goto L_003243a0;
L_00324380:;
    r1 = (r4) + ((r4 << 1u));
    r0 = (r0) + ((r1 << 1u));
    r1 = _cfg_rd16(r0);
    goto L_003243ac;
L_00324390:;
    r1 = (r4) + ((r4 << 1u));
    r0 = (r0) + ((r1 << 1u));
    r1 = _cfg_rd16((r0 + 0x2u));
    goto L_003243ac;
L_003243a0:;
    r1 = (r4) + ((r4 << 1u));
    r0 = (r0) + ((r1 << 1u));
    r1 = _cfg_rd16((r0 + 0x4u));
L_003243ac:;
    r0 = r1;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003289a8, 88)
extern "C" u32 __h18_lift_003289a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003289a8");
extern "C" u32 __h18_lift_003289a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003289d8; }
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_003289fc; }
    goto L_003289f8;
L_003289d8:;
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r5 = 0x8u;
    /* nop */
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r2 = r4;
    r1 = r5;
    r0 = __h18_call_002a8ab0(r0, r1, r2, r3);
L_003289f8:;
    r0 = 0x0u;
L_003289fc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00328bd4, 56)
extern "C" u32 __h18_lift_00328bd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00328bd4");
extern "C" u32 __h18_lift_00328bd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r3 = r2;
    r2 = _cfg_rd32((r0 + 0x4u));
    r12 = r1;
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x18u), r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = r12;
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32(sp, r1);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002a9acc(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00333850, 100)
// 20 unreachable trailing bytes emitted as literal/data words.
extern "C" u32 __h18_lift_00333850(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00333850");
extern "C" u32 __h18_lift_00333850(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x1u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_00333884; }
    r0 = 0x4c53c4u;
    r1 = _cfg_rd32((r0 + 0x1cu));
    r0 = 0x0u;
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x20u), N, Z); }
    if (Z) { goto L_00333888; }
L_00333880:;
    r0 = 0x1u;
L_00333884:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00333888:;
    r1 = 0x4c53c4u;
    r1 = _cfg_rd32((r1 + 0x3cu));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x20u), N, Z); }
    if (!Z) { goto L_00333880; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00333910, 728)
extern "C" u32 __h18_lift_00333910(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00333910");
extern "C" u32 __h18_lift_00333910(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r0 = __h18_call_00240e04(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r3 = r0; _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_00333be0; }
    r0 = _cfg_rd8((r5 + 0x2u));
    _cfg_logic_f((r0) & (r4), N, Z);
    r0 = _cfg_rd8((r3 + 0x7u));
    if (Z) { goto L_00333950; }
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_00333964; }
    goto L_00333be0;
L_00333950:;
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { r0 = 0x11u; }
    if (!Z) { goto L_00333b68; }
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { goto L_00333be0; }
L_00333964:;
    r0 = (r3) + (0x164u);
    r12 = 0x0u;
    r2 = _cfg_rd16((r0 + 0x8u));
    r0 = (r3) + (0x16cu);
    r4 = 0x0u;
    r5 = _cfg_rd16((r0 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r12 = 0x1u; }
    r1 = 0x2u;
L_00333988:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r5 = _cfg_rd16((r0 + 0x10u));
    r0 = (r0 + 0x10u);
    if (!Z) { r12 = (r12) + (0x1u); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r5 = _cfg_rd16((r0 + 0x8u));
    if (!Z) { r4 = (r4) + (0x1u); }
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00333988; }
    r1 = 0x194u;
    r0 = (r12) + (r4);
    r1 = _cfg_rd16((r1 + r3));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd8((r3 + 0x6u));
    if (!Z) { r0 = (r0) + (0x1u); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003339e4; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00333a9c; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_00333ad0; }
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (!Z) { goto L_00333be0; }
    goto L_00333bb0;
L_003339e4:;
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_00333a10; }
    (void)_cfg_sub_f(r2, 0x7u, N, Z, C, V);
    if (Z) { goto L_00333a10; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_00333a44; }
    (void)_cfg_sub_f(r2, 0x6u, N, Z, C, V);
    if (Z) { goto L_00333b64; }
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    if (Z) { goto L_00333a78; }
    goto L_00333be0;
L_00333a10:;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x12u; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x13u; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x14u; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x15u; }
    if (Z) { goto L_00333b68; }
    goto L_00333be0;
L_00333a44:;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x2eu; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x2fu; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x30u; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x31u; }
    if (Z) { goto L_00333b68; }
    goto L_00333be0;
L_00333a78:;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00333b90; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00333b98; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00333ba0; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_00333be0; }
    goto L_00333ba8;
L_00333a9c:;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x16u; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x17u; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x18u; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x19u; }
    if (Z) { goto L_00333b68; }
    goto L_00333be0;
L_00333ad0:;
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_00333afc; }
    (void)_cfg_sub_f(r2, 0x7u, N, Z, C, V);
    if (Z) { goto L_00333afc; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_00333b30; }
    (void)_cfg_sub_f(r2, 0x6u, N, Z, C, V);
    if (Z) { goto L_00333b64; }
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    if (Z) { goto L_00333b6c; }
    goto L_00333be0;
L_00333afc:;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x1au; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x1bu; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x1cu; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x1du; }
    if (Z) { goto L_00333b68; }
    goto L_00333be0;
L_00333b30:;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x1eu; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x1fu; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x20u; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x21u; }
    if (Z) { goto L_00333b68; }
    goto L_00333be0;
L_00333b64:;
    r0 = 0x29u;
L_00333b68:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00333b6c:;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00333b90; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00333b98; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00333ba0; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_00333be0; }
    goto L_00333ba8;
L_00333b90:;
    r0 = 0x2au;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00333b98:;
    r0 = 0x2bu;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00333ba0:;
    r0 = 0x2cu;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00333ba8:;
    r0 = 0x2du;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00333bb0:;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x34u; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x35u; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x36u; }
    if (Z) { goto L_00333b68; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x37u; }
    if (Z) { goto L_00333b68; }
L_00333be0:;
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0033522c, 288)
extern "C" u32 __h18_lift_0033522c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033522c");
extern "C" u32 __h18_lift_0033522c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x8u;
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x9u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r4 = 0x9u; }
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x9u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { r4 = (r4) + (0x1u); }
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x9u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (!Z) { r4 = (r4) + (0x1u); }
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x9u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { r4 = (r4) + (0x1u); }
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x9u));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { r4 = (r4) + (0x1u); }
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x9u));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { r4 = (r4) + (0x1u); }
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x9u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { r4 = (r4) + (0x1u); }
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0xau));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r4 = (r4) + (0x1u); }
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0xau));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r4 = (r4) + (0x1u); }
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0xau));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { r4 = (r4) + (0x1u); }
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0xau));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (!Z) { r4 = (r4) + (0x1u); }
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0xau));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { r4 = (r4) + (0x1u); }
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0xau));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { r4 = (r4) + (0x1u); }
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0xau));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { r4 = (r4) + (0x1u); }
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0xau));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { r4 = (r4) + (0x1u); }
    r0 = __h18_call_0023f554(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0xbu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r4 = (r4) + (0x1u); }
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (!Z && (N == V)) { r4 = 0x18u; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = (r0) + (0x9000u);
    _cfg_wr8((r0 + 0x10bu), r4);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00337d98, 60)
extern "C" u32 camp_func_00337d98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_002a8a08(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x9100u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0x8u)));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0x9u)));
    u32 t4 = static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0xau)));
    u32 t5 = (static_cast<s32>(t2) >= static_cast<s32>(0x0u)) ? (0x1u) : (0x0u);
    u32 t6 = (static_cast<s32>(t3) >= static_cast<s32>(0x0u)) ? ((t5 + 0x1u)) : (t5);
    u32 t7 = (static_cast<s32>(t4) >= static_cast<s32>(0x0u)) ? ((t6 + 0x1u)) : (t6);
    return t7;
}
// DECOMP_FUNC(0x0033b80c, 64)
// 12 unreachable trailing bytes emitted as literal/data words.
extern "C" u32 __h18_lift_0033b80c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033b80c");
extern "C" u32 __h18_lift_0033b80c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x38u);
    r0 = r4;
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033b838; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = 0x0u;
    _cfg_wr32(r4, r0);
L_0033b838:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
    return r0;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0033bb28, 108)
extern "C" u32 __h18_lift_0033bb28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033bb28");
extern "C" u32 __h18_lift_0033bb28(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd16((r0 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x2cu));
    r0 = (r0 << 11u);
    r0 = (r0 >> 25u);
    r0 = __h18_call_0033b97c(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0xbu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0xdu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x6u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033bb7c; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (N == V) { goto L_0033bb88; }
    goto L_0033bb84;
L_0033bb7c:;
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (N == V) { goto L_0033bb88; }
L_0033bb84:;
    r4 = (r4) + (0xcu);
L_0033bb88:;
    r0 = (r6) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + 0x2u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003400a4, 544)
extern "C" u32 __h18_lift_003400a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003400a4");
extern "C" u32 __h18_lift_003400a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 32u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, r8);
    _cfg_wr32(sp + 24u, r9);
    _cfg_wr32(sp + 28u, lr);
    r12 = r0;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    r0 = _cfg_rd8((r2 + 0x6au));
    r6 = r2;
    r5 = r8;
    r4 = r8;
    if (Z) { goto L_00340100; }
    r2 = _cfg_rd16((r6 + 0x64u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r2 = _cfg_rd8((r6 + 0x68u));
    if (!Z) { r5 = 0x1u; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r2 = _cfg_rd16((r6 + 0x66u));
    if (!Z) { r5 = (r5) | (0x1u); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r2 = _cfg_rd8((r6 + 0x69u));
    if (!Z) { r5 = (r5) | (0x2u); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) | (0x2u); }
    _cfg_logic_f((r0) & (0x7fu), N, Z);
    if (!Z) { r5 = (r5) | (0x4u); }
L_00340100:;
    r0 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r5 = (r5) | (0x4u); }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r9 = 0x0u;
    if (N == V) { goto L_003401cc; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    _cfg_logic_f((r5) & (0x1u), N, Z);
    r7 = r0;
    if (Z) { goto L_00340148; }
    r0 = _cfg_rd16((r7 + 0x72u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_00340148; }
    r0 = r7;
    r0 = __h18_call_00262664(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0x2au));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r4 = 0x1u; }
L_00340148:;
    _cfg_logic_f((r5) & (0x2u), N, Z);
    if (Z) { goto L_0034016c; }
    r0 = _cfg_rd16((r7 + 0x72u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_0034016c; }
    r0 = _cfg_rd16s((r7 + 0x2cu));
    r1 = _cfg_rd16s((r7 + 0x1eu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r4 = (r4) | (0x2u); }
L_0034016c:;
    _cfg_logic_f((r5) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r5) & (0x2u), N, Z); }
    if (Z) { goto L_0034019c; }
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (Z) { goto L_00340194; }
    _cfg_logic_f((r4) & (0x2u), N, Z);
    if (!Z) { goto L_0034019c; }
    r4 = (r4) | (0x2u);
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (!Z) { goto L_0034019c; }
L_00340194:;
    _cfg_logic_f((r4) & (0x2u), N, Z);
    if (!Z) { r4 = (r4) | (0x1u); }
L_0034019c:;
    _cfg_logic_f((r5) & (0x4u), N, Z);
    if (Z) { goto L_003402b4; }
    _cfg_wr16(sp, r9);
    r0 = _cfg_rd8((r6 + 0x6au));
    r1 = (r0) & (0x7fu);
    r0 = sp;
    r0 = __h18_call_0023dd94(r0, r1, r2, r3);
    r0 = _cfg_rd16(sp);
    r1 = _cfg_rd16((r7 + 0x72u));
    _cfg_logic_f((r0) & (r1), N, Z);
    if (Z) { goto L_003402b4; }
    goto L_003402b0;
L_003401cc:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = r12;
    if (Z) { goto L_00340204; }
    r0 = __h18_call_0025452c(r0, r1, r2, r3);
L_003401dc:;
    r7 = r0; _cfg_logic_f(r7, N, Z);
    if (Z) { r0 = 0x3u; }
    if (Z) { goto L_003402c0; }
    _cfg_logic_f((r5) & (0x1u), N, Z);
    if (Z) { goto L_0034022c; }
    r0 = _cfg_rd16((r7 + 0x44u));
    r0 = (r0) & ~(0xfb00u);
    r0 = (r0) & ~(0xf9u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00340218; }
    goto L_0034022c;
L_00340204:;
    /* nop */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003401dc;
L_00340218:;
    r0 = r7;
    r0 = __h18_call_00269e54(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0x2au));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r4 = 0x1u; }
L_0034022c:;
    _cfg_logic_f((r5) & (0x2u), N, Z);
    if (Z) { goto L_00340254; }
    r0 = _cfg_rd16((r7 + 0x44u));
    r0 = (r0) & ~(0xfb00u);
    r0 = (r0) & ~(0xf9u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00340254; }
    r0 = _cfg_rd16s((r7 + 0x2cu));
    r1 = _cfg_rd16s((r7 + 0x10u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r4 = (r4) | (0x2u); }
L_00340254:;
    _cfg_logic_f((r5) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r5) & (0x2u), N, Z); }
    if (Z) { goto L_00340284; }
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (Z) { goto L_0034027c; }
    _cfg_logic_f((r4) & (0x2u), N, Z);
    if (!Z) { goto L_00340284; }
    r4 = (r4) | (0x2u);
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (!Z) { goto L_00340284; }
L_0034027c:;
    _cfg_logic_f((r4) & (0x2u), N, Z);
    if (!Z) { r4 = (r4) | (0x1u); }
L_00340284:;
    _cfg_logic_f((r5) & (0x4u), N, Z);
    if (Z) { goto L_003402b4; }
    _cfg_wr16(sp, r9);
    r0 = _cfg_rd8((r6 + 0x6au));
    r1 = (r0) & (0x7fu);
    r0 = sp;
    r0 = __h18_call_0023dd94(r0, r1, r2, r3);
    r0 = _cfg_rd16(sp);
    r1 = _cfg_rd16((r7 + 0x44u));
    _cfg_logic_f((r0) & (r1), N, Z);
    if (Z) { goto L_003402b4; }
L_003402b0:;
    r4 = (r4) | (0x4u);
L_003402b4:;
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (!Z) { r8 = 0x3u; }
    r0 = r8;
L_003402c0:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003422c0, 108)
extern "C" u32 __h18_lift_003422c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003422c0");
extern "C" u32 __h18_lift_003422c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r2;
    r0 = __h18_call_0023d448(r0, r1, r2, r3);
    r0 = (r0) + ((r4 << 2u));
    r0 = (r0) + (0x800u);
    r1 = (r5) & (0x7u);
    r2 = _cfg_rd8((r0 + (r5 >> 3u)));
    r0 = (r0 + (r5 >> 3u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r7 = 0x1u;
    r1 = ((r1) >= 32u ? 0u : ((r7) << ((r1) & 31u)));
    r1 = (r1) & (0xffu);
    if (!Z) { r1 = (r1) | (r2); }
    if (!Z) { _cfg_wr8(r0, r1); }
    if (Z) { r1 = (r2) & ~(r1); }
    if (Z) { goto L_00342324; }
    r0 = __h18_call_0023d448(r0, r1, r2, r3);
    r0 = (r0) + (0x2000u);
    r0 = (r0) + (0x2f0u);
    r1 = (r4) & (0x7u);
    r2 = _cfg_rd8((r0 + (r4 >> 3u)));
    r0 = (r0 + (r4 >> 3u));
    r1 = ((r1) >= 32u ? 0u : ((r7) << ((r1) & 31u)));
    r1 = (r1) & (0xffu);
    r1 = (r1) | (r2);
L_00342324:;
    _cfg_wr8(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0034236c, 76)
extern "C" u32 __h18_lift_0034236c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034236c");
extern "C" u32 __h18_lift_0034236c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0023d448(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x200u, N, Z, C, V);
    if (!C) { (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V); }
    if (C) { goto L_003423b4; }
    r2 = (r4) & (0x7u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = 0x1u;
    r1 = ((r2) >= 32u ? 0u : ((r1) << ((r2) & 31u)));
    r0 = (r0) + ((r5 << 2u));
    r2 = _cfg_rd8((r0 + (r4 >> 3u)));
    r0 = (r0 + (r4 >> 3u));
    r1 = (r1) & (0xffu);
    if (!Z) { r1 = (r1) | (r2); }
    if (Z) { r1 = (r2) & ~(r1); }
    _cfg_wr8(r0, r1);
L_003423b4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003423b8, 84)
extern "C" u32 func_003423b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0023d448(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x1000u);
    u32 t2 = (t1 + 0x2f0u);
    u32 t3 = (a0 & 0x7u);
    u32 t4 = (t2 + (a0 >> 0x3u));
    u32 t5 = (0x1u << t3);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u8*>(t4));
    u32 t7 = (t5 & 0xffu);
    u32 t8 = (a1 != 0x0u) ? ((t7 | t6)) : (t7);
    u32 t9 = (a1 == 0x0u) ? ((t6 & ~(t8))) : (t8);
    *reinterpret_cast<u8*>(t4) = static_cast<u8>(t9);
    u32 t10 = (t9 & 0xffu);
    u32 t11 = (t10 != t6) ? (0x1u) : (t10);
    u32 t12 = (t10 == t6) ? (0x0u) : (t11);
    return t12;
}
// DECOMP_FUNC(0x00343ac0, 76)
extern "C" u32 func_00343ac0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    u32 t1 = ui_func_0023e4d4(t0, a1, a2, a3);
    if (t1 == 0x0u) return t1;
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x8u)));
    *reinterpret_cast<u32*>((t3 + 0x3cu)) = static_cast<u32>(0x1u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t4 + 0x8u)));
    *reinterpret_cast<u32*>((t5 + 0x40u)) = static_cast<u32>(0x1u);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t6 + 0x8u)));
    *reinterpret_cast<u32*>((t7 + 0x38u)) = static_cast<u32>(0x2u);
    return 0x1u;
}
// DECOMP_FUNC(0x00343cec, 60)
extern "C" u32 __h18_lift_00343cec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343cec");
extern "C" u32 __h18_lift_00343cec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = __h18_call_002bbd40(r0, r1, r2, r3);
    r2 = (r4) & (0x7u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = 0x1u;
    r1 = ((r2) >= 32u ? 0u : ((r1) << ((r2) & 31u)));
    r0 = (r0) + (0x4u);
    r2 = _cfg_rd8((r0 + (r4 >> 3u)));
    r0 = (r0 + (r4 >> 3u));
    r1 = (r1) & (0xffu);
    if (!Z) { r1 = (r1) | (r2); }
    if (Z) { r1 = (r2) & ~(r1); }
    _cfg_wr8(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00343d48, 56)
extern "C" u32 __h18_lift_00343d48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343d48");
extern "C" u32 __h18_lift_00343d48(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = __h18_call_002bbd40(r0, r1, r2, r3);
    r2 = (r4) & (0x7u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = 0x1u;
    r1 = ((r2) >= 32u ? 0u : ((r1) << ((r2) & 31u)));
    r2 = _cfg_rd8((r0 + (r4 >> 3u)));
    r0 = (r0 + (r4 >> 3u));
    r1 = (r1) & (0xffu);
    if (!Z) { r1 = (r1) | (r2); }
    if (Z) { r1 = (r2) & ~(r1); }
    _cfg_wr8(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00343d9c, 60)
extern "C" u32 __h18_lift_00343d9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343d9c");
extern "C" u32 __h18_lift_00343d9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = __h18_call_002bbd40(r0, r1, r2, r3);
    r2 = (r4) & (0x7u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = 0x1u;
    r1 = ((r2) >= 32u ? 0u : ((r1) << ((r2) & 31u)));
    r0 = (r0) + (0xcu);
    r2 = _cfg_rd8((r0 + (r4 >> 3u)));
    r0 = (r0 + (r4 >> 3u));
    r1 = (r1) & (0xffu);
    if (!Z) { r1 = (r1) | (r2); }
    if (Z) { r1 = (r2) & ~(r1); }
    _cfg_wr8(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00343e10, 52)
extern "C" u32 __h18_lift_00343e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343e10");
extern "C" u32 __h18_lift_00343e10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) - (0x1u);
    r0 = __h18_call_001c34e8(r0, r1, r2, r3);
    r1 = _cfg_asr32(r4, 31u);
    r2 = 0x1u;
    r1 = (r4) + ((r1 >> 29u));
    r0 = (r0) + (_cfg_asr32(r1, 3u));
    r1 = (r1) & ~(0x7u);
    r0 = _cfg_rd8(r0);
    r1 = (r4) - (r1);
    r0 = (r0) & (((r1 >= 32u) ? 0u : (r2 << (r1 & 31u)))); _cfg_logic_f(r0, N, Z);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00343e44, 76)
extern "C" u32 engine_func_00343e44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 - 0x1u);
    u32 t1 = func_001c34e8(a0, a1, a2, a3);
    u32 t2 = static_cast<u32>(static_cast<s32>(t0) >> (0x1fu));
    u32 t3 = (a0 - 0x1u);
    u32 t4 = (t0 + (t2 >> 0x1du));
    u32 t5 = (t1 + (static_cast<u32>(static_cast<s32>(t4) >> 0x3u)));
    u32 t6 = (t4 & ~(0x7u));
    u32 t7 = (t3 - t6);
    u32 t8 = (0x1u << t7);
    u32 t9 = static_cast<u32>(*reinterpret_cast<const u8*>(t5));
    u32 t10 = (a1 != 0x0u) ? ((t8 | t9)) : (t8);
    u32 t11 = (a1 == 0x0u) ? ((t9 & ~(t10))) : (t10);
    *reinterpret_cast<u8*>(t5) = static_cast<u8>(t11);
    return t5;
}
// DECOMP_FUNC(0x00347190, 496)
extern "C" u32 __h18_lift_00347190(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00347190");
extern "C" u32 __h18_lift_00347190(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = (r0) + (0x4cu);
    sp = (sp) - (0x1cu);
    r1 = 0x790u;
    r0 = r6;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r7 = 0x0u;
    r1 = 0x1u;
    r0 = 0xffu;
    _cfg_wr32((sp + 0x14u), r7);
    _cfg_wr8((sp + 0x8u), r7);
    _cfg_wr8((sp + 0x10u), r7);
    _cfg_wr8(sp, r7);
    _cfg_wr8((sp + 0x9u), r1);
    _cfg_wr8((sp + 0x11u), r1);
    _cfg_wr8((sp + 0x1u), r1);
    _cfg_wr8((sp + 0xau), r0);
    _cfg_wr8((sp + 0x12u), r0);
    _cfg_wr8((sp + 0x2u), r0);
    _cfg_wr8((sp + 0xbu), r0);
    _cfg_wr32((sp + 0xcu), r7);
    _cfg_wr8((sp + 0x13u), r0);
    _cfg_wr8((sp + 0x3u), r0);
    _cfg_wr32((sp + 0x4u), r7);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_0034725c; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + ((r0 << 1u));
    r0 = (r0 << 2u);
    r0 = __h18_call_0023b834(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { r2 = 0x0u; }
    if (Z) { goto L_00347230; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + ((r0 << 1u));
    r2 = (r0 << 2u);
L_00347230:;
    r1 = _cfg_rd32((r4 + 0x30u));
    r0 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = r5;
    _cfg_wr8((sp + 0xau), r7);
    r0 = __h18_call_002bc300(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0xbu;
    r1 = (sp) + (0x8u);
    r0 = r6;
    r0 = __h18_call_0023bb2c(r0, r1, r2, r3);
L_0034725c:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r7 = 0x1u;
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { r0 = (r0 << 4u); }
    if (Z) { goto L_003472bc; }
    r0 = __h18_call_0023b834(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x34u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (Z) { r2 = 0x0u; }
    if (!Z) { r2 = (r0 << 4u); }
    r0 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = r5;
    _cfg_wr8((sp + 0x2u), r7);
    r0 = __h18_call_002bc300(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0xfu;
    r1 = sp;
    r0 = r6;
    r0 = __h18_call_0023bb2c(r0, r1, r2, r3);
L_003472bc:;
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { r0 = (r0 << 2u); }
    if (Z) { goto L_00347318; }
    r0 = __h18_call_0023b834(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x38u));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (Z) { r2 = 0x0u; }
    if (!Z) { r2 = (r0 << 2u); }
    r0 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = r5;
    _cfg_wr8((sp + 0x2u), r7);
    r0 = __h18_call_002bc300(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0xdu;
    r1 = sp;
    r0 = r6;
    r0 = __h18_call_0023bb2c(r0, r1, r2, r3);
L_00347318:;
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { r0 = (r0 << 3u); }
    if (Z) { goto L_00347378; }
    r0 = __h18_call_0023b834(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x3cu));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (Z) { r2 = 0x0u; }
    if (!Z) { r2 = (r0 << 3u); }
    r0 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = 0x2u;
    _cfg_wr8((sp + 0x12u), r0);
    r0 = r5;
    r0 = __h18_call_002bc300(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0x7u;
    r1 = (sp) + (0x10u);
    r0 = r6;
    r0 = __h18_call_0023bb2c(r0, r1, r2, r3);
L_00347378:;
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00347d28, 76)
extern "C" u32 func_00347d28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    u32 t1 = ui_func_0023e4d4(t0, a1, a2, a3);
    if (t1 == 0x0u) return t1;
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x8u)));
    *reinterpret_cast<u32*>((t3 + 0x3cu)) = static_cast<u32>(0x1u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t4 + 0x8u)));
    *reinterpret_cast<u32*>((t5 + 0x40u)) = static_cast<u32>(0x1u);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>((t6 + 0x8u)));
    *reinterpret_cast<u32*>((t7 + 0x38u)) = static_cast<u32>(0x3u);
    return 0x1u;
}
// DECOMP_FUNC(0x00348dd4, 148)
extern "C" u32 __h18_lift_00348dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00348dd4");
extern "C" u32 __h18_lift_00348dd4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_00299224(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00348e48; }
    r0 = (r4) + (0x800u);
    r1 = _cfg_rd16((r0 + 0x42u));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { r0 = (r4) + (0x800u); }
    if (Z) { r0 = (r0) + (0x42u); }
    if (Z) { goto L_00348e64; }
    r1 = _cfg_rd16((r0 + 0x50u));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { r0 = (r4) + (0x850u); }
    if (Z) { goto L_00348e64; }
    r1 = _cfg_rd16((r0 + 0x5eu));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (Z) { r0 = (r4) + (0x800u); }
    if (Z) { r0 = (r0) + (0x5eu); }
    if (Z) { goto L_00348e64; }
    r0 = _cfg_rd16((r0 + 0x6cu));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { r0 = (r4) + (0x800u); }
    if (Z) { r0 = (r0) + (0x6cu); }
    if (Z) { goto L_00348e64; }
    goto L_00348e60;
L_00348e48:;
    r0 = r5;
    r0 = __h18_call_00287afc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = (r4) + (0x800u); }
    if (Z) { r0 = (r0) + (0x7au); }
    if (Z) { goto L_00348e64; }
L_00348e60:;
    r0 = 0x0u;
L_00348e64:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003492d8, 56)
extern "C" u32 __h18_lift_003492d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003492d8");
extern "C" u32 __h18_lift_003492d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r0 = (r0) + ((r4 << 2u));
    r1 = _cfg_rd8((r0 + 0x200u));
    r0 = (r0 + 0x200u);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_0034930c; }
    r1 = _cfg_rd8((r0 + 0x2u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) | (0x4u); }
    if (Z) { r1 = (r1) & ~(0x4u); }
    _cfg_wr8((r0 + 0x2u), r1);
L_0034930c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00349310, 56)
extern "C" u32 engine_func_00349310(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + (a0 << 0x2u));
    u32 t2 = (t1 + 0x200u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u8*>((t2 + 0x1u)));
    u32 t4 = (t3 == 0x0u) ? (0x2u) : (t3);
    u32 t5 = (t3 != 0x0u) ? ((t4 + 0x1u)) : (t4);
    *reinterpret_cast<u8*>((t2 + 0x1u)) = static_cast<u8>(t5);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u8*>(t2));
    u32 t7 = (t6 | 0x40u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(t7);
    return t2;
}
// DECOMP_FUNC(0x00349348, 92)
extern "C" u32 __h18_lift_00349348(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00349348");
extern "C" u32 __h18_lift_00349348(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = __h18_call_002adf14(r0, r1, r2, r3);
    r0 = (r0) + ((r5 << 2u));
    r0 = (r0) + (0x200u);
    r1 = _cfg_rd8((r0 + 0x1u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0034937c; }
    r1 = _cfg_rd8(r0);
    r1 = (r1) | (0x40u);
    _cfg_wr8(r0, r1);
L_0034937c:;
    r1 = (r4) & (0xffu);
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    _cfg_wr8((r0 + 0x1u), r1);
    if (C) { goto L_003493a0; }
    r1 = _cfg_rd8(r0);
    r2 = 0x0u;
    _cfg_wr8((r0 + 0x1u), r2);
    r1 = (r1) & ~(0x40u);
    _cfg_wr8(r0, r1);
L_003493a0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0034dda4, 92)
extern "C" u32 __h18_lift_0034dda4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034dda4");
extern "C" u32 __h18_lift_0034dda4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x80u);
    r4 = r0;
    r0 = sp;
    r0 = __h18_call_0023aac0(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((sp + 0x54u), r1);
    _cfg_wr8((sp + 0x55u), r0);
    _cfg_wr8((sp + 0x30u), r1);
    r2 = 0x5u;
    _cfg_wr8((sp + 0x56u), r2);
    _cfg_wr8((sp + 0x31u), r0);
    r3 = 0x6u;
    r2 = r1;
    _cfg_wr8((sp + 0x5cu), r0);
    _cfg_wr8(sp, r1);
    r1 = r4;
    r0 = sp;
    _cfg_wr8((sp + 0x32u), r3);
    r0 = __h18_call_0023a8bc(r0, r1, r2, r3);
    sp = (sp) + (0x80u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0034de00, 92)
extern "C" u32 __h18_lift_0034de00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034de00");
extern "C" u32 __h18_lift_0034de00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x80u);
    r4 = r0;
    r0 = sp;
    r0 = __h18_call_0023aac0(r0, r1, r2, r3);
    r0 = 0x1u;
    r1 = 0x0u;
    _cfg_wr8((sp + 0x54u), r0);
    _cfg_wr8((sp + 0x30u), r0);
    r2 = 0x5u;
    _cfg_wr8((sp + 0x55u), r0);
    _cfg_wr8((sp + 0x56u), r2);
    _cfg_wr8((sp + 0x31u), r1);
    r3 = 0x6u;
    r2 = r0;
    _cfg_wr8((sp + 0x5cu), r1);
    _cfg_wr8(sp, r0);
    r1 = r4;
    r0 = sp;
    _cfg_wr8((sp + 0x32u), r3);
    r0 = __h18_call_0023a8bc(r0, r1, r2, r3);
    sp = (sp) + (0x80u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0034df38, 92)
extern "C" u32 __h18_lift_0034df38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034df38");
extern "C" u32 __h18_lift_0034df38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x80u);
    r4 = r0;
    r0 = sp;
    r0 = __h18_call_0023aac0(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((sp + 0x54u), r1);
    _cfg_wr8((sp + 0x55u), r0);
    _cfg_wr8((sp + 0x30u), r1);
    r2 = 0x5u;
    _cfg_wr8((sp + 0x56u), r2);
    _cfg_wr8((sp + 0x31u), r0);
    r3 = 0x6u;
    r2 = r1;
    _cfg_wr8((sp + 0x5cu), r0);
    _cfg_wr8(sp, r1);
    r1 = r4;
    r0 = sp;
    _cfg_wr8((sp + 0x32u), r3);
    r0 = __h18_call_0023a8bc(r0, r1, r2, r3);
    sp = (sp) + (0x80u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0034e4bc, 100)
extern "C" u32 __h18_lift_0034e4bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034e4bc");
extern "C" u32 __h18_lift_0034e4bc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0034e350(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x50u));
    r4 = (r4 + 0x50u);
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034e4e0; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r6);
L_0034e4e0:;
    r0 = _cfg_rd32((r4 - 0x4u));
    r4 = (r4 - 0x4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034e4f4; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r6);
L_0034e4f4:;
    r5 = (r4) - (0x4cu);
    r4 = (r4) - (0x1cu);
    r0 = r4;
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034e518; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r6);
L_0034e518:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0034f744, 196)
extern "C" u32 __h18_lift_0034f744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034f744");
extern "C" u32 __h18_lift_0034f744(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r5 = _cfg_rd32((r0 + 0x18u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r6 = r2;
    r0 = __h18_call_0023a784(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = __h18_call_0024ddb0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x14u));
    r0 = _cfg_sub_f(r5, r0, N, Z, C, V);
    r1 = (r2) - (r0);
    r0 = _cfg_rd32((r4 + 0x20u));
    r2 = (r2) - (r0);
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (!C) { r1 = (r1) - (r2); }
    if (!C) { r0 = 0x0u; }
    (void)_cfg_sub_f(r6, r1, N, Z, C, V);
    r2 = r6;
    if (C && !Z) { goto L_0034f800; }
    r1 = _cfg_rd32((r4 + 0x10u));
    r5 = _cfg_add_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_0034f800; }
    r1 = r7;
    r0 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r7 = r5;
    r0 = _cfg_rd32((r4 + 0xcu));
    r5 = r6;
    r2 = r6;
    r1 = r7;
    r0 = __h18_call_0034e828(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0034f7fc; }
    r3 = _cfg_rd32((r4 + 0x18u));
    r12 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((r4 + 0x1cu));
    r3 = _cfg_add_f(r3, r5, N, Z, C, V);
    _cfg_wr32((r4 + 0x18u), r3);
    r4 = (r4 + 0x18u);
    r12 = (r7) - (r12);
    r4 = (r4) + (0x4u);
    r12 = (r12) + (r5);
    r1 = (r1) + (0x0u) + (C ? 1u : 0u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = 0x1u;
L_0034f7fc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0034f800:;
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
// DECOMP_FUNC(0x0034f808, 56)
extern "C" u32 __h18_lift_0034f808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f808");
extern "C" u32 __h18_lift_0034f808(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0034f83c; }
    r0 = __h18_call_0034ee20(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x24u), r0);
    _cfg_wr8((r4 + 0x25u), r0);
    r4 = (r4) + (0x18u);
    r1 = r0;
    r2 = r0;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
L_0034f83c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0034f840, 56)
extern "C" u32 __h18_lift_0034f840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f840");
extern "C" u32 __h18_lift_0034f840(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0034f874; }
    r1 = _cfg_rd8((r4 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0034f874; }
    r0 = __h18_call_00126e28(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x24u), r1);
    _cfg_wr8((r4 + 0x25u), r0);
L_0034f874:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0034f878, 100)
// 4 unreachable trailing bytes emitted as literal/data words.
extern "C" u32 __h18_lift_0034f878(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034f878");
extern "C" u32 __h18_lift_0034f878(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x24u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0034f8d0; }
    r0 = _cfg_rd32((r6 + 0xcu));
    r0 = __h18_call_0023a784(r0, r1, r2, r3);
    r3 = 0x0u;
    r0 = _cfg_sub_f(r3, r0, N, Z, C, V);
    { u32 _sa = (r3), _sb = (r1), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); r0 = static_cast<u32>(_sw); N = (r0 >> 31) != 0; Z = (r0 == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ r0)) >> 31) != 0); }
    if (N == V) { goto L_0034f8d0; }
    r0 = _cfg_rd32((r6 + 0xcu));
    r0 = __h18_call_0023a784(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r6 + 0xcu));
    r5 = r1;
    r0 = __h18_call_0034eb88(r0, r1, r2, r3);
    r0 = (r0) ^ (r4);
    r1 = (r1) ^ (r5);
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_0034f8d4; }
L_0034f8d0:;
    r0 = 0x0u;
L_0034f8d4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00351b2c, 80)
extern "C" u32 __h18_lift_00351b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00351b2c");
extern "C" u32 __h18_lift_00351b2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_003518d0(r0, r1, r2, r3);
    r4 = (r5) + (0x158u);
    r0 = r4;
    r0 = __h18_call_0034f260(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_003f6228(r0, r1, r2, r3);
    r6 = 0x0u;
    _cfg_wr32(r4, r6);
    r4 = (r5) + (0x28u);
    r0 = r4;
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00351b74; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r6);
L_00351b74:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003528d4, 124)
extern "C" u32 __h18_lift_003528d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003528d4");
extern "C" u32 __h18_lift_003528d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r8 = _cfg_rd32((sp + 0x20u));
    r5 = r1;
    r6 = r2;
    r7 = r3;
    r0 = r1;
    r0 = __h18_call_0023a390(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00352914; }
    r1 = r0;
    r0 = r4;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00352914:;
    r3 = r8;
    r2 = r7;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_003525b8(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r5;
    r0 = __h18_call_0023a358(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r4; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x0035307c, 124)
extern "C" u32 __h18_lift_0035307c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035307c");
extern "C" u32 __h18_lift_0035307c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r8 = _cfg_rd32((sp + 0x20u));
    r5 = r1;
    r6 = r2;
    r7 = r3;
    r0 = r1;
    r0 = __h18_call_0023a390(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_003530bc; }
    r1 = r0;
    r0 = r4;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003530bc:;
    r3 = r8;
    r2 = r7;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_00352d98(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r5;
    r0 = __h18_call_0023a358(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r4; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00353364, 136)
extern "C" u32 __h18_lift_00353364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00353364");
extern "C" u32 __h18_lift_00353364(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x50u);
    r4 = r2;
    r6 = r1;
    r0 = r1;
    r0 = __h18_call_0023a390(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0035339c; }
    r1 = r0;
    r0 = r5;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x50u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0035339c:;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_0035f9ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_003533c4; }
    r1 = (sp) + (0x10u);
    r0 = r4;
    r2 = 0x20u;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r1 = 0x0u;
L_003533c4:;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    r3 = (sp) + (0x8u);
    r0 = r6;
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0023a358(r0, r1, r2, r3);
    { u32 _a = (sp + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r5; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x50u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003533ec, 108)
extern "C" u32 __h18_lift_003533ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003533ec");
extern "C" u32 __h18_lift_003533ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r6 = r2;
    r5 = r1;
    r0 = r1;
    r0 = __h18_call_0023a390(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00353424; }
    r1 = r0;
    r0 = r4;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00353424:;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_00353458(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r5;
    r0 = __h18_call_0023a358(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r4; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00353b58, 68)
extern "C" u32 __h18_lift_00353b58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00353b58");
extern "C" u32 __h18_lift_00353b58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = __h18_call_002b5f84(r0, r1, r2, r3);
    r2 = _cfg_rd32(r4);
    r1 = sp;
    r0 = __h18_call_0023a270(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00353b98; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_00353760(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00353b98; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_003537e8(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { r0 = 0x0u; }
L_00353b98:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00353b9c, 92)
extern "C" u32 __h18_lift_00353b9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00353b9c");
extern "C" u32 __h18_lift_00353b9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r5 = r1;
    r0 = r1;
    r0 = __h18_call_0023a390(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00353bd0; }
    r1 = r0;
    r0 = r4;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_00353bd0:;
    r1 = r5;
    r0 = sp;
    r0 = __h18_call_003541e8(r0, r1, r2, r3);
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r5;
    r0 = __h18_call_0023a358(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r4; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00353bf8, 140)
extern "C" u32 __h18_lift_00353bf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00353bf8");
extern "C" u32 __h18_lift_00353bf8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r4 = r0;
    r6 = r1;
    r5 = _cfg_rd32((sp + 0x28u));
    r7 = r2;
    r8 = r3;
    r1 = 0x1u;
    r0 = r2;
    r0 = __h18_call_0023a15c(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00353c38; }
    r0 = r6;
    r0 = __h18_call_0023a390(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00353c4c; }
L_00353c38:;
    r1 = r0;
    r0 = r4;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00353c4c:;
    r3 = r8;
    r2 = r7;
    r1 = r6;
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r5);
    r0 = __h18_call_00354378(r0, r1, r2, r3);
    r3 = (sp) + (0x8u);
    r0 = r6;
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0023a358(r0, r1, r2, r3);
    { u32 _a = (sp + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r4; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00353c84, 140)
extern "C" u32 __h18_lift_00353c84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00353c84");
extern "C" u32 __h18_lift_00353c84(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r4 = r0;
    r6 = r1;
    r5 = _cfg_rd32((sp + 0x28u));
    r7 = r2;
    r8 = r3;
    r1 = 0x1u;
    r0 = r2;
    r0 = __h18_call_0023a15c(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00353cc4; }
    r0 = r6;
    r0 = __h18_call_0023a390(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00353cd8; }
L_00353cc4:;
    r1 = r0;
    r0 = r4;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00353cd8:;
    r3 = r8;
    r2 = r7;
    r1 = r6;
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r5);
    r0 = __h18_call_003544d4(r0, r1, r2, r3);
    r3 = (sp) + (0x8u);
    r0 = r6;
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0023a358(r0, r1, r2, r3);
    { u32 _a = (sp + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r4; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x003542e8, 144)
extern "C" u32 __h18_lift_003542e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003542e8");
extern "C" u32 __h18_lift_003542e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x1u;
    sp = (sp) - (0x10u);
    r7 = r3;
    r6 = r2;
    r1 = r8;
    r0 = r2;
    r0 = __h18_call_0023a15c(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0035432c; }
L_00354318:;
    r1 = r0;
    r0 = r4;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0035432c:;
    r0 = r5;
    r0 = __h18_call_0023a390(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_00354318; }
    r3 = r7;
    r2 = r6;
    r1 = r5;
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r8);
    r0 = __h18_call_00354660(r0, r1, r2, r3);
    r3 = (sp) + (0x8u);
    r0 = r5;
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0023a358(r0, r1, r2, r3);
    { u32 _a = (sp + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r4; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00354f64, 88)
extern "C" u32 __h18_lift_00354f64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00354f64");
extern "C" u32 __h18_lift_00354f64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    lr = (sp) + (0x38u);
    { u32 _b = lr;
    r0 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r6 = _cfg_rd32(_b + 8u);
    r7 = _cfg_rd32(_b + 12u);
    r8 = _cfg_rd32(_b + 16u);
    r12 = _cfg_rd32(_b + 20u);
    }
    { u32 _a = (sp + 0x10u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x18u), r1);
    r3 = r6;
    r2 = r5;
    r1 = (sp) + (0x10u);
    r0 = (sp) + (0xcu);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = __h18_call_002adc74(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00354fb4; }
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (~(0x0u));
    { u32 _a = r4; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x0u;
L_00354fb4:;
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
// DECOMP_FUNC(0x003560dc, 212)
// 40 unreachable trailing bytes emitted as literal/data words.
extern "C" u32 __h18_lift_003560dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003560dc");
extern "C" u32 __h18_lift_003560dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r7 = 0x44e650u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = 0xcu;
    if (!Z) { r2 = 0x12345678u; }
    r12 = _cfg_rd32((r7 + 0x10u));
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r3 = 0x2u;
    if (Z) { r2 = 0x6u; }
    r1 = (sp) + (0x10u);
    r0 = (sp) + (0xcu);
    _cfg_wr32((sp + 0xcu), r12);
    r0 = __h18_call_002adb84(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00356180; }
    r8 = r6;
    { u32 _a = (sp + 0x10u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r0 = 0x4d431cu;
    r6 = _cfg_rd32((r7 + 0x10u));
    r0 = __h18_call_002b5d0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00356150; }
    r1 = 0x4209f8u;
    _cfg_wr32(r0, r1);
    { u32 _a = (r0 + 0x8u); _cfg_wr32(_a, r4); _cfg_wr32(_a + 4u, r5); }
    _cfg_wr32((r0 + 0x4u), r6);
L_00356150:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0xd8604659u; }
    if (!Z) { r4 = 0x0u; }
    _cfg_wr32(r8, r0);
    r0 = (r4 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00356180; }
    r0 = _cfg_rd32((r7 + 0x10u));
    { u32 _a = (sp + 0x10u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((sp + 0x4u), r0);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002adb54(r0, r1, r2, r3);
    r0 = r4;
L_00356180:;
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
// DECOMP_FUNC(0x00356454, 64)
extern "C" u32 __h18_lift_00356454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356454");
extern "C" u32 __h18_lift_00356454(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x10u);
    r8 = r1;
    r5 = r2;
    r4 = r3;
    { u32 _a = (sp + 0x28u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00239c50(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x8u), r0);
    r2 = r5;
    r3 = r4;
    r1 = r8;
    r0 = (sp) + (0x8u);
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r0 = __h18_call_00356cb0(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}
// DECOMP_FUNC(0x00356494, 144)
extern "C" u32 __h18_lift_00356494(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00356494");
extern "C" u32 __h18_lift_00356494(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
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
    r1 = (sp) + (0x30u);
    r4 = r2;
    { u32 _b = r1;
    r6 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r2 = 0x0u;
    r1 = (r8) & ~(0xffu);
    r2 = (((r2 << 8u)) >= 32u ? 0u : ((r2) << (((r2 << 8u)) & 31u)));
    r1 = (r1) | (r12);
    r5 = r3;
    r2 = (r2) & (0xff00u);
    r1 = (r1) & ~(0xff00u);
    r3 = (((r12 << 16u)) >= 32u ? 0u : ((r3) << (((r12 << 16u)) & 31u)));
    r1 = (r1) | (r2);
    r3 = (r3) & (0xff0000u);
    r1 = (r1) & ~(0xff0000u);
    r1 = (r1) | (r3);
    r2 = (((r1 >> 24u)) >= 32u ? 0u : ((r2) >> (((r1 >> 24u)) & 31u)));
    r2 = (r2) & ~(0x1u);
    r1 = (r1) & ~(0xff000000u);
    r1 = (r1) | ((r2 << 24u));
    r2 = (((r1 >> 24u)) >= 32u ? 0u : ((r2) >> (((r1 >> 24u)) & 31u)));
    r2 = (r2) & ~(0xfeu);
    r1 = (r1) & ~(0xff000000u);
    r9 = (r1) | ((r2 << 24u));
    r0 = __h18_call_00239c50(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r4;
    r3 = r5;
    r1 = r8;
    r0 = (sp) + (0xcu);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r9);
    }
    r0 = __h18_call_00356d34(r0, r1, r2, r3);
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
