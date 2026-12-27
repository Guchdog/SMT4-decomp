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

extern "C" u32 __h18_call_002ad5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ad5a0"); // 0x002ad5a0
extern "C" u32 __h18_call_0012409c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0012409c"); // 0x0012409c
extern "C" u32 __h18_call_0013b508(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0013b508"); // 0x0013b508
extern "C" u32 __h18_call_0029bddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029bddc"); // 0x0029bddc
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_0025c0f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c0f0"); // 0x0025c0f0
extern "C" u32 __h18_call_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ab8"); // 0x002c5ab8
extern "C" u32 __h18_call_002c31e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31e8"); // 0x002c31e8
extern "C" u32 __h18_call_002bac34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bac34"); // 0x002bac34
extern "C" u32 __h18_call_002bce50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002bce50"); // 0x002bce50
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4


extern "C" u32 __h18_call_002c35d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c35d4"); // 0x002c35d4
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468


extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_0022ebcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022ebcc"); // 0x0022ebcc
extern "C" u32 __h18_call_002356d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002356d4"); // 0x002356d4
extern "C" u32 __h18_call_00291018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291018"); // 0x00291018
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_002bd1b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd1b0"); // 0x002bd1b0
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30


extern "C" u32 __h18_call_0028277c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028277c"); // 0x0028277c


extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_003589c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003589c8"); // 0x003589c8
extern "C" u32 __h18_call_00358fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00358fa4"); // 0x00358fa4


extern "C" u32 __h18_call_0023a270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a270"); // 0x0023a270
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b5f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5f84"); // 0x002b5f84
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_00361350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00361350"); // 0x00361350
extern "C" u32 __h18_call_003613c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003613c8"); // 0x003613c8
extern "C" u32 __h18_call_003bcb94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bcb94"); // 0x003bcb94


extern "C" u32 __h18_call_0011d7e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d7e4"); // 0x0011d7e4
extern "C" u32 __h18_call_0014fefc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014fefc"); // 0x0014fefc
extern "C" u32 __h18_call_0014ff80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014ff80"); // 0x0014ff80
extern "C" u32 __h18_call_00156594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00156594"); // 0x00156594
extern "C" u32 __h18_call_00156720(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00156720"); // 0x00156720
extern "C" u32 __h18_call_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlActionReflect_func_00226b2c"); // 0x00226b2c
extern "C" u32 __h18_call_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4"); // 0x002aa7f4
extern "C" u32 __h18_call_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8"); // 0x002ad6d8
extern "C" u32 __h18_call_002b540c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b540c"); // 0x002b540c
extern "C" u32 __h18_call_002bb410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb410"); // 0x002bb410
extern "C" u32 __h18_call_002bb480(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb480"); // 0x002bb480
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002bb608(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb608"); // 0x002bb608
extern "C" u32 __h18_call_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb648"); // 0x002bb648
extern "C" u32 __h18_call_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb6b8"); // 0x002bb6b8
extern "C" u32 __h18_call_002c1320(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1320"); // 0x002c1320
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4
extern "C" u32 __h18_call_002c153c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c153c"); // 0x002c153c
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8"); // 0x002c41e8
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002c5624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5624"); // 0x002c5624
extern "C" u32 __h18_call_002c57c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c57c4"); // 0x002c57c4
extern "C" u32 __h18_call_003d9acc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003d9acc"); // 0x003d9acc


extern "C" u32 __h18_call_0023f56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023f56c"); // 0x0023f56c
extern "C" u32 __h18_call_0023f65c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023f65c"); // 0x0023f65c
extern "C" u32 __h18_call_0023f8f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023f8f8"); // 0x0023f8f8
extern "C" u32 __h18_call_0023fc3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023fc3c"); // 0x0023fc3c
extern "C" u32 __h18_call_002575fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002575fc"); // 0x002575fc
extern "C" u32 __h18_call_0025b988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025b988"); // 0x0025b988
extern "C" u32 __h18_call_00295e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e48"); // 0x00295e48
extern "C" u32 __h18_call_002b03b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b03b0"); // 0x002b03b0
extern "C" u32 __h18_call_002b6e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e44"); // 0x002b6e44
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84


extern "C" u32 __h18_call_001db804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001db804"); // 0x001db804
extern "C" u32 __h18_call_0021041c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSaveCommon_func_0021041c"); // 0x0021041c
extern "C" u32 __h18_call_002104e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSaveCommon_func_002104e8"); // 0x002104e8
extern "C" u32 __h18_call_00214854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00214854"); // 0x00214854
extern "C" u32 __h18_call_002474a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effGeometry_func_002474a0"); // 0x002474a0
extern "C" u32 __h18_call_0024beac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0024beac"); // 0x0024beac
extern "C" u32 __h18_call_0024bfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024bfbc"); // 0x0024bfbc
extern "C" u32 __h18_call_00258c58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00258c58"); // 0x00258c58
extern "C" u32 __h18_call_002840b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002840b8"); // 0x002840b8
extern "C" u32 __h18_call_00293e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_UpdateAffinityTable"); // 0x00293e4c
extern "C" u32 __h18_call_00295904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295904"); // 0x00295904
extern "C" u32 __h18_call_00296d8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296d8c"); // 0x00296d8c
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002ae464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae464"); // 0x002ae464
extern "C" u32 __h18_call_002b49d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b49d0"); // 0x002b49d0
extern "C" u32 __h18_call_002b7af0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7af0"); // 0x002b7af0
extern "C" u32 __h18_call_002ba520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ba520"); // 0x002ba520
extern "C" u32 __h18_call_002bd730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd730"); // 0x002bd730
extern "C" u32 __h18_call_002bd940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd940"); // 0x002bd940
extern "C" u32 __h18_call_002bda1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdText_func_002bda1c"); // 0x002bda1c
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bf798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf798"); // 0x002bf798
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c34a4"); // 0x002c34a4
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002cbdc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002cbdc0"); // 0x002cbdc0
extern "C" u32 __h18_call_002d5dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d5dd4"); // 0x002d5dd4


extern "C" u32 __h18_call_00132cc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00132cc8"); // 0x00132cc8
extern "C" u32 __h18_call_0020746c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0020746c"); // 0x0020746c
extern "C" u32 __h18_call_0022a4d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a4d8"); // 0x0022a4d8
extern "C" u32 __h18_call_0022a5f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a5f8"); // 0x0022a5f8
extern "C" u32 __h18_call_00239734(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00239734"); // 0x00239734
extern "C" u32 __h18_call_0024c62c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024c62c"); // 0x0024c62c
extern "C" u32 __h18_call_00252538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00252538"); // 0x00252538
extern "C" u32 __h18_call_002564cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002564cc"); // 0x002564cc
extern "C" u32 __h18_call_00257e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00257e60"); // 0x00257e60
extern "C" u32 __h18_call_00263720(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00263720"); // 0x00263720
extern "C" u32 __h18_call_002885d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002885d4"); // 0x002885d4
extern "C" u32 __h18_call_002920e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002920e4"); // 0x002920e4
extern "C" u32 __h18_call_002a2ea0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a2ea0"); // 0x002a2ea0
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0"); // 0x002b93f0
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bd730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd730"); // 0x002bd730
extern "C" u32 __h18_call_002bd940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd940"); // 0x002bd940
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c32f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c32f0"); // 0x002c32f0
extern "C" u32 __h18_call_002c3714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c3714"); // 0x002c3714
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b84"); // 0x002c4b84
extern "C" u32 __h18_call_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c54f0"); // 0x002c54f0
extern "C" u32 __h18_call_00358e34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00358e34"); // 0x00358e34
extern "C" u32 __h18_call_003f6db4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003f6db4"); // 0x003f6db4


extern "C" u32 __h18_call_00139ae0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00139ae0"); // 0x00139ae0
extern "C" u32 __h18_call_0013a274(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0013a274"); // 0x0013a274
extern "C" u32 __h18_call_0013a29c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013a29c"); // 0x0013a29c
extern "C" u32 __h18_call_0013a56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013a56c"); // 0x0013a56c
extern "C" u32 __h18_call_001466bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001466bc"); // 0x001466bc
extern "C" u32 __h18_call_0014ce64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0014ce64"); // 0x0014ce64
extern "C" u32 __h18_call_001e294c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e294c"); // 0x001e294c
extern "C" u32 __h18_call_002313ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002313ec"); // 0x002313ec
extern "C" u32 __h18_call_002315c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002315c8"); // 0x002315c8
extern "C" u32 __h18_call_00231d4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231d4c"); // 0x00231d4c
extern "C" u32 __h18_call_0023ebf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023ebf0"); // 0x0023ebf0
extern "C" u32 __h18_call_0025c1dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0025c1dc"); // 0x0025c1dc
extern "C" u32 __h18_call_00280cc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00280cc8"); // 0x00280cc8
extern "C" u32 __h18_call_00287d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287d54"); // 0x00287d54
extern "C" u32 __h18_call_00290a4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00290a4c"); // 0x00290a4c
extern "C" u32 __h18_call_0029226c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029226c"); // 0x0029226c
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002a84ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a84ec"); // 0x002a84ec
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002b48dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b48dc"); // 0x002b48dc
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b71f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b71f8"); // 0x002b71f8
extern "C" u32 __h18_call_002b7a10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7a10"); // 0x002b7a10
extern "C" u32 __h18_call_002b9cf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9cf8"); // 0x002b9cf8
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4
extern "C" u32 __h18_call_002c00d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c00d4"); // 0x002c00d4
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c1784(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1784"); // 0x002c1784
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00
extern "C" u32 __h18_call_002c540c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c540c"); // 0x002c540c
extern "C" u32 __h18_call_002c5fbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5fbc"); // 0x002c5fbc



extern "C" u32 AsdMemory_func_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c23f8
extern "C" u32 AsdScene_func_002cb788(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002cb788
extern "C" u32 AsdSequence_func_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c59b8
extern "C" u32 AsdTexture_func_002bd730(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd730
extern "C" u32 AsdTexture_func_002bd940(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd940
extern "C" u32 PlaceWin_SetVisible(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002638fc
extern "C" u32 aocThread_func_00121e08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00121e08
extern "C" u32 battle_func_00226f7c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00226f7c
extern "C" u32 battle_func_0023d460(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023d460
extern "C" u32 battle_func_00267420(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00267420
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 battle_func_002b8a80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b8a80
extern "C" u32 battle_func_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf41c
extern "C" u32 battle_func_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c00b4
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 battle_func_003ddd7c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003ddd7c
extern "C" u32 camp_func_001adc68(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001adc68
extern "C" u32 camp_func_00210030(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00210030
extern "C" u32 camp_func_00244f20(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00244f20
extern "C" u32 camp_func_0026a96c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026a96c
extern "C" u32 camp_func_0028a180(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028a180
extern "C" u32 camp_func_0028a338(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028a338
extern "C" u32 camp_func_0029f0cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029f0cc
extern "C" u32 camp_func_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0fac
extern "C" u32 camp_func_002a3494(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a3494
extern "C" u32 camp_func_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdac0
extern "C" u32 camp_func_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf6d0
extern "C" u32 camp_func_002c1830(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1830
extern "C" u32 camp_func_002c4c00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4c00
extern "C" u32 camp_func_002cba48(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002cba48
extern "C" u32 engine_func_00121ec4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00121ec4
extern "C" u32 engine_func_00126c38(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00126c38
extern "C" u32 engine_func_0019fb4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0019fb4c
extern "C" u32 engine_func_00244f88(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00244f88
extern "C" u32 engine_func_0024c60c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024c60c
extern "C" u32 engine_func_00252538(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00252538
extern "C" u32 engine_func_00257e60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00257e60
extern "C" u32 engine_func_00286834(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00286834
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_0029bddc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029bddc
extern "C" u32 engine_func_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a06c8
extern "C" u32 engine_func_002abdb0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002abdb0
extern "C" u32 engine_func_002af624(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002af624
extern "C" u32 engine_func_002b2520(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2520
extern "C" u32 engine_func_002b5d0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b5d0c
extern "C" u32 engine_func_002b7488(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b7488
extern "C" u32 engine_func_002c00d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c00d4
extern "C" u32 engine_func_002c028c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c028c
extern "C" u32 engine_func_002c15d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c15d8
extern "C" u32 engine_func_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1f28
extern "C" u32 engine_func_002c20a8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c20a8
extern "C" u32 engine_func_002c2210(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2210
extern "C" u32 engine_func_002c32f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c32f0
extern "C" u32 engine_func_002c34a4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c34a4
extern "C" u32 engine_func_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3a24
extern "C" u32 engine_func_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3aa8
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b30
extern "C" u32 engine_func_002c4b84(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b84
extern "C" u32 engine_func_002c5468(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5468
extern "C" u32 engine_func_002c54d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c54d8
extern "C" u32 engine_func_002c54f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c54f0
extern "C" u32 engine_func_002c583c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c583c
extern "C" u32 engine_func_002c5978(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5978
extern "C" u32 engine_func_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5ff4
extern "C" u32 engine_func_002e10c8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002e10c8
extern "C" u32 engine_func_0034cab8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0034cab8
extern "C" u32 engine_func_003ca154(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003ca154
extern "C" u32 func_0010d234(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010d234
extern "C" u32 func_0010e924(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010e924
extern "C" u32 func_0011bb60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011bb60
extern "C" u32 func_00226c24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00226c24
extern "C" u32 func_00226d54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00226d54
extern "C" u32 func_00239098(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00239098
extern "C" u32 func_00244f04(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00244f04
extern "C" u32 func_002a1ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a1ac8
extern "C" u32 func_0034cbec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0034cbec
extern "C" u32 script_vm_func_00152af8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00152af8
extern "C" u32 script_vm_func_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0019dfbc
extern "C" u32 script_vm_func_002356ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002356ec
extern "C" u32 script_vm_func_0026c480(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026c480
extern "C" u32 script_vm_func_0026fc24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026fc24
extern "C" u32 script_vm_func_00289984(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289984
extern "C" u32 script_vm_func_002911ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002911ec
extern "C" u32 script_vm_func_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291a5c
extern "C" u32 script_vm_func_00291be8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291be8
extern "C" u32 script_vm_func_002920e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002920e4
extern "C" u32 script_vm_func_00292eb0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00292eb0
extern "C" u32 script_vm_func_002935ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002935ec
extern "C" u32 script_vm_func_0029c660(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029c660
extern "C" u32 script_vm_func_002a755c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a755c
extern "C" u32 script_vm_func_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b8b78
extern "C" u32 ui_func_0010dd24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010dd24
extern "C" u32 ui_func_0026b7cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026b7cc
extern "C" u32 ui_func_00282d98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00282d98
extern "C" u32 ui_func_00298fec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00298fec
extern "C" u32 ui_func_0029bdb4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029bdb4
extern "C" u32 ui_func_002a4e50(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a4e50
extern "C" u32 ui_func_002b2d40(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2d40
extern "C" u32 ui_func_002b6030(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6030
extern "C" u32 ui_func_002b8adc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b8adc
extern "C" u32 ui_func_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002be7fc
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1abc
extern "C" u32 ui_func_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1b64
extern "C" u32 ui_func_002c1ffc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c1ffc
extern "C" u32 ui_func_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3b00
extern "C" u32 ui_func_002c5f58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5f58


// Batch 40 B: Capstone-validated ARM instruction coverage with explicit unconditional returns.
// Raw halfwords preserve every code and bounded trailing-data byte exactly.
// DECOMP_FUNC(0x0027eae4, 180)
// 43 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_0027eae4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eae4");
extern "C" u32 __h18_lift_0027eae4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x435d78u;
    r0 = _cfg_rd32(r6);
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027eb8c; }
L_0027eafc:;
    r0 = 0x2a2u;
    r5 = _cfg_rd32((r4 + 0x2a4u));
    r0 = _cfg_rd16s((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0027eb38; }
    r0 = _cfg_rd16((r4 + 0x2u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0027eb38; }
    r0 = _cfg_rd16((r4 + 0x6u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0027eb38; }
    r0 = __h18_call_002b6e44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_00295e48(r0, r1, r2, r3); }
L_0027eb38:;
    r2 = _cfg_rd32((r4 + 0x2a8u));
    r0 = r4;
    r1 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r0 + 0x2a4u)); }
    if (!Z) { r3 = _cfg_rd32((r0 + 0x2a4u)); }
    if (Z) { _cfg_wr32(r1, r2); }
    if (!Z) { _cfg_wr32((r2 + 0x2a4u), r3); }
    r2 = _cfg_rd32((r0 + 0x2a4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r0 + 0x2a8u)); }
    if (!Z) { r3 = _cfg_rd32((r0 + 0x2a8u)); }
    if (Z) { _cfg_wr32((r1 + 0x4u), r2); }
    if (!Z) { _cfg_wr32((r2 + 0x2a8u), r3); }
    r2 = _cfg_rd32((r1 + 0x8u));
    r2 = (r2) - (0x1u);
    _cfg_wr32((r1 + 0x8u), r2);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r4 = r5; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (!Z) { goto L_0027eafc; }
L_0027eb8c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a06dc, 180)
// 44 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 camp_func_002a06dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1;
    r0 = camp_func_002a3494(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = r5;
    r0 = camp_func_002cba48(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r7 = 0x1u;
    if (Z) { goto L_002a074c; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002a0788; }
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = r6;
    r0 = engine_func_002c028c(r0, r1, r2, r3);
    r0 = 0x2u;
    r0 = camp_func_00244f20(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a0740; }
    r1 = 0x15555cu;
    _cfg_wr8((r0 + 0x58u), r7);
    _cfg_wr32((r0 + 0x4cu), r1);
L_002a0740:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = 0x1u;
    return func_00244f04(r0, r1, r2, r3);
L_002a074c:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r0 = r6;
    r0 = engine_func_002c028c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    r0 = camp_func_00244f20(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a077c; }
    r1 = 0x15555cu;
    _cfg_wr8((r0 + 0x58u), r7);
    _cfg_wr32((r0 + 0x4cu), r1);
L_002a077c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = 0x0u;
    return func_00244f04(r0, r1, r2, r3);
L_002a0788:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002ba46c, 180)
// 44 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c");
extern "C" u32 __h18_lift_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    r6 = _cfg_rd32((r0 + 0x528u));
    s[17] = 0x0u;
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (Z) { goto L_002ba498; }
    r0 = __h18_call_002c540c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002ba4a4; }
L_002ba498:;
    s[0] = s[17];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002ba4a4:;
    r0 = _cfg_rd32((r4 + 0x51cu));
    r5 = (r4) + (0x400u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ba4c4; }
    s[0] = s[16];
    s[1] = _cfg_rd32((r5 + 0x108u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r0)(r0, r1, r2, r3);
    s[16] = s[0];
L_002ba4c4:;
    s[0] = _cfg_rd32((r5 + 0x10cu));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_002ba4e4; }
    s[0] = _cfg_rd32((r5 + 0x110u));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_002ba4e8; }
L_002ba4e4:;
    s[16] = s[0];
L_002ba4e8:;
    r0 = (r4) + (0x4a0u);
    s[0] = s[16];
    r0 = __h18_call_0014ce64(r0, r1, r2, r3);
    s[16] = s[0];
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { s[16] = _cfg_u32((-_cfg_f32(s[16]))); }
    r0 = __h18_call_002c1784(r0, r1, r2, r3);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001065f4, 184)
// 39 ARM instructions through pop {r4, r5, pc}; trailing data: 28 bytes.
extern "C" u32 engine_func_001065f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x4c5634u;
    r0 = 0x1u;
    r0 = engine_func_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00106688; }
    r0 = ui_func_0010dd24(r0, r1, r2, r3);
    r0 = 0x60u;
    _cfg_wr8((r4 + 0x1e5u), r0);
    r0 = _cfg_rd8((r4 + 0x1e4u));
    r5 = 0x0u;
    r0 = (r0) | (0x3u);
    _cfg_wr8((r4 + 0x1e4u), r0);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x1e6u), r5);
    r0 = func_0010d234(r0, r1, r2, r3);
    s[0] = 0x3f333333u;
    r0 = (r4) + (0x1e8u);
    r12 = 0x14u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    r0 = _b + 4u;
    }
    r1 = 0x5u;
    r2 = 0x1eu;
    r3 = 0x1u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = r3;
    _cfg_wr32(sp, r12);
    r0 = func_0010e924(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r5);
    r0 = _cfg_rd32((r4 + 0x1e0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00106688; }
    r2 = 0x0u;
    r1 = (sp) + (0x4u);
    r0 = (0x106684u) + (0x14u);
    r0 = engine_func_002c32f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x1e0u), r0);
L_00106688:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00233f4c, 184)
// 33 ARM instructions through pop {r4, r5, pc}; trailing data: 52 bytes.
extern "C" u32 engine_func_00233f4c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x1400u);
    r0 = (r0) + (0x39cu);
    sp = (sp) - (0x14u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (!Z) { goto L_00233fc8; }
    r0 = (r0) | (0x100u);
    _cfg_wr32(r4, r0);
    r0 = 0x38fae8u;
    r5 = 0x0u;
    _cfg_wr32((sp + 0x8u), r4);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = r5;
    r2 = r5;
    r1 = 0x2u;
    r0 = (0x233f9cu) + (0x38u);
    r0 = engine_func_002c5978(r0, r1, r2, r3);
    r1 = 0x1794u;
    r2 = 0x38fb3cu;
    r3 = 0x0u;
    _cfg_wr32((r1 + r4), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r4);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = 0x1u;
    r1 = 0xe8u;
    r0 = (0x233fc8u) + (0x28u);
    r0 = camp_func_002c4c00(r0, r1, r2, r3);
L_00233fc8:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00263254, 184)
// 45 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00263254(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00263254");
extern "C" u32 __h18_lift_00263254(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r4 = r1;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    s[18] = s[0]; s[19] = s[1];
    s[16] = s[2]; s[17] = s[3];
    s[21] = s[4];
    s[3] = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[19]));
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[18]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[5] = _cfg_u32((-_cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[5]) * _cfg_f32(s[5])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00263300; }
    s[20] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    s[22] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[0]));
    r0 = __h18_call_002b03b0(r0, r1, r2, r3);
    s[2] = s[21];
    s[1] = s[19];
    s[0] = s[18];
    r0 = r5;
    r0 = __h18_call_002575fc(r0, r1, r2, r3);
    s[2] = s[21];
    s[1] = s[17];
    s[0] = s[16];
    r0 = r4;
    r0 = __h18_call_002575fc(r0, r1, r2, r3);
    s[1] = _cfg_u32(_cfg_f32(s[22]) + _cfg_f32(s[19]));
    s[0] = _cfg_u32(_cfg_f32(s[20]) + _cfg_f32(s[18]));
    s[2] = s[21];
    r0 = r5;
    r0 = __h18_call_002575fc(r0, r1, r2, r3);
    s[1] = _cfg_u32(_cfg_f32(s[22]) + _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[20]) + _cfg_f32(s[16]));
    s[2] = s[21];
    r0 = r4;
    r0 = __h18_call_002575fc(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0025b988(r0, r1, r2, r3);
L_00263300:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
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

// DECOMP_FUNC(0x0028a5d0, 184)
// 45 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 4 bytes.
extern "C" u32 camp_func_0028a5d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x43dcf0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028a680; }
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r5 + 0x34u), r1);
    if (!Z) { r4 = 0x0u; }
    _cfg_wr8((r5 + 0x35u), r1);
    if (Z) { goto L_0028a660; }
L_0028a5fc:;
    r0 = ((r4 << 3u)) - (r4);
    r2 = 0x0u;
    r0 = (r0) + ((r0 << 2u));
    r1 = 0x4u;
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x298u);
    r0 = camp_func_002bdac0(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0028a5fc; }
    r0 = _cfg_rd8((r5 + 0x42u));
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028a650; }
    r0 = (r5) + (0x400u);
    r1 = 0x6u;
    r0 = (r0) + (0xc8u);
    r0 = camp_func_002bdac0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0028a660;
L_0028a650:;
    r0 = (r5) + (0x400u);
    r1 = 0x4u;
    r0 = (r0) + (0xc8u);
    r0 = camp_func_002bdac0(r0, r1, r2, r3);
L_0028a660:;
    r0 = _cfg_rd8((r5 + 0x66cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { r0 = script_vm_func_0026c480(r0, r1, r2, r3); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x1u;
    r0 = 0x0u;
    return script_vm_func_002935ec(r0, r1, r2, r3);
L_0028a680:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0035a09c, 184)
// 44 ARM instructions through bx lr; trailing data: 8 bytes.
extern "C" u32 func_0035a09c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r2, 0x2000u, N, Z, C, V);
    if (C && !Z) { r0 = 0xc8e10be9u; }
    if (C && !Z) { return r0; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xe0e10bfdu; }
    if (Z) { return r0; }
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r6 = (r0) + (0x100u);
    r12 = 0x0u;
    r4 = _cfg_rd8s((r6 + 0x30u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0035a108; }
L_0035a0cc:;
    r5 = (r12) + ((r12 << 1u));
    r5 = (r0) + ((r5 << 2u));
    r5 = _cfg_rd32((r5 + 0x70u));
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (!Z) { goto L_0035a0fc; }
    r12 = (r12) + ((r12 << 1u));
    r1 = 0x0u;
    r0 = (r0) + ((r12 << 2u));
    { u32 _a = (r0 + 0x74u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = r1;
    return r0;
L_0035a0fc:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r4, r12, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0035a0cc; }
L_0035a108:;
    r12 = (r4) + ((r4 << 1u));
    r12 = (r0) + ((r12 << 2u));
    _cfg_wr32((r12 + 0x70u), r1);
    r1 = _cfg_rd8s((r6 + 0x30u));
    r1 = (r1) + ((r1 << 1u));
    r1 = (r0) + ((r1 << 2u));
    _cfg_wr32((r1 + 0x74u), r2);
    r1 = _cfg_rd8s((r6 + 0x30u));
    r1 = (r1) + ((r1 << 1u));
    r1 = (r0) + ((r1 << 2u));
    _cfg_wr32((r1 + 0x78u), r3);
    r1 = _cfg_rd8((r6 + 0x30u));
    r1 = (r1) + (0x1u);
    _cfg_wr8((r0 + 0x130u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00239fac, 188)
// 45 ARM instructions through pop {r3, r4, r5, r6, r7, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_00239fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239fac");
extern "C" u32 __h18_lift_00239fac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r4 = r0;
    r0 = __h18_call_002b5f84(r0, r1, r2, r3);
    r2 = r4;
    r1 = sp;
    r0 = __h18_call_0023a270(r0, r1, r2, r3);
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_0023a05c; }
    r0 = _cfg_rd32(sp);
    r4 = (r0) + (0xcu);
    r6 = (r0) + (0x14u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x4c7000u;
    r0 = __h18_call_00361350(r0, r1, r2, r3);
    r0 = (r7) & (0xffu); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = 0x8cu; }
    if (Z) { goto L_0023a018; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xdu; }
    if (Z) { goto L_0023a018; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0023a014; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x10u; }
    if (Z) { goto L_0023a018; }
L_0023a014:;
    r0 = 0x0u;
L_0023a018:;
    r2 = (r7 << 16u);
    r1 = (r4) & ~(0xf00000u);
    r4 = 0x4c7000u;
    r2 = (r2 >> 24u);
    r1 = (r2) | ((r1 << 8u));
    r0 = (r0) | (0x40000u);
    _cfg_wr32((r4 + 0x8u), r1);
    _cfg_wr32((r4 + 0xcu), r0);
    r2 = 0xau;
    r1 = 0x0u;
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00100bf7u)(r0, r1, r2, r3);
    r4 = (r4) + (0x10u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r5);
    }
    r0 = 0x4c8000u;
    r0 = __h18_call_003613c8(r0, r1, r2, r3);
    r0 = 0x0u;
L_0023a05c:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00270458, 188)
// 46 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 4 bytes.
extern "C" u32 script_vm_func_00270458(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x44cd88u;
L_00270464:;
    r1 = (r4) + ((r4 << 1u));
    r1 = (r1) + ((r4 << 4u));
    r0 = _cfg_rd32(r5);
    r0 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd8((r0 + 0x9d8u));
    r0 = (r0 + 0x9d8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd8((r0 + 0x34u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00270494; }
    r0 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = script_vm_func_00152af8(r0, r1, r2, r3); }
L_00270494:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00270464; }
    r4 = 0x0u;
L_002704a4:;
    r0 = _cfg_rd32(r5);
    r1 = (r4) + ((r4 << 1u));
    r1 = (r1) + ((r4 << 4u));
    r0 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd8((r0 + 0x58u));
    r0 = (r0 + 0x58u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd8((r0 + 0x2cu)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002704dc; }
    r1 = _cfg_rd8((r0 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x30u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = script_vm_func_00152af8(r0, r1, r2, r3); }
L_002704dc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V);
    if (N != V) { goto L_002704a4; }
    r4 = 0x0u;
L_002704ec:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) + ((r4 << 3u));
    r0 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = script_vm_func_00152af8(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002704ec; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029b310, 188)
// 46 ARM instructions through pop {r4, pc}; trailing data: 4 bytes.
extern "C" u32 camp_func_0029b310(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x44dc20u;
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029b3c4; }
    r0 = (r0) + (0xd400u);
    r0 = (r0) + (0x244u);
    r0 = _cfg_rd32(r0);
    r0 = battle_func_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029b3c4; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x560u);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0029b394; }
    r0 = camp_func_001adc68(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0029b394; }
    r0 = battle_func_002b8a80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0029b378; }
    r0 = ui_func_002b8adc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029b38c; }
L_0029b378:;
    /* nop */
    r0 = script_vm_func_0026fc24(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0029b394;
L_0029b38c:;
    r0 = 0x3cu;
    r0 = script_vm_func_002911ec(r0, r1, r2, r3);
L_0029b394:;
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = (r0) + (0xd400u);
    r0 = (r0) + (0x244u);
    r0 = _cfg_rd32(r0);
    r0 = battle_func_002c45b8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = script_vm_func_00291be8(r0, r1, r2, r3);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    /* nop */
    return script_vm_func_00291a5c(r0, r1, r2, r3);
L_0029b3c4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bb6b8, 188)
// 43 ARM instructions through pop {r4, r5, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb6b8");
extern "C" u32 __h18_lift_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x465668u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    sp = (sp) - (0x14u);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bb6fc; }
    r2 = (~(0x0u));
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r2);
    r3 = 0x0u;
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
L_002bb6fc:;
    r0 = 0x465660u;
    r5 = 0x4656b0u;
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32(r0);
    if (Z) { _cfg_wr32((r0 + 0x4u), r1); }
    r1 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0xe0a0cff9u; }
    if (!Z) { goto L_002bb744; }
    r0 = _cfg_rd32((r0 + 0x4u));
    r4 = r0;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0x0u;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_002c153c(r0, r1, r2, r3);
L_002bb744:;
    r1 = 0x2bb74cu;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_002bb75c; }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    return __h18_call_002c14f4(r0, r1, r2, r3);
L_002bb75c:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00208c28, 192)
// 42 ARM instructions through pop {r3, r4, r5, r6, r7, pc}; trailing data: 24 bytes.
extern "C" u32 engine_func_00208c28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r0 = 0x0u;
    r0 = AsdTexture_func_002bd940(r0, r1, r2, r3);
    r6 = 0x4475d0u;
    r4 = r0;
    r2 = 0x0u;
    r1 = sp;
    r0 = _cfg_rd32(r6);
    _cfg_wr32(r0, r4);
    r0 = (0x208c54u) + (0x80u);
    r0 = engine_func_002c32f0(r0, r1, r2, r3);
    r5 = r0;
    r1 = r0;
    r2 = _cfg_rd32(sp);
    r3 = 0x10000u;
    r0 = r4;
    r0 = engine_func_0019fb4c(r0, r1, r2, r3);
    r0 = r5;
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    r0 = r4;
    r0 = AsdTexture_func_002bd730(r0, r1, r2, r3);
    r1 = _cfg_rd32(r6);
    r0 = 0x1u;
    s[0] = 0x0u;
    r2 = _cfg_rd32(r1);
    _cfg_wr32((r2 + 0x3cu), r0);
    r2 = _cfg_rd32(r1);
    _cfg_wr32((r2 + 0x40u), r0);
    r0 = 0x0u;
    r2 = 0x40u;
    r12 = r0;
L_00208ca4:;
    r3 = (r0) + ((r0 << 1u));
    r4 = (r1) + ((r0 << 2u));
    r3 = (r1) + ((r3 << 2u));
    _cfg_wr32((r4 + 0x4u), r12);
    _cfg_wr32((r3 + 0x104u), s[0]);
    _cfg_wr32((r3 + 0x108u), s[0]);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r3 + 0x10cu), s[0]);
    if (!Z) { goto L_00208ca4; }
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026c7e8, 192)
// 38 ARM instructions through pop {r4, pc}; trailing data: 40 bytes.
extern "C" u32 camp_func_0026c7e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43dd68u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r4 = _cfg_rd32(r0);
    r0 = 0x95c8u;
    r0 = _cfg_rd32((r0 + r4));
    r0 = ui_func_002b2d40(r0, r1, r2, r3);
    r4 = (r4) + (0x9400u);
    r4 = (r4) + (0x1ccu);
    s[16] = s[0];
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026c878; }
    r1 = 0x7u;
    r0 = (0x26c828u) + (0x60u);
    r0 = engine_func_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32(r4, r0);
    r0 = engine_func_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { goto L_0026c864; }
    r1 = (r1) & ~(0x4u);
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    s[0] = 0x3f800000u;
    _cfg_wr32((r1 + 0x74u), s[0]);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_rd32((r0 + 0x78u));
    r0 = ui_func_0029bdb4(r0, r1, r2, r3);
L_0026c864:;
    r0 = _cfg_rd32(r4);
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return camp_func_00210030(r0, r1, r2, r3);
L_0026c878:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b6700, 192)
// 45 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700");
extern "C" u32 __h18_lift_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[576];
    _cfg_zero_sp(sp_buf, 576u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 576));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r3 = 0x404370u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x1c0u);
    r4 = (sp) + (0x1b8u);
    { u32 _a = r3; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = 0x433158u;
    r7 = 0x138b28u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    }
    _cfg_wr16((sp + 0x4u), r0);
    r0 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r0 + 0x388u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b6750; }
    r2 = _cfg_rd32((r0 + 0x384u));
    r3 = 0x1b4u;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002b67ac; }
L_002b6750:;
    r4 = 0x0u;
    r8 = (sp) + (0x1b8u);
L_002b6758:;
    r1 = 0x0u;
    r0 = _cfg_rd32((r8 + (r4 << 2u)));
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r5 = r0;
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r2 = r0;
    r3 = 0x1b4u;
    r1 = r6;
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002b48dc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002b67ac; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (!C) { goto L_002b6758; }
L_002b67ac:;
    sp = (sp) + (0x1c0u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031d268, 192)
// 32 ARM instructions through pop {r4, r5, pc}; trailing data: 64 bytes.
extern "C" u32 __h18_lift_0031d268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonFlash_func_0031d268");
extern "C" u32 __h18_lift_0031d268(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = _cfg_rd32((r0 + 0x38u));
    r1 = 0x97u;
    r0 = (r5) + ((r5 << 1u));
    r4 = (((r0 << 3u)) >= 32u ? 0u : ((r4) << (((r0 << 3u)) & 31u)));
    r0 = (0x31d288u) + (0x60u);
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (r4) + (0x10u);
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x8u), r0);
    r2 = 0x48u;
    r4 = r0;
    _cfg_wr32(sp, r2);
    r0 = ((r5) & 0xFFFFu);
    r3 = 0x473768u;
    r2 = 0x5u;
    r1 = 0x3u;
    r0 = __h18_call_002474a0(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r4 + 0x4u), r1);
    sp = (sp) + (0xcu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00328f60, 192)
// 39 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 36 bytes.
extern "C" u32 __h18_lift_00328f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00328f60");
extern "C" u32 __h18_lift_00328f60(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x4332a0u;
    sp = (sp) - (0x88u);
    r4 = 0x0u;
L_00328f70:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r0) + ((r4 << 4u));
    r5 = (r6) + ((r0 << 2u));
    r0 = _cfg_rd8((r5 + 0x4au));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00328fe8; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00328fe8; }
    r0 = 0x0u;
    r0 = __h18_call_002bd940(r0, r1, r2, r3);
    _cfg_wr32(r5, r0);
    r1 = (r5) + (0x4u);
    _cfg_wr32(sp, r1);
    r3 = (0x328fb0u) + (0x50u);
    r2 = (0x328fb4u) + (0x60u);
    r1 = 0x80u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_00252538(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = (sp) + (0x4u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002c32f0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x44u), r0);
    r12 = _cfg_rd32(r5);
    r1 = r0;
    r2 = _cfg_rd32((sp + 0x4u));
    r3 = 0x10000u;
    r0 = r12;
    r0 = __h18_call_00257e60(r0, r1, r2, r3);
L_00328fe8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x1au, N, Z, C, V);
    if (!C) { goto L_00328f70; }
    sp = (sp) + (0x88u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0019dce0, 196)
// 41 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 32 bytes.
extern "C" u32 engine_func_0019dce0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r6 = 0x44cda0u;
    s[0] = 0x0u;
    r0 = 0x49f91cu;
    r1 = _cfg_rd32(r6);
    _cfg_wr32(r1, r5);
    _cfg_wr32((r1 + 0x4u), r5);
    _cfg_wr32((r1 + 0x8u), r5);
    _cfg_wr8((r1 + 0xcu), r5);
    _cfg_wr8((r1 + 0x10u), r5);
    _cfg_wr32((r1 + 0x14u), s[0]);
    _cfg_wr32((r1 + 0x18u), s[0]);
    _cfg_wr32((r1 + 0x1cu), s[0]);
    _cfg_wr32((r1 + 0x20u), s[0]);
    _cfg_wr32((r1 + 0x24u), r5);
    _cfg_wr8((r1 + 0x28u), r5);
    _cfg_wr32((r1 + 0x2cu), r5);
    r1 = _cfg_rd32((r0 + 0x1dcu));
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r0 + 0x8u), r1);
    if (Z || (N != V)) { goto L_0019dd80; }
    r4 = (r0) + (0x10u);
    r1 = 0x7u;
    r0 = (0x19dd4cu) + (0x44u);
    r0 = engine_func_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = engine_func_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r5);
    r1 = _cfg_rd32(r6);
    r0 = 0x1u;
    _cfg_wr32(r1, r0);
L_0019dd80:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031c00c, 196)
// 33 ARM instructions through pop {r3, r4, r5, pc}; trailing data: 64 bytes.
extern "C" u32 eventCommand_func_0031c00c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r0 = 0x0u;
    r0 = engine_func_00296f60(r0, r1, r2, r3);
    r5 = (r0) & (0xffu);
    r4 = 0x0u;
    r0 = engine_func_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0031c080; }
    r1 = 0x41cu;
    r0 = (0x31c038u) + (0x5cu);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x8u;
    r2 = 0x0u;
    r0 = r1;
    r0 = engine_func_002c4b84(r0, r1, r2, r3);
    s[0] = 0x0u;
    r4 = r0;
    r1 = r0;
    s[2] = s[0];
    s[1] = s[0];
    r3 = 0x1u;
    r2 = 0x0u;
    s[3] = 0x3f800000u;
    r0 = r5;
    r0 = engine_func_00244f88(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
L_0031c080:;
    r0 = r4;
    r0 = battle_func_0028df54(r0, r1, r2, r3);
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002671d8, 200)
// 43 ARM instructions through pop {r4, pc}; trailing data: 28 bytes.
extern "C" u32 script_vm_func_002671d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x447a78u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r2 = _cfg_rd32(r2);
    r4 = (r2) + (0x3cu);
    r3 = _cfg_rd8s((r2 + 0x16u));
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (Z) { r3 = _cfg_rd32((r4 + 0x190u)); }
    if (Z) { (void)_cfg_sub_f(r3, r1, N, Z, C, V); }
    if (Z) { goto L_00267280; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r2 + 0x16u), r0);
    if (Z) { goto L_00267280; }
    r0 = 0x49f91cu;
    _cfg_wr32((r4 + 0x190u), r1);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00267250; }
    r0 = ((r1 << 3u)) - (r1);
    r1 = 0x447e58u;
    s[2] = 0x3eaaaaabu;
    r1 = _cfg_rd32(r1);
    r0 = (r1) + ((r0 << 3u));
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_rd32((r0 + 0x8u));
    r0 = 0x10001fdu;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    r0 = script_vm_func_002920e4(r0, r1, r2, r3);
L_00267250:;
    s[0] = 0x0u;
    s[1] = 0x41a00000u;
    r0 = (r4) + (0x5cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r4 + 0x64u), s[0]);
    _cfg_wr32((r4 + 0x30u), s[0]);
    _cfg_wr32((r4 + 0x74u), s[0]);
    r0 = _cfg_rd32((r4 + 0x5cu));
    r2 = _cfg_rd32((r4 + 0x64u));
    _cfg_wr32((r4 + 0x68u), r0);
    _cfg_wr32((r4 + 0x6cu), s[1]);
    _cfg_wr32((r4 + 0x70u), r2);
L_00267280:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027b424, 200)
// 45 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 20 bytes.
extern "C" u32 script_vm_func_0027b424(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r5 = 0x44cd88u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[18] = 0x42a00000u;
    s[16] = 0x42100000u;
    s[19] = 0x428c0000u;
    s[17] = 0x42700000u;
L_0027b444:;
    r0 = _cfg_rd32(r5);
    r1 = (r4) + ((r4 << 1u));
    r1 = (r1) + ((r4 << 4u));
    r1 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd8((r1 + 0x58u));
    r1 = (r1 + 0x58u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027b4c4; }
    r0 = _cfg_rd16s((r1 + 0x24u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (Z) { goto L_0027b480; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_0027b4a8; }
    goto L_0027b4c4;
L_0027b480:;
    r1 = (r1) + (0xcu);
    s[6] = s[16];
    s[5] = s[19];
    s[4] = s[18];
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = 0x0u;
    r0 = battle_func_00267420(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0027b4c4;
L_0027b4a8:;
    r1 = (r1) + (0xcu);
    s[6] = s[16];
    s[5] = s[19];
    s[4] = s[17];
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = 0x0u;
    r0 = battle_func_00267420(r0, r1, r2, r3);
L_0027b4c4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V);
    if (N != V) { goto L_0027b444; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d8e0c, 200)
// 45 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_002d8e0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d8e0c");
extern "C" u32 __h18_lift_002d8e0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[400];
    _cfg_zero_sp(sp_buf, 400u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 400));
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
    r9 = 0x43e310u;
    r6 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x10cu);
    r0 = 0x1u;
    _cfg_wr8((r9 + 0x1u), r0);
    r0 = _cfg_rd32((r9 + 0x4u));
    r1 = (0x2d8e34u) + (0x90u);
    r5 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0 + 0x4u);
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + 0x4u));
    r4 = (sp) + (0x8u);
    r8 = (sp) + (0x88u);
    r1 = r4;
    r7 = _cfg_rd32((r0 + 0x14u));
    s[16] = _cfg_rd32((r0 + 0x18u));
    r0 = 0x0u;
    r0 = __h18_call_002d5dd4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r10 = (~(0x0u));
    r11 = 0x0u;
    if (Z) { goto L_002d8eac; }
    _cfg_wr32(sp, s[16]);
    r3 = r7;
    r2 = r8;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_0021041c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002d8eb4; }
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_00214854(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x6u; }
    if (Z) { _cfg_wr32((r9 + 0xcu), r0); }
    if (Z) { goto L_002d8eb0; }
L_002d8eac:;
    _cfg_wr32((r9 + 0xcu), r10);
L_002d8eb0:;
    _cfg_wr8((r9 + 0x1u), r11);
L_002d8eb4:;
    sp = (sp) + (0x10cu);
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
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00227154, 204)
// 50 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 4 bytes.
extern "C" u32 engine_func_00227154(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x3000u);
    r6 = r0;
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = func_0034cbec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002271e8; }
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = func_00226d54(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = _cfg_rd32((r4 + 0x50u));
    r0 = _cfg_rd16s(r1);
    r5 = s[0];
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_002271d8; }
    r0 = _cfg_rd32((r4 + 0x54u));
    r2 = _cfg_rd16s((r1 + 0x2u));
    s[0] = 0x3c23d70au;
    r1 = _cfg_rd8((r0 + 0xbu));
    r3 = _cfg_rd8((r0 + 0xau));
    r0 = _cfg_rd8((r0 + 0x9u));
    s[2] = r1;
    s[1] = r3;
    s[3] = r0;
    r1 = 0x0u;
    r0 = r1;
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    r0 = battle_func_003ddd7c(r0, r1, r2, r3);
L_002271d8:;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r5)));
    r2 = 0x1u;
    r0 = r6;
    r0 = func_00226c24(r0, r1, r2, r3);
L_002271e8:;
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = func_0034cbec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00227218; }
    r0 = _cfg_rd32((r4 + 0x4cu));
    r0 = engine_func_0034cab8(r0, r1, r2, r3);
    r0 = 0xau;
    _cfg_wr8((r4 + 0x40u), r0);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return battle_func_00226f7c(r0, r1, r2, r3);
L_00227218:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00234a3c, 204)
// 50 ARM instructions through pop {r4, r5, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00234a3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234a3c");
extern "C" u32 __h18_lift_00234a3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    sp = (sp) - (0x14u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00234aa0; }
    r2 = _cfg_rd32(r4);
    r0 = 0x0u;
    r1 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = r0;
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    r5 = r0;
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0xff800000u;
    (void)_cfg_sub_f(r0, (r5 << 22u), N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    _cfg_logic_f((r0) ^ (0x1u), N, Z);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_00234afc; }
L_00234aa0:;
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
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x4u), r0);
    r0 = r4;
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00234af8; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    r0 = 0x0u;
    _cfg_wr32(r4, r0);
L_00234af8:;
    r0 = 0x1u;
L_00234afc:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b761c, 204)
// 46 ARM instructions through pop {r4, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_002b761c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b761c");
extern "C" u32 __h18_lift_002b761c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[17] = s[1];
    sp = (sp) - (0x8u);
    s[1] = 0x3f000000u;
    s[18] = s[2];
    s[16] = s[3];
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = 0x4222f983u;
    r1 = (sp) + (0x4u);
    r0 = sp;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x4u));
    s[2] = _cfg_rd32(sp);
    s[6] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[18]));
    s[3] = 0xbf800000u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0x38u), s[3]);
    _cfg_wr32((r4 + 0x4u), s[0]);
    _cfg_wr32((r4 + 0x8u), s[0]);
    _cfg_wr32((r4 + 0xcu), s[0]);
    s[5] = 0x3f800000u;
    s[4] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[18]));
    _cfg_wr32((r4 + 0x10u), s[0]);
    _cfg_wr32((r4 + 0x18u), s[0]);
    _cfg_wr32((r4 + 0x1cu), s[0]);
    _cfg_wr32((r4 + 0x20u), s[0]);
    _cfg_wr32((r4 + 0x24u), s[0]);
    _cfg_wr32((r4 + 0x30u), s[0]);
    _cfg_wr32((r4 + 0x34u), s[0]);
    s[2] = _cfg_u32(_cfg_f32(s[5]) / _cfg_f32(s[6]));
    _cfg_wr32((r4 + 0x3cu), s[0]);
    _cfg_wr32((r4 + 0x14u), s[1]);
    r0 = r4;
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[17]));
    s[1] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[2]));
    _cfg_wr32(r4, s[3]);
    _cfg_wr32((r4 + 0x28u), s[1]);
    _cfg_wr32((r4 + 0x2cu), s[0]);
    sp = (sp) + (0x8u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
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

// DECOMP_FUNC(0x00208b58, 208)
// 47 ARM instructions through bx lr; trailing data: 20 bytes.
extern "C" u32 script_vm_func_00208b58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[268];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 268));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x4044a8u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    sp = (sp) - (0x2cu);
    r3 = (r0) + (0x20u);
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
    r1 = 0x0u;
    r2 = 0x40u;
    r6 = sp;
    r4 = 0xc0b0a000u;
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
    r0 = _cfg_rd32((r0 + 0x28u));
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    s[1] = 0x40400000u;
    _cfg_wr32((sp + 0x28u), r0);
    r0 = (sp) + (0x20u);
    s[0] = 0x3fc00000u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = 0x4475d0u;
    r3 = _cfg_rd32(r0);
L_00208ba4:;
    r0 = (r3) + ((r1 << 2u));
    r12 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00208bfc; }
    r5 = (r0) + (0x400u);
    r12 = (r1) + ((r1 << 1u));
    s[2] = _cfg_rd32((r5 + 0x4u));
    r12 = (r3) + ((r12 << 2u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x4u), s[2]);
    s[2] = _cfg_rd32((r12 + 0x108u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    _cfg_wr32((r12 + 0x108u), s[2]);
    r12 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r12, 0xau, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32((r0 + 0x504u), r4); }
    if (!Z && (N == V)) { goto L_00208bf4; }
    r5 = _cfg_rd32((r6 + (r12 << 2u)));
    r5 = (r5) | (r4);
    _cfg_wr32((r0 + 0x504u), r5);
L_00208bf4:;
    r12 = (r12) - (0x1u);
    _cfg_wr32((r0 + 0x4u), r12);
L_00208bfc:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (!Z) { goto L_00208ba4; }
    sp = (sp) + (0x2cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00253de0, 208)
// 49 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_00253de0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253de0");
extern "C" u32 __h18_lift_00253de0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd8((r0 + 0x7du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x447600u;
    r6 = _cfg_rd32(r0);
    if (Z) { goto L_00253e80; }
    r7 = 0x447e88u;
    r0 = (r4) + (0x20u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    s[16] = s[0];
    r0 = _cfg_rd32((r4 + 0x84u));
    s[17] = 0x43960000u;
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[17])); }
L_00253e34:;
    r0 = (r4) + ((r4 << 1u));
    r5 = (r6) + ((r0 << 7u));
    r0 = _cfg_rd8((r5 + 0x34u));
    r5 = (r5 + 0x34u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r5 + 0x7du)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00253e8c; }
    r0 = (r5) + (0x8u);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x84u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17])); }
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00253e8c; }
L_00253e80:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00253e8c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x20u, N, Z, C, V);
    if (N != V) { goto L_00253e34; }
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

extern "C" u32 __h18_call_00287d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287d74"); // 0x00287d74
// DECOMP_FUNC(0x00280bf8, 208)
extern "C" u32 __h18_lift_00280bf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00280bf8");
extern "C" u32 __h18_lift_00280bf8(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x447e88u;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x4cu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_00287d74(r0, r1, r2, r3);
    s[3] = 0x0u;
    s[2] = s[0];
    r1 = 0x41700000u;
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { s[1] = 0x3e4ccccdu; }
    if (N == V) { s[1] = 0x3eaaaaabu; }
    r1 = 0x40a00000u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = s[1];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { s[1] = 0x40a00000u; }
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { r0 = _cfg_rd32(r4); }
    if (!C || Z) { s[0] = _cfg_rd32((r0 + 0x50u)); }
    if (!C || Z) { goto L_00280c78; }
    _cfg_vcmp_f(s[2], s[3], N, Z, C, V);
    r0 = _cfg_rd32(r4);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_rd32((r0 + 0x4cu));
    if (!C) { s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1])); }
    if (C) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1])); }
L_00280c78:;
    s[1] = 0x43b40000u;
    r1 = 0x43b40000u;
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1])); }
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1])); }
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x4cu), s[0]);
    r4 = _cfg_rd32(sp + 0u);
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


// DECOMP_FUNC(0x002cd5d0, 208)
// 50 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_002cd5d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002cd5d0");
extern "C" u32 __h18_lift_002cd5d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43de68u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    sp = (sp) - (0x10u);
    r5 = 0x0u;
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cd68c; }
    r2 = _cfg_rd32((r4 + 0x42cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cd66c; }
    r0 = 0x0u;
    r1 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = r0;
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    r6 = r0;
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0xff800000u;
    (void)_cfg_sub_f(r0, (r6 << 22u), N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    _cfg_logic_f((r0) ^ (0x1u), N, Z);
    if (Z) { goto L_002cd66c; }
    r0 = (r4) + (0x420u);
    r0 = __h18_call_002c35d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cd68c; }
    r0 = _cfg_rd32((r4 + 0x7cu));
    r1 = _cfg_rd32((r4 + 0x78u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x1u); }
    if (!Z) { _cfg_wr32((r4 + 0x7cu), r0); }
    r0 = (r4) + (0x420u);
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    goto L_002cd68c;
L_002cd66c:;
    r1 = _cfg_rd32((r4 + 0x78u));
    r5 = 0x1u;
L_002cd674:;
    r0 = _cfg_rd32((r4 + 0x7cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_002cd68c; }
    r2 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x7cu), r2);
    goto L_002cd674;
L_002cd68c:;
    sp = (sp) + (0x10u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00102cf0, 212)
// 37 ARM instructions through pop {r3, r4, r5, pc}; trailing data: 64 bytes.
extern "C" u32 __h18_lift_00102cf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("GameData_func_00102cf0");
extern "C" u32 __h18_lift_00102cf0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x43e2a8u;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00102d80; }
    r1 = 0x3du;
    r0 = (0x102d10u) + (0x78u);
    r0 = r0;
    r5 = 0x1u;
    r1 = 0x100u;
    r3 = 0x24db0u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
    r1 = 0x3eu;
    r0 = (0x102d3cu) + (0x4cu);
    r0 = r0;
    r1 = 0x100u;
    r3 = 0x24d28u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    r1 = 0x3fu;
    r0 = (0x102d64u) + (0x24u);
    r0 = r0;
    r1 = 0x100u;
    r3 = 0xcu;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002c54f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r0);
L_00102d80:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0030ed58, 212)
// 40 ARM instructions through pop {r4, pc}; trailing data: 52 bytes.
extern "C" u32 __h18_lift_0030ed58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effMenu_func_0030ed58");
extern "C" u32 __h18_lift_0030ed58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    sp = (sp) - (0x8u);
    r1 = 0xb00u;
    r0 = (0x30ed70u) + (0x88u);
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = 0x4cu;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002c34a4(r0, r1, r2, r3);
    r2 = 0x8u;
    r1 = 0x0u;
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0x4u), r2);
    r12 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x10u), r1);
    lr = (r0) + (0x20u);
    _cfg_wr32((r0 + 0xcu), r12);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x18u), r1);
    r2 = (r1) - (0x3fc0u);
    r3 = 0xc0000000u;
    _cfg_wr32((r0 + 0x1cu), r1);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r0 + 0x2cu), r2);
    r2 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((r0 + 0x34u), r1);
    _cfg_wr32((r0 + 0x30u), r2);
    _cfg_wr32((r0 + 0x38u), r1);
    _cfg_wr32((r0 + 0x40u), r1);
    _cfg_wr32((r0 + 0x3cu), r1);
    _cfg_wr32((r0 + 0x48u), r4);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001f7bc8, 216)
// 50 ARM instructions through bx lr; trailing data: 16 bytes.
extern "C" u32 __h18_lift_001f7bc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001f7bc8");
extern "C" u32 __h18_lift_001f7bc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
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
    s[3] = 0x0u;
    s[2] = 0x43b40000u;
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_001f7be8; }
    _cfg_vcmp_f(s[3], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_001f7bf0; }
L_001f7be8:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
L_001f7bf0:;
    r2 = 0xb60b60b7u;
    r1 = 0x0u;
    r12 = r1;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r0 = s[0];
    r3 = r0;
    { u64 _p = ((static_cast<u64>(r3) << 32) | static_cast<u64>(r12)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r0))); r12 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r12 = _cfg_asr32(r3, 8u);
    r3 = (r12) - (_cfg_asr32(r3, 31u));
    r3 = (r3) - ((r3 << 4u));
    r3 = (r3) + ((r3 << 1u));
    r0 = (r0) + ((r3 << 3u));
    s[0] = r0;
    r0 = s[1];
    r3 = r0;
    { u64 _p = ((static_cast<u64>(r3) << 32) | static_cast<u64>(r1)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = _cfg_asr32(r3, 8u);
    r1 = (r1) - (_cfg_asr32(r3, 31u));
    r1 = (r1) - ((r1 << 4u));
    r1 = (r1) + ((r1 << 1u));
    r0 = (r0) + ((r1 << 3u));
    s[1] = r0;
    r1 = 0x43340000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r0 = s[3];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001f7c78; }
    r0 = s[3];
    r1 = (r1) | ((r1 << 13u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { goto L_001f7c88; }
L_001f7c78:;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2])); }
    if (C) { s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2])); }
L_001f7c88:;
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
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

// DECOMP_FUNC(0x001fb448, 216)
// 44 ARM instructions through pop {r4, pc}; trailing data: 40 bytes.
extern "C" u32 __h18_lift_001fb448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001fb448");
extern "C" u32 __h18_lift_001fb448(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x448c58u;
    r0 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r1 = (r4) + (0x0u);
    _cfg_wr32((r4 + 0x14u), r0);
    s[2] = _cfg_rd32((r1 + 0x10u));
    s[0] = 0x3dcccccdu;
    s[1] = 0x3e4ccccdu;
    s[3] = 0x3d4ccccdu;
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    r0 = _cfg_rd32((r4 + 0xcu));
    s[16] = 0x42000000u;
    s[17] = 0x42400000u;
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001fb4c4; case 1u: goto L_001fb4b0; case 2u: goto L_001fb4cc; case 3u: goto L_001fb4d4; case 4u: goto L_001fb4dc; case 5u: goto L_001fb4f8; case 6u: goto L_001fb500; default: break; } }
    goto L_001fb4c4;
L_001fb4b0:;
    _cfg_wr32((r4 + 0x10u), s[0]);
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x14u), s[0]);
L_001fb4c4:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_001fb4cc:;
    s[0] = s[1];
    goto L_001fb4b0;
L_001fb4d4:;
    s[0] = s[2];
    goto L_001fb4b0;
L_001fb4dc:;
    _cfg_wr32((r4 + 0x10u), s[0]);
    r0 = __h18_call_0028277c(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x14u), s[0]);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_001fb4f8:;
    s[0] = s[1];
    goto L_001fb4dc;
L_001fb500:;
    s[0] = s[2];
    goto L_001fb4dc;
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0022e8d4, 216)
// 48 ARM instructions through pop {r3, r4, r5, r6, r7, r8, sb, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_0022e8d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022e8d4");
extern "C" u32 __h18_lift_0022e8d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r7 = r1;
    r8 = (0x22e8e8u) + (0xacu);
    r1 = 0x200u;
    r0 = (r0) + (0x170u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r6 = (r5) + (0x15c00u);
    r6 = (r6) + (0x13cu);
    r4 = 0x0u;
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0022e95c; }
L_0022e908:;
    r0 = (r5) + ((r4 << 2u));
    r0 = (r0) + (0x15c00u);
    r0 = (r0) + (0x12cu);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32(r0); }
    if (!Z) { r0 = _cfg_rd32(r0); }
    if (!Z) { r1 = (r0) + (0x4u); }
    r0 = sp;
    r0 = __h18_call_0022ebcc(r0, r1, r2, r3);
    r1 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002bd1b0(r0, r1, r2, r3);
    r3 = r0;
    r2 = (r5) + (0x170u);
    r1 = (0x22e948u) + (0x58u);
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0022e908; }
L_0022e95c:;
    r0 = _cfg_rd32((r5 + 0x160u));
    r1 = r8;
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r2 = _cfg_rd32((r5 + 0x16cu));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x16cu));
    /* nop/hint */
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002356d4(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x00239564, 216)
// 53 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00239564(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239564");
extern "C" u32 __h18_lift_00239564(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = _cfg_rd32((r0 + 0x4u));
    sp = (sp) - (0x8u);
    r6 = r2;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8810beau; }
    if (Z) { goto L_002395e0; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    r0 = 0x14u;
    if (Z) { goto L_002395e8; }
    r1 = 0x4u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32(r4);
    r2 = 0x20u;
    r1 = r6;
    r12 = _cfg_rd32((r0 + 0x30u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_002395e0; }
    r1 = 0x1u;
    _cfg_wr32(sp, r1);
    r3 = _cfg_rd32((r4 + 0x558u));
    r0 = r4;
    r2 = (r4) + (0x3ccu);
    r1 = (r4) + (0x3acu);
    r0 = __h18_call_00239734(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xbu), r5);
L_002395e0:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002395e8:;
    r1 = 0x3u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32(r4);
    r2 = 0x20u;
    r1 = r6;
    r12 = _cfg_rd32((r0 + 0x30u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_002395e0; }
    _cfg_wr32(sp, r5);
    r3 = _cfg_rd32((r4 + 0x3a8u));
    r0 = r4;
    r2 = (r4) + (0x21cu);
    r1 = (r4) + (0x1fcu);
    r0 = __h18_call_00239734(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xau), r5);
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00287d74, 216)
// 50 ARM instructions through bx lr; trailing data: 16 bytes.
extern "C" u32 __h18_lift_00287d74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287d74");
extern "C" u32 __h18_lift_00287d74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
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
    s[3] = 0x0u;
    s[2] = 0x43b40000u;
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_00287d94; }
    _cfg_vcmp_f(s[3], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00287d9c; }
L_00287d94:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
L_00287d9c:;
    r2 = 0xb60b60b7u;
    r1 = 0x0u;
    r12 = r1;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r0 = s[0];
    r3 = r0;
    { u64 _p = ((static_cast<u64>(r3) << 32) | static_cast<u64>(r12)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r0))); r12 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r12 = _cfg_asr32(r3, 8u);
    r3 = (r12) - (_cfg_asr32(r3, 31u));
    r3 = (r3) - ((r3 << 4u));
    r3 = (r3) + ((r3 << 1u));
    r0 = (r0) + ((r3 << 3u));
    s[0] = r0;
    r0 = s[1];
    r3 = r0;
    { u64 _p = ((static_cast<u64>(r3) << 32) | static_cast<u64>(r1)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = _cfg_asr32(r3, 8u);
    r1 = (r1) - (_cfg_asr32(r3, 31u));
    r1 = (r1) - ((r1 << 4u));
    r1 = (r1) + ((r1 << 1u));
    r0 = (r0) + ((r1 << 3u));
    s[1] = r0;
    r1 = 0x43340000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r0 = s[3];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00287e24; }
    r0 = s[3];
    r1 = (r1) | ((r1 << 13u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { goto L_00287e34; }
L_00287e24:;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2])); }
    if (C) { s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2])); }
L_00287e34:;
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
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

// DECOMP_FUNC(0x002d8ed4, 216)
// 47 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 28 bytes.
extern "C" u32 __h18_lift_002d8ed4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d8ed4");
extern "C" u32 __h18_lift_002d8ed4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[400];
    _cfg_zero_sp(sp_buf, 400u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 400));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r7 = 0x43e310u;
    r5 = r0;
    sp = (sp) - (0x110u);
    r1 = 0x1u;
    r0 = _cfg_rd32((r7 + 0x4u));
    r4 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr8((r7 + 0x1u), r1);
    r2 = _cfg_rd32((r0 + 0x8u));
    r1 = (0x2d8f00u) + (0x94u);
    r0 = (sp) + (0x90u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x4u));
    r8 = 0x0u;
    r2 = 0x454d4147u;
    r1 = 0x34534444u;
    r0 = _cfg_rd32((r0 + 0x18u));
    r3 = r8;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = (sp) + (0x10u);
    _cfg_wr32((sp + 0x8u), r8);
    r0 = __h18_call_001db804(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0x4u));
    r6 = (sp) + (0x90u);
    r2 = (sp) + (0x10u);
    r3 = _cfg_rd32((r1 + 0x14u));
    r1 = (r1 + 0x14u);
    r0 = _cfg_rd32((r1 + 0x4u));
    r1 = r6;
    _cfg_wr32(sp, r0);
    r0 = r4;
    r0 = __h18_call_002104e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002d8f80; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002d8f7c; }
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_00214854(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x6u; }
    if (!Z) { r0 = (~(0x0u)); }
    _cfg_wr32((r7 + 0xcu), r0);
L_002d8f7c:;
    _cfg_wr8((r7 + 0x1u), r8);
L_002d8f80:;
    r0 = r4;
    r0 = __h18_call_002cbdc0(r0, r1, r2, r3);
    sp = (sp) + (0x110u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002326e8, 220)
// 53 ARM instructions through pop {r4, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_002326e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002326e8");
extern "C" u32 __h18_lift_002326e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    sp = (sp) - (0x20u);
    r4 = r0;
    if (Z) { goto L_00232770; }
    r1 = (sp) + (0x10u);
    r0 = (sp) + (0xcu);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = 0xfa4u;
    r3 = (sp) + (0x8u);
    r2 = (sp) + (0x14u);
    r0 = 0x1cu;
    r0 = __h18_call_002315c8(r0, r1, r2, r3);
    r1 = (sp) + (0x18u);
    r0 = (r4) + (0x164u);
    r0 = __h18_call_00231d4c(r0, r1, r2, r3);
    r0 = (sp) + (0x14u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    _cfg_wr32((sp + 0x14u), r0);
    s[0] = _cfg_rd32((sp + 0x8u));
    s[1] = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = s[0];
    _cfg_wr32((sp + 0x8u), r1);
    { u32 _a = (sp + 0xcu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002313ec(r0, r1, r2, r3);
L_00232768:;
    sp = (sp) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00232770:;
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
    if (Z) { goto L_00232768; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
    sp = (sp) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a8190, 220)
// 51 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_002a8190(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8190");
extern "C" u32 __h18_lift_002a8190(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r0;
    r0 = 0x2u;
    r0 = __h18_call_002bb480(r0, r1, r2, r3);
    r0 = __h18_call_002bb410(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_002c57c4(r0, r1, r2, r3); }
    r5 = 0xc8a0cff0u;
    r6 = 0xe0a0cc08u;
    r7 = 0xc8a0cc02u;
L_002a81bc:;
    /* nop/hint */
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r0 = r8;
    /* nop/hint */
    r0 = __h18_call_0014fefc(r0, r1, r2, r3);
    r9 = r0;
    /* nop/hint */
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, r5, N, Z, C, V);
    r0 = r9;
    if (!Z) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r9, r7, N, Z, C, V); }
    if (Z) { goto L_002a8214; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a8240; }
    r0 = __h18_call_002bb410(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_002c5624(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_002a8254;
L_002a8214:;
    r12 = 0xf4240u;
    r1 = 0xau;
    r3 = 0x0u;
    r2 = _cfg_asr32(r1, 31u);
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r12)); r0 = static_cast<u32>(_p); r9 = static_cast<u32>(_p >> 32); }
    r2 = r9 + (r2 * r12);
    r1 = r2 + (r1 * r3);
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002a81bc;
L_002a8240:;
    /* nop/hint */
    r0 = __h18_call_002bb410(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_002c57c4(r0, r1, r2, r3); }
L_002a8254:;
    r0 = r9;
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

// DECOMP_FUNC(0x002b7f94, 220)
// 54 ARM instructions through pop {r3, r4, r5, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_002b7f94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b7f94");
extern "C" u32 __h18_lift_002b7f94(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x465120u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r12 = _cfg_rd32((r2 + 0x8u));
    r3 = _cfg_rd32((r12 + 0x30u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002b803c; }
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x410u);
    r3 = _cfg_rd32(r4);
    r3 = (r3) + ((r3 << 2u));
    r3 = (r0) + ((r3 << 2u));
    _cfg_wr32((r3 + 0x10u), s[0]);
    r3 = _cfg_rd32(r4);
    r3 = (r3) + ((r3 << 2u));
    r3 = (r0) + ((r3 << 2u));
    _cfg_wr32((r3 + 0x14u), s[1]);
    r3 = _cfg_rd32(r4);
    r3 = (r3) + ((r3 << 2u));
    r3 = (r0) + ((r3 << 2u));
    _cfg_wr32((r3 + 0x18u), s[2]);
    r3 = _cfg_rd32(r4);
    r3 = (r3) + ((r3 << 2u));
    r3 = (r0) + ((r3 << 2u));
    _cfg_wr32((r3 + 0x1cu), s[3]);
    r3 = _cfg_rd32(r4);
    r3 = (r3) + ((r3 << 2u));
    r3 = (r0) + ((r3 << 2u));
    _cfg_wr32((r3 + 0x20u), r1);
    r1 = _cfg_rd32(r4);
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x100u, N, Z, C, V);
    _cfg_wr32(r4, r1);
    if (!C) { goto L_002b8038; }
    r1 = _cfg_rd32((r2 + 0x8u));
    r0 = (r0) + (0x10u);
    r2 = _cfg_rd32((r1 + 0x30u));
    r1 = 0x100u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
L_002b8038:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002b803c:;
    s[3] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[3])));
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32(sp, r1);
    r12 = _cfg_rd32((r12 + 0x28u));
    r3 = s[3];
    r2 = s[2];
    r1 = s[1];
    r0 = s[0];
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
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

// DECOMP_FUNC(0x0022643c, 224)
// 49 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 28 bytes.
extern "C" u32 engine_func_0022643c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x476640u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002264f4; }
    r0 = 0x476640u;
    r0 = engine_func_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002264f4; }
    r0 = 0x476634u;
    r4 = 0x4efdf4u;
    r5 = 0x7e1u;
    s[16] = 0x3f800000u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_002264d0; }
    r0 = 0x476634u;
    r0 = engine_func_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002264d0; }
    r0 = 0x4efd6cu;
    s[0] = 0x0u;
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[16]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x24u), s[0]);
    _cfg_wr32((r0 + 0x28u), s[16]);
    _cfg_wr32((r0 + 0x2cu), s[0]);
    r0 = 0x476634u;
    r0 = r0;
L_002264d0:;
    r1 = 0x4efd6cu;
    r0 = r4;
    r0 = battle_func_002c00b4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), s[16]);
    _cfg_wr32((r4 + 0x34u), s[16]);
    _cfg_wr32((r4 + 0x38u), s[16]);
    r0 = 0x476640u;
    _cfg_wr32((r4 + 0x3cu), r5);
    r0 = r0;
L_002264f4:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x4efdf4u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002409dc, 228)
// 55 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_002409dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002409dc");
extern "C" u32 __h18_lift_002409dc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x44a0u;
    r4 = r1;
    r0 = _cfg_rd32((r0 + r1));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_00240a10; }
    r2 = 0x1u;
    r3 = 0x0u;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_0023f56c(r0, r1, r2, r3);
    goto L_00240a24;
L_00240a10:;
    r3 = 0x1u;
    r2 = r3;
    r1 = r3;
    r0 = r4;
    r0 = __h18_call_0023f56c(r0, r1, r2, r3);
L_00240a24:;
    r0 = 0x8u;
    _cfg_wr32(r5, r0);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0023fc3c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00240ab4; }
    r1 = 0x400u;
    r0 = r4;
    r0 = __h18_call_0023f8f8(r0, r1, r2, r3);
    r1 = 0x1e98u;
    r3 = (r4) + (0x1e00u);
    r0 = 0x4u;
    r3 = (r3) + (0x9du);
    r2 = _cfg_rd32((r1 + r4));
L_00240a64:;
    r1 = (r0) + ((r0 << 2u));
    r1 = (r1) + ((r0 << 6u));
    r1 = (r2) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x80u), N, Z); }
    if (!Z) { _cfg_logic_f((r1) & (0x400u), N, Z); }
    if (Z) { goto L_00240a90; }
    r1 = _cfg_rd8(r3);
    r1 = (r1) + (0x1u);
    _cfg_wr8(r3, r1);
L_00240a90:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x36u, N, Z, C, V);
    if (N != V) { goto L_00240a64; }
    r2 = 0xau;
    r0 = r5;
    r1 = r4;
    _cfg_wr32(r5, r2);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0023f65c(r0, r1, r2, r3);
L_00240ab4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002bce50, 228)
// 54 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_002bce50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("nn_sdk_func_002bce50");
extern "C" u32 __h18_lift_002bce50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    sp = (sp) - (0xcu);
    r7 = r1;
    r1 = (sp) + (0x34u);
    r9 = r2;
    { u32 _b = r1;
    r6 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    r11 = _cfg_rd32(_b + 8u);
    }
    r4 = r0;
    r8 = _cfg_rd32((sp + 0x30u));
    r1 = _cfg_rd32(r7);
    r2 = _cfg_rd32((r7 + 0x4u));
    r0 = r3;
    r1 = (r8) - (r1);
    r5 = (r1) & ~(0x7u);
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x8u));
    r1 = (r5) - (0x18u);
    r2 = (r1) & ~(0x7u);
    r1 = (r2) + (0x4u);
    _cfg_wr32(r2, r0);
    r0 = _cfg_rd32((r7 + 0xcu));
    _cfg_wr32((r2 + 0xcu), r5);
    (void)_cfg_sub_f(r6, 0x20u, N, Z, C, V);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r5 = 0x0u;
    _cfg_wr8((r2 + 0x14u), r11);
    _cfg_wr32((r2 + 0x10u), r8);
    if (!C || Z) { r0 = (r6) + (0x20u); }
    _cfg_wr32((sp + 0x8u), r5);
    if (!C || Z) { goto L_002bceec; }
    r0 = 0xaef62b00u;
    r0 = (r0) + (r6);
    (void)_cfg_sub_f(r0, 0x27u, N, Z, C, V);
    if (!C || Z) { r0 = (r0) + (0x18u); }
    if (!C || Z) { goto L_002bceec; }
    r0 = 0x93725b00u;
    r0 = (r0) + (r6);
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    if (C && !Z) { r0 = (~(0x0u)); }
L_002bceec:;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r1 = 0x1448b4u;
    r3 = r2;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0012409c(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_002bcf20; }
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(r4, r0);
    _cfg_wr8((r4 + 0x4u), r5);
    r0 = r5;
    _cfg_wr8((r4 + 0x5u), r5);
L_002bcf20:;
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
    return r0;
}

// DECOMP_FUNC(0x00123090, 232)
// 53 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 20 bytes.
extern "C" u32 engine_func_00123090(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x4c6290u;
    r4 = _cfg_rd32((r0 + 0x9cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00123160; }
    r3 = _cfg_rd32((r4 + 0x4u));
    r7 = 0x44e330u;
    r8 = 0x105u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32((r7 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001230d8; }
    r2 = _cfg_rd32(r4);
    r1 = r8;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_001230d8:;
    r12 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00123100; }
    r0 = ((r6 << 3u)) - (r6);
    r2 = _cfg_rd32(r4);
    r3 = (r5) + ((r0 << 2u));
    r1 = r8;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00123100:;
    r2 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r5);
    _cfg_wr32((r4 + 0xcu), r2);
    _cfg_wr32((r4 + 0x20u), r2);
    _cfg_wr32((r4 + 0x10u), r2);
    _cfg_wr32((r4 + 0x28u), r2);
    _cfg_wr32((r4 + 0x24u), r2);
    _cfg_wr32((r4 + 0x34u), r2);
    _cfg_wr32((r4 + 0x4u), r0);
    r3 = (r0) + (r5);
    r1 = (r4) + (0x18u);
    r0 = ((r6 << 3u)) - (r6);
    _cfg_wr32((r4 + 0x30u), r2);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = (((r0 << 2u)) >= 32u ? 0u : ((r1) << (((r0 << 2u)) & 31u)));
    r0 = r3;
    r0 = engine_func_002c4b30(r0, r1, r2, r3);
    r1 = 0x4652a0u;
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32(r1, r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (r1);
    r1 = 0x4652a4u;
    _cfg_wr32(r1, r0);
L_00123160:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00146284, 232)
// 51 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 28 bytes.
extern "C" u32 engine_func_00146284(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r5 = 0x4d43d0u;
    r0 = r5;
    r0 = engine_func_002c3aa8(r0, r1, r2, r3);
    r6 = 0x44e650u;
    r0 = _cfg_rd32((r6 + 0xcu));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0014632c; }
    r0 = (r6) + (0xcu);
    r0 = engine_func_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014632c; }
    r4 = (r5) - (0xf0u);
    r12 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r12);
    _cfg_wr32((r4 + 0x8u), r12);
    _cfg_wr32((r4 + 0xcu), r12);
    _cfg_wr32((r4 + 0x10u), r12);
    r2 = 0x430940u;
    _cfg_wr32((r4 + 0x14u), r12);
    _cfg_wr32((r4 + 0x24u), r12);
    r1 = 0x130u;
    r3 = 0x1300u;
    r7 = 0x4u;
    _cfg_wr32((r4 + 0x30u), r12);
    r0 = 0x420b9cu;
    r8 = (~(0x0u));
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x38u), r8);
    _cfg_wr32((r4 + 0x34u), r12);
    r0 = r4;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = ui_func_002a4e50(r0, r1, r2, r3);
    r0 = (r4) + (0x30u);
    r0 = ui_func_002c3b00(r0, r1, r2, r3);
    r2 = 0x100000u;
    r1 = 0x14dbd0u;
    r0 = r4;
    r0 = r0;
    r0 = (r6) + (0xcu);
    r0 = r0;
L_0014632c:;
    r0 = 0x4d42e0u;
    _cfg_wr32((r6 + 0x4u), r0);
    r0 = engine_func_002b5d0c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = engine_func_002c3a24(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x00116868, 236)
// 55 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_00116868(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00116868");
extern "C" u32 __h18_lift_00116868(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r5 = r0;
    s[0] = 0x3f800000u;
    r4 = _cfg_rd32((sp + 0x28u));
    r0 = 0x44ea00u;
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x8u), s[0]);
    r6 = r1;
    _cfg_wr32((sp + 0xcu), s[0]);
    r0 = _cfg_rd32(r0);
    r8 = r2;
    r7 = r3;
    r1 = 0x0u;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[1] = 0x3b808081u;
    r0 = 0x0u;
L_001168b0:;
    r1 = (r4) & (0xffu);
    s[0] = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    if (Z) { _cfg_wr32((sp + 0xcu), s[0]); }
    if (Z) { goto L_001168ec; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr32((sp + 0x8u), s[0]); }
    if (Z) { goto L_001168ec; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr32((sp + 0x4u), s[0]); }
    if (Z) { goto L_001168ec; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { _cfg_wr32(sp, s[0]); }
L_001168ec:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    r4 = (((r4 >> 8u)) >= 32u ? 0u : ((r4) >> (((r4 >> 8u)) & 31u)));
    if (N != V) { goto L_001168b0; }
    r1 = (r8) - (r5);
    s[0] = r1;
    r0 = (r7) - (r6);
    s[1] = r0;
    r3 = sp;
    r2 = r3;
    r1 = r2;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r6;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[4] = 0x0u;
    r0 = r1;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r5;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b7a10(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x00153d64, 236)
// 52 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 28 bytes.
extern "C" u32 engine_func_00153d64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = r1;
    r0 = 0x476634u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00153dd4; }
    r0 = 0x476634u;
    r0 = engine_func_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00153dd4; }
    r0 = 0x4efd6cu;
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, s[1]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r0) + (0x24u);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x2cu), s[0]);
    r0 = 0x476634u;
    r0 = r0;
L_00153dd4:;
    r6 = 0x4652a0u;
    r7 = 0xf02c0u;
    r8 = 0xbf02c1u;
    r2 = 0x80000000u;
    r0 = _cfg_rd32(r6);
    r1 = 0x4efd6cu;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = r8;
    r0 = (r0) + (0x8u);
    r0 = func_002a1ac8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r2 = 0x80000003u;
    r1 = (r4) + (0x1bcu);
    r0 = (r0) + (0x40u);
    _cfg_wr32(r6, r0);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = r8;
    r0 = (r0) + (0x8u);
    r0 = func_002a1ac8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0x40u);
    _cfg_wr32(r6, r0);
    _cfg_wr32((r5 + 0x1cu), r4);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00220f20, 236)
// 44 ARM instructions through pop {r3, r4, r5, pc}; trailing data: 60 bytes.
extern "C" u32 collision_func_00220f20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, lr);
    r0 = (0x220f2cu) + (0xa8u);
    r1 = 0x377u;
    r0 = r0;
    r4 = 0x1u;
    r1 = 0x100u;
    r3 = 0x15000u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r4);
    r0 = engine_func_002c54f0(r0, r1, r2, r3);
    r5 = 0x446fe8u;
    r1 = 0x378u;
    _cfg_wr32((r5 + 0x18u), r0);
    r0 = (0x220f60u) + (0x74u);
    r0 = r0;
    r1 = 0x100u;
    r3 = 0xfc00u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r4);
    r0 = engine_func_002c54f0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x1cu), r0);
    r1 = (r4) + (0x378u);
    r0 = (0x220f88u) + (0x4cu);
    r0 = r0;
    r1 = 0x100u;
    r3 = 0x6900u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r4);
    r0 = engine_func_002c54f0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x20u), r0);
    r1 = 0x37au;
    r0 = (0x220fb0u) + (0x24u);
    r0 = r0;
    r1 = 0x100u;
    r3 = 0x1f800u;
    r2 = 0x0u;
    r0 = r1;
    _cfg_wr32(sp, r4);
    r0 = engine_func_002c54f0(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x24u), r0);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00256790, 236)
// 51 ARM instructions through pop {r4, r5, pc}; trailing data: 32 bytes.
extern "C" u32 engine_func_00256790(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x447600u;
    sp = (sp) - (0x24u);
    r2 = 0x0u;
    r3 = _cfg_rd32(r1);
    r1 = (r3) + ((r0 << 3u));
    r4 = (r1) + (0x3000u);
    r1 = _cfg_rd32((r4 + 0x4cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    if (Z) { r12 = 0x15u; }
    if (!Z) { goto L_00256854; }
L_002567c4:;
    r5 = (r3) + ((r1 << 3u));
    r5 = (r5) + (0x3000u);
    r1 = (r1) + (0x1u);
    r5 = _cfg_rd32((r5 + 0x4cu));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (0x1u); }
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002567c4; }
    r1 = 0x49fb1cu;
    r1 = _cfg_rd16s((r1 + 0x7eu));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_00256854; }
    r1 = 0x448ca8u;
    r0 = (r1) + ((r0 << 4u));
    r1 = (0x256808u) + (0x60u);
    r2 = _cfg_rd16s(r0);
    r0 = sp;
    r0 = ui_func_002be7fc(r0, r1, r2, r3);
    r1 = 0x1c0u;
    r0 = sp;
    r0 = engine_func_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x4cu), r0);
    r0 = engine_func_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4cu));
    r1 = 0x0u;
    r2 = _cfg_rd32(r0);
    r2 = (r2) | (0x2u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r1);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x50u), r0);
    _cfg_wr8((r4 + 0x51u), r1);
L_00256854:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0025cb28, 236)
// 56 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0025cb28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025cb28");
extern "C" u32 __h18_lift_0025cb28(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x10u);
    r0 = _cfg_rd32((r0 + 0x68u));
    r5 = r2;
    _cfg_logic_f((r0) & (0x60u), N, Z);
    if (Z) { goto L_0025cb70; }
    r1 = sp;
    r0 = r3;
    r0 = __h18_call_0020746c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x68u));
    s[17] = 0x0u;
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { s[16] = s[17]; }
    if (Z) { goto L_0025cb88; }
    goto L_0025cb98;
L_0025cb70:;
    r4 = (r4) + (0x50u);
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    sp = (sp) + (0x10u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0025cb88:;
    s[0] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    r0 = __h18_call_002885d4(r0, r1, r2, r3);
    s[16] = s[0];
L_0025cb98:;
    s[0] = _cfg_rd32(sp);
    s[1] = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_0024c62c(r0, r1, r2, r3);
    s[1] = 0x3cc90fdbu;
    s[2] = s[17];
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = s[16];
    r0 = __h18_call_003f6db4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x68u));
    r6 = 0x4ea81cu;
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_0025cbe8; }
    r0 = (r6) + (0x100u);
    r1 = (r6) + (0x110u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r4 = (r4) + (0x50u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = __h18_call_002a2ea0(r0, r1, r2, r3);
L_0025cbe8:;
    r0 = (r6) + (0x100u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r6 + 0x10cu));
    _cfg_wr32((r5 + 0xcu), r0);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    sp = (sp) + (0x10u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028a494, 236)
// 58 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 engine_func_0028a494(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x43dcf0u;
    r5 = _cfg_rd32(r6);
    r0 = camp_func_002a0fac(r0, r1, r2, r3);
    r1 = _cfg_rd8((r5 + 0x42u));
    _cfg_wr8((r0 + 0x40u), r1);
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = script_vm_func_002a755c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = engine_func_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = engine_func_002c4360(r0, r1, r2, r3); }
    r4 = 0x0u;
L_0028a4d4:;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x6c8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028a4f4; }
    r0 = r0;
    /* nop */
    /* nop */
    r0 = engine_func_002b2520(r0, r1, r2, r3);
L_0028a4f4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0028a4d4; }
    r4 = 0x0u;
L_0028a504:;
    r0 = (r5) + ((r4 << 2u));
    r0 = _cfg_rd32((r0 + 0x6d8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028a524; }
    r0 = r0;
    /* nop */
    /* nop */
    r0 = engine_func_002b2520(r0, r1, r2, r3);
L_0028a524:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0028a504; }
    r4 = (r5) + (0x1000u);
    r0 = _cfg_rd32((r4 + 0x15cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028a550; }
    r0 = engine_func_003ca154(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = engine_func_002b2520(r0, r1, r2, r3);
L_0028a550:;
    r7 = 0x0u;
    _cfg_wr32((r4 + 0x15cu), r7);
    r0 = script_vm_func_00292eb0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = battle_func_002c45b8(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r6, r7);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0028cabc, 236)
// 43 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 64 bytes.
extern "C" u32 __h18_lift_0028cabc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdEffectTexture_func_0028cabc");
extern "C" u32 __h18_lift_0028cabc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    sp = (sp) - (0x8u);
    r0 = 0x0u;
    r0 = __h18_call_002bd940(r0, r1, r2, r3);
    r6 = 0x1u;
    _cfg_wr32((r0 + 0x3cu), r6);
    _cfg_wr32((r0 + 0x40u), r6);
    r1 = _cfg_rd32((r5 + 0x8u));
    r4 = r0;
    r0 = (r0) + (0x4u);
    r2 = 0x30000u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (0x28caf8u) + (0x70u);
    r1 = _cfg_rd32((r5 + 0xcu));
    _cfg_wr32((r4 + 0x14u), r1);
    r1 = _cfg_rd32((r5 + 0x10u));
    _cfg_wr32((r4 + 0x18u), r1);
    r1 = _cfg_rd32((r5 + 0x18u));
    _cfg_wr32((r4 + 0x1cu), r1);
    r1 = _cfg_rd32((r5 + 0x14u));
    _cfg_wr32((r4 + 0x20u), r1);
    r1 = _cfg_rd32((r5 + 0x1cu));
    _cfg_wr32((r4 + 0x28u), r1);
    r1 = 0x33u;
    r0 = r0;
    r0 = 0x80u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = _cfg_rd32((r4 + 0x28u));
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = __h18_call_002bf798(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x24u), r0);
    r1 = r0;
    r2 = _cfg_rd32((r4 + 0x28u));
    r0 = (r5) + (0x80u);
    r0 = __h18_call_002b7af0(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002bd730(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029a418, 236)
// 58 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_0029a418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a418");
extern "C" u32 __h18_lift_0029a418(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = r1;
    r0 = (r0) + (r2);
    r1 = _cfg_rd32((sp + 0x18u));
    r4 = (0xf0u) - (r3);
    r5 = r2;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = 0x140u;
    if (Z) { r1 = 0x190u; }
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    r6 = r3;
    r1 = (r4) - (r12);
    if (!N) { goto L_0029a45c; }
    r5 = (r2) + (r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r5 = 0x0u; }
    r0 = 0x0u;
L_0029a45c:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0029a474; }
    r6 = (r3) + (r1);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N != V) { r6 = 0x0u; }
    r1 = 0x0u;
L_0029a474:;
    r8 = 0x44ea00u;
    r4 = _cfg_rd32(r8);
    r0 = (r0) | ((r1 << 16u));
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x32cu);
    r7 = 0x0u;
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_0029a4b8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_0029a4b8:;
    r4 = _cfg_rd32(r8);
    r1 = r6;
    r0 = r5;
    r0 = (r0) | ((r1 << 16u));
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x34cu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_0029a4fc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_0029a4fc:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029d924, 236)
// 54 ARM instructions through pop {r4, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_0029d924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d924");
extern "C" u32 __h18_lift_0029d924(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x44e140u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32((r1 + 0x4u));
    r1 = (r4) + (0x1000u);
    r2 = _cfg_rd32((r1 + 0x2dcu));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0029d9f8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029d994; }
    r0 = 0x1e60u;
    r3 = 0x0u;
    r2 = 0x4u;
    _cfg_wr8((r0 + r4), r3);
    r0 = _cfg_rd32((r1 + 0x2dcu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { _cfg_wr32((r1 + 0x2e0u), r2); }
    if (!Z) { _cfg_wr32((r1 + 0x2dcu), r2); r1 = (r1 + 0x2dcu); }
    if (!Z) { r0 = 0x8u; }
    if (!Z) { _cfg_wr32((r1 + 0x4u), r0); }
    r0 = (r4) + (0x400u);
    r2 = 0x0u;
    r1 = 0x4u;
    r0 = (r0) + (0x3ecu);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    goto L_0029d9c8;
L_0029d994:;
    r0 = 0x1e66u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_0029d9bc; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0xau, N, Z, C, V); }
    if (Z) { goto L_0029d9bc; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V); }
    if (!Z) { goto L_0029d9c8; }
L_0029d9bc:;
    r0 = 0x1u;
    _cfg_wr32((r1 + 0x2e8u), r0);
    r0 = __h18_call_00293e4c(r0, r1, r2, r3);
L_0029d9c8:;
    r0 = 0x1e67u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V); }
    if (Z) { goto L_0029d9ec; }
    r0 = 0x1e62u;
    r0 = _cfg_rd8s((r0 + r4));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_00258c58(r0, r1, r2, r3);
L_0029d9ec:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    return __h18_call_00258c58(r0, r1, r2, r3);
L_0029d9f8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a83d0, 236)
// 54 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_002a83d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a83d0");
extern "C" u32 __h18_lift_002a83d0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r0;
    r0 = 0x4u;
    r0 = __h18_call_002bb480(r0, r1, r2, r3);
    r0 = __h18_call_002bb410(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_002c57c4(r0, r1, r2, r3); }
    r6 = 0xc8a0cff0u;
    r7 = 0xe0a0cc08u;
    r8 = 0xc8a0cc02u;
L_002a83fc:;
    /* nop/hint */
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r0 = r9;
    /* nop/hint */
    r0 = __h18_call_0014ff80(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    r0 = r4;
    if (!Z) { (void)_cfg_sub_f(r0, r7, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r4, r8, N, Z, C, V); }
    if (Z) { goto L_002a8454; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a8480; }
    r0 = __h18_call_002bb410(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_002c5624(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_002a8494;
L_002a8454:;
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
    goto L_002a83fc;
L_002a8480:;
    /* nop/hint */
    r0 = __h18_call_002bb410(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_002c57c4(r0, r1, r2, r3); }
L_002a8494:;
    r0 = 0xc8a0cffcu;
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    r0 = r4;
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

// DECOMP_FUNC(0x0011b3b8, 240)
// 50 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 40 bytes.
extern "C" u32 engine_func_0011b3b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = r1;
    r6 = r3;
    r0 = engine_func_002b7488(r0, r1, r2, r3);
    r3 = (~(0x0u));
    r2 = r6;
    r1 = r5;
    r0 = (r4) + (0x138u);
    r0 = func_0011bb60(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x128u), r5);
    r1 = (r4) + (0x12000u);
    _cfg_wr8((r4 + 0x12cu), r0);
    r2 = (0x11b3f8u) + (0x88u);
    r1 = (r1) + (0xa20u);
    r0 = (r4) + (0x138u);
    r0 = engine_func_002c15d8(r0, r1, r2, r3);
    r1 = (r4) + (0x12000u);
    r2 = (0x11b40cu) + (0x80u);
    r1 = (r1) + (0xa30u);
    r0 = (r4) + (0x138u);
    r0 = engine_func_002c15d8(r0, r1, r2, r3);
    r1 = (r4) + (0x12800u);
    r2 = (0x11b420u) + (0x74u);
    r1 = (r1) + (0x228u);
    r0 = (r4) + (0x138u);
    r0 = engine_func_002c15d8(r0, r1, r2, r3);
    r1 = (r4) + (0x12800u);
    r2 = 0x410374u;
    r1 = (r1) + (0x238u);
    r0 = (r4) + (0x138u);
    r0 = engine_func_002c15d8(r0, r1, r2, r3);
    r1 = (r4) + (0x10000u);
    r2 = 0x410364u;
    r1 = (r1) + (0x2a40u);
    r0 = (r4) + (0x138u);
    r0 = engine_func_002c15d8(r0, r1, r2, r3);
    r0 = engine_func_002b7488(r0, r1, r2, r3);
    r5 = r0;
    r1 = r5;
    r0 = (r4) + (0x138u);
    r0 = ui_func_002b6030(r0, r1, r2, r3);
    r1 = r0;
    r0 = r5;
    r0 = engine_func_002af624(r0, r1, r2, r3);
    r0 = r4;
    r0 = engine_func_00126c38(r0, r1, r2, r3);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00210188, 240)
// 59 ARM instructions through pop {r3, r4, r5, r6, r7, r8, sb, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00210188(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00210188");
extern "C" u32 __h18_lift_00210188(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = r1;
    r0 = _cfg_rd32(r0);
    r7 = r3;
    r3 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x18u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    r0 = (r5) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    r8 = 0x0u;
    if (!N) { goto L_002101f0; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00210258; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_00210244; }
L_002101d8:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r8);
    /* nop/hint */
    goto L_00210258;
L_002101f0:;
    r0 = _cfg_rd32(r4);
    r3 = r7;
    r2 = r6;
    r1 = sp;
    r12 = _cfg_rd32((r0 + 0x28u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0xd9004586u; }
    r0 = r5;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    r0 = (r5) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (!N) { goto L_00210260; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_00210258; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_002101d8; }
L_00210244:;
    /* nop/hint */
    r0 = __h18_call_002bce48(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002101d8;
L_00210258:;
    r0 = r5;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00210260:;
    r0 = 0x0u;
    r4 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    r0 = r4;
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

// DECOMP_FUNC(0x00287300, 240)
// 58 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_00287300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287300");
extern "C" u32 __h18_lift_00287300(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r6 = _cfg_sub_f(r1, 0x0u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = s[0];
    s[0] = 0x3f800000u;
    _cfg_wr32((r0 + 0x7cu), s[0]);
    if (N == V) { r0 = _cfg_rd32((r5 + 0x58u)); }
    if (N == V) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_002873e0; }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z || (N != V)) { goto L_002873e0; }
    r4 = _cfg_rd32((r5 + 0x60u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002873e0; }
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r5 + 0x54u));
    r2 = _cfg_rd32((r1 + 0x24u));
    r1 = _cfg_rd32((r0 + (r6 << 2u)));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    s[0] = 0x0u;
    _cfg_wr32((r5 + 0x5cu), r6);
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_002873e0; }
    r0 = _cfg_rd32((r5 + 0x58u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_002873a8; }
    r0 = _cfg_rd32((r5 + 0x2cu));
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x148u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002873a8; }
    r2 = _cfg_rd32((r0 + 0x28u));
    r0 = _cfg_rd32((r0 + 0x14cu));
    r3 = _cfg_rd32((r2 + 0x28u));
    r2 = _cfg_rd32((r2 + 0x1cu));
    r0 = r1 + (r0 * r3);
    r0 = _cfg_rd32((r2 + (r0 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_rd32((r0 + 0x48u)); }
L_002873a8:;
    r1 = (r4) + (0x44u);
    r0 = _cfg_rd32((r4 + 0x50u));
    _cfg_vcmp_f(s[16], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[16] = s[0]; }
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r4 + 0x4cu));
    s[2] = s[16];
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x38u));
    _cfg_wr32((r4 + 0x38u), s[0]);
    _cfg_wr32((r4 + 0x3cu), r0);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x58u), r0);
L_002873e0:;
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
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x002a6108, 240)
// 53 ARM instructions through bx lr; trailing data: 28 bytes.
extern "C" u32 engine_func_002a6108(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    r2 = 0x4210b0u;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr32((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x18u), r1);
    r3 = _cfg_rd32((r0 + 0x1cu));
    _cfg_wr32((r0 + 0x20u), r1);
    r4 = 0x421cd4u;
    r3 = (r3) & (0xc0000000u);
    r3 = (r3) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0x1cu), r3);
    _cfg_wr32((r0 + 0x24u), r1);
    _cfg_wr32((r0 + 0x28u), r1);
    r3 = _cfg_rd32((r0 + 0x2cu));
    r12 = 0x421ca0u;
    s[0] = 0x0u;
    r3 = (r3) & (0xc0000000u);
    r3 = (r3) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0x2cu), r3);
    _cfg_wr32((r0 + 0x34u), r4);
    _cfg_wr32((r0 + 0x30u), r12);
    s[1] = 0x3f800000u;
    _cfg_wr32((r0 + 0x3cu), s[0]);
    _cfg_wr32((r0 + 0x38u), s[0]);
    _cfg_wr32((r0 + 0x40u), s[1]);
    r4 = (r0) + (0x44u);
    r3 = 0x15555cu;
    r2 = 0x1u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r0 + 0x50u), r1);
    _cfg_wr32((r0 + 0x4cu), r3);
    _cfg_wr32((r0 + 0x54u), r1);
    _cfg_wr8((r0 + 0x58u), r2);
    r2 = 0x420d6cu;
    _cfg_wr8((r0 + 0x59u), r1);
    _cfg_wr8((r0 + 0x5au), r1);
    _cfg_wr32((r0 + 0x5cu), r1);
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x60u), r1);
    _cfg_wr32((r0 + 0x64u), r1);
    _cfg_wr32((r0 + 0x68u), r1);
    _cfg_wr32((r0 + 0x6cu), r1);
    r1 = _cfg_rd32((r0 + 0x70u));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0x70u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bf674, 240)
// 53 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 28 bytes.
extern "C" u32 __h18_lift_003bf674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bf674");
extern "C" u32 __h18_lift_003bf674(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    s[17] = 0x0u;
    r0 = __h18_call_0025c1dc(r0, r1, r2, r3);
    r5 = 0x88888889u;
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = __h18_call_00290a4c(r0, r1, r2, r3); }
    { u64 _p = (static_cast<u64>(r5) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r4 = (r4) + (0x2c00u);
    r4 = (r4) + (0x32cu);
    r0 = (((r0 >> 5u)) >= 32u ? 0u : ((r0) >> (((r0 >> 5u)) & 31u)));
    s[0] = r0;
    r0 = _cfg_rd32(r4);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    s[16] = _cfg_u32(static_cast<float>(s[0]));
    if (!Z) { s[0] = r0; }
    if (!Z) { s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0]))); }
    _cfg_vcmp_f(s[16], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[16] = s[17]; }
    if (!C) { goto L_003bf6e4; }
    r1 = 0x42f00000u;
    r0 = s[16];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { s[16] = 0x42f00000u; }
L_003bf6e4:;
    /* nop */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x76u));
    s[1] = 0x40200000u;
    s[0] = r0;
    s[17] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = s[17];
    r0 = __h18_call_002b9cf8(r0, r1, r2, r3);
    s[2] = 0x42a00000u;
    s[1] = 0x3c088889u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[17]) * _cfg_f32(s[2])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[16] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = __h18_call_0023ebf0(r0, r1, r2, r3);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    s[0] = _cfg_rd32((r0 + 0x20u));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00107050, 244)
// 54 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 28 bytes.
extern "C" u32 engine_func_00107050(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x433130u;
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00107120; }
    r0 = 0x4528u;
    r0 = AsdMemory_func_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_0010711c; }
    r1 = 0x2a32bcu;
    r3 = 0x60u;
    r2 = 0xb8u;
    r0 = (r0) + (0xcu);
    r0 = ui_func_002c5f58(r0, r1, r2, r3);
    r1 = 0x450cu;
    r0 = (r0) - (0xcu);
    r7 = 0x0u;
    _cfg_wr8((r1 + r0), r7);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x510u);
    r0 = engine_func_00121ec4(r0, r1, r2, r3);
    r4 = (r0) - (0x4000u);
    r4 = (r4) - (0x510u);
    r5 = (r0) + (0x10u);
    r1 = 0x4000u;
    _cfg_wr32((r0 + 0x10u), r7);
    r0 = aocThread_func_00121e08(r0, r1, r2, r3);
    r0 = 0x110f10u;
    _cfg_wr32((sp + 0x8u), r4);
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = 0x3ff2ccu;
    r2 = r3;
    r1 = 0x2u;
    r0 = engine_func_002c5978(r0, r1, r2, r3);
    r1 = 0x4524u;
    _cfg_wr32((r1 + r4), r0);
    r1 = 0x1u;
    r2 = r1;
    r0 = sp;
    _cfg_wr32(sp, r7);
    r0 = engine_func_002c54d8(r0, r1, r2, r3);
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00107114; }
    r1 = _cfg_rd32(sp);
    r0 = 0x0u;
    _cfg_wr32(r5, r1);
L_00107114:;
    r1 = (((r0 >> 31u)) >= 32u ? 0u : ((r1) >> (((r0 >> 31u)) & 31u))); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = engine_func_002c5468(r0, r1, r2, r3); }
L_0010711c:;
    _cfg_wr32(r6, r4);
L_00107120:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00147ee8, 248)
// 60 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_00147ee8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00147ee8");
extern "C" u32 __h18_lift_00147ee8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x3cu);
    r8 = r1;
    r9 = 0x0u;
    r7 = 0x44e3b0u;
L_00147efc:;
    r2 = 0x0u;
    r3 = (sp) + (0x10u);
    r12 = (sp) + (0x28u);
    r0 = _cfg_rd32((r7 + 0x90u));
    _cfg_wr32((sp + 0x20u), r2);
    r1 = _cfg_rd32((r7 + 0x94u));
    r4 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x4u), r3);
    _cfg_wr32(sp, r12);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r5 = r2;
    r11 = r2;
    r6 = 0x1u;
    r3 = r2;
    r1 = (sp) + (0x18u);
    r0 = (sp) + (0x14u);
    r0 = __h18_call_0013b508(r0, r1, r2, r3);
    r1 = 0xfbc00000u;
    r4 = r0;
    (void)_cfg_sub_f(r1, (r4 << 22u), N, Z, C, V);
    if (Z) { goto L_00147fa8; }
    r0 = (r4) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_00147f90; }
    r12 = _cfg_rd32((r7 + 0x48u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00147f90; }
    r0 = _cfg_rd32((sp + 0x10u));
    r3 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0x28u));
    _cfg_wr32(sp, r11);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = (sp) + (0x14u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r7 + 0x88u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r6 = r0;
L_00147f90:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((sp + 0x10u)); }
    r5 = _cfg_rd32((sp + 0x14u));
    r9 = _cfg_rd32((sp + 0x18u));
    r10 = r6;
    if (!Z) { _cfg_wr32(r8, r1); }
L_00147fa8:;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r10)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00147efc; }
    r0 = (r4) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_00147fcc; }
    (void)_cfg_sub_f(r9, 0x3u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x3cu)); }
    if (Z) { (void)_cfg_sub_f(r0, r5, N, Z, C, V); }
    if (!Z) { goto L_00147efc; }
L_00147fcc:;
    sp = (sp) + (0x44u);
    r0 = r4;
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

// DECOMP_FUNC(0x0020d690, 248)
// 53 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 36 bytes.
extern "C" u32 __h18_lift_0020d690(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0020d690");
extern "C" u32 __h18_lift_0020d690(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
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
    r0 = 0x447a78u;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0x84u);
    r7 = 0x1u;
    r5 = _cfg_rd32(r0);
    r6 = 0x0u;
    r1 = (0x20d6b0u) + (0xb8u);
    r4 = (r5) + (0xc000u);
    r4 = (r4) + (0xbd0u);
    r2 = (r5) + (0xc800u);
    _cfg_wr8(r4, r7);
    _cfg_wr32((r4 + 0x4u), r6);
    r2 = (r2) + (0x3dcu);
    _cfg_wr32((r4 + 0x8u), r6);
    r0 = sp;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x7u;
    r0 = sp;
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x1cu), r0);
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r2 = (r4) + (0xcu);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    s[0] = 0x0u;
    r0 = _cfg_rd32((r4 + 0x1cu));
    s[1] = _cfg_rd32((r4 + 0x18u));
    s[2] = s[0];
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
    s[0] = 0x42480000u;
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = 0x0u;
    s[2] = s[0];
    s[1] = s[0];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0025c0f0(r0, r1, r2, r3);
    r1 = 0x25u;
    r0 = 0xau;
    r0 = __h18_call_002c5ab8(r0, r1, r2, r3);
    r0 = (r5) + (0xcc00u);
    r0 = (r0) + (0xd8u);
    r5 = (r5) + (0xcc00u);
    r5 = (r5) + (0xdcu);
    _cfg_wr8(r0, r7);
    _cfg_wr32(r5, r6);
    sp = (sp) + (0x84u);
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

// DECOMP_FUNC(0x00226b2c, 248)
// 47 ARM instructions through pop {r3, r4, r5, r6, r7, pc}; trailing data: 60 bytes.
extern "C" u32 __h18_lift_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlActionReflect_func_00226b2c");
extern "C" u32 __h18_lift_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r6 = r2;
    r7 = r3;
    r1 = 0x1bcu;
    r0 = (0x226b4cu) + (0x9cu);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x68u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr16(r0, r5);
    r1 = 0x0u;
    _cfg_wr16((r0 + 0x2u), r6);
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr8((r0 + 0x5u), r1);
    _cfg_wr16((r0 + 0x6u), r1);
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr32((r0 + 0x8u), r7);
    r3 = (r0) + (0x18u);
    _cfg_wr32((r0 + 0x10u), r1);
    r2 = (~(0x0u));
    _cfg_wr32((r0 + 0x14u), r1);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0x28u), r1);
    _cfg_wr32((r0 + 0x2cu), r1);
    _cfg_wr32((r0 + 0x4cu), r1);
    _cfg_wr32((r0 + 0x50u), r1);
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x8u), r0); }
    r1 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0xcu), r0); }
    if (Z) { goto L_00226bd8; }
    _cfg_wr32((r1 + 0xcu), r0);
    r2 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((r0 + 0x10u), r2);
    _cfg_wr32((r4 + 0xcu), r0);
L_00226bd8:;
    r1 = _cfg_rd32((r4 + 0x4u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x4u), r1);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023b73c, 248)
// 57 ARM instructions through pop {r4, r5, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_0023b73c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023b73c");
extern "C" u32 __h18_lift_0023b73c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r0 = 0x44ea00u;
    r5 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x74u);
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x6f8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023b814; }
    r1 = (r0) + (0x38u);
    r0 = (sp) + (0x40u);
    r0 = __h18_call_002a84ec(r0, r1, r2, r3);
    s[17] = 0x3f800000u;
    s[16] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0023b7e8; }
    r0 = 0x476634u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0023b7dc; }
    r0 = 0x476634u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023b7dc; }
    r0 = 0x4efd6cu;
    r1 = (r0) + (0x10u);
    _cfg_wr32(r0, s[17]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0xcu), s[16]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r1 = (r0) + (0x24u);
    _cfg_wr32((r0 + 0x18u), s[16]);
    _cfg_wr32((r0 + 0x1cu), s[16]);
    _cfg_wr32((r0 + 0x20u), s[16]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    _cfg_wr32((r0 + 0x2cu), s[16]);
    r0 = 0x476634u;
    r0 = r0;
L_0023b7dc:;
    r1 = 0x4efd6cu;
    r0 = (sp) + (0x40u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
L_0023b7e8:;
    r0 = sp;
    r1 = (sp) + (0x40u);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x38u), s[16]);
    _cfg_wr32((sp + 0x34u), s[16]);
    _cfg_wr32((sp + 0x30u), s[16]);
    _cfg_wr32((sp + 0x3cu), s[17]);
    r2 = r5;
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
L_0023b814:;
    sp = (sp) + (0x74u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0024f5ec, 248)
extern "C" u32 __h18_lift_0024f5ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024f5ec");
extern "C" u32 __h18_lift_0024f5ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[9] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[10] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[3]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    s[4] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    s[11] = 0x3f800000u;
    r4 = 0xb8d1b717u;
    s[2] = 0x0u;
    s[13] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[9]));
    r5 = (r4) + (0x80000000u);
    s[12] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[10]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[13] = _cfg_u32(_cfg_f32(s[13]) - (_cfg_f32(s[5]) * _cfg_f32(s[4])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) - (_cfg_f32(s[3]) * _cfg_f32(s[9])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[1]) * _cfg_f32(s[10])));
    _cfg_wr32(r0, s[13]);
    _cfg_wr32(r1, s[12]);
    _cfg_wr32(r2, s[0]);
    s[3] = _cfg_rd32(r0);
    s[4] = _cfg_rd32(r1);
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[4] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[11]) / _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32(r0, s[1]);
    s[1] = _cfg_rd32(r1);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32(r1, s[1]);
    s[1] = _cfg_rd32(r2);
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32(r2, s[0]);
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (C) { goto L_0024f68c; }
    (void)_cfg_sub_f(r12, r5, N, Z, C, V);
    if (N != V) { _cfg_wr32(r0, s[2]); }
L_0024f68c:;
    r12 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (C) { goto L_0024f6a0; }
    (void)_cfg_sub_f(r12, r5, N, Z, C, V);
    if (N != V) { _cfg_wr32(r1, s[2]); }
L_0024f6a0:;
    r12 = _cfg_rd32(r2);
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (C) { goto L_0024f6b4; }
    (void)_cfg_sub_f(r12, r5, N, Z, C, V);
    if (N != V) { _cfg_wr32(r2, s[2]); }
L_0024f6b4:;
    s[0] = _cfg_rd32(r0);
    s[2] = _cfg_rd32(r1);
    s[1] = _cfg_rd32(r2);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[7])));
    s[0] = _cfg_u32((-_cfg_f32(s[0])) - (_cfg_f32(s[1]) * _cfg_f32(s[8])));
    _cfg_wr32(r3, s[0]);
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


// DECOMP_FUNC(0x002ae074, 248)
// 60 ARM instructions through pop {r3, r4, r5, r6, r7, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_002ae074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae074");
extern "C" u32 __h18_lift_002ae074(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r4 = r2;
    r6 = r0;
    r0 = _cfg_rd32((r0 + 0x2cu));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ae0a0; }
    r2 = _cfg_rd32(r0);
    r3 = 0x40000092u;
    r2 = (r3) & ~(r2); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = 0x0u; }
L_002ae0a0:;
    r2 = 0x0u;
    { u32 _a = (r0 + 0xe0u); u32 _wb = (r0 + 0xe0u); r3 = _cfg_rd32(_a); r0 = _wb; }
    r5 = r1;
    r7 = sp;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r3); }
    if (Z) { r0 = r2; }
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r3 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r3) + (r0); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    _cfg_wr32(sp, r2);
    if (Z) { goto L_002ae110; }
    r0 = r1;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = r5;
    r0 = r7;
    r0 = __h18_call_002c31e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002ae110; }
    r1 = _cfg_rd32(sp);
    r0 = (r0) - (r1);
    r0 = (r0) - (0x1cu);
    r5 = _cfg_asr32(r0, 4u); _cfg_logic_f(r5, N, Z);
    if (!N) { goto L_002ae128; }
L_002ae110:;
    r0 = 0x0u;
    s[0] = 0x0u;
    _cfg_wr32(r4, s[0]);
    _cfg_wr32((r4 + 0x4u), s[0]);
    _cfg_wr32((r4 + 0x8u), s[0]);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_002ae128:;
    r0 = _cfg_rd32((r6 + 0x2cu));
    r0 = _cfg_rd32((r0 + 0x220u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = (r5) + ((r5 << 1u));
    r1 = (r0) + ((r1 << 4u));
    r0 = _cfg_rd32((r1 + 0x1cu));
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = _cfg_rd32((r1 + 0x2cu));
    _cfg_wr32(r4, r2);
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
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

// DECOMP_FUNC(0x0035877c, 248)
// 59 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0035877c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035877c");
extern "C" u32 __h18_lift_0035877c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x74u);
    r8 = r1;
    r4 = r0;
    r6 = 0x0u;
    r0 = __h18_call_003589c8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00358860; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r10 = 0xe0e10bfdu; }
    if (C && !Z) { r9 = (r8) & ~(0x80u); }
    if (!C || Z) { goto L_0035885c; }
L_003587b4:;
    r0 = (r4) + ((r5 << 4u));
    r11 = (sp) + (0x10u);
    r0 = (r0) + (0x1cu);
    r0 = __h18_call_00358fa4(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    if (Z) { r0 = r10; }
    if (Z) { goto L_0035882c; }
    r0 = 0x0u;
    _cfg_wr32((sp + 0xcu), r0);
    r1 = 0x60u;
    r0 = r11;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x12u;
    r1 = 0x2u;
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32(r4);
    r3 = (sp) + (0xcu);
    r2 = 0x60u;
    r1 = r11;
    r12 = _cfg_rd32((r0 + 0x34u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r1 = 0xfdc00000u;
    (void)_cfg_sub_f(r1, (r0 << 22u), N, Z, C, V);
    if (Z) { goto L_0035882c; }
    r1 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8810befu; }
L_0035882c:;
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0035884c; }
    r0 = _cfg_rd8((sp + 0x1cu));
    _cfg_logic_f((r0) & (r9), N, Z);
    if (!Z) { goto L_00358848; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0035884c; }
L_00358848:;
    r6 = (r6) + (0x1u);
L_0035884c:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_003587b4; }
L_0035885c:;
    r0 = r6;
L_00358860:;
    sp = (sp) + (0x74u);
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

// DECOMP_FUNC(0x0012d53c, 252)
// 57 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_0012d53c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012d53c");
extern "C" u32 __h18_lift_0012d53c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = _cfg_rd32(r0);
    r2 = 0x4u;
    r1 = 0x20u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    r6 = r0;
    r4 = 0x0u;
    r0 = r5;
    r3 = _cfg_rd32((r1 + 0x8u));
    r2 = 0x4u;
    r1 = 0x14u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = r0;
    r2 = 0x14u;
L_0012d584:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    _cfg_wr8(r0, r4);
    r0 = (r0 + 0x1u);
    if (!Z) { goto L_0012d584; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012d5ac; }
    _cfg_wr32(r1, r4);
    _cfg_wr32((r1 + 0x4u), r4);
    _cfg_wr32((r1 + 0x8u), r4);
    _cfg_wr32((r1 + 0xcu), r4);
    _cfg_wr32((r1 + 0x10u), r4);
L_0012d5ac:;
    r0 = 0x20000000u;
    _cfg_wr32(r1, r0);
    r0 = 0x410568u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = 0x41056cu;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x8u), r0);
    r0 = 0x410570u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x10u), r0);
    r0 = 0x410574u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0xcu), r0);
    r0 = r6; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0012d61c; }
    _cfg_wr32((r0 + 0x4u), r5);
    r2 = 0x1u;
    _cfg_wr8((r0 + 0x8u), r4);
    s[0] = 0x3f000000u;
    _cfg_wr8((r0 + 0x9u), r2);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    r2 = 0x421304u;
    _cfg_wr32((r0 + 0x14u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), r1);
    _cfg_wr32(r0, r2);
L_0012d61c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0026330c, 252)
// 59 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_0026330c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026330c");
extern "C" u32 __h18_lift_0026330c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = r1;
    r1 = 0x409398u;
    sp = (sp) - (0x20u);
    r5 = r0;
    r4 = r2;
    { u32 _a = r1; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = r3;
    { u32 _a = (sp + 0x10u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = (r4) + (0x38u);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[5] = _cfg_rd32((r4 + 0xdcu));
    s[3] = _cfg_rd32((sp + 0x8u));
    s[8] = _cfg_rd32((r4 + 0xacu));
    s[7] = _cfg_rd32((r4 + 0xbcu));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[3]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[3]));
    s[12] = _cfg_rd32((r4 + 0xe0u));
    s[4] = _cfg_rd32((r4 + 0xe4u));
    s[15] = _cfg_rd32((r4 + 0xd8u));
    s[0] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_rd32((sp + 0x4u));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[3]));
    s[11] = _cfg_rd32((r4 + 0xb0u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[15]) * _cfg_f32(s[1])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[12]) * _cfg_f32(s[0])));
    s[6] = _cfg_rd32((r4 + 0xb4u));
    s[14] = _cfg_rd32((r4 + 0xa8u));
    s[10] = _cfg_rd32((r4 + 0xc0u));
    s[9] = _cfg_rd32((r4 + 0xc4u));
    s[13] = _cfg_rd32((r4 + 0xb8u));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[14]) * _cfg_f32(s[1])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[11]) * _cfg_f32(s[0])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[13]) * _cfg_f32(s[1])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[10]) * _cfg_f32(s[0])));
    s[4] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[4]));
    s[2] = 0x3f800000u;
    r0 = (sp) + (0x10u);
    r0 = (r0) + ((r6 << 2u));
    s[3] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[6]));
    s[1] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[9]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[4]));
    s[4] = 0x43700000u;
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = 0x3f000000u;
    s[0] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[2] = _cfg_rd32(r0);
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((r5 + 0x8u), r0);
    sp = (sp) + (0x20u);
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

// DECOMP_FUNC(0x001db340, 256)
// 50 ARM instructions through pop {r3, r5, r6, pc}; trailing data: 56 bytes.
extern "C" u32 __h18_lift_001db340(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdCec_func_001db340");
extern "C" u32 __h18_lift_001db340(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r6 = 0x0u;
    r5 = 0x464fa8u;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001db388; }
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001db37c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001db37c:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r6);
L_001db388:;
    r1 = 0xa3u;
    r0 = (0x1db394u) + (0x78u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x1cu;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r0);
    _cfg_wr8(r5, r6);
    _cfg_wr32((r0 + 0x10u), r6);
    _cfg_wr32((r0 + 0x14u), r6);
    r1 = r4;
    r0 = 0x8u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_00263720(r0, r1, r2, r3); }
    r1 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((r1 + 0xcu), r0);
    r0 = 0x8bcu;
    r1 = r4;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (!Z) { r0 = __h18_call_00358e34(r0, r1, r2, r3); }
    r1 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((r1 + 0x18u), r0);
    r0 = 0x1u;
    r3 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a30a8, 256)
// 59 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_002a30a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a30a8");
extern "C" u32 __h18_lift_002a30a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0x4000u);
    r5 = (r5) + (0x510u);
    sp = (sp) - (0x28u);
    r2 = _cfg_rd32(r5);
    r4 = r0;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a3114; }
    r1 = 0x0u;
    r0 = r1;
    r6 = (sp) + (0x4u);
    _cfg_wr32(sp, r1);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = r1;
    r2 = 0x1u;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    r6 = r0;
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0xff800000u;
    (void)_cfg_sub_f(r0, (r6 << 22u), N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { r0 = 0x0u; }
    _cfg_logic_f((r0) ^ (0x1u), N, Z);
    if (!Z) { goto L_002a318c; }
L_002a3114:;
    r0 = r5;
    r0 = __h18_call_002bac34(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x20u), r4);
    r1 = _cfg_rd32((r5 + 0xcu));
    r4 = 0x4u;
    _cfg_wr32((sp + 0x10u), r4);
    r4 = 0x158fb4u;
    r0 = r5;
    r3 = 0x11u;
    _cfg_wr32((sp + 0x14u), r4);
    r4 = 0x158fd0u;
    r12 = (~(0x1u));
    r2 = 0x158ac0u;
    _cfg_wr32((sp + 0x18u), r4);
    r4 = 0x158fc4u;
    _cfg_wr32((sp + 0x1cu), r4);
    r5 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r4 = 0x0u;
    _cfg_wr32((sp + 0xcu), r4);
    r1 = (r1) + (r5);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r3 = (sp) + (0x20u);
    r1 = (sp) + (0x10u);
    r0 = __h18_call_002bce50(r0, r1, r2, r3);
    r1 = (r0) & (0x7e00000u);
    (void)_cfg_sub_f(r1, 0x600000u, N, Z, C, V);
    if (!Z) { r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z); }
    if (Z) { goto L_002a318c; }
    r0 = __h18_call_002c5468(r0, r1, r2, r3);
L_002a318c:;
    sp = (sp) + (0x28u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00269644, 260)
// 61 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 16 bytes.
extern "C" u32 engine_func_00269644(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = 0xcu;
    r1 = 0x3574ecu;
    r2 = 0x70u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = (r0) + (0x1acu);
    r0 = ui_func_002c5f58(r0, r1, r2, r3);
    r1 = 0x3574e0u;
    r3 = 0xcu;
    r2 = 0x14u;
    r0 = (r0) + (0x540u);
    r0 = ui_func_002c5f58(r0, r1, r2, r3);
    r6 = 0x0u;
    r5 = (r0) - (0x6a0u);
    _cfg_wr32((r0 - 0x6a0u), r6);
    r0 = (r0) - (0x400u);
    r1 = 0x150u;
    r0 = (r0) - (0x29cu);
    r0 = engine_func_002c4b30(r0, r1, r2, r3);
    s[16] = 0x0u;
    r4 = 0x0u;
L_00269698:;
    r0 = (r5) + (r4);
    r1 = ((r4 << 3u)) - (r4);
    _cfg_wr8((r0 + 0x154u), r6);
    r0 = (r5) + ((r1 << 4u));
    r0 = (r0) + (0x160u);
    r0 = battle_func_0023d460(r0, r1, r2, r3);
    r1 = (r4) + ((r4 << 2u));
    r4 = (r4) + (0x1u);
    r0 = (r5) + ((r1 << 2u));
    (void)_cfg_sub_f(r4, 0xcu, N, Z, C, V);
    _cfg_wr8((r0 + 0x6a0u), r6);
    r0 = (r0 + 0x6a0u);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0xcu), s[16]);
    _cfg_wr32((r0 + 0x10u), s[16]);
    if (!C) { goto L_00269698; }
    _cfg_wr32((r5 + 0x790u), r6);
    _cfg_wr32((r5 + 0x794u), r6);
    _cfg_wr8((r5 + 0x798u), r6);
    r0 = (r5) - (0x4cu);
    _cfg_wr8((r5 - 0x4cu), r6);
    r2 = 0xffu;
    _cfg_wr32((r5 - 0x48u), r6);
    _cfg_wr8((r0 + 0x8u), r2);
    r1 = 0x2010000u;
    _cfg_wr32((r5 - 0x40u), r6);
    r2 = (r5) - (0x2cu);
    _cfg_wr32((r5 - 0x38u), r6);
    _cfg_wr32((r5 - 0x34u), r6);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    _cfg_wr32((r5 - 0x24u), r6);
    _cfg_wr32((r5 - 0x1cu), r6);
    _cfg_wr32((r5 - 0x18u), r6);
    _cfg_wr32((r5 - 0x14u), r6);
    _cfg_wr32((r5 - 0x10u), r6);
    _cfg_wr32((r5 - 0xcu), r6);
    _cfg_wr32((r5 - 0x8u), r6);
    _cfg_wr32((r0 + 0x48u), r6);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0027fab8, 260)
// 61 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_0027fab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027fab8");
extern "C" u32 __h18_lift_0027fab8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r6 = r0;
    r7 = 0x447e58u;
    r4 = r5;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    s[18] = s[2];
    s[16] = s[0]; s[17] = s[1];
    sp = (sp) - (0xcu);
    s[20] = 0x0u;
    s[21] = 0x42480000u;
    s[19] = 0x41a00000u;
L_0027fae8:;
    r0 = _cfg_rd32(r7);
    r1 = ((r4 << 3u)) - (r4);
    r1 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd8((r1 + 0xcu));
    r1 = (r1 + 0xcu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027fb74; }
    r0 = _cfg_rd32((r1 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = sp;
    if (Z) { goto L_0027fb40; }
    r1 = (r1) + (0x10u);
    s[7] = s[20];
    s[3] = s[21];
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    { u32 _b = r1;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00280cc8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0027fb74; }
    goto L_0027fb6c;
L_0027fb40:;
    r1 = (r1) + (0x10u);
    s[7] = s[19];
    s[3] = s[21];
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    { u32 _b = r1;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00280cc8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0027fb74; }
L_0027fb6c:;
    { u32 _b = sp;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r5 = 0x1u;
L_0027fb74:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x40u, N, Z, C, V);
    if (N != V) { goto L_0027fae8; }
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    r0 = sp;
    r0 = __h18_call_001e294c(r0, r1, r2, r3);
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    sp = (sp) + (0xcu);
    r0 = r5;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00282a90, 260)
// 59 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_00282a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00282a90");
extern "C" u32 __h18_lift_00282a90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r3;
    r10 = r0;
    r0 = 0x435d18u;
    r9 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r8 = _cfg_rd32((sp + 0x34u));
    { u32 _a = (sp + 0x28u); r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_rd32(r0);
    s[16] = _cfg_rd32((sp + 0x30u));
    r1 = r8;
    r0 = __h18_call_003d9acc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x434290u;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r10)));
    if (Z) { goto L_00282af4; }
    r0 = _cfg_rd32(r0);
    r3 = r4;
    r2 = 0x0u;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x3u;
    _cfg_wr8((r0 + 0x4u), r1);
L_00282aec:;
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
L_00282af4:;
    (void)_cfg_sub_f(r5, 0x6du, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    if (N == V) { goto L_00282aec; }
    r0 = _cfg_rd32(r0);
    r3 = r4;
    r2 = 0x0u;
    r0 = __h18_call_00226b2c(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr16((r0 + 0x24u), r9);
    _cfg_wr16((r0 + 0x26u), r5);
    _cfg_wr16((r0 + 0x48u), r6);
    _cfg_wr16((r0 + 0x4au), r7);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r4 = r0;
    _cfg_wr32((r0 + 0x28u), s[16]);
    if (Z) { goto L_00282b70; }
    r1 = r8;
    r0 = (0x282b44u) + (0x40u);
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00282b68; }
    r1 = r8;
    r0 = (0x282b5cu) + (0x30u);
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00282b70; }
L_00282b68:;
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x20u), r0);
L_00282b70:;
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

// DECOMP_FUNC(0x00317bd8, 260)
// 56 ARM instructions through pop {r4, r5, r6, r7, r8, sb, pc}; trailing data: 36 bytes.
extern "C" u32 engine_func_00317bd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x4332a0u;
    r5 = 0x0u;
    sp = (sp) - (0x8cu);
    r7 = r5;
    r6 = 0x1u;
    r9 = 0x2000000u;
L_00317bf4:;
    r0 = (r5) + ((r5 << 1u));
    r0 = (r0) + ((r5 << 4u));
    r4 = (r8) + ((r0 << 2u));
    r0 = _cfg_rd8((r4 + 0x4au));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00317ca4; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00317ca4; }
    r0 = 0x0u;
    r0 = AsdTexture_func_002bd940(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    r1 = (r4) + (0x4u);
    _cfg_wr32(sp, r1);
    r3 = (0x317c34u) + (0x88u);
    r2 = (0x317c38u) + (0x98u);
    r1 = 0x80u;
    r0 = (sp) + (0x8u);
    r0 = engine_func_00252538(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = (sp) + (0x4u);
    r0 = (sp) + (0x8u);
    r0 = engine_func_002c32f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x44u), r0);
    r12 = _cfg_rd32(r4);
    r1 = r0;
    r2 = _cfg_rd32((sp + 0x4u));
    r3 = 0x20000u;
    r0 = r12;
    r0 = engine_func_00257e60(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0xcu), r9);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x3cu), r6);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x40u), r6);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x38u), r7);
    r0 = _cfg_rd32(r4);
    r0 = AsdTexture_func_002bd730(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x48u), r6);
    r0 = _cfg_rd32((r4 + 0x44u));
    r0 = engine_func_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x44u), r7);
L_00317ca4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x1au, N, Z, C, V);
    if (!C) { goto L_00317bf4; }
    sp = (sp) + (0x8cu);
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

// DECOMP_FUNC(0x00324c18, 260)
// 56 ARM instructions through pop {r4, r5, r6, r7, r8, sb, pc}; trailing data: 36 bytes.
extern "C" u32 __h18_lift_00324c18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00324c18");
extern "C" u32 __h18_lift_00324c18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x4332a0u;
    r5 = 0x0u;
    sp = (sp) - (0x8cu);
    r7 = r5;
    r9 = 0x2000000u;
    r6 = 0x1u;
L_00324c34:;
    r0 = (r5) + ((r5 << 1u));
    r0 = (r0) + ((r5 << 4u));
    r4 = (r8) + ((r0 << 2u));
    r0 = _cfg_rd8((r4 + 0x4au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00324ce4; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00324ce4; }
    r0 = 0x0u;
    r0 = __h18_call_002bd940(r0, r1, r2, r3);
    _cfg_wr32(r4, r0);
    r1 = (r4) + (0x4u);
    _cfg_wr32(sp, r1);
    r3 = (0x324c74u) + (0x88u);
    r2 = (0x324c78u) + (0x98u);
    r1 = 0x80u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_00252538(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = (sp) + (0x4u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002c32f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x44u), r0);
    r12 = _cfg_rd32(r4);
    r1 = r0;
    r2 = _cfg_rd32((sp + 0x4u));
    r3 = 0x10000u;
    r0 = r12;
    r0 = __h18_call_00257e60(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0xcu), r9);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x3cu), r6);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x40u), r6);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x38u), r7);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002bd730(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x48u), r6);
    r0 = _cfg_rd32((r4 + 0x44u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x44u), r7);
L_00324ce4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x1au, N, Z, C, V);
    if (!C) { goto L_00324c34; }
    sp = (sp) + (0x8cu);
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

// DECOMP_FUNC(0x0020eca8, 264)
// 63 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 12 bytes.
extern "C" u32 ui_func_0020eca8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = ui_func_002c0ac8(r0, r1, r2, r3);
    r0 = 0x435d00u;
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020eda0; }
    r5 = (r0) + (0x3000u);
    r7 = 0x0u;
    r0 = _cfg_rd32((r5 + 0x28u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r5 + 0x34u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0020ed9c; }
    r6 = 0x44ea00u;
    s[0] = 0x0u;
    r0 = 0x6u;
    r4 = _cfg_rd32(r6);
    r0 = engine_func_00286834(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x26cu);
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
    if (Z) { goto L_0020ed30; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_0020ed30:;
    r0 = _cfg_rd32((r5 + 0x34u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x26cu);
    r0 = _cfg_rd32(r4);
    r1 = (r0) - (0x1u);
    r2 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r4, r1);
    r1 = (r4) + ((r1 << 2u));
    r2 = _cfg_rd8((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_0020ed88; }
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_0020ed88:;
    r0 = _cfg_rd32(r6);
    r0 = ui_func_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop */
    r0 = ui_func_002c1abc(r0, r1, r2, r3);
L_0020ed9c:;
    r0 = r7;
L_0020eda0:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023cd5c, 264)
// 59 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 28 bytes.
extern "C" u32 camp_func_0023cd5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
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
    r0 = 0x1u;
    r9 = r2;
    r10 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x8u);
    r1 = (sp) + (0x38u);
    s[16] = _cfg_rd32((sp + 0x34u));
    { u32 _b = r1;
    r7 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r2 = r4;
    r1 = 0x439c88u;
    r6 = _cfg_rd32((sp + 0x30u));
    r5 = _cfg_rd32((r1 + 0x20u));
    _cfg_wr32((sp + 0x4u), r0);
    r1 = r9;
    r0 = (r5) + (0x2000u);
    r0 = (r0) + (0x460u);
    _cfg_wr32(sp, r6);
    r0 = camp_func_0028a180(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z) { r1 = 0x3fau; }
    if (Z) { goto L_0023cde8; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x403u; }
    if (Z) { goto L_0023cde8; }
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (Z) { r1 = 0x40cu; }
    if (Z) { goto L_0023cde8; }
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (Z) { r1 = 0x415u; }
    if (Z) { goto L_0023cde8; }
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (Z) { r1 = 0x41fu; }
L_0023cde8:;
    r0 = 0x15u;
    r0 = camp_func_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32(sp, s[16]);
    _cfg_wr32((sp + 0x4u), r1);
    r2 = _cfg_rd16s((r0 + 0xau));
    r3 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r8) + (0x11u);
    r0 = (r2) + (r1);
    r12 = (r7) + (0x27u);
    r1 = (r3) + (r12);
    s[1] = r0;
    s[0] = r1;
    r3 = r6;
    r2 = r10;
    s[2] = 0x0u;
    r1 = r9;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = r5;
    r0 = camp_func_0028a338(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x00253aa0, 264)
// 59 ARM instructions through pop {r4, pc}; trailing data: 28 bytes.
extern "C" u32 __h18_lift_00253aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00253aa0");
extern "C" u32 __h18_lift_00253aa0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = (r4) + (0x20u);
    s[3] = 0x42c80000u;
    r2 = _cfg_rd32((r0 + 0x174u));
    r0 = 0x0u;
    { u32 _b = r3;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    (void)_cfg_sub_f(r2, 0x15u, N, Z, C, V);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    if (!C) { switch (r2) { case 0u: goto L_00253b20; case 1u: goto L_00253b20; case 2u: goto L_00253b28; case 3u: goto L_00253b30; case 4u: goto L_00253b3c; case 5u: goto L_00253b44; case 6u: goto L_00253b3c; case 7u: goto L_00253b4c; case 8u: goto L_00253b58; case 9u: goto L_00253b4c; case 10u: goto L_00253b64; case 11u: goto L_00253b20; case 12u: goto L_00253b28; case 13u: goto L_00253b30; case 14u: goto L_00253b3c; case 15u: goto L_00253b44; case 16u: goto L_00253b3c; case 17u: goto L_00253b4c; case 18u: goto L_00253b58; case 19u: goto L_00253b4c; case 20u: goto L_00253b64; default: break; } }
    goto L_00253b6c;
L_00253b20:;
    r0 = 0x1000242u;
    goto L_00253b68;
L_00253b28:;
    r0 = 0xfefffdbbu;
    goto L_00253b50;
L_00253b30:;
    r0 = (r1) + (0x1000000u);
    r0 = (r0) + (0x248u);
    goto L_00253b6c;
L_00253b3c:;
    r0 = 0x100024bu;
    goto L_00253b68;
L_00253b44:;
    r0 = 0x100024eu;
    goto L_00253b68;
L_00253b4c:;
    r0 = 0xfefffdafu;
L_00253b50:;
    r0 = (r1) - (r0);
    goto L_00253b6c;
L_00253b58:;
    r0 = (r1) + (0x1000000u);
    r0 = (r0) + (0x254u);
    goto L_00253b6c;
L_00253b64:;
    r0 = 0x1000257u;
L_00253b68:;
    r0 = (r0) + (r1);
L_00253b6c:;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00253b7c; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_002920e4(r0, r1, r2, r3);
L_00253b7c:;
    /* nop/hint */
    r0 = __h18_call_002920e4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x168u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029c360, 264)
// 59 ARM instructions through pop {r4, r5, r6, pc}; trailing data: 28 bytes.
extern "C" u32 __h18_lift_0029c360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c360");
extern "C" u32 __h18_lift_0029c360(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r0 = _cfg_rd16((r1 + 0x46u));
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    s[18] = 0x0u;
    r6 = r0;
    r0 = 0x0u;
    s[17] = s[18];
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r2 = r0;
    s[16] = 0x3f800000u;
    r0 = 0x0u;
    r1 = 0x500u;
L_0029c398:;
    r3 = (r0) + ((r0 << 2u));
    r3 = (r3) + ((r0 << 5u));
    r0 = (r0) + (0x1u);
    r3 = (r2) + ((r3 << 2u));
    r3 = _cfg_rd16((r3 + 0x6u));
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (!Z) { s[17] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[16])); }
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0029c398; }
    r4 = 0x0u;
L_0029c3c0:;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_003bcb94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[18] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[16])); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x200u, N, Z, C, V);
    if (N != V) { goto L_0029c3c0; }
    r0 = 0x21u;
    s[0] = _cfg_u32(_cfg_f32(s[18]) / _cfg_f32(s[17]));
    s[17] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[16] = 0x3f99999au; }
    r0 = 0x22u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[16] = 0x3fc00000u; }
    r0 = 0x23u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[16] = 0x40000000u; }
    r0 = 0x24u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r6 + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[16] = 0x40400000u; }
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = 0x3f666666u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[16])));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[0] = static_cast<u32>(_cfg_f32(s[1]));
    r0 = s[0];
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

// DECOMP_FUNC(0x002a1884, 264)
// 57 ARM instructions through bx lr; trailing data: 36 bytes.
extern "C" u32 __h18_lift_002a1884(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1884");
extern "C" u32 __h18_lift_002a1884(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = 0x3f800000u;
    s[2] = 0xbf800000u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[1]; }
    if (!Z && (N == V)) { goto L_002a18a8; }
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = s[2]; }
L_002a18a8:;
    s[3] = 0x3f000000u;
    r1 = _cfg_rd8((r0 + 0x3u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r1 = _cfg_rd8(r0);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    if (!Z) { goto L_002a18d8; }
    r2 = 0x4ea168u;
    r2 = _cfg_rd8((r2 + 0x1u));
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { r2 = 0x473558u; }
    if (Z) { goto L_002a18dc; }
L_002a18d8:;
    r2 = 0x47354cu;
L_002a18dc:;
    s[4] = 0x43800000u;
    s[2] = 0x0u;
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[4])));
    r1 = _cfg_rd32((r2 + (r1 << 2u)));
    r2 = _cfg_rd8((r0 + 0x1u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[3])));
    r2 = s[0];
    r2 = (r1) + ((r2 << 2u));
    s[0] = _cfg_rd32(r2);
    if (Z) { goto L_002a1914; }
    s[4] = _cfg_rd32((r1 + 0x200u));
    s[3] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[4]));
    s[0] = s[3];
L_002a1914:;
    r0 = _cfg_rd8((r0 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a193c; }
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_002a194c; }
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_002a1950; }
    goto L_002a1960;
L_002a193c:;
    s[1] = 0x40000000u;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_002a1954; }
L_002a194c:;
    s[0] = s[1];
L_002a1950:;
    return r0;
L_002a1954:;
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_002a1950; }
L_002a1960:;
    s[0] = s[2];
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002a4bac, 264)
// 65 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_002a4bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4bac");
extern "C" u32 __h18_lift_002a4bac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    { u32 _a = (r4 + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_002a4cac; }
    r2 = _cfg_rd32((r4 + 0x14u));
    r1 = 0x2u;
    r7 = 0x1u;
    r1 = (r1) & ~(r2); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002a4c4c; }
    r5 = _cfg_rd32((r0 + 0x20u));
    r0 = _cfg_rd32((r4 + 0x8u));
    r8 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x13u), r8); }
    if (Z) { goto L_002a4c4c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a4c3c; }
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002a4c3c; }
    r0 = _cfg_rd32((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_002a4c3c; }
    r1 = 0x1015u;
    r0 = (r4) + (0x100u);
    _cfg_wr8((r4 + 0x12u), r7);
    r0 = __h18_call_002b540c(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xecu), r7);
    _cfg_wr8((r4 + 0xe9u), r7);
    _cfg_wr8((r4 + 0xe8u), r7);
    _cfg_wr8((r4 + 0xeau), r7);
    _cfg_wr8((r4 + 0xebu), r7);
    _cfg_wr32((r4 + 0x1cu), r8);
L_002a4c3c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = r5;
    r0 = __h18_call_00156720(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x13u), r7);
L_002a4c4c:;
    r0 = r4;
    r0 = __h18_call_00156594(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x14u));
    r1 = r4;
    r0 = r6;
    r2 = (r7) & ~(r2); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_002a4c8c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002a4c7c; }
    r0 = _cfg_rd32((r1 + 0x20u));
    r0 = _cfg_rd32((r0 + 0x1cu));
    r0 = _cfg_rd32((r0 + 0x1ecu));
L_002a4c7c:;
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0xcu));
    r2 = _cfg_rd32((r1 + 0x20u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_002a4c8c:;
    r1 = 0x0u;
    _cfg_wr8((r4 + 0xecu), r1);
    _cfg_wr8((r4 + 0xe9u), r1);
    _cfg_wr8((r4 + 0xe8u), r1);
    _cfg_wr8((r4 + 0xeau), r1);
    _cfg_wr8((r4 + 0xebu), r1);
    r0 = _cfg_rd32((r4 + 0x20u));
    _cfg_wr32((r4 + 0x24u), r0);
L_002a4cac:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002dcf78, 264)
// 62 ARM instructions through pop {r4, r5, pc}; trailing data: 16 bytes.
extern "C" u32 effAsdLight_func_002dcf78(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x40ffd8u;
    sp = (sp) - (0xcu);
    r1 = 0x22u;
    r0 = r0;
    r1 = 0x1u;
    r0 = 0x10u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = 0x110u;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = engine_func_002c34a4(r0, r1, r2, r3);
    r4 = r0;
    r1 = 0x110u;
    r0 = engine_func_002c4b30(r0, r1, r2, r3);
    r1 = 0x0u;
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
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x24u), r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x20u), s[0]);
    if (Z) { r0 = r4; }
    if (Z) { goto L_002dd068; }
    r0 = _cfg_rd16((r5 + 0xcu));
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = r5;
    r0 = engine_func_0024c60c(r0, r1, r2, r3);
    r1 = r0;
    r2 = 0xb4u;
    r0 = (r4) + (0x30u);
    r0 = engine_func_002c5ff4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xc4u));
    r0 = (r4) + (0x30u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x98u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_002dd050; }
    r0 = AsdScene_func_002cb788(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x0u;
    r0 = engine_func_002e10c8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10cu), r5);
L_002dd050:;
    r0 = 0x464b84u;
    r1 = _cfg_rd32(r0);
    r0 = 0x464b7cu;
    r0 = _cfg_rd32(r0);
    r0 = engine_func_002abdb0(r0, r1, r2, r3);
    r0 = r4;
L_002dd068:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00384be0, 264)
// 64 ARM instructions through pop {r4, pc}; trailing data: 8 bytes.
extern "C" u32 script_vm_func_00384be0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00384c2c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00384c54; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00384c28; }
    r0 = ui_func_00282d98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00384c28; }
    r0 = ui_func_0026b7cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00384c28; }
    r0 = 0x10u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_00384c28:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00384c2c:;
    r1 = (0x384c34u) + (0xacu);
    r0 = r4;
    r0 = script_vm_func_002356ec(r0, r1, r2, r3);
    r0 = 0x9eu;
    /* nop */
    r0 = script_vm_func_002b8b78(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00384c54:;
    r0 = 0x0u;
    r0 = PlaceWin_SetVisible(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x5c4u));
    r0 = _cfg_rd32(r0);
    r0 = script_vm_func_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00384ca4; }
    r1 = 0x1u;
    r0 = r1;
    r0 = camp_func_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00384c28; }
    r0 = camp_func_0029f0cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00384c28; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return script_vm_func_00289984(r0, r1, r2, r3);
L_00384ca4:;
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = script_vm_func_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = script_vm_func_0029c660(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = camp_func_0026a96c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x8u), r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    if (V) { r6 = _cfg_rd8((0x384ce8u - 0x371u)); }
    if (Z) { r6 = (r0) & (_cfg_ror32(lr, 8u)); }
    return r0;
}

// DECOMP_FUNC(0x003c4be4, 264)
// 59 ARM instructions through pop {r4, pc}; trailing data: 28 bytes.
extern "C" u32 __h18_lift_003c4be4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c4be4");
extern "C" u32 __h18_lift_003c4be4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x10u));
    r0 = __h18_call_002564cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003c4c1c; case 1u: goto L_003c4c34; case 2u: goto L_003c4c4c; case 3u: goto L_003c4c64; case 4u: goto L_003c4c80; case 5u: goto L_003c4c98; case 6u: goto L_003c4cb4; default: break; } }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003c4c1c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = 0x435e00u;
    goto L_003c4c78;
L_003c4c34:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = 0x435e01u;
    goto L_003c4c78;
L_003c4c4c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x2u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = 0x435e02u;
    goto L_003c4c78;
L_003c4c64:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x3u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = 0x435e03u;
L_003c4c78:;
    _cfg_wr8(r1, r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003c4c80:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x4u;
    r0 = __h18_call_0022a5f8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = 0x435e04u;
    goto L_003c4cac;
L_003c4c98:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x5u;
    r0 = __h18_call_0022a4d8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = 0x435e08u;
L_003c4cac:;
    _cfg_wr32(r1, r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003c4cb4:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x6u;
    r0 = __h18_call_0022a4d8(r0, r1, r2, r3);
    r1 = 0x435e20u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32(r1, r0);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00110638, 268)
// 62 ARM instructions through pop {r4, r5, r6, r7, r8, sb, sl, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_00110638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00110638");
extern "C" u32 __h18_lift_00110638(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r0;
    r0 = r1;
    r0 = __h18_call_002c1320(r0, r1, r2, r3);
    r0 = 0x5u;
    r0 = __h18_call_002bb480(r0, r1, r2, r3);
    r0 = __h18_call_002bb410(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_002c57c4(r0, r1, r2, r3); }
    r6 = 0xc8a0cff0u;
    r7 = 0xe0a0cc08u;
    r8 = 0xc8a0cc02u;
L_00110670:;
    /* nop/hint */
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r0 = r9;
    /* nop/hint */
    r0 = __h18_call_0011d7e4(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    r0 = r4;
    if (!Z) { (void)_cfg_sub_f(r0, r7, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r4, r8, N, Z, C, V); }
    if (Z) { goto L_001106c8; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_001106f4; }
    r0 = __h18_call_002bb410(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_002c5624(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00110708;
L_001106c8:;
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
    goto L_00110670;
L_001106f4:;
    /* nop/hint */
    r0 = __h18_call_002bb410(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_002c57c4(r0, r1, r2, r3); }
L_00110708:;
    /* nop/hint */
    r0 = __h18_call_002bb608(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00110728; }
    r0 = 0xc8a0cffcu;
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
L_00110728:;
    r0 = r4;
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

// DECOMP_FUNC(0x00128d44, 268)
// 63 ARM instructions through bx lr; trailing data: 16 bytes.
extern "C" u32 __h18_lift_00128d44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00128d44");
extern "C" u32 __h18_lift_00128d44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, r4);
    _cfg_wr32(sp + 8u, r5);
    _cfg_wr32(sp + 12u, r6);
    _cfg_wr32(sp + 16u, r7);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00128e18; }
    r6 = 0x1u;
    r0 = 0x4ead10u;
    _cfg_wr8(r4, r6);
    r0 = __h18_call_0013a274(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    _cfg_wr8((r4 + 0x2u), r6);
    _cfg_wr32((r4 + 0x4u), s[0]);
    _cfg_wr32((r4 + 0x8u), s[0]);
    _cfg_wr32((r4 + 0xcu), s[0]);
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x10u), s[0]);
    _cfg_wr32((r4 + 0x14u), r5);
    _cfg_wr32((r4 + 0x18u), r5);
    _cfg_wr32((r4 + 0x1cu), r5);
    _cfg_wr32((r4 + 0x20u), r5);
    _cfg_wr8((r4 + 0x24u), r5);
    _cfg_wr8((r4 + 0x25u), r5);
    _cfg_wr32((r4 + 0x2cu), s[0]);
    r0 = 0x4ead10u;
    _cfg_wr32((r4 + 0x28u), s[0]);
    r0 = __h18_call_0013a29c(r0, r1, r2, r3);
    r0 = __h18_call_002c5fbc(r0, r1, r2, r3);
    r2 = (r6) + (0x70000u);
    r1 = 0x1u;
    r0 = sp;
    r0 = __h18_call_00139ae0(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_001466bc(r0, r1, r2, r3);
    r0 = (r6) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    r1 = 0x1u;
    if (N) { goto L_00128df0; }
    r0 = _cfg_rd8(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_00128df0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r1 = 0x2u; }
L_00128df0:;
    r0 = 0x4ead10u;
    _cfg_wr8((r4 + 0x3u), r1);
    r0 = __h18_call_0013a56c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), r5);
    _cfg_wr32((r4 + 0x34u), r5);
    _cfg_wr32((r4 + 0x38u), r5);
    _cfg_wr32((r4 + 0x3cu), r5);
    r0 = (r4) + (0x44u);
    _cfg_wr32((r4 + 0x40u), r5);
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
L_00128e18:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0019205c, 268)
// 64 ARM instructions through bx lr; trailing data: 12 bytes.
extern "C" u32 __h18_lift_0019205c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0019205c");
extern "C" u32 __h18_lift_0019205c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = r1;
    r2 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r1);
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00192088; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
L_00192084:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00192088:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (~(0x0u)); }
    if (N != V) { goto L_00192084; }
    r0 = r2;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r0 + 0x10u));
    r1 = _cfg_rd16s((r6 + 0x10u));
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00192084; }
    r1 = r4;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0029226c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32(r1);
    s[7] = 0x41200000u;
    s[0] = 0x0u;
    s[9] = _cfg_rd32((r0 + 0xfcu));
    s[8] = _cfg_rd32((r1 + 0xfcu));
    s[3] = _cfg_rd32((r0 + 0x14u));
    s[9] = _cfg_u32(static_cast<float>(static_cast<s32>(s[9])));
    s[8] = _cfg_u32(static_cast<float>(static_cast<s32>(s[8])));
    s[2] = _cfg_rd32((r1 + 0x14u));
    s[4] = _cfg_rd32((r0 + 0xcu));
    s[1] = _cfg_rd32((r0 + 0x10u));
    s[6] = _cfg_rd32((r1 + 0xcu));
    s[5] = _cfg_rd32((r1 + 0x10u));
    s[6] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[6]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[9]) * _cfg_f32(s[7])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[8]) * _cfg_f32(s[7])));
    s[7] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[7]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[3] = 0x42c80000u;
    s[4] = _cfg_u32(__builtin_sqrtf(_cfg_f32(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[6]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(__builtin_sqrtf(_cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0029cbec, 268)
// 63 ARM instructions through pop {r4, r5, r6, r7, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_0029cbec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cbec");
extern "C" u32 __h18_lift_0029cbec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0; _cfg_logic_f(r5, N, Z);
    sp = (sp) - (0x64u);
    r0 = 0x43da28u;
    r4 = _cfg_rd32((r0 + 0x4u));
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr8((r4 + 0x4cbu), r0); }
    if (Z) { goto L_0029cce0; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x55cu), r0);
    _cfg_wr8((r4 + 0x4cbu), r0);
    r0 = __h18_call_002b49d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = r5;
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r5;
    if (Z) { goto L_0029cc74; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x38u));
    r0 = (((r0 << 16u)) >= 32u ? 0u : ((r0) << (((r0 << 16u)) & 31u)));
    r1 = (((r0 >> 27u)) >= 32u ? 0u : ((r1) >> (((r0 >> 27u)) & 31u)));
    r0 = sp;
    r0 = __h18_call_0024bfbc(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x24u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r1 = (0x29cc60u) + (0x8cu);
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x25u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    goto L_0029ccc0;
L_0029cc74:;
    /* nop/hint */
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((r0 + 0x28u));
    r0 = (((r0 << 15u)) >= 32u ? 0u : ((r0) << (((r0 << 15u)) & 31u)));
    r1 = (((r0 >> 27u)) >= 32u ? 0u : ((r1) >> (((r0 >> 27u)) & 31u)));
    r0 = sp;
    r0 = __h18_call_0024bfbc(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x24u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x28u));
    r0 = (((r0 << 23u)) >= 32u ? 0u : ((r0) << (((r0 << 23u)) & 31u)));
    r1 = (((r0 >> 28u)) >= 32u ? 0u : ((r1) >> (((r0 >> 28u)) & 31u)));
    r0 = sp;
    r0 = __h18_call_0024beac(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x25u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
L_0029ccc0:;
    r0 = 0x3u;
    _cfg_wr32((sp + 0x8u), r5);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = _cfg_rd32((r4 + 0x558u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x3u;
    r0 = __h18_call_00296d8c(r0, r1, r2, r3);
L_0029cce0:;
    sp = (sp) + (0x64u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002d5f20, 268)
// 66 ARM instructions through pop {r4, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_002d5f20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d5f20");
extern "C" u32 __h18_lift_002d5f20(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r5 = r2;
    r2 = r1;
    r6 = r3;
    r1 = _cfg_rd32((r0 + 0x18u));
    sp = (sp) - (0x8u);
    r3 = 0x0u;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r4);
    r3 = r6;
    r2 = r5;
    r1 = (sp) + (0x4u);
    r12 = _cfg_rd32((r0 + 0x34u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    r1 = (r5) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r0 = r5;
    if (!N) { goto L_002d5fb4; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002d5fb0; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r0);
L_002d5fb0:;
    r0 = r5;
L_002d5fb4:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    r1 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = 0x4e21b8u;
    r4 = 0x0u;
    r2 = (~(0x0u));
    r0 = __h18_call_00132cc8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x1u; }
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002faf4c, 268)
// 65 ARM instructions through pop {r3, pc}; trailing data: 8 bytes.
extern "C" u32 engine_func_002faf4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x49f91cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r3);
    _cfg_wr32(sp + 4u, lr);
    r0 = _cfg_rd8((r0 + 0x2f8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002fafd0; }
    r0 = 0x49f91cu;
    r1 = _cfg_rd32((r0 + 0x31cu));
    (void)_cfg_sub_f(r1, 0xc8u, N, Z, C, V);
    if (N != V) { goto L_002faf94; }
    r1 = (r1) - (0xc8u);
    _cfg_wr32(sp, r1);
    r2 = 0x0u;
    _cfg_wr32((r0 + 0x300u), r2);
    r2 = 0x4u;
    r1 = sp;
    r0 = 0xeu;
    r0 = AsdSequence_func_002c59b8(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002faf94:;
    (void)_cfg_sub_f(r1, 0x64u, N, Z, C, V);
    if (N != V) { goto L_002fb020; }
    r2 = _cfg_rd32((r0 + 0x2fcu));
    (void)_cfg_sub_f(r2, 0x64u, N, Z, C, V);
    if (N == V) { goto L_002fb00c; }
    _cfg_wr32((r0 + 0x2fcu), r1);
    r1 = _cfg_rd32((r0 + 0x320u));
    r2 = (r0) + (0x324u);
    r12 = (r0) + (0x308u);
    _cfg_wr32((r0 + 0x300u), r1);
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = _cfg_rd32((r0 + 0x330u));
    _cfg_wr32((r0 + 0x314u), r1);
    goto L_002fb00c;
L_002fafd0:;
    r0 = 0x49fd14u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002fb034; }
    (void)_cfg_sub_f(r0, 0xc8u, N, Z, C, V);
    if (N != V) { goto L_002fb004; }
    r0 = (r0) - (0xc8u);
    _cfg_wr32(sp, r0);
    r2 = 0x4u;
    r1 = sp;
    r0 = 0xeu;
    r0 = AsdSequence_func_002c59b8(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002fb004:;
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N != V) { goto L_002fb020; }
L_002fb00c:;
    r2 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = r2;
    r0 = 0x8u;
    return AsdSequence_func_002c59b8(r0, r1, r2, r3);
L_002fb020:;
    r2 = 0x0u;
    r3 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = r2;
    r0 = 0x6u;
    return AsdSequence_func_002c59b8(r0, r1, r2, r3);
L_002fb034:;
    r0 = 0x3u;
    _cfg_wr32(sp, r0);
    r2 = 0x4u;
    r1 = sp;
    r0 = 0xeu;
    r0 = AsdSequence_func_002c59b8(r0, r1, r2, r3);
    r3 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00350cd4, 268)
// 66 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 4 bytes.
extern "C" u32 __h18_lift_00350cd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00350cd4");
extern "C" u32 __h18_lift_00350cd4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (N == V) { r0 = _cfg_rd32((r4 + 0x484u)); }
    r6 = r1;
    if (N == V) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_00350d38; }
    r0 = _cfg_rd32((r4 + 0x548u));
    r7 = (r4) + (0x400u);
    r7 = (r7) + (0x148u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z) { goto L_00350dd4; }
    r0 = _cfg_rd32((r4 + 0x1c0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00350d28; }
    r0 = _cfg_rd8((r4 + 0x54cu));
    r5 = (r4) + (0x500u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00350d3c; }
    goto L_00350d54;
L_00350d28:;
    r1 = _cfg_rd32((r4 + 0x550u));
    r0 = 0x0u;
    r1 = (r1) | (0x1000u);
    _cfg_wr32((r4 + 0x550u), r1);
L_00350d38:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00350d3c:;
    r0 = 0x7a120u;
    r1 = 0x0u;
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00350d3c; }
L_00350d54:;
    r0 = _cfg_rd32((r4 + 0x548u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z) { goto L_00350d9c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00350d9c; }
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r4 + 0x1b8u));
    r2 = _cfg_rd32((r1 + 0x488u));
    r1 = _cfg_rd32((r4 + 0x14u));
    r3 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r3 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = _cfg_rd32(r7);
    r1 = 0x0u;
    r0 = (~(0x0u));
    r2 = (r4) + ((r2 << 2u));
    _cfg_wr32((r2 + 0x488u), r1);
    _cfg_wr32(r7, r0);
L_00350d9c:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00350dd4; }
    r0 = (r4) + ((r6 << 2u));
    r3 = (r0) + (0x400u);
    r0 = _cfg_rd32((r4 + 0x1b8u));
    r2 = (r4) + ((r6 << 4u));
    r2 = (r2) + (0x400u);
    r1 = _cfg_rd32((r4 + 0x14u));
    r12 = _cfg_rd32(r0);
    r3 = (r3) + (0x88u);
    r2 = (r2) + (0xa8u);
    r12 = _cfg_rd32((r12 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x548u), r6);
L_00350dd4:;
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

// DECOMP_FUNC(0x00113208, 272)
// 62 ARM instructions through pop {r4, pc}; trailing data: 24 bytes.
extern "C" u32 __h18_lift_00113208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00113208");
extern "C" u32 __h18_lift_00113208(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x10u);
    r0 = 0x43e278u;
    s[16] = 0x43700000u;
    s[20] = 0x0u;
    s[17] = 0x43c80000u;
    r0 = _cfg_rd32(r0);
    s[0] = s[16];
    r2 = (r0) + (0xf00u);
    r3 = _cfg_rd8((r0 + 0xf9bu));
    r4 = _cfg_rd32((r0 + 0xfc8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { s[0] = 0x43f00000u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0011325c; }
    r1 = _cfg_rd8((r2 + 0x9du));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { goto L_00113260; }
L_0011325c:;
    r1 = _cfg_rd32((r0 + 0x4u));
L_00113260:;
    r0 = 0x1u;
    r2 = (r1) + (0x14u);
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r1 + 0x3cu), r0);
    _cfg_wr32((r1 + 0x40u), r0);
    r0 = 0x44ea00u;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = _cfg_rd32(r0);
    s[19] = _cfg_u32(_cfg_f32(s[17]) / _cfg_f32(s[2]));
    s[18] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[0] = s[20];
    _cfg_wr32((sp + 0xcu), s[19]);
    r3 = r4;
    r2 = r3;
    s[15] = s[19];
    _cfg_wr32((sp + 0x8u), s[0]);
    s[14] = s[18];
    s[13] = s[0];
    s[12] = s[18];
    s[11] = s[0];
    s[10] = s[16];
    s[9] = s[17];
    s[8] = s[0];
    s[7] = s[16];
    s[6] = s[0];
    s[5] = s[0];
    s[4] = s[0];
    s[3] = s[17];
    s[2] = s[0];
    s[1] = s[0];
    _cfg_wr32((sp + 0x4u), s[0]);
    r1 = r2;
    _cfg_wr32(sp, s[0]);
    r0 = r1;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
    sp = (sp) + (0x10u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0021b9f8, 272)
// 58 ARM instructions through pop {r4, pc}; trailing data: 40 bytes.
extern "C" u32 script_vm_func_0021b9f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = 0x4474f0u;
    s[0] = 0x3f800000u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd32((r4 + 0x4u));
    s[16] = 0x0u;
    r0 = (r0) + (0x1cu);
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    r0 = _cfg_rd32((r4 + 0x4u));
    s[0] = 0x43960000u;
    r0 = (r0) + (0x40u);
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (0x34u);
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r0) + (0x40u);
    r12 = (r0) + (0x58u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = (r0) + (0x34u);
    r0 = (r0) + (0x4cu);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = 0x1u;
    r0 = 0x49f3f0u;
    r0 = engine_func_002c2210(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r3 = (r0) + (0x1cu);
    r2 = (r0) + (0x40u);
    r1 = (r0) + (0x34u);
    r0 = 0x49f3f0u;
    r0 = engine_func_002c20a8(r0, r1, r2, r3);
    r0 = 0x49f3f0u;
    s[3] = 0x3fd55555u;
    r1 = 0x1u;
    s[2] = 0x4a1c4000u;
    s[1] = 0x41200000u;
    s[0] = 0x42100000u;
    r0 = ui_func_002c1ffc(r0, r1, r2, r3);
    r0 = 0x49f3f0u;
    r0 = ui_func_00298fec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    s[0] = 0x43fa0000u;
    r2 = 0x1u;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x9cu), s[0]);
    _cfg_wr32((r0 + 0xa0u), s[16]);
    _cfg_wr8((r0 + 0xa4u), r2);
    _cfg_wr32((r0 + 0xa8u), r1);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00207c44, 276)
// 64 ARM instructions through pop {r4, r5, r6, r7, r8, sb, pc}; trailing data: 20 bytes.
extern "C" u32 __h18_lift_00207c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("effPolygonWind_func_00207c44");
extern "C" u32 __h18_lift_00207c44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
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
    r9 = 0x472840u;
    r8 = _cfg_rd32((r5 + 0x40u));
    r1 = 0x5e2u;
    r6 = ((r0) & 0xFFFFu);
    r0 = ((r6 << 3u)) - (r6);
    r0 = (r9) + ((r0 << 2u));
    r7 = _cfg_rd32((r0 + 0x18u));
    r0 = 0x4102fcu;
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
    r0 = (r0) + (0x50u);
    r2 = (~(0x0u));
    r3 = (r4) + (0x34u);
    _cfg_wr32((r4 + 0x40u), r0);
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x30u), r2);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    lr = (r4) + (0x20u);
    r6 = 0x472520u;
    s[0] = 0x3f800000u;
    { u32 _b = r6;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r6 = _cfg_rd32((r6 + 0xcu));
    _cfg_wr32(r4, r1);
    _cfg_wr32((r4 + 0x2cu), r6);
    _cfg_wr32((r4 + 0x4u), r1);
    _cfg_wr32((r4 + 0x8u), r1);
    _cfg_wr32((r4 + 0xcu), r1);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = r7;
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
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x00245478, 276)
// 67 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 8 bytes.
extern "C" u32 __h18_lift_00245478(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00245478");
extern "C" u32 __h18_lift_00245478(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1; _cfg_logic_f(r4, N, Z);
    r7 = r0;
    if (!Z) { r5 = 0x471f30u; }
    if (Z) { goto L_00245574; }
    r0 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r8 = 0x0u;
L_002454a0:;
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_002454f8; }
    r5 = r4; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_00245504; }
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = _cfg_rd32((r5 + 0x14u));
    r4 = 0x0u;
    r0 = (r0) - (r1);
    r6 = _cfg_asr32(r0, 2u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00245574; }
L_002454cc:;
    r0 = _cfg_rd32((r5 + 0x14u));
    r1 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = r7;
    r0 = __h18_lift_00245478(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00245578; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002454cc; }
    goto L_00245574;
L_002454f8:;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002454a0; }
L_00245504:;
    r6 = 0x44e7f0u;
    r5 = r4; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_00245534; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00245520:;
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z) { goto L_00245538; }
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00245520; }
L_00245534:;
    r5 = r8;
L_00245538:;
    r0 = _cfg_rd32((r7 + 0x260u));
    r4 = _cfg_rd32((r5 + 0x54u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x18u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0024557c; }
    r0 = _cfg_rd32((r7 + 0x258u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x18u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0024557c; }
L_00245574:;
    r0 = 0x1u;
L_00245578:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_0024557c:;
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

// DECOMP_FUNC(0x00248e58, 276)
// 66 ARM instructions through pop {r4, r5, pc}; trailing data: 12 bytes.
extern "C" u32 func_00248e58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r12 = r2;
    r4 = _cfg_rd32((r0 + 0x4u));
    sp = (sp) - (0xcu);
    r2 = r3;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8810beau; }
    if (Z) { goto L_00248edc; }
    (void)_cfg_sub_f(r2, 0x2800u, N, Z, C, V);
    if (C && !Z) { r0 = 0xc8e10be9u; }
    if (C && !Z) { goto L_00248edc; }
    (void)_cfg_sub_f(r1, 0x8cu, N, Z, C, V);
    if (Z) { goto L_00248ee4; }
    (void)_cfg_sub_f(r1, 0x8du, N, Z, C, V);
    if (Z) { goto L_00248ef8; }
    (void)_cfg_sub_f(r1, 0x8eu, N, Z, C, V);
    if (Z) { goto L_00248f0c; }
    (void)_cfg_sub_f(r1, 0x8fu, N, Z, C, V);
    if (Z) { goto L_00248f20; }
    r3 = (r1) - (0x65u);
    (void)_cfg_sub_f(r3, 0x63u, N, Z, C, V);
    if (C) { r0 = 0xe0e10bfdu; }
    if (C) { goto L_00248edc; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00248f34; }
    r3 = 0x14u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = _cfg_rd32(r0);
    r3 = r4;
    r5 = _cfg_rd32((r1 + 0x30u));
    r1 = r12;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r5)(r0, r1, r2, r3);
L_00248edc:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_00248ee4:;
    r1 = _cfg_rd8(r12);
    _cfg_wr8((r0 + 0x1dcu), r1);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    return func_00239098(r0, r1, r2, r3);
L_00248ef8:;
    r1 = _cfg_rd8(r12);
    _cfg_wr8((r0 + 0x1ddu), r1);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    return func_00239098(r0, r1, r2, r3);
L_00248f0c:;
    r1 = _cfg_rd8(r12);
    _cfg_wr8((r0 + 0x1deu), r1);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    return func_00239098(r0, r1, r2, r3);
L_00248f20:;
    r1 = _cfg_rd8(r12);
    _cfg_wr8((r0 + 0x1dfu), r1);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    return func_00239098(r0, r1, r2, r3);
L_00248f34:;
    r2 = 0x0u;
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r2);
    r2 = _cfg_rd32(r0);
    r3 = 0x0u;
    r12 = _cfg_rd32((r2 + 0x24u));
    r2 = r1;
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0031b9ac, 276)
// 54 ARM instructions through pop {r3, r4, r5, r6, r7, pc}; trailing data: 60 bytes.
extern "C" u32 __h18_lift_0031b9ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CampCecDraw_func_0031b9ac");
extern "C" u32 __h18_lift_0031b9ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x268u;
    r0 = (0x31b9bcu) + (0xc8u);
    r0 = r0;
    r0 = 0x1u;
    r1 = 0x100u;
    _cfg_wr32(sp, r0);
    r3 = 0x98u;
    r2 = 0x0u;
    r0 = r1;
    r0 = __h18_call_002c4b84(r0, r1, r2, r3);
    r4 = 0x0u;
    r5 = r0;
    r6 = r4;
L_0031b9e4:;
    r0 = 0x0u;
    r0 = __h18_call_002bda1c(r0, r1, r2, r3);
    r1 = (r5) + ((r4 << 2u));
    r2 = (r5) + ((r4 << 1u));
    r4 = (r4) + (0x1u);
    _cfg_wr32((r1 + 0x8u), r0);
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    _cfg_wr16((r2 + 0x24u), r6);
    if (N != V) { goto L_0031b9e4; }
    r0 = 0x0u;
    r0 = __h18_call_002bda1c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r0);
    r0 = 0x0u;
    r0 = __h18_call_002bda1c(r0, r1, r2, r3);
    _cfg_wr32(r5, r0);
    r0 = 0x0u;
    r0 = __h18_call_002bda1c(r0, r1, r2, r3);
    r4 = 0x0u;
    _cfg_wr32((r5 + 0x34u), r0);
L_0031ba30:;
    r0 = 0x0u;
    r0 = __h18_call_002bda1c(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r5) + ((r4 << 2u));
    r4 = (r4) + (0x1u);
    _cfg_wr32((r0 + 0x48u), r1);
    r0 = (r0 + 0x48u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    _cfg_wr32((r0 + 0x20u), r6);
    if (N != V) { goto L_0031ba30; }
    r0 = 0x0u;
    r0 = __h18_call_002bda1c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x38u), r0);
    r0 = 0x0u;
    r0 = __h18_call_002bda1c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x40u), r0);
    r0 = 0x0u;
    r0 = __h18_call_002bda1c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x8cu), r0);
    r0 = r5;
    _cfg_wr8((r5 + 0x94u), r6);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00118b64, 280)
// 66 ARM instructions through pop {r4, r5, r6, r7, r8, pc}; trailing data: 16 bytes.
extern "C" u32 __h18_lift_00118b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00118b64");
extern "C" u32 __h18_lift_00118b64(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = _cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r7 = r0;
    r5 = 0x0u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x10u);
    if (!C || Z) { goto L_00118c60; }
    r8 = 0x44ea00u;
    s[16] = 0x3b808081u;
    s[17] = 0x3f800000u;
    s[18] = 0x0u;
L_00118b90:;
    _cfg_wr32(sp, s[17]);
    r0 = (r5) + ((r5 << 2u));
    _cfg_wr32((sp + 0x4u), s[17]);
    _cfg_wr32((sp + 0x8u), s[17]);
    r4 = (r7) + ((r0 << 2u));
    _cfg_wr32((sp + 0xcu), s[17]);
    r1 = _cfg_rd32((r4 + 0x10u));
    r0 = 0x0u;
L_00118bb0:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = (r1) & (0xffu);
    s[0] = r2;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    if (Z) { _cfg_wr32((sp + 0xcu), s[0]); }
    if (Z) { goto L_00118bec; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr32((sp + 0x8u), s[0]); }
    if (Z) { goto L_00118bec; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr32((sp + 0x4u), s[0]); }
    if (Z) { goto L_00118bec; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { _cfg_wr32(sp, s[0]); }
L_00118bec:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    r1 = (r1 >> 8u);
    if (N != V) { goto L_00118bb0; }
    r0 = _cfg_rd32(r8);
    r1 = 0x0u;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = sp;
    r2 = r3;
    r1 = r2;
    r0 = r1;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    _cfg_vcmp_f(s[18], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[3] = s[1];
    s[5] = _cfg_rd32((r4 + 0xcu));
    if (!C || Z) { s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[17])); }
    s[4] = s[18];
    s[3] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[3]));
    if (C && !Z) { s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[17])); }
    _cfg_vcmp_f(s[3], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[17])); }
    if (N != V) { s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[17])); }
    r0 = __h18_call_002b7a10(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (!C) { goto L_00118b90; }
L_00118c60:;
    sp = (sp) + (0x10u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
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
