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
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4
extern "C" u32 __h18_call_002ad4c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad4c0"); // 0x002ad4c0

extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_003c23c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003c23c4"); // 0x003c23c4
extern "C" u32 __h18_call_002931cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002931cc"); // 0x002931cc
extern "C" u32 __h18_call_002458d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002458d4"); // 0x002458d4
extern "C" u32 __h18_call_00245888(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245888"); // 0x00245888
extern "C" u32 __h18_call_0029c950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c950"); // 0x0029c950
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c0c04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0c04"); // 0x002c0c04
extern "C" u32 __h18_call_0028ec74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0028ec74"); // 0x0028ec74
extern "C" u32 __h18_call_0028fde0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0028fde0"); // 0x0028fde0
extern "C" u32 __h18_call_00256a50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00256a50"); // 0x00256a50
extern "C" u32 __h18_call_003a63d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003a63d0"); // 0x003a63d0
extern "C" u32 __h18_call_0022f34c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022f34c"); // 0x0022f34c
extern "C" u32 __h18_call_002466dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002466dc"); // 0x002466dc
extern "C" u32 __h18_call_0023088c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0023088c"); // 0x0023088c
extern "C" u32 __h18_call_002338c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_002338c4"); // 0x002338c4
extern "C" u32 __h18_call_002305c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002305c8"); // 0x002305c8
extern "C" u32 __h18_call_00233804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_00233804"); // 0x00233804
extern "C" u32 __h18_call_002c00e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c00e8"); // 0x002c00e8
extern "C" u32 __h18_call_002ba948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ba948"); // 0x002ba948
extern "C" u32 __h18_call_002ba860(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ba860"); // 0x002ba860
extern "C" u32 __h18_call_002ad4fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad4fc"); // 0x002ad4fc
extern "C" u32 __h18_call_002bc0b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc0b4"); // 0x002bc0b4
extern "C" u32 __h18_call_002b7b70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7b70"); // 0x002b7b70
extern "C" u32 __h18_call_0023b73c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023b73c"); // 0x0023b73c
extern "C" u32 __h18_call_002b03b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b03b0"); // 0x002b03b0
extern "C" u32 __h18_call_00241e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00241e74"); // 0x00241e74
extern "C" u32 __h18_call_0025b988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025b988"); // 0x0025b988
extern "C" u32 __h18_call_002ad470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad470"); // 0x002ad470
extern "C" u32 __h18_call_002bb490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bb490"); // 0x002bb490
extern "C" u32 __h18_call_002c4244(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002c4244"); // 0x002c4244
extern "C" u32 __h18_call_002bb6b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb6b8"); // 0x002bb6b8
extern "C" u32 __h18_call_002bb440(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb440"); // 0x002bb440
extern "C" u32 __h18_call_0013b3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b3f0"); // 0x0013b3f0
extern "C" u32 __h18_call_002bb648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb648"); // 0x002bb648
extern "C" u32 __h18_call_0013b1ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b1ec"); // 0x0013b1ec
extern "C" u32 __h18_call_002ad45c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad45c"); // 0x002ad45c
extern "C" u32 __h18_call_0013b1bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b1bc"); // 0x0013b1bc
extern "C" u32 __h18_call_0013afa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013afa4"); // 0x0013afa4
extern "C" u32 __h18_call_0013b1ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b1ac"); // 0x0013b1ac
extern "C" u32 __h18_call_002bb460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb460"); // 0x002bb460
extern "C" u32 __h18_call_0013afdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013afdc"); // 0x0013afdc
extern "C" u32 __h18_call_002bb470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb470"); // 0x002bb470
extern "C" u32 __h18_call_0013b234(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b234"); // 0x0013b234
extern "C" u32 __h18_call_002c2430(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2430"); // 0x002c2430
extern "C" u32 __h18_call_002a409c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a409c"); // 0x002a409c
extern "C" u32 __h18_call_00153134(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00153134"); // 0x00153134
extern "C" u32 __h18_call_002b288c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b288c"); // 0x002b288c
extern "C" u32 __h18_call_002b0408(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b0408"); // 0x002b0408
extern "C" u32 __h18_call_003e36c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e36c0"); // 0x003e36c0
extern "C" u32 __h18_call_002a258c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a258c"); // 0x002a258c
extern "C" u32 __h18_call_002e1a88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002e1a88"); // 0x002e1a88
extern "C" u32 __h18_call_002599f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002599f8"); // 0x002599f8
extern "C" u32 __h18_call_0025487c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0025487c"); // 0x0025487c
extern "C" u32 __h18_call_002bd4a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd4a4"); // 0x002bd4a4
extern "C" u32 __h18_call_002599bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002599bc"); // 0x002599bc
extern "C" u32 __h18_call_0026e85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026e85c"); // 0x0026e85c
extern "C" u32 __h18_call_002597cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002597cc"); // 0x002597cc
extern "C" u32 __h18_call_0025485c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0025485c"); // 0x0025485c
extern "C" u32 __h18_call_00254840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00254840"); // 0x00254840
extern "C" u32 __h18_call_00263194(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00263194"); // 0x00263194
extern "C" u32 __h18_call_002597f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002597f4"); // 0x002597f4
extern "C" u32 __h18_call_0020003c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0020003c"); // 0x0020003c
extern "C" u32 __h18_call_00259818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00259818"); // 0x00259818
extern "C" u32 __h18_call_00297674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297674"); // 0x00297674
extern "C" u32 __h18_call_002d678c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CampCecEdit_func_002d678c"); // 0x002d678c
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_002b73a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b73a4"); // 0x002b73a4
extern "C" u32 __h18_call_002b740c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b740c"); // 0x002b740c
extern "C" u32 __h18_call_002526bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002526bc"); // 0x002526bc
extern "C" u32 __h18_call_0023b650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023b650"); // 0x0023b650
extern "C" u32 __h18_call_0029ebf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029ebf8"); // 0x0029ebf8
extern "C" u32 __h18_call_0028d260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028d260"); // 0x0028d260
extern "C" u32 __h18_call_0029ebdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ebdc"); // 0x0029ebdc
extern "C" u32 __h18_call_0013a92c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013a92c"); // 0x0013a92c
extern "C" u32 __h18_call_0025452c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025452c"); // 0x0025452c
extern "C" u32 __h18_call_00255398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255398"); // 0x00255398
extern "C" u32 __h18_call_002b5498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5498"); // 0x002b5498
extern "C" u32 __h18_call_0012d23c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012d23c"); // 0x0012d23c
extern "C" u32 __h18_call_0012d53c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012d53c"); // 0x0012d53c
extern "C" u32 __h18_call_0013f9b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0013f9b8"); // 0x0013f9b8
extern "C" u32 __h18_call_003bf40c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bf40c"); // 0x003bf40c
extern "C" u32 __h18_call_0028ec90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028ec90"); // 0x0028ec90
extern "C" u32 __h18_call_001b02e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001b02e8"); // 0x001b02e8
extern "C" u32 __h18_call_0029edfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029edfc"); // 0x0029edfc
extern "C" u32 __h18_call_0028ec78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028ec78"); // 0x0028ec78
extern "C" u32 __h18_call_0028ec44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028ec44"); // 0x0028ec44
extern "C" u32 __h18_call_00394fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00394fac"); // 0x00394fac
extern "C" u32 __h18_call_0029eb58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029eb58"); // 0x0029eb58
extern "C" u32 __h18_call_003bbc4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bbc4c"); // 0x003bbc4c
extern "C" u32 __h18_call_003bbcd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bbcd0"); // 0x003bbcd0
extern "C" u32 __h18_call_003bb808(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003bb808"); // 0x003bb808
extern "C" u32 __h18_call_003bbc88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bbc88"); // 0x003bbc88
extern "C" u32 __h18_call_003bbce8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bbce8"); // 0x003bbce8
extern "C" u32 __h18_call_00291018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291018"); // 0x00291018
extern "C" u32 __h18_call_003bb814(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003bb814"); // 0x003bb814
extern "C" u32 __h18_call_00388198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00388198"); // 0x00388198
extern "C" u32 __h18_call_00389654(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00389654"); // 0x00389654
extern "C" u32 __h18_call_003bbbf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_003bbbf4"); // 0x003bbbf4
extern "C" u32 __h18_call_0028753c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028753c"); // 0x0028753c
extern "C" u32 __h18_call_0022ba6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022ba6c"); // 0x0022ba6c
extern "C" u32 __h18_call_0022ba54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022ba54"); // 0x0022ba54
extern "C" u32 __h18_call_0022b9d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022b9d0"); // 0x0022b9d0
extern "C" u32 __h18_call_0022b90c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022b90c"); // 0x0022b90c
extern "C" u32 __h18_call_0022b858(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022b858"); // 0x0022b858
extern "C" u32 __h18_call_00126c38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00126c38"); // 0x00126c38
extern "C" u32 __h18_call_002b668c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b668c"); // 0x002b668c
extern "C" u32 __h18_call_0011a2ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011a2ec"); // 0x0011a2ec
extern "C" u32 __h18_call_002bc014(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc014"); // 0x002bc014
extern "C" u32 __h18_call_002bbdac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bbdac"); // 0x002bbdac
extern "C" u32 __h18_call_002bbd58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bbd58"); // 0x002bbd58
extern "C" u32 __h18_call_002b646c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b646c"); // 0x002b646c
extern "C" u32 __h18_call_002b6410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b6410"); // 0x002b6410
extern "C" u32 __h18_call_002b63bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b63bc"); // 0x002b63bc
extern "C" u32 __h18_call_002b7488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b7488"); // 0x002b7488
extern "C" u32 __h18_call_002b626c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b626c"); // 0x002b626c
extern "C" u32 __h18_call_002af624(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af624"); // 0x002af624
extern "C" u32 __h18_call_002a4518(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a4518"); // 0x002a4518
extern "C" u32 __h18_call_002a4508(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a4508"); // 0x002a4508
extern "C" u32 __h18_call_00152790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152790"); // 0x00152790
extern "C" u32 __h18_call_002a44f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a44f8"); // 0x002a44f8
extern "C" u32 __h18_call_001568e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001568e4"); // 0x001568e4
extern "C" u32 __h18_call_00152d64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152d64"); // 0x00152d64
extern "C" u32 __h18_call_002acc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002acc58"); // 0x002acc58
extern "C" u32 __h18_call_0013fc98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013fc98"); // 0x0013fc98
extern "C" u32 __h18_call_0013fd0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013fd0c"); // 0x0013fd0c
extern "C" u32 __h18_call_0014dd64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014dd64"); // 0x0014dd64
extern "C" u32 __h18_call_0013fa8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013fa8c"); // 0x0013fa8c
extern "C" u32 __h18_call_00240eb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00240eb8"); // 0x00240eb8
extern "C" u32 __h18_call_0029a504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a504"); // 0x0029a504
extern "C" u32 __h18_call_002cf768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002cf768"); // 0x002cf768


extern "C" u32 __h18_call_0026ea7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026ea7c"); // 0x0026ea7c
extern "C" u32 __h18_call_0026eb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026eb14"); // 0x0026eb14
extern "C" u32 __h18_call_0026eccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0026eccc"); // 0x0026eccc
extern "C" u32 __h18_call_002820a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002820a4"); // 0x002820a4
extern "C" u32 __h18_call_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8"); // 0x002ad6d8
extern "C" u32 __h18_call_002ba520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ba520"); // 0x002ba520
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c


extern "C" u32 __h18_call_0012d8d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012d8d4"); // 0x0012d8d4
extern "C" u32 __h18_call_0013d3b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013d3b0"); // 0x0013d3b0
extern "C" u32 __h18_call_0017f93c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("motouchiTest_func_0017f93c"); // 0x0017f93c
extern "C" u32 __h18_call_002377e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002377e4"); // 0x002377e4
extern "C" u32 __h18_call_0025cb28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025cb28"); // 0x0025cb28
extern "C" u32 __h18_call_002a2ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a2ddc"); // 0x002a2ddc
extern "C" u32 __h18_call_002a3bf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a3bf8"); // 0x002a3bf8
extern "C" u32 __h18_call_002a4b88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a4b88"); // 0x002a4b88
extern "C" u32 __h18_call_002acbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002acbd8"); // 0x002acbd8
extern "C" u32 __h18_call_002aeb78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aeb78"); // 0x002aeb78
extern "C" u32 __h18_call_002aec20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002aec20"); // 0x002aec20
extern "C" u32 __h18_call_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0"); // 0x002b93f0
extern "C" u32 __h18_call_002bb8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb8e4"); // 0x002bb8e4
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bd730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd730"); // 0x002bd730
extern "C" u32 __h18_call_002bd940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTexture_func_002bd940"); // 0x002bd940
extern "C" u32 __h18_call_002c00b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c00b4"); // 0x002c00b4
extern "C" u32 __h18_call_002c25f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c25f0"); // 0x002c25f0
extern "C" u32 __h18_call_002c32f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c32f0"); // 0x002c32f0
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ab8"); // 0x002c5ab8
extern "C" u32 __h18_call_002e14a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e14a8"); // 0x002e14a8
extern "C" u32 __h18_call_002e1500(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e1500"); // 0x002e1500
extern "C" u32 __h18_call_0033eadc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EnemyDraw_func_0033eadc"); // 0x0033eadc
extern "C" u32 __h18_call_0033f3ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033f3ac"); // 0x0033f3ac
extern "C" u32 __h18_call_0033f460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033f460"); // 0x0033f460
extern "C" u32 __h18_call_00340c30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00340c30"); // 0x00340c30
extern "C" u32 __h18_call_00372938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00372938"); // 0x00372938


extern "C" u32 __h18_call_0025c0f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c0f0"); // 0x0025c0f0
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_0029bdb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bdb4"); // 0x0029bdb4
extern "C" u32 __h18_call_002a5a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a5a54"); // 0x002a5a54
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002d5780(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d5780"); // 0x002d5780


extern "C" u32 __h18_call_0023d1d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d1d4"); // 0x0023d1d4
extern "C" u32 __h18_call_0023d230(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d230"); // 0x0023d230
extern "C" u32 __h18_call_0023d2b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d2b4"); // 0x0023d2b4
extern "C" u32 __h18_call_0023d348(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d348"); // 0x0023d348
extern "C" u32 __h18_call_0023d368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d368"); // 0x0023d368
extern "C" u32 __h18_call_0023d39c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d39c"); // 0x0023d39c
extern "C" u32 __h18_call_0023d3d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023d3d0"); // 0x0023d3d0
extern "C" u32 __h18_call_0029a418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a418"); // 0x0029a418
extern "C" u32 __h18_call_0029d8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8e4"); // 0x0029d8e4
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_0029f0f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f0f4"); // 0x0029f0f4
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_002a5078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a5078"); // 0x002a5078
extern "C" u32 __h18_call_002af630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002af630"); // 0x002af630
extern "C" u32 __h18_call_002b9708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9708"); // 0x002b9708
extern "C" u32 __h18_call_002b9cf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9cf8"); // 0x002b9cf8
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002ba520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ba520"); // 0x002ba520
extern "C" u32 __h18_call_002bc9d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bc9d8"); // 0x002bc9d8
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_00349fe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00349fe0"); // 0x00349fe0
extern "C" u32 __h18_call_0034de00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034de00"); // 0x0034de00
extern "C" u32 __h18_call_0034de5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034de5c"); // 0x0034de5c
extern "C" u32 __h18_call_003570a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003570a0"); // 0x003570a0
extern "C" u32 __h18_call_00364f78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00364f78"); // 0x00364f78


extern "C" u32 __h18_call_00240660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00240660"); // 0x00240660
extern "C" u32 __h18_call_002406ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002406ac"); // 0x002406ac
extern "C" u32 __h18_call_002406f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002406f8"); // 0x002406f8
extern "C" u32 __h18_call_00240744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00240744"); // 0x00240744
extern "C" u32 __h18_call_002407a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002407a8"); // 0x002407a8
extern "C" u32 __h18_call_0024095c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024095c"); // 0x0024095c
extern "C" u32 __h18_call_00245330(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00245330"); // 0x00245330
extern "C" u32 __h18_call_00250800(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250800"); // 0x00250800
extern "C" u32 __h18_call_00255198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00255198"); // 0x00255198
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_0027e964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e964"); // 0x0027e964
extern "C" u32 __h18_call_00394e88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00394e88"); // 0x00394e88
extern "C" u32 __h18_call_003ae940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003ae940"); // 0x003ae940
extern "C" u32 __h18_call_003db9e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003db9e0"); // 0x003db9e0


extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_001e17d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001e17d4"); // 0x001e17d4
extern "C" u32 __h18_call_0021a014(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0021a014"); // 0x0021a014
extern "C" u32 __h18_call_0023b260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023b260"); // 0x0023b260
extern "C" u32 __h18_call_0023b3bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023b3bc"); // 0x0023b3bc
extern "C" u32 __h18_call_0023b538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023b538"); // 0x0023b538
extern "C" u32 __h18_call_0024ff28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024ff28"); // 0x0024ff28
extern "C" u32 __h18_call_00256c90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00256c90"); // 0x00256c90
extern "C" u32 __h18_call_002637b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002637b4"); // 0x002637b4
extern "C" u32 __h18_call_00269768(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00269768"); // 0x00269768
extern "C" u32 __h18_call_002698f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002698f4"); // 0x002698f4
extern "C" u32 __h18_call_00269cb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00269cb8"); // 0x00269cb8
extern "C" u32 __h18_call_00288948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00288948"); // 0x00288948
extern "C" u32 __h18_call_00290a4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00290a4c"); // 0x00290a4c
extern "C" u32 __h18_call_00294ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00294ad8"); // 0x00294ad8
extern "C" u32 __h18_call_00295b9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295b9c"); // 0x00295b9c
extern "C" u32 __h18_call_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c0fc"); // 0x0029c0fc
extern "C" u32 __h18_call_0029c56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c56c"); // 0x0029c56c
extern "C" u32 __h18_call_002a0dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0dd4"); // 0x002a0dd4
extern "C" u32 __h18_call_002a497c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a497c"); // 0x002a497c
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a7604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7604"); // 0x002a7604
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002b2520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2520"); // 0x002b2520
extern "C" u32 __h18_call_002b5d0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5d0c"); // 0x002b5d0c
extern "C" u32 __h18_call_002b8adc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b8adc"); // 0x002b8adc
extern "C" u32 __h18_call_002c4160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c4160"); // 0x002c4160
extern "C" u32 __h18_call_002c41e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c41e8"); // 0x002c41e8
extern "C" u32 __h18_call_002c42fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c42fc"); // 0x002c42fc
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4
extern "C" u32 __h18_call_002c6c10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c6c10"); // 0x002c6c10
extern "C" u32 __h18_call_0030f5ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0030f5ec"); // 0x0030f5ec
extern "C" u32 __h18_call_003ca154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003ca154"); // 0x003ca154
extern "C" u32 __h18_call_003fc300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003fc300"); // 0x003fc300
extern "C" u32 __h18_call_003fc46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003fc46c"); // 0x003fc46c
extern "C" u32 __h18_call_003fc5e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fc5e4"); // 0x003fc5e4


extern "C" u32 __h18_call_00191730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00191730"); // 0x00191730
extern "C" u32 __h18_call_00203338(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_SetActiveDemonId"); // 0x00203338
extern "C" u32 __h18_call_0022ebbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022ebbc"); // 0x0022ebbc
extern "C" u32 __h18_call_002329dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002329dc"); // 0x002329dc
extern "C" u32 __h18_call_00232a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00232a48"); // 0x00232a48
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_00233488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00233488"); // 0x00233488
extern "C" u32 __h18_call_00233538(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00233538"); // 0x00233538
extern "C" u32 __h18_call_00233584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00233584"); // 0x00233584
extern "C" u32 __h18_call_002337a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002337a0"); // 0x002337a0
extern "C" u32 __h18_call_002339ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002339ac"); // 0x002339ac
extern "C" u32 __h18_call_002339e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002339e8"); // 0x002339e8
extern "C" u32 __h18_call_002356d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002356d4"); // 0x002356d4
extern "C" u32 __h18_call_0024558c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0024558c"); // 0x0024558c
extern "C" u32 __h18_call_00245630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00245630"); // 0x00245630
extern "C" u32 __h18_call_0024565c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024565c"); // 0x0024565c
extern "C" u32 __h18_call_00245678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00245678"); // 0x00245678
extern "C" u32 __h18_call_00256750(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00256750"); // 0x00256750
extern "C" u32 __h18_call_00262edc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00262edc"); // 0x00262edc
extern "C" u32 __h18_call_0026c7e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026c7e8"); // 0x0026c7e8
extern "C" u32 __h18_call_0026c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Status_GetFlag1E63"); // 0x0026c8a8
extern "C" u32 __h18_call_00276550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276550"); // 0x00276550
extern "C" u32 __h18_call_0027e628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e628"); // 0x0027e628
extern "C" u32 __h18_call_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027eb98"); // 0x0027eb98
extern "C" u32 __h18_call_0027f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027f10c"); // 0x0027f10c
extern "C" u32 __h18_call_00282a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00282a90"); // 0x00282a90
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_00282c0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282c0c"); // 0x00282c0c
extern "C" u32 __h18_call_002889f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002889f8"); // 0x002889f8
extern "C" u32 __h18_call_002890d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002890d0"); // 0x002890d0
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00295904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295904"); // 0x00295904
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_0029a418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a418"); // 0x0029a418
extern "C" u32 __h18_call_0029ccf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029ccf8"); // 0x0029ccf8
extern "C" u32 __h18_call_0029cee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cee4"); // 0x0029cee4
extern "C" u32 __h18_call_0029d100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d100"); // 0x0029d100
extern "C" u32 __h18_call_0029d924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d924"); // 0x0029d924
extern "C" u32 __h18_call_0029dcd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029dcd4"); // 0x0029dcd4
extern "C" u32 __h18_call_0029e19c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e19c"); // 0x0029e19c
extern "C" u32 __h18_call_0029e248(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e248"); // 0x0029e248
extern "C" u32 __h18_call_0029e260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e260"); // 0x0029e260
extern "C" u32 __h18_call_0029e2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2b0"); // 0x0029e2b0
extern "C" u32 __h18_call_0029e398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029e398"); // 0x0029e398
extern "C" u32 __h18_call_0029e48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e48c"); // 0x0029e48c
extern "C" u32 __h18_call_0029e5c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029e5c8"); // 0x0029e5c8
extern "C" u32 __h18_call_0029e63c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("SortMenu_Init"); // 0x0029e63c
extern "C" u32 __h18_call_0029e8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e8c0"); // 0x0029e8c0
extern "C" u32 __h18_call_0029f088(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f088"); // 0x0029f088
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0f68"); // 0x002a0f68
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4"); // 0x002aa7f4
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002bcff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bcff0"); // 0x002bcff0
extern "C" u32 __h18_call_002bd020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd020"); // 0x002bd020
extern "C" u32 __h18_call_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c"); // 0x002bd25c
extern "C" u32 __h18_call_002bf6c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6c8"); // 0x002bf6c8
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_003a80e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a80e8"); // 0x003a80e8
extern "C" u32 __h18_call_003a8cc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_003a8cc0"); // 0x003a8cc0
extern "C" u32 __h18_call_003ac688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003ac688"); // 0x003ac688
extern "C" u32 __h18_call_003c3044(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c3044"); // 0x003c3044
extern "C" u32 __h18_call_003c3058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c3058"); // 0x003c3058


extern "C" u32 __h18_call_002889f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002889f8"); // 0x002889f8
extern "C" u32 __h18_call_0029a418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a418"); // 0x0029a418
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c


extern "C" u32 __h18_call_001c0a88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001c0a88"); // 0x001c0a88
extern "C" u32 __h18_call_00298fec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00298fec"); // 0x00298fec
extern "C" u32 __h18_call_00299974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00299974"); // 0x00299974
extern "C" u32 __h18_call_0029e260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e260"); // 0x0029e260
extern "C" u32 __h18_call_002ad5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ad5a0"); // 0x002ad5a0
extern "C" u32 __h18_call_002ae2c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ae2c4"); // 0x002ae2c4
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c1774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1774"); // 0x002c1774
extern "C" u32 __h18_call_002c1ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1ffc"); // 0x002c1ffc
extern "C" u32 __h18_call_002c20a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c20a8"); // 0x002c20a8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c


extern "C" u32 __h18_call_0011ced4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0011ced4"); // 0x0011ced4
extern "C" u32 __h18_call_0011d9bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011d9bc"); // 0x0011d9bc
extern "C" u32 __h18_call_0011f8f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011f8f0"); // 0x0011f8f0
extern "C" u32 __h18_call_0012ce1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012ce1c"); // 0x0012ce1c
extern "C" u32 __h18_call_0012ce54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012ce54"); // 0x0012ce54
extern "C" u32 __h18_call_0012d0e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012d0e8"); // 0x0012d0e8
extern "C" u32 __h18_call_00199700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00199700"); // 0x00199700
extern "C" u32 __h18_call_0022aa5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022aa5c"); // 0x0022aa5c
extern "C" u32 __h18_call_00244f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00244f04"); // 0x00244f04
extern "C" u32 __h18_call_00244f20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00244f20"); // 0x00244f20
extern "C" u32 __h18_call_00245394(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00245394"); // 0x00245394
extern "C" u32 __h18_call_00245478(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00245478"); // 0x00245478
extern "C" u32 __h18_call_002a17fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a17fc"); // 0x002a17fc
extern "C" u32 __h18_call_002a1884(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a1884"); // 0x002a1884
extern "C" u32 __h18_call_002a3494(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a3494"); // 0x002a3494
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002a6410(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a6410"); // 0x002a6410
extern "C" u32 __h18_call_002a88dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a88dc"); // 0x002a88dc
extern "C" u32 __h18_call_002a8948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a8948"); // 0x002a8948
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002af604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af604"); // 0x002af604
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002b539c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b539c"); // 0x002b539c
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_002bdc08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bdc08"); // 0x002bdc08
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c23e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c23e4"); // 0x002c23e4
extern "C" u32 __h18_call_002c5218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5218"); // 0x002c5218
extern "C" u32 __h18_call_002cba48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002cba48"); // 0x002cba48
extern "C" u32 __h18_call_002e0d2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002e0d2c"); // 0x002e0d2c
extern "C" u32 __h18_call_0032b72c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0032b72c"); // 0x0032b72c
extern "C" u32 __h18_call_0032c630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0032c630"); // 0x0032c630
extern "C" u32 __h18_call_0033b5c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0033b5c4"); // 0x0033b5c4
extern "C" u32 __h18_call_00341e24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00341e24"); // 0x00341e24
extern "C" u32 __h18_call_003da23c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003da23c"); // 0x003da23c
extern "C" u32 __h18_call_003db9e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003db9e0"); // 0x003db9e0
extern "C" u32 __h18_call_003dc730(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003dc730"); // 0x003dc730
extern "C" u32 __h18_call_003dccd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003dccd8"); // 0x003dccd8



extern "C" u32 __h18_call_0010b7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010b7f4"); // 0x0010b7f4
extern "C" u32 __h18_call_0010b8ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010b8ac"); // 0x0010b8ac
extern "C" u32 __h18_call_0010c078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSoundSystem_func_0010c078"); // 0x0010c078
extern "C" u32 __h18_call_0010c1f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010c1f4"); // 0x0010c1f4
extern "C" u32 __h18_call_0010dcc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0010dcc8"); // 0x0010dcc8
extern "C" u32 __h18_call_0015701c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015701c"); // 0x0015701c
extern "C" u32 __h18_call_001571c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001571c4"); // 0x001571c4
extern "C" u32 __h18_call_001572f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001572f0"); // 0x001572f0
extern "C" u32 __h18_call_00157348(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00157348"); // 0x00157348
extern "C" u32 __h18_call_0015736c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015736c"); // 0x0015736c
extern "C" u32 __h18_call_001573b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001573b0"); // 0x001573b0
extern "C" u32 __h18_call_001573d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001573d4"); // 0x001573d4
extern "C" u32 __h18_call_0015743c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015743c"); // 0x0015743c
extern "C" u32 __h18_call_00157528(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00157528"); // 0x00157528
extern "C" u32 __h18_call_0015754c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015754c"); // 0x0015754c
extern "C" u32 __h18_call_00157588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00157588"); // 0x00157588
extern "C" u32 __h18_call_00158a60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158a60"); // 0x00158a60
extern "C" u32 __h18_call_00158d80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158d80"); // 0x00158d80
extern "C" u32 __h18_call_00158e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00158e9c"); // 0x00158e9c
extern "C" u32 __h18_call_001dd828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001dd828"); // 0x001dd828
extern "C" u32 __h18_call_002034dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002034dc"); // 0x002034dc
extern "C" u32 __h18_call_0023ecd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023ecd8"); // 0x0023ecd8
extern "C" u32 __h18_call_00248744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00248744"); // 0x00248744
extern "C" u32 __h18_call_0024bd4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0024bd4c"); // 0x0024bd4c
extern "C" u32 __h18_call_00250f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00250f58"); // 0x00250f58
extern "C" u32 __h18_call_002672a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002672a0"); // 0x002672a0
extern "C" u32 __h18_call_002672f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002672f8"); // 0x002672f8
extern "C" u32 __h18_call_0026a02c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("UIQuest_func_0026a02c"); // 0x0026a02c
extern "C" u32 __h18_call_0026e88c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0026e88c"); // 0x0026e88c
extern "C" u32 __h18_call_0026e8a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0026e8a0"); // 0x0026e8a0
extern "C" u32 __h18_call_0026fc24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fc24"); // 0x0026fc24
extern "C" u32 __h18_call_00275a8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00275a8c"); // 0x00275a8c
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_00282e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00282e54"); // 0x00282e54
extern "C" u32 __h18_call_002840b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002840b8"); // 0x002840b8
extern "C" u32 __h18_call_002841a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002841a0"); // 0x002841a0
extern "C" u32 __h18_call_002876d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002876d0"); // 0x002876d0
extern "C" u32 __h18_call_002891c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002891c8"); // 0x002891c8
extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_0028ccb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028ccb0"); // 0x0028ccb0
extern "C" u32 __h18_call_0028d974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ButtonHelp_Init"); // 0x0028d974
extern "C" u32 __h18_call_0028f758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028f758"); // 0x0028f758
extern "C" u32 __h18_call_0029117c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029117c"); // 0x0029117c
extern "C" u32 __h18_call_00295cbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295cbc"); // 0x00295cbc
extern "C" u32 __h18_call_00295f04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295f04"); // 0x00295f04
extern "C" u32 __h18_call_00295f90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295f90"); // 0x00295f90
extern "C" u32 __h18_call_00295fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295fac"); // 0x00295fac
extern "C" u32 __h18_call_00296154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296154"); // 0x00296154
extern "C" u32 __h18_call_002961cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002961cc"); // 0x002961cc
extern "C" u32 __h18_call_00296a18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296a18"); // 0x00296a18
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_00299224(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299224"); // 0x00299224
extern "C" u32 __h18_call_0029960c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029960c"); // 0x0029960c
extern "C" u32 __h18_call_0029a418(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029a418"); // 0x0029a418
extern "C" u32 __h18_call_0029c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c0fc"); // 0x0029c0fc
extern "C" u32 __h18_call_0029c468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c468"); // 0x0029c468
extern "C" u32 __h18_call_0029c650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c650"); // 0x0029c650
extern "C" u32 __h18_call_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c660"); // 0x0029c660
extern "C" u32 __h18_call_0029e2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e2f4"); // 0x0029e2f4
extern "C" u32 __h18_call_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee4c"); // 0x0029ee4c
extern "C" u32 __h18_call_0029fae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029fae8"); // 0x0029fae8
extern "C" u32 __h18_call_002a0640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a0640"); // 0x002a0640
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a6214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a6214"); // 0x002a6214
extern "C" u32 __h18_call_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a63f8"); // 0x002a63f8
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002aa268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002aa268"); // 0x002aa268
extern "C" u32 __h18_call_002ac2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetSubTable"); // 0x002ac2f4
extern "C" u32 __h18_call_002ac5d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ac5d8"); // 0x002ac5d8
extern "C" u32 __h18_call_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aea7c"); // 0x002aea7c
extern "C" u32 __h18_call_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aeb2c"); // 0x002aeb2c
extern "C" u32 __h18_call_002af854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002af854"); // 0x002af854
extern "C" u32 __h18_call_002b4ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4ddc"); // 0x002b4ddc
extern "C" u32 __h18_call_002b4e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4e44"); // 0x002b4e44
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b8a80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b8a80"); // 0x002b8a80
extern "C" u32 __h18_call_002b8adc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b8adc"); // 0x002b8adc
extern "C" u32 __h18_call_002b9008(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9008"); // 0x002b9008
extern "C" u32 __h18_call_002b9094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9094"); // 0x002b9094
extern "C" u32 __h18_call_002bb2f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb2f0"); // 0x002bb2f0
extern "C" u32 __h18_call_002bd3ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd3ec"); // 0x002bd3ec
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002bdb2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdb2c"); // 0x002bdb2c
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000"); // 0x002c0000
extern "C" u32 __h18_call_002c00d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c00d4"); // 0x002c00d4
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c17d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c17d4"); // 0x002c17d4
extern "C" u32 __h18_call_002c1830(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c1830"); // 0x002c1830
extern "C" u32 __h18_call_002c1a28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1a28"); // 0x002c1a28
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c2bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2bd0"); // 0x002c2bd0
extern "C" u32 __h18_call_002c32f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c32f8"); // 0x002c32f8
extern "C" u32 __h18_call_002c3344(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3344"); // 0x002c3344
extern "C" u32 __h18_call_002c3b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3b44"); // 0x002c3b44
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450
extern "C" u32 __h18_call_002c4e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c4e28"); // 0x002c4e28
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c5ab8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ab8"); // 0x002c5ab8
extern "C" u32 __h18_call_002c5b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c5b04"); // 0x002c5b04
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_002eb164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002eb164"); // 0x002eb164
extern "C" u32 __h18_call_00333850(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00333850"); // 0x00333850
extern "C" u32 __h18_call_0033412c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033412c"); // 0x0033412c
extern "C" u32 __h18_call_0033424c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0033424c"); // 0x0033424c
extern "C" u32 __h18_call_0033428c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0033428c"); // 0x0033428c
extern "C" u32 __h18_call_0033659c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033659c"); // 0x0033659c
extern "C" u32 __h18_call_00336704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00336704"); // 0x00336704
extern "C" u32 __h18_call_003c1b8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003c1b8c"); // 0x003c1b8c


// Batch 43 B: Capstone-validated ARM encodings preserved as exact raw words; semantics are not reconstructed.

// DECOMP_FUNC(0x0033c3f0, 684)
// 170 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_0033c3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033c3f0");
extern "C" u32 __h18_lift_0033c3f0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x12u;
    sp = (sp) - (0x28u);
    r8 = r0;
    r0 = _cfg_rd8((r0 + 0x22u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x50u; }
    r0 = 0x19u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd32((r8 + 0x34u));
    r5 = r1;
    r6 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r1);
    if (N == V) { goto L_0033c444; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x72u));
    goto L_0033c450;
L_0033c444:;
    /* nop/hint */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x44u));
L_0033c450:;
    r1 = 0x1u;
    r0 = 0x0u;
    r2 = 0x5u;
    r11 = r1;
L_0033c460:;
    _cfg_logic_f((r4) & (((r1 >= 32u) ? 0u : (r11 << (r1 & 31u)))), N, Z);
    if (Z) { goto L_0033c47c; }
    r3 = _cfg_rd32((r8 + 0x1cu));
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (Z) { r3 = (r0) + (0x1u); }
    r5 = (r5) + (0x1u);
    if (Z) { _cfg_wr32((sp + 0x4u), r3); }
L_0033c47c:;
    r1 = (r1) + (0x1u);
    _cfg_logic_f((r4) & (((r1 >= 32u) ? 0u : (r11 << (r1 & 31u)))), N, Z);
    if (Z) { goto L_0033c49c; }
    r3 = _cfg_rd32((r8 + 0x1cu));
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (Z) { r3 = (r0) + (0x2u); }
    r5 = (r5) + (0x1u);
    if (Z) { _cfg_wr32((sp + 0x4u), r3); }
L_0033c49c:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x2u);
    if (!Z) { goto L_0033c460; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_0033c4c4; }
    if (Z || (N != V)) { goto L_0033c690; }
    r0 = _cfg_rd32((r8 + 0x18u));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (N == V) { goto L_0033c4f8; }
L_0033c4c4:;
    r0 = _cfg_rd32((sp + 0x10u));
    r3 = 0x7eu;
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd32((sp + 0x30u));
    r2 = (r2) + (r0);
    r0 = _cfg_rd32((sp + 0x2cu));
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((sp + 0x4u));
    sp = (sp) + (0x34u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    return __h18_call_002889f8(r0, r1, r2, r3);
L_0033c4f8:;
    r7 = 0x1u;
    r9 = 0x0u;
    r10 = 0x5u;
L_0033c504:;
    _cfg_logic_f((r4) & (((r7 >= 32u) ? 0u : (r11 << (r7 & 31u)))), N, Z);
    if (Z) { goto L_0033c52c; }
    r0 = _cfg_rd32((r8 + 0x1cu));
    r1 = r5;
    r0 = (r0) + (0x1u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (Z) { r0 = (r9) + (0x1u); }
    r6 = (r6) + (0x1u);
    if (Z) { _cfg_wr32((sp + 0x8u), r0); }
L_0033c52c:;
    r7 = (r7) + (0x1u);
    _cfg_logic_f((r4) & (((r7 >= 32u) ? 0u : (r11 << (r7 & 31u)))), N, Z);
    if (Z) { goto L_0033c558; }
    r0 = _cfg_rd32((r8 + 0x1cu));
    r1 = r5;
    r0 = (r0) + (0x1u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (Z) { r0 = (r9) + (0x2u); }
    r6 = (r6) + (0x1u);
    if (Z) { _cfg_wr32((sp + 0x8u), r0); }
L_0033c558:;
    r10 = _cfg_sub_f(r10, 0x1u, N, Z, C, V);
    r7 = (r7) + (0x1u);
    r9 = (r9) + (0x2u);
    if (!Z) { goto L_0033c504; }
    r5 = 0x44ea00u;
    r0 = 0x3u;
    r6 = 0x0u;
    r1 = _cfg_rd32(r5);
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x30cu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0033c5ac; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0033c5ac:;
    r0 = _cfg_rd32((sp + 0x10u));
    r2 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32(sp, r11);
    r3 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = _cfg_rd32((r8 + 0x30u));
    r2 = _cfg_rd16s((r2 + 0xau));
    r12 = _cfg_rd32((r8 + 0x2cu));
    r4 = _cfg_rd16s((r3 + 0x8u));
    r1 = (r1) + (r2);
    r3 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r0 = (r12) + (r4);
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd32((r8 + 0x18u));
    r3 = _cfg_rd16s((r1 + 0x8u));
    r2 = _cfg_rd16s((r1 + 0xau));
    r0 = (r0) - (0x14u);
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = (r0) - ((r0 << 2u));
    r4 = (r0) + (0xdu);
    r0 = (r0) + (r1);
    r1 = (r3) + (r0);
    r0 = _cfg_rd32((sp + 0x30u));
    r3 = 0x7eu;
    r2 = (r2) + (r0);
    r0 = _cfg_rd32((sp + 0x4u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_002889f8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x10u));
    r3 = 0x7eu;
    r1 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd32((sp + 0x2cu));
    r0 = (r0) + (r4);
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((sp + 0x30u));
    r2 = (r2) + (r0);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_002889f8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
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
    if (Z) { goto L_0033c690; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0033c690:;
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

// DECOMP_FUNC(0x00366558, 684)
// 169 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_00366558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00366558");
extern "C" u32 __h18_lift_00366558(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r0;
    r10 = 0x0u;
    r0 = 0x420e80u;
    _cfg_wr32(r8, r0);
    r9 = _cfg_rd32((r8 + 0x130u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00366604; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_003665c8; }
L_00366588:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003665bc; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003665bc:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_00366588; }
L_003665c8:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003665ec; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003665ec:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x130u), r10);
L_00366604:;
    r3 = _cfg_rd32((r8 + 0xcu));
    r0 = 0x421510u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (0x18u); }
    _cfg_wr32(r8, r0);
    if (!Z) { { u32 _b = r1; r1 = _cfg_rd32(_b + 0u); r2 = _cfg_rd32(_b + 4u); } }
    if (Z) { goto L_003666b4; }
L_00366620:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r1); }
    if (!Z) { (void)_cfg_sub_f(r12, r8, N, Z, C, V); }
    if (!Z) { r1 = (r1) + (0x4u); }
    if (!Z) { goto L_00366620; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_00366698; }
    r1 = (r0) + (0x4u);
    r2 = (r2) - (r1);
    r12 = _cfg_asr32(r2, 2u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00366698; }
    r12 = (r2 << 29u); _cfg_logic_f(r12, N, Z);
    if (!N) { goto L_0036666c; }
    r12 = _cfg_rd32(r1);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
L_0036666c:;
    r12 = _cfg_asr32(r2, 3u); _cfg_logic_f(r12, N, Z);
    if (Z) { goto L_00366698; }
L_00366674:;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r2); r0 = (r0 + 0x4u); }
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r2 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r2, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r2); r0 = (r0 + 0x4u); }
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00366674; }
L_00366698:;
    r1 = _cfg_rd32((r3 + 0x1cu));
    _cfg_wr32((r3 + 0x1cu), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r8 + 0xcu), r10); }
L_003666b4:;
    r9 = _cfg_rd32((r8 + 0x34u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036674c; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_00366710; }
L_003666d0:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00366704; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00366704:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_003666d0; }
L_00366710:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00366734; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00366734:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x34u), r10);
L_0036674c:;
    { u32 _a = (r8 + 0x28u); u32 _wb = (r8 + 0x28u); r4 = _cfg_rd32(_a); r8 = _wb; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r8 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00366784; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00366784:;
    r0 = (r8) - (0x10u);
    r2 = 0x1u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r3 = (r8) - (0x18u);
    r1 = r2;
    r12 = (r12) - (r0);
    r4 = (r2) + (_cfg_asr32(r12, 2u));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = (r2) + (_cfg_asr32(r12, 2u)); }
    if (Z || (N != V)) { goto L_003667c8; }
L_003667ac:;
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xcu), r10); }
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003667ac; }
L_003667c8:;
    r0 = _cfg_rd32((r3 + 0x8u));
    r4 = (r3) + (0x4u);
    _cfg_wr32((r3 + 0xcu), r0);
    r0 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003667f4; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003667f4:;
    r0 = (r4) - (0x14u);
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

// DECOMP_FUNC(0x00367824, 684)
// 169 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_00367824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00367824");
extern "C" u32 __h18_lift_00367824(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r0;
    r10 = 0x0u;
    r0 = 0x420e80u;
    _cfg_wr32(r8, r0);
    r9 = _cfg_rd32((r8 + 0x130u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_003678d0; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_00367894; }
L_00367854:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00367888; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00367888:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_00367854; }
L_00367894:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003678b8; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003678b8:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x130u), r10);
L_003678d0:;
    r3 = _cfg_rd32((r8 + 0xcu));
    r0 = 0x421510u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (0x18u); }
    _cfg_wr32(r8, r0);
    if (!Z) { { u32 _b = r1; r1 = _cfg_rd32(_b + 0u); r2 = _cfg_rd32(_b + 4u); } }
    if (Z) { goto L_00367980; }
L_003678ec:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r1); }
    if (!Z) { (void)_cfg_sub_f(r12, r8, N, Z, C, V); }
    if (!Z) { r1 = (r1) + (0x4u); }
    if (!Z) { goto L_003678ec; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_00367964; }
    r1 = (r0) + (0x4u);
    r2 = (r2) - (r1);
    r12 = _cfg_asr32(r2, 2u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00367964; }
    r12 = (r2 << 29u); _cfg_logic_f(r12, N, Z);
    if (!N) { goto L_00367938; }
    r12 = _cfg_rd32(r1);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
L_00367938:;
    r2 = _cfg_asr32(r2, 3u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00367964; }
L_00367940:;
    r12 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r4 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r4); r0 = (r0 + 0x4u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00367940; }
L_00367964:;
    r1 = _cfg_rd32((r3 + 0x1cu));
    _cfg_wr32((r3 + 0x1cu), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r8 + 0xcu), r10); }
L_00367980:;
    r9 = _cfg_rd32((r8 + 0x34u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00367a18; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_003679dc; }
L_0036799c:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003679d0; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003679d0:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_0036799c; }
L_003679dc:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00367a00; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00367a00:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x34u), r10);
L_00367a18:;
    { u32 _a = (r8 + 0x28u); u32 _wb = (r8 + 0x28u); r4 = _cfg_rd32(_a); r8 = _wb; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r8 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00367a50; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00367a50:;
    r1 = (r8) - (0x10u);
    r2 = 0x1u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r3 = (r8) - (0x18u);
    r0 = r2;
    r12 = (r12) - (r1);
    r4 = (r2) + (_cfg_asr32(r12, 2u));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = (r2) + (_cfg_asr32(r12, 2u)); }
    if (Z || (N != V)) { goto L_00367a94; }
L_00367a78:;
    r2 = _cfg_rd32(r1);
    r0 = (r0) + (0x1u);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xcu), r10); }
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00367a78; }
L_00367a94:;
    r0 = _cfg_rd32((r3 + 0x8u));
    r4 = (r3) + (0x4u);
    _cfg_wr32((r3 + 0xcu), r0);
    r0 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00367ac0; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00367ac0:;
    r0 = (r4) - (0x14u);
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

// DECOMP_FUNC(0x00149ae8, 688)
// 171 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_00149ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00149ae8");
extern "C" u32 __h18_lift_00149ae8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r10 = 0x0u;
    r0 = 0x18u;
    r7 = _cfg_rd32(r1);
    r3 = 0x1u;
    _cfg_wr32((sp + 0xcu), r10);
    _cfg_wr8((sp + 0xdu), r3);
    r0 = (r0) + ((r7 << 1u));
    r0 = (r0) + (0x100u);
    r0 = (r0) + (0xc3u);
    _cfg_wr8((sp + 0xeu), r3);
    r0 = (r0) & ~(0x3u);
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32((sp + 0x8u), r10);
    _cfg_wr8((sp + 0xfu), r3);
    r3 = _cfg_rd32((r1 + 0x8u));
    r0 = (r0) + (0x7u);
    r2 = 0x28u;
    r0 = (r0) & ~(0x7u);
    r2 = (r2) + ((r7 << 2u));
    r2 = (r2) + (r0);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = (r1) + (0x8u);
    if (!Z) { r5 = (r3) + (r0); }
    r0 = _cfg_rd32((r1 + 0x4u));
    if (Z) { r5 = r10; }
    r9 = sp;
    r8 = (r5) + ((r0 << 2u));
    (void)_cfg_sub_f(r5, r8, N, Z, C, V);
    if (!Z) { r11 = 0x1u; }
    if (Z) { goto L_00149cb4; }
L_00149b70:;
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r5); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = _cfg_rd32((r0 + 0x4u));
    if (!Z) { r0 = (r1) + (r5); }
    if (Z) { r0 = r10; }
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_00149be0; }
    (void)_cfg_sub_f(r4, 0xdu, N, Z, C, V);
    if (!C) { switch (r4) { case 0u: goto L_00149ca4; case 1u: goto L_00149ca4; case 2u: goto L_00149ca4; case 3u: goto L_00149ca4; case 4u: goto L_00149ca4; case 5u: goto L_00149ca4; case 6u: goto L_00149ca4; case 7u: goto L_00149ca4; case 8u: goto L_00149ca4; case 9u: goto L_00149ca4; case 10u: goto L_00149c74; case 11u: goto L_00149c74; case 12u: goto L_00149c8c; default: break; } }
    goto L_00149ca4;
L_00149be0:;
    (void)_cfg_sub_f(r4, 0xcu, N, Z, C, V);
    if (!C) { switch (r4) { case 0u: goto L_00149c44; case 1u: goto L_00149c44; case 2u: goto L_00149c44; case 3u: goto L_00149c44; case 4u: goto L_00149c2c; case 5u: goto L_00149c5c; case 6u: goto L_00149c5c; case 7u: goto L_00149c2c; case 8u: goto L_00149c44; case 9u: goto L_00149ca4; case 10u: goto L_00149c1c; case 11u: goto L_00149c1c; default: break; } }
    goto L_00149ca4;
L_00149c1c:;
    r0 = (r2) + (0x3u);
    r0 = (r0) & ~(0x3u);
    r2 = (r0) + (0x4u);
    goto L_00149ca4;
L_00149c2c:;
    r0 = 0x1406u;
    r1 = 0x1u;
    r0 = __h18_call_002a4b88(r0, r1, r2, r3);
    r2 = r0;
    /* nop/hint */
    goto L_00149ca4;
L_00149c44:;
    r0 = 0x1406u;
    r1 = 0x3u;
    r0 = __h18_call_002a4b88(r0, r1, r2, r3);
    r2 = r0;
    /* nop/hint */
    goto L_00149ca4;
L_00149c5c:;
    r0 = 0x1406u;
    r1 = 0x2u;
    r0 = __h18_call_002a4b88(r0, r1, r2, r3);
    r2 = r0;
    /* nop/hint */
    goto L_00149ca4;
L_00149c74:;
    r0 = 0x28u;
    r1 = (r2) + (0x7u);
    r2 = (r0) + ((r7 << 2u));
    r0 = (r1) & ~(0x7u);
    r2 = (r2) + (r0);
    goto L_00149ca4;
L_00149c8c:;
    r1 = (r7) + ((r7 << 1u));
    r0 = 0x68u;
    r2 = (r2) + (0x7u);
    r2 = (r2) & ~(0x7u);
    r0 = (r0) + ((r1 << 2u));
    r2 = (r2) + (r0);
L_00149ca4:;
    r5 = (r5) + (0x4u);
    (void)_cfg_sub_f(r5, r8, N, Z, C, V);
    _cfg_wr8((r9 + r4), r11);
    if (!Z) { goto L_00149b70; }
L_00149cb4:;
    r5 = 0x1406u;
    r4 = 0x0u;
L_00149cbc:;
    r0 = _cfg_rd8((r9 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00149d3c; }
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (!C) { switch (r4) { case 0u: goto L_00149d10; case 1u: goto L_00149d10; case 2u: goto L_00149d10; case 3u: goto L_00149d10; case 4u: goto L_00149cf8; case 5u: goto L_00149d28; case 6u: goto L_00149d28; case 7u: goto L_00149cf8; case 8u: goto L_00149d10; default: break; } }
    goto L_00149d38;
L_00149cf8:;
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_002a4b88(r0, r1, r2, r3);
    r2 = r0;
    /* nop/hint */
    goto L_00149d38;
L_00149d10:;
    r1 = 0x3u;
    r0 = r5;
    r0 = __h18_call_002a4b88(r0, r1, r2, r3);
    r2 = r0;
    /* nop/hint */
    goto L_00149d38;
L_00149d28:;
    r1 = 0x2u;
    r0 = r5;
    r0 = __h18_call_002a4b88(r0, r1, r2, r3);
    r2 = r0;
L_00149d38:;
    _cfg_wr8((r9 + r4), r10);
L_00149d3c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_00149cbc; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = 0x20u;
    _cfg_wr32((r6 + 0x4u), r1);
    r3 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r3, 0x20u, N, Z, C, V);
    if (C) { r1 = r3; }
    _cfg_wr32((r6 + 0x8u), r1);
    r1 = _cfg_rd32(r6);
    _cfg_wr32((r6 + 0x4u), r0);
    r1 = (r1) + (0x1fu);
    r1 = (r1) & ~(0x1fu);
    r1 = (r1) + (r2);
    _cfg_wr32(r6, r1);
    r1 = _cfg_rd32((r6 + 0x8u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { r0 = r1; }
    _cfg_wr32((r6 + 0x8u), r0);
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

// DECOMP_FUNC(0x0033b02c, 692)
// 171 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_0033b02c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0033b02c");
extern "C" u32 __h18_lift_0033b02c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    sp = (sp) - (0x24u);
    r10 = r0;
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0033b2d0; }
    r0 = 0x223cu;
    r0 = _cfg_rd32((r0 + r10));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_0033b074; }
    r1 = 0x0u;
    r0 = __h18_call_002ac2f4(r0, r1, r2, r3);
    r5 = r0;
L_0033b074:;
    r0 = r5;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (C && !Z) { goto L_0033b2d0; }
    r0 = (r4) + ((r4 << 1u));
    r0 = ((r4 << 5u)) - (r0);
    r6 = (r6) + ((r0 << 2u));
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r9 = r0;
    r4 = 0x0u;
    r0 = __h18_call_002bd3ec(r0, r1, r2, r3);
    r1 = r0;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = _cfg_rd16((r6 + 0x8u));
    r2 = sp;
    r1 = (sp) + (0x10u);
    _cfg_wr16(sp, r0);
    r0 = _cfg_rd16((r6 + 0xau));
    _cfg_wr16((sp + 0x2u), r0);
    r0 = _cfg_rd16((r6 + 0xcu));
    _cfg_wr16((sp + 0x4u), r0);
    r0 = _cfg_rd16((r6 + 0xeu));
    _cfg_wr16((sp + 0x6u), r0);
    r0 = _cfg_rd16((r6 + 0x10u));
    _cfg_wr16((sp + 0x8u), r0);
    r0 = _cfg_rd16((r6 + 0x12u));
    _cfg_wr16((sp + 0xau), r0);
    r0 = _cfg_rd16((r6 + 0x14u));
    _cfg_wr16((sp + 0xcu), r0);
    r0 = _cfg_rd8((r6 + 0x34u));
    r0 = __h18_call_0033412c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16((r6 + 0x1au));
    _cfg_wr16((r5 + 0x12u), r0);
    r0 = _cfg_rd16((r6 + 0x1cu));
    _cfg_wr16((r5 + 0x14u), r0);
    r0 = _cfg_rd16((r6 + 0x1eu));
    _cfg_wr16((r5 + 0x16u), r0);
    r0 = _cfg_rd16((r6 + 0x20u));
    _cfg_wr16((r5 + 0x18u), r0);
    r0 = _cfg_rd16((r6 + 0x22u));
    _cfg_wr16((r5 + 0x1au), r0);
    r0 = 0x0u;
    r0 = __h18_call_0029960c(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0x16u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr16((r5 + 0x1cu), r0); }
    if (!Z && (N == V)) { _cfg_wr16((r5 + 0x2au), r0); }
    r0 = _cfg_rd16s((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr16((r5 + 0x1eu), r0); }
    if (!Z && (N == V)) { _cfg_wr16((r5 + 0x2cu), r0); }
L_0033b164:;
    r0 = (r6) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0033428c(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0033b164; }
    r0 = (r9) + (0x9000u);
    r2 = (~(0x0u));
    r1 = 0x18u;
    r0 = (r0) + (0xf0u);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    r0 = (r9) + (0x9000u);
    r0 = (r0) + (0x108u);
    r1 = (~(0x0u));
    _cfg_wr16(r0, r1);
    r7 = (r9) + (0x9000u);
    _cfg_wr8((r0 + 0x2u), r1);
    r0 = 0x8u;
    r11 = 0x0u;
    r4 = r11;
    _cfg_wr8((r7 + 0x10bu), r0);
L_0033b1bc:;
    r0 = (r6) + ((r4 << 1u));
    r1 = _cfg_rd16((r0 + 0x4eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033b1d8; }
    r2 = 0x0u;
    r0 = r4;
    r0 = __h18_call_0029c468(r0, r1, r2, r3);
L_0033b1d8:;
    r0 = _cfg_rd8((r7 + 0x10bu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0033b1bc; }
    r8 = 0x0u;
L_0033b1ec:;
    r5 = (r6) + ((r8 << 1u));
    r0 = _cfg_rd16((r5 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033b24c; }
    r0 = _cfg_rd8((r7 + 0x10bu));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033b24c; }
L_0033b20c:;
    r0 = r4;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x46u));
    r2 = _cfg_rd16((r5 + 0x48u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_0033b23c; }
    r0 = __h18_call_0023ecd8(r0, r1, r2, r3);
    r1 = (r9) + (r11);
    r1 = (r1) + (0x9000u);
    r11 = (r11) + (0x1u);
    _cfg_wr8((r1 + 0x108u), r0);
    goto L_0033b24c;
L_0033b23c:;
    r0 = _cfg_rd8((r7 + 0x10bu));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0033b20c; }
L_0033b24c:;
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0033b1ec; }
    r0 = __h18_call_00282e54(r0, r1, r2, r3);
    r1 = 0x104au;
    /* nop */
    r0 = __h18_call_002c3b48(r0, r1, r2, r3);
    r4 = 0x0u;
L_0033b26c:;
    r0 = (r6) + ((r4 << 2u));
    r2 = _cfg_rd16((r0 + 0x60u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16((r0 + 0x62u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = r2; }
    if (!Z) { r0 = __h18_call_00295cbc(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x5u, N, Z, C, V);
    if (N != V) { goto L_0033b26c; }
    r4 = 0x0u;
L_0033b298:;
    r0 = (r6) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0028ccb0(r0, r1, r2, r3); }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0033b298; }
    r0 = __h18_call_001dd828(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32(r9, r0);
    r0 = _cfg_rd16(r6);
    _cfg_wr32((r10 + 0xb8u), r0);
    r0 = _cfg_rd16((r6 + 0x2u));
    _cfg_wr32((r10 + 0xbcu), r0);
L_0033b2d0:;
    sp = (sp) + (0x24u);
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

// DECOMP_FUNC(0x001d1cf0, 704)
// 170 ARM instructions through unconditional pop; 24 trailing data bytes.
extern "C" u32 __h18_lift_001d1cf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001d1cf0");
extern "C" u32 __h18_lift_001d1cf0(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = r0;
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
    r0 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001d1d20; }
    r0 = 0x472398u;
    r1 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { _cfg_wr32((r4 + 0x38u), r0); }
L_001d1d20:;
    /* nop/hint */
    r0 = __h18_call_00269cb8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x2cu));
    r7 = _cfg_rd32((r4 + 0xbcu));
    r5 = (r4) + (0xe4u);
    r6 = _cfg_add_f(r0, r1, N, Z, C, V);
    _cfg_wr32((r4 + 0x2cu), r6);
    if (Z) { goto L_001d1f90; }
    s[0] = r6;
    (void)_cfg_sub_f(r7, r6, N, Z, C, V);
    s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    if (!Z && (N == V)) { goto L_001d1d70; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001d1d70; }
    r0 = _cfg_rd8((r4 + 0xc0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001d1f90; }
    r0 = 0x0u;
    r6 = r0;
    _cfg_wr32((r4 + 0x2cu), r0);
L_001d1d70:;
    r3 = r7;
    r2 = r6;
    r1 = (r4) + (0x54u);
    r0 = (r4) + (0x30u);
    r0 = __h18_call_002698f4(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x24u));
    s[0] = 0x3b808081u;
    r1 = 0x4ea81cu;
    r3 = (r2 << 8u);
    r8 = (r2 << 16u);
    r12 = (r2 >> 24u);
    r3 = (r3 >> 24u);
    s[1] = r12;
    r8 = (r8 >> 24u);
    s[2] = r3;
    r2 = (r2) & (0xffu);
    s[3] = r8;
    s[4] = r2;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r2 = (r1) + (0x118u);
    s[5] = _cfg_u32(static_cast<float>(s[2]));
    r8 = (r0 << 16u);
    s[2] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = _cfg_u32(static_cast<float>(s[4]));
    r3 = (r0 >> 24u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x110u), s[1]);
    _cfg_wr32((r1 + 0x114u), s[4]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    r2 = (r0 << 8u);
    s[2] = r3;
    r12 = (r2 >> 24u);
    r2 = (r8 >> 24u);
    s[1] = r12;
    r8 = (r0) & (0xffu);
    s[3] = r2;
    s[4] = r8;
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    r0 = (r1) + (0x100u);
    s[5] = _cfg_u32(static_cast<float>(s[1]));
    r8 = (r5) + (0x10u);
    s[1] = _cfg_u32(static_cast<float>(s[3]));
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x108u), s[1]);
    _cfg_wr32((r1 + 0x10cu), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    r0 = (r1) + (0x100u);
    s[1] = _cfg_rd32((r1 + 0x110u));
    s[0] = _cfg_rd32((r1 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x104u));
    s[1] = _cfg_rd32((r1 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x108u));
    s[1] = _cfg_rd32((r1 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x11cu));
    s[0] = _cfg_rd32((r1 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x10cu), s[0]);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r5 + 0x1cu), r0);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = r7;
    r1 = r6;
    r0 = (r4) + (0x64u);
    r0 = __h18_call_00269768(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x20u), s[0]);
    r2 = r7;
    r1 = r6;
    r0 = (r4) + (0x90u);
    r0 = __h18_call_00269768(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x24u), s[0]);
    r0 = (r4) + (0xd0u);
    s[0] = 0x0u;
    s[7] = 0x3f800000u;
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    _cfg_vcmp_f(s[3], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { _cfg_vcmp_f(s[4], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_001d1ef8; }
    _cfg_vcmp_f(s[5], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = s[0]; }
    if (Z) { s[2] = s[0]; }
    if (Z) { goto L_001d1f18; }
L_001d1ef8:;
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[5]) * _cfg_f32(s[5])));
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[7]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
L_001d1f18:;
    s[6] = _cfg_rd32((r4 + 0xdcu));
    s[9] = 0x3f000000u;
    s[10] = _cfg_rd32((r4 + 0xe0u));
    s[11] = _cfg_rd32(r4);
    s[8] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[9]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[16]));
    r0 = r4;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[6]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[16]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[8])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[1]) * _cfg_f32(s[8])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[8])));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[11]) + _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[6]) * _cfg_f32(s[9])));
    _cfg_wr32(r5, s[1]);
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r5 + 0x8u), s[0]);
    _cfg_wr32((r5 + 0xcu), s[7]);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_001e17d4(r0, r1, r2, r3);
L_001d1f90:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x00223cdc, 708)
// 169 ARM instructions through unconditional pop; 32 trailing data bytes.
extern "C" u32 __h18_lift_00223cdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00223cdc");
extern "C" u32 __h18_lift_00223cdc(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x20u);
    r7 = 0x43dd68u;
    r5 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00223f78; }
    r0 = 0x95e0u;
    r4 = (r5) + (0x9400u);
    r6 = 0x1u;
    r4 = (r4) + (0x1e8u);
    _cfg_wr8((r0 + r5), r6);
    r2 = _cfg_rd32(r4);
    r0 = (~(0x0u));
    r1 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = 0x0u;
    r2 = r6;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = 0x95ecu;
    _cfg_wr8((r0 + r5), r6);
    r0 = r4;
    r0 = __h18_call_002c41e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r8 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00223d5c; }
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif

    _cfg_wr32(r4, r8);
L_00223d5c:;
    r6 = (r5) + (0x9400u);
    r6 = (r6) + (0x1e4u);
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c4160(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00223d8c; }
    r4 = r0;
    r0 = __h18_call_002c4160(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
L_00223d8c:;
    r4 = (r5) + (0x9000u);
    r4 = (r4) + (0x5f0u);
    _cfg_wr32(r6, r8);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r4, r8);
    /* nop/hint */
    r0 = __h18_call_00290a4c(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x41cu));
    r1 = (r0) - (r1);
    r0 = 0x25u;
    r0 = __h18_call_0029c0fc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a0dd4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00223de4; }
    r0 = __h18_call_002b8adc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00223e54; }
L_00223de4:;
    r0 = 0x96u;
    s[2] = 0x0u;
    r2 = 0x82u;
    r1 = 0x1eu;
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r2);
    s[6] = s[2];
    s[5] = s[2];
    s[4] = s[2];
    s[3] = s[2];
    r2 = 0xc8u;
    _cfg_wr32((sp + 0x10u), r1);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0xcu), r1);
    s[8] = 0x3fc00000u;
    s[7] = 0x41f00000u;
    s[1] = 0xbf000000u;
    s[0] = 0x42b40000u;
    r3 = 0x82u;
    r1 = r2;
    r0 = r2;
    r0 = __h18_call_00294ad8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00223e5c;
L_00223e54:;
    r0 = 0x0u;
    r0 = __h18_call_002a7604(r0, r1, r2, r3);
L_00223e5c:;
    r4 = (r5) + (0x9000u);
    r4 = (r4) + (0x5d0u);
    r1 = 0x0u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_0029c56c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    /* nop/hint */
    r0 = __h18_call_002637b4(r0, r1, r2, r3);
    _cfg_wr32(r4, r8);
    /* nop/hint */
    r0 = __h18_call_00288948(r0, r1, r2, r3);
    r4 = (r5) + (0x9400u);
    r4 = (r4) + (0x1c8u);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00152af8(r0, r1, r2, r3);
    r6 = (r5) + (0x9400u);
    r6 = (r6) + (0x1ccu);
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_00152af8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    /* nop/hint */
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    /* nop/hint */
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32(r4, r8);
    r4 = 0x0u;
    _cfg_wr32(r6, r8);
L_00223ecc:;
    r0 = (r5) + ((r4 << 1u));
    r0 = (r0) + (0x6600u);
    r1 = _cfg_rd16((r0 + 0x60u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00223eec; }
    r0 = _cfg_rd16s((r0 + 0x60u));
    r1 = 0x1u;
    r0 = __h18_call_00295b9c(r0, r1, r2, r3);
L_00223eec:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00223ecc; }
    r0 = _cfg_rd32((r5 + 0x42cu));
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x428u));
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x424u));
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00223f34; }
    r0 = __h18_call_003ca154(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
L_00223f34:;
    _cfg_wr32(r5, r8);
    r0 = _cfg_rd32((r5 + 0x3f8u));
    r1 = 0x0u;
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x24u;
    _cfg_wr32(r7, r8);
    r0 = __h18_call_002a497c(r0, r1, r2, r3);
    r0 = 0x22u;
    /* nop/hint */
    r0 = __h18_call_002a497c(r0, r1, r2, r3);
    sp = (sp) + (0x20u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_0030f5ec(r0, r1, r2, r3);
L_00223f78:;
    sp = (sp) + (0x20u);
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

// DECOMP_FUNC(0x003128c8, 708)
// 171 ARM instructions through unconditional pop; 24 trailing data bytes.
extern "C" u32 __h18_lift_003128c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003128c8");
extern "C" u32 __h18_lift_003128c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x54u);
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x24u), r0);
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r10 = r0;
    r0 = 0x435d48u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    r5 = 0x435d18u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00312910; }
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_00245678(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00312b6c; }
L_00312910:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r0 = sp;
    if (Z) { goto L_00312b68; }
    r1 = 0x0u;
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0xcu), r1);
    _cfg_wr32((sp + 0x10u), r1);
    _cfg_wr32((sp + 0x14u), r1);
    _cfg_wr32((sp + 0x18u), r1);
    _cfg_wr32((sp + 0x1cu), r1);
    if (N != V) { r1 = 0x400474u; }
    if (N == V) { r1 = 0x400480u; }
    r4 = 0x1u;
    r0 = __h18_call_0024565c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r3 = 0x0u;
    r2 = r4;
    r1 = sp;
    r0 = __h18_call_00245630(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x43427cu;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027eb98(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x20u), r0);
    r0 = _cfg_rd32(r5);
    r11 = 0x0u;
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0xfcu);
    r6 = _cfg_rd32(r0);
    r0 = (r4) + (0x1c00u);
    r0 = (r0) + (0x298u);
    _cfg_wr32((sp + 0x3cu), r0);
    _cfg_wr32((sp + 0x30u), r11);
L_003129a8:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x30u));
    r0 = (r0) + (0x1fc0u);
    r0 = _cfg_rd32(r0);
    r2 = (r1) + ((r1 << 4u));
    r1 = (r2) + ((r1 << 6u));
    r1 = _cfg_rd32((r0 + (r1 << 3u)));
    r0 = (r0 + (r1 << 3u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_00312b54; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_00312b54; }
    r0 = _cfg_rd16s((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00312b54; }
    r1 = _cfg_rd32((sp + 0x3cu));
    r12 = (r0) + ((r0 << 2u));
    r0 = (r12) + ((r0 << 6u));
    r2 = (~(0x0u));
    r3 = _cfg_rd32(r1);
    r1 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32(sp, r10);
    r4 = (r3) + ((r0 << 2u));
    r3 = (sp) + (0x4u);
    r1 = (((r1 << 3u)) >= 32u ? 0u : ((r1) << (((r1 << 3u)) & 31u)));
    r5 = (sp) + (0x20u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (((r11 << 3u)) >= 32u ? 0u : ((r0) << (((r11 << 3u)) & 31u)));
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r2 = r4;
    r0 = __h18_call_0024558c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd16s((r4 + 0x62u));
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r5 = 0x0u;
    _cfg_wr32((sp + 0x28u), r0);
L_00312a44:;
    r0 = (r5) + ((r5 << 1u));
    r0 = (r0) + ((r5 << 3u));
    r4 = (r6) + ((r0 << 1u));
    r7 = (r4) + (0x58u);
    r0 = r7;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00312b44; }
    r1 = 0x40048cu;
    r0 = r7;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00312b44; }
    r0 = 0x435d18u;
    r7 = _cfg_rd16((r4 + 0x6au));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00282c0c(r0, r1, r2, r3);
    r9 = (r0) * (r11);
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r8 = 0x2u;
    if (N != V) { r8 = 0x3u; }
    (void)_cfg_sub_f(r7, 0xdu, N, Z, C, V);
    if (!C) { switch (r7) { case 0u: goto L_00312ae0; case 1u: goto L_00312ae0; case 2u: goto L_00312ae0; case 3u: goto L_00312ae0; case 4u: goto L_00312ae0; case 5u: goto L_00312ae0; case 6u: goto L_00312b44; case 7u: goto L_00312b44; case 8u: goto L_00312b44; case 9u: goto L_00312b44; case 10u: goto L_00312b44; case 11u: goto L_00312b44; case 12u: goto L_00312ae0; default: break; } }
    goto L_00312b44;
L_00312ae0:;
    (void)_cfg_sub_f(r7, 0xcu, N, Z, C, V);
    if (!Z) { goto L_00312b18; }
    r0 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00312b18; }
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00312b18; }
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_00312b44; }
L_00312b18:;
    r0 = (r4) + (0x58u);
    r1 = 0x6u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x8u), r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x68u));
    r1 = _cfg_rd32((sp + 0x18u));
    r2 = _cfg_rd32((sp + 0x14u));
    r3 = _cfg_rd32((sp + 0x10u));
    r0 = (r0) + (r9);
    r0 = __h18_call_00282a90(r0, r1, r2, r3);
L_00312b44:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00312a44; }
    r11 = (r11) + (0x1u);
L_00312b54:;
    r0 = _cfg_rd32((sp + 0x30u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    _cfg_wr32((sp + 0x30u), r0);
    if (N != V) { goto L_003129a8; }
L_00312b68:;
    r0 = 0x1u;
L_00312b6c:;
    sp = (sp) + (0x54u);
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

// DECOMP_FUNC(0x00323804, 708)
// 176 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_00323804(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00323804");
extern "C" u32 __h18_lift_00323804(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x18u);
    r2 = (sp) + (0x10u);
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = (sp) + (0x8u);
    r0 = __h18_call_00340c30(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x28u));
    r9 = 0x0u;
    r1 = _cfg_rd32((r0 + 0x100u));
    _cfg_wr32(sp, r9);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[16] = 0x3f000000u; }
    if (Z || (N != V)) { goto L_00323a28; }
L_0032383c:;
    r0 = _cfg_rd32((sp + 0x20u));
    r1 = _cfg_rd32(sp);
    r2 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = (r2) + ((r1 << 2u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd16s(r1);
    { u32 _a = (r0 + 0xc8u); u32 _wb = (r0 + 0xc8u); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r9; }
    { u32 _a = (r0 + (r1 << 2u)); u32 _wb = (r0 + (r1 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1) + (r0); }
    if (Z) { r5 = r9; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00323898; }
    r1 = _cfg_rd32(r5);
    r0 = 0x10000001u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (!Z) { r5 = 0x0u; }
L_00323898:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00323a0c; }
    r6 = _cfg_rd32((r5 + 0x38u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00323a0c; }
L_003238b0:;
    r1 = _cfg_rd32((r5 + 0x3cu));
    r0 = (r5) + (0x3cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    { u32 _a = (r0 + (r4 << 2u)); u32 _wb = (r0 + (r4 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003238e8; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x40000000u), N, Z);
    if (Z) { r0 = 0x0u; }
L_003238e8:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00323a00; }
    r2 = _cfg_rd32((r0 + 0x18u));
    r1 = (r0) + (0x18u);
    r11 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { lr = (r2) + (r1); }
    r1 = _cfg_rd32((sp + 0x4u));
    if (Z) { lr = r9; }
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (C && !Z) { r7 = _cfg_rd32((r0 + 0x2cu)); }
    r1 = _cfg_rd16s((r1 + 0x2u));
    r3 = 0x0u;
    r10 = (r1) + (0x4u);
    r1 = _cfg_rd32((r0 + 0x14u));
    if (!C || Z) { goto L_00323a00; }
L_00323928:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r12 = (r0) + (0x2cu);
    if (!Z) { r12 = (r12) + (r7); }
    if (Z) { r12 = r9; }
    { u32 _a = (r12 + (r3 << 2u)); u32 _wb = (r12 + (r3 << 2u)); r8 = _cfg_rd32(_a); r12 = _wb; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r12 = (r12) + (r8); }
    if (Z) { r12 = r9; }
    r8 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r8, r10, N, Z, C, V);
    if (!Z) { goto L_003239f4; }
    r2 = _cfg_rd32((r12 + 0x30u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00323a00; }
    r12 = _cfg_rd32((r0 + 0x24u));
    r2 = (r2) + (lr);
    r3 = (lr) + (r1);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (C) { goto L_003239c8; }
L_00323974:;
    s[2] = _cfg_rd32(r2);
    s[0] = _cfg_rd32((r2 + 0x4u));
    s[1] = _cfg_rd32((sp + 0x8u));
    s[3] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[16]));
    s[0] = s[16];
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[1])));
    s[1] = s[16];
    _cfg_wr32(r2, s[0]);
    s[3] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    _cfg_wr32((r2 + 0x4u), s[1]);
    s[2] = _cfg_rd32((sp + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32(r2, s[0]);
    s[0] = _cfg_rd32((sp + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r2 + 0x4u), s[0]);
    r2 = (r2) + (r12);
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (!C) { goto L_00323974; }
L_003239c8:;
    r2 = _cfg_rd32((r0 + 0x18u));
    r1 = (r0) + (0x18u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r1); }
    r1 = _cfg_rd32((r0 + 0x14u));
    if (Z) { r2 = r9; }
    r0 = r2;
    r0 = __h18_call_002c25f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00323a00;
L_003239f4:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r11, r3, N, Z, C, V);
    if (C && !Z) { goto L_00323928; }
L_00323a00:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_003238b0; }
L_00323a0c:;
    r0 = _cfg_rd32((sp + 0x28u));
    r1 = _cfg_rd32((r0 + 0x100u));
    r0 = _cfg_rd32(sp);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (N != V) { goto L_0032383c; }
L_00323a28:;
    r0 = _cfg_rd32((sp + 0x28u));
    r4 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x204u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r6 = 0x274u; }
    if (Z || (N != V)) { goto L_00323ab4; }
L_00323a40:;
    r0 = _cfg_rd32((sp + 0x20u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((sp + 0x28u));
    r2 = _cfg_rd32((r1 + 0x2cu));
    r0 = (r0) + ((r4 << 2u));
    r1 = (r0) + (0x100u);
    r0 = _cfg_rd16s((r1 + 0x4u));
    r2 = _cfg_rd32((r2 + 0x164u));
    r0 = _cfg_rd32((r2 + (r0 << 2u)));
    r5 = _cfg_rd32((r0 + 0x3cu));
    r0 = _cfg_rd16s((r1 + 0x6u));
    r0 = (r6) + ((r0 << 2u));
    r0 = (r0) + (r5);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((sp + 0x24u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = sp;
    r0 = __h18_call_002a2ddc(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x2b0u), r9);
    r0 = _cfg_rd32((sp + 0x28u));
    r4 = (r4) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x204u));
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00323a40; }
L_00323ab4:;
    sp = (sp) + (0x18u);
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

// DECOMP_FUNC(0x0028fb14, 716)
// 170 ARM instructions through unconditional pop; 36 trailing data bytes.
extern "C" u32 __h18_lift_0028fb14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0028fb14");
extern "C" u32 __h18_lift_0028fb14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r4 = r2;
    r7 = r3;
    r11 = r0;
    r0 = 0x43da90u;
    r0 = _cfg_rd32(r0);
    r5 = (r0) + (0xe00u);
    r0 = _cfg_rd16s((r5 + 0x4u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16s((r5 + 0x6u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd16s((r5 + 0x2u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    r9 = r0;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r10 = 0x6fu;
    r0 = r11;
    if (Z) { goto L_0028fba8; }
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z || (N != V)) { goto L_0028fdb4; }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r10);
    }
    r3 = _cfg_rd32((sp + 0x10u));
    r2 = 0x41cu;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = 0x418u;
    r5 = 0x419u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) | (_cfg_asr32(r2, 9u)); }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) | (_cfg_asr32(r5, 9u)); }
    goto L_0028fbec;
L_0028fba8:;
    /* nop/hint */
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_0028fdb4; }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r10);
    }
    r3 = _cfg_rd32((sp + 0x10u));
    r2 = 0x423u;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = 0x41fu;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r5 = 0x420u;
    if (!Z) { r2 = (r2) + (0x2u); }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) | (_cfg_asr32(r5, 9u)); }
L_0028fbec:;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r10);
    }
    r3 = _cfg_rd32((sp + 0x10u));
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r10);
    }
    r3 = _cfg_rd32((sp + 0x10u));
    r2 = r5;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0028fc3c; }
    r1 = 0x41du;
    r0 = 0x1du;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    goto L_0028fc4c;
L_0028fc3c:;
    r1 = 0x424u;
    r0 = 0x1du;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
L_0028fc4c:;
    r0 = r11;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0xcu));
    r1 = _cfg_rd16s((r1 + 0x2u));
    r2 = (r1 << 12u);
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r11;
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    r0 = (r5) * (r0);
    r8 = _cfg_asr32(r0, 12u);
    (void)_cfg_sub_f(r8, 0x1u, N, Z, C, V);
    if (N != V) { r8 = 0x1u; }
    r0 = r11;
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0xcu));
    r1 = _cfg_rd16s((r1 + 0x2u));
    r2 = (r1 << 12u);
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r5 = r0;
    r0 = r11;
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r11 = 0x44ea00u;
    r0 = (r5) * (r0);
    r1 = _cfg_rd32(r11);
    r10 = _cfg_asr32(r0, 12u);
    r5 = (r1) + (0x1000u);
    r5 = (r5) + (0x30cu);
    r0 = 0x3u;
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_0028fd00; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_0028fd00:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd16s((r6 + 0xau));
    r0 = (r4) + (r10);
    r2 = _cfg_rd32((r6 + 0xcu));
    r1 = (r1) + (r0);
    r3 = _cfg_rd16s((r6 + 0x8u));
    r0 = _cfg_rd32((sp + 0x10u));
    r2 = _cfg_rd16s(r2);
    r0 = (r0) + (r3);
    r3 = r8;
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0028fd4c; }
    r2 = 0x41du;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (0x1u); }
    goto L_0028fd58;
L_0028fd4c:;
    r2 = 0x424u;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) | (_cfg_asr32(r2, 5u)); }
L_0028fd58:;
    r0 = 0x74u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = _cfg_rd32((sp + 0x10u));
    r1 = 0x1du;
    r0 = 0x2u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd32(r11);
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
    if (Z) { goto L_0028fdb4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_0028fdb4:;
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

// DECOMP_FUNC(0x002dc0b8, 716)
// 176 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_002dc0b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002dc0b8");
extern "C" u32 __h18_lift_002dc0b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r5 = (r0) + (0x3000u);
    r4 = r0;
    sp = (sp) - (0xcu);
    r0 = _cfg_rd8((r5 + 0x84u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002dc370; }
    r0 = _cfg_rd32((r5 + 0x5cu));
    r8 = (((r1 << 3u)) >= 32u ? 0u : ((r8) << (((r1 << 3u)) & 31u)));
    (void)_cfg_sub_f(r8, 0x28u, N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x28u; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002dc370; }
    r0 = (r4) + (0x1000u);
    r0 = (r0) + (0x2b8u);
    r7 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r7;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r2 = 0x3884u;
    r1 = (r2) + (0x4u);
    r2 = _cfg_rd32((r2 + r4));
    r1 = _cfg_rd32((r1 + r4));
    r6 = (r6) + (r2);
    r7 = (r0) + (r1);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x198u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x5cu));
    r1 = (r0) + (0x52u);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r10 = 0x44ea00u;
    r4 = r0;
    r2 = 0x0u;
    r1 = 0x1u;
    r5 = _cfg_rd32(r10);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r9 = 0x0u;
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_002dc194; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r9);
L_002dc194:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r11 = 0x2eu;
    r2 = 0x4fu;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4eu;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    r0 = (r0) - (r8);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd32(r10);
    r0 = 0x3u;
    r5 = (r1) + (0x1000u);
    r5 = (r5) + (0x30cu);
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_002dc220; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r9);
L_002dc220:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd16s((r4 + 0xau));
    r12 = _cfg_rd16s((r4 + 0x8u));
    r3 = _cfg_rd16s((r0 + 0x2u));
    r2 = _cfg_rd16s(r0);
    r1 = (r1) + (r7);
    r3 = (r3) - (r8);
    r0 = (r12) + (r6);
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r5 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x1u;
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
    if (Z) { goto L_002dc294; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r9);
L_002dc294:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x50u;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x51u;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd32(r10);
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
    if (Z) { goto L_002dc318; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r9);
L_002dc318:;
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
    if (Z) { goto L_002dc360; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r9);
L_002dc360:;
    sp = (sp) + (0xcu);
    s[0] = 0x3f800000u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_002bf710(r0, r1, r2, r3);
L_002dc370:;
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

// DECOMP_FUNC(0x003cadc8, 720)
// 177 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_003cadc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003cadc8");
extern "C" u32 __h18_lift_003cadc8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r1 + 0x8u));
    r7 = 0x435d18u;
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003cae04; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003cae34; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003cae5c; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { goto L_003cb084; }
    goto L_003cae9c;
L_003cae04:;
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = __h18_call_0033b5c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cae2c; }
    r0 = _cfg_rd32(r5);
    r2 = 0x1eu;
    r1 = 0x0u;
    r0 = __h18_call_00245394(r0, r1, r2, r3);
L_003cae2c:;
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x8u), r0);
L_003cae34:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_003dc730(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cb084; }
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_003da23c(r0, r1, r2, r3);
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x8u), r0);
    goto L_003cb084;
L_003cae5c:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_003db9e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003cb084; }
    r0 = 0x5u;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { goto L_003cae9c; }
    r1 = _cfg_rd32((r4 + 0x594u));
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_003dccd8(r0, r1, r2, r3);
L_003cae9c:;
    r0 = _cfg_rd32((r4 + 0x56cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16((r4 + 0x6u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (C && !Z) { goto L_003cb084; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r6 = 0x1u;
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16s((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x12u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003cb060; case 1u: goto L_003caf14; case 2u: goto L_003caf14; case 3u: goto L_003caf14; case 4u: goto L_003cafc8; case 5u: goto L_003cafa4; case 6u: goto L_003cafa4; case 7u: goto L_003cafec; case 8u: goto L_003caf14; case 9u: goto L_003caf14; case 10u: goto L_003caf14; case 11u: goto L_003caf14; case 12u: goto L_003caf14; case 13u: goto L_003cb014; case 14u: goto L_003cb03c; case 15u: goto L_003cafa4; case 16u: goto L_003cafa4; case 17u: goto L_003cafa4; default: break; } }
    goto L_003cb060;
L_003caf14:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x100u);
    r1 = _cfg_rd16((r0 + 0x4cu));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003caf6c; }
    r0 = _cfg_rd16s((r0 + 0x4eu));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003caf6c; }
    r0 = _cfg_rd8((r0 + 0x45u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003caf6c; }
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { r0 = (r0) | (0x80u); }
    if (Z) { goto L_003caf90; }
L_003caf68:;
    _cfg_wr32(r4, r0);
L_003caf6c:;
    r3 = _cfg_rd32(r5);
    r2 = 0x3c7u;
    r0 = 0x434278u;
    r1 = 0xeu;
    r3 = _cfg_rd32((r3 + 0x84u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = (r3) * (r2);
    r0 = (r0) + ((r2 << 2u));
    goto L_003cb00c;
L_003caf90:;
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (!Z) { r0 = _cfg_rd32(r4); }
    if (!Z) { r0 = (r0) | (0x1000u); }
    if (Z) { goto L_003caf6c; }
    goto L_003caf68;
L_003cafa4:;
    r3 = _cfg_rd32(r5);
    r2 = 0x3c7u;
    r0 = 0x434278u;
    r1 = 0x13u;
    r3 = _cfg_rd32((r3 + 0x84u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = (r3) * (r2);
    r0 = (r0) + ((r2 << 2u));
    goto L_003cb00c;
L_003cafc8:;
    r3 = _cfg_rd32(r5);
    r0 = 0x3c7u;
    r1 = 0x434278u;
    r3 = _cfg_rd32((r3 + 0x84u));
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = 0x14u;
    r0 = (r3) * (r0);
    r0 = (r2) + ((r0 << 2u));
    goto L_003cb00c;
L_003cafec:;
    r3 = _cfg_rd32(r5);
    r0 = 0x3c7u;
    r1 = 0x434278u;
    r3 = _cfg_rd32((r3 + 0x84u));
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = 0xfu;
    r0 = (r3) * (r0);
    r0 = (r2) + ((r0 << 2u));
L_003cb00c:;
    _cfg_wr8((r0 + 0x9u), r1);
    goto L_003cb060;
L_003cb014:;
    r3 = _cfg_rd32(r5);
    r0 = 0x3c7u;
    r1 = 0x434278u;
    r3 = _cfg_rd32((r3 + 0x84u));
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = 0x8u;
    r0 = (r3) * (r0);
    r0 = (r2) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r1);
    goto L_003cb060;
L_003cb03c:;
    r3 = _cfg_rd32(r5);
    r0 = 0x3c7u;
    r1 = 0x434278u;
    r3 = _cfg_rd32((r3 + 0x84u));
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = 0x16u;
    r0 = (r3) * (r0);
    r0 = (r2) + ((r0 << 2u));
    _cfg_wr8((r0 + 0x9u), r1);
L_003cb060:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = _cfg_rd16((r0 + 0xfau));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003cb084; }
    r0 = _cfg_rd32((r4 + 0x24u));
    r2 = 0x0u;
    r1 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0022aa5c(r0, r1, r2, r3);
L_003cb084:;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0011f504, 724)
// 180 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_0011f504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0011f504");
extern "C" u32 __h18_lift_0011f504(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r9 = r1;
    r0 = _cfg_rd32(r0);
    r10 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0011f59c; }
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0012ce1c(r0, r1, r2, r3);
    r1 = sp;
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    _cfg_wr32(sp, r0);
    _cfg_wr8((sp + 0x4u), r10);
    if (Z) { goto L_0011f55c; }
    r2 = _cfg_rd32(r4);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd8((r4 + 0x4u));
    _cfg_wr8((sp + 0x4u), r2);
    _cfg_wr8((r4 + 0x4u), r1);
    _cfg_wr32(r4, r0);
L_0011f55c:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011f59c; }
    r0 = _cfg_rd8((sp + 0x4u));
    r8 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011f59c; }
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32(r0);
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0011f59c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0011f62c; }
    r8 = (r4) + (0x8u);
    r1 = r9;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0012d0e8(r0, r1, r2, r3);
    r1 = sp;
    (void)_cfg_sub_f(r8, r1, N, Z, C, V);
    _cfg_wr32(sp, r0);
    _cfg_wr8((sp + 0x4u), r10);
    if (Z) { goto L_0011f5ec; }
    r2 = _cfg_rd32(r8);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd8((r8 + 0x4u));
    _cfg_wr8((sp + 0x4u), r2);
    _cfg_wr8((r8 + 0x4u), r0);
    _cfg_wr32(r8, r1);
L_0011f5ec:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011f62c; }
    r0 = _cfg_rd8((sp + 0x4u));
    r8 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011f62c; }
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32(r0);
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0011f62c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0011f6b8; }
    r8 = (r4) + (0x10u);
    r0 = r9;
    r0 = __h18_call_0012ce54(r0, r1, r2, r3);
    r1 = sp;
    (void)_cfg_sub_f(r8, r1, N, Z, C, V);
    _cfg_wr32(sp, r0);
    _cfg_wr8((sp + 0x4u), r10);
    if (Z) { goto L_0011f678; }
    r2 = _cfg_rd32(r8);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd8((r8 + 0x4u));
    _cfg_wr8((sp + 0x4u), r2);
    _cfg_wr8((r8 + 0x4u), r0);
    _cfg_wr32(r8, r1);
L_0011f678:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011f6b8; }
    r0 = _cfg_rd8((sp + 0x4u));
    r8 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011f6b8; }
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32(r0);
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0011f6b8:;
    r0 = _cfg_rd32(r9);
    r2 = 0x4u;
    r1 = 0x24u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = r1;
    if (Z) { goto L_0011f74c; }
    r1 = _cfg_rd8((r4 + 0x4u));
    r5 = 0x0u;
    r2 = (r7) & ~(0xffu);
    s[2] = _cfg_rd32(r4);
    r7 = (r2) | (r1);
    _cfg_wr32(r4, r5);
    r1 = _cfg_rd8((r4 + 0xcu));
    r2 = (r6) & ~(0xffu);
    s[1] = _cfg_rd32((r4 + 0x8u));
    r6 = (r2) | (r1);
    _cfg_wr32((r4 + 0x8u), r5);
    r2 = _cfg_rd8((r4 + 0x14u));
    r3 = (r11) & ~(0xffu);
    s[0] = _cfg_rd32((r4 + 0x10u));
    r3 = (r3) | (r2);
    r2 = 0x420d40u;
    _cfg_wr32((r4 + 0x10u), r5);
    r8 = 0x1u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = r8;
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr8((r0 + 0xcu), r7);
    _cfg_wr32((r0 + 0x10u), s[1]);
    _cfg_wr8((r0 + 0x14u), r6);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr8((r0 + 0x1cu), r3);
    _cfg_wr8((r0 + 0x20u), r5);
L_0011f74c:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    r10 = r0;
    if (Z) { goto L_0011f790; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r6)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = r5;
    if (Z) { goto L_0011f790; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0011f790:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r7))); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0011f7c8; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0011f7c8:;
    sp = (sp) + (0x10u);
    r0 = r10;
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

// DECOMP_FUNC(0x0034946c, 724)
// 179 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_0034946c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0034946c");
extern "C" u32 __h18_lift_0034946c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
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
    r6 = r0;
    r7 = 0x41u;
    r9 = 0x2u;
    r0 = 0x44ea00u;
    s[0] = 0x3f333333u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xcu);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[16] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r8 = 0x0u;
L_0034949c:;
    r4 = (r6) + ((r8 << 4u));
    r0 = _cfg_rd8((r4 + 0x13u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00349720; }
    r1 = _cfg_rd8s((r4 + 0xfu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r4 + 0x10u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003494e4; }
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    s[0] = _cfg_rd32((r4 + 0x4u));
    r3 = (r6) + (0x58u);
    r2 = _cfg_rd8s((r4 + 0x10u));
    s[1] = _cfg_rd32((r4 + 0x8u));
    r0 = r7;
    { u32 _b = r3;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[4]));
    r0 = __h18_call_0032b72c(r0, r1, r2, r3);
L_003494e4:;
    r12 = _cfg_rd8((r4 + 0xcu));
    r0 = _cfg_rd8((r4 + 0xdu));
    r3 = _cfg_rd8s((r4 + 0xeu));
    r2 = _cfg_rd8s((r4 + 0x11u));
    r1 = _cfg_rd8s((r4 + 0x12u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x3u; }
    if (Z) { goto L_00349574; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00349528; case 1u: goto L_00349548; case 2u: goto L_00349538; case 3u: goto L_00349558; case 4u: goto L_00349560; case 5u: goto L_00349528; default: break; } }
    goto L_00349570;
L_00349528:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x1u; }
    if (!Z) { goto L_00349574; }
    goto L_00349570;
L_00349538:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x7u; }
    if (Z) { r5 = 0x2u; }
    goto L_00349574;
L_00349548:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x8u; }
    if (Z) { r5 = 0x4u; }
    goto L_00349574;
L_00349558:;
    r5 = 0x5u;
    goto L_00349574;
L_00349560:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x9u; }
    if (Z) { r5 = 0x6u; }
    goto L_00349574;
L_00349570:;
    r5 = 0x0u;
L_00349574:;
    (void)_cfg_sub_f(r5, 0xau, N, Z, C, V);
    r2 = 0x33u;
    if (!C) { switch (r5) { case 0u: goto L_00349614; case 1u: goto L_003495ac; case 2u: goto L_003495b4; case 3u: goto L_003495f0; case 4u: goto L_00349604; case 5u: goto L_00349604; case 6u: goto L_00349604; case 7u: goto L_003495dc; case 8u: goto L_003495c8; case 9u: goto L_003495c8; default: break; } }
    goto L_00349614;
L_003495ac:;
    r2 = 0x34u;
    goto L_00349614;
L_003495b4:;
    r0 = _cfg_rd32((r6 + 0x54u));
    r2 = 0x71u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r2 = 0x72u; }
    goto L_00349614;
L_003495c8:;
    r0 = _cfg_rd32((r6 + 0x54u));
    r2 = 0x7cu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r2 = 0x7du; }
    goto L_00349614;
L_003495dc:;
    r0 = _cfg_rd32((r6 + 0x54u));
    r2 = 0x7au;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r2 = 0x7bu; }
    goto L_00349614;
L_003495f0:;
    r0 = _cfg_rd32((r6 + 0x54u));
    r2 = 0x73u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r2 = 0x74u; }
    goto L_00349614;
L_00349604:;
    r0 = _cfg_rd32((r6 + 0x54u));
    r2 = 0x75u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r2 = 0x76u; }
L_00349614:;
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = (r7) + (0x1u);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = 0x14u;
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r0);
    s[0] = _cfg_rd32((r4 + 0x4u));
    r0 = r9;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V); }
    if (!Z) { goto L_0034968c; }
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = (r7) + (0x2u);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r2 = 0x77u;
    r1 = 0x14u;
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r0);
    s[0] = _cfg_rd32((r4 + 0x4u));
    r0 = r9;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_0034968c:;
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (Z) { goto L_003496a4; }
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x9u, N, Z, C, V); }
    if (Z) { goto L_003496e8; }
    goto L_00349720;
L_003496a4:;
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = (r7) + (0x2u);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r2 = 0x78u;
    r1 = 0x14u;
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r0);
    s[0] = _cfg_rd32((r4 + 0x4u));
    r0 = r9;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00349720;
L_003496e8:;
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    r0 = (r7) + (0x2u);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r2 = 0x79u;
    r1 = 0x14u;
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r0);
    s[0] = _cfg_rd32((r4 + 0x4u));
    r0 = r9;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_00349720:;
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, 0x5u, N, Z, C, V);
    if (N != V) { goto L_0034949c; }
    sp = (sp) + (0xcu);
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

// DECOMP_FUNC(0x003558d8, 724)
// 176 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_003558d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003558d8");
extern "C" u32 __h18_lift_003558d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    sp = (sp) - (0x8cu);
    r7 = r1;
    r9 = (r6) + (0x20u);
    r0 = _cfg_rd32(r2);
    r12 = 0x0u;
    r1 = (sp) + (0x54u);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r2 + 0x4u)); }
    if (!Z) { r0 = 0x0u; }
    r2 = (sp) + (0x60u);
    _cfg_wr32((sp + 0x4u), r0);
    r3 = (sp) + (0x34u);
    r0 = r9;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_003fc5e4(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00355ae0; }
    r2 = (sp) + (0x40u);
    r0 = (sp) + (0x34u);
    r1 = (sp) + (0x7cu);
    r11 = (sp) + (0x38u);
    _cfg_wr32((sp + 0x2cu), r2);
    { u32 _a = (sp + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    { u32 _b = r11;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r10 = (~(0x0u));
    r2 = _cfg_rd32((sp + 0x34u));
    r0 = 0x75bcd15u;
    r1 = (r3) + ((r1 << 1u));
    lr = (r1) - (r3);
    r0 = (r0) ^ (r2);
    r2 = (r10) + (_cfg_asr32(lr, 1u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0035599c; }
    r12 = (lr << 30u); _cfg_logic_f(r12, N, Z);
    r1 = (r3) - (0x2u);
    if (N) { goto L_00355978; }
    r12 = _cfg_rd16((r1 + 0x2u));
    r1 = (r1 + 0x2u);
    r0 = (r12) ^ (_cfg_ror32(r0, 5u));
L_00355978:;
    r12 = _cfg_rd16((r1 + 0x2u));
    r2 = _cfg_asr32(r2, 1u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_0035599c; }
L_00355984:;
    r11 = _cfg_rd16((r1 + 0x4u));
    r1 = (r1 + 0x4u);
    r0 = (r12) ^ (_cfg_ror32(r0, 5u));
    r12 = _cfg_rd16((r1 + 0x2u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r11) ^ (_cfg_ror32(r0, 5u));
    if (!Z) { goto L_00355984; }
L_0035599c:;
    r1 = _cfg_add_f(r10, _cfg_asr32(lr, 1u), N, Z, C, V);
    if (N) { goto L_003559b0; }
    r1 = (r3) + ((r1 << 1u));
    r1 = _cfg_rd16(r1);
    r0 = (r1) ^ (_cfg_ror32(r0, 5u));
L_003559b0:;
    r2 = _cfg_rd32((sp + 0x38u));
    r2 = (r2 << 1u);
    _cfg_wr32((sp + 0x8u), r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = _cfg_rd32((sp + 0x18u));
    r2 = _cfg_rd32((sp + 0x2cu));
    r3 = _cfg_rd32((sp + 0x14u));
    r0 = (r9) + (0x28u);
    r0 = __h18_call_003fc46c(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!N) { goto L_00355ac4; }
    r1 = (r0) & (0x3fc00u);
    r1 = (r1 >> 10u);
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (Z) { r1 = (r0 << 22u); }
    if (Z) { r1 = (r1 >> 22u); }
    if (Z) { (void)_cfg_sub_f(r1, 0x6fu, N, Z, C, V); }
    if (!Z) { goto L_00355ac4; }
    r1 = (sp) + (0x34u);
    r3 = _cfg_rd32((sp + 0x3cu));
    { u32 _b = r1;
    r12 = _cfg_rd32(_b + 0u);
    lr = _cfg_rd32(_b + 4u);
    }
    r2 = (~(0x0u));
    r0 = 0x75bcd15u;
    r1 = (r3) + ((lr << 1u));
    r11 = (r1) - (r3);
    r0 = (r0) ^ (r12);
    r2 = (r2) + (_cfg_asr32(r11, 1u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00355a60; }
    r12 = (r11 << 30u); _cfg_logic_f(r12, N, Z);
    r1 = (r3) - (0x2u);
    if (N) { goto L_00355a3c; }
    r12 = _cfg_rd16((r1 + 0x2u));
    r1 = (r1 + 0x2u);
    r0 = (r12) ^ (_cfg_ror32(r0, 5u));
L_00355a3c:;
    r12 = _cfg_rd16((r1 + 0x2u));
    r2 = _cfg_asr32(r2, 1u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00355a60; }
L_00355a48:;
    r10 = _cfg_rd16((r1 + 0x4u));
    r1 = (r1 + 0x4u);
    r0 = (r12) ^ (_cfg_ror32(r0, 5u));
    r12 = _cfg_rd16((r1 + 0x2u));
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r10) ^ (_cfg_ror32(r0, 5u));
    if (!Z) { goto L_00355a48; }
L_00355a60:;
    r1 = (~(0x0u));
    r1 = _cfg_add_f(r1, _cfg_asr32(r11, 1u), N, Z, C, V);
    if (N) { goto L_00355a78; }
    r1 = (r3) + ((r1 << 1u));
    r1 = _cfg_rd16(r1);
    r0 = (r1) ^ (_cfg_ror32(r0, 5u));
L_00355a78:;
    r1 = (lr << 1u);
    _cfg_wr32((sp + 0x8u), r1);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = _cfg_rd32((sp + 0x14u));
    r2 = (sp) + (0x6cu);
    r1 = (sp) + (0x80u);
    r0 = r9;
    r0 = __h18_call_003fc300(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0xe0c04702u; }
    if (N == V) { goto L_00355ac4; }
    r1 = (r0) & (0x3fc00u);
    r1 = (r1 >> 10u);
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (Z) { r1 = (r0 << 22u); }
    if (Z) { r1 = (r1 >> 22u); }
    if (Z) { (void)_cfg_sub_f(r1, 0x6fu, N, Z, C, V); }
    if (Z) { r0 = 0xc8804470u; }
L_00355ac4:;
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00355ae0; }
    r1 = (sp) + (0x44u);
    r0 = _cfg_rd32((sp + 0x50u));
    { u32 _b = r1;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r8 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((sp + 0x10u), r0);
    r0 = 0x0u;
L_00355ae0:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00355b90; }
    r0 = (r6) + (0xb8u);
    r0 = __h18_call_002b5d0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00355b48; }
    r12 = 0x4208e8u;
    r1 = _cfg_rd32((r6 + 0xb0u));
    r9 = _cfg_rd32((sp + 0x10u));
    r3 = 0x0u;
    _cfg_wr32(r0, r12);
    r12 = _cfg_add_f(r1, r4, N, Z, C, V);
    r2 = r3;
    r3 = (r3) + (r5) + (C ? 1u : 0u);
    r4 = _cfg_add_f(r4, r8, N, Z, C, V);
    r5 = (r5) + (r9) + (C ? 1u : 0u);
    r1 = _cfg_add_f(r1, r4, N, Z, C, V);
    r9 = (r0) + (0x10u);
    r2 = (r2) + (r5) + (C ? 1u : 0u);
    _cfg_wr32((r0 + 0xcu), r3);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = (r0) + (0x4u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r12);
    }
    r1 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32((r0 + 0x18u), r1);
L_00355b48:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(r7, r0);
    if (Z) { r0 = 0xd8604659u; }
    if (Z) { goto L_00355b90; }
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x14u));
    r1 = _cfg_rd32((r6 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00355b90; }
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x2cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r7, r0);
    r0 = r4;
L_00355b90:;
    sp = (sp) + (0x8cu);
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

// DECOMP_FUNC(0x003c2540, 728)
// 179 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_003c2540(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c2540");
extern "C" u32 __h18_lift_003c2540(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x3cu);
    r7 = r1;
    r0 = _cfg_rd16((r0 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r2 = _cfg_rd8((r0 + 0x25u));
    r3 = _cfg_rd8((r0 + 0x18u));
    r8 = 0x0u;
    lr = _cfg_rd16((r0 + 0x16u));
    r5 = (r2 << 8u);
    r2 = _cfg_rd16((r0 + 0x14u));
    r1 = _cfg_rd8((r0 + 0x24u));
    r12 = _cfg_rd8((r0 + 0x26u));
    r10 = (r8) | (lr);
    _cfg_wr32((sp + 0x38u), r10);
    r1 = (r1) | (r8);
    r5 = (r5) & (0xff00u);
    r10 = (r12 << 16u);
    r1 = (r1) | (r5);
    r6 = _cfg_rd8((r0 + 0x27u));
    r9 = (r3 << 16u);
    r12 = _cfg_rd8((r0 + 0x19u));
    r11 = (r9) & (0xff0000u);
    r10 = (r10) & (0xff0000u);
    r5 = _cfg_rd8((r0 + 0x28u));
    r9 = (r2 << 16u);
    r1 = (r1) | (r10);
    r10 = _cfg_rd32((sp + 0x38u));
    _cfg_wr32((sp + 0xcu), r2);
    r0 = _cfg_rd8((r0 + 0x3u));
    r9 = (r9) | (r8);
    r1 = (r1) | ((r6 << 24u));
    r9 = (r9) & ~(0xffu);
    r6 = (r10) | (r11);
    r5 = (r5) | (r9);
    r9 = (r6) | ((r12 << 24u));
    r6 = 0x270fu;
    r2 = r2 + static_cast<u32>((static_cast<s32>(static_cast<s16>(r0))) * (static_cast<s32>(static_cast<s16>(r3))));
    r0 = lr + (r0 * r12);
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (Z || (N != V)) { r2 = ((r2) & 0xFFFFu); }
    if (!Z && (N == V)) { r2 = r6; }
    r3 = (r8 >> 16u);
    r2 = ((r2) & 0xFFFFu);
    r3 = (r3 << 16u);
    r2 = (r2) | (r3);
    r3 = ((r0 << 4u)) - (r0);
    r0 = 0x51eb851fu;
    r3 = (r3) + ((r3 << 1u));
    r2 = ((r2) & 0xFFFFu);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r0)) * static_cast<s64>(static_cast<s32>(r3))); r3 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r3 = _cfg_asr32(r0, 5u);
    r0 = (r3) - (_cfg_asr32(r0, 31u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z || (N != V)) { r6 = ((r0) & 0xFFFFu); }
    r0 = (r2) | ((r6 << 16u));
    _cfg_wr32((sp + 0x34u), r0);
    r0 = (sp) + (0x28u);
    r6 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r9);
    }
    r9 = 0x3e7u;
L_003c2638:;
    r0 = _cfg_rd8((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_003c27e8; }
L_003c2648:;
    r2 = 0x1u;
    r1 = (sp) + (0x28u);
    r0 = r4;
    r0 = __h18_call_003c23c4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003c2678; case 1u: goto L_003c2688; case 2u: goto L_003c2698; case 3u: goto L_003c26a8; case 4u: goto L_003c26b8; default: break; } }
    goto L_003c26c4;
L_003c2678:;
    r0 = _cfg_rd16((r4 + 0x20u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x20u), r0);
    goto L_003c26c4;
L_003c2688:;
    r0 = _cfg_rd16((r4 + 0x22u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x22u), r0);
    goto L_003c26c4;
L_003c2698:;
    r0 = _cfg_rd16((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x24u), r0);
    goto L_003c26c4;
L_003c26a8:;
    r0 = _cfg_rd16((r4 + 0x26u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x26u), r0);
    goto L_003c26c4;
L_003c26b8:;
    r0 = _cfg_rd16((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x28u), r0);
L_003c26c4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (N != V) { goto L_003c2648; }
    r0 = 0x7u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r9, r0, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003c26fc; }
    r2 = _cfg_rd16((r4 + 0x20u));
    r1 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x4u), r1);
    r0 = (r2) + (0x1u);
    _cfg_wr16((r4 + 0x20u), r0);
L_003c26fc:;
    r0 = 0x8u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r4 + 0xau)); }
    if (!Z) { (void)_cfg_sub_f(r9, r0, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003c2728; }
    r2 = _cfg_rd16((r4 + 0x26u));
    r1 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0xau), r1);
    r0 = (r2) + (0x1u);
    _cfg_wr16((r4 + 0x26u), r0);
L_003c2728:;
    r0 = 0x9u;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r4 + 0xcu)); }
    if (!Z) { (void)_cfg_sub_f(r9, r0, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003c2754; }
    r1 = _cfg_rd16((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0xcu), r0);
    r1 = (r1) + (0x1u);
    _cfg_wr16((r4 + 0x28u), r1);
L_003c2754:;
    r0 = 0xau;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r4 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r9, r0, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003c2780; }
    r1 = _cfg_rd16((r4 + 0x24u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x8u), r0);
    r1 = (r1) + (0x1u);
    _cfg_wr16((r4 + 0x24u), r1);
L_003c2780:;
    r0 = 0xbu;
    r0 = __h18_call_002931cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r4 + 0x6u)); }
    if (!Z) { (void)_cfg_sub_f(r9, r0, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003c27ac; }
    r1 = _cfg_rd16((r4 + 0x22u));
    r0 = (r0) + (0x1u);
    _cfg_wr16((r4 + 0x6u), r0);
    r1 = (r1) + (0x1u);
    _cfg_wr16((r4 + 0x22u), r1);
L_003c27ac:;
    r0 = _cfg_rd8((r4 + 0x49u));
    r1 = _cfg_rd8((r4 + 0x48u));
    r0 = (r0) + (0x1u);
    r1 = (r1) + (0x1u);
    _cfg_wr8((r4 + 0x49u), r0);
    _cfg_wr8((r4 + 0x48u), r1);
    r0 = _cfg_rd16((r4 + 0x46u));
    r0 = __h18_call_002458d4(r0, r1, r2, r3);
    r2 = _cfg_rd16((r4 + 0x46u));
    r1 = (r0) + (0x32u);
    r0 = r2;
    r0 = __h18_call_00245888(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r7, N, Z, C, V);
    if (N != V) { goto L_003c2638; }
L_003c27e8:;
    r0 = r4;
    r0 = __h18_call_0029c950(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0xeu));
    r0 = _cfg_rd16((r4 + 0x10u));
    _cfg_wr16((r4 + 0x2au), r1);
    _cfg_wr16((r4 + 0x44u), r8);
    _cfg_wr16((r4 + 0x2cu), r0);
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

// DECOMP_FUNC(0x0018a004, 732)
// 170 ARM instructions through unconditional pop; 52 trailing data bytes.
extern "C" u32 __h18_lift_0018a004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0018a004");
extern "C" u32 __h18_lift_0018a004(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = (r0) + (0x400u);
    r6 = (r0) + (0x400u);
    s[0] = 0x420c0000u;
    r5 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x24u);
    r6 = (r6) + (0x134u);
    _cfg_wr32((r4 + 0x148u), s[0]);
    s[0] = 0x0u;
    r7 = (r0) + (0x400u);
    r0 = (r0) + (0x400u);
    s[1] = 0xbf800000u;
    _cfg_wr32(r6, s[0]);
    r0 = (r0) + (0x138u);
    r7 = (r7) + (0x128u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    s[2] = 0x40c9999au;
    s[1] = 0x42320000u;
    _cfg_wr32(r7, s[0]);
    _cfg_wr32((r7 + 0x4u), s[2]);
    _cfg_wr32((r7 + 0x8u), s[1]);
    r0 = _cfg_rd32((r4 + 0x130u));
    s[1] = 0x40a00000u;
    s[19] = 0x3f800000u;
    _cfg_wr32((r4 + 0x140u), r0);
    _cfg_wr32((r4 + 0x144u), s[0]);
    r0 = 0x407fc0u;
    _cfg_wr32((r4 + 0x14cu), s[1]);
    _cfg_wr32((sp + 0xcu), s[0]);
    _cfg_wr32((sp + 0x10u), s[19]);
    _cfg_wr32((sp + 0x14u), s[0]);
    s[2] = _cfg_rd32(r0);
    s[4] = _cfg_rd32((r0 + 0x8u));
    r1 = (r0) + (0x400u);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[4])));
    s[3] = _cfg_rd32((r0 + 0xcu));
    s[6] = _cfg_rd32((r1 + 0x4u));
    s[4] = _cfg_rd32(r1);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[3] = _cfg_rd32((r1 + 0xcu));
    s[5] = _cfg_rd32((r1 + 0x8u));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[5])));
    s[0] = s[2];
    s[3] = s[2];
    s[10] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = s[1];
    s[3] = s[1];
    s[9] = _cfg_u32((-_cfg_f32(s[4])));
    s[5] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = s[2];
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = s[1];
    s[7] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[8] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[6]));
    s[2] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[6]));
    s[1] = s[10];
    s[6] = s[7];
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[5]) * _cfg_f32(s[4])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[10]) * _cfg_f32(s[4])));
    s[10] = _cfg_rd32((r6 + 0x8u));
    s[6] = _cfg_u32((-_cfg_f32(s[6])) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[3] = _cfg_u32((-_cfg_f32(s[3])) + (_cfg_f32(s[7]) * _cfg_f32(s[4])));
    s[4] = _cfg_rd32(r6);
    s[7] = _cfg_rd32((r6 + 0x4u));
    s[18] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[4]));
    s[8] = s[0];
    s[16] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[4]));
    s[17] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[4]));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[6]) * _cfg_f32(s[7])));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[7])));
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[5]) * _cfg_f32(s[7])));
    s[0] = _cfg_rd32((r4 + 0x144u));
    r1 = (sp) + (0x1cu);
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[1]) * _cfg_f32(s[10])));
    s[1] = 0x3cc90fdbu;
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[2]) * _cfg_f32(s[10])));
    r0 = (sp) + (0x18u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = 0x4222f983u;
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[3]) * _cfg_f32(s[10])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[18]));
    s[1] = s[19];
    s[3] = _cfg_rd32((sp + 0x1cu));
    s[11] = _cfg_rd32((sp + 0x18u));
    r0 = (sp) + (0x4u);
    s[10] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[17]) * _cfg_f32(s[17])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[16]) * _cfg_f32(s[16])));
    s[2] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
    s[6] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[6]));
    s[13] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[6]));
    s[0] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[4]));
    s[14] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[4]));
    s[12] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[5]));
    s[7] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[5]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[8] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    s[0] = s[3];
    s[9] = s[7];
    s[7] = _cfg_u32(_cfg_f32(s[7]) - (_cfg_f32(s[11]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[10]) * _cfg_f32(s[14])));
    s[14] = s[8];
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[11]) * _cfg_f32(s[5])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[11]) * _cfg_f32(s[4])));
    s[4] = s[3];
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[10]) * _cfg_f32(s[12])));
    s[14] = _cfg_u32(_cfg_f32(s[14]) - (_cfg_f32(s[11]) * _cfg_f32(s[5])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[10]) * _cfg_f32(s[13])));
    s[10] = s[2];
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[11]) * _cfg_f32(s[6])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[11]) * _cfg_f32(s[6])));
    { u32 _b = r6;
    s[6] = _cfg_rd32(_b + 0u);
    r6 = _b + 4u;
    }
    { u32 _b = r6;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    s[5] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[6]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[14]) * _cfg_f32(s[11])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[4]) * _cfg_f32(s[11])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[9]) * _cfg_f32(s[11])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[10]) * _cfg_f32(s[12])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[7]) * _cfg_f32(s[12])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[3]) * _cfg_f32(s[12])));
    _cfg_wr32(sp, s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
    r0 = (r5) + (0x20u);
    s[2] = _cfg_rd32((r4 + 0x140u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[2]));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), s[3]);
    _cfg_wr32((sp + 0x8u), s[2]);
    s[4] = _cfg_rd32(r7);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[4]));
    _cfg_wr32(sp, s[0]);
    s[0] = _cfg_rd32((r7 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x4u), s[0]);
    s[0] = _cfg_rd32((r7 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x8u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x14cu));
    r0 = __h18_call_002c1774(r0, r1, r2, r3);
    r3 = (sp) + (0xcu);
    r2 = sp;
    r1 = r7;
    r0 = (r5) + (0x20u);
    r0 = __h18_call_002c20a8(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x148u));
    s[3] = 0x3fd55555u;
    r1 = 0x1u;
    s[2] = 0x46c80000u;
    s[1] = 0x3dcccccdu;
    r0 = (r5) + (0x20u);
    r0 = __h18_call_002c1ffc(r0, r1, r2, r3);
    r0 = (r5) + (0x20u);
    r0 = __h18_call_00298fec(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b6fc4, 736)
// 183 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_003b6fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003b6fc4");
extern "C" u32 __h18_lift_003b6fc4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x34u);
    r8 = r0;
    r7 = r1;
    r1 = 0x12cu;
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = 0x0u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r5 = r4;
    r6 = r4;
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x8u), r4);
    _cfg_wr32((sp + 0xcu), r4);
    if (N != V) { goto L_003b700c; }
    r0 = r7;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x44u));
L_003b700c:;
    r12 = (r8) + ((r7 << 2u));
    r1 = 0x1u;
    r9 = (r12) + (0xd000u);
    r0 = 0x0u;
    r2 = 0x5u;
    r11 = r1;
    r9 = (r9) + (0x5e0u);
L_003b7028:;
    _cfg_logic_f((r4) & (((r1 >= 32u) ? 0u : (r11 << (r1 & 31u)))), N, Z);
    if (Z) { goto L_003b7044; }
    r3 = _cfg_rd32(r9);
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (Z) { r3 = (r0) + (0x1u); }
    r5 = (r5) + (0x1u);
    if (Z) { _cfg_wr32((sp + 0x8u), r3); }
L_003b7044:;
    r1 = (r1) + (0x1u);
    _cfg_logic_f((r4) & (((r1 >= 32u) ? 0u : (r11 << (r1 & 31u)))), N, Z);
    if (Z) { goto L_003b7064; }
    r3 = _cfg_rd32(r9);
    (void)_cfg_sub_f(r3, r5, N, Z, C, V);
    if (Z) { r3 = (r0) + (0x2u); }
    r5 = (r5) + (0x1u);
    if (Z) { _cfg_wr32((sp + 0x8u), r3); }
L_003b7064:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x2u);
    if (!Z) { goto L_003b7028; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_003b70a0; }
    if (Z || (N != V)) { goto L_003b7298; }
    r12 = (r12) + (0xc000u);
    r12 = (r12) + (0x1580u);
    _cfg_wr32((sp + 0x28u), r12);
    r0 = _cfg_rd32(r12);
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    _cfg_wr32(r12, r0);
    if (N == V) { goto L_003b70d4; }
L_003b70a0:;
    r0 = _cfg_rd32((sp + 0x14u));
    r3 = 0x7eu;
    r2 = _cfg_rd16s((r0 + 0xau));
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd32((sp + 0x40u));
    r2 = (r2) + (r0);
    r0 = _cfg_rd32((sp + 0x3cu));
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((sp + 0x8u));
    sp = (sp) + (0x44u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    return __h18_call_002889f8(r0, r1, r2, r3);
L_003b70d4:;
    r7 = 0x1u;
    r8 = 0x0u;
    r10 = 0x5u;
L_003b70e0:;
    _cfg_logic_f((r4) & (((r7 >= 32u) ? 0u : (r11 << (r7 & 31u)))), N, Z);
    if (Z) { goto L_003b7108; }
    r0 = _cfg_rd32(r9);
    r1 = r5;
    r0 = (r0) + (0x1u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (Z) { r0 = (r8) + (0x1u); }
    r6 = (r6) + (0x1u);
    if (Z) { _cfg_wr32((sp + 0xcu), r0); }
L_003b7108:;
    r7 = (r7) + (0x1u);
    _cfg_logic_f((r4) & (((r7 >= 32u) ? 0u : (r11 << (r7 & 31u)))), N, Z);
    if (Z) { goto L_003b7134; }
    r0 = _cfg_rd32(r9);
    r1 = r5;
    r0 = (r0) + (0x1u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (Z) { r0 = (r8) + (0x2u); }
    r6 = (r6) + (0x1u);
    if (Z) { _cfg_wr32((sp + 0xcu), r0); }
L_003b7134:;
    r10 = _cfg_sub_f(r10, 0x1u, N, Z, C, V);
    r7 = (r7) + (0x1u);
    r8 = (r8) + (0x2u);
    if (!Z) { goto L_003b70e0; }
    r7 = 0x44ea00u;
    r0 = 0x3u;
    r6 = 0x0u;
    r1 = _cfg_rd32(r7);
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x30cu);
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_003b7188; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_003b7188:;
    _cfg_wr32(sp, r11);
    r0 = _cfg_rd32((sp + 0x14u));
    r12 = _cfg_rd32((sp + 0x40u));
    r1 = _cfg_rd16s((r0 + 0xau));
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r1) + (r12);
    r12 = _cfg_rd32((sp + 0x3cu));
    r3 = _cfg_rd16s((r2 + 0x2u));
    r2 = _cfg_rd16s(r2);
    r0 = (r0) + (r12);
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x28u));
    r1 = _cfg_rd32((sp + 0x14u));
    r3 = _cfg_rd32((sp + 0x3cu));
    r2 = _cfg_rd32((sp + 0x14u));
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd16s((r1 + 0x8u));
    r0 = (r0) - (0x14u);
    r2 = _cfg_rd16s((r2 + 0xau));
    r0 = (r0) - ((r0 << 2u));
    r4 = (r0) + (0xdu);
    r0 = (r0) + (r3);
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((sp + 0x40u));
    r3 = 0x7eu;
    r2 = (r2) + (r0);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_002889f8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    r3 = 0x7eu;
    r1 = _cfg_rd16s((r0 + 0x8u));
    r2 = _cfg_rd16s((r0 + 0xau));
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (r4);
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((sp + 0x40u));
    r2 = (r2) + (r0);
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_002889f8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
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
    if (Z) { goto L_003b726c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_003b726c:;
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (N != V) { goto L_003b7298; }
    r0 = _cfg_rd32(r9);
    r1 = r5;
    r0 = (r0) + (0x1u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    _cfg_wr32(r9, r1);
    r0 = _cfg_rd32((sp + 0x28u));
    _cfg_wr32(r0, r6);
L_003b7298:;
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

// DECOMP_FUNC(0x001c2100, 740)
// 182 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_001c2100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001c2100");
extern "C" u32 __h18_lift_001c2100(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r11 = r0;
    r0 = 0x446fe8u;
    sp -= 56u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    sp = (sp) - (0xcu);
    r1 = _cfg_rd32((r0 + 0x30u));
    r1 = _cfg_rd32((r1 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_001c23cc; }
    r9 = 0x3f666666u;
    s[28] = 0x3e800000u;
    r7 = 0x4u;
    r8 = 0x1u;
    r6 = 0x0u;
    r10 = 0x2u;
L_001c2140:;
    r0 = 0x446fe8u;
    r12 = (r5) + ((r5 << 1u));
    { u32 _a = (r0 + 0x10u); u32 _wb = (r0 + 0x10u); r3 = _cfg_rd32(_a); r0 = _wb; }
    r1 = _cfg_rd32((r0 + 0x20u));
    r2 = _cfg_rd32((r0 + 0x14u));
    r3 = ((r3 << 3u)) - (r3);
    r0 = _cfg_rd32((r1 + 0x28u));
    r3 = (r3) + ((r3 << 1u));
    r4 = (r2) + ((r3 << 3u));
    { u32 _a = (r0 + (r12 << 3u)); u32 _wb = (r0 + (r12 << 3u)); r2 = _cfg_rd32(_a); r0 = _wb; }
    r3 = _cfg_rd32(r1);
    r1 = _cfg_rd32((r1 + 0x8u));
    r2 = (r3) + ((r2 << 4u));
    { u32 _b = r2;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r2 = _cfg_rd32((r0 + 0x4u));
    r2 = (r3) + ((r2 << 4u));
    { u32 _b = r2;
    s[25] = _cfg_rd32(_b + 0u);
    s[26] = _cfg_rd32(_b + 4u);
    s[27] = _cfg_rd32(_b + 8u);
    }
    r2 = _cfg_rd32((r0 + 0x8u));
    r2 = (r3) + ((r2 << 4u));
    { u32 _b = r2;
    s[22] = _cfg_rd32(_b + 0u);
    s[23] = _cfg_rd32(_b + 4u);
    s[24] = _cfg_rd32(_b + 8u);
    }
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((r0 + 0x10u));
    r2 = (r3) + ((r2 << 4u));
    r0 = (r1) + ((r0 << 4u));
    { u32 _b = r2;
    s[19] = _cfg_rd32(_b + 0u);
    s[20] = _cfg_rd32(_b + 4u);
    s[21] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0xcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = (r4) + (0x5cu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    s[1] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[26]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[18])));
    s[2] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[27]));
    s[3] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[23]));
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[25]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[24]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[22]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[21]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[19]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[20]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[28]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[28]));
    _cfg_wr32((r4 + 0x8cu), s[1]);
    _cfg_wr32((r4 + 0x90u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[28]));
    _cfg_wr32((r4 + 0x94u), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    r0 = (r4) + (0x80u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[19]);
    _cfg_wr32(_b + 4u, s[20]);
    _cfg_wr32(_b + 8u, s[21]);
    }
    r0 = (r4) + (0x74u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[22]);
    _cfg_wr32(_b + 4u, s[23]);
    _cfg_wr32(_b + 8u, s[24]);
    }
    r0 = (r4) + (0x68u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[25]);
    _cfg_wr32(_b + 4u, s[26]);
    _cfg_wr32(_b + 8u, s[27]);
    }
    _cfg_wr8((r4 + 0x5u), r7);
    _cfg_wr32(r4, r11);
    _cfg_wr16((r4 + 0x6u), r6);
    _cfg_wr8((r4 + 0x8u), r8);
    _cfg_wr8((r4 + 0x9u), r6);
    s[0] = _cfg_rd32((r4 + 0x10u));
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    r0 = s[0];
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (N == V) { goto L_001c23b4; }
    s[1] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_rd32((r4 + 0x14u));
    r1 = sp;
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[11] = s[21];
    s[10] = s[20];
    s[9] = s[19];
    s[8] = s[24];
    s[7] = s[23];
    s[6] = s[22];
    s[5] = s[27];
    s[4] = s[26];
    s[3] = s[25];
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    if (N == V) { _cfg_wr8((r4 + 0x4u), r6); }
    if (N != V) { _cfg_wr8((r4 + 0x4u), r10); }
    r0 = _cfg_rd8s((r4 + 0x4u));
    r0 = __h18_call_0026ea7c(r0, r1, r2, r3);
    s[8] = s[27];
    s[7] = s[26];
    s[6] = s[25];
    s[5] = s[18];
    s[4] = s[17];
    s[3] = s[16];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x4cu);
    r0 = _cfg_rd8s((r4 + 0x4u));
    r2 = (r4) + (0x1cu);
    r1 = 0x0u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[8] = s[24];
    s[7] = s[23];
    s[6] = s[22];
    s[5] = s[27];
    s[4] = s[26];
    s[3] = s[25];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x50u);
    r0 = _cfg_rd8s((r4 + 0x4u));
    r2 = (r4) + (0x28u);
    r1 = 0x1u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[8] = s[21];
    s[7] = s[20];
    s[6] = s[19];
    s[5] = s[24];
    s[4] = s[23];
    s[3] = s[22];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x54u);
    r0 = _cfg_rd8s((r4 + 0x4u));
    r2 = (r4) + (0x34u);
    r1 = 0x2u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[8] = s[18];
    s[7] = s[17];
    s[6] = s[16];
    s[5] = s[21];
    s[4] = s[20];
    s[3] = s[19];
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x58u);
    r0 = _cfg_rd8s((r4 + 0x4u));
    r2 = (r4) + (0x40u);
    r1 = 0x2u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[11] = s[21];
    s[10] = s[20];
    s[9] = s[19];
    s[8] = s[24];
    s[7] = s[23];
    s[6] = s[22];
    s[5] = s[27];
    s[4] = s[26];
    s[3] = s[25];
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    r1 = _cfg_rd8s((r4 + 0x5u));
    r0 = _cfg_rd8s((r4 + 0x4u));
    r3 = (r4) + (0xa0u);
    r2 = (r4) + (0x98u);
    r0 = __h18_call_0026eb14(r0, r1, r2, r3);
    r0 = 0x446fe8u;
    r1 = _cfg_rd32((r0 + 0x10u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r0 + 0x10u), r1);
L_001c23b4:;
    r0 = 0x446fe8u;
    r5 = (r5) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x30u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_001c2140; }
L_001c23cc:;
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    sp += 56u;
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

// DECOMP_FUNC(0x002e3380, 740)
// 184 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_002e3380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002e3380");
extern "C" u32 __h18_lift_002e3380(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    sp = (sp) - (0x14u);
    r7 = r1;
    r10 = r2;
    r9 = r3;
    r5 = r6;
    if (N == V) { goto L_002e33b0; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r6 = r0;
    goto L_002e33c4;
L_002e33b0:;
    /* nop */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_002e3658; }
L_002e33c4:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r8 = 0x1u;
    if (!Z) { goto L_002e34d8; }
    r0 = _cfg_rd16((r7 + 0x60u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_002e33ec; }
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_002e34d8; }
    goto L_002e352c;
L_002e33ec:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002e34d8; }
    r0 = 0x63u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V);
    /* nop */
    if (C) { goto L_002e34d8; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e3448; }
    r1 = 0x0u;
    r0 = sp;
    r0 = __h18_call_002841a0(r0, r1, r2, r3);
    r0 = 0x5u;
    /* nop */
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002e34d8; }
L_002e3434:;
    r0 = 0x1u;
    r4 = 0x0u;
    r11 = sp;
    _cfg_wr32((sp + 0x10u), r0);
    goto L_002e3470;
L_002e3448:;
    r1 = sp;
    r0 = r5;
    r0 = __h18_call_00248744(r0, r1, r2, r3);
    r1 = 0x5u;
    r0 = r5;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002e34d8; }
    goto L_002e3434;
L_002e3470:;
    r0 = (r11) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002e3494; }
    r0 = _cfg_rd32((r0 + 0x38u));
    _cfg_logic_f((r0) & (0x1000000u), N, Z);
    if (!Z) { goto L_002e34d8; }
L_002e3494:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002e3470; }
    r0 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e34d8; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e34c8; }
    r0 = 0x5u;
    r0 = __h18_call_0033424c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002e34d4;
L_002e34c8:;
    r1 = 0x5u;
    r0 = r5;
    r0 = __h18_call_0026e88c(r0, r1, r2, r3);
L_002e34d4:;
    r8 = 0x0u;
L_002e34d8:;
    r0 = _cfg_rd16((r7 + 0x74u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e361c; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e3500; }
    r0 = _cfg_rd8((r6 + 0x76u));
    r0 = __h18_call_002961cc(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x30u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_002e3520; }
L_002e3500:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e361c; }
    r1 = _cfg_rd8((r5 + 0x48u));
    r0 = _cfg_rd16((r5 + 0x46u));
    r0 = __h18_call_00295f04(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x30u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002e361c; }
L_002e3520:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e3560; }
    goto L_002e3618;
L_002e352c:;
    r0 = 0x63u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V);
    /* nop */
    if (C) { goto L_002e34d8; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16s((r6 + 0x2cu)); }
    if (Z) { r0 = _cfg_rd16s((r5 + 0x2cu)); }
    r0 = (r0) + ((r0 >> 31u));
    r0 = _cfg_asr32(r0, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
    if (!Z) { _cfg_wr16((r6 + 0x2cu), r0); }
    if (Z) { _cfg_wr16((r5 + 0x2cu), r0); }
    goto L_002e34d4;
L_002e3560:;
    r4 = 0x51eb851fu;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e35bc; }
    r0 = _cfg_rd8((r6 + 0x76u));
    r0 = __h18_call_002961cc(r0, r1, r2, r3);
    r2 = _cfg_rd16((r7 + 0x74u));
    r1 = _cfg_rd32((r6 + 0x30u));
    r0 = (r2) * (r0);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r4)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r2, (_cfg_asr32(r0, 5u)) >= 32u ? 31u : (_cfg_asr32(r0, 5u)));
    r0 = (r2) - (_cfg_asr32(r0, 31u));
    r0 = (r0) + (r1);
    _cfg_wr32((r6 + 0x30u), r0);
    r0 = _cfg_rd8((r6 + 0x76u));
    r0 = __h18_call_002961cc(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x30u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (C) { goto L_002e3618; }
    r0 = _cfg_rd8((r6 + 0x76u));
    r0 = __h18_call_002961cc(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x30u), r0);
    /* nop */
    goto L_002e3618;
L_002e35bc:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002e3618; }
    r1 = _cfg_rd8((r5 + 0x48u));
    r0 = _cfg_rd16((r5 + 0x46u));
    r0 = __h18_call_00295f04(r0, r1, r2, r3);
    r1 = _cfg_rd16((r7 + 0x74u));
    r0 = (r1) * (r0);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r4)) * static_cast<s64>(static_cast<s32>(r0))); r0 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r0 = _cfg_rd32((r5 + 0x30u));
    r2 = _cfg_asr32(r2, (_cfg_asr32(r1, 5u)) >= 32u ? 31u : (_cfg_asr32(r1, 5u)));
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    r0 = (r0) + (r1);
    _cfg_wr32((r5 + 0x30u), r0);
    r1 = _cfg_rd8((r5 + 0x48u));
    r0 = _cfg_rd16((r5 + 0x46u));
    r0 = __h18_call_00295f04(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x30u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C || Z) { goto L_002e3618; }
    r1 = _cfg_rd8((r5 + 0x48u));
    r0 = _cfg_rd16((r5 + 0x46u));
    r0 = __h18_call_00295f04(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x30u), r0);
L_002e3618:;
    r8 = 0x0u;
L_002e361c:;
    r0 = _cfg_rd16((r7 + 0x76u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002e364c; }
    r0 = __h18_call_00295f90(r0, r1, r2, r3);
    r1 = (r0) - (0x2700u);
    r1 = _cfg_sub_f(r1, 0xfu, N, Z, C, V);
    if (Z) { goto L_002e364c; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16((r7 + 0x76u)); }
    if (Z) { r0 = __h18_call_0026e8a0(r0, r1, r2, r3); }
    r8 = 0x0u;
L_002e364c:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = r8; }
L_002e3658:;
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

// DECOMP_FUNC(0x00349778, 740)
// 184 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_00349778(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00349778");
extern "C" u32 __h18_lift_00349778(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[432];
    _cfg_zero_sp(sp_buf, 432u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 432));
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
    sp = (sp) - (0x12cu);
    r8 = (sp) + (0x154u);
    r12 = _cfg_rd32((sp + 0x150u));
    { u32 _b = r8;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r6 = _cfg_rd32(_b + 8u);
    r7 = _cfg_rd32(_b + 12u);
    }
    r8 = (r3) | (r12);
    _cfg_logic_f((r8) & (0x3u), N, Z);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_00349a50; }
    r8 = (sp) + (0x100u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r8 = (sp) + (0x118u);
    r1 = (r3 >> 3u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r8 = (sp) + (0x10cu);
    _cfg_wr32((sp + 0x108u), r1);
    r1 = (r12 >> 3u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r5);
    }
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x124u), r0);
    _cfg_wr32((sp + 0x120u), r1);
    if (Z) { goto L_00349838; }
    r2 = (r2) - (0x1400u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (sp) + (0x100u);
    if (!Z) { goto L_00349838; }
    r2 = _cfg_rd32((sp + 0x100u));
    r1 = 0x472990u;
    r3 = (r2) - (0x6700u);
    r3 = _cfg_sub_f(r3, 0x52u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32(r1); }
    if (Z) { goto L_00349834; }
    r3 = (r2) - (0x6400u);
    r3 = _cfg_sub_f(r3, 0x354u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r1 + 0x4u)); }
    if (Z) { goto L_00349834; }
    r3 = (r2) - (0x6400u);
    r3 = _cfg_sub_f(r3, 0x358u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd32((r1 + 0x8u)); }
    if (Z) { goto L_00349834; }
    r3 = (r2) - (0x6700u);
    r3 = _cfg_sub_f(r3, 0x56u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r1 + 0xcu)); }
    if (Z) { goto L_00349838; }
L_00349834:;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00349838:;
    r0 = _cfg_rd32((sp + 0x10cu));
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00349a4c; }
L_00349848:;
    r0 = _cfg_rd32((sp + 0x108u));
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00349a3c; }
L_00349858:;
    r4 = r9 + (r10 * r0);
    r1 = r0;
    r5 = sp;
    r0 = r4;
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    r2 = (sp) + (0x100u);
    r6 = r0;
    r8 = r1;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0023b538(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((sp + 0x124u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0034995c; }
    r0 = _cfg_rd32((sp + 0x108u));
    r2 = (r8) * (r7);
    r1 = _cfg_rd32((sp + 0x110u));
    r0 = (r0) * (r6);
    r8 = (r7 << 3u);
    r4 = 0x0u;
    r11 = (r8 >> 3u);
    r3 = (r0 << 6u);
    r0 = (r2 << 3u);
    r2 = (r3) * (r7);
    r2 = (r2 >> 3u);
    r0 = (r2) + ((r0 >> 3u));
    r6 = (r0) + (r1);
L_003498c4:;
    r2 = r11;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x118u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    r5 = (r5) + ((r8 >> 3u));
    r0 = (r0) * (r7);
    r6 = (r6) + ((r0 >> 3u));
    if (N != V) { goto L_003498c4; }
L_003498f0:;
    r0 = _cfg_rd32((sp + 0x108u));
    r7 = sp;
    r6 = (sp) + (0x100u);
    r1 = r0;
    r5 = r9 + (r10 * r0);
    r0 = r5;
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    r4 = r0;
    r8 = r1;
    { u32 _b = r6;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_0023b538(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x124u));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    r1 = _cfg_rd32((sp + 0x120u));
    if (Z) { goto L_00349988; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00349a0c; }
    r5 = (sp) + (0x108u);
    r2 = _cfg_rd32((sp + 0x114u));
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r3 = (r3) - (r4);
    r3 = (r3) - (0x1u);
    r1 = r8 + (r3 * r1);
    r0 = (r1) * (r0);
    r0 = (r0 << 6u);
    r1 = (r2) + ((r0 >> 3u));
    goto L_00349a1c;
L_0034995c:;
    r1 = (r4) * (r7);
    r0 = _cfg_rd32((sp + 0x110u));
    r1 = (r1 << 6u);
    r1 = (r0) + ((r1 >> 3u));
    r0 = (r7 << 6u);
    r2 = (r0 >> 3u);
    r0 = r5;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003498f0;
L_00349988:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003499c8; }
    r5 = (sp) + (0x108u);
    r12 = (r8) * (r0);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = _cfg_rd32((sp + 0x114u));
    r2 = (r2) - (r4);
    r4 = (r2) - (0x1u);
    r2 = (r12 << 3u);
    r1 = (r4) * (r1);
    r1 = (r1 << 6u);
    r0 = (r1) * (r0);
    r0 = (r0 >> 3u);
    r0 = (r0) + ((r2 >> 3u));
    r1 = (r0) + (r3);
    goto L_003499f0;
L_003499c8:;
    r1 = _cfg_rd32((sp + 0x108u));
    r3 = (r8) * (r0);
    r2 = _cfg_rd32((sp + 0x114u));
    r1 = (r1) * (r4);
    r3 = (r3 << 3u);
    r1 = (r1 << 6u);
    r0 = (r1) * (r0);
    r0 = (r0 >> 3u);
    r0 = (r0) + ((r3 >> 3u));
    r1 = (r0) + (r2);
L_003499f0:;
    r3 = r6;
    r2 = 0x8u;
    r0 = r7;
    r0 = __h18_call_0023b3bc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00349a2c;
L_00349a0c:;
    r1 = (r5) * (r0);
    r0 = _cfg_rd32((sp + 0x114u));
    r1 = (r1 << 6u);
    r1 = (r0) + ((r1 >> 3u));
L_00349a1c:;
    r3 = r6;
    r2 = 0x8u;
    r0 = r7;
    r0 = __h18_call_0023b260(r0, r1, r2, r3);
L_00349a2c:;
    r0 = _cfg_rd32((sp + 0x108u));
    r9 = (r9) + (0x1u);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00349858; }
L_00349a3c:;
    r0 = _cfg_rd32((sp + 0x10cu));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00349848; }
L_00349a4c:;
    r0 = 0x1u;
L_00349a50:;
    sp = (sp) + (0x12cu);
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

// DECOMP_FUNC(0x0013e270, 744)
// 181 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_0013e270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0013e270");
extern "C" u32 __h18_lift_0013e270(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = (r1) + (0x20u);
    r7 = (r0) + (0x30u);
    r4 = 0x0u;
    r5 = r4;
    { u32 _b = r2;
    r3 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    s[2] = 0x4222f983u;
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r12);
    }
    r3 = (r1) + (0x2cu);
    s[3] = _cfg_rd32((r1 + 0x34u));
    { u32 _b = r3;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r3 = 0x47800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[3] = 0x0u;
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    _cfg_vcmp_f(s[1], s[3], N, Z, C, V);
    if (!C) { r7 = 0x1u; }
    if (C) { r7 = 0x0u; }
    r12 = s[0];
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[3], N, Z, C, V);
    if (!C) { r9 = 0x1u; }
    if (C) { r9 = 0x0u; }
    /* vmrs apsr_nzcv, fpscr */
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[2])));
    s[3] = 0x47800000u;
    if (!C) { r10 = 0x1u; }
    if (C) { r10 = 0x0u; }
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (N != V) { goto L_0013e30c; }
L_0013e2fc:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    lr = s[0];
    (void)_cfg_sub_f(lr, r3, N, Z, C, V);
    if (N == V) { goto L_0013e2fc; }
L_0013e30c:;
    r12 = s[1];
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (N != V) { goto L_0013e328; }
L_0013e318:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r11 = s[1];
    (void)_cfg_sub_f(r11, r3, N, Z, C, V);
    if (N == V) { goto L_0013e318; }
L_0013e328:;
    r12 = s[2];
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (N != V) { goto L_0013e344; }
L_0013e334:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r8 = s[2];
    (void)_cfg_sub_f(r8, r3, N, Z, C, V);
    if (N == V) { goto L_0013e334; }
L_0013e344:;
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r3 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r3 = ((r3) & 0xFFFFu);
    r12 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r12 = ((r12) & 0xFFFFu);
    r6 = s[3];
    s[3] = r3;
    r3 = (r3) & (0xffu);
    r6 = ((r6) & 0xFFFFu);
    r8 = (r6) & (0xffu);
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r12;
    r12 = (r12) & (0xffu);
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r6;
    r6 = 0x407fc0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[5]));
    r3 = (r6) + ((r3 << 4u));
    r12 = (r6) + ((r12 << 4u));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[6] = _cfg_rd32(r3);
    s[5] = _cfg_rd32((r3 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    r6 = (r6) + ((r8 << 4u));
    r3 = (r3) + (0x8u);
    s[4] = _cfg_rd32((r12 + 0x4u));
    s[7] = _cfg_rd32(r6);
    s[8] = _cfg_rd32((r6 + 0x4u));
    r6 = (r6) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32(r12);
    r12 = (r12) + (0x8u);
    { u32 _b = r3;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    }
    r3 = 0x0u;
    { u32 _b = r12;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[0]) * _cfg_f32(s[9])));
    { u32 _b = r6;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[0]) * _cfg_f32(s[10])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[1]) * _cfg_f32(s[12])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[2]) * _cfg_f32(s[13])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    if (!Z) { s[6] = _cfg_u32((-_cfg_f32(s[6]))); }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { s[7] = _cfg_u32((-_cfg_f32(s[7]))); }
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[8]));
    s[0] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[8]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[4]));
    s[10] = _cfg_u32((-_cfg_f32(s[3])));
    s[9] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[7]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[7]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[4]));
    _cfg_wr32((r0 + 0x20u), s[10]);
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    s[10] = s[9];
    _cfg_wr32((r0 + 0x10u), s[7]);
    _cfg_wr32((r0 + 0x24u), s[6]);
    _cfg_wr32((r0 + 0x28u), s[4]);
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[9]) * _cfg_f32(s[3])));
    s[9] = s[2];
    s[9] = _cfg_u32((-_cfg_f32(s[9])) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32((-_cfg_f32(s[0])) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[1]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[8]);
    _cfg_wr32(_b + 4u, s[9]);
    _cfg_wr32(_b + 8u, s[10]);
    }
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32((r0 + 0x1cu), r3);
    _cfg_wr32((r0 + 0x2cu), r3);
    r3 = (r2) + (0x18u);
    r2 = _cfg_rd32((r2 + 0x20u));
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r6 = r0;
    _cfg_wr32((r0 + 0x2cu), r2);
    _cfg_wr32((r0 + 0xcu), r3);
    _cfg_wr32((r0 + 0x1cu), r12);
    r2 = _cfg_rd32((r0 + 0x3cu));
    r3 = 0x1u;
    r2 = (r2) | (0x800u);
    _cfg_wr32((r0 + 0x3cu), r2);
    r2 = _cfg_rd32((r1 + 0x4u));
    r2 = (r3) & ~(r2); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_0013e4b4; }
    r2 = _cfg_rd32((r0 + 0x3cu));
    r2 = (r2) | (0x20u);
    _cfg_wr32((r0 + 0x3cu), r2);
L_0013e4b4:;
    r2 = _cfg_rd32((r1 + 0x4u));
    r3 = 0x2u;
    r2 = (r3) & ~(r2); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_0013e4d4; }
    r2 = _cfg_rd32((r0 + 0x3cu));
    r4 = 0x1u;
    r2 = (r2) | (0x100u);
    _cfg_wr32((r0 + 0x3cu), r2);
L_0013e4d4:;
    r2 = _cfg_rd32((r1 + 0x4u));
    r3 = 0x4u;
    r2 = (r3) & ~(r2); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_0013e4f4; }
    r2 = _cfg_rd32((r0 + 0x3cu));
    r5 = 0x1u;
    r2 = (r2) | (0x80u);
    _cfg_wr32((r0 + 0x3cu), r2);
L_0013e4f4:;
    r2 = _cfg_rd32((r1 + 0x4u));
    r3 = 0x8u;
    r2 = (r3) & ~(r2); _cfg_logic_f(r2, N, Z);
    if (!Z) { goto L_0013e510; }
    r2 = _cfg_rd32((r0 + 0x3cu));
    r2 = (r2) | (0x200u);
    _cfg_wr32((r0 + 0x3cu), r2);
L_0013e510:;
    r1 = _cfg_rd32((r1 + 0x4u));
    r2 = 0x10u;
    r1 = (r2) & ~(r1); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0013e52c; }
    r1 = _cfg_rd32((r0 + 0x3cu));
    r1 = (r1) | (0x400u);
    _cfg_wr32((r0 + 0x3cu), r1);
L_0013e52c:;
    _cfg_logic_f((r4) & (r5), N, Z);
    if (Z) { goto L_0013e540; }
    r1 = _cfg_rd32((r0 + 0x3cu));
    r1 = (r1) | (0x40u);
    _cfg_wr32((r0 + 0x3cu), r1);
L_0013e540:;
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

// DECOMP_FUNC(0x00111c18, 748)
// 185 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_00111c18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00111c18");
extern "C" u32 __h18_lift_00111c18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = (r1) + (0x1000u);
    r4 = _cfg_rd32((r1 + 0x8u));
    r7 = 0x44e334u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111d84; }
    r9 = 0x30u;
    r10 = 0xe0u;
    r11 = 0x58u;
L_00111c3c:;
    r3 = _cfg_rd32(r4);
    r8 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r7); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00111c64; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111c64:;
    r3 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r7); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00111c88; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111c88:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00111d34; }
L_00111c98:;
    r1 = (r5) + ((r5 << 1u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r6 = ((r5 << 5u)) - (r1);
    r1 = (r9) + ((r6 << 3u));
    r3 = _cfg_rd32((r0 + r1));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r7); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00111ccc; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111ccc:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r10) + ((r6 << 3u));
    r3 = _cfg_rd32((r0 + r1));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r7); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00111cf8; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111cf8:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r11) + ((r6 << 3u));
    r3 = _cfg_rd32((r0 + r1));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r7); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00111d24; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111d24:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_00111c98; }
L_00111d34:;
    r3 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111d5c; }
    r12 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111d7c; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111d5c:;
    r12 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111d7c; }
    r3 = r4;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111d7c:;
    r4 = r8; _cfg_logic_f(r4, N, Z);
    if (!Z) { goto L_00111c3c; }
L_00111d84:;
    r10 = 0x4652acu;
    r5 = 0x0u;
L_00111d8c:;
    r0 = _cfg_rd32((r10 + 0x8u));
    r0 = (r0) + ((r5 << 2u));
    r3 = _cfg_rd32((r0 + 0x808u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111dc8; }
L_00111da0:;
    r12 = _cfg_rd32(r7);
    r4 = _cfg_rd32((r3 + 0x18u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111dc0; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111dc0:;
    r3 = r4; _cfg_logic_f(r3, N, Z);
    if (!Z) { goto L_00111da0; }
L_00111dc8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x200u, N, Z, C, V);
    if (!C) { goto L_00111d8c; }
    r8 = 0x0u;
L_00111dd8:;
    r0 = _cfg_rd32((r10 + 0x8u));
    r0 = (r0) + ((r8 << 2u));
    r5 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111ee4; }
L_00111dec:;
    r3 = _cfg_rd32((r5 + 0x2cu));
    r9 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r7); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00111e14; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111e14:;
    r3 = _cfg_rd32((r5 + 0x1c0u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r7); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00111e38; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111e38:;
    r3 = _cfg_rd32((r5 + 0x1cu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r7); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00111e5c; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111e5c:;
    r4 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111ebc; }
L_00111e68:;
    r3 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111e94; }
    r12 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111eb4; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111e94:;
    r12 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111eb4; }
    r3 = r4;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111eb4:;
    r4 = r6; _cfg_logic_f(r4, N, Z);
    if (!Z) { goto L_00111e68; }
L_00111ebc:;
    r12 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111edc; }
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00111edc:;
    r5 = r9; _cfg_logic_f(r5, N, Z);
    if (!Z) { goto L_00111dec; }
L_00111ee4:;
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, 0x200u, N, Z, C, V);
    if (!C) { goto L_00111dd8; }
    r0 = 0x0u;
    _cfg_wr32((r10 + 0x8u), r0);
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

// DECOMP_FUNC(0x003705a4, 748)
// 184 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_003705a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003705a4");
extern "C" u32 __h18_lift_003705a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r0;
    r10 = 0x0u;
    r0 = 0x4213f8u;
    _cfg_wr32(r8, r0);
    r4 = _cfg_rd32((r8 + 0x170u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003705ec; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x170u), r10);
L_003705ec:;
    r0 = 0x420e80u;
    _cfg_wr32(r8, r0);
    r9 = _cfg_rd32((r8 + 0x130u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037068c; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_00370650; }
L_00370610:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00370644; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00370644:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_00370610; }
L_00370650:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00370674; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00370674:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x130u), r10);
L_0037068c:;
    r3 = _cfg_rd32((r8 + 0xcu));
    r0 = 0x421510u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (0x18u); }
    _cfg_wr32(r8, r0);
    if (!Z) { { u32 _b = r1; r1 = _cfg_rd32(_b + 0u); r2 = _cfg_rd32(_b + 4u); } }
    if (Z) { goto L_0037073c; }
L_003706a8:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r1); }
    if (!Z) { (void)_cfg_sub_f(r12, r8, N, Z, C, V); }
    if (!Z) { r1 = (r1) + (0x4u); }
    if (!Z) { goto L_003706a8; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_00370720; }
    r1 = (r0) + (0x4u);
    r2 = (r2) - (r1);
    r12 = _cfg_asr32(r2, 2u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00370720; }
    r12 = (r2 << 29u); _cfg_logic_f(r12, N, Z);
    if (!N) { goto L_003706f4; }
    r12 = _cfg_rd32(r1);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
L_003706f4:;
    r2 = _cfg_asr32(r2, 3u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00370720; }
L_003706fc:;
    r12 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r12 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003706fc; }
L_00370720:;
    r1 = _cfg_rd32((r3 + 0x1cu));
    _cfg_wr32((r3 + 0x1cu), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r8 + 0xcu), r10); }
L_0037073c:;
    r9 = _cfg_rd32((r8 + 0x34u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_003707d4; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_00370798; }
L_00370758:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037078c; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0037078c:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_00370758; }
L_00370798:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003707bc; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003707bc:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x34u), r10);
L_003707d4:;
    { u32 _a = (r8 + 0x28u); u32 _wb = (r8 + 0x28u); r4 = _cfg_rd32(_a); r8 = _wb; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r8 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0037080c; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0037080c:;
    r0 = (r8) - (0x10u);
    r3 = 0x1u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = (r8) - (0x18u);
    r1 = r3;
    r12 = (r12) - (r0);
    r4 = (r3) + (_cfg_asr32(r12, 2u));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = (r3) + (_cfg_asr32(r12, 2u)); }
    if (Z || (N != V)) { goto L_00370850; }
L_00370834:;
    r3 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r3 + 0xcu), r10); }
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00370834; }
L_00370850:;
    r0 = _cfg_rd32((r2 + 0x8u));
    r4 = (r2) + (0x4u);
    _cfg_wr32((r2 + 0xcu), r0);
    r0 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0037087c; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0037087c:;
    r0 = (r4) - (0x14u);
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

// DECOMP_FUNC(0x003a9ad8, 764)
// 190 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_003a9ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a9ad8");
extern "C" u32 __h18_lift_003a9ad8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x400u);
    r5 = r0;
    sp = (sp) - (0xcu);
    r4 = (r4) + (0x1a8u);
    r0 = (r0) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 5u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = r5;
    r0 = __h18_call_00233488(r0, r1, r2, r3);
    r0 = (r5) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 5u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z) { goto L_003a9b38; }
    r2 = ((r0) & 0xFFFFu);
    r3 = 0x0u;
    r1 = 0x1u;
    r0 = r3;
    r0 = __h18_call_0029dcd4(r0, r1, r2, r3);
L_003a9b38:;
    /* nop/hint */
    r0 = __h18_call_00276550(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
    r4 = (r5) + (0x500u);
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd16s((r4 + 0xa8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a9b64; }
    r0 = __h18_call_00256750(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
L_003a9b64:;
    r6 = (r5) + (0xa600u);
    r0 = _cfg_rd16s((r6 + 0xbau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a9c84; }
    r0 = _cfg_rd8((r4 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r11 = (r5) + (0xa600u); }
    if (Z) { r4 = 0x0u; }
    if (Z) { r11 = (r11) + (0xbeu); }
    if (!Z) { goto L_003a9c84; }
L_003a9b8c:;
    r1 = (r4) + (0x1000u);
    r1 = (r1) + (0x23u);
    r0 = (r5) + (0xc8u);
    r0 = __h18_call_002bf6c8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0xcu));
    r7 = _cfg_rd16s((r0 + 0x8u));
    r8 = _cfg_rd16s((r0 + 0xau));
    r9 = _cfg_rd16s(r1);
    r10 = _cfg_rd16s((r1 + 0x2u));
    r1 = r8;
    r2 = r9;
    r3 = r10;
    r0 = r7;
    r0 = __h18_call_003c3044(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r3 = r10;
    r2 = r9;
    r1 = r8;
    r0 = r7;
    if (!Z) { _cfg_wr8(r11, r4); }
    r0 = __h18_call_003c3058(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a9c78; }
    _cfg_wr8(r11, r4);
    r0 = _cfg_rd16((r6 + 0xbcu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a9c58; }
    r0 = (r0) + (0x1u);
    r1 = _cfg_rd16s((r6 + 0xbau));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_wr16((r6 + 0xbcu), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (!Z && (N == V)) { goto L_003a9c1c; }
L_003a9c18:;
    _cfg_wr16((r6 + 0xbcu), r0);
L_003a9c1c:;
    r1 = _cfg_rd16s((r6 + 0xbcu));
    r0 = (r5) + (0xa400u);
    r0 = (r0) + (0x1b4u);
    r1 = (r5) + ((r1 << 1u));
    r1 = (r1) + (0xa500u);
    r2 = _cfg_rd32(r0);
    r1 = _cfg_rd16s((r1 + 0xbau));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_003a9c84; }
    _cfg_wr32(r0, r1);
    r0 = r5;
    r0 = __h18_call_003a8cc0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003a9c84;
L_003a9c58:;
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr16((r6 + 0xbcu), r0);
    if (N != V) { r0 = _cfg_rd16((r6 + 0xbau)); }
    if (N != V) { r0 = (r0) - (0x1u); }
    if (N == V) { goto L_003a9c1c; }
    goto L_003a9c18;
L_003a9c78:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_003a9b8c; }
L_003a9c84:;
    /* nop/hint */
    r0 = __h18_call_0026c8a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a9ce8; }
    r0 = 0x4u;
    r1 = 0x0u;
    { u32 _a = (r5 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = (r5) + (0xa500u);
    if (Z) { r1 = 0x1u; }
    if (!Z) { r1 = 0x5u; }
    _cfg_wr16((r0 + 0xb2u), r1);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r0 = (r5) + (0xdcu);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x590u));
    /* nop/hint */
    r0 = __h18_call_002339e8(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = (r5) + (0x400u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    r0 = (r0) + (0x15cu);
    return __h18_call_002339ac(r0, r1, r2, r3);
L_003a9ce8:;
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = 0x323232ffu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a9d38; }
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r1 = r4;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r5) + (0xdcu);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = 0x6u;
    r1 = 0x0u;
    { u32 _a = (r5 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_002329dc(r0, r1, r2, r3);
L_003a9d38:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a9dc8; }
    r1 = 0x0u;
    r0 = 0xcu;
    r0 = __h18_call_0029e63c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x4u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x5u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e48c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r0 = 0x3u;
    r1 = 0x0u;
    { u32 _a = (r5 + 0x14u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = r4;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_00232a48(r0, r1, r2, r3);
L_003a9dc8:;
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

// DECOMP_FUNC(0x0036800c, 768)
// 188 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_0036800c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036800c");
extern "C" u32 __h18_lift_0036800c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r1 = _cfg_rd32((r0 + 0x180u));
    r0 = 0x420f90u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r0);
    if (Z) { goto L_00368038; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00368038:;
    r1 = _cfg_rd32((r4 + 0x184u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00368054; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00368054:;
    r1 = 0x421ca0u;
    r0 = 0x420e80u;
    r8 = r4;
    _cfg_wr32((r4 + 0x15cu), r1);
    _cfg_wr32(r4, r0);
    r9 = _cfg_rd32((r4 + 0x130u));
    r10 = 0x0u;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00368104; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_003680c8; }
L_00368088:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003680bc; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003680bc:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_00368088; }
L_003680c8:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003680ec; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003680ec:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x130u), r10);
L_00368104:;
    r3 = _cfg_rd32((r8 + 0xcu));
    r0 = 0x421510u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (0x18u); }
    _cfg_wr32(r8, r0);
    if (!Z) { { u32 _b = r1; r1 = _cfg_rd32(_b + 0u); r2 = _cfg_rd32(_b + 4u); } }
    if (Z) { goto L_003681b4; }
L_00368120:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r1); }
    if (!Z) { (void)_cfg_sub_f(r12, r8, N, Z, C, V); }
    if (!Z) { r1 = (r1) + (0x4u); }
    if (!Z) { goto L_00368120; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_00368198; }
    r1 = (r0) + (0x4u);
    r12 = (r2) - (r1);
    r2 = _cfg_asr32(r12, 2u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00368198; }
    r2 = (r12 << 29u); _cfg_logic_f(r2, N, Z);
    if (!N) { goto L_0036816c; }
    r2 = _cfg_rd32(r1);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r2, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r2); r0 = (r0 + 0x4u); }
L_0036816c:;
    r2 = _cfg_asr32(r12, 3u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00368198; }
L_00368174:;
    r12 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r12 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00368174; }
L_00368198:;
    r1 = _cfg_rd32((r3 + 0x1cu));
    _cfg_wr32((r3 + 0x1cu), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r8 + 0xcu), r10); }
L_003681b4:;
    r9 = _cfg_rd32((r8 + 0x34u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036824c; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_00368210; }
L_003681d0:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00368204; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00368204:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_003681d0; }
L_00368210:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00368234; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00368234:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x34u), r10);
L_0036824c:;
    { u32 _a = (r8 + 0x28u); u32 _wb = (r8 + 0x28u); r4 = _cfg_rd32(_a); r8 = _wb; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r8 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00368284; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00368284:;
    r0 = (r8) - (0x10u);
    r12 = 0x1u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r1 = r12;
    r2 = (r8) - (0x18u);
    r3 = (r3) - (r0);
    r4 = (r12) + (_cfg_asr32(r3, 2u));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = (r12) + (_cfg_asr32(r3, 2u)); }
    if (Z || (N != V)) { goto L_003682c8; }
L_003682ac:;
    r3 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r3 + 0xcu), r10); }
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003682ac; }
L_003682c8:;
    r0 = _cfg_rd32((r2 + 0x8u));
    r4 = (r2) + (0x4u);
    _cfg_wr32((r2 + 0xcu), r0);
    r0 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003682f4; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003682f4:;
    r0 = (r4) - (0x14u);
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

// DECOMP_FUNC(0x003418fc, 776)
// 191 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_003418fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003418fc");
extern "C" u32 __h18_lift_003418fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r4 = r1;
    r6 = r0;
    r8 = r2;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00341bf4; }
    r0 = (r6) + ((r4 << 2u));
    _cfg_wr32((r6 + 0x4u), r4);
    r5 = _cfg_rd32((r0 + 0x56cu));
    r3 = (r6) + (0x1400u);
    r3 = (r3) + (0x204u);
    r7 = (r6) + (0x1400u);
    r0 = _cfg_rd32((r5 + 0x58u));
    r1 = _cfg_rd32((r5 + 0x68u));
    r2 = _cfg_rd32((r5 + 0x78u));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = r5;
    r0 = __h18_call_002a8948(r0, r1, r2, r3);
    r2 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r7 + 0x210u), r2);
    r7 = (r7 + 0x210u);
    _cfg_wr32((r7 + 0x4u), r1);
    _cfg_wr32((r7 + 0x8u), r0);
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002cba48(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = __h18_call_00244f20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r11 = 0x1u;
    if (N != V) { goto L_00341a44; }
    r0 = (r6) + ((r4 << 7u));
    r7 = (r0) + ((r8 << 2u));
    s[0] = 0x0u;
    r0 = _cfg_rd32((r7 + 0x5ecu));
    r8 = (r7) + (0x400u);
    r8 = (r8) + (0x1ecu);
    _cfg_wr32((r0 + 0x3cu), s[0]);
    _cfg_wr32((r0 + 0x38u), s[0]);
    _cfg_wr8((r0 + 0x58u), r11);
    r4 = _cfg_rd32((r7 + 0x5ecu));
    _cfg_wr32((r4 + 0x44u), s[0]);
    s[1] = _cfg_rd32((r4 + 0x38u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_003419e0; }
    r1 = _cfg_rd32((r4 + 0x4cu));
    s[2] = s[0];
    r0 = _cfg_rd32((r4 + 0x50u));
    s[1] = _cfg_rd32((r4 + 0x48u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x38u));
    _cfg_wr32((r4 + 0x38u), s[0]);
    _cfg_wr32((r4 + 0x3cu), r0);
    _cfg_wr8((r4 + 0x58u), r11);
L_003419e0:;
    r0 = _cfg_rd32((r7 + 0x5ecu));
    r1 = 0x15555cu;
    _cfg_wr32((r0 + 0x4cu), r1);
    _cfg_wr8((r0 + 0x58u), r11);
    r4 = _cfg_rd32(r8);
    r0 = r5;
    r1 = r4;
    r0 = __h18_call_00245478(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00341a44; }
    r0 = _cfg_rd32((r5 + 0x28u));
    r1 = 0x0u;
    r2 = r1;
    r3 = _cfg_rd32((r0 + 0x10u));
    r12 = _cfg_rd32((r0 + 0xcu));
    r3 = (r3) - (r12);
    (void)_cfg_sub_f(r1, _cfg_asr32(r3, 2u), N, Z, C, V);
    if (N == V) { goto L_00341a44; }
    r3 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00341a44; }
    r1 = r2 + (r1 * r3);
    r0 = _cfg_rd32((r0 + 0x1cu));
    _cfg_wr32((r0 + (r1 << 2u)), r4);
L_00341a44:;
    r0 = 0x0u;
    r0 = __h18_call_002a3494(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = r5;
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00341a7c; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00341ba4; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00341ba4; }
L_00341a7c:;
    r0 = _cfg_rd32((r5 + 0xcu));
    r7 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00341ba4; }
    r1 = (r4) + (0x1cu);
    r3 = _cfg_rd32((r4 + 0x18u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x1u;
    r3 = (r1) - (r3);
    r1 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, _cfg_asr32(r3, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_00341b80; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r8 = (((r1 << 1u)) >= 32u ? 0u : ((r8) << (((r1 << 1u)) & 31u))); }
    if (Z) { r8 = 0x1u; }
    r1 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, r8, N, Z, C, V);
    if (N == V) { goto L_00341b80; }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00341adc; }
    r0 = (r2) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_00341ae4; }
L_00341adc:;
    r0 = r9;
    goto L_00341b98;
L_00341ae4:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = (((r8 << 2u)) >= 32u ? 0u : ((r1) << (((r8 << 2u)) & 31u)));
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r9 = r0;
    r0 = (r4) + (0x18u);
    r10 = 0x0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r9; }
    if (Z) { goto L_00341b44; }
L_00341b18:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_00341b18; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) - (r1);
    r10 = _cfg_asr32(r10, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
L_00341b44:;
    r1 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00341b60; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00341b60:;
    r0 = (r9) + ((r10 << 2u));
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0x18u), r9);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r8);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = r11;
L_00341b80:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r1, r7); }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r1 = (r1) + (0x4u);
    _cfg_wr32((r4 + 0x1cu), r1);
L_00341b98:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { _cfg_wr32((r7 + 0xcu), r0); }
L_00341ba4:;
    r0 = 0x0u;
    r0 = __h18_call_00244f04(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0) + (0x30u);
    _cfg_wr32(sp, r0);
    r3 = (r4) + (0x2cu);
    r2 = (r4) + (0x34u);
    r1 = (r4) + (0x28u);
    r0 = r5;
    r0 = __h18_call_002a88dc(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x28u));
    s[1] = 0x42652ee0u;
    r0 = r6;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x28u), s[0]);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    r10 = _cfg_rd32(sp + 28u);
    r11 = _cfg_rd32(sp + 32u);
    lr = _cfg_rd32(sp + 36u);
    sp += 40u;
    return __h18_call_00341e24(r0, r1, r2, r3);
L_00341bf4:;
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

// DECOMP_FUNC(0x003a442c, 776)
// 191 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_003a442c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a442c");
extern "C" u32 __h18_lift_003a442c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x48u);
    r1 = 0x0u;
    r0 = _cfg_rd32((sp + 0x48u));
    r8 = (r0) + (0x9c00u);
    r0 = (r0) + (0x15c00u);
    r0 = (r0) + (0x11cu);
    r8 = (r8) + (0x11cu);
    _cfg_wr16(r0, r1);
    _cfg_wr32((r0 + 0x4u), r1);
    r1 = 0xc000u;
    r0 = r8;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x48u));
    r1 = _cfg_rd32((sp + 0x48u));
    r0 = _cfg_rd8((r0 + 0x14u));
    r1 = _cfg_rd32((r1 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x6u; }
    if (!Z) { r2 = 0x1u; }
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x2cu), r0);
    r0 = _cfg_rd32((sp + 0x48u));
    r7 = 0x3b7u;
    r9 = (r8) + (0xc000u);
    r0 = (r0) + (0x15000u);
    r0 = (r0) + (0xd20u);
    _cfg_wr32((sp + 0x30u), r0);
L_003a449c:;
    r0 = r7;
    r0 = __h18_call_0028ec74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a4638; }
    r0 = r7;
    r0 = __h18_call_0028fde0(r0, r1, r2, r3);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_003a4614; }
L_003a44c4:;
    r0 = r7;
    r0 = __h18_call_00256a50(r0, r1, r2, r3);
    r3 = 0x1u;
    r0 = r7;
    r1 = ((r3 << 16u)) - (r3);
    r2 = r1;
    r0 = __h18_call_003a63d0(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_003a4608; }
    r1 = (r7 << 16u);
    r12 = ((r5) & 0xFFFFu);
    r1 = (r1 >> 16u); _cfg_logic_f(r1, N, Z);
    r11 = 0x1u;
    if (Z) { goto L_003a4590; }
    r3 = _cfg_rd16(r9);
    r0 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a4550; }
L_003a4510:;
    r2 = (r0) + ((r0 << 1u));
    r2 = (r8) + ((r2 << 1u));
    r10 = _cfg_rd16(r2);
    (void)_cfg_sub_f(r10, r1, N, Z, C, V);
    if (Z) { r10 = _cfg_rd16((r2 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r10, r12, N, Z, C, V); }
    if (!Z) { goto L_003a4544; }
    r0 = (r0) + ((r0 << 1u));
    r0 = (r8) + ((r0 << 1u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r0 = (r0) + (r11);
    _cfg_wr16((r2 + 0x4u), r0);
    goto L_003a4590;
L_003a4544:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003a4510; }
L_003a4550:;
    r0 = (r3) + ((r3 << 1u));
    r0 = (r8) + ((r0 << 1u));
    _cfg_wr16(r0, r1);
    r0 = _cfg_rd16(r9);
    r0 = (r0) + ((r0 << 1u));
    r0 = (r8) + ((r0 << 1u));
    _cfg_wr16((r0 + 0x2u), r12);
    r0 = _cfg_rd16(r9);
    r0 = (r0) + ((r0 << 1u));
    r0 = (r8) + ((r0 << 1u));
    r1 = _cfg_rd16((r0 + 0x4u));
    r1 = (r1) + (r11);
    _cfg_wr16((r0 + 0x4u), r1);
    r0 = _cfg_rd16(r9);
    r1 = (r0) + (0x1u);
    _cfg_wr16(r9, r1);
L_003a4590:;
    r0 = r5;
    r0 = __h18_call_0022f34c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a4608; }
    r0 = _cfg_rd16((sp + 0x2u));
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = (r0 >> 10u);
    r0 = (r0 << 10u);
    _cfg_wr16((sp + 0x2u), r0);
    _cfg_wr16(sp, r5);
    r1 = _cfg_rd16(r1);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a45ec; }
    r1 = _cfg_rd32((sp + 0x2cu));
    r2 = (r0) | (0x2u);
    _cfg_wr16((sp + 0x2u), r2);
    r0 = 0x3fcu;
    r1 = _cfg_rd16(r1);
    r1 = (r0) & ((r1 << 2u));
    r0 = (r2) & ~(0x3fcu);
    r0 = (r0) | (r1);
    _cfg_wr16((sp + 0x2u), r0);
L_003a45ec:;
    r0 = sp;
    r0 = __h18_call_002466dc(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x30u));
    r1 = _cfg_rd32(r1);
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32(r0, r1);
L_003a4608:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_003a44c4; }
L_003a4614:;
    r0 = _cfg_rd16((sp + 0x2u));
    r2 = 0x0u;
    r1 = (0x0u) - (r6);
    r0 = (r0 >> 10u);
    r0 = (r0 << 10u);
    _cfg_wr16((sp + 0x2u), r0);
    r0 = sp;
    _cfg_wr16(sp, r7);
    r0 = __h18_call_0023088c(r0, r1, r2, r3);
L_003a4638:;
    r0 = 0x47eu;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (!C || Z) { goto L_003a449c; }
    r0 = _cfg_rd32((sp + 0x48u));
    r3 = 0x3a07e0u;
    r2 = 0x6u;
    r4 = (r0) + (0x10000u);
    r4 = (r4) + (0x5d00u);
    r0 = r8;
    r1 = _cfg_rd16((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x48u));
    r6 = 0x1u;
    _cfg_wr32(sp, r6);
    r0 = (r0) + (0x9c00u);
    r0 = (r0) + (0xa8u);
    _cfg_wr32((sp + 0x4u), r6);
    r2 = _cfg_rd16((r4 + 0x1cu));
    r3 = 0x0u;
    r1 = 0xau;
    r5 = r0;
    r0 = __h18_call_002338c4(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r5;
    r0 = r0;
    r0 = _cfg_rd32((sp + 0x48u));
    r1 = 0x1u;
    r0 = (r0) + (0x9c00u);
    r0 = (r0) + (0xb5u);
    _cfg_wr8(r0, r6);
    r0 = r5;
    r0 = __h18_call_002305c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x48u));
    r4 = (r0) + (0x800u);
    r0 = _cfg_rd32((r0 + 0x85cu));
    r4 = (r4) + (0x5cu);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x8u));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r3 = 0xau;
    r2 = 0x28u;
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd16(_a); r0 = _wb; }
    r1 = (r1) | (0x1000u);
    _cfg_wr16(r0, r1);
    r0 = _cfg_rd32((sp + 0x48u));
    r1 = (r0) + (0x380u);
    r0 = _cfg_rd32((r0 + 0x85cu));
    _cfg_wr32((r0 + 0x64u), r1);
    r0 = _cfg_rd32((sp + 0x48u));
    r1 = 0x2bu;
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x28u);
    r0 = __h18_call_00233804(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x48u));
    _cfg_wr8((r0 + 0x838u), r6);
    sp = (sp) + (0x4cu);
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

// DECOMP_FUNC(0x0023e180, 780)
// 189 ARM instructions through unconditional pop; 24 trailing data bytes.
extern "C" u32 __h18_lift_0023e180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023e180");
extern "C" u32 __h18_lift_0023e180(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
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
    r6 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[0]); _cfg_wr32(sp + 4u, s[1]);
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x3cu);
    s[20] = s[0];
    r0 = _cfg_rd32((r0 + 0x10u));
    r8 = _cfg_rd32((sp + 0x90u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023e464; }
    r0 = (r3) & (0xffu);
    s[0] = 0x3f800000u;
    r11 = (r3) & ~(0xffu);
    _cfg_wr32((sp + 0x30u), s[0]);
    _cfg_wr32((sp + 0x34u), s[0]);
    r2 = _cfg_rd32((r6 + 0x10u));
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd16((r2 + 0x6u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_0023e464; }
    r0 = _cfg_rd32((r6 + 0x1cu));
    r2 = 0x2u;
    r2 = (r2) + ((r1 << 2u));
    r1 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd16((r0 + r2));
    r5 = _cfg_rd16(r1);
    r1 = (r5) - (0x1u);
    r9 = (r0) + (r1);
    (void)_cfg_sub_f(r5, r9, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0023e464; }
    s[18] = 0x3f000000u;
    s[17] = 0x42c80000u;
    s[19] = 0x3c23d70au;
L_0023e204:;
    r0 = _cfg_rd32((r6 + 0x18u));
    r1 = (r5) + ((r5 << 2u));
    (void)_cfg_sub_f(r8, 0x1u, N, Z, C, V);
    r4 = (r0) + ((r1 << 3u));
    if (Z) { goto L_0023e224; }
    (void)_cfg_sub_f(r8, 0x2u, N, Z, C, V);
    if (Z) { goto L_0023e234; }
    goto L_0023e240;
L_0023e224:;
    r0 = _cfg_rd8((r4 + 0x25u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0023e458; }
    goto L_0023e240;
L_0023e234:;
    r0 = _cfg_rd8((r4 + 0x25u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023e458; }
L_0023e240:;
    r0 = _cfg_rd8((r4 + 0x23u));
    r2 = _cfg_rd8((r4 + 0x22u));
    r1 = 0x51eb851fu;
    s[1] = r0;
    r0 = _cfg_rd32((sp + 0x18u));
    s[0] = s[17];
    r0 = (r2) * (r0);
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r10 = (r11) | ((r0 >> 5u));
    r0 = _cfg_rd32(r4);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[1]) * _cfg_f32(s[18])));
    _cfg_wr32((sp + 0x20u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((sp + 0x24u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    _cfg_wr32((sp + 0x28u), r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((sp + 0x2cu), r0);
    r0 = _cfg_rd8((r4 + 0x26u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023e2b8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0023e2fc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0023e340; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0023e3d4; }
    goto L_0023e384;
L_0023e2b8:;
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x7u;
    r7 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r7 = (r7) + (0x1000u);
    r7 = (r7) + (0x2acu);
    r1 = _cfg_rd32(r7);
    r3 = (r7) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_0023e3d4; }
    goto L_0023e3c4;
L_0023e2fc:;
    r0 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r7 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r7 = (r7) + (0x1000u);
    r7 = (r7) + (0x2acu);
    r1 = _cfg_rd32(r7);
    r3 = (r7) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_0023e3d4; }
    goto L_0023e3c4;
L_0023e340:;
    r0 = 0x44ea00u;
    r2 = 0x2u;
    r1 = 0x1u;
    r7 = _cfg_rd32(r0);
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r7 = (r7) + (0x1000u);
    r7 = (r7) + (0x2acu);
    r1 = _cfg_rd32(r7);
    r3 = (r7) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_0023e3d4; }
    goto L_0023e3c4;
L_0023e384:;
    r0 = 0x44ea00u;
    r2 = 0x1u;
    r1 = 0x0u;
    r7 = _cfg_rd32(r0);
    r0 = 0x5u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r7 = (r7) + (0x1000u);
    r7 = (r7) + (0x2acu);
    r1 = _cfg_rd32(r7);
    r3 = (r7) + ((r1 << 2u));
    r1 = _cfg_rd32((r3 + 0x8u));
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_0023e3d4; }
L_0023e3c4:;
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r7 + 0x18u), r0);
L_0023e3d4:;
    r1 = _cfg_rd8((r4 + 0x24u));
    r0 = _cfg_rd32((r6 + 0x14u));
    r7 = 0x18u;
    r1 = (r7) + ((r1 << 5u));
    r1 = _cfg_rd32((r0 + r1));
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x27u));
    r1 = 0x0u;
    _cfg_wr32((sp + 0x8u), r1);
    r3 = (r0) & (0x2u);
    r0 = (r0) & (0x1u);
    r3 = (((r3 >> 1u)) >= 32u ? 0u : ((r3) >> (((r3 >> 1u)) & 31u)));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = (sp) + (0x30u);
    _cfg_wr32((sp + 0x14u), r3);
    _cfg_wr32((sp + 0xcu), r1);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r10);
    r0 = _cfg_rd16((r4 + 0x20u));
    r1 = _cfg_rd8((r4 + 0x24u));
    r2 = _cfg_rd32((r6 + 0x14u));
    s[0] = r0;
    s[2] = s[20];
    r1 = (r7) + ((r1 << 5u));
    s[1] = s[16];
    r0 = _cfg_rd32((r2 + r1));
    r1 = _cfg_rd32((sp + 0x64u));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    r3 = (r4) + (0x10u);
    r2 = (sp) + (0x20u);
    r0 = __h18_call_00191730(r0, r1, r2, r3);
L_0023e458:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r9, N, Z, C, V);
    if (Z || (N != V)) { goto L_0023e204; }
L_0023e464:;
    sp = (sp) + (0x3cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    sp = (sp) + (0x18u);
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

// DECOMP_FUNC(0x001066ac, 784)
// 195 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_001066ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001066ac");
extern "C" u32 __h18_lift_001066ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r0 = 0x1u;
    r4 = 0x4c5634u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001069b4; }
    r7 = 0x0u;
    r9 = (r4) + (0x0u);
    r11 = 0x1u;
    r8 = r7;
    r10 = (r4) + (0x100u);
    goto L_001066e4;
L_001066dc:;
    if (C) { r6 = 0x0u; }
    if (C) { goto L_001066ec; }
L_001066e4:;
    r0 = ((r7 << 4u)) - (r7);
    r6 = (r9) + ((r0 << 3u));
L_001066ec:;
    r0 = _cfg_rd8(r6);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00106970; }
    r0 = _cfg_rd32((r6 + 0x68u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00106868; }
    r0 = _cfg_rd8((r6 + 0x74u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r5 = 0x0u; }
    if (!Z) { goto L_00106720; }
    goto L_00106784;
L_00106718:;
    if (C) { r4 = 0x0u; }
    if (C) { goto L_00106728; }
L_00106720:;
    r0 = ((r5 << 4u)) - (r5);
    r4 = (r9) + ((r0 << 3u));
L_00106728:;
    r0 = _cfg_rd32((r4 + 0x48u));
    r0 = __h18_call_002c1a28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0010674c; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (!Z) { goto L_001067d4; }
    goto L_00106758;
L_0010674c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00106718; }
L_00106758:;
    r1 = 0x0u;
L_0010675c:;
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (!C) { r0 = ((r1 << 4u)) - (r1); }
    if (C) { r0 = 0x0u; }
    if (!C) { r0 = (r9) + ((r0 << 3u)); }
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00106814; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0010675c; }
L_00106784:;
    r0 = _cfg_rd32((r6 + 0x44u));
    r1 = _cfg_rd32((r6 + 0x4cu));
    r2 = 0x1u;
    r0 = __h18_call_0010c078(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x48u), r0);
    s[1] = _cfg_rd32((r6 + 0x58u));
    s[0] = _cfg_rd32((r6 + 0x5cu));
    r0 = __h18_call_0010dcc8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x50u));
    r1 = _cfg_rd8((r6 + 0x75u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    r0 = _cfg_rd32((r6 + 0x48u));
    if (Z) { goto L_0010683c; }
    r2 = 0x0u;
    r0 = __h18_call_0010b7f4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00106848;
L_001067cc:;
    if (C) { r5 = 0x0u; }
    if (C) { goto L_001067dc; }
L_001067d4:;
    r0 = ((r4 << 4u)) - (r4);
    r5 = (r9) + ((r0 << 3u));
L_001067dc:;
    r0 = _cfg_rd32((r5 + 0x48u));
    r0 = __h18_call_002c1a28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r5 + 0x50u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_00106804; }
    r0 = _cfg_rd32((r5 + 0x68u));
    r0 = (r0) | (0x4u);
    _cfg_wr32((r5 + 0x68u), r0);
    r5 = (r5 + 0x68u);
    _cfg_wr32((r5 + 0x8u), r8);
L_00106804:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001067cc; }
    goto L_00106784;
L_00106814:;
    r0 = _cfg_rd32((r6 + 0x44u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r1 = 0x78u;
    r0 = r6;
    _cfg_wr32((r6 + 0x44u), r8);
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x68u), r8);
    _cfg_wr8(r6, r8);
    goto L_00106970;
L_0010683c:;
    r1 = (((r1 >> 1u)) >= 32u ? 0u : ((r1) >> (((r1 >> 1u)) & 31u)));
    r2 = 0x0u;
    r0 = __h18_call_0010b7f4(r0, r1, r2, r3);
L_00106848:;
    r0 = _cfg_rd32((r6 + 0x44u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r6 + 0x68u));
    _cfg_wr32((r6 + 0x44u), r8);
    r0 = (r0) & ~(0x1u);
    r0 = (r0) | (0x2u);
    goto L_00106908;
L_00106868:;
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0010691c; }
    r0 = _cfg_rd8((r10 + 0xe6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0010688c; }
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001068a8; }
L_0010688c:;
    r0 = _cfg_rd32((r6 + 0x50u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_001068a8; }
    r0 = _cfg_rd32((r6 + 0x68u));
    r0 = (r0) | (0x4u);
    _cfg_wr32((r6 + 0x68u), r0);
    _cfg_wr32((r6 + 0x70u), r8);
L_001068a8:;
    r0 = _cfg_rd32((r6 + 0x68u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_001068d8; }
    r1 = 0x3u;
    _cfg_wr32((r6 + 0x70u), r1);
    r0 = _cfg_rd32((r6 + 0x48u));
    r0 = __h18_call_0010b8ac(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x68u));
    r0 = (r0) & ~(0x6u);
    r0 = (r0) | (0x8u);
    _cfg_wr32((r6 + 0x68u), r0);
    goto L_0010691c;
L_001068d8:;
    r0 = _cfg_rd32((r6 + 0x48u));
    r0 = __h18_call_002c1a28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00106910; }
    r0 = _cfg_rd32((r6 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00106910; }
    r0 = _cfg_rd32((r6 + 0x68u));
    _cfg_wr8((r6 + 0x76u), r11);
    r0 = (r0) & ~(0x6u);
    r0 = (r0) | (0x8u);
L_00106908:;
    _cfg_wr32((r6 + 0x68u), r0);
    goto L_0010691c;
L_00106910:;
    r0 = _cfg_rd32((r6 + 0x64u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r6 + 0x64u), r0);
L_0010691c:;
    r0 = _cfg_rd32((r6 + 0x68u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_00106970; }
    r0 = _cfg_rd32((r6 + 0x48u));
    r0 = __h18_call_002c1a28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00106970; }
    r0 = _cfg_rd8((r6 + 0x74u));
    r4 = _cfg_rd8s((r6 + 0x76u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    r0 = _cfg_rd32((r6 + 0x48u));
    if (!Z) { r4 = 0x0u; }
    r0 = __h18_call_0010c1f4(r0, r1, r2, r3);
    r1 = 0x78u;
    r0 = r6;
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r6 + 0x76u), r11); }
    _cfg_wr32((r6 + 0x68u), r8);
    _cfg_wr8(r6, r8);
L_00106970:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    if (N != V) { goto L_001066dc; }
    r0 = _cfg_rd8((r10 + 0xe6u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001069b4; }
    r1 = 0x2u;
    r0 = 0x9u;
    r0 = __h18_call_002c1830(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_001069b4; }
    r0 = 0x6u;
    r0 = __h18_call_002c17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { _cfg_wr8((r9 + 0x1e6u), r0); }
L_001069b4:;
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

// DECOMP_FUNC(0x0015c000, 784)
// 192 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_0015c000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015c000");
extern "C" u32 __h18_lift_0015c000(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r2;
    s[0] = 0x3f800000u;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0x8u);
    s[16] = 0x0u;
    s[1] = _cfg_rd32((r0 + 0x44u));
    s[20] = s[16];
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[20] = s[0]; }
    if (!Z && (N == V)) { goto L_0015c040; }
    _cfg_vcmp_f(s[1], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { s[20] = s[1]; }
L_0015c040:;
    s[21] = _cfg_rd32((r4 + 0x48u));
    r0 = s[21];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[21] = s[0]; }
    if (!Z && (N == V)) { goto L_0015c060; }
    _cfg_vcmp_f(s[21], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { s[21] = s[16]; }
L_0015c060:;
    s[22] = _cfg_rd32((r4 + 0x4cu));
    r0 = s[22];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[22] = s[0]; }
    if (!Z && (N == V)) { goto L_0015c080; }
    _cfg_vcmp_f(s[22], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { s[22] = s[16]; }
L_0015c080:;
    r0 = 0x0u;
    _cfg_wr8(sp, r0);
    _cfg_wr8((sp + 0x1u), r0);
    _cfg_wr8((sp + 0x2u), r0);
    s[19] = s[16];
    s[18] = s[16];
    s[17] = s[16];
    _cfg_wr8((sp + 0x3u), r0);
    r2 = _cfg_rd8((r4 + 0x2du));
    r3 = 0x2u;
    r0 = 0x1u;
    (void)_cfg_sub_f(r2, 0x9u, N, Z, C, V);
    if (!C) { switch (r2) { case 0u: goto L_0015c128; case 1u: goto L_0015c114; case 2u: goto L_0015c0dc; case 3u: goto L_0015c0e8; case 4u: goto L_0015c0f0; case 5u: goto L_0015c0f8; case 6u: goto L_0015c108; case 7u: goto L_0015c110; case 8u: goto L_0015c11c; default: break; } }
    goto L_0015c128;
L_0015c0dc:;
    _cfg_wr8((sp + 0x1u), r0);
    _cfg_wr8((sp + 0x2u), r0);
    goto L_0015c128;
L_0015c0e8:;
    _cfg_wr8(sp, r0);
    goto L_0015c128;
L_0015c0f0:;
    _cfg_wr8(sp, r0);
    goto L_0015c114;
L_0015c0f8:;
    _cfg_wr8(sp, r0);
    _cfg_wr8((sp + 0x1u), r0);
    _cfg_wr8((sp + 0x2u), r0);
    goto L_0015c128;
L_0015c108:;
    _cfg_wr8(sp, r3);
    goto L_0015c128;
L_0015c110:;
    _cfg_wr8(sp, r3);
L_0015c114:;
    _cfg_wr8((sp + 0x1u), r0);
    goto L_0015c128;
L_0015c11c:;
    _cfg_wr8(sp, r3);
    _cfg_wr8((sp + 0x1u), r0);
    _cfg_wr8((sp + 0x2u), r0);
L_0015c128:;
    r0 = _cfg_rd8((r4 + 0x23u));
    r7 = 0x4119ecu;
    _cfg_wr8((sp + 0x3u), r0);
    r0 = 0x4ea168u;
    r6 = _cfg_rd8((r0 + 0x1u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015c154; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V); }
    if (Z) { goto L_0015c16c; }
    goto L_0015c21c;
L_0015c154:;
    r0 = sp;
    s[0] = _cfg_rd32(r7);
    r0 = __h18_call_002a1884(r0, r1, r2, r3);
    s[16] = s[0];
    s[17] = s[0];
    goto L_0015c230;
L_0015c16c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015c184; }
    r2 = _cfg_rd8((r4 + 0x2cu));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (Z) { goto L_0015c194; }
L_0015c184:;
    s[16] = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0015c1f4; }
    goto L_0015c1e0;
L_0015c194:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = sp;
    if (Z) { goto L_0015c1ac; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0015c21c; }
    goto L_0015c1c0;
L_0015c1ac:;
    s[0] = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_002a1884(r0, r1, r2, r3);
    s[17] = s[0];
    /* nop/hint */
    goto L_0015c21c;
L_0015c1c0:;
    s[0] = _cfg_rd32((r4 + 0x30u));
    s[1] = _cfg_rd32(r7);
    s[17] = s[16];
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    r0 = __h18_call_002a1884(r0, r1, r2, r3);
    s[16] = s[0];
    /* nop/hint */
    goto L_0015c21c;
L_0015c1e0:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { s[16] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[0])); }
    if (Z) { goto L_0015c1f4; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[0])); }
L_0015c1f4:;
    r8 = sp;
    r0 = r8;
    s[0] = s[16];
    r0 = __h18_call_002a1884(r0, r1, r2, r3);
    s[17] = s[0];
    s[0] = _cfg_rd32(r7);
    r0 = r8;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[16]));
    r0 = __h18_call_002a1884(r0, r1, r2, r3);
    s[16] = s[0];
L_0015c21c:;
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z) { goto L_0015c230; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0015c288; }
    goto L_0015c25c;
L_0015c230:;
    r4 = sp;
    r0 = r4;
    s[0] = _cfg_rd32((r7 + 0x4u));
    r0 = __h18_call_002a17fc(r0, r1, r2, r3);
    s[18] = s[0];
    r0 = r4;
    s[0] = _cfg_rd32((r7 + 0x8u));
    r0 = __h18_call_002a17fc(r0, r1, r2, r3);
    s[19] = s[0];
    /* nop/hint */
    goto L_0015c288;
L_0015c25c:;
    r6 = sp;
    s[0] = _cfg_rd32((r4 + 0x34u));
    r0 = r6;
    r0 = __h18_call_002a17fc(r0, r1, r2, r3);
    s[18] = s[0];
    s[0] = _cfg_rd32((r4 + 0x34u));
    s[1] = _cfg_rd32((r7 + 0x8u));
    r0 = r6;
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    r0 = __h18_call_002a17fc(r0, r1, r2, r3);
    s[19] = s[0];
L_0015c288:;
    s[1] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[17]));
    s[2] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[16]));
    r0 = (r5) + (0x20u);
    s[0] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[16]));
    s[3] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[17]));
    s[4] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    s[5] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[1]));
    s[6] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[20]));
    s[7] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[22]) * _cfg_f32(s[1]));
    s[9] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[11] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[22]) * _cfg_f32(s[0]));
    s[8] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[20]));
    s[10] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[22]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[22]) * _cfg_f32(s[2]));
    _cfg_wr32(r5, s[4]);
    _cfg_wr32((r5 + 0x10u), s[5]);
    _cfg_wr32((r5 + 0x4u), s[6]);
    _cfg_wr32((r5 + 0x14u), s[7]);
    _cfg_wr32((r5 + 0x2cu), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r0 = (r5) + (0x8u);
    r5 = (r5) + (0x18u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[8]);
    _cfg_wr32(_b + 4u, s[9]);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, s[10]);
    _cfg_wr32(_b + 4u, s[11]);
    }
    sp = (sp) + (0x8u);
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
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023eec0, 784)
// 188 ARM instructions through unconditional pop; 32 trailing data bytes.
extern "C" u32 __h18_lift_0023eec0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023eec0");
extern "C" u32 __h18_lift_0023eec0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x0u;
    r6 = 0x12cu;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r0 = _cfg_rd32((r0 + 0x1cu));
    s[18] = 0x42700000u;
    s[17] = 0x3f800000u;
    s[16] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0023ef80; }
    _cfg_wr32((r4 + 0x28u), s[16]);
    s[0] = 0x3fc00000u;
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x34u), s[0]);
    _cfg_wr32((r4 + 0x38u), r6);
    _cfg_wr32((r4 + 0x24u), s[18]);
    _cfg_wr32((r4 + 0x2cu), s[17]);
    _cfg_wr32((r4 + 0x30u), s[17]);
    r0 = 0x2du;
    r0 = __h18_call_002c5b04(r0, r1, r2, r3);
    r5 = 0x1u;
L_0023ef18:;
    r1 = r5;
    r0 = 0x2du;
    r0 = __h18_call_002a6214(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (N != V) { goto L_0023ef18; }
    r1 = 0x0u;
    r3 = 0xf0u;
    r2 = 0x140u;
    r0 = r1;
    _cfg_wr32((r4 + 0x3cu), r7);
    r0 = __h18_call_0029e2f4(r0, r1, r2, r3);
    r5 = 0x1000051u;
    _cfg_wr32((r4 + 0x3cu), r0);
    r0 = r5;
    r0 = __h18_call_002876d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0023ef74; }
    r2 = 0x3cu;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002a0640(r0, r1, r2, r3);
L_0023ef74:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x1cu), r0);
L_0023ef80:;
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0023efc8; }
    r0 = __h18_call_002b9094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0023efb8; }
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0023efc8; }
L_0023efb8:;
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0x38u), r7);
    goto L_0023efd4;
L_0023efc8:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023f1a4; }
L_0023efd4:;
    s[0] = _cfg_rd32((r4 + 0x24u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[17]));
    _cfg_wr32((r4 + 0x24u), s[0]);
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C && !Z) { goto L_0023eff8; }
    _cfg_wr32((r4 + 0x24u), s[18]);
    r0 = (r4) + (0x28u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
L_0023eff8:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = 0x41f00000u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0023f01c; }
    s[0] = _cfg_rd32((r4 + 0x30u));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { r2 = (r4) + (0x30u); }
    if (!C || Z) { { u32 _b = r2; _cfg_wr32(_b + 0u, s[16]); _cfg_wr32(_b + 4u, s[17]); } }
L_0023f01c:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    s[0] = 0x3c888889u;
    s[16] = 0x3d088889u;
    if (Z || (N != V)) { goto L_0023f05c; }
    s[3] = _cfg_rd32((r4 + 0x28u));
    s[2] = _cfg_rd32((r4 + 0x2cu));
    s[1] = _cfg_rd32((r4 + 0x30u));
    s[4] = _cfg_rd32((r4 + 0x34u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[16]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x28u), s[3]);
    _cfg_wr32((r4 + 0x2cu), s[2]);
    _cfg_wr32((r4 + 0x30u), s[1]);
    _cfg_wr32((r4 + 0x34u), s[4]);
L_0023f05c:;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_0023f094; }
    s[2] = _cfg_rd32((r4 + 0x28u));
    s[1] = _cfg_rd32((r4 + 0x2cu));
    s[4] = _cfg_rd32((r4 + 0x30u));
    s[3] = _cfg_rd32((r4 + 0x34u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x28u), s[2]);
    _cfg_wr32((r4 + 0x2cu), s[1]);
    _cfg_wr32((r4 + 0x30u), s[4]);
    _cfg_wr32((r4 + 0x34u), s[0]);
L_0023f094:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0023f0b0; }
L_0023f0a0:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0023f118; }
    goto L_0023f144;
L_0023f0b0:;
    r1 = 0x6u;
    r0 = 0x2du;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0023f1a8; }
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0023f0e8; }
    r1 = 0x1eu;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
L_0023f0e8:;
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0023f1a4; }
    s[0] = _cfg_rd32((r4 + 0x20u));
    r0 = s[0];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (N != V) { s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16])); }
    if (N != V) { _cfg_wr32((r4 + 0x20u), s[0]); }
    if (N == V) { _cfg_wr32((r4 + 0x38u), r6); }
    goto L_0023f0a0;
L_0023f118:;
    r0 = _cfg_rd32((r4 + 0x38u));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r4 + 0x38u), r0);
    if (!N) { goto L_0023f1a4; }
    r0 = 0x3u;
    _cfg_wr32((r4 + 0x1cu), r0);
    r2 = 0xffu;
    r1 = 0x2du;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x38u), r6);
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
L_0023f144:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0023f1a4; }
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r5 = 0x1u; }
    if (!Z) { goto L_0023f1a4; }
L_0023f164:;
    r1 = r5;
    r0 = 0x2du;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (N != V) { goto L_0023f164; }
    r0 = 0x2du;
    r0 = __h18_call_002aea7c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002b9008(r0, r1, r2, r3);
    r0 = 0xfu;
    /* nop */
    r0 = __h18_call_0029c650(r0, r1, r2, r3);
    r0 = 0x9u;
    _cfg_wr32(r4, r0);
L_0023f1a4:;
    r0 = 0x0u;
L_0023f1a8:;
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

// DECOMP_FUNC(0x001c1de8, 792)
// 195 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_001c1de8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001c1de8");
extern "C" u32 __h18_lift_001c1de8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r9 = r0;
    r10 = 0x446fe8u;
    sp -= 56u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    sp = (sp) - (0x4u);
    r0 = _cfg_rd32((r10 + 0x30u));
    r0 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_001c20e8; }
    r7 = 0x3u;
    s[28] = 0x3eaaaaabu;
    s[29] = 0x0u;
    r8 = 0x1u;
    r6 = 0x0u;
    r11 = 0x2u;
    _cfg_wr32(sp, s[0]);
L_001c1e2c:;
    r2 = _cfg_rd32((r10 + 0x30u));
    r3 = _cfg_rd32((r10 + 0xcu));
    r0 = _cfg_rd32((r10 + 0x20u));
    r1 = (r5) + ((r5 << 1u));
    r12 = _cfg_rd32((r2 + 0x20u));
    r3 = ((r3 << 3u)) - (r3);
    r3 = (r3) + ((r3 << 1u));
    r1 = (r12) + ((r1 << 3u));
    r4 = (r0) + ((r3 << 3u));
    r0 = _cfg_rd32(r1);
    r3 = _cfg_rd32(r2);
    r2 = _cfg_rd32((r2 + 0x8u));
    r0 = (r3) + ((r0 << 4u));
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r1 + 0x4u));
    r0 = (r3) + ((r0 << 4u));
    { u32 _b = r0;
    s[22] = _cfg_rd32(_b + 0u);
    s[23] = _cfg_rd32(_b + 4u);
    s[24] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r1 + 0x10u));
    s[3] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[24]));
    r0 = (r3) + ((r0 << 4u));
    { u32 _b = r0;
    s[19] = _cfg_rd32(_b + 0u);
    s[20] = _cfg_rd32(_b + 4u);
    s[21] = _cfg_rd32(_b + 8u);
    }
    r0 = (r2) + ((r1 << 4u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0xcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = (r4) + (0x5cu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    s[1] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[23]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[18])));
    _cfg_wr32((r4 + 0x18u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[22]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[19]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[20]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[21]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[28]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[28]));
    _cfg_wr32((r4 + 0x8cu), s[2]);
    _cfg_wr32((r4 + 0x90u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[28]));
    _cfg_wr32((r4 + 0x94u), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    }
    r0 = (r4) + (0x74u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[19]);
    _cfg_wr32(_b + 4u, s[20]);
    _cfg_wr32(_b + 8u, s[21]);
    }
    r0 = (r4) + (0x68u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[22]);
    _cfg_wr32(_b + 4u, s[23]);
    _cfg_wr32(_b + 8u, s[24]);
    }
    _cfg_wr8((r4 + 0x5u), r7);
    _cfg_wr32(r4, r9);
    _cfg_wr16((r4 + 0x6u), r6);
    _cfg_wr8((r4 + 0x8u), r8);
    _cfg_wr8((r4 + 0x9u), r6);
    s[1] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_rd32((r4 + 0x14u));
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { _cfg_wr8((r4 + 0x4u), r6); }
    if (N != V) { _cfg_wr8((r4 + 0x4u), r11); }
    r0 = _cfg_rd8s((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001c1f3c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_001c1f70; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_001c1fa8; }
    goto L_001c1fdc;
L_001c1f3c:;
    s[0] = s[17];
    s[1] = s[23];
    s[25] = s[29];
    s[2] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = s[18];
    s[1] = s[24];
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = s[20];
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    s[0] = s[21];
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[26] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[28]));
    goto L_001c1fa0;
L_001c1f70:;
    s[0] = s[16];
    s[1] = s[22];
    s[2] = s[24];
    s[26] = s[29];
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = s[18];
    s[2] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    s[0] = s[19];
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[0] = s[21];
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    s[25] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[28]));
L_001c1fa0:;
    s[27] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[28]));
    goto L_001c1fdc;
L_001c1fa8:;
    s[0] = s[16];
    s[1] = s[22];
    s[27] = s[29];
    s[2] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = s[17];
    s[1] = s[23];
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = s[19];
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    s[0] = s[20];
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[25] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[28]));
    s[26] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[28]));
L_001c1fdc:;
    s[8] = s[24];
    s[7] = s[23];
    s[6] = s[22];
    s[5] = s[18];
    s[4] = s[17];
    s[3] = s[16];
    s[2] = s[27];
    s[0] = s[25];
    r0 = _cfg_rd8s((r4 + 0x4u));
    s[1] = s[26];
    r3 = (r4) + (0x4cu);
    r2 = (r4) + (0x1cu);
    r1 = 0x0u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[8] = s[21];
    s[7] = s[20];
    s[6] = s[19];
    s[5] = s[24];
    s[4] = s[23];
    s[3] = s[22];
    s[2] = s[27];
    s[1] = s[26];
    s[0] = s[25];
    r0 = _cfg_rd8s((r4 + 0x4u));
    r3 = (r4) + (0x50u);
    r2 = (r4) + (0x28u);
    r1 = 0x1u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[8] = s[18];
    s[7] = s[17];
    s[6] = s[16];
    s[5] = s[21];
    s[4] = s[20];
    s[3] = s[19];
    s[2] = s[27];
    s[1] = s[26];
    s[0] = s[25];
    r0 = _cfg_rd8s((r4 + 0x4u));
    r3 = (r4) + (0x54u);
    r2 = (r4) + (0x34u);
    r1 = 0x2u;
    r0 = __h18_call_0026eccc(r0, r1, r2, r3);
    s[10] = s[31];
    s[9] = s[30];
    s[8] = s[21];
    s[7] = s[20];
    s[6] = s[19];
    s[5] = s[24];
    s[4] = s[23];
    s[3] = s[22];
    s[2] = s[18];
    s[1] = s[17];
    s[0] = s[16];
    r1 = _cfg_rd8s((r4 + 0x5u));
    r0 = _cfg_rd8s((r4 + 0x4u));
    r3 = (r4) + (0xa0u);
    r2 = (r4) + (0x98u);
    s[11] = _cfg_rd32(sp);
    r0 = __h18_call_0026eb14(r0, r1, r2, r3);
    r0 = _cfg_rd32((r10 + 0xcu));
    r5 = (r5) + (0x1u);
    r0 = (r0) + (0x1u);
    _cfg_wr32((r10 + 0xcu), r0);
    r0 = _cfg_rd32((r10 + 0x30u));
    r0 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_001c1e2c; }
L_001c20e8:;
    sp = (sp) + (0x4u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    sp += 56u;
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

// DECOMP_FUNC(0x00364058, 792)
// 194 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_00364058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00364058");
extern "C" u32 __h18_lift_00364058(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = 0x420da8u;
    _cfg_wr32(r4, r0);
    r0 = r4;
    r0 = __h18_call_002377e4(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x174u); u32 _wb = (r4 + 0x174u); r1 = _cfg_rd32(_a); r4 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { r0 = __h18_call_0013d3b0(r0, r1, r2, r3); }
    r0 = 0x4213f8u;
    r8 = (r4) - (0x174u);
    r10 = 0x0u;
    _cfg_wr32((r4 - 0x174u), r0);
    r4 = _cfg_rd32((r4 - 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003640c4; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x170u), r10);
L_003640c4:;
    r0 = 0x420e80u;
    _cfg_wr32(r8, r0);
    r9 = _cfg_rd32((r8 + 0x130u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00364164; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_00364128; }
L_003640e8:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036411c; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036411c:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_003640e8; }
L_00364128:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036414c; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036414c:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x130u), r10);
L_00364164:;
    r0 = 0x421510u;
    r3 = _cfg_rd32((r8 + 0xcu));
    _cfg_wr32(r8, r0);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00364218; }
    r1 = (r3) + (0x18u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r2;
L_00364184:;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32(r1); }
    if (!Z) { (void)_cfg_sub_f(r4, r8, N, Z, C, V); }
    if (!Z) { r1 = (r1) + (0x4u); }
    if (!Z) { goto L_00364184; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_003641fc; }
    r1 = (r0) + (0x4u);
    r2 = (r2) - (r1);
    r12 = _cfg_asr32(r2, 2u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003641fc; }
    r12 = (r2 << 29u); _cfg_logic_f(r12, N, Z);
    if (!N) { goto L_003641d0; }
    r12 = _cfg_rd32(r1);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
L_003641d0:;
    r2 = _cfg_asr32(r2, 3u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_003641fc; }
L_003641d8:;
    r12 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r12 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003641d8; }
L_003641fc:;
    r1 = _cfg_rd32((r3 + 0x1cu));
    _cfg_wr32((r3 + 0x1cu), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r8 + 0xcu), r10); }
L_00364218:;
    r9 = _cfg_rd32((r8 + 0x34u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_003642b0; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_00364274; }
L_00364234:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00364268; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00364268:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_00364234; }
L_00364274:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00364298; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00364298:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x34u), r10);
L_003642b0:;
    { u32 _a = (r8 + 0x28u); u32 _wb = (r8 + 0x28u); r4 = _cfg_rd32(_a); r8 = _wb; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r8 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003642e8; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003642e8:;
    r1 = (r8) - (0x10u);
    r3 = 0x1u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = (r8) - (0x18u);
    r0 = r3;
    r12 = (r12) - (r1);
    r4 = (r3) + (_cfg_asr32(r12, 2u));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = (r3) + (_cfg_asr32(r12, 2u)); }
    if (Z || (N != V)) { goto L_0036432c; }
L_00364310:;
    r3 = _cfg_rd32(r1);
    r0 = (r0) + (0x1u);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r3 + 0xcu), r10); }
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00364310; }
L_0036432c:;
    r0 = _cfg_rd32((r2 + 0x8u));
    r4 = (r2) + (0x4u);
    _cfg_wr32((r2 + 0xcu), r0);
    r0 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00364358; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00364358:;
    r0 = (r4) - (0x14u);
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

// DECOMP_FUNC(0x001f4fc4, 804)
// 197 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_001f4fc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001f4fc4");
extern "C" u32 __h18_lift_001f4fc4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r1 = (r4) + (0x2000u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x20u);
    s[0] = 0x0u;
    _cfg_wr32((r1 + 0x180u), r0);
    r2 = (r4) + (0x2100u);
    _cfg_wr32((r1 + 0x17cu), r0);
    _cfg_wr32((r1 + 0x188u), s[0]);
    _cfg_wr16((r2 + 0x8cu), r0);
    _cfg_wr16((r2 + 0x8eu), r0);
    _cfg_wr32((r1 + 0x184u), r0);
    r3 = r0;
    r2 = r0;
    r1 = (~(0x0u));
L_001f5008:;
    r12 = (r4) + ((r3 << 1u));
    r3 = (r3) + (0x1u);
    r12 = (r12) + (0x2100u);
    r5 = (r4) + ((r3 << 1u));
    r5 = (r5) + (0x2100u);
    r2 = (r2) + (0x2u);
    _cfg_wr16((r12 + 0xe4u), r1);
    (void)_cfg_sub_f(r2, 0xau, N, Z, C, V);
    r3 = (r3) + (0x1u);
    _cfg_wr16((r5 + 0xe4u), r1);
    if (N != V) { goto L_001f5008; }
    r2 = 0x0u;
    r3 = 0xau;
L_001f503c:;
    r12 = (r4) + ((r2 << 1u));
    r12 = (r12) + (0x2100u);
    r5 = (r4) + ((r2 << 2u));
    r5 = (r5) + (0x2000u);
    _cfg_wr16((r12 + 0x94u), r1);
    _cfg_wr16((r12 + 0xa8u), r0);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r2 = (r2) + (0x1u);
    _cfg_wr32((r5 + 0x1bcu), s[0]);
    if (!Z) { goto L_001f503c; }
    r0 = r4;
    r0 = __h18_call_002c3344(r0, r1, r2, r3);
    r6 = 0x401420u;
    r12 = 0x39cu;
    r5 = 0x1cu;
    r3 = (r6) - (0x1cu);
    r2 = 0x90u;
    r1 = (r6) - (0xacu);
    r0 = 0x84u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r5);
    _cfg_wr32(_b + 20u, r6);
    _cfg_wr32(_b + 24u, r12);
    }
    r2 = 0xcu;
    r3 = (r6) - (0x130u);
    r1 = (r6) - (0x13cu);
    r0 = r4;
    r0 = __h18_call_002c32f8(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r5 = 0x0u;
    r7 = 0x2u;
L_001f50ac:;
    r0 = ((r5 << 3u)) - (r5);
    s[0] = s[16];
    r0 = (r0) + ((r0 << 2u));
    r3 = r4;
    r6 = (r4) + ((r0 << 2u));
    r0 = (r6) + (0x20u);
    r2 = 0x0u;
    r1 = 0x14u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r0 = (r6) + (0x20u);
    r2 = (r5) + (0xbu);
    r1 = 0x14u;
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r0 = (r6) + (0x20u);
    r2 = 0x0u;
    r1 = 0x5u;
    r0 = __h18_call_002aa268(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x9u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001f50ac; }
    r5 = 0xau;
L_001f5104:;
    s[0] = s[16];
    r0 = ((r5 << 3u)) - (r5);
    r3 = r4;
    r0 = (r0) + ((r0 << 2u));
    r2 = 0x4u;
    r6 = (r4) + ((r0 << 2u));
    r0 = (r6) + (0x20u);
    r1 = 0x14u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r0 = (r6) + (0x20u);
    r2 = (r5) + (0x15u);
    r1 = 0x14u;
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r0 = (r6) + (0x20u);
    r1 = 0x2u;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x13u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001f5104; }
    r5 = 0x14u;
L_001f5158:;
    s[0] = s[16];
    r0 = ((r5 << 3u)) - (r5);
    r3 = r4;
    r0 = (r0) + ((r0 << 2u));
    r2 = 0x7u;
    r6 = (r4) + ((r0 << 2u));
    r0 = (r6) + (0x20u);
    r1 = 0x14u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r0 = (r6) + (0x20u);
    r2 = (r5) + (0x1u);
    r1 = 0x14u;
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r0 = (r6) + (0x20u);
    r1 = 0x5u;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x1du, N, Z, C, V);
    if (Z || (N != V)) { goto L_001f5158; }
    r5 = 0x1eu;
L_001f51ac:;
    s[0] = s[16];
    r0 = ((r5 << 3u)) - (r5);
    r3 = r4;
    r0 = (r0) + ((r0 << 2u));
    r2 = 0x2u;
    r6 = (r4) + ((r0 << 2u));
    r0 = (r6) + (0x20u);
    r1 = 0x14u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r0 = (r6) + (0x20u);
    r2 = (r5) - (0x9u);
    r1 = 0x14u;
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r0 = (r6) + (0x20u);
    r1 = 0x3u;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x27u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001f51ac; }
    r5 = 0x28u;
L_001f5200:;
    s[0] = s[16];
    r0 = ((r5 << 3u)) - (r5);
    r3 = r4;
    r0 = (r0) + ((r0 << 2u));
    r2 = 0xfa0u;
    r6 = (r4) + ((r0 << 2u));
    r0 = (r6) + (0x20u);
    r1 = 0x14u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r0 = (r6) + (0x20u);
    r2 = (r5) - (0x13u);
    r1 = 0x14u;
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r0 = (r6) + (0x20u);
    r1 = 0xbu;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x31u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001f5200; }
    r8 = 0xfa6u;
    r5 = 0x32u;
L_001f5258:;
    s[0] = s[16];
    r0 = ((r5 << 3u)) - (r5);
    r3 = r4;
    r0 = (r0) + ((r0 << 2u));
    r2 = r8;
    r6 = (r4) + ((r0 << 2u));
    r0 = (r6) + (0x20u);
    r1 = 0x14u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r0 = (r6) + (0x20u);
    r2 = (r5) - (0x1du);
    r1 = 0x14u;
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r0 = (r6) + (0x20u);
    r1 = 0xau;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3bu, N, Z, C, V);
    if (Z || (N != V)) { goto L_001f5258; }
    r0 = 0x1u;
    s[0] = s[16];
    _cfg_wr32(sp, r0);
    r0 = (r4) + (0x2000u);
    r3 = r4;
    r2 = 0x0u;
    r1 = 0x14u;
    r0 = (r0) + (0xf0u);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    sp = (sp) + (0x20u);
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

// DECOMP_FUNC(0x00304fc8, 808)
// 199 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_00304fc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00304fc8");
extern "C" u32 __h18_lift_00304fc8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x44u);
    r2 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    r0 = (r0) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r8 + 0x34u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z || (N != V)) { goto L_00304ffc; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003052d8; }
L_00304ffc:;
    r9 = _cfg_rd32((r8 + 0x38u));
    r1 = (r8) + (0x24u);
    r0 = r8;
    r0 = __h18_call_002698f4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x24u));
    s[16] = 0x3b808081u;
    r11 = 0x4ea81cu;
    r2 = (r1 << 8u);
    r12 = (r1 << 16u);
    r3 = (r2 >> 24u);
    r2 = (r1 >> 24u);
    s[0] = r2;
    r12 = (r12 >> 24u);
    s[2] = r3;
    r1 = (r1) & (0xffu);
    s[3] = r12;
    s[1] = r1;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    r1 = (r0 << 8u);
    s[4] = _cfg_u32(static_cast<float>(s[2]));
    r12 = (r0 << 16u);
    s[2] = _cfg_u32(static_cast<float>(s[3]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r3 = (r1 >> 24u);
    r2 = (r0 >> 24u);
    r1 = (r12 >> 24u);
    r12 = (r0) & (0xffu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = (r11) + (0x100u);
    s[3] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    _cfg_wr32((r11 + 0x110u), s[0]);
    s[0] = r2;
    _cfg_wr32((r11 + 0x114u), s[3]);
    s[3] = r12;
    _cfg_wr32((r11 + 0x118u), s[2]);
    _cfg_wr32((r11 + 0x11cu), s[1]);
    s[1] = r3;
    s[2] = r1;
    s[4] = _cfg_u32(static_cast<float>(s[0]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    r2 = (r5) + (0x10u);
    r1 = r5;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_u32(static_cast<float>(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[16]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r11 + 0x100u), s[2]);
    _cfg_wr32((r11 + 0x104u), s[1]);
    _cfg_wr32((r11 + 0x108u), s[0]);
    _cfg_wr32((r11 + 0x10cu), s[3]);
    s[1] = _cfg_rd32((r11 + 0x110u));
    s[0] = _cfg_rd32((r11 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r11 + 0x104u));
    s[1] = _cfg_rd32((r11 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r11 + 0x108u));
    s[1] = _cfg_rd32((r11 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r11 + 0x11cu));
    s[0] = _cfg_rd32((r11 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x10cu), s[0]);
    s[0] = _cfg_rd32((r5 + 0x20u));
    { u32 _b = r0;
    s[17] = _cfg_rd32(_b + 0u);
    s[18] = _cfg_rd32(_b + 4u);
    s[19] = _cfg_rd32(_b + 8u);
    s[20] = _cfg_rd32(_b + 12u);
    }
    r0 = sp;
    r0 = __h18_call_0021a014(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[21] = 0x437f0000u; }
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_003052d8; }
L_00305134:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003052c8; }
    r6 = _cfg_rd32(r4);
    r2 = 0x0u;
    r1 = sp;
    r0 = (r6) + (0x10u);
    r0 = __h18_call_0024ff28(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x18u));
    r12 = (r7) & ~(0xffu);
    r0 = (r11) + (0x100u);
    r10 = (r1) & (0xffu);
    r3 = (r1 << 8u);
    r2 = (r1 << 16u);
    r3 = (r3 >> 24u);
    s[0] = r3;
    r2 = (r2 >> 24u);
    s[1] = r2;
    r7 = (r1 >> 24u);
    s[2] = r10;
    r1 = (r11) + (0x100u);
    s[3] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = r7;
    s[4] = _cfg_u32(static_cast<float>(s[1]));
    r3 = (r11) + (0x110u);
    r2 = r3;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[3] = _cfg_u32(static_cast<float>(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[17]);
    _cfg_wr32(_b + 4u, s[18]);
    _cfg_wr32(_b + 8u, s[19]);
    _cfg_wr32(_b + 12u, s[20]);
    }
    s[0] = _cfg_rd32((r11 + 0x100u));
    s[1] = _cfg_rd32((r11 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32(r1, s[0]);
    s[0] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((r11 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r2 + 0xcu));
    s[0] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0xcu), s[0]);
    s[1] = _cfg_rd32(r0);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[3] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[21]));
    s[2] = _cfg_rd32((r0 + 0xcu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[21]));
    s[0] = static_cast<u32>(_cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[4]));
    r0 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[3]));
    r2 = s[1];
    r0 = (r0 << 24u);
    r3 = (r2) & (0xffu);
    r0 = (r0) | ((r3 << 16u));
    r1 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[2]));
    r1 = (r1) & (0xffu);
    r0 = (r0) | ((r1 << 8u));
    r2 = s[0];
    r2 = (r2) & (0xffu);
    r0 = (r0) | (r2);
    r2 = _cfg_rev32(r0);
    r3 = _cfg_rev32(r0);
    r1 = _cfg_rev32(r0);
    r2 = (r2 >> 16u);
    r3 = (r3 >> 8u);
    r1 = (r12) | ((r1 >> 24u));
    r2 = (r2 << 8u);
    r1 = (r1) & ~(0xff00u);
    r2 = (r2) & (0xff00u);
    r3 = (r3 << 16u);
    r1 = (r1) | (r2);
    r0 = _cfg_rev32(r0);
    r2 = (r3) & (0xff0000u);
    r1 = (r1) & ~(0xff0000u);
    r1 = (r1) | (r2);
    r1 = (r1) & ~(0xff000000u);
    r7 = (r1) | ((r0 << 24u));
    _cfg_wr32((r6 + 0x50u), r7);
    r0 = _cfg_rd8((r8 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16(r6);
    if (!Z) { r0 = (r0) | (0x100u); }
    if (Z) { r0 = (r0) & ~(0x100u); }
    _cfg_wr16(r6, r0);
    r0 = _cfg_rd32((r8 + 0x28u));
    r1 = ((r0) & 0xFFFFu);
    r0 = r6;
    r0 = __h18_call_00256c90(r0, r1, r2, r3);
L_003052c8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r9, N, Z, C, V);
    r4 = (r4) + (0x30u);
    if (N != V) { goto L_00305134; }
L_003052d8:;
    sp = (sp) + (0x44u);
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

// DECOMP_FUNC(0x00117970, 820)
// 198 ARM instructions through unconditional pop; 28 trailing data bytes.
extern "C" u32 __h18_lift_00117970(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00117970");
extern "C" u32 __h18_lift_00117970(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r1 = 0x43e278u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x10u);
    r4 = _cfg_rd32(r1);
    s[16] = 0x43700000u;
    s[18] = 0x43c80000u;
    r5 = (r4) + (0xe00u);
    r1 = _cfg_rd8((r4 + 0xe94u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001179a4; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[16] = 0x43f00000u; }
L_001179a4:;
    r0 = 0x0u;
    r0 = __h18_call_002c00e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0xe90u));
    if (!Z) { goto L_001179d0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001179d0; }
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N != V) { r0 = 0x1u; }
    if (N != V) { goto L_001179d8; }
L_001179d0:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001179f8; }
L_001179d8:;
    s[0] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = 0x40000000u;
    r0 = __h18_call_002b9cf8(r0, r1, r2, r3);
    s[1] = s[18];
    s[18] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[0]));
    s[16] = s[1];
L_001179f8:;
    r0 = _cfg_rd8((r5 + 0xccu));
    r6 = _cfg_rd32((r4 + 0xfdcu));
    r8 = 0x44ea00u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r6) + (0x14u);
    r7 = 0x0u;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr32((r6 + 0x3cu), r0); }
    if (!Z) { _cfg_wr32((r6 + 0x40u), r0); }
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    if (Z) { _cfg_wr32((r6 + 0x3cu), r7); }
    if (Z) { _cfg_wr32((r6 + 0x40u), r7); }
    r5 = _cfg_rd32(r8);
    r1 = 0x0u;
    r0 = 0x1u;
    s[17] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[2]));
    s[16] = _cfg_u32(_cfg_f32(s[18]) / _cfg_f32(s[0]));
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
    if (Z) { goto L_00117a88; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_00117a88:;
    r0 = _cfg_rd32((r4 + 0xec8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00117aa8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00117ae8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00117b70; }
    goto L_00117b28;
L_00117aa8:;
    r5 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x7u;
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
    if (Z) { goto L_00117b70; }
    goto L_00117b64;
L_00117ae8:;
    r5 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x1u;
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
    if (Z) { goto L_00117b70; }
    goto L_00117b64;
L_00117b28:;
    r5 = _cfg_rd32(r8);
    r2 = 0x2u;
    r1 = 0x1u;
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
    if (Z) { goto L_00117b70; }
L_00117b64:;
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_00117b70:;
    r0 = _cfg_rd32(r8);
    r1 = r6;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[13] = 0x0u;
    _cfg_wr32((sp + 0xcu), s[16]);
    _cfg_wr32((sp + 0x8u), s[13]);
    _cfg_wr32((sp + 0x4u), s[13]);
    _cfg_wr32(sp, s[13]);
    r12 = (r4) + (0xc00u);
    r3 = _cfg_rd32((r4 + 0xec0u));
    s[2] = _cfg_rd32((r12 + 0x2c4u));
    s[15] = s[16];
    r0 = r3;
    s[14] = s[17];
    s[12] = s[17];
    s[11] = s[2];
    s[8] = s[2];
    s[5] = s[2];
    s[10] = _cfg_rd32((r12 + 0x2b4u));
    s[9] = _cfg_rd32((r12 + 0x2a4u));
    s[7] = _cfg_rd32((r12 + 0x2b0u));
    s[6] = _cfg_rd32((r12 + 0x2a0u));
    s[4] = _cfg_rd32((r12 + 0x2acu));
    s[3] = _cfg_rd32((r12 + 0x29cu));
    s[1] = _cfg_rd32((r12 + 0x2a8u));
    s[0] = _cfg_rd32((r12 + 0x298u));
    r2 = r0;
    r1 = r0;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xec8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00117c38; }
    r4 = _cfg_rd32(r8);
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
    if (Z) { goto L_00117c38; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_00117c38:;
    r0 = _cfg_rd32(r8);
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
    if (Z) { goto L_00117c7c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_00117c7c:;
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

// DECOMP_FUNC(0x0031b578, 820)
// 202 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_0031b578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0031b578");
extern "C" u32 __h18_lift_0031b578(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x44u);
    r2 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    r0 = (r0) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r8 + 0x34u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z || (N != V)) { goto L_0031b5ac; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0031b894; }
L_0031b5ac:;
    r9 = _cfg_rd32((r8 + 0x38u));
    r1 = (r8) + (0x24u);
    r0 = r8;
    r0 = __h18_call_002698f4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x24u));
    s[16] = 0x3b808081u;
    r11 = 0x4ea81cu;
    r2 = (r1 << 8u);
    r3 = (r1 >> 24u);
    r12 = (r1 << 16u);
    r2 = (r2 >> 24u);
    s[0] = r3;
    s[1] = r2;
    r12 = (r12 >> 24u);
    s[3] = r12;
    r1 = (r1) & (0xffu);
    s[2] = r1;
    s[5] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(static_cast<float>(s[1]));
    r1 = (r0 << 8u);
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    r12 = (r0 << 16u);
    s[1] = _cfg_u32(static_cast<float>(s[2]));
    r3 = (r1 >> 24u);
    r2 = (r0 >> 24u);
    r1 = (r12 >> 24u);
    r12 = (r0) & (0xffu);
    s[3] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = (r11) + (0x100u);
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    _cfg_wr32((r11 + 0x110u), s[3]);
    _cfg_wr32((r11 + 0x114u), s[0]);
    s[0] = r2;
    _cfg_wr32((r11 + 0x118u), s[2]);
    s[2] = r1;
    s[3] = r12;
    _cfg_wr32((r11 + 0x11cu), s[1]);
    s[1] = r3;
    s[5] = _cfg_u32(static_cast<float>(s[0]));
    r2 = 0x0u;
    s[0] = _cfg_u32(static_cast<float>(s[2]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    r1 = r5;
    s[4] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[16]));
    _cfg_wr32((r11 + 0x108u), s[0]);
    _cfg_wr32((r11 + 0x10cu), s[3]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r0 = (r11) + (0x100u);
    s[1] = _cfg_rd32((r11 + 0x110u));
    s[0] = _cfg_rd32((r11 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r11 + 0x104u));
    s[1] = _cfg_rd32((r11 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r11 + 0x108u));
    s[1] = _cfg_rd32((r11 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r11 + 0x11cu));
    s[0] = _cfg_rd32((r11 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x10cu), s[0]);
    s[0] = _cfg_rd32((r5 + 0x20u));
    { u32 _b = r0;
    s[17] = _cfg_rd32(_b + 0u);
    s[18] = _cfg_rd32(_b + 4u);
    s[19] = _cfg_rd32(_b + 8u);
    s[20] = _cfg_rd32(_b + 12u);
    }
    r0 = sp;
    r0 = __h18_call_0021a014(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[21] = 0x437f0000u; }
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_0031b894; }
L_0031b6e4:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0031b884; }
    r6 = _cfg_rd32(r4);
    r2 = 0x0u;
    r1 = sp;
    r0 = (r6) + (0x10u);
    r0 = __h18_call_0024ff28(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x8u));
    r12 = (r7) & ~(0xffu);
    r0 = (r11) + (0x100u);
    r10 = (r1) & (0xffu);
    r2 = (r1 << 16u);
    r3 = (r1 << 8u);
    r2 = (r2 >> 24u);
    r7 = (r1 >> 24u);
    s[3] = r2;
    r3 = (r3 >> 24u);
    s[1] = r7;
    s[0] = r3;
    s[2] = r10;
    r3 = (r11) + (0x110u);
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    r1 = (r11) + (0x100u);
    s[3] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = _cfg_u32(static_cast<float>(s[2]));
    r2 = r3;
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[16]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    _cfg_wr32((r11 + 0x100u), s[3]);
    _cfg_wr32((r11 + 0x104u), s[0]);
    _cfg_wr32((r11 + 0x108u), s[2]);
    _cfg_wr32((r11 + 0x10cu), s[1]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[17]);
    _cfg_wr32(_b + 4u, s[18]);
    _cfg_wr32(_b + 8u, s[19]);
    _cfg_wr32(_b + 12u, s[20]);
    }
    s[0] = _cfg_rd32(r1);
    s[1] = _cfg_rd32((r11 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32(r1, s[0]);
    s[0] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((r2 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r2 + 0xcu));
    s[0] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0xcu), s[0]);
    s[2] = _cfg_rd32(r0);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_rd32((r0 + 0xcu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[21]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[3] = _cfg_rd32((r0 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[21]));
    s[1] = static_cast<u32>(_cfg_f32(s[2]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[3]));
    r2 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[4]));
    r0 = (r0 << 24u);
    r3 = (r2) & (0xffu);
    r0 = (r0) | ((r3 << 16u));
    r1 = s[1];
    r2 = s[0];
    r1 = (r1) & (0xffu);
    r2 = (r2) & (0xffu);
    r0 = (r0) | ((r1 << 8u));
    r0 = (r0) | (r2);
    r2 = _cfg_rev32(r0);
    r1 = _cfg_rev32(r0);
    r3 = _cfg_rev32(r0);
    r2 = (r2 >> 16u);
    r1 = (r12) | ((r1 >> 24u));
    r3 = (r3 >> 8u);
    r2 = (r2 << 8u);
    r1 = (r1) & ~(0xff00u);
    r2 = (r2) & (0xff00u);
    r1 = (r1) | (r2);
    r2 = _cfg_rev32(r0);
    r3 = (r3 << 16u);
    r0 = (r3) & (0xff0000u);
    r1 = (r1) & ~(0xff0000u);
    r0 = (r0) | (r1);
    r0 = (r0) & ~(0xff000000u);
    r7 = (r0) | ((r2 << 24u));
    _cfg_wr32((r6 + 0x50u), r7);
    r0 = _cfg_rd8((r8 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16(r6);
    if (!Z) { r0 = (r0) | (0x100u); }
    if (Z) { r0 = (r0) & ~(0x100u); }
    _cfg_wr16(r6, r0);
    r0 = _cfg_rd32((r8 + 0x28u));
    r1 = ((r0) & 0xFFFFu);
    r0 = r6;
    r0 = __h18_call_00256c90(r0, r1, r2, r3);
L_0031b884:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r9, N, Z, C, V);
    r4 = (r4) + (0x10u);
    if (N != V) { goto L_0031b6e4; }
L_0031b894:;
    sp = (sp) + (0x44u);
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

// DECOMP_FUNC(0x00326848, 820)
// 202 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_00326848(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00326848");
extern "C" u32 __h18_lift_00326848(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x44u);
    r2 = _cfg_rd32((r0 + 0x28u));
    r0 = (r0 + 0x28u);
    r0 = (r0) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r4 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r8 + 0x34u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z || (N != V)) { goto L_0032687c; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00326b64; }
L_0032687c:;
    r9 = _cfg_rd32((r8 + 0x38u));
    r1 = (r8) + (0x24u);
    r0 = r8;
    r0 = __h18_call_002698f4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x24u));
    s[16] = 0x3b808081u;
    r11 = 0x4ea81cu;
    r2 = (r1 << 8u);
    r3 = (r1 >> 24u);
    r12 = (r1 << 16u);
    r2 = (r2 >> 24u);
    s[0] = r3;
    s[1] = r2;
    r12 = (r12 >> 24u);
    s[3] = r12;
    r1 = (r1) & (0xffu);
    s[2] = r1;
    s[5] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(static_cast<float>(s[1]));
    r1 = (r0 << 8u);
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    r12 = (r0 << 16u);
    s[1] = _cfg_u32(static_cast<float>(s[2]));
    r3 = (r1 >> 24u);
    r2 = (r0 >> 24u);
    r1 = (r12 >> 24u);
    r12 = (r0) & (0xffu);
    s[3] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    r0 = (r11) + (0x100u);
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    _cfg_wr32((r11 + 0x110u), s[3]);
    _cfg_wr32((r11 + 0x114u), s[0]);
    s[0] = r2;
    _cfg_wr32((r11 + 0x118u), s[2]);
    s[2] = r1;
    s[3] = r12;
    _cfg_wr32((r11 + 0x11cu), s[1]);
    s[1] = r3;
    s[5] = _cfg_u32(static_cast<float>(s[0]));
    r2 = 0x0u;
    s[0] = _cfg_u32(static_cast<float>(s[2]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    r1 = r5;
    s[4] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[16]));
    _cfg_wr32((r11 + 0x108u), s[0]);
    _cfg_wr32((r11 + 0x10cu), s[3]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r0 = (r11) + (0x100u);
    s[1] = _cfg_rd32((r11 + 0x110u));
    s[0] = _cfg_rd32((r11 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r11 + 0x104u));
    s[1] = _cfg_rd32((r11 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r11 + 0x108u));
    s[1] = _cfg_rd32((r11 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r11 + 0x11cu));
    s[0] = _cfg_rd32((r11 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r11 + 0x10cu), s[0]);
    s[0] = _cfg_rd32((r5 + 0x20u));
    { u32 _b = r0;
    s[17] = _cfg_rd32(_b + 0u);
    s[18] = _cfg_rd32(_b + 4u);
    s[19] = _cfg_rd32(_b + 8u);
    s[20] = _cfg_rd32(_b + 12u);
    }
    r0 = sp;
    r0 = __h18_call_0021a014(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[21] = 0x437f0000u; }
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_00326b64; }
L_003269b4:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00326b54; }
    r6 = _cfg_rd32(r4);
    r2 = 0x0u;
    r1 = sp;
    r0 = (r6) + (0x10u);
    r0 = __h18_call_0024ff28(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x8u));
    r12 = (r7) & ~(0xffu);
    r0 = (r11) + (0x100u);
    r10 = (r1) & (0xffu);
    r2 = (r1 << 16u);
    r3 = (r1 << 8u);
    r2 = (r2 >> 24u);
    r7 = (r1 >> 24u);
    s[3] = r2;
    r3 = (r3 >> 24u);
    s[1] = r7;
    s[0] = r3;
    s[2] = r10;
    r3 = (r11) + (0x110u);
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    r1 = (r11) + (0x100u);
    s[3] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = _cfg_u32(static_cast<float>(s[2]));
    r2 = r3;
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[16]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    _cfg_wr32((r11 + 0x100u), s[3]);
    _cfg_wr32((r11 + 0x104u), s[0]);
    _cfg_wr32((r11 + 0x108u), s[2]);
    _cfg_wr32((r11 + 0x10cu), s[1]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[17]);
    _cfg_wr32(_b + 4u, s[18]);
    _cfg_wr32(_b + 8u, s[19]);
    _cfg_wr32(_b + 12u, s[20]);
    }
    s[0] = _cfg_rd32(r1);
    s[1] = _cfg_rd32((r11 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32(r1, s[0]);
    s[0] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((r2 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r1 + 0x8u));
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r2 + 0xcu));
    s[0] = _cfg_rd32((r1 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0xcu), s[0]);
    s[2] = _cfg_rd32(r0);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[1] = _cfg_rd32((r0 + 0xcu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[21]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[3] = _cfg_rd32((r0 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[21]));
    s[1] = static_cast<u32>(_cfg_f32(s[2]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[3]));
    r2 = s[0];
    s[0] = static_cast<u32>(_cfg_f32(s[4]));
    r0 = (r0 << 24u);
    r3 = (r2) & (0xffu);
    r0 = (r0) | ((r3 << 16u));
    r1 = s[1];
    r2 = s[0];
    r1 = (r1) & (0xffu);
    r2 = (r2) & (0xffu);
    r0 = (r0) | ((r1 << 8u));
    r0 = (r0) | (r2);
    r2 = _cfg_rev32(r0);
    r1 = _cfg_rev32(r0);
    r3 = _cfg_rev32(r0);
    r2 = (r2 >> 16u);
    r1 = (r12) | ((r1 >> 24u));
    r3 = (r3 >> 8u);
    r2 = (r2 << 8u);
    r1 = (r1) & ~(0xff00u);
    r2 = (r2) & (0xff00u);
    r1 = (r1) | (r2);
    r2 = _cfg_rev32(r0);
    r3 = (r3 << 16u);
    r0 = (r3) & (0xff0000u);
    r1 = (r1) & ~(0xff0000u);
    r0 = (r0) | (r1);
    r0 = (r0) & ~(0xff000000u);
    r7 = (r0) | ((r2 << 24u));
    _cfg_wr32((r6 + 0x50u), r7);
    r0 = _cfg_rd8((r8 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16(r6);
    if (!Z) { r0 = (r0) | (0x100u); }
    if (Z) { r0 = (r0) & ~(0x100u); }
    _cfg_wr16(r6, r0);
    r0 = _cfg_rd32((r8 + 0x28u));
    r1 = ((r0) & 0xFFFFu);
    r0 = r6;
    r0 = __h18_call_00256c90(r0, r1, r2, r3);
L_00326b54:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r9, N, Z, C, V);
    r4 = (r4) + (0xcu);
    if (N != V) { goto L_003269b4; }
L_00326b64:;
    sp = (sp) + (0x44u);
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

// DECOMP_FUNC(0x003ac0f8, 820)
// 204 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_003ac0f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003ac0f8");
extern "C" u32 __h18_lift_003ac0f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r4 = r0;
    r0 = __h18_call_00233488(r0, r1, r2, r3);
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 5u));
    r1 = 0x0u;
    r7 = _cfg_rd32((r0 + 0x5b4u));
    r0 = (0x0u) - (r7);
    r0 = __h18_call_0029e8c0(r0, r1, r2, r3);
    r8 = 0x0u;
    r9 = r8;
    r0 = __h18_call_00276550(r0, r1, r2, r3);
    r5 = (r4) + (0x500u);
    r11 = r0;
    r0 = _cfg_rd16s((r5 + 0xa8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003ac154; }
    r0 = __h18_call_00256750(r0, r1, r2, r3);
    r9 = r0;
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    r8 = r0;
L_003ac154:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x15cu);
    r6 = r0;
    r0 = _cfg_rd8s((r0 + 0x12u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ac18c; }
    r0 = r6;
    r0 = __h18_call_00233584(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_00233538(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r8 = 0x1u; }
L_003ac18c:;
    r6 = (r4) + (0x400u);
    r6 = (r6) + (0x1a8u);
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 5u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r0 = __h18_call_00262edc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r10 = 0x0u;
    if (!Z) { goto L_003ac26c; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ac26c; }
    r0 = __h18_call_0022ebbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    /* nop/hint */
    if (C) { goto L_003ac1e8; }
    r0 = _cfg_rd32((r4 + 0x5a0u));
    r1 = 0x9u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r1 = (r4) + (0x14u);
    r0 = 0x8u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    goto L_003ac258;
L_003ac1e8:;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r6) + ((r0 << 5u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r0 = __h18_call_002890d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bcff0(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x14u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = r7;
    r0 = 0x18u;
    r0 = __h18_call_0029f088(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x5a0u));
    r1 = 0x8u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002356d4(r0, r1, r2, r3);
    r1 = (r4) + (0x14u);
    r0 = 0x5u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
L_003ac258:;
    /* nop/hint */
    r0 = __h18_call_00232a48(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003ac340;
L_003ac26c:;
    r7 = 0x323232ffu;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ac2c0; }
    r0 = 0x1u;
    r0 = __h18_call_0029cee4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_003ac688(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r1 = r7;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    r1 = (r4) + (0x14u);
    r0 = 0xau;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_002329dc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003ac340;
L_003ac2c0:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ac340; }
    r1 = 0x0u;
    r0 = 0x10u;
    r0 = __h18_call_0029e63c(r0, r1, r2, r3);
    r0 = 0xbu;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x7u;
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
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e48c(r0, r1, r2, r3);
    r2 = (r4) + (0x14u);
    r0 = 0x4u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r1 = r7;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00232a48(r0, r1, r2, r3);
L_003ac340:;
    r0 = _cfg_rd16((r5 + 0xa8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ac398; }
    r0 = __h18_call_0029e398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ac420; }
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r1 = (r6) + ((r0 << 5u));
    r0 = _cfg_rd16((r5 + 0xa4u));
    r6 = _cfg_rd16((r1 + 0x4u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z) { goto L_003ac420; }
    r0 = (r4) + (0x20u);
    r0 = (r0) + (0x10u);
    /* nop/hint */
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x60u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ac3a8; }
L_003ac398:;
    sp = (sp) + (0x24u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_0029e260(r0, r1, r2, r3);
L_003ac3a8:;
    /* nop/hint */
    r0 = __h18_call_0029e248(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003ac420; }
    r0 = 0x0u;
    _cfg_wr16((r5 + 0xa4u), r6);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r2 = _cfg_rd16((r5 + 0xa4u));
    r1 = 0x0u;
L_003ac3d0:;
    r3 = _cfg_rd16((r0 + 0xa0u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z) { goto L_003ac410; }
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ac420; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r1 = 0x0u;
    r0 = __h18_call_0029e19c(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0xa4u));
    /* nop/hint */
    r0 = __h18_call_00203338(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_0029d924(r0, r1, r2, r3);
L_003ac410:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x4b0u, N, Z, C, V);
    r0 = (r0) + (0xa8u);
    if (Z || (N != V)) { goto L_003ac3d0; }
L_003ac420:;
    sp = (sp) + (0x24u);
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

// DECOMP_FUNC(0x00111630, 824)
// 200 ARM instructions through unconditional pop; 24 trailing data bytes.
extern "C" u32 __h18_lift_00111630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00111630");
extern "C" u32 __h18_lift_00111630(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    r7 = r0;
    r2 = 0x4u;
    r0 = _cfg_rd32(r0);
    r1 = 0x78u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r9 = 0x0u;
    if (Z) { goto L_001116d0; }
    _cfg_wr32(r0, r9);
    _cfg_wr32((r0 + 0x4u), r9);
    _cfg_wr32((r0 + 0x8u), r9);
    _cfg_wr32((r0 + 0x14u), r9);
    _cfg_wr32((r0 + 0x18u), r9);
    _cfg_wr8((r0 + 0x1cu), r9);
    _cfg_wr32((r0 + 0x20u), r9);
    _cfg_wr32((r0 + 0x24u), r9);
    _cfg_wr32((r0 + 0x28u), r9);
    r2 = 0x0u;
    r1 = (r0) + (0x38u);
    _cfg_wr32((r0 + 0x2cu), r9);
    r3 = r2;
    s[0] = 0x0u;
    _cfg_wr8((r0 + 0x30u), r9);
    { u32 _a = r1; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32((r0 + 0x40u), s[0]);
    _cfg_wr32((r0 + 0x44u), s[0]);
    _cfg_wr32((r0 + 0x48u), s[0]);
    _cfg_wr32((r0 + 0x4cu), s[0]);
    _cfg_wr32((r0 + 0x50u), s[0]);
    _cfg_wr32((r0 + 0x54u), s[0]);
    _cfg_wr32((r0 + 0x58u), s[0]);
    _cfg_wr32((r0 + 0x5cu), s[0]);
    _cfg_wr32((r0 + 0x60u), s[0]);
    _cfg_wr32((r0 + 0x64u), s[0]);
    _cfg_wr32((r0 + 0x68u), r9);
    _cfg_wr32((r0 + 0x70u), r9);
L_001116d0:;
    r1 = 0x20u;
    r2 = 0x80u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = (sp) + (0x8u);
    r3 = 0x4u;
    r4 = r0;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r9);
    }
    r0 = sp;
    r1 = r7;
    r0 = __h18_call_0011f8f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32(r7);
    r2 = 0x4u;
    r1 = 0x8u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111724; }
    r1 = 0x421370u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
L_00111724:;
    r2 = 0x4u;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32(r7);
    r1 = 0x8u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111750; }
    r1 = 0x421388u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
L_00111750:;
    r2 = 0x4u;
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = _cfg_rd32(r7);
    r1 = 0x8u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011177c; }
    r1 = 0x4212d0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r7);
    }
L_0011177c:;
    r10 = 0x1u;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = (r5) & ~(0xffu);
    r5 = (r0) | (r10);
    r0 = 0x4dadb0u;
    r2 = 0x4u;
    r1 = 0x2cu;
    r8 = _cfg_rd32((r0 + 0x7cu));
    r0 = _cfg_rd32(r7);
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x421000u;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r5)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111834; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111878; }
    r3 = r7;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r5 = (r6) + (0x8u);
    r0 = r7;
    _cfg_wr32((r6 + 0x8u), r7);
    if (Z) { r0 = r9; }
    if (Z) { _cfg_wr32((r5 + 0x4u), r9); }
    if (Z) { goto L_00111804; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (((r8 << 4u)) >= 32u ? 0u : ((r1) << (((r8 << 4u)) & 31u)));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4u), r0);
L_00111804:;
    _cfg_wr32((r5 + 0x8u), r0);
    r0 = _cfg_rd32((r5 + 0xcu));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r8);
    r0 = (r0) & ~(0xc0000000u);
    _cfg_wr32((r5 + 0xcu), r0);
    _cfg_wr32((r6 + 0x18u), r9);
    _cfg_wr32((r6 + 0x1cu), r9);
    _cfg_wr32((r6 + 0x20u), r9);
    _cfg_wr32((r6 + 0x24u), r9);
    _cfg_wr8((r6 + 0x28u), r9);
    goto L_00111878;
L_00111834:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111878; }
    r1 = r7;
    { u32 _a = r6; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r6) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    }
    _cfg_wr32((r6 + 0x10u), r9);
    r1 = _cfg_rd32((r6 + 0x14u));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    r1 = (r1) | (0x40000000u);
    _cfg_wr32((r6 + 0x14u), r1);
    _cfg_wr32((r6 + 0x18u), r9);
    _cfg_wr32((r6 + 0x1cu), r9);
    _cfg_wr32((r6 + 0x20u), r9);
    _cfg_wr32((r6 + 0x24u), r9);
    _cfg_wr8((r6 + 0x28u), r9);
L_00111878:;
    r1 = (r6) + (0xcu);
    _cfg_wr32((r4 + 0x14u), r6);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r2 = (r4) + (0x8u);
    r3 = _cfg_rd32((r4 + 0x10u));
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r5, r1, N, Z, C, V);
    if (C && !Z) { r0 = (r5) - (r1); }
    r8 = (r5) - (r1);
    if (C && !Z) { r0 = (((r0 << 27u)) >= 32u ? 0u : ((r0) << (((r0 << 27u)) & 31u))); }
    r8 = (r10) + (_cfg_asr32(r8, 4u));
    if (C && !Z) { r0 = (((r0 >> 31u)) >= 32u ? 0u : ((r0) >> (((r0 >> 31u)) & 31u))); }
    if (!C || Z) { r0 = 0x0u; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (!Z && (N == V)) { r5 = (r5) - (r1); }
    if (!Z && (N == V)) { r5 = (r10) + (_cfg_asr32(r5, 4u)); }
    if (Z || (N != V)) { goto L_001118cc; }
L_001118c0:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001118c0; }
L_001118cc:;
    _cfg_wr32((r6 + 0x10u), r1);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr8((r6 + 0x28u), r9);
    if (!Z) { _cfg_wr32((r6 + 0x18u), r3); }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r6 + 0x1cu), r12); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r6 + 0x20u), r2); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = r7;
    if (!Z) { _cfg_wr32((r6 + 0x24u), r2); }
    r0 = __h18_call_0011d9bc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x18u), r0);
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = 0x4u;
    _cfg_wr32((r0 + 0x8u), r1);
    r0 = _cfg_rd32(r7);
    r1 = 0x60u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_00111934; }
    r0 = __h18_call_002c23e4(r0, r1, r2, r3);
    r5 = r0;
L_00111934:;
    r0 = r5;
    r0 = __h18_call_0011ced4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x70u), r5);
    _cfg_wr32(r4, r7);
    sp = (sp) + (0x18u);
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

// DECOMP_FUNC(0x00111f30, 824)
// 203 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_00111f30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00111f30");
extern "C" u32 __h18_lift_00111f30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r11 = 0x0u;
    r1 = 0x4655c0u;
    r8 = 0x44e334u;
    r10 = r11;
    r1 = _cfg_rd32(r1);
    _cfg_wr32(sp, r1);
L_00111f4c:;
    r0 = 0x4655e8u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + ((r11 << 2u));
    r6 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00112148; }
L_00111f64:;
    r3 = _cfg_rd32(r6);
    r9 = _cfg_rd32((r6 + 0xcu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00112120; }
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00111fa4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r4 = r3; }
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_00111fcc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00112004; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_00112120; }
    goto L_00112024;
L_00111fa4:;
    r4 = r3;
    r0 = (r3) + (0x34u);
    r0 = __h18_call_002ba948(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = (r4) + (0x34u);
    r0 = __h18_call_002ba860(r0, r1, r2, r3);
    r12 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00112114; }
    goto L_0011211c;
L_00111fcc:;
    r0 = (r5) + ((r5 << 4u));
    r7 = (r4) + ((r0 << 2u));
    r0 = (r7) + (0x34u);
    r0 = __h18_call_002ba948(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = (r7) + (0x34u);
    r0 = __h18_call_002ba860(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00111fcc; }
    r12 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00112114; }
    goto L_0011211c;
L_00112004:;
    r12 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011211c; }
L_00112010:;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    goto L_0011211c;
L_00112024:;
    r4 = r3;
    r3 = _cfg_rd32((r3 + 0x804u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00112050; }
    r12 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00112050; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00112050:;
    r3 = _cfg_rd32((r4 + 0x808u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r8); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00112074; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00112074:;
    r3 = _cfg_rd32((r4 + 0x80cu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r8); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00112098; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00112098:;
    r3 = _cfg_rd32((r4 + 0x810u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r8); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001120bc; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_001120bc:;
    r3 = _cfg_rd32((r4 + 0x814u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r8); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001120e0; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_001120e0:;
    r3 = _cfg_rd32((r4 + 0x818u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00112108; }
    r12 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011211c; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00112108:;
    r12 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0011211c; }
L_00112114:;
    r3 = r4;
    goto L_00112010;
L_0011211c:;
    _cfg_wr32(r6, r10);
L_00112120:;
    r12 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00112140; }
    r3 = r6;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00112140:;
    r6 = r9; _cfg_logic_f(r6, N, Z);
    if (!Z) { goto L_00111f64; }
L_00112148:;
    r11 = (r11) + (0x1u);
    (void)_cfg_sub_f(r11, 0x200u, N, Z, C, V);
    if (N != V) { goto L_00111f4c; }
    r0 = _cfg_rd32(sp);
    r1 = 0x80u;
    _cfg_wr32((r0 + 0x5cu), r10);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x68u), r10);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x60u), r10);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x6cu), r10);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x64u), r10);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x70u), r10);
    r0 = _cfg_rd32(sp);
    r0 = (r0) + (0x74u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r7 = 0x4655e8u;
    _cfg_wr32((r0 + 0xf4u), r10);
    r0 = _cfg_rd32(r7);
    r4 = _cfg_rd32(r0);
    r0 = (r4) + (0x34u);
    r0 = __h18_call_002ba948(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = (r4) + (0x34u);
    r0 = __h18_call_002ba860(r0, r1, r2, r3);
    r12 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_001121dc; }
    r3 = r4;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_001121dc:;
    r0 = _cfg_rd32(r7);
    r4 = 0x0u;
    r5 = _cfg_rd32((r0 + 0x4u));
L_001121e8:;
    r0 = (r4) + ((r4 << 4u));
    r6 = (r5) + ((r0 << 2u));
    r0 = (r6) + (0x34u);
    r0 = __h18_call_002ba948(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x2cu));
    r1 = (r6) + (0x34u);
    r0 = __h18_call_002ba860(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_001121e8; }
    r12 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00112230; }
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00112230:;
    r0 = _cfg_rd32(r7);
    r12 = _cfg_rd32(r8);
    r3 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_00112254; }
    r2 = 0x0u;
    r1 = 0x100u;
    r0 = 0x10000u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_00112254:;
    _cfg_wr32(r7, r10);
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

// DECOMP_FUNC(0x001295e4, 824)
// 202 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_001295e4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("engine_func_001295e4");
extern "C" u32 __h18_lift_001295e4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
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
    r7 = r1;
    r8 = r2;
    r9 = r3;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    s[16] = s[0]; s[17] = s[1];
    sp = (sp) - (0xb4u);
    s[18] = 0x0u;
    { u32 _a = (sp + 0xe8u); r10 = _cfg_rd32(_a); r11 = _cfg_rd32(_a + 4u); }
    _cfg_vcmp_f(s[17], s[18], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_00129624; }
    r0 = s[17];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0012962c; }
L_00129624:;
    /* nop/hint */
    r0 = __h18_call_002bce48(r0, r1, r2, r3);
L_0012962c:;
    _cfg_wr32((r4 + 0x50u), s[16]);
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[2] = _cfg_rd32((r4 + 0x8u));
    r0 = 0x4d4638u;
    s[1] = _cfg_rd32((r4 + 0x48u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[2] = _cfg_rd32((r4 + 0x10u));
    s[4] = _cfg_rd32((r0 + 0xcu));
    s[4] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = _cfg_rd32((r4 + 0x14u));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[5] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[4]));
    if (Z || (N != V)) { s[0] = s[18]; }
    if (Z || (N != V)) { _cfg_wr32((r4 + 0x5cu), s[18]); }
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    if (Z || (N != V)) { goto L_00129688; }
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[16]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x5cu), s[0]);
L_00129688:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = 0x1ff81000u;
    s[1] = 0x3f000000u;
    r5 = (sp) + (0x68u);
    _cfg_wr32((r4 + 0x5cu), s[0]);
    r1 = _cfg_rd8((r0 + 0x84u));
    s[3] = _cfg_rd32(r4);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { s[18] = _cfg_rd32((r0 + 0x80u)); }
    s[1] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x5cu), s[1]);
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x68u), s[0]);
    s[2] = _cfg_rd32((r4 + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[3] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x6cu), s[1]);
    s[2] = _cfg_rd32((r4 + 0x5cu));
    s[3] = _cfg_rd32((r4 + 0x10u));
    s[1] = _cfg_rd32((r4 + 0x50u));
    s[4] = _cfg_rd32((r4 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x24u), s[1]);
    s[2] = _cfg_rd32((r4 + 0x5cu));
    s[3] = _cfg_rd32((r4 + 0x10u));
    s[1] = _cfg_rd32((r4 + 0x50u));
    s[4] = _cfg_rd32(r4);
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x20u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((sp + 0x28u), s[1]);
    _cfg_wr32((sp + 0x70u), s[1]);
    s[1] = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((sp + 0x2cu), s[1]);
    _cfg_wr32((sp + 0x74u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32((sp + 0x30u), s[1]);
    _cfg_wr32((sp + 0x78u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((sp + 0x34u), s[1]);
    _cfg_wr32((sp + 0x7cu), s[1]);
    s[2] = _cfg_rd32((r4 + 0x24u));
    s[1] = _cfg_rd32((r4 + 0x5cu));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x80u), s[3]);
    s[2] = _cfg_rd32((r4 + 0x28u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x84u), s[2]);
    s[4] = _cfg_rd32((r4 + 0x2cu));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x88u), s[1]);
    s[4] = _cfg_rd32((r4 + 0x18u));
    s[3] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x80u), s[3]);
    s[4] = _cfg_rd32((r4 + 0x1cu));
    s[2] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x84u), s[2]);
    s[4] = _cfg_rd32((r4 + 0x20u));
    s[1] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x88u), s[1]);
    s[4] = _cfg_rd32((r4 + 0x3cu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0xa4u), s[3]);
    s[3] = _cfg_rd32((r4 + 0x40u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0xa8u), s[2]);
    s[2] = _cfg_rd32((r4 + 0x44u));
    r0 = (r4) + (0x24u);
    r3 = (sp) + (0x8cu);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    r6 = (sp) + (0x20u);
    _cfg_wr32((sp + 0xacu), s[1]);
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
    r0 = (r4) + (0x30u);
    r3 = (sp) + (0x98u);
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
    r0 = (r4) + (0x24u);
    s[2] = _cfg_rd32((r4 + 0x24u));
    s[1] = _cfg_rd32((r4 + 0x5cu));
    r3 = (sp) + (0x44u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x38u), s[2]);
    s[3] = _cfg_rd32((r4 + 0x28u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x3cu), s[3]);
    s[4] = _cfg_rd32((r4 + 0x2cu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x40u), s[4]);
    s[1] = _cfg_rd32((r4 + 0x18u));
    s[2] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x38u), s[2]);
    s[1] = _cfg_rd32((r4 + 0x1cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x3cu), s[1]);
    s[3] = _cfg_rd32((r4 + 0x20u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0x40u), s[3]);
    s[4] = _cfg_rd32((r4 + 0x3cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0x5cu), s[2]);
    s[2] = _cfg_rd32((r4 + 0x40u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x60u), s[1]);
    s[1] = _cfg_rd32((r4 + 0x44u));
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x64u), s[1]);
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
    r0 = (r4) + (0x30u);
    r3 = (sp) + (0x50u);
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
    r0 = (r4) + (0x10u);
    r1 = (sp) + (0x6cu);
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r0 = (r4) + (0x54u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r0 = r7;
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[3] = _cfg_rd32(r4);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r4 + 0x50u));
    s[4] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[1]));
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    _cfg_wr32((r4 + 0x4cu), s[1]);
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    s[4] = _cfg_rd32(_b + 12u);
    s[5] = _cfg_rd32(_b + 16u);
    }
    r0 = __h18_call_002ad4fc(r0, r1, r2, r3);
    r1 = r11;
    r0 = r7;
    r0 = __h18_call_002bc0b4(r0, r1, r2, r3);
    { u32 _b = r6;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = r9;
    r0 = __h18_call_002ad4fc(r0, r1, r2, r3);
    r1 = r11;
    r0 = r9;
    r0 = __h18_call_002bc0b4(r0, r1, r2, r3);
    r3 = (r5) + (0x3cu);
    r2 = (r5) + (0x30u);
    r1 = (r5) + (0x18u);
    r0 = r8;
    r0 = __h18_call_002b7b70(r0, r1, r2, r3);
    r3 = (r6) + (0x3cu);
    r2 = (r6) + (0x30u);
    r1 = (r6) + (0x18u);
    r0 = r10;
    r0 = __h18_call_002b7b70(r0, r1, r2, r3);
    sp = (sp) + (0xb4u);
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

// DECOMP_FUNC(0x00155208, 824)
// 200 ARM instructions through unconditional pop; 24 trailing data bytes.
extern "C" u32 __h18_lift_00155208(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00155208");
extern "C" u32 __h18_lift_00155208(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    r0 = _cfg_rd8((r0 + 0xc6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155520; }
    r0 = _cfg_rd8((r4 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r4) + (0x110u);
    if (!Z) { r5 = 0x0u; }
    r2 = _cfg_rd16((r0 + 0x2u));
    r1 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!C) { r1 = (r1) + (0x1u); }
    if (!C) { _cfg_wr16((r0 + 0x4u), r1); }
    r2 = ((r1) & 0xFFFFu);
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (C) { r0 = _cfg_rd8((r0 + 0x1u)); }
    if (C) { goto L_00155278; }
    r3 = _cfg_rd8((r0 + 0x1u));
    r6 = _cfg_rd8(r0);
    r0 = (r3) - (r6);
    r0 = (r0) * (r2);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r0 = (r0) + (r6);
    r0 = (r0) & (0xffu);
L_00155278:;
    s[0] = r0;
    s[2] = _cfg_rd32((r4 + 0x100u));
    s[1] = _cfg_rd32((r4 + 0xccu));
    s[3] = 0x3b808081u;
    r0 = _cfg_rd8((r4 + 0x90u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[17] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    if (!Z) { goto L_00155328; }
    r0 = (r4) + (0x90u);
    r0 = __h18_call_00158d80(r0, r1, r2, r3);
    r1 = 0xc2b4cccdu;
    r0 = s[0];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { goto L_00155328; }
    r0 = _cfg_rd32((r4 + 0x134u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155520; }
    r0 = __h18_call_002b4e44(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x134u));
    /* nop */
    r0 = __h18_call_002b4ddc(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0x12cu));
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x134u), r5);
    _cfg_wr8((r4 + 0xc5u), r5);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0xc6u), r5);
    if (Z) { goto L_00155304; }
    r2 = _cfg_rd32((r4 + 0x130u));
    r1 = 0x0u;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_00155304:;
    r0 = _cfg_rd8((r4 + 0xc7u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155520; }
    _cfg_wr8((r4 + 0xc7u), r5);
    r0 = __h18_call_002bb2f0(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r1 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_002ac5d8(r0, r1, r2, r3);
L_00155328:;
    s[0] = 0x0u;
    s[1] = _cfg_rd32((r4 + 0xf4u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00155368; }
    r0 = _cfg_rd32((r4 + 0xfcu));
    r1 = _cfg_rd32((r4 + 0xf8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_00155368; }
    r1 = (r0) - (r1);
    s[0] = r0;
    s[2] = r1;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[3]));
L_00155368:;
    r0 = _cfg_rd8((r4 + 0x126u));
    r1 = _cfg_rd8((r4 + 0x127u));
    s[2] = _cfg_rd32((r4 + 0xf0u));
    r0 = (r0) - (r1);
    s[1] = r0;
    r1 = _cfg_rd8((r4 + 0xc4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[16] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    if (!Z) { goto L_001553a0; }
    r0 = (r4) + (0xacu);
    r0 = __h18_call_00158e9c(r0, r1, r2, r3);
    s[16] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
L_001553a0:;
    s[0] = _cfg_rd32((r4 + 0x118u));
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[0] = _cfg_rd32((r4 + 0x11cu)); }
    if (Z) { goto L_001553d0; }
    s[0] = 0x43800000u;
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = __h18_call_001571c4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x118u), s[16]);
    _cfg_wr32((r4 + 0x11cu), s[0]);
L_001553d0:;
    s[1] = _cfg_rd32((r4 + 0x10cu));
    s[4] = _cfg_rd32((r4 + 0xd0u));
    s[2] = _cfg_rd32((r4 + 0x104u));
    s[3] = _cfg_rd32((r4 + 0xd4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    r0 = _cfg_rd8((r4 + 0xc4u));
    s[16] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    s[18] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    if (!Z) { goto L_00155404; }
    r0 = (r4) + (0xacu);
    r0 = __h18_call_00158e9c(r0, r1, r2, r3);
    s[16] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
L_00155404:;
    s[0] = _cfg_rd32((r4 + 0x108u));
    s[1] = _cfg_rd32((r4 + 0xd8u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    s[19] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    if (Z) { goto L_00155454; }
    r0 = _cfg_rd8((r4 + 0xc8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015543c; }
    { u32 _a = (r4 + 0xf8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r0) + (0x5u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((r4 + 0xf8u), r0);
    if (!Z && (N == V)) { r0 = r1; }
    _cfg_wr32((r4 + 0xf8u), r0);
L_0015543c:;
    r1 = 0x5u;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_00158a60(r0, r1, r2, r3);
    r1 = 0x5u;
    r0 = (r4) + (0x90u);
    r0 = __h18_call_0015701c(r0, r1, r2, r3);
L_00155454:;
    s[0] = _cfg_rd32((r4 + 0xdcu));
    s[1] = 0x3f800000u;
    r0 = (r4) + (0x90u);
    s[20] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r0 = __h18_call_00158d80(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_001572f0(r0, r1, r2, r3);
    s[17] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = _cfg_rd8((r4 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0015549c; }
    r0 = (r4) + (0xacu);
    r0 = __h18_call_00158e9c(r0, r1, r2, r3);
    s[1] = 0x40c00000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_001572f0(r0, r1, r2, r3);
    s[17] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
L_0015549c:;
    r0 = _cfg_rd32((r4 + 0x134u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155520; }
    s[0] = s[17];
    r0 = __h18_call_00157588(r0, r1, r2, r3);
    s[0] = s[18];
    r0 = _cfg_rd32((r4 + 0x134u));
    r0 = __h18_call_00157528(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = _cfg_rd32((r4 + 0x134u));
    r0 = __h18_call_0015743c(r0, r1, r2, r3);
    s[0] = s[19];
    r0 = _cfg_rd32((r4 + 0x134u));
    r0 = __h18_call_001573b0(r0, r1, r2, r3);
    s[0] = s[20];
    r0 = _cfg_rd32((r4 + 0x134u));
    r0 = __h18_call_00157348(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0xcbu));
    r0 = _cfg_rd32((r4 + 0x134u));
    s[0] = _cfg_rd32((r4 + 0xe0u));
    r0 = __h18_call_001573d4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x134u));
    s[0] = _cfg_rd32((r4 + 0xe4u));
    r0 = __h18_call_0015736c(r0, r1, r2, r3);
    r5 = 0x0u;
L_00155500:;
    r0 = _cfg_rd32((r4 + 0x134u));
    r2 = (r4) + ((r5 << 2u));
    r1 = (r5) & (0xffu);
    s[0] = _cfg_rd32((r2 + 0xe8u));
    r0 = __h18_call_0015754c(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (N != V) { goto L_00155500; }
L_00155520:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0023f8f8, 828)
// 202 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_0023f8f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023f8f8");
extern "C" u32 __h18_lift_0023f8f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r6 = 0x0u;
    r0 = 0x400a60u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x1cu);
    r4 = (sp) + (0xcu);
    r1 = _cfg_rd32((sp + 0x38u));
    s[20] = 0x0u;
    _cfg_logic_f((r1) & (0x400u), N, Z);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    s[16] = s[20];
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r1 = (r0) + (0xcu);
    r0 = _cfg_rd32((r0 + 0x14u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((sp + 0x8u), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    if (Z) { goto L_0023fc10; }
    r0 = _cfg_rd32((sp + 0x34u));
    s[21] = 0xbf000000u;
    s[18] = 0x3f000000u;
    s[19] = 0x40200000u;
    r4 = (r0) + (0x1c00u);
    r5 = 0x0u;
    r8 = 0x50u;
    r11 = 0x3cu;
    r4 = (r4) + (0x298u);
L_0023f964:;
    r0 = (sp) + (0xcu);
    r0 = (r0) + ((r5 << 2u));
    r9 = 0x4u;
    s[17] = _cfg_rd32(r0);
L_0023f974:;
    r1 = (r9) + ((r9 << 2u));
    r0 = _cfg_rd32(r4);
    r10 = (r1) + ((r9 << 6u));
    r1 = (r8) + ((r10 << 2u));
    r1 = _cfg_rd32((r0 + r1));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x80u), N, Z); }
    if (Z) { goto L_0023fa38; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_0023fa38; }
    r1 = (r11) + ((r10 << 2u));
    r1 = _cfg_rd8s((r0 + r1));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_0023fa38; }
    r1 = 0x62u;
    r7 = _cfg_rd32((sp + 0x34u));
    r1 = (r1) + ((r10 << 2u));
    r1 = _cfg_rd16s((r0 + r1));
    r0 = r7;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = 0x0u;
L_0023f9cc:;
    r1 = (r7) + ((r0 << 2u));
    r1 = (r1) + (0x2000u);
    r1 = _cfg_rd32((r1 + 0x134u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023f9fc; }
    r1 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_0023f9fc; }
    r0 = (r7) + ((r0 << 2u));
    r0 = (r0) + (0x2000u);
    r0 = _cfg_rd32((r0 + 0x134u));
    goto L_0023fa0c;
L_0023f9fc:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2au, N, Z, C, V);
    if (N != V) { goto L_0023f9cc; }
    r0 = 0x0u;
L_0023fa0c:;
    r2 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x10u));
    r1 = 0x40u;
    r1 = (r1) + ((r10 << 2u));
    r1 = (r1) + (r2);
    r0 = _cfg_rd16((r0 + 0x24u));
    s[1] = _cfg_rd32(r1);
    r6 = (r6) + (0x1u);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
L_0023fa38:;
    r9 = (r9) + (0x1u);
    (void)_cfg_sub_f(r9, 0x36u, N, Z, C, V);
    if (N != V) { goto L_0023f974; }
    r0 = r5;
    r0 = __h18_call_003c1b8c(r0, r1, r2, r3);
    r0 = (r6) - (0x1u);
    s[1] = r0;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[1]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[16]));
    if (Z) { goto L_0023fa94; }
    r0 = sp;
    r0 = (r0) + ((r5 << 2u));
    _cfg_vcmp_f(s[20], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = s[20];
    s[3] = _cfg_rd32(r0);
    if (Z || (N != V)) { s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18])); }
    if (!Z && (N == V)) { s[0] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[21])); }
    if (Z || (N != V)) { s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[17]) * _cfg_f32(s[18]))); }
    goto L_0023faa8;
L_0023fa94:;
    s[0] = s[20];
    r0 = sp;
    r0 = (r0) + ((r5 << 2u));
    s[3] = _cfg_rd32(r0);
    s[1] = s[0];
L_0023faa8:;
    r9 = 0x4u;
L_0023faac:;
    r0 = _cfg_rd32(r4);
    r1 = (r9) + ((r9 << 2u));
    r10 = (r1) + ((r9 << 6u));
    r1 = (r8) + ((r10 << 2u));
    r1 = _cfg_rd32((r0 + r1));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x80u), N, Z); }
    if (Z) { goto L_0023fbe4; }
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { goto L_0023fbe4; }
    r1 = (r11) + ((r10 << 2u));
    r1 = _cfg_rd8s((r0 + r1));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_0023fbe4; }
    r1 = 0x62u;
    r7 = _cfg_rd32((sp + 0x34u));
    r1 = (r1) + ((r10 << 2u));
    s[2] = s[0];
    r1 = _cfg_rd16s((r0 + r1));
    r0 = r7;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = 0x0u;
L_0023fb08:;
    r2 = (r7) + ((r0 << 2u));
    r2 = (r2) + (0x2000u);
    r2 = _cfg_rd32((r2 + 0x134u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023fb38; }
    r2 = _cfg_rd32((r2 + 0x4u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_0023fb38; }
    r0 = (r7) + ((r0 << 2u));
    r0 = (r0) + (0x2000u);
    r0 = _cfg_rd32((r0 + 0x134u));
    goto L_0023fb48;
L_0023fb38:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2au, N, Z, C, V);
    if (N != V) { goto L_0023fb08; }
    r0 = 0x0u;
L_0023fb48:;
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    r3 = _cfg_rd32((r0 + 0x10u));
    if (Z) { goto L_0023fb7c; }
    r2 = _cfg_rd32(r4);
    r1 = _cfg_rd16((r3 + 0x24u));
    r0 = 0x40u;
    r0 = (r0) + ((r10 << 2u));
    s[4] = r1;
    r0 = (r0) + (r2);
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[5] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[18]));
    s[4] = _cfg_rd32(r0);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[4]) * _cfg_f32(s[5])));
L_0023fb7c:;
    r0 = _cfg_rd32(r4);
    s[5] = s[3];
    r1 = 0xcu;
    r0 = (r0) + ((r10 << 2u));
    r1 = (r1) + ((r10 << 2u));
    r2 = 0x40u;
    r2 = (r2) + ((r10 << 2u));
    s[4] = s[2];
    s[2] = s[1];
    _cfg_wr32(r0, s[4]);
    _cfg_wr32((r0 + 0x4u), s[2]);
    _cfg_wr32((r0 + 0x8u), s[5]);
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (r1);
    _cfg_wr32(r0, s[4]);
    _cfg_wr32((r0 + 0x4u), s[2]);
    _cfg_wr32((r0 + 0x8u), s[5]);
    r1 = _cfg_rd16((r3 + 0x24u));
    r0 = _cfg_rd32(r4);
    s[4] = r1;
    r0 = (r0) + (r2);
    s[2] = _cfg_rd32(r0);
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[2]) * _cfg_f32(s[19])));
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[0]));
L_0023fbe4:;
    r9 = (r9) + (0x1u);
    (void)_cfg_sub_f(r9, 0x36u, N, Z, C, V);
    if (N != V) { goto L_0023faac; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0023f964; }
    { u32 _a = (sp + 0x34u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00336704(r0, r1, r2, r3);
    { u32 _a = (sp + 0x34u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    /* nop */
    r0 = __h18_call_0033659c(r0, r1, r2, r3);
L_0023fc10:;
    sp = (sp) + (0x1cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x0036e698, 832)
// 205 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_0036e698(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036e698");
extern "C" u32 __h18_lift_0036e698(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r10 = 0x0u;
    r0 = 0x4213c4u;
    _cfg_wr32(r4, r0);
    r5 = _cfg_rd32((r4 + 0x164u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036e6e0; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x164u), r10);
L_0036e6e0:;
    r1 = _cfg_rd32((r4 + 0x168u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036e704; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x168u), r0);
L_0036e704:;
    { u32 _a = (r4 + 0x150u); u32 _wb = (r4 + 0x150u); r1 = _cfg_rd32(_a); r4 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036e720; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036e720:;
    { u32 _a = (r4 - 0x8u); u32 _wb = (r4 - 0x8u); r1 = _cfg_rd32(_a); r4 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { r0 = __h18_call_0012d8d4(r0, r1, r2, r3); }
    r0 = 0x420e80u;
    r8 = (r4) - (0x148u);
    _cfg_wr32((r4 - 0x148u), r0);
    r9 = _cfg_rd32((r4 - 0x18u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036e7d4; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_0036e798; }
L_0036e758:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036e78c; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036e78c:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_0036e758; }
L_0036e798:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036e7bc; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036e7bc:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x130u), r10);
L_0036e7d4:;
    r3 = _cfg_rd32((r8 + 0xcu));
    r0 = 0x421510u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (0x18u); }
    _cfg_wr32(r8, r0);
    if (!Z) { { u32 _b = r1; r1 = _cfg_rd32(_b + 0u); r2 = _cfg_rd32(_b + 4u); } }
    if (Z) { goto L_0036e884; }
L_0036e7f0:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r1); }
    if (!Z) { (void)_cfg_sub_f(r12, r8, N, Z, C, V); }
    if (!Z) { r1 = (r1) + (0x4u); }
    if (!Z) { goto L_0036e7f0; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_0036e868; }
    r1 = (r0) + (0x4u);
    r4 = (r2) - (r1);
    r2 = _cfg_asr32(r4, 2u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0036e868; }
    r2 = (r4 << 29u); _cfg_logic_f(r2, N, Z);
    if (!N) { goto L_0036e83c; }
    r2 = _cfg_rd32(r1);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r2, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r2); r0 = (r0 + 0x4u); }
L_0036e83c:;
    r2 = _cfg_asr32(r4, 3u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_0036e868; }
L_0036e844:;
    r12 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r12 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0036e844; }
L_0036e868:;
    r1 = _cfg_rd32((r3 + 0x1cu));
    _cfg_wr32((r3 + 0x1cu), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r8 + 0xcu), r10); }
L_0036e884:;
    r9 = _cfg_rd32((r8 + 0x34u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036e91c; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_0036e8e0; }
L_0036e8a0:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036e8d4; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036e8d4:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_0036e8a0; }
L_0036e8e0:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036e904; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036e904:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x34u), r10);
L_0036e91c:;
    { u32 _a = (r8 + 0x28u); u32 _wb = (r8 + 0x28u); r4 = _cfg_rd32(_a); r8 = _wb; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r8 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036e954; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036e954:;
    r0 = (r8) - (0x10u);
    r12 = 0x1u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = r12;
    r3 = (r8) - (0x18u);
    r2 = (r2) - (r0);
    r4 = (r12) + (_cfg_asr32(r2, 2u));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = (r12) + (_cfg_asr32(r2, 2u)); }
    if (Z || (N != V)) { goto L_0036e998; }
L_0036e97c:;
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xcu), r10); }
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0036e97c; }
L_0036e998:;
    r0 = _cfg_rd32((r3 + 0x8u));
    r4 = (r3) + (0x4u);
    _cfg_wr32((r3 + 0xcu), r0);
    r0 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0036e9c4; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0036e9c4:;
    r0 = (r4) - (0x14u);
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

// DECOMP_FUNC(0x00223268, 836)
// 202 ARM instructions through unconditional pop; 28 trailing data bytes.
extern "C" u32 __h18_lift_00223268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00223268");
extern "C" u32 __h18_lift_00223268(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r0 = 0x44dc20u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x14u);
    r9 = _cfg_rd32(r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r8 = r0;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r5 = _cfg_rd32((r4 + 0x8u));
    r11 = 0x51eb851fu;
    r6 = r0;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002232c0; }
    r0 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002232c0; }
    r0 = (r5) * (r0);
    { u64 _p = (static_cast<u64>(r11) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r0 = (((r0 >> 5u)) >= 32u ? 0u : ((r0) >> (((r0 >> 5u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = 0x1u; }
    r5 = (r5) + (r0);
L_002232c0:;
    r0 = (r9) + (0x3000u);
    r0 = (r0) + (0x650u);
    r12 = 0x0u;
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (r5);
    _cfg_wr32(r0, r1);
L_002232d8:;
    r0 = (r4) + ((r12 << 2u));
    r1 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = _cfg_rd32((r0 + 0x24u)); }
    if (!Z) { (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_00223338; }
L_002232f4:;
    r3 = 0x3618u;
    r2 = (r9) + ((r0 << 2u));
    r3 = _cfg_rd32((r3 + r2));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_00223324; }
    r0 = (r9) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x630u);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (r5);
    _cfg_wr32(r0, r1);
    goto L_00223338;
L_00223324:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00223394; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (N != V) { goto L_002232f4; }
L_00223338:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, 0x6u, N, Z, C, V);
    if (N != V) { goto L_002232d8; }
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((sp + 0x4u), r0);
    r10 = _cfg_rd32(r4);
    r0 = _cfg_rd8((r6 + 0x76u));
    r1 = _cfg_rd32((sp + 0x4u));
    r0 = __h18_call_00250f58(r0, r1, r2, r3);
    r0 = (r10) * (r0);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r11)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 5u)) >= 32u ? 31u : (_cfg_asr32(r0, 5u)));
    r4 = (r1) - (_cfg_asr32(r0, 31u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0022337c; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x1u; }
L_0022337c:;
    r0 = 0x1u;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002233dc; }
    goto L_002233b4;
L_00223394:;
    r0 = (r9) + ((r0 << 2u));
    r0 = (r0) + (0x3400u);
    r2 = (r2) + (0x3000u);
    r0 = (r0) + (0x218u);
    r2 = (r2) + (0x630u);
    _cfg_wr32(r0, r1);
    _cfg_wr32(r2, r5);
    goto L_00223338;
L_002233b4:;
    r0 = 0xau;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002233dc; }
    r0 = (r9) + (0x3400u);
    r0 = (r0) + (0x1b4u);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (r4);
    _cfg_wr32(r0, r1);
L_002233dc:;
    s[17] = 0x3f800000u;
    s[18] = 0x3c23d70au;
    s[19] = 0x42c80000u;
    s[20] = 0x3e99999au;
    r7 = 0x0u;
    r11 = (r8) + (0x9100u);
L_002233f4:;
    r0 = (r8) + (r7);
    r4 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r4 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00223578; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00223578; }
    r0 = _cfg_rd32(sp);
    r1 = 0xau;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00223578; }
    r0 = _cfg_rd32(sp);
    r1 = 0x2u;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00223578; }
    r2 = _cfg_rd8s((r11 + 0x8u));
    r0 = _cfg_rd8s((r4 + 0xf0u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z) { goto L_0022347c; }
    r2 = _cfg_rd8s((r11 + 0x9u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd8s((r11 + 0xau)); }
    if (!Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (!Z) { goto L_00223480; }
L_0022347c:;
    r1 = 0x1u;
L_00223480:;
    _cfg_wr32((sp + 0xcu), r1);
    r1 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x10u), r1);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    s[16] = s[17];
    r6 = 0x8u;
    r5 = (r0) + (0x34u);
    r4 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
L_002234a4:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002234d8; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x2fu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002234d8; }
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
L_002234d8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002234a4; }
    r5 = 0x51eb851fu;
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[19]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = (r10) * (r0);
    { u64 _p = (static_cast<u64>(r5) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_rd32((sp + 0x10u));
    r4 = (((r0 >> 5u)) >= 32u ? 0u : ((r4) >> (((r0 >> 5u)) & 31u)));
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd8((r0 + 0x48u));
    r0 = __h18_call_00250f58(r0, r1, r2, r3);
    r0 = (r4) * (r0);
    { u64 _p = (static_cast<u64>(r5) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r0 = (((r0 >> 5u)) >= 32u ? 0u : ((r0) >> (((r0 >> 5u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00223528; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
L_00223528:;
    s[0] = r0;
    r1 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    if (!Z) { goto L_00223548; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
L_00223548:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00223558; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
L_00223558:;
    r1 = _cfg_rd32(sp);
    r1 = _cfg_rd8((r1 + 0x4au));
    r1 = (r9) + ((r1 << 2u));
    r1 = (r1) + (0x3400u);
    r1 = (r1) + (0x1b8u);
    r2 = _cfg_rd32(r1);
    r0 = (r0) + (r2);
    _cfg_wr32(r1, r0);
L_00223578:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x18u, N, Z, C, V);
    if (N != V) { goto L_002233f4; }
    sp = (sp) + (0x14u);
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
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00281adc, 836)
// 205 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_00281adc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00281adc");
extern "C" u32 __h18_lift_00281adc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x34u);
    r0 = _cfg_rd32((r0 + 0x84u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00281e04; }
    r9 = 0x4ea81cu;
    r2 = (r5) + (0x44u);
    r3 = _cfg_rd32((r5 + 0x40u));
    r4 = _cfg_rd32((r5 + 0x4cu));
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r6 = (r9) + (0x104u);
    r8 = _cfg_rd32((r5 + 0x68u));
    _cfg_wr32((r9 + 0x100u), r3);
    _cfg_wr32((r9 + 0x10cu), r4);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = (r9) + (0x110u);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    _cfg_logic_f((r8) & (0x60u), N, Z);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = (r9) + (0x100u);
    s[0] = _cfg_rd32((r9 + 0x100u));
    s[1] = _cfg_rd32((r9 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r9 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r9 + 0x104u));
    s[1] = _cfg_rd32((r9 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r9 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r9 + 0x108u));
    s[1] = _cfg_rd32((r9 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r9 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r9 + 0x11cu));
    s[0] = _cfg_rd32((r9 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r9 + 0x10cu), s[0]);
    { u32 _b = r0;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r9 + 0x10cu));
    _cfg_wr32((sp + 0xcu), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    if (Z) { goto L_00281bbc; }
    _cfg_logic_f((r8) & (0x80000000u), N, Z);
    if (!Z) { goto L_00281bbc; }
    r0 = (r5) + (0x50u);
    r2 = (sp) + (0x20u);
    { u32 _b = r0;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    s[18] = _cfg_rd32(_b + 8u);
    s[19] = _cfg_rd32(_b + 12u);
    }
    r1 = sp;
    r0 = r5;
    r0 = __h18_call_0025cb28(r0, r1, r2, r3);
    r1 = (sp) + (0x20u);
    r0 = r5;
    r0 = __h18_call_002a3bf8(r0, r1, r2, r3);
    r0 = (r5) + (0x50u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    _cfg_wr32(_b + 8u, s[18]);
    _cfg_wr32(_b + 12u, s[19]);
    }
L_00281bbc:;
    r10 = 0x0u;
    r0 = _cfg_rd32((r5 + 0x84u));
    r11 = 0x44ea00u;
    s[0] = _cfg_rd32((r5 + 0x60u));
    r6 = (r0) - (0x1u);
    s[1] = _cfg_rd32((r5 + 0x74u));
    r0 = _cfg_rd32(r11);
    r4 = _cfg_rd32((r5 + 0x8cu));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r7 = (r0) + (0xc0u);
    r0 = (r0) + (0x10c0u);
    r1 = _cfg_rd32((r0 + 0x1ecu));
    r2 = (r1) + (0x1u);
    r0 = (r7) + ((r1 << 2u));
    r7 = (r7) + (0x1000u);
    r0 = (r0) + (0x1000u);
    r7 = (r7) + (0x1ecu);
    r1 = (r7) + ((r1 << 2u));
    r0 = _cfg_rd32((r0 + 0x1f4u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r3 = (r7) + ((r2 << 2u));
    _cfg_wr32(r7, r2);
    _cfg_wr32((r3 + 0x8u), r0);
    r2 = _cfg_rd8((r7 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00281c34; }
    r1 = _cfg_rd32((r7 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r7 + 0x18u), r10);
L_00281c34:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r7 = 0x464110u; }
    if (!Z) { s[17] = 0x40a00000u; }
    if (Z) { goto L_00281db4; }
L_00281c44:;
    r0 = _cfg_rd32((r4 + 0x80u));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00281da8; }
    r0 = _cfg_rd32((r4 + 0x84u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_00281da8; }
    _cfg_logic_f((r8) & (0x80000000u), N, Z);
    if (!Z) { goto L_00281d8c; }
    r0 = _cfg_rd32((r4 + 0x68u));
    _cfg_logic_f((r0) & (0x18u), N, Z);
    if (Z) { goto L_00281d4c; }
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r0 = (r9) + (0x100u);
    lr = (sp) + (0x10u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = _cfg_rd32((r4 + 0x68u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (!Z) { _cfg_wr32((r9 + 0x104u), s[17]); }
    { u32 _b = lr;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r0 = (r9) + (0x110u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r0 = _cfg_rd32((r4 + 0x68u));
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (Z) { goto L_00281cd4; }
    s[1] = _cfg_rd32((r9 + 0x110u));
    s[3] = _cfg_rd32((r9 + 0x114u));
    s[2] = _cfg_rd32((r9 + 0x118u));
    s[0] = _cfg_rd32((r9 + 0x11cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r9 + 0x110u), s[1]);
    _cfg_wr32((r9 + 0x114u), s[3]);
    _cfg_wr32((r9 + 0x118u), s[2]);
    _cfg_wr32((r9 + 0x11cu), s[0]);
L_00281cd4:;
    s[1] = _cfg_rd32((r9 + 0x110u));
    s[0] = _cfg_rd32((r9 + 0x100u));
    r0 = (r9) + (0x100u);
    r3 = (r9) + (0x100u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r12 = (sp) + (0x10u);
    _cfg_wr32((r9 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r9 + 0x104u));
    s[1] = _cfg_rd32((r9 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r9 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r9 + 0x108u));
    s[1] = _cfg_rd32((r9 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r9 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r9 + 0x11cu));
    s[0] = _cfg_rd32((r9 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    { u32 _b = r3;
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
    r1 = (sp) + (0x10u);
    r0 = _cfg_rd32((r4 + 0x90u));
    r2 = _cfg_rd16((r0 + 0x4u));
    r2 = (r2) + ((r2 << 4u));
    r2 = (r7) + ((r2 << 2u));
    r2 = _cfg_rd32((r2 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3); }
L_00281d4c:;
    r0 = _cfg_rd32((r4 + 0x68u));
    _cfg_logic_f((r0) & (0x60u), N, Z);
    if (Z) { goto L_00281d8c; }
    r2 = (sp) + (0x20u);
    r1 = sp;
    r0 = r4;
    r0 = __h18_call_0025cb28(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x90u));
    r1 = (sp) + (0x20u);
    r2 = _cfg_rd16((r0 + 0x4u));
    r2 = (r2) + ((r2 << 4u));
    r2 = (r7) + ((r2 << 2u));
    r2 = _cfg_rd32((r2 + 0x24u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3); }
L_00281d8c:;
    r0 = _cfg_rd32((r4 + 0x90u));
    r1 = _cfg_rd16((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) + ((r1 << 4u));
    r1 = (r7) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00281da8:;
    r4 = _cfg_rd32((r4 + 0xacu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00281c44; }
L_00281db4:;
    r0 = _cfg_rd32((r5 + 0x68u));
    r0 = (r0) & ~(0x80000000u);
    _cfg_wr32((r5 + 0x68u), r0);
    r0 = _cfg_rd32(r11);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_00281e04; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_00281e04:;
    sp = (sp) + (0x34u);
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

// DECOMP_FUNC(0x0034b454, 840)
// 207 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_0034b454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0034b454");
extern "C" u32 __h18_lift_0034b454(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r11 = 0x44ea00u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0xb4u);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[17] = 0xc1300000u;
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32(r11);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r11);
    r0 = _cfg_rd32((r5 + 0x1cu));
    r10 = 0x0u;
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r0 = _cfg_rd32((r0 + 0x18u));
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
    if (Z) { goto L_0034b4cc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_0034b4cc:;
    r4 = _cfg_rd32(r11);
    r1 = 0x0u;
    r0 = 0x1u;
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
    if (Z) { goto L_0034b51c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_0034b51c:;
    r0 = _cfg_rd32((r5 + 0x14u));
    s[16] = 0x3f800000u;
    r6 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0xa0u), s[16]);
    _cfg_wr32((sp + 0xa4u), s[16]);
    _cfg_wr32((sp + 0xa8u), s[16]);
    _cfg_wr32((sp + 0xacu), r0);
    r1 = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_rd32((r1 + 0x8u));
    { u32 _a = r1; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    { u32 _a = (sp + 0x40u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x48u), s[0]);
    r1 = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_rd32((r1 + 0x1cu));
    { u32 _a = (r1 + 0x14u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    { u32 _a = (sp + 0x4cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x54u), s[0]);
    r1 = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_rd32((r1 + 0x30u));
    { u32 _a = (r1 + 0x28u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    { u32 _a = (sp + 0x58u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x60u), s[0]);
    r1 = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_rd32((r1 + 0x44u));
    { u32 _a = (r1 + 0x3cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    { u32 _a = (sp + 0x64u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x6cu), s[0]);
    r0 = _cfg_rd32((r5 + 0x1cu));
    r0 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0034b6fc; }
    r7 = (sp) + (0x70u);
    r8 = 0x10u;
    r9 = 0xcu;
L_0034b5b8:;
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = (r6) + ((r6 << 2u));
    r2 = (r0) + ((r1 << 4u));
    r1 = sp;
    r0 = r5;
    r0 = __h18_call_0023b73c(r0, r1, r2, r3);
    r2 = (sp) + (0x70u);
    r0 = (sp) + (0x40u);
    r12 = 0x4u;
    r3 = 0x0u;
L_0034b5e0:;
    r4 = (sp) + (0x4u);
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[7] = _cfg_rd32((sp + 0x34u));
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[2] = _cfg_rd32(r0);
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[0]));
    { u32 _b = r4;
    s[8] = _cfg_rd32(_b + 0u);
    s[9] = _cfg_rd32(_b + 4u);
    }
    r4 = (sp) + (0x14u);
    s[18] = _cfg_rd32((sp + 0x38u));
    s[6] = _cfg_rd32((sp + 0x3cu));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[0]));
    { u32 _b = r4;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    r4 = (sp) + (0x24u);
    s[19] = _cfg_rd32((sp + 0x30u));
    s[3] = _cfg_rd32((sp + 0xcu));
    s[11] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[0]));
    { u32 _b = r4;
    s[14] = _cfg_rd32(_b + 0u);
    s[15] = _cfg_rd32(_b + 4u);
    }
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[19]) * _cfg_f32(s[2])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[18]) * _cfg_f32(s[1])));
    s[10] = _cfg_rd32(sp);
    s[0] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[0]));
    s[4] = _cfg_rd32((sp + 0x1cu));
    s[13] = _cfg_rd32((sp + 0x10u));
    s[5] = _cfg_rd32((sp + 0x2cu));
    s[17] = _cfg_rd32((sp + 0x20u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[10]) * _cfg_f32(s[2])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[9]) * _cfg_f32(s[1])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[13]) * _cfg_f32(s[2])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[12]) * _cfg_f32(s[1])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[17]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[15]) * _cfg_f32(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[6]));
    r1 = r2;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    r2 = (r2) + (0xcu);
    s[2] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[3]));
    r0 = (r0) + (0xcu);
    s[3] = _cfg_u32(_cfg_f32(s[11]) + _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x8u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    if (!C) { goto L_0034b5e0; }
    r0 = __h18_call_002b03b0(r0, r1, r2, r3);
    r4 = 0x0u;
L_0034b6a4:;
    r1 = (r4) + ((r4 << 2u));
    r0 = (r4) + ((r4 << 1u));
    r2 = (r8) + ((r1 << 2u));
    r3 = (r9) + ((r1 << 2u));
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = (r7) + ((r0 << 2u));
    r2 = (r2) + (r1);
    r1 = (r1) + (r3);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (sp) + (0xa0u);
    s[4] = _cfg_rd32(r2);
    s[3] = _cfg_rd32(r1);
    r0 = __h18_call_00241e74(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0034b6a4; }
    r0 = __h18_call_0025b988(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x1cu));
    r6 = (r6) + (0x1u);
    r0 = _cfg_rd32((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0034b5b8; }
L_0034b6fc:;
    r0 = _cfg_rd32(r11);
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
    if (Z) { goto L_0034b740; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_0034b740:;
    r0 = _cfg_rd32(r11);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_0034b784; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_0034b784:;
    sp = (sp) + (0xb4u);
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

// DECOMP_FUNC(0x00362a98, 844)
// 207 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_00362a98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00362a98");
extern "C" u32 __h18_lift_00362a98(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = 0x420ca8u;
    _cfg_wr32(r4, r0);
    r0 = r4;
    r0 = __h18_call_002377e4(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x174u); u32 _wb = (r4 + 0x174u); r6 = _cfg_rd32(_a); r4 = _wb; }
    r10 = 0x0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00362afc; }
    r1 = _cfg_rd32((r6 + 0xcu));
    r5 = _cfg_rd32((r4 + 0x4u));
    r0 = (r6) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_add_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00362ae8; }
    r0 = _cfg_rd32(r5);
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00362ae8:;
    r0 = _cfg_rd32(r5);
    r1 = r6;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00362afc:;
    r0 = 0x4213f8u;
    r8 = (r4) - (0x174u);
    _cfg_wr32((r4 - 0x174u), r0);
    r4 = _cfg_rd32((r4 - 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00362b3c; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x170u), r10);
L_00362b3c:;
    r0 = 0x420e80u;
    _cfg_wr32(r8, r0);
    r9 = _cfg_rd32((r8 + 0x130u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00362bdc; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_00362ba0; }
L_00362b60:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00362b94; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00362b94:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_00362b60; }
L_00362ba0:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00362bc4; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00362bc4:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x130u), r10);
L_00362bdc:;
    r3 = _cfg_rd32((r8 + 0xcu));
    r0 = 0x421510u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (0x18u); }
    _cfg_wr32(r8, r0);
    if (!Z) { { u32 _b = r1; r1 = _cfg_rd32(_b + 0u); r2 = _cfg_rd32(_b + 4u); } }
    if (Z) { goto L_00362c8c; }
L_00362bf8:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r1); }
    if (!Z) { (void)_cfg_sub_f(r12, r8, N, Z, C, V); }
    if (!Z) { r1 = (r1) + (0x4u); }
    if (!Z) { goto L_00362bf8; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_00362c70; }
    r1 = (r0) + (0x4u);
    r2 = (r2) - (r1);
    r12 = _cfg_asr32(r2, 2u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00362c70; }
    r12 = (r2 << 29u); _cfg_logic_f(r12, N, Z);
    if (!N) { goto L_00362c44; }
    r12 = _cfg_rd32(r1);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
L_00362c44:;
    r2 = _cfg_asr32(r2, 3u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00362c70; }
L_00362c4c:;
    r12 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r12 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00362c4c; }
L_00362c70:;
    r1 = _cfg_rd32((r3 + 0x1cu));
    _cfg_wr32((r3 + 0x1cu), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r8 + 0xcu), r10); }
L_00362c8c:;
    r9 = _cfg_rd32((r8 + 0x34u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00362d24; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_00362ce8; }
L_00362ca8:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00362cdc; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00362cdc:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_00362ca8; }
L_00362ce8:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00362d0c; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00362d0c:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x34u), r10);
L_00362d24:;
    { u32 _a = (r8 + 0x28u); u32 _wb = (r8 + 0x28u); r4 = _cfg_rd32(_a); r8 = _wb; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r8 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00362d5c; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00362d5c:;
    r0 = (r8) - (0x10u);
    r2 = 0x1u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r12 = (r8) - (0x18u);
    r1 = r2;
    r3 = (r3) - (r0);
    r4 = (r2) + (_cfg_asr32(r3, 2u));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r3 = (r2) + (_cfg_asr32(r3, 2u)); }
    if (Z || (N != V)) { goto L_00362da0; }
L_00362d84:;
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xcu), r10); }
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00362d84; }
L_00362da0:;
    r0 = _cfg_rd32((r12 + 0x8u));
    r4 = (r12) + (0x4u);
    _cfg_wr32((r12 + 0xcu), r0);
    r0 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00362dcc; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00362dcc:;
    r0 = (r4) - (0x14u);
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

// DECOMP_FUNC(0x00362f74, 844)
// 207 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_00362f74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00362f74");
extern "C" u32 __h18_lift_00362f74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = 0x420ce4u;
    _cfg_wr32(r4, r0);
    r0 = r4;
    r0 = __h18_call_002377e4(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x174u); u32 _wb = (r4 + 0x174u); r6 = _cfg_rd32(_a); r4 = _wb; }
    r10 = 0x0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00362fd8; }
    r1 = _cfg_rd32((r6 + 0xcu));
    r5 = _cfg_rd32((r4 + 0x4u));
    r0 = (r6) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_add_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00362fc4; }
    r0 = _cfg_rd32(r5);
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00362fc4:;
    r0 = _cfg_rd32(r5);
    r1 = r6;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00362fd8:;
    r0 = 0x4213f8u;
    r8 = (r4) - (0x174u);
    _cfg_wr32((r4 - 0x174u), r0);
    r4 = _cfg_rd32((r4 - 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00363018; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x170u), r10);
L_00363018:;
    r0 = 0x420e80u;
    _cfg_wr32(r8, r0);
    r9 = _cfg_rd32((r8 + 0x130u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_003630b8; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_0036307c; }
L_0036303c:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00363070; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00363070:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_0036303c; }
L_0036307c:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003630a0; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003630a0:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x130u), r10);
L_003630b8:;
    r3 = _cfg_rd32((r8 + 0xcu));
    r0 = 0x421510u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (0x18u); }
    _cfg_wr32(r8, r0);
    if (!Z) { { u32 _b = r1; r1 = _cfg_rd32(_b + 0u); r2 = _cfg_rd32(_b + 4u); } }
    if (Z) { goto L_00363168; }
L_003630d4:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r1); }
    if (!Z) { (void)_cfg_sub_f(r12, r8, N, Z, C, V); }
    if (!Z) { r1 = (r1) + (0x4u); }
    if (!Z) { goto L_003630d4; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_0036314c; }
    r1 = (r0) + (0x4u);
    r2 = (r2) - (r1);
    r12 = _cfg_asr32(r2, 2u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0036314c; }
    r12 = (r2 << 29u); _cfg_logic_f(r12, N, Z);
    if (!N) { goto L_00363120; }
    r12 = _cfg_rd32(r1);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
L_00363120:;
    r2 = _cfg_asr32(r2, 3u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_0036314c; }
L_00363128:;
    r12 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r12 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00363128; }
L_0036314c:;
    r1 = _cfg_rd32((r3 + 0x1cu));
    _cfg_wr32((r3 + 0x1cu), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r8 + 0xcu), r10); }
L_00363168:;
    r9 = _cfg_rd32((r8 + 0x34u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00363200; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_003631c4; }
L_00363184:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003631b8; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003631b8:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_00363184; }
L_003631c4:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003631e8; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003631e8:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x34u), r10);
L_00363200:;
    { u32 _a = (r8 + 0x28u); u32 _wb = (r8 + 0x28u); r4 = _cfg_rd32(_a); r8 = _wb; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r8 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00363238; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00363238:;
    r0 = (r8) - (0x10u);
    r2 = 0x1u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r12 = (r8) - (0x18u);
    r1 = r2;
    r3 = (r3) - (r0);
    r4 = (r2) + (_cfg_asr32(r3, 2u));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r3 = (r2) + (_cfg_asr32(r3, 2u)); }
    if (Z || (N != V)) { goto L_0036327c; }
L_00363260:;
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xcu), r10); }
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00363260; }
L_0036327c:;
    r0 = _cfg_rd32((r12 + 0x8u));
    r4 = (r12) + (0x4u);
    _cfg_wr32((r12 + 0xcu), r0);
    r0 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003632a8; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003632a8:;
    r0 = (r4) - (0x14u);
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

// DECOMP_FUNC(0x00367c68, 844)
// 207 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_00367c68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00367c68");
extern "C" u32 __h18_lift_00367c68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = 0x420f38u;
    _cfg_wr32(r4, r0);
    r0 = r4;
    r0 = __h18_call_002377e4(r0, r1, r2, r3);
    { u32 _a = (r4 + 0x174u); u32 _wb = (r4 + 0x174u); r6 = _cfg_rd32(_a); r4 = _wb; }
    r10 = 0x0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00367ccc; }
    r1 = _cfg_rd32((r6 + 0xcu));
    r5 = _cfg_rd32((r4 + 0x4u));
    r0 = (r6) + (0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_add_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_00367cb8; }
    r0 = _cfg_rd32(r5);
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00367cb8:;
    r0 = _cfg_rd32(r5);
    r1 = r6;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00367ccc:;
    r0 = 0x4213f8u;
    r8 = (r4) - (0x174u);
    _cfg_wr32((r4 - 0x174u), r0);
    r4 = _cfg_rd32((r4 - 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00367d0c; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x170u), r10);
L_00367d0c:;
    r0 = 0x420e80u;
    _cfg_wr32(r8, r0);
    r9 = _cfg_rd32((r8 + 0x130u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00367dac; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_00367d70; }
L_00367d30:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00367d64; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00367d64:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_00367d30; }
L_00367d70:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00367d94; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00367d94:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x130u), r10);
L_00367dac:;
    r3 = _cfg_rd32((r8 + 0xcu));
    r0 = 0x421510u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (0x18u); }
    _cfg_wr32(r8, r0);
    if (!Z) { { u32 _b = r1; r1 = _cfg_rd32(_b + 0u); r2 = _cfg_rd32(_b + 4u); } }
    if (Z) { goto L_00367e5c; }
L_00367dc8:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r1); }
    if (!Z) { (void)_cfg_sub_f(r12, r8, N, Z, C, V); }
    if (!Z) { r1 = (r1) + (0x4u); }
    if (!Z) { goto L_00367dc8; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_00367e40; }
    r1 = (r0) + (0x4u);
    r2 = (r2) - (r1);
    r12 = _cfg_asr32(r2, 2u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00367e40; }
    r12 = (r2 << 29u); _cfg_logic_f(r12, N, Z);
    if (!N) { goto L_00367e14; }
    r12 = _cfg_rd32(r1);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
L_00367e14:;
    r2 = _cfg_asr32(r2, 3u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00367e40; }
L_00367e1c:;
    r12 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r12 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00367e1c; }
L_00367e40:;
    r1 = _cfg_rd32((r3 + 0x1cu));
    _cfg_wr32((r3 + 0x1cu), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r8 + 0xcu), r10); }
L_00367e5c:;
    r9 = _cfg_rd32((r8 + 0x34u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00367ef4; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_00367eb8; }
L_00367e78:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00367eac; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00367eac:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_00367e78; }
L_00367eb8:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00367edc; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00367edc:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x34u), r10);
L_00367ef4:;
    { u32 _a = (r8 + 0x28u); u32 _wb = (r8 + 0x28u); r4 = _cfg_rd32(_a); r8 = _wb; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r8 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00367f2c; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00367f2c:;
    r0 = (r8) - (0x10u);
    r2 = 0x1u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r12 = (r8) - (0x18u);
    r1 = r2;
    r3 = (r3) - (r0);
    r4 = (r2) + (_cfg_asr32(r3, 2u));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r3 = (r2) + (_cfg_asr32(r3, 2u)); }
    if (Z || (N != V)) { goto L_00367f70; }
L_00367f54:;
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xcu), r10); }
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00367f54; }
L_00367f70:;
    r0 = _cfg_rd32((r12 + 0x8u));
    r4 = (r12) + (0x4u);
    _cfg_wr32((r12 + 0xcu), r0);
    r0 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00367f9c; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00367f9c:;
    r0 = (r4) - (0x14u);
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

// DECOMP_FUNC(0x001ed8b4, 848)
// 206 ARM instructions through unconditional pop; 24 trailing data bytes.
extern "C" u32 __h18_lift_001ed8b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001ed8b4");
extern "C" u32 __h18_lift_001ed8b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r5 = 0x44de28u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x1cu);
    r4 = _cfg_rd32((r5 + 0x4u));
    r0 = (r4) + (0x300u);
    r1 = _cfg_rd8((r4 + 0x378u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001edbdc; }
    r0 = _cfg_rd8((r0 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001edbe0; }
    r1 = _cfg_rd32((r5 + 0x8u));
    r11 = 0x44ea00u;
    s[17] = 0x0u;
    r0 = (r4) + (r1);
    s[16] = 0x3f800000u;
    r0 = _cfg_rd8((r0 + 0x34cu));
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001edad8; }
    r0 = 0x0u;
    r0 = __h18_call_0029e260(r0, r1, r2, r3);
    r0 = 0x0u;
    r0 = __h18_call_00299974(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x70u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001edad8; }
    r0 = _cfg_rd8((r4 + 0x71u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001edad8; }
    r8 = _cfg_rd32((r5 + 0x4u));
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r5 = _cfg_rd32(r11);
    r1 = 0x0u;
    r0 = 0x1u;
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
    if (Z) { goto L_001ed988; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_001ed988:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r1 = 0x56u;
    r0 = 0x36u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = 0x59u;
    r0 = 0x36u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(r11);
    s[0] = 0x3e9c28f6u;
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = 0xf1u;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = 0x7u;
    r1 = 0x36u;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r6 = s[0];
    r3 = r6;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xcu));
    r8 = _cfg_rd8s((r8 + 0x49u));
    r1 = 0x0u;
    r9 = _cfg_rd16s(r0);
    r10 = _cfg_rd16s((r0 + 0x2u));
    r0 = 0x3du;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = ((r8 << 3u)) - (r8);
    r1 = (r1) + ((r1 << 1u));
    r8 = (r0) + ((r1 << 2u));
    r0 = r8;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r0 = (r0) * (r10);
    s[1] = 0x3f000000u;
    r1 = _cfg_rd16s((r5 + 0xau));
    s[0] = r0;
    s[4] = s[16];
    r2 = r8;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = (r9) - (r0);
    s[0] = r0;
    r0 = _cfg_rd16s((r5 + 0x8u));
    s[3] = r0;
    r0 = 0x4u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = r6;
    s[1] = r1;
    r1 = (~(0x0u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    s[2] = s[17];
    s[3] = s[2];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r11);
    r5 = (r0) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r0 = _cfg_rd32(r5);
    r1 = (r5) + ((r0 << 2u));
    r0 = (r0) - (0x1u);
    r1 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32(r5, r0);
    r0 = (r5) + ((r0 << 2u));
    r2 = _cfg_rd8((r5 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_001edad0; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_001edad0:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_001edad8:;
    r0 = _cfg_rd8((r4 + 0x55u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001edbdc; }
    r0 = _cfg_rd8((r4 + 0x49u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x72u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001edbdc; }
    r5 = _cfg_rd32(r11);
    r1 = 0x0u;
    r0 = 0x1u;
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
    if (Z) { goto L_001edb48; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_001edb48:;
    s[0] = _cfg_rd32((r4 + 0x374u));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x8u), s[17]);
    _cfg_wr32((sp + 0xcu), s[17]);
    _cfg_wr32((sp + 0x10u), s[17]);
    r0 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x14u), s[16]);
    r0 = __h18_call_002ae2c4(r0, r1, r2, r3);
    r0 = 0xf5u;
    r1 = 0x0u;
    _cfg_wr32(sp, r0);
    r3 = 0xf0u;
    r2 = 0x190u;
    r0 = r1;
    r0 = __h18_call_001c0a88(r0, r1, r2, r3);
    r0 = _cfg_rd32(r11);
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
    if (Z) { goto L_001edbc8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001edbc8:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
L_001edbdc:;
    r0 = 0x0u;
L_001edbe0:;
    sp = (sp) + (0x1cu);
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

// DECOMP_FUNC(0x0012a2a0, 856)
// 209 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_0012a2a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012a2a0");
extern "C" u32 __h18_lift_0012a2a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x13af98u;
    r3 = 0x3u;
    r2 = 0x4u;
    r0 = (sp) + (0xcu);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c5f59u)(r0, r1, r2, r3);
    r5 = 0x4e5290u;
    r4 = 0x465630u;
    r0 = _cfg_rd32(r5);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((sp + 0x14u), r0);
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0012a5dc; }
L_0012a2e8:;
    r0 = (~(0x0u));
    r1 = r0;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = 0x0u;
    r2 = 0x3u;
    r1 = (sp) + (0xcu);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002c42fc(r0, r1, r2, r3);
    r1 = 0x12a310u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0012a5dc; }
    r0 = 0x465644u;
    r0 = __h18_call_002ad470(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0012a378; }
    r3 = 0xf4240u;
    r1 = 0xau;
    r12 = 0x0u;
    r2 = _cfg_asr32(r1, 31u);
    { u64 _p = (static_cast<u64>(r1) * static_cast<u64>(r3)); r0 = static_cast<u32>(_p); r6 = static_cast<u32>(_p >> 32); }
    r2 = r6 + (r2 * r3);
    r1 = r2 + (r1 * r12);
    r0 = __h18_call_002bb490(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd32((r5 + (r0 << 2u)));
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x18" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x18u, r0, r1, r2, r3);
#endif

    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_0012a5d0;
L_0012a378:;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd32((r5 + (r0 << 2u)));
    
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x19" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x19u, r0, r1, r2, r3);
#endif

    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0xcu; }
    if (Z) { goto L_0012a4ac; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0012a3b4; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012a3e4; }
    goto L_0012a5d0;
L_0012a3b4:;
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012a3d0; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012a5d0; }
L_0012a3d0:;
    r0 = 0x465644u;
    r0 = __h18_call_002c4244(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0012a5d0;
L_0012a3e4:;
    /* nop/hint */
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bb440(r0, r1, r2, r3);
    r1 = sp;
    /* nop/hint */
    r0 = __h18_call_0013b3f0(r0, r1, r2, r3);
    r6 = r0;
    /* nop/hint */
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    r0 = (r6) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (N) { goto L_0012a5d0; }
    r0 = _cfg_rd8(sp);
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0012a5c8; case 1u: goto L_0012a45c; case 2u: goto L_0012a45c; case 3u: goto L_0012a4cc; case 4u: goto L_0012a4cc; case 5u: goto L_0012a4cc; case 6u: goto L_0012a4cc; case 7u: goto L_0012a50c; case 8u: goto L_0012a53c; case 9u: goto L_0012a568; case 10u: goto L_0012a57c; case 11u: goto L_0012a5b4; default: break; } }
    goto L_0012a5c8;
L_0012a45c:;
    /* nop/hint */
    r0 = __h18_call_002ad4c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0012a480; }
    r0 = _cfg_rd8(sp);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x2u; }
    r0 = __h18_call_0013b1ec(r0, r1, r2, r3);
L_0012a480:;
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012a49c; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012a5d0; }
L_0012a49c:;
    r0 = _cfg_rd8(sp);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x6u; }
    if (!Z) { r0 = 0x7u; }
L_0012a4ac:;
    /* nop/hint */
    r0 = __h18_call_002ad45c(r0, r1, r2, r3);
    r0 = 0x465644u;
    /* nop/hint */
    r0 = __h18_call_002c4244(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0012a5d0;
L_0012a4cc:;
    r0 = (r0) & (0xffu);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { goto L_0012a4f8; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_0012a4f8; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (!Z) { goto L_0012a4fc; }
L_0012a4f8:;
    r0 = __h18_call_0013b1bc(r0, r1, r2, r3);
L_0012a4fc:;
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012a5d0; }
    goto L_0012a55c;
L_0012a50c:;
    /* nop/hint */
    r0 = __h18_call_0013afa4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0013b1ac(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002bb460(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012a5d0; }
    goto L_0012a55c;
L_0012a53c:;
    /* nop/hint */
    r0 = __h18_call_0013afdc(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002bb470(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012a5d0; }
L_0012a55c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_0012a5d0;
L_0012a568:;
    r0 = 0x0u;
    r0 = __h18_call_002bb470(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0012a5d0;
L_0012a57c:;
    /* nop/hint */
    r0 = __h18_call_002bb6b8(r0, r1, r2, r3);
    r0 = 0x0u;
    r1 = 0x40u;
    r0 = __h18_call_0013b234(r0, r1, r2, r3);
    r1 = 0x12a598u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bb648(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0012a5d0;
L_0012a5b4:;
    r0 = 0x1u;
    r0 = __h18_call_002bb460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0012a5d0;
L_0012a5c8:;
    /* nop/hint */
    r0 = __h18_call_002bce48(r0, r1, r2, r3);
L_0012a5d0:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012a2e8; }
L_0012a5dc:;
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x001527a0, 856)
// 211 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_001527a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001527a0");
extern "C" u32 __h18_lift_001527a0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r7 = (r0) + (0x98u);
    r8 = (r0) + (0x94u);
    r10 = r1;
    r0 = _cfg_rd32((r0 + 0x98u));
    r9 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (Z || (N != V)) { goto L_001527f0; }
L_001527c8:;
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = (r5) + ((r5 << 1u));
    r6 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = __h18_call_002c2430(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x8u), r9);
    r0 = _cfg_rd32(r7);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001527c8; }
L_001527f0:;
    r0 = _cfg_rd32((r7 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00152804; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x4u), r9);
L_00152804:;
    _cfg_wr32(r7, r9);
    { u32 _a = (r8 + 0xcu); u32 _wb = (r8 + 0xcu); r0 = _cfg_rd32(_a); r8 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (Z || (N != V)) { goto L_00152840; }
L_00152818:;
    r1 = _cfg_rd32((r8 + 0x4u));
    r0 = (r5) + ((r5 << 1u));
    r6 = (r1) + ((r0 << 2u));
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = __h18_call_002c2430(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x8u), r9);
    r0 = _cfg_rd32(r8);
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00152818; }
L_00152840:;
    r0 = _cfg_rd32((r8 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00152854; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x4u), r9);
L_00152854:;
    _cfg_wr32(r8, r9);
    r5 = _cfg_rd32((r4 + 0x48u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015288c; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x48u), r9);
L_0015288c:;
    r5 = _cfg_rd32((r4 + 0x4cu));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_001528c0; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4cu), r9);
L_001528c0:;
    r5 = _cfg_rd32((r4 + 0x50u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_001528f4; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x50u), r9);
L_001528f4:;
    r5 = _cfg_rd32((r4 + 0x60u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00152928; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x60u), r9);
L_00152928:;
    r5 = _cfg_rd32((r4 + 0x70u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015295c; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x70u), r9);
L_0015295c:;
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00152970; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), r9);
L_00152970:;
    r0 = _cfg_rd32((r4 + 0x54u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00152984; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x54u), r9);
L_00152984:;
    r0 = _cfg_rd32((r4 + 0x64u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00152998; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x64u), r9);
L_00152998:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001529f4; }
L_001529a8:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r6 = (r0) + ((r5 << 2u));
    r7 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_001529e4; }
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32(r0);
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32(r6, r9);
L_001529e4:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001529a8; }
L_001529f4:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r7 = 0x464af0u;
    r1 = _cfg_rd32(r0);
    r1 = (r1) - (0x1u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_00152a20; }
    r0 = _cfg_rd32((r7 + 0x40u));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r7 + 0x40u), r0);
L_00152a20:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00152aa4; }
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_002a409c(r0, r1, r2, r3); }
    r5 = _cfg_rd32((r4 + 0x4u));
    r0 = 0x4dae3cu;
    r1 = r5;
    r0 = __h18_call_00153134(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    /* nop/hint */
    if (Z) { goto L_00152a84; }
    r0 = _cfg_rd8((r5 + 0x4u));
    _cfg_wr32(r5, r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r5 + 0xcu)); }
    if (Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    _cfg_wr32((r5 + 0x8u), r9);
    r0 = 0x4dae3cu;
    r1 = r6;
    _cfg_wr32((r5 + 0x14u), r9);
    r0 = __h18_call_002b288c(r0, r1, r2, r3);
L_00152a84:;
    r0 = r5;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x38u));
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r0 = (r0) - (0x1u);
    _cfg_wr32((r7 + 0x38u), r0);
    if (!Z) { r0 = r10; }
    if (!Z) { r0 = __h18_call_002b0408(r0, r1, r2, r3); }
L_00152aa4:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x4dae48u;
    r1 = r4;
    _cfg_wr32((r4 + 0x24u), r9);
    r0 = __h18_call_00153134(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00152ad4; }
    r1 = r0;
    r0 = 0x4dae48u;
    r0 = __h18_call_002b288c(r0, r1, r2, r3);
L_00152ad4:;
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x3cu));
    r0 = (r0) - (0x1u);
    _cfg_wr32((r7 + 0x3cu), r0);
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

// DECOMP_FUNC(0x00265e24, 856)
// 206 ARM instructions through unconditional pop; 32 trailing data bytes.
extern "C" u32 __h18_lift_00265e24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00265e24");
extern "C" u32 __h18_lift_00265e24(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r6 = 0x0u;
    r0 = 0x49f91cu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[16] = 0x0u;
    r0 = _cfg_rd8((r0 + 0x22u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00265eb0; }
    r0 = _cfg_rd32((r4 + 0xbcu));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_00265e78; }
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r6);
    r0 = _cfg_rd32((r4 + 0xbcu));
    r0 = __h18_call_002d5780(r0, r1, r2, r3);
L_00265e78:;
    r0 = _cfg_rd32((r4 + 0xd8u));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_00266154; }
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r6);
    r0 = _cfg_rd32((r4 + 0xd8u));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002d5780(r0, r1, r2, r3);
L_00265eb0:;
    r0 = _cfg_rd32((r4 + 0xc8u));
    r7 = 0x3dcccccdu;
    s[17] = 0x3f800000u;
    r5 = 0x1u;
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z || (N != V)) { goto L_00265ef8; }
    r0 = _cfg_rd32((r4 + 0xbcu));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_00265ef8; }
    r1 = (r1) & ~(0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = s[17];
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r5);
    r0 = _cfg_rd32((r4 + 0xbcu));
    r0 = __h18_call_002d5780(r0, r1, r2, r3);
L_00265ef8:;
    r0 = _cfg_rd32((r4 + 0xd8u));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_00265f28; }
    r1 = (r1) & ~(0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = s[17];
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r5);
    r0 = _cfg_rd32((r4 + 0xd8u));
    r0 = __h18_call_002d5780(r0, r1, r2, r3);
L_00265f28:;
    r0 = _cfg_rd8((r4 + 0xbu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00265f48; }
    r0 = _cfg_rd32((r4 + 0xbcu));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_00265fe0; }
    goto L_00266000;
L_00265f48:;
    r0 = _cfg_rd32((r4 + 0xc8u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0xbcu));
    r1 = _cfg_rd32(r0);
    r2 = (r1) & (0x2u);
    if (Z || (N != V)) { goto L_00265f88; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00265fb0; }
    r1 = (r1) & ~(0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = s[17];
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r5);
    r0 = _cfg_rd32((r4 + 0xbcu));
    goto L_00265fac;
L_00265f88:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00265fb0; }
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r6);
    r0 = _cfg_rd32((r4 + 0xbcu));
L_00265fac:;
    r0 = __h18_call_002d5780(r0, r1, r2, r3);
L_00265fb0:;
    r0 = _cfg_rd32((r4 + 0xd8u));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_00266030; }
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r6);
    r0 = _cfg_rd32((r4 + 0xd8u));
    goto L_0026602c;
L_00265fe0:;
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r6);
    r0 = _cfg_rd32((r4 + 0xbcu));
    r0 = __h18_call_002d5780(r0, r1, r2, r3);
L_00266000:;
    r0 = _cfg_rd32((r4 + 0xd8u));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_00266030; }
    r1 = (r1) & ~(0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = s[17];
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r5);
    r0 = _cfg_rd32((r4 + 0xd8u));
L_0026602c:;
    r0 = __h18_call_002d5780(r0, r1, r2, r3);
L_00266030:;
    r7 = 0x447e88u;
    r0 = _cfg_rd32((r4 + 0xbcu));
    r1 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r0 + 0x8u));
    r2 = (r1) + (0x1cu);
    r1 = 0x0u;
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0xc8u));
    s[17] = 0x42480000u;
    r0 = _cfg_rd32((r4 + 0xbcu));
    r1 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = _cfg_rd32((r0 + 0x8u));
    s[2] = s[0];
    s[1] = s[0];
    r0 = __h18_call_0025c0f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xbcu));
    s[0] = _cfg_rd32((r4 + 0xc4u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
    r0 = 0x16bu;
    r5 = 0x0u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x1u; }
    if (!Z) { goto L_002660a8; }
    r0 = 0x176u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x2u; }
L_002660a8:;
    r0 = _cfg_rd32((r4 + 0xbcu));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x38u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002660d4; }
    r0 = _cfg_rd32((r4 + 0xbcu));
    s[0] = s[16];
    r1 = r5;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
L_002660d4:;
    r0 = _cfg_rd32((r4 + 0xd8u));
    r1 = _cfg_rd32(r7);
    r2 = (r1) + (0x1cu);
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x0u;
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    s[0] = s[16];
    r1 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r4 + 0xd8u));
    s[1] = _cfg_rd32((r1 + 0x4cu));
    s[2] = s[0];
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x0u;
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
    s[0] = s[17];
    r0 = _cfg_rd32((r4 + 0xd8u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    s[2] = s[0];
    s[1] = s[0];
    r0 = __h18_call_0025c0f0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xe0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00266154; }
    s[0] = _cfg_rd32((r4 + 0xdcu));
    r0 = _cfg_rd32((r4 + 0xd8u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = s[0];
    s[0] = s[16];
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0xe0u), r6);
L_00266154:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x00257890, 864)
// 213 ARM instructions through unconditional bx; 12 trailing data bytes.
extern "C" u32 __h18_lift_00257890(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00257890");
extern "C" u32 __h18_lift_00257890(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32(sp + 28u, r11);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { r2 = 0xau; }
    if (Z) { goto L_00257994; }
    if (N == V) { goto L_002578e0; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00257994; case 1u: goto L_00257994; case 2u: goto L_00257950; case 3u: goto L_00257958; case 4u: goto L_00257960; case 5u: goto L_00257968; case 6u: goto L_00257970; case 7u: goto L_00257978; case 8u: goto L_00257980; case 9u: goto L_00257988; case 10u: goto L_00257990; default: break; } }
    goto L_00257994;
L_002578e0:;
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (Z) { r2 = 0xfu; }
    if (Z) { goto L_00257994; }
    if (N == V) { goto L_00257920; }
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (Z) { r2 = 0xbu; }
    if (Z) { goto L_00257994; }
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { r2 = 0xcu; }
    if (Z) { goto L_00257994; }
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (Z) { r2 = 0xdu; }
    if (Z) { goto L_00257994; }
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (Z) { r2 = 0xeu; }
    goto L_00257994;
L_00257920:;
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (Z) { r2 = 0x10u; }
    if (Z) { goto L_00257994; }
    (void)_cfg_sub_f(r0, 0x15u, N, Z, C, V);
    if (Z) { r2 = 0x11u; }
    if (Z) { goto L_00257994; }
    (void)_cfg_sub_f(r0, 0x16u, N, Z, C, V);
    if (Z) { r2 = 0x13u; }
    if (Z) { goto L_00257994; }
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (Z) { r2 = 0x12u; }
    goto L_00257994;
L_00257950:;
    r2 = 0x1u;
    goto L_00257994;
L_00257958:;
    r2 = 0x2u;
    goto L_00257994;
L_00257960:;
    r2 = 0x3u;
    goto L_00257994;
L_00257968:;
    r2 = 0x4u;
    goto L_00257994;
L_00257970:;
    r2 = 0x5u;
    goto L_00257994;
L_00257978:;
    r2 = 0x6u;
    goto L_00257994;
L_00257980:;
    r2 = 0x7u;
    goto L_00257994;
L_00257988:;
    r2 = 0x8u;
    goto L_00257994;
L_00257990:;
    r2 = 0x9u;
L_00257994:;
    r3 = 0x43db58u;
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    r0 = r4;
    r12 = r4;
    if (Z) { goto L_00257aec; }
    (void)_cfg_sub_f(r1, 0x7u, N, Z, C, V);
    if (N == V) { goto L_002579d8; }
    r0 = (r2) + ((r2 << 3u));
    r2 = (r0) + (r3);
    r0 = _cfg_rd8((r3 + r0));
    r6 = _cfg_rd8((r2 + 0x1u));
    r7 = _cfg_rd8((r2 + 0x2u));
    r12 = _cfg_rd8((r2 + 0x3u));
    r8 = _cfg_rd8((r2 + 0x4u));
    r9 = _cfg_rd8((r2 + 0x5u));
    goto L_00257a20;
L_002579d8:;
    (void)_cfg_sub_f(r1, 0xeu, N, Z, C, V);
    r0 = (r2) + ((r2 << 3u));
    if (N == V) { goto L_00257a04; }
    r2 = (r0) + (r3);
    r0 = _cfg_rd8((r2 + 0x3u));
    r6 = _cfg_rd8((r2 + 0x4u));
    r7 = _cfg_rd8((r2 + 0x5u));
    r12 = _cfg_rd8((r2 + 0x6u));
    r8 = _cfg_rd8((r2 + 0x7u));
    r9 = _cfg_rd8((r2 + 0x8u));
    goto L_00257a20;
L_00257a04:;
    r2 = (r0) + (r3);
    r12 = 0x0u;
    r0 = _cfg_rd8((r2 + 0x6u));
    r6 = _cfg_rd8((r2 + 0x7u));
    r7 = _cfg_rd8((r2 + 0x8u));
    r8 = r12;
    r9 = r12;
L_00257a20:;
    r2 = (r12) - (r0);
    r12 = 0x92492493u;
    r10 = (r2 << 12u);
    r2 = 0x0u;
    r3 = r2;
    { u64 _p = ((static_cast<u64>(r10) << 32) | static_cast<u64>(r3)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r12)) * static_cast<s64>(static_cast<s32>(r10))); r3 = static_cast<u32>(_p); r10 = static_cast<u32>(_p >> 32); }
    r4 = r2;
    r5 = r1;
    r11 = r1;
    r3 = r4;
    { u64 _p = ((static_cast<u64>(r11) << 32) | static_cast<u64>(r3)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r12)) * static_cast<s64>(static_cast<s32>(r5))); r3 = static_cast<u32>(_p); r11 = static_cast<u32>(_p >> 32); }
    r3 = _cfg_asr32(r11, 2u);
    r3 = (r3) - (_cfg_asr32(r11, 31u));
    r11 = _cfg_asr32(r10, 2u);
    r3 = (r3) - ((r3 << 3u));
    r3 = (r3) + (r5);
    r10 = (r11) - (_cfg_asr32(r10, 31u));
    r3 = (r10) * (r3);
    r0 = (r0) + (_cfg_asr32(r3, 12u));
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = r1;
    { u64 _p = ((static_cast<u64>(r0) << 32) | static_cast<u64>(r4)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r12)) * static_cast<s64>(static_cast<s32>(r1))); r4 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r4 = (r8) - (r6);
    r8 = (r4 << 12u);
    r4 = r2;
    { u64 _p = ((static_cast<u64>(r8) << 32) | static_cast<u64>(r4)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r12)) * static_cast<s64>(static_cast<s32>(r8))); r4 = static_cast<u32>(_p); r8 = static_cast<u32>(_p >> 32); }
    r5 = r0;
    r0 = _cfg_asr32(r0, 2u);
    r0 = (r0) - (_cfg_asr32(r5, 31u));
    r4 = _cfg_asr32(r8, 2u);
    r0 = (r0) - ((r0 << 3u));
    r0 = (r0) + (r1);
    r4 = (r4) - (_cfg_asr32(r8, 31u));
    r5 = r1;
    r0 = (r4) * (r0);
    r4 = r2;
    { u64 _p = ((static_cast<u64>(r5) << 32) | static_cast<u64>(r4)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r12)) * static_cast<s64>(static_cast<s32>(r1))); r4 = static_cast<u32>(_p); r5 = static_cast<u32>(_p >> 32); }
    r4 = (r9) - (r7);
    r0 = (r6) + (_cfg_asr32(r0, 12u));
    r4 = (r4 << 12u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    { u64 _p = ((static_cast<u64>(r4) << 32) | static_cast<u64>(r2)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r12)) * static_cast<s64>(static_cast<s32>(r4))); r2 = static_cast<u32>(_p); r4 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r5, 2u);
    r2 = (r2) - (_cfg_asr32(r5, 31u));
    r2 = (r2) - ((r2 << 3u));
    r1 = (r1) + (r2);
    r2 = _cfg_asr32(r4, 2u);
    r2 = (r2) - (_cfg_asr32(r4, 31u));
    r1 = (r2) * (r1);
    r1 = (r7) + (_cfg_asr32(r1, 12u));
    goto L_00257bc8;
L_00257aec:;
    (void)_cfg_sub_f(r1, 0x9u, N, Z, C, V);
    if (N == V) { goto L_00257b18; }
    r0 = (r2) + ((r2 << 3u));
    r2 = (r0) + (r3);
    r4 = _cfg_rd8((r3 + r0));
    r0 = _cfg_rd8((r2 + 0x1u));
    r12 = _cfg_rd8((r2 + 0x2u));
    r6 = _cfg_rd8((r2 + 0x3u));
    r5 = _cfg_rd8((r2 + 0x4u));
    r2 = _cfg_rd8((r2 + 0x5u));
    goto L_00257b50;
L_00257b18:;
    (void)_cfg_sub_f(r1, 0xeu, N, Z, C, V);
    if (N == V) { goto L_00257b44; }
    r0 = (r2) + ((r2 << 3u));
    r3 = (r3) + (r0);
    r6 = 0x0u;
    r4 = _cfg_rd8((r3 + 0x3u));
    r0 = _cfg_rd8((r3 + 0x4u));
    r12 = _cfg_rd8((r3 + 0x5u));
    r5 = r6;
    r2 = r6;
    goto L_00257b50;
L_00257b44:;
    r6 = 0x0u;
    r5 = r6;
    r2 = r6;
L_00257b50:;
    r3 = (r6) - (r4);
    r6 = 0x38e38e39u;
    r7 = (r3 << 12u);
    r2 = (r2) - (r12);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r6)) * static_cast<s64>(static_cast<s32>(r1))); r8 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r6)) * static_cast<s64>(static_cast<s32>(r7))); r8 = static_cast<u32>(_p); r7 = static_cast<u32>(_p >> 32); }
    r8 = _cfg_asr32(r3, 1u);
    r3 = (r8) - (_cfg_asr32(r3, 31u));
    r8 = (0x0u) - (r3);
    r3 = _cfg_asr32(r7, 1u);
    r8 = (r8) + ((r8 << 3u));
    r3 = (r3) - (_cfg_asr32(r7, 31u));
    r1 = (r1) + (r8);
    r2 = (r2 << 12u);
    r3 = (r3) * (r1);
    r3 = (r4) + (_cfg_asr32(r3, 12u));
    r4 = (r5) - (r0);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    r4 = (r4 << 12u);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r6)) * static_cast<s64>(static_cast<s32>(r4))); r5 = static_cast<u32>(_p); r4 = static_cast<u32>(_p >> 32); }
    r5 = _cfg_asr32(r4, 1u);
    r4 = (r5) - (_cfg_asr32(r4, 31u));
    r4 = (r4) * (r1);
    r0 = (r0) + (_cfg_asr32(r4, 12u));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r6)) * static_cast<s64>(static_cast<s32>(r2))); r4 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r4 = _cfg_asr32(r2, 1u);
    r2 = (r4) - (_cfg_asr32(r2, 31u));
    r1 = (r2) * (r1);
    r1 = (r12) + (_cfg_asr32(r1, 12u));
L_00257bc8:;
    r2 = (r3 << 24u);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    sp += 32u;
    r0 = (r2) + ((r0 << 16u));
    r0 = (r0) + ((r1 << 8u));
    r0 = (r0) + (0xffu);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003650cc, 868)
// 204 ARM instructions through unconditional pop; 52 trailing data bytes.
extern "C" u32 __h18_lift_003650cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003650cc");
extern "C" u32 __h18_lift_003650cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r5 = r0;
    r0 = r1; _cfg_logic_f(r0, N, Z);
    r4 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x20u);
    _cfg_wr32((r5 + 0x18u), r1);
    if (Z) { goto L_003653f0; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = __h18_call_003e36c0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    s[16] = _cfg_rd32(r0);
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r0 + 0x4u));
    r0 = 0x472094u;
    s[2] = 0x3f000000u;
    r6 = 0x803f0041u;
    r2 = 0xf0068u;
    _cfg_wr32(r0, s[16]);
    r0 = 0x472098u;
    _cfg_wr32(r0, s[0]);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = s[0];
    r0 = s[1];
    r3 = ((r1) & 0xFFFFu);
    r12 = ((r0) & 0xFFFFu);
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[1] = _cfg_rd32(r4);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    r0 = s[0];
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r7 = (r0 << 9u);
    r8 = (r0 << 1u);
    r7 = (r7 >> 9u);
    if (!Z) { r1 = 0x800000u; }
    r0 = (r0) & ~(0x80000000u); _cfg_logic_f(r0, N, Z);
    r8 = (r8 >> 24u);
    if (Z) { r7 = (r7 >> 7u); }
    if (Z) { goto L_003651d0; }
    r0 = _cfg_sub_f(r8, 0x40u, N, Z, C, V);
    r7 = (r7 >> 7u);
    if (N) { goto L_003651dc; }
    (void)_cfg_sub_f(r0, 0x7fu, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x7f0000u; }
    if (!Z && (N == V)) { goto L_003651dc; }
L_003651d0:;
    r8 = (r0) & (0x7fu);
    r0 = (r7) | (r1);
    r1 = (r0) | ((r8 << 16u));
L_003651dc:;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[3] = _cfg_rd32(r4);
    s[1] = 0x40000000u;
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[3]));
    r0 = s[0];
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r6 = (r0 << 1u);
    if (!Z) { r1 = 0x40000000u; }
    r7 = (r6 >> 24u);
    r6 = (r0 << 9u);
    r0 = (r0) & ~(0x80000000u); _cfg_logic_f(r0, N, Z);
    r6 = (r6 >> 9u);
    if (Z) { goto L_0036522c; }
    r0 = _cfg_sub_f(r7, 0x40u, N, Z, C, V);
    if (N) { goto L_00365238; }
    (void)_cfg_sub_f(r0, 0x7fu, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x3f800000u; }
    if (!Z && (N == V)) { goto L_00365238; }
L_0036522c:;
    r7 = (r0) & (0x7fu);
    r0 = (r6) | (r1);
    r1 = (r0) | ((r7 << 23u));
L_00365238:;
    r0 = (r1 << 1u);
    _cfg_wr32((sp + 0x8u), r0);
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[3] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    r0 = s[0];
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r6 = (r0 << 1u);
    r7 = (r0 << 9u);
    if (!Z) { r1 = 0x800000u; }
    r0 = (r0) & ~(0x80000000u); _cfg_logic_f(r0, N, Z);
    r7 = (r7 >> 9u);
    r6 = (r6 >> 24u);
    if (Z) { r6 = 0x0u; }
    if (Z) { r0 = (r7 >> 7u); }
    if (Z) { goto L_00365294; }
    r6 = _cfg_sub_f(r6, 0x40u, N, Z, C, V);
    r0 = (r7 >> 7u);
    if (N) { goto L_003652a0; }
    (void)_cfg_sub_f(r6, 0x7fu, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x7f0000u; }
    if (!Z && (N == V)) { goto L_003652a0; }
L_00365294:;
    r6 = (r6) & (0x7fu);
    r0 = (r0) | (r1);
    r1 = (r0) | ((r6 << 16u));
L_003652a0:;
    _cfg_wr32((sp + 0xcu), r1);
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
    r0 = s[0];
    r6 = (r0) & (0x80000000u); _cfg_logic_f(r6, N, Z);
    r1 = (r0 << 1u);
    r7 = (r0 << 9u);
    if (!Z) { r6 = 0x40000000u; }
    r0 = (r0) & ~(0x80000000u); _cfg_logic_f(r0, N, Z);
    r7 = (r7 >> 9u);
    r1 = (r1 >> 24u);
    if (Z) { goto L_003652ec; }
    r0 = _cfg_sub_f(r1, 0x40u, N, Z, C, V);
    if (N) { goto L_003652f8; }
    (void)_cfg_sub_f(r0, 0x7fu, N, Z, C, V);
    if (!Z && (N == V)) { r6 = 0x3f800000u; }
    if (!Z && (N == V)) { goto L_003652f8; }
L_003652ec:;
    r1 = (r0) & (0x7fu);
    r0 = (r7) | (r6);
    r6 = (r0) | ((r1 << 23u));
L_003652f8:;
    r7 = (sp) + (0x18u);
    r0 = (r6 << 1u);
    r6 = 0x4652a0u;
    r1 = (r3) | ((r12 << 16u));
    _cfg_wr32((sp + 0x10u), r0);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = sp;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002a258c(r0, r1, r2, r3);
    _cfg_wr32(r6, r0);
    s[4] = _cfg_rd32((r4 + 0x10u));
    s[1] = 0x3f800000u;
    s[2] = 0x0u;
    s[3] = _cfg_rd32((r4 + 0x14u));
    _cfg_vcmp_f(s[4], s[1], N, Z, C, V);
    s[0] = s[2];
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[1]; }
    if (!Z && (N == V)) { goto L_00365350; }
    _cfg_vcmp_f(s[4], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { s[0] = s[4]; }
L_00365350:;
    _cfg_vcmp_f(s[3], s[1], N, Z, C, V);
    r0 = 0x4720f4u;
    /* vmrs apsr_nzcv, fpscr */
    _cfg_wr32(r0, s[0]);
    if (!Z && (N == V)) { goto L_00365374; }
    _cfg_vcmp_f(s[3], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[1] = s[2]; }
    if (C) { s[1] = s[3]; }
L_00365374:;
    r0 = 0x4720f8u;
    _cfg_wr32(r0, s[1]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    r0 = s[0];
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r3 = (r0 << 9u);
    r2 = (r0 << 1u);
    r3 = (r3 >> 9u);
    if (!Z) { r1 = 0x800000u; }
    r0 = (r0) & ~(0x80000000u); _cfg_logic_f(r0, N, Z);
    r2 = (r2 >> 24u);
    if (Z) { r2 = (r3 >> 7u); }
    if (Z) { goto L_003653c0; }
    r0 = _cfg_sub_f(r2, 0x40u, N, Z, C, V);
    r2 = (r3 >> 7u);
    if (N) { goto L_003653cc; }
    (void)_cfg_sub_f(r0, 0x7fu, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x7f0000u; }
    if (!Z && (N == V)) { goto L_003653cc; }
L_003653c0:;
    r3 = (r0) & (0x7fu);
    r0 = (r2) | (r1);
    r1 = (r0) | ((r3 << 16u));
L_003653cc:;
    r0 = 0x4720a0u;
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = 0x4720ecu;
    r0 = _cfg_rd16((r0 + 0xau));
    _cfg_wr32(r1, r0);
L_003653f0:;
    sp = (sp) + (0x20u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x0026fd14, 872)
// 209 ARM instructions through unconditional pop; 36 trailing data bytes.
extern "C" u32 __h18_lift_0026fd14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fd14");
extern "C" u32 __h18_lift_0026fd14(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r5 = 0x0u;
    r7 = r0;
    r6 = r5;
    r4 = r5;
L_0026fd2c:;
    r0 = 0xffu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x80u, N, Z, C, V);
    if (N != V) { goto L_0026fd2c; }
    r0 = _cfg_rd8(r7);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r5 = _cfg_rd8((r7 + 0x1u)); }
    if (Z) { r6 = _cfg_rd8((r7 + 0x2u)); }
    r0 = 0xffu;
    if (Z) { goto L_0026fd68; }
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0026fd7c;
L_0026fd68:;
    /* nop */
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0xeu, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V); }
    if (Z) { goto L_0026fddc; }
L_0026fd7c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026fd98; }
    r0 = 0x571u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0026fdc0; }
L_0026fd98:;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = 0x570u;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_0026fda8:;
    r0 = 0xffu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r6, 0x8u, N, Z, C, V); }
    if (!Z) { goto L_0026fde4; }
    goto L_0026fe48;
L_0026fdc0:;
    r2 = 0x1u;
    r1 = r2;
    r0 = 0x570u;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0026fda8;
L_0026fddc:;
    r0 = 0xffu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
L_0026fde4:;
    r4 = 0x572u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026fe04; }
    r0 = (r4) | (_cfg_asr32(r4, 10u));
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0026fe2c; }
L_0026fe04:;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_0026fe14:;
    r0 = 0xffu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x5u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r6, 0x6u, N, Z, C, V); }
    if (!Z) { goto L_0026fe50; }
    goto L_0026feb4;
L_0026fe2c:;
    r2 = 0x1u;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0026fe14;
L_0026fe48:;
    r0 = 0xffu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
L_0026fe50:;
    r4 = 0x574u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026fe70; }
    r0 = (r4) | (_cfg_asr32(r4, 6u));
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0026fe98; }
L_0026fe70:;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_0026fe80:;
    r0 = 0xffu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x7u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_0026febc; }
    goto L_0026ff20;
L_0026fe98:;
    r2 = 0x1u;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0026fe80;
L_0026feb4:;
    r0 = 0xffu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
L_0026febc:;
    r4 = 0x576u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026fedc; }
    r0 = (r4) | (_cfg_asr32(r4, 4u));
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0026ff04; }
L_0026fedc:;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_0026feec:;
    r0 = 0xffu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_0026ff28; }
    goto L_0026ff8c;
L_0026ff04:;
    r2 = 0x1u;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0026feec;
L_0026ff20:;
    r0 = 0xffu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
L_0026ff28:;
    r4 = 0x578u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026ff48; }
    r0 = (r4) | (_cfg_asr32(r4, 10u));
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0026ff70; }
L_0026ff48:;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_0026ff58:;
    r0 = 0xffu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0xcu, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_0026ff94; }
    goto L_0026ffc4;
L_0026ff70:;
    r2 = 0x1u;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0026ff58;
L_0026ff8c:;
    r0 = 0xffu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
L_0026ff94:;
    r4 = 0x57au;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0026ffb4; }
    r0 = (r4) | (_cfg_asr32(r4, 5u));
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0026fffc; }
L_0026ffb4:;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_0026ffc4:;
    r0 = 0xffu;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x648u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0xffu; }
    (void)_cfg_sub_f(r5, 0xdu, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V); }
    if (Z) { goto L_00270054; }
    r5 = 0x57cu;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027002c; }
    goto L_00270018;
L_0026fffc:;
    r2 = 0x1u;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_0026ffc4;
L_00270018:;
    r0 = 0x57du;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00270040; }
L_0027002c:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r2 = 0x1u;
    r1 = 0x0u;
    return __h18_call_002899c4(r0, r1, r2, r3);
L_00270040:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    r2 = 0x1u;
    r1 = r2;
    return __h18_call_002899c4(r0, r1, r2, r3);
L_00270054:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_00197d2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00197d2c"); // 0x00197d2c
extern "C" u32 __h18_call_00186948(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00186948"); // 0x00186948
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_00190890(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00190890"); // 0x00190890
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_0029af60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029af60"); // 0x0029af60
extern "C" u32 __h18_call_002bcfcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bcfcc"); // 0x002bcfcc
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002b9708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9708"); // 0x002b9708
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
// DECOMP_FUNC(0x001ad8ec, 892)
extern "C" u32 __h18_lift_001ad8ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001ad8ec");
extern "C" u32 __h18_lift_001ad8ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x43dd50u;
    r4 = 0x44ea00u;
    sp = (sp) - (0x4cu);
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r4);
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
    if (Z) { goto L_001ad95c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001ad95c:;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001adb94; case 1u: goto L_001ad9e8; case 2u: goto L_001ad9e8; case 3u: goto L_001ad9e8; case 4u: goto L_001ad9e8; case 5u: goto L_001ad9e8; case 6u: goto L_001ad9e8; case 7u: goto L_001ad9e8; case 8u: goto L_001ad9e8; case 9u: goto L_001ad9e8; case 10u: goto L_001ad9e8; case 11u: goto L_001ad9e8; case 12u: goto L_001ad9e8; case 13u: goto L_001ad9e8; case 14u: goto L_001ad9e8; case 15u: goto L_001ad9e8; case 16u: goto L_001ad9e8; case 17u: goto L_001ad9fc; case 18u: goto L_001ad9fc; case 19u: goto L_001ad9fc; case 20u: goto L_001ada10; case 21u: goto L_001ada10; case 22u: goto L_001ada10; case 23u: goto L_001ad9e8; case 24u: goto L_001ad9e8; case 25u: goto L_001ad9e8; case 26u: goto L_001ad9e8; case 27u: goto L_001ad9e8; case 28u: goto L_001ad9e8; case 29u: goto L_001ad9e8; case 30u: goto L_001ad9e8; default: break; } }
    goto L_001adb94;
L_001ad9e8:;
    /* nop/hint */
    r0 = __h18_call_00197d2c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001adb94;
L_001ad9fc:;
    /* nop/hint */
    r0 = __h18_call_00186948(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001adb94;
L_001ada10:;
    r0 = _cfg_rd8((r5 + 0x5f0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = __h18_call_00197d2c(r0, r1, r2, r3); }
    r0 = 0x43dd50u;
    r9 = 0x44ea00u;
    s[0] = 0x3e99999au;
    r5 = _cfg_rd32(r0);
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x8u);
    r4 = r0;
    _cfg_wr32((sp + 0x48u), r0);
    r6 = s[0];
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r8 = r0;
    r0 = r4;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = 0x97eu;
    r4 = r0;
    r0 = _cfg_rd8((r5 + 0x5f0u));
    r10 = _cfg_rd16((r1 + r5));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x92u; }
    if (Z) { r0 = __h18_call_00190890(r0, r1, r2, r3); }
    r11 = 0x97u;
    r5 = (r8) + (r6);
    r3 = r5;
    r2 = 0x57u;
    r1 = 0x29u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r5;
    r2 = 0x58u;
    r1 = 0x29u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r5;
    r2 = 0x59u;
    r1 = 0x29u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0xa1u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r5;
    r2 = 0x51u;
    r1 = 0x29u;
    r0 = 0x2u;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = 0x54u;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x8u));
    r0 = _cfg_rd16s((r0 + 0xau));
    r3 = 0xa6u;
    r1 = (r1) + (r5);
    r2 = (r0) + (r4);
    r0 = r10;
    r0 = __h18_call_0029af60(r0, r1, r2, r3);
    r1 = 0x55u;
    r0 = 0x29u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x0u;
    r0 = r10;
    r0 = __h18_call_002bcfcc(r0, r1, r2, r3);
    r2 = r0;
    r1 = (0x1adb38u) + (0x11cu);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = _cfg_rd16s((r6 + 0xau));
    r2 = (sp) + (0x8u);
    r0 = (r0) + (r5);
    r1 = (r1) + (r4);
    s[0] = r0;
    s[1] = r1;
    s[4] = 0x3f800000u;
    r1 = (~(0x0u));
    s[3] = 0x0u;
    r0 = 0x3u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = 0x3ec00000u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    s[0] = 0x3e8f5c29u;
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd32((sp + 0x48u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_001adb94:;
    r5 = 0x44ea00u;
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
    if (Z) { goto L_001adbdc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001adbdc:;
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
    if (Z) { goto L_001adc24; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001adc24:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    sp = (sp) + (0x4cu);
    r0 = 0x0u;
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


// DECOMP_FUNC(0x0021446c, 892)
// 215 ARM instructions through unconditional pop; 32 trailing data bytes.
extern "C" u32 __h18_lift_0021446c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0021446c");
extern "C" u32 __h18_lift_0021446c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r0 = 0x44dc20u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x14u);
    r9 = _cfg_rd32(r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r8 = r0;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0xd641u;
    r2 = _cfg_rd8((r4 + 0x3cu));
    r11 = 0x51eb851fu;
    r1 = (r0) + (0x1u);
    _cfg_wr8((r0 + r9), r2);
    r0 = _cfg_rd8((r4 + 0x3du));
    _cfg_wr8((r1 + r9), r0);
    r5 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002144dc; }
    r0 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002144dc; }
    r0 = (r5) * (r0);
    { u64 _p = (static_cast<u64>(r11) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r0 = (((r0 >> 5u)) >= 32u ? 0u : ((r0) >> (((r0 >> 5u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = 0x1u; }
    r5 = (r5) + (r0);
L_002144dc:;
    r0 = (r9) + (0x3000u);
    r0 = (r0) + (0x650u);
    r12 = 0x0u;
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (r5);
    _cfg_wr32(r0, r1);
L_002144f4:;
    r1 = _cfg_rd32((r4 + (r12 << 2u)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00214558; }
    r0 = (r4) + ((r12 << 2u));
    r5 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_00214558; }
L_00214514:;
    r3 = 0x3618u;
    r2 = (r9) + ((r0 << 2u));
    r3 = _cfg_rd32((r3 + r2));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_00214544; }
    r0 = (r9) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x630u);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (r5);
    _cfg_wr32(r0, r1);
    goto L_00214558;
L_00214544:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_002145cc; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00214514; }
L_00214558:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, 0x6u, N, Z, C, V);
    if (N != V) { goto L_002144f4; }
    { u32 _a = (r4 + 0x34u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    r1 = (r0) + ((r1 >> 30u));
    r10 = _cfg_asr32(r10, (_cfg_asr32(r1, 2u)) >= 32u ? 31u : (_cfg_asr32(r1, 2u)));
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00214588; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r10 = 0x1u; }
L_00214588:;
    r0 = _cfg_rd8((r6 + 0x76u));
    r1 = _cfg_rd32((sp + 0x4u));
    r0 = __h18_call_00250f58(r0, r1, r2, r3);
    r0 = (r10) * (r0);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r11)) * static_cast<s64>(static_cast<s32>(r0))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 5u)) >= 32u ? 31u : (_cfg_asr32(r0, 5u)));
    r4 = (r1) - (_cfg_asr32(r0, 31u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002145b4; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x1u; }
L_002145b4:;
    r0 = 0x1u;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00214614; }
    goto L_002145ec;
L_002145cc:;
    r0 = (r9) + ((r0 << 2u));
    r0 = (r0) + (0x3400u);
    r2 = (r2) + (0x3000u);
    r0 = (r0) + (0x218u);
    r2 = (r2) + (0x630u);
    _cfg_wr32(r0, r1);
    _cfg_wr32(r2, r5);
    goto L_00214558;
L_002145ec:;
    r0 = 0xau;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00214614; }
    r0 = (r9) + (0x3400u);
    r0 = (r0) + (0x1b4u);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (r4);
    _cfg_wr32(r0, r1);
L_00214614:;
    s[17] = 0x3f800000u;
    s[18] = 0x3c23d70au;
    s[19] = 0x42c80000u;
    s[20] = 0x3e99999au;
    r7 = 0x0u;
    r11 = (r8) + (0x9100u);
L_0021462c:;
    r0 = (r8) + (r7);
    r4 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r4 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002147b0; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002147b0; }
    r0 = _cfg_rd32(sp);
    r1 = 0xau;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002147b0; }
    r0 = _cfg_rd32(sp);
    r1 = 0x2u;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002147b0; }
    r2 = _cfg_rd8s((r11 + 0x8u));
    r0 = _cfg_rd8s((r4 + 0xf0u));
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z) { goto L_002146b4; }
    r2 = _cfg_rd8s((r11 + 0x9u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z) { r2 = _cfg_rd8s((r11 + 0xau)); }
    if (!Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (!Z) { goto L_002146b8; }
L_002146b4:;
    r1 = 0x1u;
L_002146b8:;
    _cfg_wr32((sp + 0xcu), r1);
    r1 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x10u), r1);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    s[16] = s[17];
    r6 = 0x8u;
    r5 = (r0) + (0x34u);
    r4 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
L_002146dc:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00214710; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x2fu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00214710; }
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
L_00214710:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002146dc; }
    r5 = 0x51eb851fu;
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[19]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = (r10) * (r0);
    { u64 _p = (static_cast<u64>(r5) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r1 = _cfg_rd32((sp + 0x10u));
    r4 = (((r0 >> 5u)) >= 32u ? 0u : ((r4) >> (((r0 >> 5u)) & 31u)));
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd8((r0 + 0x48u));
    r0 = __h18_call_00250f58(r0, r1, r2, r3);
    r0 = (r4) * (r0);
    { u64 _p = (static_cast<u64>(r5) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r0 = (((r0 >> 5u)) >= 32u ? 0u : ((r0) >> (((r0 >> 5u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00214760; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
L_00214760:;
    s[0] = r0;
    r1 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    if (!Z) { goto L_00214780; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
L_00214780:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00214790; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
L_00214790:;
    r1 = _cfg_rd32(sp);
    r1 = _cfg_rd8((r1 + 0x4au));
    r1 = (r9) + ((r1 << 2u));
    r1 = (r1) + (0x3400u);
    r1 = (r1) + (0x1b8u);
    r2 = _cfg_rd32(r1);
    r0 = (r0) + (r2);
    _cfg_wr32(r1, r0);
L_002147b0:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0021462c; }
    sp = (sp) + (0x14u);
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
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a8670, 892)
// 220 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_003a8670(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a8670");
extern "C" u32 __h18_lift_003a8670(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = (r0) + (0x400u);
    r5 = 0x0u;
    sp = (sp) - (0x84u);
    r8 = r5;
    r7 = (r7) + (0x1a8u);
    r0 = (r0) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r7) + ((r0 << 5u));
    r9 = 0x0u;
    r0 = _cfg_rd16((r0 + 0x4u));
    _cfg_wr32(sp, r9);
    r1 = _cfg_rd8s((r4 + 0x94u));
    r2 = 0x0u;
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r1, 0x64u, N, Z, C, V);
    r1 = _cfg_rd8((r4 + 0x5a5u));
    r0 = ((r0) & 0xFFFFu);
    if (N == V) { r3 = 0x1u; }
    if (N != V) { r3 = 0x0u; }
    r0 = __h18_call_0029d100(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = (0x0u) - (r0);
    r0 = __h18_call_0029e8c0(r0, r1, r2, r3);
    r0 = __h18_call_00276550(r0, r1, r2, r3);
    r11 = r0;
    r0 = (r4) + (0x400u);
    r6 = (r4) + (0x500u);
    r0 = (r0) + (0x15cu);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd16s((r6 + 0xa8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a871c; }
    r0 = __h18_call_0027f10c(r0, r1, r2, r3);
    r5 = r0;
    r0 = __h18_call_00256750(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r8 = r0;
    if (!Z) { goto L_003a871c; }
    r0 = _cfg_rd32(sp);
    r0 = _cfg_rd8s((r0 + 0x12u));
    r5 = r0;
L_003a871c:;
    /* nop/hint */
    r0 = __h18_call_0026c8a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r10 = 0x5u;
    if (Z) { goto L_003a878c; }
    r1 = (r4) + (0x14u);
    r0 = 0x9u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_0029e2b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = (r4) + (0xa500u);
    if (Z) { r1 = 0x1u; }
    if (Z) { _cfg_wr16((r0 + 0xb4u), r1); }
    if (!Z) { _cfg_wr16((r0 + 0xb4u), r10); }
    r1 = _cfg_rd16s((r0 + 0xb4u));
    r0 = (r4) + (0xdcu);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r6 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_0029cee4(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x590u));
    /* nop/hint */
    r0 = __h18_call_002339e8(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    sp = (sp) + (0x84u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_002339ac(r0, r1, r2, r3);
L_003a878c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a88e4; }
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002337a0(r0, r1, r2, r3);
    r0 = (r7) + ((r0 << 5u));
    r2 = 0x0u;
    r0 = _cfg_rd16((r0 + 0x4u));
    _cfg_wr32(sp, r9);
    r1 = _cfg_rd8((r4 + 0x5a5u));
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = _cfg_rd8s((r4 + 0x94u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    r0 = ((r5) & 0xFFFFu);
    if (N == V) { r3 = 0x1u; }
    if (N != V) { r3 = 0x0u; }
    r0 = __h18_call_0029d100(r0, r1, r2, r3);
    r1 = r0;
    r3 = 0x0u;
    r2 = (~(0x0u));
    r0 = 0x18u;
    r0 = __h18_call_0029f088(r0, r1, r2, r3);
    r1 = ((r5) & 0xFFFFu);
    r0 = r4;
    r0 = __h18_call_003a80e8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a8858; }
    r0 = ((r5) & 0xFFFFu);
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x8u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r0 = ((r5) & 0xFFFFu);
    r1 = 0x1u;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x10u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x5a0u));
    r1 = 0x0u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r4 = (r4) + (0x14u);
    r0 = 0x3u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    goto L_003a88c4;
L_003a8858:;
    r0 = 0xa5b0u;
    r1 = 0x0u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003a88ac; case 1u: goto L_003a8888; case 2u: goto L_003a8890; case 3u: goto L_003a8898; case 4u: goto L_003a88a0; case 5u: goto L_003a88a8; default: break; } }
    goto L_003a88ac;
L_003a8888:;
    r1 = 0x2u;
    goto L_003a88ac;
L_003a8890:;
    r1 = 0x1u;
    goto L_003a88ac;
L_003a8898:;
    r1 = 0x3u;
    goto L_003a88ac;
L_003a88a0:;
    r1 = 0x4u;
    goto L_003a88ac;
L_003a88a8:;
    r1 = 0x5u;
L_003a88ac:;
    r0 = _cfg_rd32((r4 + 0x5a0u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r10);
    r4 = (r4 + 0x14u);
    r0 = 0x9eu;
    _cfg_wr32((r4 + 0x4u), r9);
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
L_003a88c4:;
    r0 = 0x1u;
    r0 = __h18_call_002356d4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    sp = (sp) + (0x84u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_00232a48(r0, r1, r2, r3);
L_003a88e4:;
    r5 = 0x323232ffu;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a894c; }
    r0 = _cfg_rd8((r6 + 0xa4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_0029cee4(r0, r1, r2, r3); }
    r1 = r5;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r4) + (0xdcu);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r4 = (r4) + (0x14u);
    r0 = 0xbu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002329dc(r0, r1, r2, r3);
    sp = (sp) + (0x84u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_0026c7e8(r0, r1, r2, r3);
L_003a894c:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a89d8; }
    r1 = 0x43d9c8u;
    r0 = (~(0x0u));
    _cfg_wr32((r1 + 0x4u), r0);
    r1 = 0x0u;
    r0 = 0xfu;
    r0 = __h18_call_0029e63c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x7u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop/hint */
    r0 = __h18_call_0029e5c8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029e48c(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_002a0f68(r0, r1, r2, r3);
    r4 = (r4) + (0x14u);
    r0 = 0x6u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = r5;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    sp = (sp) + (0x84u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_00232a48(r0, r1, r2, r3);
L_003a89d8:;
    sp = (sp) + (0x84u);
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

// DECOMP_FUNC(0x00120054, 900)
// 224 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_00120054(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00120054");
extern "C" u32 __h18_lift_00120054(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    sp = (sp) - (0x68u);
    r0 = _cfg_rd32(r1);
    r2 = 0x4u;
    r1 = 0x28u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd32((sp + 0x4cu));
    r9 = 0x0u;
    _cfg_wr32((sp + 0x44u), r9);
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) & ~(0xc0000000u);
    _cfg_wr32((sp + 0x4cu), r0);
    r0 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((sp + 0x40u), r9);
    _cfg_wr32((sp + 0x48u), r9);
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) & ~(0xc0000000u);
    _cfg_wr32((sp + 0x10u), r9);
    _cfg_wr32((sp + 0x14u), r9);
    _cfg_wr32((sp + 0x18u), r9);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd8(r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001201f8; }
    r5 = _cfg_rd32((r6 + 0x4u));
    r0 = r4;
    r8 = (sp) + (0x40u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r7 = sp;
    if (Z) { r0 = r9; }
    _cfg_wr32(sp, r4);
    if (Z) { _cfg_wr32((sp + 0x4u), r9); }
    if (Z) { goto L_00120104; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (((r5 << 4u)) >= 32u ? 0u : ((r1) << (((r5 << 4u)) & 31u)));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
L_00120104:;
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r8, r7, N, Z, C, V);
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    r0 = (r0) & ~(0xc0000000u);
    _cfg_wr32((sp + 0xcu), r0);
    if (Z) { goto L_00120154; }
    r12 = _cfg_rd32((sp + 0x44u));
    { u32 _a = sp; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (sp + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((sp + 0x4u), r12);
    r12 = _cfg_rd32((sp + 0x48u));
    _cfg_wr32((sp + 0x8u), r12);
    r12 = _cfg_rd32((sp + 0x4cu));
    _cfg_wr32((sp + 0xcu), r12);
    r12 = _cfg_rd32((sp + 0x40u));
    { u32 _a = (sp + 0x48u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    { u32 _a = (sp + 0x40u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    _cfg_wr32(sp, r12);
L_00120154:;
    r0 = sp;
    r0 = __h18_call_002b539c(r0, r1, r2, r3);
    r5 = _cfg_rd32((r6 + 0x4u));
    r0 = r4;
    r8 = (sp) + (0x10u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r7 = sp;
    if (Z) { r0 = r9; }
    _cfg_wr32(sp, r4);
    if (Z) { _cfg_wr32((sp + 0x4u), r9); }
    if (Z) { goto L_00120198; }
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (((r5 << 4u)) >= 32u ? 0u : ((r1) << (((r5 << 4u)) & 31u)));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
L_00120198:;
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r8, r7, N, Z, C, V);
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    r0 = (r0) & ~(0xc0000000u);
    _cfg_wr32((sp + 0xcu), r0);
    if (Z) { goto L_001201f0; }
    r5 = (sp) + (0x4u);
    r12 = _cfg_rd32((sp + 0x14u));
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r5 = (sp) + (0x14u);
    _cfg_wr32((sp + 0x4u), r12);
    r12 = _cfg_rd32((sp + 0x18u));
    r3 = _cfg_rd32(sp);
    _cfg_wr32((sp + 0x8u), r12);
    r12 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((sp + 0xcu), r12);
    r12 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((sp + 0x10u), r3);
    _cfg_wr32(sp, r12);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
L_001201f0:;
    r0 = sp;
    goto L_001202c8;
L_001201f8:;
    r0 = (sp) + (0x20u);
    r1 = (sp) + (0x40u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r9);
    }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    r2 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((sp + 0x28u), r9);
    r2 = (r2) & (0xc0000000u);
    r2 = (r2) & ~(0xc0000000u);
    r2 = (r2) | (0x40000000u);
    _cfg_wr32((sp + 0x2cu), r2);
    if (Z) { goto L_00120260; }
    r12 = _cfg_rd32((sp + 0x44u));
    r3 = _cfg_rd32((sp + 0x24u));
    r0 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((sp + 0x24u), r12);
    r12 = _cfg_rd32((sp + 0x48u));
    _cfg_wr32((sp + 0x48u), r9);
    r1 = r4;
    _cfg_wr32((sp + 0x28u), r12);
    r12 = _cfg_rd32((sp + 0x4cu));
    _cfg_wr32((sp + 0x4cu), r0);
    r0 = (sp) + (0x40u);
    _cfg_wr32((sp + 0x2cu), r12);
    r12 = _cfg_rd32((sp + 0x40u));
    _cfg_wr32((sp + 0x20u), r12);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
L_00120260:;
    r0 = (sp) + (0x20u);
    r0 = __h18_call_002b539c(r0, r1, r2, r3);
    r0 = (sp) + (0x20u);
    r1 = (sp) + (0x10u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r9);
    }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    r2 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((sp + 0x28u), r9);
    r2 = (r2) & (0xc0000000u);
    r2 = (r2) & ~(0xc0000000u);
    r2 = (r2) | (0x40000000u);
    _cfg_wr32((sp + 0x2cu), r2);
    if (Z) { goto L_001202c4; }
    r12 = _cfg_rd32((sp + 0x14u));
    r0 = _cfg_rd32((sp + 0x24u));
    r5 = (sp) + (0x14u);
    _cfg_wr32((sp + 0x24u), r12);
    r12 = _cfg_rd32((sp + 0x18u));
    r1 = r9;
    _cfg_wr32((sp + 0x28u), r12);
    r12 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((sp + 0x2cu), r12);
    r12 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((sp + 0x10u), r4);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r12);
    }
L_001202c4:;
    r0 = (sp) + (0x20u);
L_001202c8:;
    r0 = __h18_call_002b539c(r0, r1, r2, r3);
    r5 = r10; _cfg_logic_f(r5, N, Z);
    if (Z) { goto L_001203b4; }
    r0 = _cfg_rd32((sp + 0x40u));
    _cfg_wr32((sp + 0x30u), r0);
    r0 = _cfg_rd32((sp + 0x44u));
    _cfg_wr32((sp + 0x44u), r9);
    _cfg_wr32((sp + 0x34u), r0);
    r0 = _cfg_rd32((sp + 0x48u));
    _cfg_wr32((sp + 0x48u), r9);
    _cfg_wr32((sp + 0x38u), r0);
    r0 = _cfg_rd32((sp + 0x4cu));
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = (r0) & (0xc0000000u);
    _cfg_wr32((sp + 0x4cu), r0);
    r0 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((sp + 0x50u), r0);
    r0 = _cfg_rd32((sp + 0x14u));
    _cfg_wr32((sp + 0x14u), r9);
    _cfg_wr32((sp + 0x54u), r0);
    r0 = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((sp + 0x18u), r9);
    _cfg_wr32((sp + 0x58u), r0);
    r0 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((sp + 0x5cu), r0);
    r0 = (r0) & (0xc0000000u);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = 0x4212e8u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    r1 = _cfg_rd32((sp + 0x30u));
    _cfg_wr32((r5 + 0x8u), r1);
    r1 = _cfg_rd32((sp + 0x34u));
    _cfg_wr32((r5 + 0xcu), r1);
    r1 = _cfg_rd32((sp + 0x38u));
    _cfg_wr32((r5 + 0x10u), r1);
    r1 = _cfg_rd32((sp + 0x3cu));
    _cfg_wr32((r5 + 0x14u), r1);
    r0 = _cfg_rd32((sp + 0x3cu));
    _cfg_wr32((sp + 0x34u), r9);
    _cfg_wr32((sp + 0x38u), r9);
    r0 = (r0) & (0xc0000000u);
    _cfg_wr32((sp + 0x3cu), r0);
    r1 = _cfg_rd32((sp + 0x50u));
    _cfg_wr32((r5 + 0x18u), r1);
    r1 = _cfg_rd32((sp + 0x54u));
    _cfg_wr32((r5 + 0x1cu), r1);
    r1 = _cfg_rd32((sp + 0x58u));
    _cfg_wr32((r5 + 0x20u), r1);
    r1 = _cfg_rd32((sp + 0x5cu));
    _cfg_wr32((r5 + 0x24u), r1);
    r0 = _cfg_rd32((sp + 0x5cu));
    _cfg_wr32((sp + 0x54u), r9);
    _cfg_wr32((sp + 0x58u), r9);
    r0 = (r0) & (0xc0000000u);
    _cfg_wr32((sp + 0x5cu), r0);
    r0 = (sp) + (0x50u);
    r0 = __h18_call_002b539c(r0, r1, r2, r3);
    r0 = (sp) + (0x30u);
    r0 = __h18_call_002b539c(r0, r1, r2, r3);
L_001203b4:;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002b539c(r0, r1, r2, r3);
    r0 = (sp) + (0x40u);
    /* nop/hint */
    r0 = __h18_call_002b539c(r0, r1, r2, r3);
    sp = (sp) + (0x68u);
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

// DECOMP_FUNC(0x003986c8, 900)
// 214 ARM instructions through unconditional pop; 44 trailing data bytes.
extern "C" u32 __h18_lift_003986c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003986c8");
extern "C" u32 __h18_lift_003986c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r5 = (r4) + (0x104u);
    r0 = 0x405038u;
    r6 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x1cu);
    { u32 _a = r0; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0xd4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r0 + 0x8u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0xdcu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r0 + 0x10u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0xe4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r0 + 0x18u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0xecu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r0 + 0x20u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0xf4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r0 + 0x28u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0xfcu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = (r0) + (0x30u);
    r2 = (r4) + (0x100u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r7 = (r2) + (0x24u);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r0) + (0x38u);
    r5 = (r4) + (0x10cu);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r0) + (0x40u);
    r5 = (r4) + (0x114u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r0) + (0x48u);
    r5 = (r4) + (0x11cu);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r0) + (0x50u);
    r5 = (r4) + (0x600u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = _cfg_rd32((r0 + 0x5cu));
    r0 = _cfg_rd32((r0 + 0x58u));
    _cfg_wr32((r2 + 0x2cu), r0);
    _cfg_wr32((r2 + 0x30u), r3);
    _cfg_wr8((r4 + 0x649u), r1);
    _cfg_wr8(r4, r6);
    _cfg_wr8((r4 + 0x1u), r6);
    _cfg_wr32((r4 + 0x4u), r6);
    _cfg_wr32((r4 + 0x10u), r6);
    _cfg_wr32((r4 + 0x14u), r6);
    _cfg_wr8((r4 + 0x20u), r6);
    _cfg_wr8((r4 + 0x28u), r6);
    _cfg_wr8((r4 + 0x29u), r6);
    _cfg_wr8((r4 + 0x22u), r6);
    _cfg_wr16((r4 + 0x2cu), r6);
    _cfg_wr16((r4 + 0x2eu), r6);
    _cfg_wr8((r4 + 0x2au), r6);
    _cfg_wr8((r4 + 0x2bu), r6);
    _cfg_wr32((r4 + 0xa4u), r6);
    _cfg_wr32((r4 + 0xa8u), r6);
    _cfg_wr32((r4 + 0xacu), r6);
    _cfg_wr8((r4 + 0x944u), r6);
    r0 = _cfg_rd8s((r5 + 0x49u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_add_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_003987fc; }
    r0 = __h18_call_002bd3ec(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r4 + 0xb0u), r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0xb4u), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0xb8u), r1);
    r1 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r4 + 0xbcu), r1);
    r0 = _cfg_rd16((r0 + 0x10u));
    _cfg_wr16((r4 + 0xc0u), r0);
L_003987fc:;
    r0 = _cfg_rd8((r5 + 0x49u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00398834; }
    r0 = __h18_call_002891c8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r4 + 0xb0u), r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0xb4u), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0xb8u), r1);
    r1 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r4 + 0xbcu), r1);
    r0 = _cfg_rd16((r0 + 0x10u));
    _cfg_wr16((r4 + 0xc0u), r0);
L_00398834:;
    r0 = _cfg_rd8((r5 + 0x49u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0039886c; }
    r0 = __h18_call_0024bd4c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r4 + 0xb0u), r1);
    r1 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r4 + 0xb4u), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0xb8u), r1);
    r1 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r4 + 0xbcu), r1);
    r0 = _cfg_rd16((r0 + 0x10u));
    _cfg_wr16((r4 + 0xc0u), r0);
L_0039886c:;
    r0 = _cfg_rd32((r4 + 0xb0u));
    _cfg_wr32((r4 + 0xc2u), r0);
    r0 = _cfg_rd32((r4 + 0xb4u));
    _cfg_wr32((r4 + 0xc6u), r0);
    r0 = _cfg_rd32((r4 + 0xb8u));
    _cfg_wr32((r4 + 0xcau), r0);
    r0 = _cfg_rd32((r4 + 0xbcu));
    _cfg_wr32((r4 + 0xceu), r0);
    r0 = _cfg_rd16((r4 + 0xc0u));
    _cfg_wr16((r4 + 0xd2u), r0);
    r0 = 0x2eu;
    r0 = __h18_call_002c4e28(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x2eu;
    r0 = __h18_call_002c5ab8(r0, r1, r2, r3);
    r7 = 0x1u;
    r3 = 0xfu;
    r2 = 0x7u;
    r1 = 0x69u;
    r0 = (r4) + (0x580u);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r3 = 0x3u;
    r0 = (r4) + (0x400u);
    r2 = 0x1u;
    r1 = r3;
    r0 = (r0) + (0x1e4u);
    _cfg_wr32(sp, r7);
    _cfg_wr32((sp + 0x4u), r7);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = (0x3988f0u) + (0x134u);
    /* nop */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    r5 = (r4) + (0x400u);
    _cfg_wr32((r4 + 0x64cu), r0);
    r5 = (r5) + (0x24cu);
    r0 = (0x398908u) + (0x12cu);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x650u), r0);
    r1 = _cfg_rd32(r5);
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x654u), r0);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x25cu);
    r5 = r0;
    r0 = __h18_call_002c3344(r0, r1, r2, r3);
    r1 = 0x4056fcu;
    r0 = 0x70u;
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x14u), r1);
    r2 = 0x24u;
    _cfg_wr32((sp + 0xcu), r6);
    _cfg_wr32((sp + 0x10u), r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = (r1) - (0x24u);
    r2 = 0x18u;
    r1 = (r3) - (0x18u);
    r0 = r5;
    _cfg_wr32((sp + 0x8u), r6);
    r0 = __h18_call_002c32f8(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x27cu);
    s[0] = s[16];
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x2eu;
    r6 = r0;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r6;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x308u);
    r3 = r5;
    r2 = 0x0u;
    r1 = 0x2eu;
    r6 = r0;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = r6;
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    s[0] = s[16];
    r0 = (r4) + (0x400u);
    r3 = r5;
    r0 = (r0) + (0x394u);
    r2 = 0x0u;
    r1 = 0x2eu;
    r5 = r0;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bdb2c(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = r5;
    r0 = __h18_call_002af854(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_0028d974(r0, r1, r2, r3);
    r1 = 0x940u;
    r0 = 0x95u;
    _cfg_wr16((r1 + r4), r0);
    sp = (sp) + (0x1cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x002b5498, 904)
// 217 ARM instructions through unconditional pop; 36 trailing data bytes.
extern "C" u32 __h18_lift_002b5498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5498");
extern "C" u32 __h18_lift_002b5498(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = 0x1u;
    r10 = 0x0u;
    r7 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r5 = r2;
    { u32 _b = r0;
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r6 = (r4) + (0x3cu);
    r0 = 0x421510u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x14u), r10);
    _cfg_wr32((r4 + 0x18u), r10);
    _cfg_wr32((r4 + 0x1cu), r10);
    r1 = _cfg_rd32((r4 + 0x20u));
    r0 = 0x3u;
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r4 + 0x20u), r1);
    _cfg_wr32((r4 + 0x28u), r10);
    _cfg_wr8((r4 + 0x2cu), r8);
    _cfg_wr8((r4 + 0x30u), r8);
    _cfg_wr32((r4 + 0x38u), r0);
    _cfg_wr32((r4 + 0x34u), r10);
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    _cfg_wr32((r4 + 0xcu), r10);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    if (Z) { goto L_002b5518; }
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = (r0) & (0x1u);
    _cfg_wr8((r4 + 0x30u), r1);
L_002b5518:;
    r0 = 0x420e80u;
    r6 = (r4) + (0x4cu);
    _cfg_wr32(r4, r0);
    r0 = __h18_call_002acbd8(r0, r1, r2, r3);
    r1 = r0;
    r0 = r6;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r9 = 0x801u;
    _cfg_wr32((r6 + 0x30u), s[16]);
    _cfg_wr32((r6 + 0x34u), s[16]);
    _cfg_wr32((r6 + 0x38u), s[16]);
    _cfg_wr32((r6 + 0x3cu), r9);
    r6 = (r4) + (0xbcu);
    r0 = __h18_call_002acbd8(r0, r1, r2, r3);
    r1 = r0;
    r0 = r6;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x30u), s[16]);
    _cfg_wr32((r6 + 0x34u), s[16]);
    _cfg_wr32((r6 + 0x38u), s[16]);
    _cfg_wr32((r6 + 0x3cu), r9);
    r6 = (r4) + (0xfcu);
    r0 = __h18_call_002acbd8(r0, r1, r2, r3);
    r1 = r0;
    r0 = r6;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x12cu), r10);
    _cfg_wr32((r4 + 0x130u), r10);
    _cfg_wr8((r4 + 0x134u), r8);
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r6 = (r4) + (0x138u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    if (Z) { goto L_002b57dc; }
    r1 = (r5) + (0x30u);
    r6 = (r4) + (0x7cu);
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x4cu);
    s[2] = 0x4222f983u;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = (r5) + (0x3cu);
    s[3] = _cfg_rd32((r5 + 0x44u));
    r3 = 0x47800000u;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[3] = 0x0u;
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    _cfg_vcmp_f(s[1], s[3], N, Z, C, V);
    if (!C) { r6 = 0x1u; }
    if (C) { r6 = 0x0u; }
    r2 = s[0];
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[3], N, Z, C, V);
    if (!C) { r7 = 0x1u; }
    if (C) { r7 = 0x0u; }
    /* vmrs apsr_nzcv, fpscr */
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[2])));
    s[3] = 0x47800000u;
    if (!C) { r8 = 0x1u; }
    if (C) { r8 = 0x0u; }
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (N != V) { goto L_002b5638; }
L_002b5628:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r2 = s[0];
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (N == V) { goto L_002b5628; }
L_002b5638:;
    r2 = s[1];
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (N != V) { goto L_002b5654; }
L_002b5644:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r2 = s[1];
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (N == V) { goto L_002b5644; }
L_002b5654:;
    r2 = s[2];
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (N != V) { goto L_002b5670; }
L_002b5660:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r2 = s[2];
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (N == V) { goto L_002b5660; }
L_002b5670:;
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r2 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r3 = ((r2) & 0xFFFFu);
    r2 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r2 = ((r2) & 0xFFFFu);
    r12 = s[3];
    s[3] = r3;
    r3 = (r3) & (0xffu);
    r12 = ((r12) & 0xFFFFu);
    r9 = (r12) & (0xffu);
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r2;
    r2 = (r2) & (0xffu);
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r12;
    r12 = 0x407fc0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    r2 = (r12) + ((r2 << 4u));
    r3 = (r12) + ((r3 << 4u));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    r12 = (r12) + ((r9 << 4u));
    s[6] = _cfg_rd32(r2);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[4] = _cfg_rd32((r2 + 0x4u));
    r2 = (r2) + (0x8u);
    s[7] = _cfg_rd32(r12);
    s[5] = _cfg_rd32((r12 + 0x4u));
    r12 = (r12) + (0x8u);
    { u32 _b = r2;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    { u32 _b = r3;
    s[3] = _cfg_rd32(_b + 0u);
    r3 = _b + 4u;
    }
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    { u32 _b = r3;
    s[8] = _cfg_rd32(_b + 0u);
    s[9] = _cfg_rd32(_b + 4u);
    s[10] = _cfg_rd32(_b + 8u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[1]) * _cfg_f32(s[12])));
    { u32 _b = r12;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[9])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[0]) * _cfg_f32(s[10])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[2]) * _cfg_f32(s[13])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { s[6] = _cfg_u32((-_cfg_f32(s[6]))); }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { s[7] = _cfg_u32((-_cfg_f32(s[7]))); }
    s[2] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[5]));
    s[11] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[9] = _cfg_u32((-_cfg_f32(s[6])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    s[10] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[7]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[7]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[4]));
    _cfg_wr32((r0 + 0x20u), s[9]);
    s[4] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[4]));
    _cfg_wr32(r0, s[5]);
    s[9] = s[10];
    s[3] = s[1];
    _cfg_wr32((r0 + 0x10u), s[7]);
    _cfg_wr32((r0 + 0x24u), s[11]);
    _cfg_wr32((r0 + 0x28u), s[4]);
    s[9] = _cfg_u32((-_cfg_f32(s[9])) + (_cfg_f32(s[0]) * _cfg_f32(s[6])));
    s[0] = _cfg_u32((-_cfg_f32(s[0])) + (_cfg_f32(s[10]) * _cfg_f32(s[6])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[6])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[6])));
    _cfg_wr32((r0 + 0x4u), s[9]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[3]);
    _cfg_wr32((r0 + 0x14u), s[2]);
    _cfg_wr32((r0 + 0xcu), r10);
    _cfg_wr32((r0 + 0x1cu), r10);
    _cfg_wr32((r0 + 0x2cu), r10);
    { u32 _a = (r1 + 0x18u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32((r1 + 0x20u));
    r9 = (r4) + (0x8cu);
    _cfg_wr32((r0 + 0x2cu), r1);
    _cfg_wr32((r0 + 0xcu), r2);
    _cfg_wr32((r0 + 0x1cu), r3);
    r1 = _cfg_rd32((r0 + 0x3cu));
    r2 = (r5) + (0x84u);
    r5 = (r5) + (0xa4u);
    r1 = (r1) | (0x800u);
    _cfg_wr32((r0 + 0x3cu), r1);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r6 = _cfg_rd32(_b + 16u);
    r7 = _cfg_rd32(_b + 20u);
    r8 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r6);
    _cfg_wr32(_b + 20u, r7);
    _cfg_wr32(_b + 24u, r8);
    _cfg_wr32(_b + 28u, r12);
    }
    r6 = (r4) + (0xacu);
    { u32 _b = r5;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    goto L_002b57f0;
L_002b57dc:;
    /* nop/hint */
    r0 = __h18_call_002acbd8(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x8cu);
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
L_002b57f0:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = r4;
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
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x00200064, 916)
// 228 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_00200064(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00200064");
extern "C" u32 __h18_lift_00200064(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x3cu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002e1a88(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    r1 = (r1) & ~(0x1u);
    r1 = (r1) | (0x2u);
    _cfg_wr8((r4 + 0x3cu), r1);
    if (Z) { goto L_00200118; }
    (void)_cfg_sub_f(r0, 0x81u, N, Z, C, V);
    if (Z) { goto L_00200120; }
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (Z) { goto L_0020014c; }
    r0 = __h18_call_002599f8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0025487c(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = r3;
    r1 = r3;
    r0 = __h18_call_002bd4a4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0025487c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002599bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x38u), r8); }
    if (Z) { goto L_00200164; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { _cfg_wr32((r4 + 0x38u), r0); }
    if (Z) { goto L_00200164; }
    r0 = _cfg_rd32((r4 + 0x38u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_00200164; }
    r1 = 0x1u;
    r0 = 0x20u;
    r0 = __h18_call_0026e85c(r0, r1, r2, r3);
    r0 = 0x6u;
L_00200118:;
    _cfg_wr32((r4 + 0x38u), r0);
    goto L_002003d0;
L_00200120:;
    r0 = 0x20u;
    r0 = __h18_call_002597cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x5u; }
    if (!Z) { goto L_00200118; }
    r1 = 0x1u;
    r0 = 0x20u;
    r0 = __h18_call_0026e85c(r0, r1, r2, r3);
    r0 = 0x8u;
    /* nop/hint */
    goto L_00200118;
L_0020014c:;
    r0 = 0x4u;
    _cfg_wr32((r4 + 0x38u), r0);
    r0 = __h18_call_0025485c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002003d0;
L_00200164:;
    /* nop/hint */
    r0 = __h18_call_0025485c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00254840(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r7 = r0;
    r5 = 0x0u;
L_0020018c:;
    r0 = (r7) + (r5);
    r6 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r6 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002001d0; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002001d0; }
    r0 = _cfg_rd8s((r6 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0x4u;
    /* nop/hint */
    r0 = __h18_call_00263194(r0, r1, r2, r3);
L_002001d0:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0020018c; }
    goto L_002003d0;
    r0 = 0x3cu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002597f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020022c; }
    r0 = 0x20u;
    r0 = __h18_call_002597cc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020022c; }
    r0 = _cfg_rd8((r4 + 0x3cu));
    r1 = 0x9u;
    _cfg_wr32((r4 + 0x38u), r1);
    r0 = (r0) & ~(0x1u);
    r0 = (r0) | (0x2u);
    goto L_002003cc;
L_0020022c:;
    /* nop/hint */
    r0 = __h18_call_002597f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x4u));
    if (!Z) { r1 = 0xcu; }
    if (Z) { r1 = 0x8u; }
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
L_00200248:;
    _cfg_wr8((r4 + 0x3fu), r8);
    return __h18_call_0020003c(r0, r1, r2, r3);
    /* nop/hint */
    r0 = __h18_call_002599f8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0025487c(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = r3;
    r1 = r3;
    r0 = __h18_call_002bd4a4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0025487c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002599bc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0025487c(r0, r1, r2, r3);
    r0 = (r0) + (0x38u);
    r1 = 0x14u;
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0025487c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00259818(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r2;
    r0 = 0x550u;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x3cu));
    r1 = 0x7u;
    _cfg_wr32((r4 + 0x38u), r1);
    r0 = (r0) & ~(0x1u);
    r0 = (r0) | (0x2u);
    _cfg_wr8((r4 + 0x3cu), r0);
    goto L_002003d0;
    /* nop/hint */
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00200308; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x40u), r8); }
    goto L_002003d0;
L_00200308:;
    /* nop/hint */
    r0 = __h18_call_0025485c(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00254840(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x9u;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r7 = r0;
    r5 = 0x0u;
L_0020033c:;
    r0 = (r7) + (r5);
    r6 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r6 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00200380; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0x2u;
    /* nop/hint */
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00200380; }
    r0 = _cfg_rd8s((r6 + 0xf0u));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0x4u;
    /* nop/hint */
    r0 = __h18_call_00263194(r0, r1, r2, r3);
L_00200380:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x18u, N, Z, C, V);
    if (N != V) { goto L_0020033c; }
    goto L_00200248;
    r0 = 0x1u;
    r0 = __h18_call_002d678c(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x3eu), r8);
    _cfg_wr8((r4 + 0x3cu), r9);
    goto L_002003d0;
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_002003d0; }
    r0 = _cfg_rd32((r4 + 0x38u));
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x3cu));
    r0 = (r0) & ~(0x2u);
    r0 = (r0) | (0x1u);
L_002003cc:;
    _cfg_wr8((r4 + 0x3cu), r0);
L_002003d0:;
    r0 = _cfg_rd8((r4 + 0x3fu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002003ec; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x40u), r8); }
L_002003ec:;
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
    if (Z) { { u32 _a = r3; _cfg_wr32(_a, sp); _cfg_wr32(_a + 4u, lr); } r3 = (r3 - 0xa8u); }
    r0 = 0x43db10u;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003034cc, 928)
// 223 ARM instructions through unconditional pop; 36 trailing data bytes.
extern "C" u32 __h18_lift_003034cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003034cc");
extern "C" u32 __h18_lift_003034cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp -= 64u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    _cfg_wr32(sp + 56u, s[30]); _cfg_wr32(sp + 60u, s[31]);
    sp = (sp) - (0x8u);
    { u32 _a = (r0 + 0x34u); u32 _wb = (r0 + 0x34u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _a = (r0 + 0x8u); u32 _wb = (r0 + 0x8u); r12 = _cfg_rd32(_a); r0 = _wb; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r12);
    r3 = _cfg_rd32((r1 + 0x34u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z || (N != V)) { goto L_003034fc; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0030383c; }
L_003034fc:;
    r12 = _cfg_rd8((r1 + 0x64u));
    s[1] = _cfg_rd32((r1 + 0x5cu));
    s[16] = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r3) - (r2); }
    s[0] = r2;
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    s[1] = _cfg_rd32((r1 + 0x60u));
    s[4] = 0x3f000000u;
    _cfg_vcmp_f(s[1], s[16], N, Z, C, V);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0030354c; }
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    s[3] = 0xbf000000u;
    s[6] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[3]));
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[3]; }
L_0030354c:;
    r2 = _cfg_rd16s((r0 + 0x2u));
    r8 = 0x4ea81cu;
    s[6] = 0x40c90fdbu;
    s[24] = s[16];
    r3 = _cfg_asr32(r2, 31u);
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    r2 = (r2) + ((r3 >> 30u));
    s[1] = _cfg_rd32((r1 + 0x40u));
    r7 = _cfg_asr32(r2, 2u);
    r2 = _cfg_rd32((r0 + 0x8u));
    s[26] = 0x3f800000u;
    r4 = _cfg_rd32((r2 + 0x30u));
    r2 = _cfg_rd32((r0 + 0x54u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    r2 = (r2) | (0x1u);
    _cfg_wr32((r0 + 0x54u), r2);
    r0 = 0x472520u;
    s[8] = _cfg_rd32((r1 + 0x38u));
    s[9] = _cfg_rd32((r1 + 0x54u));
    s[7] = _cfg_rd32((r1 + 0x58u));
    s[8] = _cfg_u32(static_cast<float>(s[8]));
    r2 = (r8) + (0x110u);
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    { u32 _b = r0;
    s[2] = _cfg_rd32(_b + 0u);
    r0 = _b + 4u;
    }
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r8) + (0x110u);
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[1] = _cfg_rd32((r1 + 0x50u));
    r1 = (r8) + (0x100u);
    r6 = (r1) + (0x4u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    _cfg_wr32(_b + 8u, s[4]);
    _cfg_wr32(_b + 12u, s[5]);
    }
    s[3] = _cfg_u32(_cfg_f32(s[6]) / _cfg_f32(s[8]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x4u), s[3]);
    s[3] = _cfg_rd32((r8 + 0x100u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[9]) + _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x100u), s[3]);
    s[3] = _cfg_rd32((r8 + 0x104u));
    s[2] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x104u), s[3]);
    s[3] = _cfg_rd32((r8 + 0x108u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x108u), s[3]);
    s[3] = _cfg_rd32((r8 + 0x10cu));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x10cu), s[1]);
    r5 = _cfg_rd32((r8 + 0x118u));
    { u32 _b = r2;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = _cfg_rd32((r8 + 0x11cu));
    s[28] = _cfg_rd32(r1);
    s[29] = _cfg_rd32((r1 + 0xcu));
    { u32 _b = r6;
    s[30] = _cfg_rd32(_b + 0u);
    s[31] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r1 + 0x8u), r5);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr32((r1 + 0xcu), r2);
    s[1] = _cfg_rd32((r8 + 0x100u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r8 + 0x100u), s[1]);
    s[1] = _cfg_rd32((r8 + 0x104u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r8 + 0x104u), s[1]);
    s[1] = _cfg_rd32((r8 + 0x108u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r8 + 0x108u), s[1]);
    s[1] = _cfg_rd32((r8 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r8 + 0x10cu), s[0]);
    s[0] = _cfg_rd32((r8 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32((r8 + 0x110u), s[0]);
    s[0] = _cfg_rd32((r8 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    r0 = (r8) + (0x114u);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (C && !Z) { r6 = 0x472550u; }
    r5 = 0x0u;
    _cfg_wr32((r8 + 0x114u), s[0]);
    s[0] = _cfg_rd32((r8 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32((r8 + 0x118u), s[0]);
    s[0] = _cfg_rd32((r8 + 0x11cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32((r8 + 0x11cu), s[0]);
    s[25] = _cfg_rd32((r8 + 0x110u));
    { u32 _b = r1;
    s[27] = _cfg_rd32(_b + 0u);
    r1 = _b + 4u;
    }
    { u32 _b = r1;
    s[18] = _cfg_rd32(_b + 0u);
    s[19] = _cfg_rd32(_b + 4u);
    s[20] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    s[21] = _cfg_rd32(_b + 0u);
    s[22] = _cfg_rd32(_b + 4u);
    s[23] = _cfg_rd32(_b + 8u);
    }
    if (!C || Z) { goto L_0030383c; }
L_003036b8:;
    s[0] = 0x4222f983u;
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    _cfg_wr32(sp, s[0]);
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[17] = s[0];
    s[0] = _cfg_rd32(sp);
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    s[1] = 0x0u;
    r3 = (r8) + (0x104u);
    _cfg_wr32(r4, s[1]);
    _cfg_wr32((r4 + 0x4u), s[1]);
    _cfg_wr32((r4 + 0x8u), s[1]);
    s[1] = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r8 + 0x110u), s[17]);
    _cfg_wr32((r8 + 0x114u), s[24]);
    _cfg_wr32((r8 + 0x118u), s[0]);
    _cfg_wr32((r8 + 0x11cu), s[26]);
    _cfg_wr32((r8 + 0x100u), s[28]);
    _cfg_wr32((r8 + 0x10cu), s[29]);
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[1]));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[30]);
    _cfg_wr32(_b + 4u, s[31]);
    }
    r1 = (r8) + (0x100u);
    s[1] = _cfg_rd32((r8 + 0x110u));
    r0 = r8;
    r3 = (r0) + (0x104u);
    s[0] = _cfg_u32(_cfg_f32(s[28]) * _cfg_f32(s[1]));
    r2 = (r8) + (0x110u);
    _cfg_wr32((r8 + 0x100u), s[0]);
    s[1] = _cfg_rd32((r8 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[30]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x104u), s[0]);
    s[1] = _cfg_rd32((r8 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[31]) * _cfg_f32(s[1]));
    _cfg_wr32((r8 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r8 + 0x11cu));
    s[0] = _cfg_u32(_cfg_f32(s[29]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0xcu), s[0]);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    _cfg_wr32((r4 + 0xcu), s[0]);
    r1 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32((r4 + 0x10u), r1);
    r1 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r4 + 0x14u), r1);
    _cfg_wr32((r0 + 0x100u), s[27]);
    r1 = (r0) + (0x100u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[18]);
    _cfg_wr32(_b + 4u, s[19]);
    _cfg_wr32(_b + 8u, s[20]);
    }
    s[0] = _cfg_rd32(r2);
    s[0] = _cfg_u32(_cfg_f32(s[27]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x100u), s[0]);
    s[1] = _cfg_rd32((r2 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x104u), s[0]);
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r2 + 0xcu));
    r2 = r1;
    s[0] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x10cu), s[0]);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = (r0) + (0x110u);
    r0 = (r2) + (0x4u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    _cfg_wr32((r4 + 0x18u), s[0]);
    r3 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32((r4 + 0x1cu), r3);
    r3 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r4 + 0x20u), r3);
    _cfg_wr32(r2, s[25]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[21]);
    _cfg_wr32(_b + 4u, s[22]);
    _cfg_wr32(_b + 8u, s[23]);
    }
    r0 = (r8) + (0x100u);
    s[1] = _cfg_rd32(r1);
    s[0] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[1]));
    _cfg_wr32(r2, s[0]);
    s[0] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[0]));
    _cfg_wr32((r2 + 0x4u), s[0]);
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[22]) * _cfg_f32(s[1]));
    _cfg_wr32((r2 + 0x8u), s[0]);
    s[1] = _cfg_rd32((r1 + 0xcu));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[23]) * _cfg_f32(s[1]));
    _cfg_wr32((r2 + 0xcu), s[0]);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r8 + 0x10cu));
    _cfg_wr32((r6 + 0xcu), r0);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    _cfg_wr32((r4 + 0x24u), r1);
    r0 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32((r4 + 0x28u), r0);
    r0 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r4 + 0x2cu), r0);
    r4 = (r4 + 0x2cu);
    r4 = (r4) + (0x4u);
    if (!C) { goto L_003036b8; }
L_0030383c:;
    sp = (sp) + (0x8u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    s[30] = _cfg_rd32(sp + 56u); s[31] = _cfg_rd32(sp + 60u);
    sp += 64u;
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

// DECOMP_FUNC(0x0020e5d4, 944)
// 230 ARM instructions through unconditional pop; 24 trailing data bytes.
extern "C" u32 __h18_lift_0020e5d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0020e5d4");
extern "C" u32 __h18_lift_0020e5d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[376];
    _cfg_zero_sp(sp_buf, 376u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 376));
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r12 = 0x0u;
    r8 = 0x0u;
    r7 = r12;
    r5 = 0x4c14a0u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    s[17] = s[0];
    s[18] = s[1];
    sp = (sp) - (0xf4u);
    r2 = _cfg_rd32((r5 + 0xf80u));
    s[16] = 0x0u;
    s[0] = 0x3f360b61u;
    s[1] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[2]));
    r2 = ((r2 << 5u)) - (r2);
    s[6] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[3]));
    r4 = (r5) + ((r2 << 2u));
    s[19] = s[2];
    _cfg_wr32(r4, s[17]);
    _cfg_wr32((r4 + 0x4u), s[16]);
    _cfg_wr32((r4 + 0x8u), s[18]);
    s[20] = _cfg_u32((-_cfg_f32(s[3])));
    _cfg_wr32((r4 + 0xcu), s[1]);
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = s[16];
    _cfg_wr32((r4 + 0x10u), s[16]);
    _cfg_wr32((r4 + 0x14u), s[6]);
    _cfg_wr16((r4 + 0x18u), r0);
    r0 = 0x47800000u;
    r9 = (r5) + (0xf80u);
    _cfg_wr16((r4 + 0x1au), r1);
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    s[5] = s[0];
    if (!C) { r6 = 0x1u; }
    if (C) { r6 = 0x0u; }
    s[2] = 0x47800000u;
    r3 = s[1];
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (N != V) { goto L_0020e684; }
L_0020e674:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    r3 = s[1];
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (N == V) { goto L_0020e674; }
L_0020e684:;
    r1 = s[5];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0020e6a0; }
L_0020e690:;
    s[5] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[2]));
    r1 = s[5];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0020e690; }
L_0020e6a0:;
    s[2] = static_cast<u32>(_cfg_f32(s[0]));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r0 = s[2];
    s[2] = static_cast<u32>(_cfg_f32(s[1]));
    r0 = ((r0) & 0xFFFFu);
    r1 = s[2];
    s[2] = static_cast<u32>(_cfg_f32(s[5]));
    r2 = ((r1) & 0xFFFFu);
    s[3] = r2;
    r2 = (r2) & (0xffu);
    r1 = s[2];
    s[2] = r0;
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    r0 = (r0) & (0xffu);
    r1 = ((r1) & 0xFFFFu);
    s[4] = r1;
    r3 = (r1) & (0xffu);
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    r1 = 0x407fc0u;
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    r0 = (r1) + ((r0 << 4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r2 = (r1) + ((r2 << 4u));
    s[7] = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) + ((r3 << 4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[2] = _cfg_rd32(r0);
    r0 = (r0) + (0x4u);
    { u32 _b = r1;
    s[8] = _cfg_rd32(_b + 0u);
    r1 = _b + 4u;
    }
    s[3] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[4]));
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    s[6] = _cfg_rd32(r2);
    s[9] = _cfg_rd32((r2 + 0x8u));
    s[10] = _cfg_rd32((r2 + 0x4u));
    s[11] = _cfg_rd32((r2 + 0xcu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[5])));
    { u32 _b = r1;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    }
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[1]) * _cfg_f32(s[9])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[7])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[3]) * _cfg_f32(s[13])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[3]) * _cfg_f32(s[14])));
    if (!Z) { s[2] = _cfg_u32((-_cfg_f32(s[2]))); }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { s[6] = _cfg_u32((-_cfg_f32(s[6]))); }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { s[8] = _cfg_u32((-_cfg_f32(s[8]))); }
    s[3] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[12]));
    s[5] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[12]));
    s[7] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[10]));
    s[9] = _cfg_u32((-_cfg_f32(s[6])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[8]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[8]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[10]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[10]));
    s[10] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[10]));
    _cfg_wr32((sp + 0xa0u), s[7]);
    s[4] = s[1];
    _cfg_wr32((sp + 0xb0u), s[8]);
    _cfg_wr32((sp + 0xc4u), s[2]);
    _cfg_wr32((sp + 0xc8u), s[10]);
    s[2] = s[16];
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[3]) * _cfg_f32(s[6])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[6])));
    s[1] = s[0];
    s[1] = _cfg_u32((-_cfg_f32(s[1])) + (_cfg_f32(s[5]) * _cfg_f32(s[6])));
    s[5] = _cfg_u32((-_cfg_f32(s[5])) + (_cfg_f32(s[0]) * _cfg_f32(s[6])));
    _cfg_wr32((sp + 0xa4u), s[1]);
    _cfg_wr32((sp + 0xb8u), s[5]);
    _cfg_wr32((sp + 0xa8u), s[4]);
    s[1] = s[16];
    _cfg_wr32((sp + 0xb4u), s[3]);
    _cfg_wr32((sp + 0xc0u), s[9]);
    _cfg_wr32((sp + 0xacu), r7);
    _cfg_wr32((sp + 0xbcu), r7);
    s[0] = s[16];
    r3 = (sp) + (0x18u);
    _cfg_wr32((sp + 0xccu), r7);
    r2 = (sp) + (0x18u);
    r1 = (sp) + (0xa0u);
    r0 = (sp) + (0x34u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[2] = s[16];
    s[0] = s[19];
    s[1] = s[16];
    r3 = (sp) + (0x18u);
    r2 = (sp) + (0x18u);
    r1 = (sp) + (0xa0u);
    r0 = (sp) + (0x90u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[1] = s[20];
    s[0] = s[16];
    _cfg_wr32((sp + 0x18u), s[19]);
    r3 = (sp) + (0x1cu);
    r2 = (sp) + (0x18u);
    r1 = (sp) + (0xa0u);
    r0 = (sp) + (0x70u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[0] = s[16];
    _cfg_wr32((sp + 0x18u), s[16]);
    r2 = (sp) + (0x18u);
    r1 = (sp) + (0xa0u);
    r0 = (sp) + (0x7cu);
    _cfg_wr32((sp + 0x1cu), s[0]);
    _cfg_wr32((sp + 0x20u), s[20]);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x34u));
    r3 = (r4) + (0x1cu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    _cfg_wr32((sp + 0x34u), s[0]);
    s[0] = _cfg_rd32((sp + 0x3cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    _cfg_wr32((sp + 0x3cu), s[0]);
    s[0] = _cfg_rd32((sp + 0x90u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    _cfg_wr32((sp + 0x90u), s[0]);
    s[0] = _cfg_rd32((sp + 0x98u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    _cfg_wr32((sp + 0x98u), s[0]);
    s[0] = _cfg_rd32((sp + 0x70u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    _cfg_wr32((sp + 0x70u), s[0]);
    s[0] = _cfg_rd32((sp + 0x78u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    _cfg_wr32((sp + 0x78u), s[0]);
    s[0] = _cfg_rd32((sp + 0x7cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    _cfg_wr32((sp + 0x7cu), s[0]);
    s[0] = _cfg_rd32((sp + 0x84u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    _cfg_wr32((sp + 0x84u), s[0]);
    r2 = s[0];
    { u32 _a = (sp + 0x7cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = (sp) + (0x34u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x34u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = (sp) + (0x70u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x4cu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = (sp) + (0x90u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x64u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = (r4) + (0x1cu);
    r0 = (r4) + (0x28u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = (r4) + (0x34u);
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002526bc(r0, r1, r2, r3);
    r1 = (r4) + (0x34u);
    r0 = (r4) + (0x40u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = (r4) + (0x64u);
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002526bc(r0, r1, r2, r3);
    r1 = (r4) + (0x4cu);
    r0 = (r4) + (0x58u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = (r4) + (0x1cu);
    { u32 _b = r1;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002526bc(r0, r1, r2, r3);
    r1 = (r4) + (0x64u);
    r0 = (r4) + (0x70u);
    r4 = (r4) + (0x4cu);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r4;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002526bc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xf80u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r9, r0);
    sp = (sp) + (0xf4u);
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

// DECOMP_FUNC(0x00372ac8, 948)
// 234 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_00372ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00372ac8");
extern "C" u32 __h18_lift_00372ac8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = 0x421468u;
    _cfg_wr32(r4, r0);
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00372af4; }
    r0 = _cfg_rd32(r1);
    r2 = 0x4000000au;
    r0 = (r2) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (!Z) { r1 = 0x0u; }
L_00372af4:;
    r0 = _cfg_rd8((r4 + 0x298u));
    r5 = (r4) + (0x200u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00372b18; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00372b18:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x26cu));
    r0 = __h18_call_00372938(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x6cu), r0);
    r5 = _cfg_rd32((r4 + 0x268u));
    r10 = r0;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00372b64; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x268u), r10);
L_00372b64:;
    { u32 _a = (r4 + 0x260u); u32 _wb = (r4 + 0x260u); r5 = _cfg_rd32(_a); r4 = _wb; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00372b9c; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00372b9c:;
    { u32 _a = (r4 - 0x8u); u32 _wb = (r4 - 0x8u); r5 = _cfg_rd32(_a); r4 = _wb; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00372bd4; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00372bd4:;
    r0 = 0x420e80u;
    r8 = (r4) - (0x258u);
    _cfg_wr32((r4 - 0x258u), r0);
    r9 = _cfg_rd32((r4 - 0x128u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00372c78; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_00372c3c; }
L_00372bfc:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00372c30; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00372c30:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_00372bfc; }
L_00372c3c:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00372c60; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00372c60:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x130u), r10);
L_00372c78:;
    r3 = _cfg_rd32((r8 + 0xcu));
    r0 = 0x421510u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (0x18u); }
    _cfg_wr32(r8, r0);
    if (!Z) { { u32 _b = r1; r1 = _cfg_rd32(_b + 0u); r2 = _cfg_rd32(_b + 4u); } }
    if (Z) { goto L_00372d28; }
L_00372c94:;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r1); }
    if (!Z) { (void)_cfg_sub_f(r12, r8, N, Z, C, V); }
    if (!Z) { r1 = (r1) + (0x4u); }
    if (!Z) { goto L_00372c94; }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_00372d0c; }
    r1 = (r0) + (0x4u);
    r2 = (r2) - (r1);
    r12 = _cfg_asr32(r2, 2u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00372d0c; }
    r12 = (r2 << 29u); _cfg_logic_f(r12, N, Z);
    if (!N) { goto L_00372ce0; }
    r12 = _cfg_rd32(r1);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
L_00372ce0:;
    r2 = _cfg_asr32(r2, 3u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00372d0c; }
L_00372ce8:;
    r4 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r4); r0 = (r0 + 0x4u); }
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r12 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00372ce8; }
L_00372d0c:;
    r1 = _cfg_rd32((r3 + 0x1cu));
    _cfg_wr32((r3 + 0x1cu), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r8 + 0xcu), r10); }
L_00372d28:;
    r9 = _cfg_rd32((r8 + 0x34u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_00372dc0; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_00372d84; }
L_00372d44:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00372d78; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00372d78:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_00372d44; }
L_00372d84:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00372da8; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00372da8:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x34u), r10);
L_00372dc0:;
    { u32 _a = (r8 + 0x28u); u32 _wb = (r8 + 0x28u); r4 = _cfg_rd32(_a); r8 = _wb; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r8 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00372df8; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00372df8:;
    r0 = (r8) - (0x10u);
    r12 = 0x1u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = r12;
    r3 = (r8) - (0x18u);
    r2 = (r2) - (r0);
    r4 = (r12) + (_cfg_asr32(r2, 2u));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = (r12) + (_cfg_asr32(r2, 2u)); }
    if (Z || (N != V)) { goto L_00372e3c; }
L_00372e20:;
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xcu), r10); }
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00372e20; }
L_00372e3c:;
    r0 = _cfg_rd32((r3 + 0x8u));
    r4 = (r3) + (0x4u);
    _cfg_wr32((r3 + 0xcu), r0);
    r0 = _cfg_rd32((r3 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00372e68; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00372e68:;
    r0 = (r4) - (0x14u);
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

// DECOMP_FUNC(0x002cde7c, 952)
// 231 ARM instructions through unconditional pop; 28 trailing data bytes.
extern "C" u32 __h18_lift_002cde7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002cde7c");
extern "C" u32 __h18_lift_002cde7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r0 = 0x44dc20u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0xcu);
    r9 = _cfg_rd32(r0);
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r8 = r0;
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r9;
    r0 = __h18_call_00296a18(r0, r1, r2, r3);
    r0 = __h18_call_0026a02c(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0x38u));
    r0 = __h18_call_002034dc(r0, r1, r2, r3);
    r0 = __h18_call_002b8a80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002cded0; }
    r0 = __h18_call_002b8adc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cdefc; }
L_002cded0:;
    /* nop */
    r0 = __h18_call_0026fc24(r0, r1, r2, r3);
    r0 = 0xfu;
    /* nop */
    r0 = __h18_call_0029c650(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00275a8c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002cdf10;
L_002cdefc:;
    /* nop */
    r0 = __h18_call_00333850(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1eu; }
    if (Z) { r0 = __h18_call_0029117c(r0, r1, r2, r3); }
L_002cdf10:;
    r2 = 0x3cu;
    r1 = 0x0u;
    r0 = (r2) + (0x1000000u);
    r0 = __h18_call_002a0640(r0, r1, r2, r3);
    r5 = _cfg_rd32((r4 + 0x30u));
    r11 = 0x51eb851fu;
    r6 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cdf58; }
    r0 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002cdf58; }
    r0 = (r5) * (r0);
    { u64 _p = (static_cast<u64>(r11) * static_cast<u64>(r0)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r0 = (((r0 >> 5u)) >= 32u ? 0u : ((r0) >> (((r0 >> 5u)) & 31u))); _cfg_logic_f(r0, N, Z);
    if (Z) { r0 = 0x1u; }
    r5 = (r5) + (r0);
L_002cdf58:;
    r0 = (r9) + (0x3000u);
    r0 = (r0) + (0x650u);
    r12 = 0x0u;
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (r5);
    _cfg_wr32(r0, r1);
L_002cdf70:;
    r1 = _cfg_rd32((r4 + (r12 << 2u)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002cdfdc; }
    r10 = (r4) + ((r12 << 2u));
    r7 = _cfg_rd32((r10 + 0x18u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_002cdfdc; }
L_002cdf90:;
    r3 = 0x3618u;
    r2 = (r9) + ((r0 << 2u));
    r3 = _cfg_rd32((r3 + r2));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { goto L_002cdfc0; }
    r0 = (r9) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x630u);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (r7);
    _cfg_wr32(r0, r1);
    goto L_002cdfd4;
L_002cdfc0:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ce000; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (N != V) { goto L_002cdf90; }
L_002cdfd4:;
    r0 = _cfg_rd32((r10 + 0x18u));
    r6 = (r6) + (r0);
L_002cdfdc:;
    r12 = (r12) + (0x1u);
    (void)_cfg_sub_f(r12, 0x6u, N, Z, C, V);
    if (N != V) { goto L_002cdf70; }
    r0 = _cfg_rd16((r4 + 0x38u));
    r0 = __h18_call_00299224(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002ce044; }
    goto L_002ce020;
L_002ce000:;
    r0 = (r9) + ((r0 << 2u));
    r0 = (r0) + (0x3400u);
    r2 = (r2) + (0x3000u);
    r0 = (r0) + (0x218u);
    r2 = (r2) + (0x630u);
    _cfg_wr32(r0, r1);
    _cfg_wr32(r2, r7);
    goto L_002cdfd4;
L_002ce020:;
    r1 = 0x1u;
    r0 = 0x22u;
    r0 = __h18_call_0029c0fc(r0, r1, r2, r3);
    r1 = r5;
    r0 = 0x23u;
    r0 = __h18_call_0029c0fc(r0, r1, r2, r3);
    r1 = r6;
    r0 = 0x24u;
    r0 = __h18_call_0029c0fc(r0, r1, r2, r3);
L_002ce044:;
    r10 = _cfg_rd32((r4 + 0x34u));
    r0 = 0x1u;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002ce084; }
    r0 = 0xau;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002ce084; }
    r0 = (r9) + (0x3400u);
    r0 = (r0) + (0x1b4u);
    r1 = _cfg_rd32(r0);
    r1 = (r1) + (r10);
    _cfg_wr32(r0, r1);
L_002ce084:;
    s[20] = 0x3e99999au;
    s[17] = 0x3f800000u;
    s[18] = 0x3c23d70au;
    s[19] = 0x42c80000u;
    r0 = (r8) + (0x9100u);
    r7 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
L_002ce0a0:;
    r0 = (r8) + (r7);
    r4 = (r0) + (0x9000u);
    r0 = _cfg_rd8s((r4 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_002ce200; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002ce200; }
    r0 = _cfg_rd32(sp);
    r1 = 0xau;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002ce200; }
    r0 = _cfg_rd32(sp);
    r1 = 0x2u;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002ce200; }
    r1 = _cfg_rd32((sp + 0x4u));
    r0 = 0x0u;
    r2 = _cfg_rd8s((r1 + 0x8u));
    r1 = _cfg_rd8s((r4 + 0xf0u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_002ce138; }
    r2 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd8s((r2 + 0x9u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { goto L_002ce138; }
    r2 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd8s((r2 + 0xau));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_002ce13c; }
L_002ce138:;
    r0 = 0x1u;
L_002ce13c:;
    s[0] = r10;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r11 = r10;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    if (!Z) { goto L_002ce16c; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r11 = s[0];
    if (Z) { goto L_002ce16c; }
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r11 = 0x1u; }
L_002ce16c:;
    s[16] = s[17];
    r0 = _cfg_rd32(sp);
    r6 = 0x8u;
    r4 = 0x0u;
    r5 = (r0) + (0x34u);
L_002ce180:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ce1b4; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x2fu)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002ce1b4; }
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
L_002ce1b4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_002ce180; }
    r0 = _cfg_rd32(sp);
    r2 = 0x51eb851fu;
    r0 = _cfg_rd8((r0 + 0x4au));
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[19]));
    r1 = (r9) + ((r0 << 2u));
    r1 = (r1) + (0x3400u);
    r1 = (r1) + (0x1b8u);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = (r11) * (r0);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_rd32(r1);
    r3 = _cfg_asr32(r3, (_cfg_asr32(r0, 5u)) >= 32u ? 31u : (_cfg_asr32(r0, 5u)));
    r0 = (r3) - (_cfg_asr32(r0, 31u));
    r0 = (r0) + (r2);
    _cfg_wr32(r1, r0);
L_002ce200:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x18u, N, Z, C, V);
    if (N != V) { goto L_002ce0a0; }
    sp = (sp) + (0xcu);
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
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0033df20, 956)
// 230 ARM instructions through unconditional pop; 36 trailing data bytes.
extern "C" u32 __h18_lift_0033df20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0033df20");
extern "C" u32 __h18_lift_0033df20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[784];
    _cfg_zero_sp(sp_buf, 784u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 784));
    bool N = false, Z = false, C = false, V = false;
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
    r6 = r0;
    r0 = _cfg_rd32((r0 + 0x10u));
    sp = (sp) - (0x290u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033e2b0; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r5 = 0x1u;
    if (Z) { goto L_0033e094; }
    r7 = 0x433158u;
    r0 = _cfg_rd32((sp + 0x294u));
    r4 = 0x0u;
    _cfg_logic_f((r0) & (0x8u), N, Z);
    r0 = _cfg_rd32(r7);
    if (Z) { goto L_0033df9c; }
    r1 = (r6) + (0x8u);
    r3 = 0x1u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002aec20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033df8c; }
    r1 = (r6) + (0x8u);
    r0 = _cfg_rd32(r7);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x20000u;
    r0 = __h18_call_002aeb78(r0, r1, r2, r3);
    goto L_0033df94;
L_0033df8c:;
    { u32 _a = (r6 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002e14a8(r0, r1, r2, r3);
L_0033df94:;
    r4 = r0;
    goto L_0033e054;
L_0033df9c:;
    r1 = _cfg_rd32((sp + 0x294u));
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { goto L_0033dff8; }
    r1 = (r6) + (0x8u);
    r3 = 0x1u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002aec20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0033dfe4; }
    r1 = (r6) + (0x8u);
    r0 = _cfg_rd32(r7);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x30000u;
    r0 = __h18_call_002aeb78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0033df94;
L_0033dfe4:;
    { u32 _a = (r6 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002e1500(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0033df94;
L_0033dff8:;
    r1 = _cfg_rd32((sp + 0x294u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_0033e054; }
    r1 = (r6) + (0x8u);
    r3 = 0x1u;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002aec20(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0033e040; }
    r1 = (r6) + (0x8u);
    r0 = _cfg_rd32(r7);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = 0x10000u;
    r0 = __h18_call_002aeb78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0033df94;
L_0033e040:;
    { u32 _a = (r6 + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002c5ab8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0033df94;
L_0033e054:;
    r0 = r6;
    r0 = __h18_call_0033f3ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r6; }
    if (!Z) { r0 = __h18_call_0033f460(r0, r1, r2, r3); }
    r1 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r6 + 0xcu));
    _cfg_wr8((r6 + 0x3du), r5);
    r0 = _cfg_rd32((r6 + 0x10u));
    r0 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033e288; }
    r0 = _cfg_rd32((r6 + 0x14u));
    r0 = (r0) + (0x18u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    goto L_0033e288;
L_0033e094:;
    r9 = 0x0u;
    r0 = 0x420870u;
    _cfg_wr32((sp + 0x214u), r9);
    _cfg_wr32((sp + 0x218u), r9);
    _cfg_wr32((sp + 0x21cu), r9);
    _cfg_wr32((sp + 0x220u), r9);
    _cfg_wr32((sp + 0x224u), r9);
    r2 = _cfg_rd32(r0);
    r1 = (sp) + (0x210u);
    r8 = r9;
    _cfg_wr32((sp + 0x210u), r2);
    r2 = _cfg_rd32((r2 - 0x30u));
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r1 + r2), r0);
    r0 = _cfg_rd32((r6 + 0x10u));
    r0 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033e260; }
L_0033e0dc:;
    r0 = _cfg_rd32((r6 + 0x14u));
    r1 = (0x33e0e8u) + (0x1d8u);
    r2 = (r0) + ((r8 << 5u));
    r0 = (sp) + (0x238u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r7 = (sp) + (0x238u);
    r11 = 0x1u;
    r10 = (sp) + (0x214u);
    r5 = sp;
    r0 = (sp) + (0x278u);
    _cfg_wr32((sp + 0x278u), r9);
    _cfg_wr32((sp + 0x27cu), r9);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b9427u)(r0, r1, r2, r3);
L_0033e110:;
    r1 = 0x105u;
    r2 = (sp) + (0x278u);
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b9409u)(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (Z) { goto L_0033e150; }
    r2 = r0;
    r3 = (sp) + (0x278u);
    r1 = r7;
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c6389u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r5) + (0x2u); }
    if (!Z) { r7 = (r7) + (r4); }
    if (!Z) { goto L_0033e110; }
L_0033e150:;
    _cfg_wr16(r5, r9);
    _cfg_wr32((r10 + 0xcu), r9);
    _cfg_wr32((r10 + 0x10u), r9);
    _cfg_wr32((r10 + 0x4u), r9);
    r1 = sp;
    r0 = r10;
    r2 = r11;
    _cfg_wr32((r10 + 0x8u), r9);
    r0 = __h18_call_002bb8e4(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x214u));
    r0 = (r0) & ~(0x1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0033e1a0; }
    r0 = _cfg_rd32((sp + 0x214u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0x214u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x214u), r9);
L_0033e1a0:;
    r0 = (r4) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_0033e24c; }
    r0 = 0x0u;
    r0 = __h18_call_002bd940(r0, r1, r2, r3);
    r4 = r0;
    r2 = 0x0u;
    r1 = (sp) + (0x22cu);
    r0 = (sp) + (0x238u);
    r0 = __h18_call_002c32f0(r0, r1, r2, r3);
    r5 = r0;
    r1 = r0;
    r2 = _cfg_rd32((sp + 0x22cu));
    r0 = r4;
    r0 = __h18_call_0017f93c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x294u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_0033e1f4; }
    r0 = 0x20000u;
    r1 = 0x1000000u;
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    goto L_0033e20c;
L_0033e1f4:;
    r0 = _cfg_rd32((sp + 0x294u));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { r0 = 0x30000u; }
    if (!Z) { r1 = 0x1000000u; }
    if (Z) { goto L_0033e298; }
L_0033e208:;
    { u32 _a = (r4 + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_0033e20c:;
    r0 = r4;
    r0 = __h18_call_002bd730(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r6 + 0x3du), r0);
    r0 = _cfg_rd32((r6 + 0x10u));
    r1 = (~(0x0u));
    r0 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033e24c; }
    r2 = _cfg_rd32((r6 + 0x14u));
    r0 = (r2) + ((r8 << 5u));
    _cfg_wr32((r0 + 0x18u), r4);
    r0 = (r0 + 0x18u);
    _cfg_wr32((r0 + 0x4u), r1);
L_0033e24c:;
    r0 = _cfg_rd32((r6 + 0x10u));
    r8 = (r8) + (0x1u);
    r0 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0033e0dc; }
L_0033e260:;
    r0 = _cfg_rd32((sp + 0x214u));
    r0 = (r0) & ~(0x1u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0033e288; }
    r0 = _cfg_rd32((sp + 0x214u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0x214u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x214u), r9);
L_0033e288:;
    sp = (sp) + (0x29cu);
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_0033eadc(r0, r1, r2, r3);
L_0033e298:;
    r0 = _cfg_rd32((sp + 0x294u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = 0x10000u; }
    if (!Z) { r1 = 0x2000000u; }
    if (!Z) { goto L_0033e208; }
    goto L_0033e20c;
L_0033e2b0:;
    sp = (sp) + (0x29cu);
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

// DECOMP_FUNC(0x0034bf40, 956)
// 236 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_0034bf40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0034bf40");
extern "C" u32 __h18_lift_0034bf40(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r10 = 0x44ea00u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xb0u);
    r0 = _cfg_rd32((r0 + 0x18u));
    s[16] = 0xc1300000u;
    r0 = _cfg_rd32((r0 + 0x40u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r10);
    r0 = _cfg_rd32((r5 + 0x1cu));
    r6 = 0x0u;
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r0 = _cfg_rd32((r0 + 0x18u));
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
    if (Z) { goto L_0034bfbc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0034bfbc:;
    r4 = _cfg_rd32(r10);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x24cu);
    r1 = r0;
    r0 = _cfg_rd32(r4);
    r2 = (r0) + (0x1u);
    r3 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r3 + 0x8u));
    r3 = (r4) + ((r2 << 2u));
    _cfg_wr32(r4, r2);
    _cfg_wr32((r3 + 0x8u), r1);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_0034c014; }
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0034c014:;
    r0 = _cfg_rd32((r5 + 0x14u));
    s[0] = 0x3f800000u;
    r7 = sp;
    r0 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0xa0u), s[0]);
    _cfg_wr32((sp + 0xa4u), s[0]);
    _cfg_wr32((sp + 0xa8u), s[0]);
    _cfg_wr32((sp + 0xacu), r0);
    r1 = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_rd32((r1 + 0x8u));
    { u32 _a = r1; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x8u), s[0]);
    r0 = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x1cu));
    r1 = _cfg_rd32((r0 + 0x14u));
    s[1] = _cfg_rd32((r0 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    _cfg_wr32((sp + 0xcu), r1);
    _cfg_wr32((sp + 0x10u), s[1]);
    _cfg_wr32((sp + 0x14u), s[0]);
    r1 = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_rd32((r1 + 0x30u));
    { u32 _a = (r1 + 0x28u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    { u32 _a = (sp + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x20u), s[0]);
    r1 = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_rd32((r1 + 0x44u));
    { u32 _a = (r1 + 0x3cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    { u32 _a = (sp + 0x24u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x2cu), s[0]);
    r0 = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x58u));
    r0 = (r0) + (0x50u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x30u);
    _cfg_wr32((sp + 0x38u), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    r1 = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_rd32((r1 + 0x6cu));
    { u32 _a = (r1 + 0x64u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    { u32 _a = (sp + 0x3cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x44u), s[0]);
    r1 = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_rd32((r1 + 0x80u));
    { u32 _a = (r1 + 0x78u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    { u32 _a = (sp + 0x48u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x50u), s[0]);
    r0 = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_rd32((r0 + 0x94u));
    r1 = _cfg_rd32((r0 + 0x8cu));
    s[1] = _cfg_rd32((r0 + 0x90u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    _cfg_wr32((sp + 0x54u), r1);
    _cfg_wr32((sp + 0x58u), s[1]);
    r1 = (sp) + (0x60u);
    r0 = r5;
    _cfg_wr32((sp + 0x5cu), s[0]);
    r2 = _cfg_rd32((r5 + 0x18u));
    r0 = __h18_call_0023b73c(r0, r1, r2, r3);
    r2 = sp;
    r3 = 0x4u;
    r1 = (sp) + (0x60u);
    r0 = r2;
    r0 = __h18_call_0023b650(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b03b0(r0, r1, r2, r3);
    r4 = 0x0u;
    r8 = 0x10u;
    r9 = 0xcu;
L_0034c148:;
    r1 = (r4) + ((r4 << 2u));
    r0 = _cfg_rd32((r5 + 0x4u));
    r2 = (r8) + ((r1 << 2u));
    r3 = (r4) + ((r4 << 1u));
    r2 = (r2) + (r0);
    r1 = (r9) + ((r1 << 2u));
    r3 = (r7) + ((r3 << 2u));
    r0 = (r0) + (r1);
    { u32 _b = r3;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    s[3] = _cfg_rd32(r0);
    s[4] = _cfg_rd32(r2);
    r0 = (sp) + (0xa0u);
    r0 = __h18_call_00241e74(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0034c148; }
    r0 = __h18_call_0025b988(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x84u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r10);
    r0 = _cfg_rd32((r5 + 0x1cu));
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r0 = _cfg_rd32((r0 + 0x40u));
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_0034c1e0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0034c1e0:;
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = (sp) + (0x60u);
    r2 = (r0) + (0x44u);
    r0 = r5;
    r0 = __h18_call_0023b73c(r0, r1, r2, r3);
    r2 = (r7) + (0x30u);
    r3 = 0x4u;
    r1 = (sp) + (0x60u);
    r0 = r2;
    r0 = __h18_call_0023b650(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b03b0(r0, r1, r2, r3);
    r4 = 0x4u;
L_0034c218:;
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = (r4) + ((r4 << 2u));
    r12 = (r4) + ((r4 << 1u));
    r2 = (r8) + ((r0 << 2u));
    r3 = (r9) + ((r0 << 2u));
    r2 = (r2) + (r1);
    r0 = (r7) + ((r12 << 2u));
    r1 = (r1) + (r3);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (sp) + (0xa0u);
    s[4] = _cfg_rd32(r2);
    s[3] = _cfg_rd32(r1);
    r0 = __h18_call_00241e74(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_0034c218; }
    r0 = __h18_call_0025b988(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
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
    if (Z) { goto L_0034c2a0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0034c2a0:;
    r0 = _cfg_rd32(r10);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_0034c2e4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r6);
L_0034c2e4:;
    sp = (sp) + (0xb0u);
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
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x00290c38, 968)
// 241 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_00290c38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("camp_func_00290c38");
extern "C" u32 __h18_lift_00290c38(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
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
    r4 = 0x0u;
    r6 = r2;
    r10 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x14u);
    r1 = (sp) + (0x5cu);
    r0 = _cfg_rd32((sp + 0x70u));
    { u32 _b = r1;
    r5 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r11 = _cfg_rd32(_b + 8u);
    }
    r8 = _cfg_rd32((sp + 0x6cu));
    r9 = _cfg_rd32((sp + 0x78u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00290c78; }
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    r4 = r0;
L_00290c78:;
    r0 = _cfg_rd32((sp + 0x74u));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r8)));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x8u), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd32((sp + 0x28u));
    r2 = _cfg_rd32((sp + 0x50u));
    r3 = r10;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r2 = r5;
    if (!Z) { r2 = r7; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = r11;
    if (!Z) { r4 = _cfg_rd32((sp + 0x68u)); }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd32((sp + 0x28u));
    r3 = r10;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd32((sp + 0x28u));
    r3 = r10;
    r2 = r4;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x28u));
    r1 = _cfg_rd32((sp + 0x54u));
    r5 = 0x0u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x7cu));
    r11 = 0x44ea00u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((sp + 0x1cu));
    if (Z) { goto L_00290e4c; }
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = __h18_call_0028d260(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (Z || (N != V)) { r7 = _cfg_rd16s(r0); }
    if (Z || (N != V)) { goto L_00290de0; }
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xcu));
    s[0] = r0;
    r0 = _cfg_rd16s(r1);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r0;
    r0 = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    r0 = __h18_call_0028d260(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r7 = s[0];
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (N != V) { r7 = 0x1u; }
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r5 = s[0];
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = __h18_call_0028d260(r0, r1, r2, r3);
    r8 = (r8) + (r0);
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00290de0; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = (r5) + (r7);
    r0 = _cfg_rd16s(r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { r5 = (r0) - (r7); }
L_00290de0:;
    r1 = _cfg_rd32(r11);
    r0 = 0x3u;
    r8 = (r1) + (0x1000u);
    r8 = (r8) + (0x30cu);
    r1 = _cfg_rd32(r8);
    r2 = (r8) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r8 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_00290e20; }
    r1 = _cfg_rd32((r8 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r8 + 0x18u), r0);
L_00290e20:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = _cfg_rd32((r4 + 0xcu));
    r2 = _cfg_rd16s((r4 + 0xau));
    r1 = (r10) + (r5);
    r0 = (r0) + (r1);
    r1 = (r2) + (r6);
    r3 = _cfg_rd16s((r3 + 0x2u));
    r2 = r7;
    goto L_00290f7c;
L_00290e4c:;
    /* nop/hint */
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (Z || (N != V)) { r7 = _cfg_rd16s((r0 + 0x2u)); }
    if (Z || (N != V)) { goto L_00290f14; }
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xcu));
    s[0] = r0;
    r0 = _cfg_rd16s((r1 + 0x2u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r0;
    r0 = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r7 = s[0];
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (N != V) { r7 = 0x1u; }
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32((sp + 0x1cu));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r5 = s[0];
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
    r8 = r0;
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = __h18_call_0029d8e4(r0, r1, r2, r3);
    r8 = (r8) + (r0);
    r0 = _cfg_rd32((sp + 0x1cu));
    r0 = __h18_call_0029f0f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00290f14; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = (r5) + (r7);
    r0 = _cfg_rd16s((r0 + 0x2u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { r5 = (r0) - (r7); }
L_00290f14:;
    r1 = _cfg_rd32(r11);
    r0 = 0x3u;
    r8 = (r1) + (0x1000u);
    r8 = (r8) + (0x30cu);
    r1 = _cfg_rd32(r8);
    r2 = (r8) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r8 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (Z) { goto L_00290f54; }
    r1 = _cfg_rd32((r8 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r8 + 0x18u), r0);
L_00290f54:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = _cfg_rd32((r4 + 0xcu));
    r3 = _cfg_rd16s((r4 + 0x8u));
    r1 = (r6) + (r5);
    r1 = (r1) + (r0);
    r0 = (r3) + (r10);
    r2 = _cfg_rd16s(r2);
    r3 = r7;
L_00290f7c:;
    r0 = __h18_call_0029a418(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32((sp + 0x54u));
    _cfg_wr32(sp, r6);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r9) + (0x5u);
    _cfg_wr32((sp + 0x4u), r0);
    if (!Z) { r2 = _cfg_rd32((sp + 0x58u)); }
    r1 = _cfg_rd32((sp + 0x28u));
    r3 = r10;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd32(r11);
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
    if (Z) { goto L_00290fec; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x18u), r0);
L_00290fec:;
    sp = (sp) + (0x14u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x002ca7a8, 968)
// 235 ARM instructions through unconditional pop; 28 trailing data bytes.
extern "C" u32 __h18_lift_002ca7a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ca7a8");
extern "C" u32 __h18_lift_002ca7a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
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
    r6 = 0x44e300u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0xcu);
    r5 = _cfg_rd32(r6);
    r0 = _cfg_rd8((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_002cab48; }
    r7 = 0x44ea00u;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r4 = _cfg_rd32(r7);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r10 = 0x0u;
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
    if (Z) { goto L_002ca830; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_002ca830:;
    s[0] = _cfg_rd32((r5 + 0x6cu));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r11 = 0x2u;
    r3 = 0x0u;
    r2 = 0x1u;
    r1 = 0x11u;
    r0 = r11;
    { u32 _a = sp; _cfg_wr32(_a, r10); _cfg_wr32(_a + 4u, r11); }
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r0 = _cfg_rd32(r4);
    r1 = (r0) - (0x1u);
    r2 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r4, r1);
    r1 = (r4) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r2, N, Z, C, V); }
    if (Z) { goto L_002ca8a8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_002ca8a8:;
    r0 = 0x44ea00u;
    r1 = 0x0u;
    r4 = _cfg_rd32(r0);
    r0 = 0x1u;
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
    if (Z) { goto L_002ca8fc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_002ca8fc:;
    s[19] = 0x3f800000u;
    s[0] = s[19];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    s[17] = _cfg_rd32((r5 + 0x68u));
    r1 = _cfg_rd8((r0 + 0x61u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r0 + 0x62u)); }
    r1 = _cfg_rd8((r5 + 0x60u));
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { s[17] = _cfg_rd32((r5 + 0x6cu)); }
    r0 = 0xffu;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x8u), r0);
    if (Z) { r0 = 0x787878ffu; }
    r1 = 0x11u;
    if (Z) { _cfg_wr32((sp + 0x8u), r0); }
    r0 = r1;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    s[20] = 0x3f000000u;
    s[18] = 0x0u;
    r4 = 0x0u;
    r8 = _cfg_rd16s(r0);
L_002ca96c:;
    r1 = 0x0u;
    r0 = 0x3au;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    r1 = 0x2bu;
    s[0] = s[18];
    r1 = (r4) * (r1);
    r9 = (r0) + ((r1 << 1u));
    r1 = 0x4u;
    r0 = r9;
    r0 = __h18_call_0028f758(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r1 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    r0 = s[0];
    r0 = (r8) - (r0);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    if (Z) { goto L_002caa1c; }
    r0 = _cfg_rd16s((r7 + 0x8u));
    r1 = (r5) + ((r4 << 3u));
    s[4] = _cfg_rd32((r5 + 0x6cu));
    s[0] = r0;
    r0 = _cfg_rd16s((r7 + 0xau));
    s[1] = _cfg_rd32((r1 + 0x44u));
    r1 = _cfg_rd32((sp + 0x8u));
    s[2] = r0;
    r2 = r9;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = 0x4u;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    s[2] = s[18];
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[3] = s[2];
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002caaec;
L_002caa1c:;
    s[0] = _cfg_rd32((r5 + 0x6cu));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r6 = (r5) + ((r4 << 3u));
    r2 = 0x2u;
    s[0] = _cfg_rd32((r6 + 0x44u));
    r1 = 0x11u;
    r0 = r2;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r11);
    s[0] = _cfg_rd32((r6 + 0x40u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    s[0] = s[19];
    /* nop */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = s[17];
    /* nop */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r6 + 0x44u));
    r2 = 0x2u;
    r1 = 0x11u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = r2;
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r11);
    s[0] = _cfg_rd32((r6 + 0x40u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    s[0] = s[19];
    /* nop */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r7 + 0x8u));
    s[2] = _cfg_rd32((r6 + 0x44u));
    r1 = 0x72e027ffu;
    s[0] = r0;
    r0 = _cfg_rd16s((r7 + 0xau));
    s[4] = _cfg_rd32((r5 + 0x6cu));
    r2 = r9;
    s[1] = r0;
    r0 = 0x4u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[2] = s[18];
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[3] = s[2];
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_002caaec:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002ca96c; }
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x24cu);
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
    if (Z) { goto L_002cab44; }
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_002cab44:;
    r0 = r10;
L_002cab48:;
    sp = (sp) + (0xcu);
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
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ded0c, 972)
// 238 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_003ded0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003ded0c");
extern "C" u32 __h18_lift_003ded0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[336];
    _cfg_zero_sp(sp_buf, 336u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 336));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r4 = r1;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    sp = (sp) - (0xccu);
    r1 = _cfg_rd32((sp + 0xf4u));
    r0 = _cfg_rd32((sp + 0x128u));
    r1 = _cfg_rd32((r1 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003df0b4; }
    r1 = (r0) & (0xff0000u);
    r3 = (((r0 >> 24u)) >= 32u ? 0u : ((r3) >> (((r0 >> 24u)) & 31u)));
    r12 = (r0) & (0xff00u);
    r1 = (((r1 >> 16u)) >= 32u ? 0u : ((r1) >> (((r1 >> 16u)) & 31u)));
    s[3] = r3;
    s[2] = r1;
    r12 = (((r12 >> 8u)) >= 32u ? 0u : ((r12) >> (((r12 >> 8u)) & 31u)));
    r0 = (r0) & (0xffu);
    s[4] = r12;
    s[1] = r0;
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = _cfg_u32(static_cast<float>(s[2]));
    s[0] = 0x3b808081u;
    r12 = _cfg_rd32((sp + 0x100u));
    s[2] = _cfg_u32(static_cast<float>(s[4]));
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    r0 = (r2) + ((r2 << 1u));
    r1 = 0x4u;
    r3 = 0x6u;
    (void)_cfg_sub_f(r12, 0x4u, N, Z, C, V);
    s[22] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[16] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    r1 = (r1) + ((r0 << 2u));
    r2 = (r3) + ((r0 << 2u));
    s[17] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[23] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    if (Z) { goto L_003dedac; }
    (void)_cfg_sub_f(r12, 0x5u, N, Z, C, V);
    if (Z) { goto L_003deddc; }
    (void)_cfg_sub_f(r12, 0x6u, N, Z, C, V);
    if (!Z) { goto L_003df0b4; }
L_003dedac:;
    r3 = _cfg_rd32((sp + 0xf4u));
    r12 = 0x8u;
    r0 = (r12) + ((r0 << 2u));
    r3 = _cfg_rd32((r3 + 0x30u));
    r1 = _cfg_rd16((r3 + r1));
    r2 = _cfg_rd16((r3 + r2));
    r3 = _cfg_rd16((r3 + r0));
    r0 = (r2) + (r1);
    _cfg_wr32((sp + 0x68u), r0);
    r0 = (r0) - (0x1u);
    r0 = (r0) + (r3);
    goto L_003dedf8;
L_003deddc:;
    r0 = _cfg_rd32((sp + 0xf4u));
    r0 = _cfg_rd32((r0 + 0x30u));
    r1 = _cfg_rd16((r0 + r1));
    _cfg_wr32((sp + 0x68u), r1);
    r0 = _cfg_rd16((r0 + r2));
    r1 = (r1) - (0x1u);
    r0 = (r0) + (r1);
L_003dedf8:;
    _cfg_wr32((sp + 0x6cu), r0);
    r0 = 0x476638u;
    s[24] = 0x3f800000u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_003dee70; }
    r0 = 0x476638u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dee70; }
    r0 = 0x4efd9cu;
    s[0] = 0x0u;
    _cfg_wr32(r0, s[24]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[24]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x24u), s[0]);
    _cfg_wr32((r0 + 0x28u), s[24]);
    _cfg_wr32((r0 + 0x2cu), s[0]);
    _cfg_wr32((r0 + 0x30u), s[0]);
    _cfg_wr32((r0 + 0x34u), s[0]);
    _cfg_wr32((r0 + 0x38u), s[0]);
    _cfg_wr32((r0 + 0x3cu), s[24]);
    r0 = 0x476638u;
    r0 = r0;
L_003dee70:;
    r1 = 0x4efd9cu;
    r0 = (sp) + (0x28u);
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    { u32 _a = (sp + 0x68u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((sp + 0xa0u), r4);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003df0b4; }
L_003dee8c:;
    r0 = _cfg_rd32((sp + 0xf4u));
    r1 = _cfg_rd32((sp + 0x100u));
    r2 = _cfg_rd32((r0 + 0x2cu));
    r0 = _cfg_rd32((sp + 0x68u));
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    r3 = (r0) + ((r0 << 1u));
    r0 = (r3) + ((r0 << 3u));
    r0 = (r2) + ((r0 << 3u));
    _cfg_wr32((sp + 0xa4u), r0);
    if (Z) { goto L_003deed8; }
    r0 = _cfg_rd32((r0 + 0x50u));
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z) { goto L_003deec8; }
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (!Z) { goto L_003df09c; }
L_003deec8:;
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (N == V) { goto L_003deed8; }
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (!Z) { goto L_003df09c; }
L_003deed8:;
    s[3] = s[24];
    r1 = _cfg_rd32((sp + 0xa4u));
    r12 = (sp) + (0x70u);
    r5 = 0x4u;
    r4 = 0x0u;
L_003deeec:;
    r0 = (sp) + (0x2cu);
    s[0] = _cfg_rd32((r1 + 0x4u));
    s[19] = _cfg_rd32((sp + 0x5cu));
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[2] = _cfg_rd32(r1);
    s[19] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[0]));
    { u32 _b = r0;
    s[8] = _cfg_rd32(_b + 0u);
    s[9] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x3cu);
    s[20] = _cfg_rd32((sp + 0x60u));
    s[7] = _cfg_rd32((sp + 0x64u));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[0]));
    { u32 _b = r0;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x4cu);
    s[21] = _cfg_rd32((sp + 0x58u));
    s[4] = _cfg_rd32((sp + 0x34u));
    s[11] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[0]));
    { u32 _b = r0;
    s[14] = _cfg_rd32(_b + 0u);
    s[15] = _cfg_rd32(_b + 4u);
    }
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[21]) * _cfg_f32(s[2])));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[20]) * _cfg_f32(s[1])));
    s[10] = _cfg_rd32((sp + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[0]));
    s[5] = _cfg_rd32((sp + 0x44u));
    s[13] = _cfg_rd32((sp + 0x38u));
    s[6] = _cfg_rd32((sp + 0x54u));
    s[18] = _cfg_rd32((sp + 0x48u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[10]) * _cfg_f32(s[2])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[9]) * _cfg_f32(s[1])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[13]) * _cfg_f32(s[2])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[12]) * _cfg_f32(s[1])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[18]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[15]) * _cfg_f32(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[19]) + _cfg_f32(s[7]));
    r2 = r12;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r5, N, Z, C, V);
    r12 = (r12) + (0xcu);
    s[1] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[4]));
    r1 = (r1) + (0xcu);
    s[4] = _cfg_u32(_cfg_f32(s[11]) + _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[6]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    _cfg_wr32((r2 + 0x8u), s[0]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    }
    if (!C) { goto L_003deeec; }
    r2 = _cfg_rd32((sp + 0xa0u));
    lr = _cfg_rd32((sp + 0xa4u));
    r12 = (sp) + (0x70u);
    r1 = (r2) + (0x10u);
    _cfg_wr32((sp + 0x14u), r1);
    r1 = _cfg_rd32((sp + 0xa4u));
    lr = (lr) + (0x30u);
    _cfg_wr32((sp + 0xbcu), lr);
    r3 = 0x4u;
    r4 = (r2) + (0x18u);
    r5 = (sp) + (0x74u);
    r7 = (sp) + (0x78u);
    r6 = (r2) + (0x1cu);
    r8 = (r2) + (0x20u);
    r9 = (r2) + (0x8u);
    r10 = (r2) + (0xcu);
    r11 = (r2) + (0x14u);
    r0 = (r2) + (0x4u);
    lr = (r1) + (0x40u);
L_003deff4:;
    s[0] = _cfg_rd32(r12);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    _cfg_wr32(r4, s[0]);
    s[0] = _cfg_rd32(r5);
    r12 = (r12) + (0xcu);
    _cfg_wr32(r6, s[0]);
    s[0] = _cfg_rd32(r7);
    r4 = (r4) + (0x24u);
    _cfg_wr32(r8, s[0]);
    _cfg_wr32(r9, s[22]);
    _cfg_wr32(r10, s[16]);
    r1 = _cfg_rd32((sp + 0x14u));
    r5 = (r5) + (0xcu);
    r6 = (r6) + (0x24u);
    r7 = (r7) + (0xcu);
    _cfg_wr32(r1, s[17]);
    r1 = _cfg_rd32((sp + 0xa4u));
    r8 = (r8) + (0x24u);
    r9 = (r9) + (0x24u);
    r10 = (r10) + (0x24u);
    s[0] = _cfg_rd32((r1 + 0x50u));
    s[0] = _cfg_u32(_cfg_f32(s[23]) * _cfg_f32(s[0]));
    _cfg_wr32(r11, s[0]);
    r1 = _cfg_rd32((sp + 0xbcu));
    r11 = (r11) + (0x24u);
    s[0] = _cfg_rd32(r1);
    _cfg_wr32(r2, s[0]);
    r1 = _cfg_rd32((sp + 0x14u));
    r2 = (r2) + (0x24u);
    { u32 _b = lr;
    s[0] = _cfg_rd32(_b + 0u);
    lr = _b + 4u;
    }
    r1 = (r1) + (0x24u);
    _cfg_wr32((sp + 0x14u), r1);
    r1 = _cfg_rd32((sp + 0xbcu));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    r1 = (r1) + (0x4u);
    _cfg_wr32((sp + 0xbcu), r1);
    _cfg_wr32(r0, s[0]);
    r0 = (r0) + (0x24u);
    if (!Z) { goto L_003deff4; }
    r0 = _cfg_rd32((sp + 0xa0u));
    r0 = (r0) + (0x90u);
    _cfg_wr32((sp + 0xa0u), r0);
L_003df09c:;
    r0 = _cfg_rd32((sp + 0x68u));
    r1 = _cfg_rd32((sp + 0x6cu));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32((sp + 0x68u), r0);
    if (Z || (N != V)) { goto L_003dee8c; }
L_003df0b4:;
    sp = (sp) + (0xccu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
    sp = (sp) + (0x10u);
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

extern "C" u32 __h18_call_0027e92c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e92c"); // 0x0027e92c
extern "C" u32 __h18_call_003ade40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ade40"); // 0x003ade40
extern "C" u32 __h18_call_0027e584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e584"); // 0x0027e584
extern "C" u32 __h18_call_003aea88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aea88"); // 0x003aea88
extern "C" u32 __h18_call_00229df0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00229df0"); // 0x00229df0
extern "C" u32 __h18_call_003ae7ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ae7ac"); // 0x003ae7ac
extern "C" u32 __h18_call_003ae50c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ae50c"); // 0x003ae50c
extern "C" u32 __h18_call_0023de14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023de14"); // 0x0023de14
extern "C" u32 __h18_call_00229ca4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00229ca4"); // 0x00229ca4
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002cf074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002cf074"); // 0x002cf074
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_00229c68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00229c68"); // 0x00229c68
// DECOMP_FUNC(0x003ca184, 980)
extern "C" u32 __h18_lift_003ca184(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ca184");
extern "C" u32 __h18_lift_003ca184(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    r7 = 0x439ca8u;
    r6 = 0x0u;
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x8000u), N, Z);
    if (Z) { goto L_003ca1ec; }
    r0 = 0x434290u;
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e92c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (!Z && (N == V)) { goto L_003ca544; }
    r0 = _cfg_rd32(r5);
    r1 = (r0) + (0x4000u);
    r1 = (r1) + (0x4a0u);
    r2 = _cfg_rd32(r1);
    r2 = (r2) & ~(0x8000u);
    _cfg_wr32(r1, r2);
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_003ade40(r0, r1, r2, r3);
L_003ca1ec:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027e584(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ca284; }
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0x4000u);
    r0 = (r0) + (0x4a0u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_003ca250; }
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x80u), N, Z);
    if (!Z) { goto L_003ca284; }
    r0 = (r0) | (0x80u);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_003aea88(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x2cu));
    r0 = _cfg_rd32(r7);
    r2 = 0x1u;
    r0 = __h18_call_00229df0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003ca284;
L_003ca250:;
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { goto L_003ca284; }
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    if (!Z) { goto L_003ca284; }
    r0 = (r0) | (0x1000u);
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_003aea88(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x2cu));
    r0 = _cfg_rd32(r7);
    r2 = 0x1u;
    r0 = __h18_call_00229df0(r0, r1, r2, r3);
L_003ca284:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_003ae7ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ca540; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r2 = (r0) + (0x100u);
    r1 = (r0) + (0x14cu);
    r0 = _cfg_rd32(r7);
    r2 = (r2) + (0x4eu);
    r0 = __h18_call_003ae50c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r7 = 0x0u;
    r6 = 0x1u;
    _cfg_logic_f((r0) & (0x80u), N, Z);
    r8 = 0x6u;
    if (Z) { goto L_003ca2ec; }
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003ca330; }
    r0 = __h18_call_0023de14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ca330; }
    goto L_003ca314;
L_003ca2ec:;
    _cfg_logic_f((r0) & (0x1000u), N, Z);
    if (Z) { goto L_003ca348; }
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003ca330; }
    r0 = __h18_call_0023de14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ca330; }
L_003ca314:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4cu), r8);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4eu), r7);
    goto L_003ca348;
L_003ca330:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4cu), r6);
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4eu), r6);
L_003ca348:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16s((r0 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003ca53c; case 1u: goto L_003ca3a0; case 2u: goto L_003ca3d8; case 3u: goto L_003ca3d8; case 4u: goto L_003ca480; case 5u: goto L_003ca53c; case 6u: goto L_003ca3c0; case 7u: goto L_003ca494; case 8u: goto L_003ca424; case 9u: goto L_003ca4f4; case 10u: goto L_003ca4f4; case 11u: goto L_003ca480; case 12u: goto L_003ca53c; case 13u: goto L_003ca4f4; case 14u: goto L_003ca518; case 15u: goto L_003ca3c0; default: break; } }
    goto L_003ca53c;
L_003ca3a0:;
    r3 = _cfg_rd32(r5);
    r2 = 0x3c7u;
    r0 = 0x434278u;
    r1 = 0x5u;
    r3 = _cfg_rd32((r3 + 0x84u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = (r3) * (r2);
    goto L_003ca41c;
L_003ca3c0:;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_00229ca4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003ca53c;
L_003ca3d8:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16s((r0 + 0x4eu));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002cf074(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003ca4ac; }
    r2 = _cfg_rd32(r5);
    r3 = 0x3c7u;
    r0 = 0x434278u;
    r1 = 0x7u;
    r2 = _cfg_rd32((r2 + 0x84u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = (r2) * (r3);
L_003ca41c:;
    r0 = (r0) + ((r2 << 2u));
    goto L_003ca538;
L_003ca424:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16s((r0 + 0x4eu));
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ca45c; }
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002cf074(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003ca4ac; }
L_003ca45c:;
    r3 = _cfg_rd32(r5);
    r0 = 0x3c7u;
    r1 = 0x434278u;
    r3 = _cfg_rd32((r3 + 0x84u));
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = 0x7u;
    r0 = (r3) * (r0);
    r0 = (r2) + ((r0 << 2u));
    goto L_003ca538;
L_003ca480:;
    r0 = r5;
    r0 = __h18_call_00229c68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003ca53c;
L_003ca494:;
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16s((r0 + 0x4eu));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    _cfg_wr32((r4 + 0x5a0u), r0);
    if (Z) { goto L_003ca4d0; }
L_003ca4ac:;
    r3 = _cfg_rd32(r5);
    r0 = 0x3c7u;
    r1 = 0x434278u;
    r3 = _cfg_rd32((r3 + 0x84u));
    r2 = _cfg_rd32((r1 + 0x4u));
    r1 = 0x5u;
    r0 = (r3) * (r0);
    r0 = (r2) + ((r0 << 2u));
    goto L_003ca538;
L_003ca4d0:;
    r3 = _cfg_rd32(r5);
    r2 = 0x3c7u;
    r0 = 0x434278u;
    r1 = 0xbu;
    r3 = _cfg_rd32((r3 + 0x84u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = (r3) * (r2);
    r0 = (r0) + ((r2 << 2u));
    goto L_003ca538;
L_003ca4f4:;
    r3 = _cfg_rd32(r5);
    r2 = 0x3c7u;
    r0 = 0x434278u;
    r1 = 0x7u;
    r3 = _cfg_rd32((r3 + 0x84u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r2 = (r3) * (r2);
    r0 = (r0) + ((r2 << 2u));
    goto L_003ca538;
L_003ca518:;
    r2 = _cfg_rd32(r5);
    r0 = 0x3c7u;
    r1 = 0x434278u;
    r2 = _cfg_rd32((r2 + 0x84u));
    r3 = _cfg_rd32((r1 + 0x4u));
    r1 = 0x5u;
    r0 = (r2) * (r0);
    r0 = (r3) + ((r0 << 2u));
L_003ca538:;
    _cfg_wr8((r0 + 0x9u), r1);
L_003ca53c:;
    r6 = 0x1u;
L_003ca540:;
    r0 = r6;
L_003ca544:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}


// DECOMP_FUNC(0x00147300, 984)
// 239 ARM instructions through unconditional pop; 28 trailing data bytes.
extern "C" u32 __h18_lift_00147300(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("engine_func_00147300");
extern "C" u32 __h18_lift_00147300(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r7 = r1;
    r8 = r2;
    r9 = r3;
    sp -= 56u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    s[26] = s[1];
    sp = (sp) - (0x4cu);
    s[21] = s[0];
    r0 = (sp) + (0xacu);
    s[27] = 0x0u;
    { u32 _b = r0;
    r5 = _cfg_rd32(_b + 0u);
    r11 = _cfg_rd32(_b + 4u);
    }
    r6 = _cfg_rd32((sp + 0xb4u));
    _cfg_vcmp_f(s[26], s[27], N, Z, C, V);
    r10 = _cfg_rd32((sp + 0xa8u));
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_00147350; }
    r0 = s[26];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00147358; }
L_00147350:;
    /* nop/hint */
    r0 = __h18_call_002bce48(r0, r1, r2, r3);
L_00147358:;
    s[2] = _cfg_rd32((r5 + 0x28u));
    s[1] = _cfg_rd32((r5 + 0x2cu));
    s[0] = 0x3f800000u;
    s[6] = _cfg_rd32(r5);
    s[4] = _cfg_rd32((r5 + 0x8u));
    s[9] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[8] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[2]));
    s[3] = _cfg_rd32((r5 + 0x18u));
    s[6] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[0]));
    s[7] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[5] = _cfg_rd32((r5 + 0x14u));
    s[24] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[2]));
    r0 = 0x4d4638u;
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[8]));
    s[17] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[18] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[5]));
    s[25] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[17]));
    s[19] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[20] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[21]) / _cfg_f32(s[24]));
    s[4] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[20]));
    s[5] = _cfg_u32(_cfg_f32(s[25]) * _cfg_f32(s[0]));
    s[22] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[9]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[3]));
    if (Z) { goto L_00147444; }
    s[0] = _cfg_rd32((r0 + 0x4u));
    s[6] = _cfg_u32(_cfg_f32(s[21]) - _cfg_f32(s[24]));
    s[3] = _cfg_u32(_cfg_f32(s[22]) - _cfg_f32(s[21]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x50u), s[0]);
    s[16] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[6]));
    s[23] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    _cfg_vcmp_f(s[16], s[27], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { s[3] = 0x3c23d70au; }
    if (!C || Z) { s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3])); }
    _cfg_vcmp_f(s[23], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C || Z) { s[3] = 0x40000000u; }
    if (!C || Z) { s[23] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[3])); }
    s[3] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[0]));
    s[0] = _cfg_rd32(r0);
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[25] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[3]));
    _cfg_wr32((r4 + 0x5cu), s[2]);
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[4]));
    s[28] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    s[29] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    goto L_00147488;
L_00147444:;
    s[28] = s[19];
    s[29] = s[20];
    s[1] = s[17];
    s[0] = s[18];
    s[16] = s[24];
    s[23] = s[22];
    _cfg_vcmp_f(s[22], s[21], N, Z, C, V);
    s[3] = _cfg_rd32((r4 + 0x48u));
    _cfg_wr32((r4 + 0x50u), s[21]);
    /* vmrs apsr_nzcv, fpscr */
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    if (Z || (N != V)) { _cfg_wr32((r4 + 0x5cu), s[27]); }
    if (Z || (N != V)) { goto L_00147488; }
    s[4] = _cfg_u32(_cfg_f32(s[22]) - _cfg_f32(s[21]));
    s[3] = _cfg_u32(_cfg_f32(s[22]) / _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x5cu), s[2]);
L_00147488:;
    s[2] = _cfg_rd32((r4 + 0x5cu));
    r0 = 0x1ff81000u;
    s[6] = 0x3f000000u;
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[26]));
    _cfg_wr32((r4 + 0x5cu), s[2]);
    r1 = _cfg_rd8((r0 + 0x84u));
    s[3] = _cfg_rd32((r4 + 0x50u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { s[27] = _cfg_rd32((r0 + 0x80u)); }
    s[4] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[16]));
    r0 = r7;
    s[2] = _cfg_u32(_cfg_f32(s[27]) * _cfg_f32(s[2]));
    s[5] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[3]));
    s[4] = s[16];
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[6]));
    _cfg_wr32((r4 + 0x5cu), s[2]);
    s[3] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    s[5] = s[23];
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    s[26] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[2]));
    s[3] = s[28];
    s[2] = s[29];
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[25]));
    s[27] = _cfg_u32(_cfg_f32(s[26]) - _cfg_f32(s[25]));
    r0 = __h18_call_002ad4fc(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r7;
    r0 = __h18_call_002bc0b4(r0, r1, r2, r3);
    s[5] = s[23];
    s[4] = s[16];
    s[3] = s[28];
    s[2] = s[29];
    s[1] = s[26];
    s[0] = s[27];
    r0 = r9;
    r0 = __h18_call_002ad4fc(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r9;
    r0 = __h18_call_002bc0b4(r0, r1, r2, r3);
    r2 = (sp) + (0xcu);
    r1 = sp;
    r0 = r11;
    r0 = __h18_call_0013a92c(r0, r1, r2, r3);
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x18u);
    r5 = (sp) + (0xcu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = (sp) + (0xcu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x24u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = (sp) + (0x18u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r3 = (r4) + (0x30u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = (r4) + (0x3cu);
    { u32 _a = (sp + 0x24u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    s[0] = _cfg_rd32((r4 + 0x50u));
    r2 = _cfg_rd32((sp + 0x2cu));
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[21]));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = (sp) + (0x3cu);
    s[0] = _cfg_rd32(sp);
    s[6] = _cfg_rd32((sp + 0x24u));
    r2 = (sp) + (0x18u);
    r1 = (sp) + (0x30u);
    r0 = r8;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[3]) * _cfg_f32(s[6])));
    _cfg_wr32(sp, s[0]);
    s[1] = _cfg_rd32((sp + 0x4u));
    s[4] = _cfg_rd32((sp + 0x28u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    _cfg_wr32((sp + 0x4u), s[1]);
    s[2] = _cfg_rd32((sp + 0x8u));
    s[5] = _cfg_rd32((sp + 0x2cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[3]) * _cfg_f32(s[5])));
    _cfg_wr32((sp + 0x8u), s[2]);
    s[3] = _cfg_rd32((r4 + 0x5cu));
    s[7] = _cfg_rd32((sp + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[3]) * _cfg_f32(s[7])));
    _cfg_wr32((sp + 0x30u), s[0]);
    s[6] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[6]));
    _cfg_wr32((sp + 0x3cu), s[6]);
    s[0] = _cfg_rd32((sp + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    _cfg_wr32((sp + 0x34u), s[1]);
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[4]));
    _cfg_wr32((sp + 0x40u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x5cu));
    s[1] = _cfg_rd32((sp + 0x14u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    _cfg_wr32((sp + 0x38u), s[2]);
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    _cfg_wr32((sp + 0x44u), s[0]);
    r0 = __h18_call_002b7b70(r0, r1, r2, r3);
    s[1] = _cfg_rd32(sp);
    s[2] = _cfg_rd32((sp + 0xcu));
    s[0] = _cfg_rd32((r4 + 0x5cu));
    r3 = (sp) + (0x3cu);
    r2 = (r5) + (0xcu);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    r1 = (sp) + (0x30u);
    r0 = r10;
    _cfg_wr32((sp + 0x30u), s[1]);
    s[2] = _cfg_rd32((sp + 0x24u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x3cu), s[1]);
    s[1] = _cfg_rd32((sp + 0x4u));
    s[2] = _cfg_rd32((sp + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    _cfg_wr32((sp + 0x34u), s[1]);
    s[0] = _cfg_rd32((sp + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x40u), s[0]);
    s[1] = _cfg_rd32((r4 + 0x5cu));
    s[0] = _cfg_rd32((sp + 0x8u));
    s[2] = _cfg_rd32((sp + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    _cfg_wr32((sp + 0x38u), s[0]);
    s[1] = _cfg_rd32((sp + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x44u), s[0]);
    r0 = __h18_call_002b7b70(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x54u), s[16]);
    _cfg_wr32((r4 + 0x58u), s[23]);
    _cfg_wr32((r4 + 0x8u), s[20]);
    _cfg_wr32((r4 + 0xcu), s[19]);
    _cfg_wr32((r4 + 0x10u), s[24]);
    _cfg_wr32((r4 + 0x14u), s[22]);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[17]);
    _cfg_wr32(_b + 4u, s[18]);
    }
    s[0] = _cfg_rd32((r4 + 0x50u));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[25]));
    _cfg_wr32((r4 + 0x4cu), s[1]);
    s[2] = _cfg_rd32((r4 + 0x5cu));
    sp = (sp) + (0x4cu);
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    sp += 56u;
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

extern "C" u32 __h18_call_002ae18c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ae18c"); // 0x002ae18c
extern "C" u32 __h18_call_0029c56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c56c"); // 0x0029c56c
extern "C" u32 __h18_call_0024efe8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0024efe8"); // 0x0024efe8
extern "C" u32 __h18_call_002872a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002872a4"); // 0x002872a4
extern "C" u32 __h18_call_0029bdb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bdb4"); // 0x0029bdb4
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002bf41c"); // 0x002bf41c
extern "C" u32 __h18_call_001eb71c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001eb71c"); // 0x001eb71c
extern "C" u32 __h18_call_0024eed4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0024eed4"); // 0x0024eed4
// DECOMP_FUNC(0x002204a8, 984)
extern "C" u32 __h18_lift_002204a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002204a8");
extern "C" u32 __h18_lift_002204a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r10 = r1;
    r9 = r2;
    r1 = 0x43dfc0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r4 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022085c; }
    r3 = _cfg_rd32((r4 + 0x5f4u));
    (void)_cfg_sub_f(r0, 0xc8u, N, Z, C, V);
    r2 = 0x1u;
    _cfg_wr32((r4 + 0x5f8u), r3);
    r3 = _cfg_rd32((r4 + 0x600u));
    _cfg_wr32((r4 + 0x600u), r0);
    r8 = 0x0u;
    _cfg_wr32((r4 + 0x5fcu), r3);
    r1 = _cfg_rd32(r1);
    r1 = (r1) + (0x400u);
    r1 = (r1) + (0x204u);
    if (Z) { goto L_00220514; }
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x600u));
    if (N != V) { _cfg_wr32((r4 + 0x5f4u), r8); }
    if (N == V) { _cfg_wr32((r4 + 0x5f4u), r2); }
    if (N == V) { r0 = (r0) - (0x64u); }
    _cfg_wr32((r4 + 0x604u), r0);
    goto L_00220520;
L_00220514:;
    r0 = 0xbu;
    _cfg_wr32((r4 + 0x604u), r0);
    _cfg_wr32((r4 + 0x5f4u), r2);
L_00220520:;
    r0 = _cfg_rd8((r4 + 0x5f0u));
    s[16] = 0x0u;
    s[17] = 0x42960000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = (r4) + (0x500u);
    if (Z) { goto L_002207e8; }
    r11 = (r4) + (0x400u);
    r11 = (r11) + (0x10cu);
    r1 = _cfg_rd32((r4 + 0x5e8u));
    r0 = r11;
    r0 = __h18_call_002ae18c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0xf1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00220564; }
    r0 = _cfg_rd32((r4 + 0x5e8u));
    r1 = 0x0u;
    r0 = __h18_call_0029c56c(r0, r1, r2, r3);
L_00220564:;
    r0 = _cfg_rd32((r4 + 0x5e8u));
    r6 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002205a0; }
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x10u));
    r5 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N) { goto L_002205a0; }
L_00220588:;
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_0024efe8(r0, r1, r2, r3);
    r5 = _cfg_sub_f(r5, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!N) { goto L_00220588; }
L_002205a0:;
    r0 = _cfg_rd32((r4 + 0x5e4u));
    s[0] = s[16];
    r7 = (r4) + (0x400u);
    r7 = (r7) + (0x1e4u);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002872a4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
    s[0] = r9;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r5 = (r4) + (0x400u);
    if (Z) { r0 = 0x26e97cu; }
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r5 + 0x1d8u), s[0]);
    _cfg_wr32((r5 + 0x1dcu), s[16]);
    if (Z) { goto L_00220604; }
    (void)_cfg_sub_f(r10, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x24807cu; }
    if (Z) { goto L_00220604; }
    (void)_cfg_sub_f(r10, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x1240ccu; }
    if (Z) { _cfg_wr32((r4 + 0x5e0u), r0); }
    goto L_00220608;
L_00220604:;
    _cfg_wr32((r4 + 0x5e0u), r0);
L_00220608:;
    r0 = _cfg_rd32((r5 + 0x240u));
    r2 = 0x44u;
    r1 = r11;
    _cfg_wr32((r5 + 0x244u), r0);
    r0 = (r4) + (0x550u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x254u), s[16]);
    _cfg_wr32((r5 + 0x250u), s[16]);
    _cfg_wr32((r5 + 0x24cu), s[16]);
    _cfg_wr32((r5 + 0x240u), s[16]);
    r0 = _cfg_rd32((r4 + 0x5f4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00220654; }
    _cfg_wr32((r5 + 0x248u), s[17]);
    r0 = _cfg_rd32((r4 + 0x5f8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { s[0] = 0xc2960000u; }
    if (Z) { _cfg_wr32((r5 + 0x250u), s[0]); }
    goto L_00220664;
L_00220654:;
    _cfg_wr32((r5 + 0x248u), s[16]);
    r0 = _cfg_rd32((r4 + 0x5f8u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr32((r5 + 0x250u), s[17]); }
L_00220664:;
    r5 = 0x0u;
L_00220668:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x630u));
    r0 = __h18_call_002bf41c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r6 + 0x630u)); }
    if (!Z) { r0 = __h18_call_001eb71c(r0, r1, r2, r3); }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00220668; }
    r0 = _cfg_rd32((r4 + 0x604u));
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r1 + 0x6c8u));
    _cfg_wr32((r4 + 0x5e8u), r0);
    r1 = _cfg_rd32((r1 + 0x658u));
    _cfg_wr32((r4 + 0x5e4u), r1);
    _cfg_wr8((r4 + 0x5f1u), r8);
    r6 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002206e0; }
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x10u));
    r5 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N) { goto L_002206e0; }
L_002206c8:;
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_0024efe8(r0, r1, r2, r3);
    r5 = _cfg_sub_f(r5, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!N) { goto L_002206c8; }
L_002206e0:;
    r0 = _cfg_rd32((r4 + 0x5e4u));
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002872a4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = _cfg_rd32((r0 + 0x8u));
    r6 = _cfg_rd32((r0 + 0x4cu));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00220740; }
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x10u));
    r5 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N) { goto L_00220740; }
L_00220728:;
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_0024efe8(r0, r1, r2, r3);
    r5 = _cfg_sub_f(r5, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!N) { goto L_00220728; }
L_00220740:;
    r0 = _cfg_rd32((r4 + 0x5e4u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r6 = _cfg_rd32((r0 + 0x50u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00220780; }
    r0 = _cfg_rd32((r6 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x10u));
    r5 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N) { goto L_00220780; }
L_00220768:;
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_0024efe8(r0, r1, r2, r3);
    r5 = _cfg_sub_f(r5, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!N) { goto L_00220768; }
L_00220780:;
    r0 = 0x5u;
    _cfg_wr32((r4 + 0x5ecu), r0);
    r0 = _cfg_rd32((r4 + 0x600u));
    (void)_cfg_sub_f(r0, 0xc8u, N, Z, C, V);
    if (Z) { goto L_002207b4; }
    r0 = _cfg_rd32((r4 + 0x5fcu));
    (void)_cfg_sub_f(r0, 0xc8u, N, Z, C, V);
    if (!Z) { goto L_0022085c; }
    r0 = _cfg_rd32((r4 + 0x740u));
    r1 = 0x0u;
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
    r12 = _cfg_rd32(sp + 32u);
    lr = _cfg_rd32(sp + 36u);
    sp += 40u;
    return __h18_call_0024eed4(r0, r1, r2, r3);
L_002207b4:;
    r0 = _cfg_rd32((r4 + 0x630u));
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x740u), r0);
    r0 = 0x0u;
    r0 = __h18_call_0024eed4(r0, r1, r2, r3);
    r1 = 0x2u;
    r0 = 0x0u;
    r0 = __h18_call_0024eed4(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r1 = 0x3u;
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
    r0 = 0x0u;
    return __h18_call_0024eed4(r0, r1, r2, r3);
L_002207e8:;
    r0 = _cfg_rd32((r4 + 0x604u));
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x6c8u));
    _cfg_wr32((r4 + 0x5e8u), r0);
    r0 = _cfg_rd32(r1);
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x658u));
    _cfg_wr32((r4 + 0x5e4u), r0);
    _cfg_wr8((r4 + 0x5f1u), r8);
    r0 = _cfg_rd32((r4 + 0x600u));
    (void)_cfg_sub_f(r0, 0xc8u, N, Z, C, V);
    if (!Z) { goto L_0022082c; }
    r0 = _cfg_rd32((r4 + 0x630u));
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x740u), r0);
    r0 = r1;
    r0 = __h18_call_0024eed4(r0, r1, r2, r3);
L_0022082c:;
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x5ecu), r0);
    r0 = _cfg_rd32((r4 + 0x5f4u));
    r1 = (r4) + (0x400u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr32((r1 + 0x240u), s[16]); }
    if (!Z) { _cfg_wr32((r1 + 0x240u), s[17]); }
    _cfg_wr32((r1 + 0x24cu), s[16]);
    r1 = _cfg_rd32((r4 + 0x600u));
    r4 = (r4) + (0x400u);
    r4 = (r4) + (0x1f8u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
L_0022085c:;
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


// DECOMP_FUNC(0x003aed84, 984)
// 244 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_003aed84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003aed84");
extern "C" u32 __h18_lift_003aed84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[2176];
    _cfg_zero_sp(sp_buf, 2176u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 2176));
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
    sp = (sp) - (0x800u);
    sp = (sp) - (0x94u);
    r6 = (~(0x0u));
    r9 = sp;
    r11 = 0x0u;
    r4 = r11;
    _cfg_wr32((sp + 0x888u), r11);
    _cfg_wr32((sp + 0x88cu), r11);
L_003aeda8:;
    r0 = (r9) + ((r4 << 3u));
    _cfg_wr32(r0, r6);
    _cfg_wr32((r0 + 0x368u), r6);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = (r4) + ((r4 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r4 << 6u));
    r5 = _cfg_add_f(r0, (r1 << 2u), N, Z, C, V);
    if (Z) { goto L_003aeeac; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0x62u));
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    /* nop/hint */
    if (Z) { goto L_003aeeac; }
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003aeeac; }
    r0 = _cfg_rd32((r5 + 0xf0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003aeeac; }
    r8 = 0x0u;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027e964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_003aee34; }
    r0 = _cfg_rd8((r5 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { r8 = 0x1u; }
L_003aee34:;
    r0 = (sp) + (0x800u);
    r0 = (r0) + (0x88u);
    r3 = 0x0u;
    lr = _cfg_rd32((r0 + (r8 << 2u)));
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003aee80; }
    r2 = 0x6du;
    r12 = _cfg_rd16s((r7 + 0x6eu));
    r1 = (r8) * (r2);
    r0 = lr;
    r2 = (r9) + ((r1 << 3u));
L_003aee60:;
    r10 = _cfg_rd32(r2);
    r2 = (r2) + (0x8u);
    (void)_cfg_sub_f(r10, r12, N, Z, C, V);
    if (Z) { r3 = 0x1u; }
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003aee60; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003aeeac; }
L_003aee80:;
    r0 = 0x6du;
    r1 = _cfg_rd16s((r7 + 0x6eu));
    r0 = (r8) * (r0);
    r2 = (lr) + (0x1u);
    r0 = (r9) + ((r0 << 3u));
    _cfg_wr32((r0 + (lr << 3u)), r1);
    r0 = (r0 + (lr << 3u));
    r3 = _cfg_rd32(r5);
    r1 = (sp) + (0x800u);
    r1 = (r1) + (0x88u);
    _cfg_wr32((r0 + 0x4u), r3);
    _cfg_wr32((r1 + (r8 << 2u)), r2);
L_003aeeac:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003aeda8; }
    r0 = _cfg_rd32((sp + 0x888u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003aeed8; }
    r1 = r0;
    r3 = 0x217690u;
    r2 = 0x8u;
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_003aeed8:;
    r0 = _cfg_rd32((sp + 0x88cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003aeef8; }
    r1 = r0;
    r3 = 0x217690u;
    r2 = 0x8u;
    r0 = (r9) + (0x368u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
L_003aeef8:;
    r10 = 0x0u;
    r7 = r10;
    _cfg_wr32((sp + 0x884u), r10);
L_003aef04:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = (r7) + ((r7 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r7 << 6u));
    r8 = _cfg_add_f(r0, (r1 << 2u), N, Z, C, V);
    if (Z) { goto L_003af138; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r8 + 0x62u));
    /* nop/hint */
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_003af138; }
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003af138; }
    r1 = _cfg_rd32((sp + 0x898u));
    r3 = (r10) + ((r10 << 1u));
    _cfg_logic_f((r0) & (0x2u), N, Z);
    r6 = (r1) + ((r3 << 3u));
    if (Z) { goto L_003aef7c; }
    r0 = (~(0x0u));
    _cfg_wr32(r6, r0);
    _cfg_wr8((r6 + 0x4u), r11);
    _cfg_wr32((r6 + 0x8u), r11);
    _cfg_wr32((r6 + 0xcu), r11);
    goto L_003af0e0;
L_003aef7c:;
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_003aefd4; }
    r0 = _cfg_rd16((r5 + 0xceu));
    r4 = 0x1u;
    _cfg_wr32(r6, r0);
    _cfg_wr8((r6 + 0x4u), r11);
    _cfg_wr32((r6 + 0x8u), r11);
L_003aef98:;
    r0 = (r4) - (0x1u);
    r0 = __h18_call_0025452c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003aefc4; }
    r0 = _cfg_rd16((r0 + 0x46u));
    r1 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003aefc4; }
    _cfg_wr32((r6 + 0xcu), r4);
    goto L_003af0e0;
L_003aefc4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003aef98; }
    goto L_003af0e0;
L_003aefd4:;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003af138; }
    r0 = _cfg_rd32((sp + 0x884u));
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003af014; }
    r1 = _cfg_rd32((sp + 0x884u));
    r3 = _cfg_rd16s((r5 + 0x6eu));
    r0 = (sp) + (0x6d0u);
L_003aeff8:;
    { u32 _a = r0; u32 _wb = (r0 + 0x4u); r12 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (Z) { r2 = 0x1u; }
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003aeff8; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003af138; }
L_003af014:;
    r1 = _cfg_rd32((sp + 0x884u));
    r2 = _cfg_rd16s((r5 + 0x6eu));
    r0 = (sp) + (0x6d0u);
    r4 = 0x1u;
    _cfg_wr32((r0 + (r1 << 2u)), r2);
    r0 = _cfg_rd16((r5 + 0xceu));
    _cfg_wr32(r6, r0);
    _cfg_wr8((r6 + 0x4u), r4);
    r0 = _cfg_rd32((sp + 0x884u));
    r1 = _cfg_rd32((r8 + 0xf0u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x884u), r0);
    if (N == V) { r0 = (r6) + (0x8u); }
    if (N == V) { { u32 _b = r0; _cfg_wr32(_b + 0u, r4); _cfg_wr32(_b + 4u, r11); } }
    if (N == V) { goto L_003af0e0; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0027e964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_003af0cc; }
    r0 = _cfg_rd8((r8 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r6 + 0x8u), r4); }
    if (Z) { goto L_003af0cc; }
L_003af080:;
    _cfg_wr32((r6 + 0xcu), r11);
    r1 = _cfg_rd32((r6 + 0x8u));
    r2 = (sp) + (0x800u);
    r2 = (r2) + (0x88u);
    r0 = 0x0u;
    r3 = _cfg_rd32((r2 + (r1 << 2u)));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003af0e0; }
    r2 = 0x6du;
    r1 = (r1) * (r2);
    r2 = (r9) + ((r1 << 3u));
L_003af0ac:;
    r1 = _cfg_rd32((r2 + (r0 << 3u)));
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_003af0e0; }
    r12 = _cfg_rd16s((r5 + 0x6eu));
    (void)_cfg_sub_f(r1, r12, N, Z, C, V);
    if (!Z) { goto L_003af0d4; }
    _cfg_wr32((r6 + 0xcu), r0);
    goto L_003af0e0;
L_003af0cc:;
    _cfg_wr32((r6 + 0x8u), r11);
    goto L_003af080;
L_003af0d4:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003af0ac; }
L_003af0e0:;
    r0 = 0x1c6u;
    r1 = 0x7u;
    r0 = _cfg_rd16((r0 + r5));
    _cfg_wr16((r6 + 0x10u), r0);
    r0 = _cfg_rd16s((r8 + 0x62u));
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    _cfg_wr8((r6 + 0x12u), r0);
    r0 = _cfg_rd16s((r8 + 0x62u));
    r1 = 0xau;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    _cfg_wr8((r6 + 0x13u), r0);
    r0 = _cfg_rd16s((r8 + 0x62u));
    r1 = 0xbu;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    _cfg_wr8((r6 + 0x14u), r0);
    r0 = _cfg_rd16s((r8 + 0x62u));
    r1 = 0x14u;
    r0 = __h18_call_00255398(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    r10 = (r10) + (0x1u);
    _cfg_wr8((r6 + 0x15u), r0);
L_003af138:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003aef04; }
    sp = (sp) + (0x800u);
    sp = (sp) + (0x9cu);
    r0 = r10;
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

// DECOMP_FUNC(0x0012e6a4, 992)
// 243 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_0012e6a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012e6a4");
extern "C" u32 __h18_lift_0012e6a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = r0;
    r5 = r2;
    r8 = r3;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    if (Z) { goto L_0012e6d4; }
    r0 = _cfg_rd32(r1);
    r2 = 0x40000012u;
    r0 = (r2) & ~(r0); _cfg_logic_f(r0, N, Z);
    if (Z) { r6 = r1; }
    if (Z) { goto L_0012e6d8; }
L_0012e6d4:;
    r6 = 0x0u;
L_0012e6d8:;
    r0 = _cfg_rd32(r8);
    r2 = 0x4u;
    r1 = 0x220u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r8;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r10 = 0x0u;
    r11 = 0x1u;
    if (Z) { r7 = 0x0u; }
    if (Z) { goto L_0012e8f8; }
    r1 = r8;
    r2 = r6;
    r9 = r6;
    r3 = r5;
    r0 = __h18_call_002b5498(r0, r1, r2, r3);
    r1 = 0x421434u;
    r7 = 0x476634u;
    s[17] = 0x3f800000u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x148u), r10);
    _cfg_wr32((r0 + 0x14cu), r10);
    _cfg_wr32((r0 + 0x150u), r10);
    _cfg_wr32((r0 + 0x154u), r10);
    _cfg_wr32((r0 + 0x158u), r10);
    _cfg_wr32((r0 + 0x15cu), r10);
    _cfg_wr32((r0 + 0x160u), r10);
    _cfg_wr32((r0 + 0x164u), r10);
    _cfg_wr32((r0 + 0x168u), r10);
    r2 = _cfg_rd32((r0 + 0x16cu));
    s[16] = 0x0u;
    r2 = (r2) & (0xc0000000u);
    r2 = (r2) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0x16cu), r2);
    _cfg_wr32((r0 + 0x170u), r10);
    _cfg_wr32((r0 + 0x174u), r10);
    _cfg_wr32((r0 + 0x178u), r10);
    r0 = (r0 + 0x178u);
    _cfg_wr32((r0 + 0x4u), r10);
    _cfg_wr32((r0 + 0x8u), r10);
    r1 = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = _cfg_rd32((r5 + 0x10u));
    r0 = (r0) - (0x178u);
    r6 = (r0) + (0x18cu);
    _cfg_wr32((r0 + 0x188u), r1);
    r1 = _cfg_rd32(r7);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { goto L_0012e7f4; }
    r0 = (r7) + (0x0u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0012e7f4; }
    r0 = 0x4efd6cu;
    s[0] = s[16];
    _cfg_wr32(r0, s[17]);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[17]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x24u), s[0]);
    _cfg_wr32((r0 + 0x28u), s[17]);
    _cfg_wr32((r0 + 0x2cu), s[0]);
    r0 = (r7) + (0x0u);
    r0 = r0;
L_0012e7f4:;
    r1 = 0x4efd6cu;
    r0 = r6;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    r0 = (r6) + (0x30u);
    r7 = r0;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { goto L_0012e864; }
    r0 = 0x476634u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0012e864; }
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
L_0012e864:;
    r1 = 0x4efd6cu;
    r0 = r7;
    r0 = __h18_call_002c00b4(r0, r1, r2, r3);
    _cfg_wr32((r7 + 0x30u), r10);
    r7 = (r7 + 0x30u);
    _cfg_wr8((r7 + 0x4u), r11);
    r7 = (r7) - (0x1ecu);
    r2 = (r7) + (0x218u);
    _cfg_wr8((r7 + 0x1f4u), r10);
    _cfg_wr8((r7 + 0x1f5u), r11);
    _cfg_wr8((r7 + 0x1f6u), r11);
    r0 = _cfg_rd32((r5 + 0x14u));
    r1 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x2u; }
    r0 = (r0) | (r1);
    _cfg_wr8((r7 + 0x1f7u), r0);
    _cfg_wr32((r7 + 0x1f8u), r10);
    _cfg_wr32((r7 + 0x1fcu), r10);
    _cfg_wr32((r7 + 0x200u), r10);
    r1 = _cfg_rd32((r7 + 0x204u));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r7 + 0x204u), r1);
    _cfg_wr32((r7 + 0x208u), r10);
    _cfg_wr32((r7 + 0x20cu), r10);
    _cfg_wr32((r7 + 0x210u), r10);
    r1 = _cfg_rd32((r7 + 0x214u));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r7 + 0x214u), r1);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = _cfg_rd8((r9 + 0xd4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    _cfg_wr8((r7 + 0x1f6u), r0);
L_0012e8f8:;
    r0 = _cfg_rd32(r7);
    r1 = r8;
    r2 = _cfg_rd32((r0 + 0x24u));
    r0 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012ea64; }
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = r7;
    r5 = r7;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012e940; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0012ea64; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0012ea64; }
L_0012e940:;
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0012ea64; }
    r1 = (r4) + (0x1cu);
    r3 = _cfg_rd32((r4 + 0x18u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = 0x1u;
    r3 = (r1) - (r3);
    r1 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, _cfg_asr32(r3, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_0012ea40; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r1 << 1u); }
    if (Z) { r6 = 0x1u; }
    r1 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (N == V) { goto L_0012ea40; }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012e99c; }
    r0 = (r2) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_0012e9a4; }
L_0012e99c:;
    r0 = r10;
    goto L_0012ea58;
L_0012e9a4:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = (r6 << 2u);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r8 = r0;
    r0 = (r4) + (0x18u);
    r9 = 0x0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r8; }
    if (Z) { goto L_0012ea04; }
L_0012e9d8:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_0012e9d8; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 2u);
L_0012ea04:;
    r1 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012ea20; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0012ea20:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0x18u), r8);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r6);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = r11;
L_0012ea40:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r1, r5); }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r1 = (r1) + (0x4u);
    _cfg_wr32((r4 + 0x1cu), r1);
L_0012ea58:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { _cfg_wr32((r5 + 0xcu), r0); }
L_0012ea64:;
    r0 = r7;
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

// DECOMP_FUNC(0x002c03ec, 992)
// 244 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_002c03ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c03ec");
extern "C" u32 __h18_lift_002c03ec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r5 = r0;
    r8 = 0x1u;
    r9 = r1;
    r6 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x24u);
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002c0494; }
    r4 = (r5) + (0x10u);
    r0 = r1;
    r0 = __h18_call_0012d23c(r0, r1, r2, r3);
    r1 = sp;
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    _cfg_wr32(sp, r0);
    _cfg_wr8((sp + 0x4u), r8);
    if (Z) { goto L_002c0454; }
    r2 = _cfg_rd32(r4);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd8((r4 + 0x4u));
    _cfg_wr8((sp + 0x4u), r2);
    _cfg_wr8((r4 + 0x4u), r0);
    _cfg_wr32(r4, r1);
L_002c0454:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c0494; }
    r0 = _cfg_rd8((sp + 0x4u));
    r4 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c0494; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002c0494:;
    r0 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002c0520; }
    r4 = (r5) + (0x18u);
    r0 = r9;
    r0 = __h18_call_0012d53c(r0, r1, r2, r3);
    r1 = sp;
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    _cfg_wr32(sp, r0);
    _cfg_wr8((sp + 0x4u), r8);
    if (Z) { goto L_002c04e0; }
    r2 = _cfg_rd32(r4);
    r1 = r0;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd8((r4 + 0x4u));
    _cfg_wr8((sp + 0x4u), r2);
    _cfg_wr8((r4 + 0x4u), r0);
    _cfg_wr32(r4, r1);
L_002c04e0:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c0520; }
    r0 = _cfg_rd8((sp + 0x4u));
    r4 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c0520; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002c0520:;
    r1 = _cfg_rd32(r9);
    r7 = 0xc8u;
    r0 = r9;
    r2 = 0x4u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r4 = r0;
L_002c0540:;
    r7 = _cfg_sub_f(r7, 0x1u, N, Z, C, V);
    _cfg_wr8(r0, r6);
    r0 = (r0 + 0x1u);
    if (!Z) { goto L_002c0540; }
    r0 = _cfg_rd32((r5 + 0x10u));
    r7 = (r4) + (0xbcu);
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (r7); }
    if (Z) { _cfg_wr32(r7, r6); }
    if (!Z) { _cfg_wr32(r7, r0); }
    r0 = _cfg_rd32((r5 + 0x18u));
    r7 = (r4) + (0xc0u);
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (r7); }
    if (Z) { _cfg_wr32(r7, r6); }
    if (!Z) { _cfg_wr32(r7, r0); }
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r7 = 0x2u;
    (void)_cfg_sub_f(r0, 0x80000000u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0xb4u), r6); }
    if (Z) { goto L_002c05cc; }
    (void)_cfg_sub_f(r0, 0x20000000u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0xb4u), r7); }
    if (Z) { goto L_002c05cc; }
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0xb4u), r8); }
L_002c05cc:;
    r0 = _cfg_rd32((r5 + 0x18u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x80000000u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0xb8u), r8); }
    if (Z) { goto L_002c0600; }
    (void)_cfg_sub_f(r0, 0x20000000u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0xb8u), r6); }
    if (Z) { goto L_002c0600; }
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0xb8u), r7); }
L_002c0600:;
    r0 = 0x7010000u;
    r1 = 0x4e465443u;
    r2 = 0x4000000au;
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r4 + 0x4u), r1);
    _cfg_wr32(r4, r2);
    _cfg_wr32((r4 + 0x10u), r6);
    _cfg_wr32((r4 + 0x14u), r6);
    _cfg_wr32((r4 + 0xcu), r6);
    _cfg_wr32((r4 + 0x20u), r6);
    _cfg_wr32((r4 + 0x24u), r6);
    s[0] = 0x3f800000u;
    _cfg_wr32((r4 + 0x28u), r6);
    _cfg_wr32((r4 + 0x2cu), r6);
    _cfg_wr32((r4 + 0x30u), s[0]);
    s[16] = 0x0u;
    _cfg_wr32((r4 + 0x34u), s[0]);
    _cfg_wr32((r4 + 0x38u), s[0]);
    _cfg_wr32((r4 + 0x3cu), s[16]);
    _cfg_wr32((r4 + 0x40u), s[16]);
    _cfg_wr32((r4 + 0x44u), s[16]);
    _cfg_wr32((r4 + 0x48u), s[16]);
    _cfg_wr32((r4 + 0x4cu), s[16]);
    _cfg_wr32((r4 + 0x50u), s[16]);
    r0 = __h18_call_002acbd8(r0, r1, r2, r3);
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
    r1 = (r4) + (0x84u);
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
    r1 = (r0) + (0x20u);
    r0 = _cfg_rd32((r0 + 0x2cu));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r4 + 0xb0u), r0);
    r0 = (r4) + (0xa4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r2 = 0x4u;
    r1 = _cfg_rd32((r4 + 0x18u));
    r1 = (r1) | (0x1u);
    _cfg_wr32((r4 + 0x18u), r1);
    r0 = _cfg_rd32(r9);
    r1 = 0x29cu;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    if (Z) { r4 = r0; }
    if (Z) { goto L_002c0754; }
    r1 = _cfg_rd32((r5 + 0x18u));
    r3 = (sp) + (0x18u);
    r12 = (sp) + (0x4u);
    _cfg_wr32((sp + 0x10u), r1);
    r1 = _cfg_rd8((r5 + 0x1cu));
    s[0] = s[16];
    r7 = 0x1u;
    _cfg_wr8((sp + 0x14u), r1);
    _cfg_wr32((r5 + 0x18u), r6);
    r1 = _cfg_rd32((r5 + 0x10u));
    r2 = r4;
    _cfg_wr32((sp + 0x18u), r1);
    r1 = _cfg_rd8((r5 + 0x14u));
    _cfg_wr8((sp + 0x1cu), r1);
    _cfg_wr32((r5 + 0x10u), r6);
    _cfg_wr32(sp, r3);
    r1 = (sp) + (0x10u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = r5;
    r1 = r9;
    r0 = __h18_call_0013f9b8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c0754; }
    r0 = _cfg_rd8((sp + 0x1cu));
    r5 = _cfg_rd32((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c0754; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002c0754:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x10u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002c0798; }
    r0 = _cfg_rd8((sp + 0x14u));
    r5 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c0798; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002c0798:;
    r0 = _cfg_rd32(r4);
    r1 = r9;
    r2 = _cfg_rd32((r0 + 0x24u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    sp = (sp) + (0x24u);
    r0 = r4;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

extern "C" u32 __h18_call_002673e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002673e8"); // 0x002673e8
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_00267370(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00267370"); // 0x00267370
extern "C" u32 __h18_call_0027dbd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbd8"); // 0x0027dbd8
extern "C" u32 __h18_call_002741cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002741cc"); // 0x002741cc
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_00232c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00232c00"); // 0x00232c00
extern "C" u32 __h18_call_00396260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00396260"); // 0x00396260
extern "C" u32 __h18_call_00396250(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00396250"); // 0x00396250
extern "C" u32 __h18_call_00232b3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00232b3c"); // 0x00232b3c
extern "C" u32 __h18_call_00232b28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00232b28"); // 0x00232b28
extern "C" u32 __h18_call_00232b14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00232b14"); // 0x00232b14
extern "C" u32 __h18_call_00232b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00232b00"); // 0x00232b00
extern "C" u32 __h18_call_00396298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00396298"); // 0x00396298
// DECOMP_FUNC(0x003968d4, 992)
extern "C" u32 __h18_lift_003968d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003968d4");
extern "C" u32 __h18_lift_003968d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x5cu);
    r0 = __h18_call_002673e8(r0, r1, r2, r3);
    r6 = r0;
    r8 = 0x0u;
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    _cfg_wr32((sp + 0x30u), r0);
    if (Z || (N != V)) { goto L_00396c98; }
    r9 = 0x447e88u;
    r10 = 0x43480000u;
    s[17] = 0x0u;
    s[16] = 0x42480000u;
    r11 = 0x0u;
L_00396918:;
    r0 = r4;
    r0 = __h18_call_00267370(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd8s(r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00396c8c; }
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N != V) { goto L_00396c8c; }
    r1 = _cfg_rd16((r5 + 0x12u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003969b0; }
    r0 = __h18_call_0027dbd8(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd16s((r5 + 0x12u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00396c8c; }
    r1 = _cfg_rd32((sp + 0x30u));
    r1 = _cfg_rd16s((r1 + 0x1eu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_00396978; }
    r0 = __h18_call_002741cc(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x30u));
    r1 = _cfg_rd16((r5 + 0x12u));
    _cfg_wr16((r0 + 0x1eu), r1);
L_00396978:;
    r1 = _cfg_rd8s(r5);
    r0 = _cfg_rd32((r7 + 0x4u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00396c88; }
    r0 = _cfg_rd8s((r5 + 0x1u));
    r1 = _cfg_rd32((r7 + 0x8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00396c88; }
    r0 = (r8) + (0x310u);
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00396c88; }
    goto L_00396b2c;
L_003969b0:;
    r1 = _cfg_rd32((r7 + 0x4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00396c8c; }
    r0 = _cfg_rd8s((r5 + 0x1u));
    r1 = _cfg_rd32((r7 + 0x8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00396c8c; }
    r0 = _cfg_rd16s((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003969e8; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00396c8c; }
L_003969e8:;
    r0 = _cfg_rd16s((r5 + 0x16u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00396a04; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00396c8c; }
L_00396a04:;
    r2 = 0x2u;
    r1 = 0x1u;
    r0 = r7;
    r0 = __h18_call_00232c00(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0xcu), r0);
    if (Z) { goto L_00396c8c; }
    r0 = _cfg_rd16s((r5 + 0x2u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x20u), s[0]);
    r0 = _cfg_rd16s((r5 + 0x4u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x24u), s[1]);
    r0 = _cfg_rd16s((r5 + 0x6u));
    s[2] = r0;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    _cfg_wr32((sp + 0x28u), s[2]);
    r0 = _cfg_rd16s((r5 + 0x8u));
    _cfg_wr32((sp + 0x34u), s[17]);
    s[3] = r0;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    _cfg_wr32((sp + 0x38u), s[3]);
    _cfg_wr32((sp + 0x3cu), s[17]);
    _cfg_wr32((sp + 0x40u), s[16]);
    _cfg_wr32((sp + 0x44u), s[16]);
    _cfg_wr32((sp + 0x48u), s[16]);
    r0 = _cfg_rd32(r9);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    r0 = s[0];
    (void)_cfg_sub_f(r10, r0, N, Z, C, V);
    if (!Z && (N == V)) { r0 = _cfg_rd32((sp + 0xcu)); }
    if (!Z && (N == V)) { r0 = __h18_call_00396260(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0xcu));
    /* nop/hint */
    r0 = __h18_call_00396250(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0x9cu));
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = __h18_call_00232b3c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (sp) + (0x20u);
    r0 = __h18_call_00232b28(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (sp) + (0x34u);
    r0 = __h18_call_00232b14(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (sp) + (0x40u);
    r0 = __h18_call_00232b00(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0xcu));
    r0 = _cfg_rd16s((r5 + 0x10u));
    _cfg_wr32((r1 + 0x1cu), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((r0 + 0x60u), r11);
    r2 = _cfg_rd16s((r5 + 0x22u));
    r1 = _cfg_rd16s((r5 + 0x20u));
    r0 = _cfg_rd32((r5 + 0x1cu));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = 0x0u;
    r3 = _cfg_rd16s((r5 + 0x1au));
    r2 = _cfg_rd16s((r5 + 0x18u));
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = __h18_call_00396298(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00396c8c;
L_00396b2c:;
    r0 = _cfg_rd16s((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00396b48; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00396c88; }
L_00396b48:;
    r0 = _cfg_rd16s((r5 + 0x16u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00396b64; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00396c88; }
L_00396b64:;
    r2 = 0x2u;
    r1 = 0x1u;
    r0 = r7;
    r0 = __h18_call_00232c00(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0xcu), r0);
    if (Z) { goto L_00396c88; }
    r0 = _cfg_rd16s((r5 + 0x2u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((sp + 0x20u), s[0]);
    r0 = _cfg_rd16s((r5 + 0x4u));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((sp + 0x24u), s[1]);
    r0 = _cfg_rd16s((r5 + 0x6u));
    s[2] = r0;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    _cfg_wr32((sp + 0x28u), s[2]);
    r0 = _cfg_rd16s((r5 + 0x8u));
    _cfg_wr32((sp + 0x34u), s[17]);
    s[3] = r0;
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    _cfg_wr32((sp + 0x38u), s[3]);
    _cfg_wr32((sp + 0x3cu), s[17]);
    _cfg_wr32((sp + 0x40u), s[16]);
    _cfg_wr32((sp + 0x44u), s[16]);
    _cfg_wr32((sp + 0x48u), s[16]);
    r0 = _cfg_rd32(r9);
    r0 = (r0) + (0x1cu);
    s[3] = _cfg_rd32(r0);
    s[5] = _cfg_rd32((r0 + 0x4u));
    s[4] = _cfg_rd32((r0 + 0x8u));
    s[3] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    r0 = s[0];
    (void)_cfg_sub_f(r10, r0, N, Z, C, V);
    if (!Z && (N == V)) { r0 = _cfg_rd32((sp + 0xcu)); }
    if (!Z && (N == V)) { r0 = __h18_call_00396260(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0xcu));
    /* nop/hint */
    r0 = __h18_call_00396250(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0x9cu));
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = __h18_call_00232b3c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (sp) + (0x20u);
    r0 = __h18_call_00232b28(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (sp) + (0x34u);
    r0 = __h18_call_00232b14(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (sp) + (0x40u);
    r0 = __h18_call_00232b00(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0xcu));
    r0 = _cfg_rd16s((r5 + 0x10u));
    _cfg_wr32((r1 + 0x1cu), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((r0 + 0x60u), r11);
    r2 = _cfg_rd16s((r5 + 0x22u));
    r1 = _cfg_rd16s((r5 + 0x20u));
    r0 = _cfg_rd32((r5 + 0x1cu));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r1 = (r8) + (0x310u);
    r3 = _cfg_rd16s((r5 + 0x1au));
    r2 = _cfg_rd16s((r5 + 0x18u));
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = __h18_call_00396298(r0, r1, r2, r3);
L_00396c88:;
    r8 = (r8) + (0x1u);
L_00396c8c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_00396918; }
L_00396c98:;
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


// DECOMP_FUNC(0x0019931c, 996)
// 246 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_0019931c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0019931c");
extern "C" u32 __h18_lift_0019931c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r5 = r0;
    r0 = __h18_call_003bf40c(r0, r1, r2, r3);
    r6 = (r5) + (0x3000u);
    _cfg_wr32((r6 + 0x6cu), r0);
    r0 = r5;
    r0 = __h18_call_0028ec90(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_001b02e8(r0, r1, r2, r3);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r7 = 0x435de0u;
    r0 = _cfg_rd32(r0);
    r8 = (r5) + (0x3000u);
    r10 = 0x0u;
    _cfg_logic_f((r0) & (0x40u), N, Z);
    r0 = _cfg_rd32((r6 + 0x5cu));
    r9 = 0x1u;
    r8 = (r8) + (0x218u);
    if (Z) { goto L_0019940c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001993d4; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001993d4; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001993d4; }
    r3 = 0x1u;
    r2 = 0x6u;
    r1 = (r3) + (0x190u);
    r0 = r8;
    _cfg_wr32(sp, r9);
    _cfg_wr32((sp + 0x4u), r9);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x8u));
    r1 = (r0) + (0x2u);
    r0 = r8;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    goto L_00199528;
L_001993d4:;
    r3 = 0x1u;
    r2 = 0x6u;
    r1 = 0x190u;
    r0 = r8;
    _cfg_wr32(sp, r9);
    _cfg_wr32((sp + 0x4u), r9);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x8u));
    r1 = (r0) + (0x1u);
    r0 = r8;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00199528;
L_0019940c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00199480; }
    r4 = (r5) + ((r0 << 4u));
    r0 = (r4) + (0x3400u);
    r0 = (r0) + (0x1au);
    r1 = 0x1u;
    r2 = _cfg_rd16((r0 + 0x2u));
    r0 = (r4) + (0x3400u);
    r0 = (r0) + (0x1cu);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r3 = _cfg_rd16((r0 + 0x2u));
    if (!Z) { r1 = 0x2u; }
    r2 = 0x0u;
    r12 = 0x3u;
L_00199444:;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r3 = _cfg_rd16(_a); r0 = _wb; }
    if (!Z) { r1 = (r1) + (0x1u); }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r3 = _cfg_rd16((r0 + 0x2u));
    if (!Z) { r2 = (r2) + (0x1u); }
    r12 = _cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00199444; }
    r0 = 0x342au;
    r1 = (r1) + (r2);
    r0 = _cfg_rd16((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00199510; }
L_00199478:;
    r1 = (r1) + (0x1u);
    goto L_00199510;
L_00199480:;
    r4 = 0x2u;
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001994b0; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r0 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_001994b4; }
L_001994b0:;
    r4 = 0x1u;
L_001994b4:;
    r0 = (r5) + (0x3400u);
    r0 = (r0) + (0x1au);
    r3 = 0x3u;
    r1 = _cfg_rd16((r0 + 0x2u));
    r0 = (r5) + (0x3400u);
    r0 = (r0) + (0x1cu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r2 = _cfg_rd16((r0 + 0x2u));
    if (!Z) { r4 = (r4) + (0x1u); }
    r1 = 0x0u;
L_001994dc:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r2 = _cfg_rd16(_a); r0 = _wb; }
    if (!Z) { r4 = (r4) + (0x1u); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r2 = _cfg_rd16((r0 + 0x2u));
    if (!Z) { r1 = (r1) + (0x1u); }
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    if (!Z) { goto L_001994dc; }
    r0 = 0x342au;
    r1 = (r1) + (r4);
    r0 = _cfg_rd16((r0 + r5));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00199478; }
L_00199510:;
    r3 = 0x1u;
    r2 = 0x6u;
    r0 = r8;
    _cfg_wr32((sp + 0x4u), r9);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
L_00199528:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r4 = (r5) + (0x3000u);
    r0 = _cfg_rd32(r0);
    r4 = (r4) + (0x27cu);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_00199590; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = _cfg_rd16s((r0 + 0xb4u));
    r1 = r0;
    r3 = 0x1u;
    r2 = 0x6u;
    r0 = r4;
    _cfg_wr32(sp, r9);
    _cfg_wr32((sp + 0x4u), r9);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r7 + 0xcu));
    r0 = r4;
    r0 = __h18_call_0029edfc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001995ac;
L_00199590:;
    r3 = 0x1u;
    r2 = 0x6u;
    r1 = r3;
    r0 = r4;
    _cfg_wr32((sp + 0x4u), r9);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
L_001995ac:;
    r1 = 0x78u;
    r0 = (r5) + (0x3480u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r7 = 0x0u;
    r4 = 0x1u;
L_001995c0:;
    r0 = r4;
    r0 = __h18_call_0028ec78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00199658; }
    r0 = r4;
    r0 = __h18_call_0028ec44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00199658; }
    r0 = _cfg_rd32((r6 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00199648; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x5cu));
    r0 = (r0) + (0x9100u);
    r0 = (r0) + (0x7u);
    r0 = _cfg_rd8s((r1 + r0));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00199658; }
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x5cu));
    r0 = (r0) + (0x9100u);
    r0 = (r0) + (0x7u);
    r0 = _cfg_rd8s((r1 + r0));
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (Z) { goto L_00199658; }
    r0 = r4;
    r0 = __h18_call_00394fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00199658; }
L_00199648:;
    r0 = (r5) + ((r7 << 1u));
    r0 = (r0) + (0x3400u);
    r7 = (r7) + (0x1u);
    _cfg_wr16((r0 + 0x80u), r4);
L_00199658:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3cu, N, Z, C, V);
    if (!C || Z) { goto L_001995c0; }
    r0 = (r5) + (0x3000u);
    r3 = 0x1u;
    r2 = 0x6u;
    r1 = r7;
    r0 = (r0) + (0x2e0u);
    _cfg_wr32((sp + 0x4u), r9);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_0029fae8(r0, r1, r2, r3);
    r3 = 0x219510u;
    r2 = 0x2u;
    r1 = r7;
    r0 = (r5) + (0x3480u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x5cu));
    r1 = (r0) + ((r0 << 3u));
    r0 = (r1) + ((r0 << 4u));
    r1 = 0x0u;
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x3000u);
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0023de14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001996e0; }
    r0 = (r5) + (0x3000u);
    r1 = 0x1u;
    r0 = (r0) + (0x88u);
    r0 = __h18_call_0029eb58(r0, r1, r2, r3);
L_001996e0:;
    r5 = (r5) + (0x3400u);
    r5 = (r5) + (0xcu);
    _cfg_wr32(r5, r8);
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
    return r0;
}

// DECOMP_FUNC(0x002f3be0, 996)
// 247 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_002f3be0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f3be0");
extern "C" u32 __h18_lift_002f3be0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x10u);
    r0 = 0x447600u;
    r4 = _cfg_rd32(r0);
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r5 = 0x0u;
    r7 = r0;
    r10 = 0x1u;
    r9 = r5;
L_002f3c04:;
    r0 = (r5) + ((r5 << 2u));
    r6 = (r7) + ((r0 << 2u));
    r0 = (r6) + (0xf20u);
    r1 = _cfg_rd8((r6 + 0xf20u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_002f3fa8; }
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { goto L_002f3fa0; }
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_002f3dcc; }
    r8 = (r6) + (0xf00u);
    _cfg_logic_f((r1) & (0x8u), N, Z);
    r2 = _cfg_rd16s((r8 + 0x24u));
    if (Z) { goto L_002f3dcc; }
    r1 = (r1) & ~(0x8u);
    r1 = (r1) | (0x20u);
    _cfg_wr8(r0, r1);
    r0 = r2;
    r0 = __h18_call_002672f8(r0, r1, r2, r3);
    r1 = _cfg_rd8((r8 + 0x23u));
    r1 = (r1) + (0x1u);
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr8((r6 + 0xf23u), r1);
    if (Z) { goto L_002f3c84; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_002f3c94; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (Z) { goto L_002f3ca4; }
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (!Z) { goto L_002f3cb4; }
    goto L_002f3cb0;
L_002f3c84:;
    r1 = _cfg_rd8s((r0 + 0x12u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002f3cb4; }
    goto L_002f3cb0;
L_002f3c94:;
    r1 = _cfg_rd8s((r0 + 0x20u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002f3cb4; }
    goto L_002f3cb0;
L_002f3ca4:;
    r1 = _cfg_rd8s((r0 + 0x2eu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002f3cb4; }
L_002f3cb0:;
    _cfg_wr8((r6 + 0xf23u), r9);
L_002f3cb4:;
    r1 = _cfg_rd8s((r8 + 0x23u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f3cdc; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_002f3cec; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_002f3d20; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_002f3cfc; }
    goto L_002f3d30;
L_002f3cdc:;
    r2 = _cfg_rd8((r0 + 0x4u));
    _cfg_wr8((r6 + 0xf21u), r2);
    r2 = _cfg_rd8((r0 + 0x5u));
    goto L_002f3cf8;
L_002f3cec:;
    r2 = _cfg_rd8((r0 + 0x12u));
    _cfg_wr8((r6 + 0xf21u), r2);
    r2 = _cfg_rd8((r0 + 0x13u));
L_002f3cf8:;
    _cfg_wr8((r6 + 0xf22u), r2);
L_002f3cfc:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002f3d40; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_002f3d80; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_002f3e38; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_002f3dc0; }
    goto L_002f3e78;
L_002f3d20:;
    r2 = _cfg_rd8((r0 + 0x20u));
    _cfg_wr8((r6 + 0xf21u), r2);
    r2 = _cfg_rd8((r0 + 0x21u));
    goto L_002f3cf8;
L_002f3d30:;
    r2 = _cfg_rd8((r0 + 0x2eu));
    _cfg_wr8((r6 + 0xf21u), r2);
    r2 = _cfg_rd8((r0 + 0x2fu));
    goto L_002f3cf8;
L_002f3d40:;
    r1 = _cfg_rd16((r0 + 0xeu));
    r2 = 0x708u;
    r1 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r1))) * (static_cast<s32>(static_cast<s16>(r2))));
    _cfg_wr16((r8 + 0x28u), r1);
    r1 = _cfg_rd16((r0 + 0x6u));
    _cfg_wr16((r8 + 0x2cu), r1);
    r1 = _cfg_rd16((r0 + 0x8u));
    _cfg_wr16((r8 + 0x2eu), r1);
    r1 = _cfg_rd16((r0 + 0xau));
    _cfg_wr16((r8 + 0x30u), r1);
    r1 = _cfg_rd16((r0 + 0xcu));
    _cfg_wr16((r8 + 0x32u), r1);
    r1 = _cfg_rd8((r0 + 0x10u));
    _cfg_wr8((r6 + 0xf2au), r1);
    r0 = _cfg_rd8((r0 + 0x11u));
    goto L_002f3dbc;
L_002f3d80:;
    r1 = _cfg_rd16((r0 + 0x1cu));
    r2 = 0x708u;
    r1 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r1))) * (static_cast<s32>(static_cast<s16>(r2))));
    _cfg_wr16((r8 + 0x28u), r1);
    r1 = _cfg_rd16((r0 + 0x14u));
    _cfg_wr16((r8 + 0x2cu), r1);
    r1 = _cfg_rd16((r0 + 0x16u));
    _cfg_wr16((r8 + 0x2eu), r1);
    r1 = _cfg_rd16((r0 + 0x18u));
    _cfg_wr16((r8 + 0x30u), r1);
    r1 = _cfg_rd16((r0 + 0x1au));
    _cfg_wr16((r8 + 0x32u), r1);
    r1 = _cfg_rd8((r0 + 0x1eu));
    _cfg_wr8((r6 + 0xf2au), r1);
    r0 = _cfg_rd8((r0 + 0x1fu));
L_002f3dbc:;
    _cfg_wr8((r6 + 0xf2bu), r0);
L_002f3dc0:;
    r0 = _cfg_rd8((r6 + 0xf20u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_002f3fa0; }
L_002f3dcc:;
    r0 = _cfg_rd8((r6 + 0xf20u));
    _cfg_logic_f((r0) & (0x12u), N, Z);
    if (Z) { goto L_002f3f70; }
    r12 = (r6) + (0xf00u);
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd8s((r12 + 0x21u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_002f3f48; }
    r2 = _cfg_rd8s((r12 + 0x22u));
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z) { r3 = 0x0u; }
    if (!Z) { goto L_002f3f48; }
L_002f3e00:;
    r0 = (r3) + ((r3 << 1u));
    r0 = (r4) + ((r0 << 7u));
    r6 = _cfg_rd8((r0 + 0x34u));
    r0 = (r0 + 0x34u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r6 = _cfg_rd32((r0 + 0x84u)); }
    if (!Z) { (void)_cfg_sub_f(r6, 0x13u, N, Z, C, V); }
    if (Z) { goto L_002f3f3c; }
    r6 = _cfg_rd32((r0 + 0x54u));
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (!Z) { goto L_002f3f3c; }
    r3 = _cfg_rd32((r0 + 0x84u));
    (void)_cfg_sub_f(r3, 0x3u, N, Z, C, V);
    if (!Z) { goto L_002f3f00; }
    goto L_002f3eb8;
L_002f3e38:;
    r1 = _cfg_rd16((r0 + 0x2au));
    r2 = 0x708u;
    r1 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r1))) * (static_cast<s32>(static_cast<s16>(r2))));
    _cfg_wr16((r8 + 0x28u), r1);
    r1 = _cfg_rd16((r0 + 0x22u));
    _cfg_wr16((r8 + 0x2cu), r1);
    r1 = _cfg_rd16((r0 + 0x24u));
    _cfg_wr16((r8 + 0x2eu), r1);
    r1 = _cfg_rd16((r0 + 0x26u));
    _cfg_wr16((r8 + 0x30u), r1);
    r1 = _cfg_rd16((r0 + 0x28u));
    _cfg_wr16((r8 + 0x32u), r1);
    r1 = _cfg_rd8((r0 + 0x2cu));
    _cfg_wr8((r6 + 0xf2au), r1);
    r0 = _cfg_rd8((r0 + 0x2du));
    goto L_002f3dbc;
L_002f3e78:;
    r1 = _cfg_rd16((r0 + 0x38u));
    r2 = 0x708u;
    r1 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r1))) * (static_cast<s32>(static_cast<s16>(r2))));
    _cfg_wr16((r8 + 0x28u), r1);
    r1 = _cfg_rd16((r0 + 0x30u));
    _cfg_wr16((r8 + 0x2cu), r1);
    r1 = _cfg_rd16((r0 + 0x32u));
    _cfg_wr16((r8 + 0x2eu), r1);
    r1 = _cfg_rd16((r0 + 0x34u));
    _cfg_wr16((r8 + 0x30u), r1);
    r1 = _cfg_rd16((r0 + 0x36u));
    _cfg_wr16((r8 + 0x32u), r1);
    r1 = _cfg_rd8((r0 + 0x3au));
    _cfg_wr8((r6 + 0xf2au), r1);
    r0 = _cfg_rd8((r0 + 0x3bu));
    goto L_002f3dbc;
L_002f3eb8:;
    r3 = _cfg_rd32((r0 + 0x88u));
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (N == V) { goto L_002f3f00; }
    s[1] = _cfg_rd32((r0 + 0x24u));
    s[0] = _cfg_rd32((r0 + 0x28u));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32(sp, s[1]);
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x8u), r9);
    s[0] = _cfg_rd32((r0 + 0x20u));
    r0 = r5;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    r0 = __h18_call_002672a0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002f3fa8;
L_002f3f00:;
    s[1] = _cfg_rd32((r0 + 0x24u));
    s[0] = _cfg_rd32((r0 + 0x28u));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32(sp, s[1]);
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x8u), r10);
    s[0] = _cfg_rd32((r0 + 0x20u));
    r0 = r5;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    r0 = __h18_call_002672a0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002f3fa8;
L_002f3f3c:;
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, 0x20u, N, Z, C, V);
    if (N != V) { goto L_002f3e00; }
L_002f3f48:;
    r2 = _cfg_rd16s((r12 + 0x30u));
    r0 = _cfg_rd16s((r12 + 0x2eu));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r10);
    }
    r0 = r5;
    r3 = _cfg_rd16s((r12 + 0x2cu));
    r2 = _cfg_rd8s((r12 + 0x22u));
    r0 = __h18_call_002672a0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002f3fa8;
L_002f3f70:;
    r0 = (r6) + (0xf00u);
    r2 = _cfg_rd16s((r0 + 0x30u));
    r1 = _cfg_rd16s((r0 + 0x2eu));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r9);
    }
    r3 = _cfg_rd16s((r0 + 0x2cu));
    r2 = _cfg_rd8s((r0 + 0x22u));
    r1 = _cfg_rd8s((r0 + 0x21u));
    r0 = r5;
    r0 = __h18_call_002672a0(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002f3fa8;
L_002f3fa0:;
    r0 = r5;
    r0 = __h18_call_002eb164(r0, r1, r2, r3);
L_002f3fa8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x10u, N, Z, C, V);
    if (N != V) { goto L_002f3c04; }
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x0022b430, 1000)
// 244 ARM instructions through unconditional pop; 24 trailing data bytes.
extern "C" u32 __h18_lift_0022b430(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022b430");
extern "C" u32 __h18_lift_0022b430(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[432];
    _cfg_zero_sp(sp_buf, 432u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 432));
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
    sp = (sp) - (0x12cu);
    r4 = r0;
    r6 = r1;
    r7 = r2;
    r1 = 0x0u;
    r0 = (sp) + (0x100u);
    r0 = __h18_call_003bbc4c(r0, r1, r2, r3);
    r5 = r0;
    r0 = (sp) + (0x100u);
    r0 = __h18_call_003bbcd0(r0, r1, r2, r3);
    r2 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xd5cu), r0);
    if (Z || (N != V)) { goto L_0022b49c; }
L_0022b46c:;
    r1 = (r0) + ((r0 << 4u));
    r1 = (r5) + ((r1 << 3u));
    r1 = _cfg_rd8s(r1);
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z) { goto L_0022b490; }
    r0 = (r0) + ((r0 << 4u));
    r0 = (r5) + ((r0 << 3u));
    _cfg_wr32((r4 + 0xd5cu), r0);
    goto L_0022b49c;
L_0022b490:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0022b46c; }
L_0022b49c:;
    r0 = (r4) + (0x9cu);
    r0 = __h18_call_003bb808(r0, r1, r2, r3);
    (void)_cfg_add_f(r7, 0x1u, N, Z, C, V);
    r5 = (r4) + (0xc00u);
    r5 = (r5) + (0x164u);
    if (!Z) { _cfg_wr32((r4 + 0xd64u), r7); }
    if (Z) { goto L_0022b520; }
L_0022b4b8:;
    r1 = _cfg_rd32((r4 + 0xd64u));
    r2 = 0x0u;
    r0 = (sp) + (0x100u);
    r0 = __h18_call_003bbc88(r0, r1, r2, r3);
    r8 = r0;
    r1 = _cfg_rd32(r5);
    r0 = (sp) + (0x100u);
    r0 = __h18_call_003bbce8(r0, r1, r2, r3);
    r7 = r0;
    r1 = 0x100u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r11 = 0x44cfb8u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_0022b5f0; }
L_0022b4f8:;
    r0 = (r5) + ((r5 << 2u));
    r0 = (r0) + ((r5 << 3u));
    r6 = (r8) + ((r0 << 4u));
    r0 = _cfg_rd8((r6 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022b530; }
    r0 = _cfg_rd8((sp + r0));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022b530; }
    goto L_0022b5e4;
L_0022b520:;
    r0 = _cfg_rd32((r4 + 0xd5cu));
    r0 = _cfg_rd8s((r0 + 0x1u));
    _cfg_wr32((r4 + 0xd64u), r0);
    goto L_0022b4b8;
L_0022b530:;
    r0 = _cfg_rd8((r6 + 0x2cu));
    r9 = _cfg_rd32((r4 + 0xd88u));
    r10 = _cfg_rd32((r4 + 0xd90u));
    (void)_cfg_sub_f(r0, 0x30u, N, Z, C, V);
    if (Z) { goto L_0022b594; }
    r0 = 0x0u;
    _cfg_wr32(r11, r0);
    r1 = 0x404eb0u;
    r2 = (r6) + (0x2cu);
    r0 = (sp) + (0x108u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = (sp) + (0x108u);
    r0 = r9;
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r1 = r0;
    r0 = r10;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
L_0022b574:;
    r0 = r10;
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0022b574; }
    r0 = _cfg_rd32(r11);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0022b5e4; }
L_0022b594:;
    r0 = _cfg_rd16((r6 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022b5b0; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0022b5e4; }
L_0022b5b0:;
    r0 = _cfg_rd16((r6 + 0x3eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022b5cc; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0022b5e4; }
L_0022b5cc:;
    r2 = _cfg_rd8((r6 + 0x20u));
    r0 = 0x1u;
    r1 = r6;
    _cfg_wr8((sp + r2), r0);
    r0 = (r4) + (0x9cu);
    r0 = __h18_call_003bb814(r0, r1, r2, r3);
L_0022b5e4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (N != V) { goto L_0022b4f8; }
L_0022b5f0:;
    r0 = _cfg_rd32((r4 + 0xd64u));
    r10 = 0x433158u;
    r1 = (r0) + (0x1u);
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_00388198(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z || (N != V)) { goto L_0022b700; }
L_0022b610:;
    r0 = _cfg_rd32((r4 + 0xd64u));
    r2 = r5;
    r1 = (r0) + (0x1u);
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_00389654(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022b640; }
    r0 = _cfg_rd8((sp + r0));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0022b6f4; }
L_0022b640:;
    r0 = _cfg_rd8((r6 + 0x2cu));
    r8 = _cfg_rd32((r4 + 0xd90u));
    r9 = _cfg_rd32((r4 + 0xd88u));
    (void)_cfg_sub_f(r0, 0x30u, N, Z, C, V);
    if (Z) { goto L_0022b6a4; }
    r0 = 0x0u;
    _cfg_wr32(r11, r0);
    r1 = 0x404eb0u;
    r2 = (r6) + (0x2cu);
    r0 = (sp) + (0x108u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = (sp) + (0x108u);
    r0 = r9;
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r1 = r0;
    r0 = r8;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
L_0022b684:;
    r0 = r8;
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0022b684; }
    r0 = _cfg_rd32(r11);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0022b6f4; }
L_0022b6a4:;
    r0 = _cfg_rd16((r6 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022b6c0; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0022b6f4; }
L_0022b6c0:;
    r0 = _cfg_rd16((r6 + 0x3eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0022b6dc; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0022b6f4; }
L_0022b6dc:;
    r1 = _cfg_rd8((r6 + 0x20u));
    r0 = 0x1u;
    _cfg_wr8((sp + r1), r0);
    r1 = r6;
    r0 = (r4) + (0x9cu);
    r0 = __h18_call_003bb814(r0, r1, r2, r3);
L_0022b6f4:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (N != V) { goto L_0022b610; }
L_0022b700:;
    r0 = (r4) + (0x9cu);
    r0 = __h18_call_003bbbf4(r0, r1, r2, r3);
    r5 = (~(0x0u));
    /* nop/hint */
    r0 = __h18_call_0028753c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x49f91cu; }
    if (!Z) { r5 = _cfg_rd32((r0 + 0x300u)); }
    r0 = _cfg_rd16s((r4 + 0x40u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = r0; }
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_0022b740; }
    r1 = r5;
    r0 = (r4) + (0x9cu);
    r0 = __h18_call_0022ba6c(r0, r1, r2, r3);
L_0022b740:;
    r0 = (r4) + (0x9cu);
    r0 = __h18_call_0022ba54(r0, r1, r2, r3);
    r3 = _cfg_rd16s((r0 + 0x24u));
    r2 = _cfg_rd16s((r0 + 0x22u));
    r0 = _cfg_rd32((r4 + 0x20u));
    s[1] = r3;
    s[0] = r2;
    r0 = (r0) | (0x1000u);
    s[3] = 0x42f00000u;
    s[2] = 0x43480000u;
    _cfg_wr32((r4 + 0x20u), r0);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = _cfg_rd32((r4 + 0x58u));
    r6 = (r4) + (0x68u);
    r5 = 0x1u;
    _cfg_wr32((r4 + 0x60u), r0);
    r0 = _cfg_rd32((r4 + 0x5cu));
    r1 = (r4) + (0x60u);
    _cfg_wr32((r4 + 0x64u), r0);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    r0 = r4;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = __h18_call_0022b9d0(r0, r1, r2, r3);
    r1 = (r4) + (0x68u);
    r0 = r4;
    r0 = __h18_call_0022b9d0(r0, r1, r2, r3);
    s[1] = r3;
    s[0] = r2;
    r1 = _cfg_rd32((r4 + 0x70u));
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x78u), r1);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = _cfg_rd32((r4 + 0x74u));
    _cfg_wr32((r4 + 0x7cu), r1);
    r1 = (r4) + (0x80u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r4) + (0x88u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = r4;
    r0 = __h18_call_0022b90c(r0, r1, r2, r3);
    r0 = (r4) + (0x9cu);
    /* nop/hint */
    r0 = __h18_call_0022b858(r0, r1, r2, r3);
    sp = (sp) + (0x12cu);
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

// DECOMP_FUNC(0x002c3c18, 1000)
// 248 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_002c3c18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3c18");
extern "C" u32 __h18_lift_002c3c18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = (r5) + (0x1000u);
    sp = (sp) - (0x94u);
    r0 = 0x1u;
    r1 = 0x3u;
    _cfg_wr8((r4 + 0x1e8u), r0);
    _cfg_wr8((r4 + 0x1e9u), r1);
    r7 = 0x0u;
    _cfg_wr8((r5 + 0x5b0u), r0);
    _cfg_wr8((r4 + 0x1dcu), r0);
    _cfg_wr8((r4 + 0x1e1u), r0);
    r2 = r7;
    r1 = r7;
    _cfg_wr8((r5 + 0x5f4u), r7);
L_002c3c54:;
    r3 = (r5) + ((r2 << 5u));
    r2 = (r2) + (0x1u);
    r12 = (r3) + (0x1000u);
    r3 = (r5) + ((r2 << 5u));
    r3 = (r3) + (0x1000u);
    r1 = (r1) + (0x2u);
    _cfg_wr8((r12 + 0x204u), r0);
    (void)_cfg_sub_f(r1, 0xcu, N, Z, C, V);
    r2 = (r2) + (0x1u);
    _cfg_wr8((r3 + 0x204u), r0);
    if (N != V) { goto L_002c3c54; }
    r0 = _cfg_rd32((r5 + 0x52cu));
    r0 = __h18_call_00126c38(r0, r1, r2, r3);
    r6 = (r5) + (0x1100u);
    s[0] = 0x3f800000u;
    r0 = _cfg_rd8((r6 + 0xdcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002c3cec; }
    s[1] = s[0];
    s[2] = _cfg_rd32((r4 + 0x1ccu));
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_002c3cec; }
    s[1] = s[0];
    s[2] = _cfg_rd32((r4 + 0x1d0u));
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_002c3cec; }
    s[1] = s[0];
    s[2] = _cfg_rd32((r4 + 0x1d4u));
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_002c3cec; }
    s[1] = s[0];
    s[2] = _cfg_rd32((r4 + 0x1d8u));
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_002c3d10; }
L_002c3cec:;
    s[1] = s[0];
    r1 = (r5) + (0x1000u);
    r1 = (r1) + (0x1ccu);
    _cfg_wr32((r4 + 0x1ccu), s[1]);
    _cfg_wr32((r4 + 0x1d0u), s[1]);
    _cfg_wr32((r4 + 0x1d4u), s[1]);
    _cfg_wr32((r4 + 0x1d8u), s[0]);
    r0 = _cfg_rd32((r5 + 0x52cu));
    r0 = __h18_call_002b668c(r0, r1, r2, r3);
L_002c3d10:;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x1dcu), r0);
    r12 = _cfg_rd8((r6 + 0xe1u));
    r1 = r0;
    r2 = r0;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r12 = _cfg_rd8((r4 + 0x1ddu)); }
    r3 = r0;
    if (Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_002c3d54; }
    r12 = _cfg_rd8((r4 + 0x1deu));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r12 = _cfg_rd8((r4 + 0x1dfu)); }
    if (Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { r12 = _cfg_rd8((r4 + 0x1e0u)); }
    if (Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_002c3d5c; }
L_002c3d54:;
    /* nop/hint */
    r0 = __h18_call_0011a2ec(r0, r1, r2, r3);
L_002c3d5c:;
    r0 = _cfg_rd8((r5 + 0x5b0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002c3e40; }
    r1 = _cfg_rd32((r5 + 0x530u));
    r0 = (r5) + (0x530u);
    (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (!Z) { goto L_002c3e40; }
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[0] = 0x0u;
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = _cfg_rd32((r0 + 0x8u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_002c3e40; }
    s[1] = _cfg_rd32((r0 + 0xcu));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = _cfg_rd32((r0 + 0x10u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_002c3e40; }
    r1 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V);
    if (Z) { s[1] = _cfg_rd32((r0 + 0x18u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_002c3e40; }
    s[1] = _cfg_rd32((r0 + 0x1cu));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = _cfg_rd32((r0 + 0x20u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_002c3e40; }
    s[1] = _cfg_rd32((r0 + 0x24u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { r1 = _cfg_rd32((r0 + 0x28u)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x3f800000u, N, Z, C, V); }
    if (!Z) { goto L_002c3e40; }
    s[1] = _cfg_rd32((r0 + 0x2cu));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = _cfg_rd32((r0 + 0x30u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_002c3e40; }
    s[1] = _cfg_rd32((r0 + 0x34u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = _cfg_rd32((r0 + 0x38u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { r0 = _cfg_rd32((r0 + 0x3cu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V); }
    if (Z) { goto L_002c3e88; }
L_002c3e40:;
    r0 = (r5) + (0x530u);
    r0 = __h18_call_002bc014(r0, r1, r2, r3);
    r0 = (r5) + (0x570u);
    /* nop/hint */
    r0 = __h18_call_002bc014(r0, r1, r2, r3);
    r2 = (r5) + (0x1000u);
    r1 = (r5) + (0x1000u);
    r0 = r5;
    r3 = (r5) + (0x530u);
    r2 = (r2) + (0x10cu);
    r1 = (r1) + (0x14cu);
    r0 = __h18_call_002bbdac(r0, r1, r2, r3);
    r1 = (r5) + (0x1000u);
    r0 = _cfg_rd32((r5 + 0x52cu));
    r1 = (r1) + (0x18cu);
    r0 = __h18_call_002bbd58(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x5b0u), r0);
L_002c3e88:;
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x1bcu);
    r8 = (r5) + (0x400u);
    r8 = (r8) + (0x1b4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r6 = (r4) + (0x114u);
    r10 = _cfg_rd32((r5 + 0x5d0u));
    r3 = _cfg_rd32((r5 + 0x5c8u));
    r11 = _cfg_rd32((r5 + 0x5ccu));
    { u32 _b = r8;
    r8 = _cfg_rd32(_b + 0u);
    lr = _cfg_rd32(_b + 4u);
    }
    s[0] = r0;
    _cfg_wr32((r4 + 0x128u), r10);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r11);
    }
    r0 = (r4) + (0x10cu);
    s[1] = r1;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, lr);
    }
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x1d4u);
    s[2] = r2;
    s[3] = r3;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r6 = _cfg_rd32(_b + 16u);
    r7 = _cfg_rd32(_b + 20u);
    r9 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    _cfg_wr32((r4 + 0x12cu), r0);
    _cfg_wr32((r4 + 0x130u), r1);
    _cfg_wr32((r4 + 0x134u), r2);
    _cfg_wr32((r4 + 0x138u), r3);
    _cfg_wr32((r4 + 0x13cu), r6);
    _cfg_wr32((r4 + 0x140u), r7);
    _cfg_wr32((r4 + 0x14cu), r8);
    r8 = (r4) + (0x144u);
    _cfg_wr32((r4 + 0x150u), lr);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r9);
    _cfg_wr32(_b + 4u, r12);
    }
    r8 = (r4) + (0x154u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r8 = (r4) + (0x16cu);
    _cfg_wr32((r4 + 0x168u), r10);
    _cfg_wr32((r4 + 0x164u), r11);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r6);
    _cfg_wr32(_b + 20u, r7);
    _cfg_wr32(_b + 24u, r9);
    _cfg_wr32(_b + 28u, r12);
    }
    r0 = sp;
    r0 = __h18_call_002b646c(r0, r1, r2, r3);
    r0 = sp;
    /* nop/hint */
    r0 = __h18_call_002b6410(r0, r1, r2, r3);
    r4 = sp;
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002b63bc(r0, r1, r2, r3);
    r0 = (r4) + (0x30u);
    /* nop/hint */
    r0 = __h18_call_002b63bc(r0, r1, r2, r3);
    r0 = (r4) + (0x48u);
    /* nop/hint */
    r0 = __h18_call_002b63bc(r0, r1, r2, r3);
    r0 = (r4) + (0x60u);
    /* nop/hint */
    r0 = __h18_call_002b63bc(r0, r1, r2, r3);
    r0 = (r4) + (0x78u);
    /* nop/hint */
    r0 = __h18_call_002b63bc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002b7488(r0, r1, r2, r3);
    r4 = r0;
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_002b626c(r0, r1, r2, r3);
    r1 = r0;
    r0 = r4;
    r0 = __h18_call_002af624(r0, r1, r2, r3);
    r4 = 0x0u;
    r7 = r4;
L_002c3f9c:;
    r0 = (r4) & (0xffu);
    r1 = (r5) + ((r4 << 2u));
    r6 = (r5) + ((r0 << 5u));
    r6 = (r6) + (0x1000u);
    r6 = (r6) + (0x1ecu);
    r0 = (r1) + (0x1000u);
    r1 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r0 + 0x36cu));
    r2 = (r6) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_002c3fe4; }
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r6 + 0x18u), r7);
L_002c3fe4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xcu, N, Z, C, V);
    if (N != V) { goto L_002c3f9c; }
    sp = (sp) + (0x94u);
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

// DECOMP_FUNC(0x00113318, 1008)
// 244 ARM instructions through unconditional pop; 32 trailing data bytes.
extern "C" u32 __h18_lift_00113318(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00113318");
extern "C" u32 __h18_lift_00113318(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r0;
    r9 = 0x43e278u;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0x14u);
    r5 = _cfg_rd32(r9);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r5 + 0x25u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001136dc; }
    r10 = 0x44ea00u;
    r1 = 0x0u;
    r0 = 0x1u;
    r4 = _cfg_rd32(r10);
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
    if (Z) { goto L_00113398; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_00113398:;
    r4 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_001133ec; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001133ec:;
    r0 = _cfg_rd32(r10);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    s[0] = _cfg_rd32((r5 + 0x28u));
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r4 = _cfg_rd32(r9);
    s[21] = 0x43700000u;
    s[22] = 0x3f800000u;
    s[23] = 0x0u;
    r0 = _cfg_rd8((r4 + 0xf2au));
    s[18] = s[21];
    s[1] = s[22];
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = s[0];
    r11 = (~(0x0u));
    s[17] = 0x43c80000u;
    s[0] = r6;
    r9 = (r4) + (0xf00u);
    if (Z) { s[18] = 0x43f00000u; }
    s[16] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = 0x40000000u;
    r0 = __h18_call_002b9cf8(r0, r1, r2, r3);
    s[1] = _cfg_u32(_cfg_f32(s[17]) / _cfg_f32(s[0]));
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    s[2] = _cfg_u32(_cfg_f32(s[18]) / _cfg_f32(s[0]));
    if (!Z) { goto L_00113468; }
    r0 = _cfg_rd8((r9 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x8u)); }
    if (!Z) { goto L_0011346c; }
L_00113468:;
    r1 = _cfg_rd32((r4 + 0x4u));
L_0011346c:;
    r0 = 0x1u;
    s[3] = _cfg_rd32((r1 + 0x18u));
    s[0] = _cfg_rd32((r1 + 0x14u));
    _cfg_wr32((r1 + 0x3cu), r0);
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x40u), r0);
    r0 = _cfg_rd32(r10);
    s[19] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[3]));
    s[20] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[0]));
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[1] = s[23];
    s[3] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[17]));
    s[7] = s[21];
    _cfg_wr32((sp + 0xcu), s[19]);
    r3 = r11;
    _cfg_wr32((sp + 0x8u), s[1]);
    r2 = r3;
    s[15] = s[19];
    s[14] = s[20];
    s[13] = s[1];
    s[12] = s[20];
    s[11] = s[1];
    s[10] = s[7];
    s[9] = s[3];
    s[8] = s[1];
    s[6] = s[16];
    s[5] = s[1];
    s[4] = s[1];
    s[2] = s[1];
    s[0] = s[16];
    _cfg_wr32((sp + 0x4u), s[1]);
    r1 = r2;
    _cfg_wr32(sp, s[1]);
    r0 = r1;
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
    r0 = (r5) + (0xc00u);
    r0 = (r0) + (0x174u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0xbu;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r6;
    r2 = 0x7d0u;
    r1 = 0x1du;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[22];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32(r10);
    s[0] = _cfg_rd32((r5 + 0x2cu));
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r4 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r6 = s[0];
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r4 = (r4) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_001135a8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001135a8:;
    r4 = 0x0u;
L_001135ac:;
    s[0] = r6;
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = (r0) + (0x54u);
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x18u, N, Z, C, V);
    if (N != V) { goto L_001135ac; }
    r0 = _cfg_rd8((r5 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00113610; }
    r0 = (r5) + (0xe00u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r5) + (0xe00u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = 0x15u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (r4) + (r6);
    r2 = 0xau;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
L_00113610:;
    r0 = _cfg_rd32(r10);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_00113654; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_00113654:;
    r0 = _cfg_rd32(r10);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x2acu);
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
    if (Z) { goto L_00113698; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_00113698:;
    r0 = _cfg_rd32(r10);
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
    if (Z) { goto L_001136dc; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_001136dc:;
    sp = (sp) + (0x14u);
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

// DECOMP_FUNC(0x00376280, 1016)
// 253 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_00376280(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00376280");
extern "C" u32 __h18_lift_00376280(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r8 = r0;
    r9 = 0x0u;
    r0 = _cfg_rd8((r0 + 0x3du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r3 = _cfg_rd32((r8 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00376668; }
    r5 = _cfg_rd32((r3 + 0x28u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r2 = 0x0u; }
    if (Z || (N != V)) { goto L_00376668; }
    r12 = _cfg_rd32((r3 + 0x2cu));
    r10 = 0x0u;
L_003762bc:;
    r0 = (r3) + (0x2cu);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r12); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003762e8; }
    r0 = (r0) + ((r2 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r4 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r0 = r10; }
    if (!Z) { r0 = (r0) + (r4); }
L_003762e8:;
    r0 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00376568; }
    r0 = _cfg_rd32(r1);
    r6 = r1;
    r7 = _cfg_rd32((r8 + 0x48u));
    r11 = 0x1u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r2 = 0x4u;
    r1 = 0x2cu;
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003765a4; }
    r4 = r0;
    r0 = 0x420c3cu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r6 = (r5) * (r7);
    _cfg_wr32((r4 + 0x8u), r10);
    _cfg_wr32((r4 + 0xcu), r10);
    _cfg_wr32((r4 + 0x10u), r10);
    r1 = _cfg_rd32((r4 + 0x14u));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r4 + 0x14u), r1);
    _cfg_wr32((r4 + 0x18u), r10);
    _cfg_wr32((r4 + 0x1cu), r10);
    _cfg_wr32((r4 + 0x20u), r10);
    r1 = _cfg_rd32((r4 + 0x24u));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r4 + 0x24u), r1);
    _cfg_wr32((r4 + 0x28u), r7);
    r0 = _cfg_rd32((r4 + 0x4u));
    r7 = 0x0u;
    r1 = (r5 << 2u);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x4u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { r7 = (r7) | (0x80000000u); }
    r0 = (r7) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_00376554; }
    r3 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r1);
    r1 = _cfg_rd32((sp + 0xcu));
    r0 = (r4) + (0x8u);
    r2 = sp;
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) | (r5);
    r1 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    _cfg_wr32(sp, r3);
    _cfg_wr32((sp + 0xcu), r1);
    if (Z) { goto L_00376408; }
    r2 = (sp) + (0x8u);
    r1 = _cfg_rd32((r0 + 0x4u));
    s[3] = _cfg_rd32((sp + 0x4u));
    s[2] = r3;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0x8u), r1);
    r1 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((sp + 0xcu), r1);
    r1 = _cfg_rd32(r0);
    _cfg_wr32(sp, r1);
    r1 = (r0) + (0x8u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
L_00376408:;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00376438; }
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00376438:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r6 << 2u);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x4u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    if (Z) { r7 = (r7) | (0x80000000u); }
    r0 = (r7) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_00376554; }
    r3 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32((sp + 0x8u), r1);
    r1 = _cfg_rd32((sp + 0xcu));
    r0 = (r4) + (0x18u);
    r2 = sp;
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) | (r6);
    r1 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    _cfg_wr32(sp, r3);
    _cfg_wr32((sp + 0xcu), r1);
    if (Z) { goto L_003764c4; }
    r2 = (sp) + (0x4u);
    r1 = _cfg_rd32((r0 + 0x4u));
    s[0] = r3;
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((sp + 0x8u), r1);
    r1 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((sp + 0xcu), r1);
    r1 = _cfg_rd32(r0);
    _cfg_wr32(sp, r1);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
L_003764c4:;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003764f4; }
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003764f4:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_00376524; }
L_00376500:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = 0x0u;
    r1 = (r1) + (0x1u);
    r12 = (r0) + (0x4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r12);
    if (!Z) { _cfg_wr32(r0, r3); }
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (N != V) { goto L_00376500; }
L_00376524:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_00376554; }
L_00376530:;
    r0 = _cfg_rd32((r4 + 0x20u));
    r3 = 0x0u;
    r1 = (r1) + (0x1u);
    r12 = (r0) + (0x4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x20u), r12);
    if (!Z) { _cfg_wr32(r0, r3); }
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (N != V) { goto L_00376530; }
L_00376554:;
    r0 = (r7) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_00376578; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003765ac; }
    goto L_003765a8;
L_00376568:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r5, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003762bc; }
    goto L_00376668;
L_00376578:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003765a4; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003765a4:;
    r4 = r10;
L_003765a8:;
    r9 = (r9) | (0x80000000u);
L_003765ac:;
    r1 = (r9) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    r0 = r9;
    if (N) { goto L_0037666c; }
    r1 = (r1) & ~(0xffu);
    r5 = (r1) | (r11);
    r0 = (r8) + (0x28u);
    r1 = sp;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    _cfg_wr32(sp, r4);
    _cfg_wr8((sp + 0x4u), r11);
    if (Z) { goto L_003765f4; }
    r3 = _cfg_rd32(r0);
    r1 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(sp, r3);
    r3 = _cfg_rd8((r0 + 0x4u));
    _cfg_wr8((sp + 0x4u), r3);
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32(r0, r4);
L_003765f4:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00376634; }
    r0 = _cfg_rd8((sp + 0x4u));
    r4 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00376634; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00376634:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r5))); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00376668; }
    r0 = _cfg_rd32(r10);
    r1 = _cfg_rd32(r0);
    r0 = r10;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r10 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r10;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00376668:;
    r0 = r9;
L_0037666c:;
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

// DECOMP_FUNC(0x0036240c, 1024)
// 252 ARM instructions through unconditional pop; 16 trailing data bytes.
extern "C" u32 __h18_lift_0036240c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036240c");
extern "C" u32 __h18_lift_0036240c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = (r5) + (0x58u);
    r10 = 0x0u;
    r0 = 0x420c78u;
    _cfg_wr32(r5, r0);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z) { goto L_00362460; }
L_00362430:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00362454; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r10);
L_00362454:;
    r4 = (r4) + (0x18u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z) { goto L_00362430; }
L_00362460:;
    r4 = (r5) + (0x68u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (Z) { goto L_003624a0; }
L_00362470:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00362494; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r10);
L_00362494:;
    r4 = (r4) + (0x1cu);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!Z) { goto L_00362470; }
L_003624a0:;
    r4 = _cfg_rd32((r5 + 0x4cu));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003624d4; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x4cu), r10);
L_003624d4:;
    r4 = (r5) + (0x64u);
    { u32 _a = (r5 + 0x68u); u32 _wb = (r5 + 0x68u); r1 = _cfg_rd32(_a); r5 = _wb; }
    r12 = 0x92492493u;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { r3 = 0x0u; }
    if (!C || Z) { goto L_00362508; }
    r3 = (r0) - (r1);
    r2 = r10;
    { u64 _p = ((static_cast<u64>(r3) << 32) | static_cast<u64>(r2)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r12)) * static_cast<s64>(static_cast<s32>(r3))); r2 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r3, 4u);
    r2 = (r2) - (_cfg_asr32(r3, 31u));
    r3 = (r2) & (0x1u);
L_00362508:;
    r5 = (r0) - (r1);
    r2 = r5;
    r0 = (r3) + (0x1u);
    r3 = r10;
    { u64 _p = ((static_cast<u64>(r5) << 32) | static_cast<u64>(r3)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r12)) * static_cast<s64>(static_cast<s32>(r2))); r3 = static_cast<u32>(_p); r5 = static_cast<u32>(_p >> 32); }
    r3 = _cfg_asr32(r5, 4u);
    r3 = (r3) - (_cfg_asr32(r5, 31u));
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_00362558; }
L_00362530:;
    r5 = r10;
    r3 = r2;
    { u64 _p = ((static_cast<u64>(r3) << 32) | static_cast<u64>(r5)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r12)) * static_cast<s64>(static_cast<s32>(r2))); r5 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r0 = (r0) + (0x2u);
    r6 = r3;
    r3 = _cfg_asr32(r3, 4u);
    r3 = (r3) - (_cfg_asr32(r6, 31u));
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00362530; }
L_00362558:;
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00362578; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00362578:;
    r4 = (r4) - (0x10u);
    r2 = 0x2aaaaaabu;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { r3 = 0x0u; }
    if (!C || Z) { goto L_003625a8; }
    r3 = (r0) - (r1);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r3))); r12 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r12 = _cfg_asr32(r3, 2u);
    r3 = (r12) - (_cfg_asr32(r3, 31u));
    r3 = (r3) & (0x1u);
L_003625a8:;
    r12 = (r0) - (r1);
    r0 = (r3) + (0x1u);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r12))); r5 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r5 = _cfg_asr32(r3, 2u);
    r3 = (r5) - (_cfg_asr32(r3, 31u));
    r3 = (r3) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_003625e4; }
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r12))); r3 = static_cast<u32>(_p); r2 = static_cast<u32>(_p >> 32); }
    r3 = _cfg_asr32(r2, 2u);
    r2 = (r3) - (_cfg_asr32(r2, 31u));
    r2 = (r2) + (0x1u);
L_003625d8:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003625d8; }
L_003625e4:;
    _cfg_wr32((r4 + 0x8u), r1);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00362604; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00362604:;
    r0 = 0x421510u;
    r3 = _cfg_rd32((r4 - 0x48u));
    r8 = (r4) - (0x54u);
    _cfg_wr32((r4 - 0x54u), r0);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r3) + (0x18u); }
    if (!Z) { { u32 _b = r0; r0 = _cfg_rd32(_b + 0u); r2 = _cfg_rd32(_b + 4u); } }
    if (Z) { goto L_003626b4; }
L_00362624:;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    if (!Z) { (void)_cfg_sub_f(r12, r8, N, Z, C, V); }
    if (!Z) { r0 = (r0) + (0x4u); }
    if (!Z) { goto L_00362624; }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (Z) { goto L_00362698; }
    r1 = (r0) + (0x4u);
    r2 = (r2) - (r1);
    r12 = _cfg_asr32(r2, 2u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00362698; }
    r12 = (r2 << 29u); _cfg_logic_f(r12, N, Z);
    if (!N) { goto L_0036266c; }
    r12 = _cfg_rd32(r1);
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
L_0036266c:;
    r2 = _cfg_asr32(r2, 3u); _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00362698; }
L_00362674:;
    r12 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    { u32 _a = (r1 + 0x4u); u32 _wb = (r1 + 0x4u); r12 = _cfg_rd32(_a); r1 = _wb; }
    r1 = (r1) + (0x4u);
    (void)_cfg_sub_f(r12, r8, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r12); r0 = (r0 + 0x4u); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00362674; }
L_00362698:;
    r1 = _cfg_rd32((r3 + 0x1cu));
    _cfg_wr32((r3 + 0x1cu), r0);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (Z) { r1 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r8 + 0xcu), r10); }
L_003626b4:;
    r9 = _cfg_rd32((r8 + 0x34u));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_0036274c; }
    r4 = (r9) + (0x8u);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (Z) { goto L_00362710; }
L_003626d0:;
    r5 = _cfg_rd32(r4);
    r6 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00362704; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00362704:;
    r4 = (r4) + (0x4u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!Z) { goto L_003626d0; }
L_00362710:;
    r1 = _cfg_rd32((r9 + 0x8u));
    _cfg_wr32((r9 + 0xcu), r1);
    r0 = _cfg_rd32((r9 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00362734; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00362734:;
    r0 = _cfg_rd32(r9);
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((r8 + 0x34u), r10);
L_0036274c:;
    { u32 _a = (r8 + 0x28u); u32 _wb = (r8 + 0x28u); r4 = _cfg_rd32(_a); r8 = _wb; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r8 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00362784; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32(r0);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00362784:;
    r0 = (r8) - (0x10u);
    r3 = 0x1u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = r3;
    r12 = (r8) - (0x18u);
    r2 = (r2) - (r0);
    r4 = (r3) + (_cfg_asr32(r2, 2u));
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r3 = (r3) + (_cfg_asr32(r2, 2u)); }
    if (Z || (N != V)) { goto L_003627c8; }
L_003627ac:;
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xcu), r10); }
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003627ac; }
L_003627c8:;
    r0 = _cfg_rd32((r12 + 0x8u));
    r4 = (r12) + (0x4u);
    _cfg_wr32((r12 + 0xcu), r0);
    r0 = _cfg_rd32((r12 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003627f4; }
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_003627f4:;
    r0 = (r4) - (0x14u);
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

// DECOMP_FUNC(0x001b3da8, 1028)
// 248 ARM instructions through unconditional pop; 36 trailing data bytes.
extern "C" u32 __h18_lift_001b3da8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001b3da8");
extern "C" u32 __h18_lift_001b3da8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x4475d0u;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0xccu);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = 0x44ea00u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r4 = 0x0u;
    s[20] = 0x42654ca3u;
    s[22] = 0x3f360b61u;
    s[18] = 0x47800000u;
    s[19] = 0x0u;
    r7 = r4;
L_001b3de4:;
    r0 = _cfg_rd32(r6);
    r1 = (r0) + ((r4 << 2u));
    r2 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001b4170; }
    r2 = 0x4474f4u;
    r3 = (r1) + (0x400u);
    r5 = (r4) + ((r4 << 1u));
    s[16] = _cfg_rd32((r3 + 0x4u));
    r1 = _cfg_rd32(r2);
    r0 = (r0) + ((r5 << 2u));
    s[2] = _cfg_rd32((r0 + 0x104u));
    s[0] = _cfg_rd32((r1 + 0x4cu));
    s[1] = _cfg_rd32((r1 + 0x54u));
    s[3] = _cfg_rd32((r0 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r0 = __h18_call_002820a4(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[20]));
    s[1] = s[19];
    r0 = 0x47800000u;
    r3 = 0x0u;
    r10 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[22]));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[21] = s[1];
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    if (!C) { r9 = 0x1u; }
    if (C) { r9 = 0x0u; }
    s[17] = s[21];
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_001b3e7c; }
L_001b3e6c:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[18]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_001b3e6c; }
L_001b3e7c:;
    r1 = s[17];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_001b3e98; }
L_001b3e88:;
    s[17] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[18]));
    r1 = s[17];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_001b3e88; }
L_001b3e98:;
    s[2] = static_cast<u32>(_cfg_f32(s[1]));
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    s[4] = static_cast<u32>(_cfg_f32(s[17]));
    r8 = 0x407fc0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = s[2];
    r1 = s[3];
    r2 = s[4];
    r0 = ((r0) & 0xFFFFu);
    s[10] = r0;
    r1 = ((r1) & 0xFFFFu);
    s[11] = r1;
    r2 = ((r2) & 0xFFFFu);
    s[12] = r2;
    r12 = (r1) & (0xffu);
    s[10] = _cfg_u32(static_cast<float>(s[10]));
    r3 = (r0) & (0xffu);
    s[11] = _cfg_u32(static_cast<float>(s[11]));
    r12 = (r8) + ((r12 << 4u));
    s[12] = _cfg_u32(static_cast<float>(s[12]));
    r3 = (r8) + ((r3 << 4u));
    r11 = (r2) & (0xffu);
    { u32 _b = r3;
    s[3] = _cfg_rd32(_b + 0u);
    r3 = _b + 4u;
    }
    s[2] = _cfg_rd32(r12);
    s[4] = _cfg_rd32((r12 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[10]));
    { u32 _b = r3;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    s[7] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[11]));
    r12 = (r12) + (0x8u);
    s[10] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[12]));
    r8 = (r8) + ((r11 << 4u));
    { u32 _b = r12;
    s[8] = _cfg_rd32(_b + 0u);
    s[9] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x6cu);
    s[23] = _cfg_rd32((r8 + 0xcu));
    s[17] = _cfg_u32((-_cfg_f32(s[16])));
    { u32 _b = r8;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    s[15] = _cfg_rd32(_b + 8u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[6])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[8])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[1]) * _cfg_f32(s[7])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[9])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[10]) * _cfg_f32(s[15])));
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[10]) * _cfg_f32(s[23])));
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { s[2] = _cfg_u32((-_cfg_f32(s[2]))); }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { s[13] = _cfg_u32((-_cfg_f32(s[13]))); }
    s[0] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[14]));
    s[7] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[14]));
    s[10] = _cfg_u32(_cfg_f32(s[14]) * _cfg_f32(s[4]));
    s[8] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[13]));
    s[9] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[13]));
    s[11] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    s[5] = _cfg_u32((-_cfg_f32(s[2])));
    _cfg_wr32((sp + 0x48u), s[10]);
    s[6] = s[8];
    s[1] = s[9];
    _cfg_wr32((sp + 0x58u), s[11]);
    s[6] = _cfg_u32((-_cfg_f32(s[6])) + (_cfg_f32(s[7]) * _cfg_f32(s[2])));
    s[7] = _cfg_u32((-_cfg_f32(s[7])) + (_cfg_f32(s[8]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[9]) * _cfg_f32(s[2])));
    _cfg_wr32((sp + 0x4cu), s[6]);
    _cfg_wr32((sp + 0x60u), s[7]);
    _cfg_wr32((sp + 0x50u), s[1]);
    _cfg_wr32((sp + 0x5cu), s[0]);
    _cfg_wr32((sp + 0x68u), s[5]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    }
    _cfg_wr32((sp + 0x54u), r7);
    _cfg_wr32((sp + 0x64u), r7);
    _cfg_wr32((sp + 0x74u), r7);
    _cfg_wr32((sp + 0x1cu), s[17]);
    _cfg_wr32((sp + 0x20u), s[16]);
    _cfg_wr32((sp + 0x24u), s[21]);
    r2 = (sp) + (0x1cu);
    r1 = (sp) + (0x48u);
    r0 = (sp) + (0x98u);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    s[0] = _cfg_rd32((sp + 0x98u));
    r2 = (sp) + (0x1cu);
    r0 = (r0) + ((r5 << 2u));
    r0 = (r0) + (0x104u);
    r1 = (sp) + (0x48u);
    s[1] = _cfg_rd32(r0);
    r8 = (sp) + (0x98u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x98u), s[0]);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_rd32((sp + 0x9cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x9cu), s[0]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_rd32((sp + 0xa0u));
    r0 = (sp) + (0xa4u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0xa0u), s[0]);
    _cfg_wr32((sp + 0x1cu), s[17]);
    _cfg_wr32((sp + 0x20u), s[17]);
    _cfg_wr32((sp + 0x24u), s[21]);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    s[0] = _cfg_rd32((sp + 0xa4u));
    r2 = (sp) + (0x1cu);
    r0 = (r0) + ((r5 << 2u));
    r0 = (r0) + (0x104u);
    r1 = (sp) + (0x48u);
    s[1] = _cfg_rd32(r0);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0xa4u), s[0]);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_rd32((sp + 0xa8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0xa8u), s[0]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_rd32((sp + 0xacu));
    r0 = (r8) + (0x18u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0xacu), s[0]);
    _cfg_wr32((sp + 0x1cu), s[16]);
    _cfg_wr32((sp + 0x20u), s[16]);
    _cfg_wr32((sp + 0x24u), s[21]);
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    s[0] = _cfg_rd32((sp + 0xb0u));
    r3 = (sp) + (0x1cu);
    r0 = (r0) + ((r5 << 2u));
    r0 = (r0) + (0x104u);
    r2 = (sp) + (0x1cu);
    s[1] = _cfg_rd32(r0);
    r1 = (sp) + (0x48u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0xb0u), s[0]);
    s[1] = _cfg_rd32((r0 + 0x4u));
    s[0] = _cfg_rd32((sp + 0xb4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0xb4u), s[0]);
    s[1] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_rd32((sp + 0xb8u));
    r0 = (r8) + (0x24u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0xb8u), s[0]);
    _cfg_wr32((sp + 0x24u), s[21]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    s[0] = _cfg_rd32((sp + 0xbcu));
    r8 = (sp) + (0x98u);
    r1 = (r0) + ((r5 << 2u));
    r1 = (r1) + (0x104u);
    r2 = (r0) + ((r4 << 5u));
    s[1] = _cfg_rd32(r1);
    r12 = (r2) + (0x400u);
    r0 = (r0) + ((r4 << 2u));
    s[9] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0xbcu), s[9]);
    s[1] = _cfg_rd32((r1 + 0x4u));
    s[0] = _cfg_rd32((sp + 0xc0u));
    s[10] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0xc0u), s[10]);
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_rd32((sp + 0xc4u));
    s[11] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0xc4u), s[11]);
    r1 = _cfg_rd32((r2 + 0x620u));
    _cfg_wr32((sp + 0xcu), r1);
    r1 = _cfg_rd32((r2 + 0x61cu));
    _cfg_wr32((sp + 0x8u), r1);
    r1 = _cfg_rd32((r2 + 0x618u));
    _cfg_wr32((sp + 0x4u), r1);
    r1 = _cfg_rd32((r12 + 0x214u));
    r12 = (r12) + (0x204u);
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32((r0 + 0x504u));
    { u32 _b = r8;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    s[8] = _cfg_rd32(_b + 32u);
    }
    r3 = r0;
    r2 = r3;
    r1 = r2;
    { u32 _b = r12;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    s[15] = _cfg_rd32(_b + 12u);
    }
    r0 = __h18_call_002ba520(r0, r1, r2, r3);
L_001b4170:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x40u, N, Z, C, V);
    if (N != V) { goto L_001b3de4; }
    sp = (sp) + (0xccu);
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

// DECOMP_FUNC(0x00342488, 1048)
// 257 ARM instructions through unconditional pop; 20 trailing data bytes.
extern "C" u32 __h18_lift_00342488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00342488");
extern "C" u32 __h18_lift_00342488(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r6 = 0x0u;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0x84u);
    r1 = sp;
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(sp, r6);
    r0 = (r0) + (0x8cu);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = 0x208u;
    r0 = __h18_call_002bc9d8(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r9 = 0x0u;
    r10 = r9;
    r7 = r9;
    r11 = r0;
    r0 = __h18_call_0034de5c(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r0 = __h18_call_0034de00(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r5 = 0x0u;
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00342854; }
    s[22] = 0x4222f983u;
    s[18] = 0x0u;
    s[21] = 0x47800000u;
L_00342504:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00342838; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x18u));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    s[20] = s[0];
    _cfg_vcmp_f(s[20], s[18], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00342838; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x20u));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r6 = r0;
    r0 = (~(r6));
    _cfg_logic_f((r0) & (0xffu), N, Z);
    if (!Z) { goto L_00342838; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x24u));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x14u));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x70u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x1cu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x74u), s[20]);
    _cfg_wr32((sp + 0x78u), s[20]);
    _cfg_wr32((sp + 0x7cu), s[20]);
    r0 = _cfg_rd32((r4 + 0x8u));
    s[19] = s[0];
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x28u));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x8u));
    r8 = r0;
    r0 = __h18_call_0023d3d0(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[22]));
    s[16] = s[18];
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0x0u;
    _cfg_vcmp_f(s[0], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    s[17] = s[16];
    if (!C) { r1 = 0x1u; }
    if (C) { r1 = 0x0u; }
    r2 = r1;
    r1 = 0x0u;
    _cfg_wr32((sp + 0x80u), r1);
    r1 = 0x47800000u;
    r3 = s[0];
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (N != V) { goto L_00342648; }
L_00342638:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[21]));
    r3 = s[0];
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (N == V) { goto L_00342638; }
L_00342648:;
    r3 = s[16];
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (N != V) { goto L_00342664; }
L_00342654:;
    s[16] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[21]));
    r3 = s[16];
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (N == V) { goto L_00342654; }
L_00342664:;
    s[1] = static_cast<u32>(_cfg_f32(s[17]));
    s[2] = static_cast<u32>(_cfg_f32(s[0]));
    s[3] = static_cast<u32>(_cfg_f32(s[16]));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r12 = s[1];
    r3 = s[2];
    r1 = s[3];
    r0 = ((r12) & 0xFFFFu);
    s[7] = r0;
    lr = ((r3) & 0xFFFFu);
    s[8] = lr;
    r12 = ((r1) & 0xFFFFu);
    s[10] = r12;
    r3 = (r12) & (0xffu);
    s[7] = _cfg_u32(static_cast<float>(s[7]));
    r12 = 0x407fc0u;
    s[8] = _cfg_u32(static_cast<float>(s[8]));
    r1 = (r0) & (0xffu);
    s[10] = _cfg_u32(static_cast<float>(s[10]));
    r1 = (r12) + ((r1 << 4u));
    r0 = (lr) & (0xffu);
    { u32 _b = r1;
    s[2] = _cfg_rd32(_b + 0u);
    r1 = _b + 4u;
    }
    r0 = (r12) + ((r0 << 4u));
    { u32 _b = r1;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    s[6] = _cfg_rd32(_b + 8u);
    }
    s[7] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[7]));
    r3 = (r12) + ((r3 << 4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[8]));
    s[1] = _cfg_rd32(r0);
    s[8] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[10]));
    s[9] = _cfg_rd32((r0 + 0x8u));
    s[3] = _cfg_rd32((r0 + 0x4u));
    s[11] = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = (sp) + (0x34u);
    { u32 _b = r3;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    s[14] = _cfg_rd32(_b + 8u);
    s[15] = _cfg_rd32(_b + 12u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[7]) * _cfg_f32(s[5])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[9])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[7]) * _cfg_f32(s[6])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[0]) * _cfg_f32(s[11])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[8]) * _cfg_f32(s[14])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[8]) * _cfg_f32(s[15])));
    if (!Z) { s[2] = _cfg_u32((-_cfg_f32(s[2]))); }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { s[1] = _cfg_u32((-_cfg_f32(s[1]))); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[12] = _cfg_u32((-_cfg_f32(s[12]))); }
    s[7] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[13]));
    s[5] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[13]));
    s[9] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[3]));
    s[11] = _cfg_u32((-_cfg_f32(s[1])));
    r0 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[12]));
    s[8] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[12]));
    s[10] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x10u), s[9]);
    s[4] = s[0];
    s[6] = s[8];
    _cfg_wr32((sp + 0x20u), s[10]);
    s[4] = _cfg_u32((-_cfg_f32(s[4])) + (_cfg_f32(s[5]) * _cfg_f32(s[1])));
    s[5] = _cfg_u32((-_cfg_f32(s[5])) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[7]) * _cfg_f32(s[1])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[8]) * _cfg_f32(s[1])));
    _cfg_wr32((sp + 0x14u), s[4]);
    _cfg_wr32((sp + 0x28u), s[5]);
    _cfg_wr32((sp + 0x18u), s[6]);
    _cfg_wr32((sp + 0x24u), s[7]);
    _cfg_wr32((sp + 0x30u), s[11]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
    r1 = _cfg_rd32((sp + 0xcu));
    r2 = _cfg_rd32((sp + 0x70u));
    _cfg_wr32((sp + 0x1cu), r0);
    _cfg_wr32((sp + 0x2cu), r0);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = (sp) + (0x40u);
    r0 = __h18_call_0023d39c(r0, r1, r2, r3);
    r1 = (sp) + (0x40u);
    r2 = (sp) + (0x74u);
    r0 = r1;
    r0 = __h18_call_0023d368(r0, r1, r2, r3);
    r1 = (sp) + (0x40u);
    r2 = (sp) + (0x10u);
    r0 = r1;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, r8, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003427e4; }
    r1 = 0x0u;
    r0 = r8;
    r0 = __h18_call_0023d348(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_0023d2b4(r0, r1, r2, r3);
    r9 = r8;
    _cfg_wr32(sp, r0);
L_003427e4:;
    (void)_cfg_sub_f(r10, r6, N, Z, C, V);
    if (Z) { goto L_00342800; }
    r0 = _cfg_rd32(sp);
    r1 = r6;
    r0 = __h18_call_0023d230(r0, r1, r2, r3);
    r10 = r6;
    _cfg_wr32(sp, r0);
L_00342800:;
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (Z) { goto L_00342820; }
    r1 = r0;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_0023d1d4(r0, r1, r2, r3);
    r7 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(sp, r0);
L_00342820:;
    r0 = _cfg_rd32((r8 + 0x44u));
    r1 = _cfg_rd32(sp);
    r2 = _cfg_rd32((sp + 0x8u));
    r3 = (sp) + (0x40u);
    r0 = __h18_call_00349fe0(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
L_00342838:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r5 = (r5) + (0x1u);
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00342504; }
L_00342854:;
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_003570a0(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r0 = (r0) - (r11);
    r0 = (r0) & ~(0x3u);
    r0 = __h18_call_002af630(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xa8u));
    r2 = 0x0u;
    r1 = 0x44u;
    r0 = __h18_call_00364f78(r0, r1, r2, r3);
    sp = (sp) + (0x84u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
    sp = (sp) + (0x8u);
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

// DECOMP_FUNC(0x0023fd38, 1056)
// 256 ARM instructions through unconditional pop; 32 trailing data bytes.
extern "C" u32 __h18_lift_0023fd38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023fd38");
extern "C" u32 __h18_lift_0023fd38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[360];
    _cfg_zero_sp(sp_buf, 360u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 360));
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
    sp = (sp) - (0xe4u);
    r8 = r0;
    r9 = r1;
    r7 = (r9) + (0x4000u);
    r0 = 0x44b7u;
    r7 = (r7) + (0x4a0u);
    r1 = _cfg_rd8((r0 + r1));
    r0 = 0x4342c8u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r0);
    if (!Z) { goto L_0023fe40; }
    r1 = _cfg_rd32((r9 + 0xe0u));
    _cfg_logic_f((r1) & (0x2000000u), N, Z);
    if (!Z) { goto L_0023fd80; }
    r1 = _cfg_rd32(r7);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_0023fe40; }
L_0023fd80:;
    r1 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023fde4; }
    r0 = __h18_call_0024095c(r0, r1, r2, r3);
L_0023fd90:;
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    r0 = r9;
    if (Z) { goto L_0023fdf8; }
    r0 = __h18_call_00255198(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    r0 = r9;
    r1 = (r1) | (0x200000u);
    _cfg_wr32(r7, r1);
    r1 = 0x1u;
    r0 = __h18_call_0027e964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N == V) { goto L_0023fe1c; }
    r0 = _cfg_rd32((r9 + 0xe4u));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { r0 = 0x3u; }
    if (Z) { r0 = __h18_call_00394e88(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_0023fe1c;
L_0023fde4:;
    r1 = 0x78u;
    r0 = __h18_call_0024095c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0023fd90;
L_0023fdf8:;
    /* nop/hint */
    r0 = __h18_call_00255198(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    r0 = 0x439ca8u;
    r1 = (r1) | (0x200000u);
    _cfg_wr32(r7, r1);
    r0 = _cfg_rd32(r0);
    r1 = 0x0u;
    r0 = __h18_call_003ae940(r0, r1, r2, r3);
L_0023fe1c:;
    r1 = 0x0u;
    _cfg_wr32((r8 + 0xcu), r1);
    r0 = 0xfu;
    _cfg_wr32(r8, r0);
    sp = (sp) + (0xe4u);
    r1 = r9;
    r0 = r8;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    r11 = _cfg_rd32(sp + 28u);
    lr = _cfg_rd32(sp + 32u);
    sp += 36u;
    return __h18_call_002407a8(r0, r1, r2, r3);
L_0023fe40:;
    r1 = _cfg_rd32((r8 + 0xcu));
    r4 = 0x435d18u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0023fe84; }
    r1 = _cfg_rd32(r4);
    r2 = 0x3028u;
    r2 = _cfg_rd32((r2 + r1));
    _cfg_logic_f((r2) & (0x400u), N, Z);
    if (Z) { goto L_0023fe84; }
    r2 = _cfg_rd32((r0 + 0x634u));
    r2 = (r2) | (0x4000u);
    _cfg_wr32((r0 + 0x634u), r2);
    r0 = r1;
    r0 = __h18_call_00240744(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0xcu));
    r0 = (r0) | (0x2u);
    _cfg_wr32((r8 + 0xcu), r0);
L_0023fe84:;
    r0 = _cfg_rd32((r8 + 0xcu));
    r0 = (r0) & (0x2u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00240130; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_003db9e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00240130; }
    r2 = (r9) + (0x1c00u);
    r6 = 0x0u;
    r1 = 0x4u;
    r11 = (sp) + (0x10u);
    r2 = (r2) + (0x298u);
L_0023feb8:;
    r0 = (r1) + ((r1 << 2u));
    r3 = _cfg_rd32(r2);
    r0 = (r0) + ((r1 << 6u));
    r0 = (r3) + ((r0 << 2u));
    r3 = _cfg_rd32((r0 + 0x50u));
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r3) & (0x2u), N, Z); }
    if (Z) { goto L_0023fee8; }
    r3 = _cfg_rd32((r0 + 0x54u));
    _cfg_logic_f((r3) & (0x8u), N, Z);
    if (!Z) { _cfg_wr32((r11 + (r6 << 2u)), r0); }
    if (!Z) { r6 = (r6) + (0x1u); }
L_0023fee8:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x36u, N, Z, C, V);
    if (N != V) { goto L_0023feb8; }
    r3 = 0x19d6ccu;
    r2 = 0x4u;
    r1 = r6;
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r0 = 0x0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r10 = r0;
    r4 = r0;
    _cfg_wr32((sp + 0xdcu), r0);
    if (Z || (N != V)) { goto L_002400b4; }
L_0023ff20:;
    r5 = _cfg_rd32((r11 + (r4 << 2u)));
    r0 = _cfg_rd32((r5 + 0x50u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r0) & (0x2u), N, Z); }
    if (Z) { goto L_002400a8; }
    r0 = _cfg_rd32((r5 + 0x54u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_002400a8; }
    r1 = _cfg_rd16((r5 + 0x58u));
    r0 = (r0) & ~(0x8u);
    _cfg_wr32((r5 + 0x54u), r0);
    _cfg_logic_f((r1) & (0x800u), N, Z);
    if (!Z) { goto L_002400a8; }
    r1 = _cfg_rd16s((r5 + 0x62u));
    r0 = r9;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x2u));
    r0 = r9;
    r0 = __h18_call_002406f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002400a8; }
    r0 = _cfg_rd16((r5 + 0x58u));
    r1 = _cfg_rd32((r5 + 0x50u));
    r0 = (r0) | (0x800u);
    _cfg_wr16((r5 + 0x58u), r0);
    r0 = 0x439a20u;
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (Z) { goto L_0023ffc8; }
    { u32 _a = (r0 + 0xcu); u32 _wb = (r0 + 0xcu); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    r0 = (r0) + (0x4u);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    _cfg_wr32((sp + 0xd8u), r1);
    _cfg_wr32((sp + 0xcu), r2);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x8u), r3);
    goto L_0023fff8;
L_0023ffc8:;
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r0 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r3)));
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0xd8u), r1);
    _cfg_wr32((sp + 0xcu), r2);
    _cfg_wr32((sp + 0x8u), r3);
L_0023fff8:;
    r3 = 0x0u;
    r2 = r3;
    r1 = r5;
    r0 = r9;
    r0 = __h18_call_002406ac(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = _cfg_rd32((sp + 0xd8u));
    r3 = 0xffu;
    r2 = r5;
    r1 = (r1) + (r0);
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = r1 + static_cast<u32>((static_cast<s32>(static_cast<s16>(r10))) * (static_cast<s32>(static_cast<s16>(r0))));
    r1 = r8;
    r0 = __h18_call_00245330(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x50u));
    r3 = 0x6u;
    r2 = r5;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    r0 = 0xdu;
    _cfg_wr32(sp, r0);
    { u32 _a = (sp + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    if (!Z) { r3 = 0x7u; }
    r0 = r0 + static_cast<u32>((static_cast<s32>(static_cast<s16>(r10))) * (static_cast<s32>(static_cast<s16>(r1))));
    r1 = r8;
    r0 = __h18_call_00240660(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xdcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002400a0; }
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    r2 = 0x10001d4u;
    r3 = 0x0u;
    r1 = r8;
    r0 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r10))) * (static_cast<s32>(static_cast<s16>(r0))));
    r0 = __h18_call_00250800(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((sp + 0xdcu), r0);
L_002400a0:;
    r0 = (r10) + (0x1u);
    r10 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
L_002400a8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_0023ff20; }
L_002400b4:;
    r0 = 0x4342c8u;
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002400dc; }
    r0 = __h18_call_0024095c(r0, r1, r2, r3);
L_002400cc:;
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { goto L_00240114; }
    goto L_002400f0;
L_002400dc:;
    r1 = 0x78u;
    r0 = __h18_call_0024095c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002400cc;
L_002400f0:;
    r0 = r9;
    r0 = __h18_call_00255198(r0, r1, r2, r3);
    r1 = _cfg_rd32(r7);
    r0 = 0x439ca8u;
    r1 = (r1) | (0x200000u);
    _cfg_wr32(r7, r1);
    r0 = _cfg_rd32(r0);
    r1 = 0x0u;
    r0 = __h18_call_003ae940(r0, r1, r2, r3);
L_00240114:;
    r1 = 0x0u;
    _cfg_wr32((r8 + 0xcu), r1);
    r0 = 0xfu;
    _cfg_wr32(r8, r0);
    r1 = r9;
    r0 = r8;
    r0 = __h18_call_002407a8(r0, r1, r2, r3);
L_00240130:;
    sp = (sp) + (0xe4u);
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

// DECOMP_FUNC(0x00303ac8, 1056)
// 255 ARM instructions through unconditional pop; 36 trailing data bytes.
extern "C" u32 __h18_lift_00303ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00303ac8");
extern "C" u32 __h18_lift_00303ac8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 64u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    _cfg_wr32(sp + 56u, s[30]); _cfg_wr32(sp + 60u, s[31]);
    sp = (sp) - (0x8u);
    { u32 _a = (r0 + 0x34u); u32 _wb = (r0 + 0x34u); r2 = _cfg_rd32(_a); r0 = _wb; }
    { u32 _a = (r0 + 0x8u); u32 _wb = (r0 + 0x8u); r12 = _cfg_rd32(_a); r0 = _wb; }
    r1 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32(r12);
    r3 = _cfg_rd32((r1 + 0x34u));
    (void)_cfg_sub_f(r2, r3, N, Z, C, V);
    if (Z || (N != V)) { goto L_00303af8; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00303eb8; }
L_00303af8:;
    r12 = _cfg_rd8((r1 + 0x68u));
    s[1] = _cfg_rd32((r1 + 0x60u));
    s[28] = 0x0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r3) - (r2); }
    s[0] = r2;
    s[2] = _cfg_rd32((r1 + 0x64u));
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    s[4] = 0x3f000000u;
    _cfg_vcmp_f(s[2], s[28], N, Z, C, V);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00303b48; }
    s[5] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    s[3] = 0xbf000000u;
    s[6] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[3]));
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[3]; }
L_00303b48:;
    r2 = _cfg_rd16s((r0 + 0x2u));
    r5 = 0x4ea81cu;
    s[23] = s[28];
    s[29] = 0x3f800000u;
    r3 = _cfg_asr32(r2, 31u);
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    r2 = (r2) + ((r3 >> 30u));
    s[2] = _cfg_rd32((r1 + 0x40u));
    r8 = _cfg_asr32(r2, 2u);
    r2 = _cfg_rd32((r0 + 0x8u));
    r7 = (r5) + (0x108u);
    r3 = (r5) + (0x100u);
    r4 = _cfg_rd32((r2 + 0x30u));
    r2 = _cfg_rd32((r0 + 0x54u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    s[3] = 0x40c90fdbu;
    r2 = (r2) | (0x1u);
    _cfg_wr32((r0 + 0x54u), r2);
    r2 = 0x472520u;
    s[5] = _cfg_rd32((r1 + 0x54u));
    r6 = _cfg_rd32(r2);
    r12 = _cfg_rd32((r2 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[1] = _cfg_rd32((r1 + 0x38u));
    r0 = _cfg_rd32((r2 + 0x8u));
    r2 = _cfg_rd32((r2 + 0xcu));
    s[4] = _cfg_u32(static_cast<float>(s[1]));
    s[16] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    s[2] = _cfg_rd32((r1 + 0x50u));
    s[0] = _cfg_rd32((r1 + 0x58u));
    _cfg_wr32((r5 + 0x100u), r6);
    _cfg_wr32((r5 + 0x104u), r12);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r7 = (r5) + (0x118u);
    r1 = (r5) + (0x110u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    s[31] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[4]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[16]));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = r1;
    s[3] = _cfg_rd32((r5 + 0x100u));
    r1 = r3;
    r7 = (r1) + (0x4u);
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[2]));
    _cfg_wr32((r5 + 0x100u), s[3]);
    s[3] = _cfg_rd32((r5 + 0x104u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    _cfg_wr32((r5 + 0x104u), s[3]);
    s[3] = _cfg_rd32((r5 + 0x108u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    _cfg_wr32((r5 + 0x108u), s[3]);
    s[3] = _cfg_rd32((r5 + 0x10cu));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    _cfg_wr32((r5 + 0x10cu), s[2]);
    r6 = _cfg_rd32((r2 + 0x8u));
    { u32 _b = r2;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = _cfg_rd32((r2 + 0xcu));
    r10 = _cfg_rd32(r1);
    { u32 _b = r7;
    s[24] = _cfg_rd32(_b + 0u);
    s[25] = _cfg_rd32(_b + 4u);
    s[26] = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r1 + 0x8u), r6);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    _cfg_wr32((r1 + 0xcu), r2);
    s[2] = _cfg_rd32((r5 + 0x100u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x100u), s[2]);
    s[2] = _cfg_rd32((r5 + 0x104u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x104u), s[2]);
    s[2] = _cfg_rd32((r5 + 0x108u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x108u), s[2]);
    s[2] = _cfg_rd32((r5 + 0x10cu));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    r0 = (r5) + (0x114u);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (C && !Z) { r6 = 0x472550u; }
    r7 = 0x0u;
    _cfg_wr32((r5 + 0x10cu), s[1]);
    s[1] = _cfg_rd32((r5 + 0x110u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x110u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x114u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x114u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x118u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x118u), s[1]);
    s[1] = _cfg_rd32((r5 + 0x11cu));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x11cu), s[0]);
    { u32 _a = r1; u32 _wb = (r1 + 0x4u); r9 = _cfg_rd32(_a); r1 = _wb; }
    s[30] = _cfg_rd32((r5 + 0x110u));
    { u32 _b = r1;
    s[17] = _cfg_rd32(_b + 0u);
    s[18] = _cfg_rd32(_b + 4u);
    s[19] = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r0;
    s[20] = _cfg_rd32(_b + 0u);
    s[21] = _cfg_rd32(_b + 4u);
    s[22] = _cfg_rd32(_b + 8u);
    }
    if (!C || Z) { goto L_00303eb8; }
L_00303ccc:;
    s[0] = 0x4222f983u;
    s[0] = _cfg_u32(_cfg_f32(s[23]) * _cfg_f32(s[0]));
    _cfg_wr32(sp, s[0]);
    r0 = __h18_call_002b73a4(r0, r1, r2, r3);
    s[27] = s[0];
    s[0] = _cfg_rd32(sp);
    r0 = __h18_call_002b740c(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x108u), s[0]);
    r0 = (r5) + (0x100u);
    _cfg_wr32((r5 + 0x10cu), s[29]);
    s[23] = _cfg_u32(_cfg_f32(s[23]) + _cfg_f32(s[31]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[27]);
    _cfg_wr32(_b + 4u, s[28]);
    }
    r0 = (r5) + (0x110u);
    _cfg_wr32((r5 + 0x118u), s[0]);
    _cfg_wr32((r5 + 0x11cu), s[29]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[27]);
    _cfg_wr32(_b + 4u, s[28]);
    }
    r0 = (r5) + (0x100u);
    s[0] = _cfg_rd32((r5 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r5 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x104u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r5 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x108u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r5 + 0x108u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    _cfg_wr32((r5 + 0x10cu), s[0]);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    _cfg_wr32(r4, s[0]);
    r0 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = (r5) + (0x104u);
    _cfg_wr32((r5 + 0x100u), r10);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[24]);
    _cfg_wr32(_b + 4u, s[25]);
    _cfg_wr32(_b + 8u, s[26]);
    }
    r0 = (r5) + (0x100u);
    s[0] = _cfg_rd32((r5 + 0x110u));
    s[1] = _cfg_rd32((r5 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x104u));
    s[1] = _cfg_rd32((r5 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x108u));
    s[1] = _cfg_rd32((r5 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r5 + 0x11cu));
    s[0] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x10cu), s[0]);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    _cfg_wr32((r4 + 0xcu), s[0]);
    r0 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r4 + 0x14u), r0);
    r0 = (r5) + (0x104u);
    _cfg_wr32((r5 + 0x100u), r9);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[17]);
    _cfg_wr32(_b + 4u, s[18]);
    _cfg_wr32(_b + 8u, s[19]);
    }
    s[1] = _cfg_rd32((r5 + 0x110u));
    s[0] = _cfg_rd32((r5 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x104u));
    s[1] = _cfg_rd32((r5 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x108u));
    s[1] = _cfg_rd32((r5 + 0x118u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r5 + 0x11cu));
    s[0] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x10cu), s[0]);
    r0 = (r5) + (0x100u);
    r1 = r0;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (r5) + (0x110u);
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, r8, N, Z, C, V);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    _cfg_wr32((r4 + 0x18u), s[0]);
    r2 = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32((r4 + 0x1cu), r2);
    s[0] = _cfg_rd32((r6 + 0x8u));
    r2 = (r5) + (0x100u);
    _cfg_wr32((r4 + 0x20u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[30]);
    r1 = _b + 4u;
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[20]);
    _cfg_wr32(_b + 4u, s[21]);
    _cfg_wr32(_b + 8u, s[22]);
    }
    r1 = (r5) + (0x100u);
    s[1] = _cfg_rd32((r5 + 0x100u));
    s[0] = _cfg_rd32((r5 + 0x110u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r5 + 0x104u));
    s[1] = _cfg_rd32((r5 + 0x114u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r5 + 0x104u), s[0]);
    s[1] = _cfg_rd32((r5 + 0x108u));
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32((r5 + 0x108u), s[0]);
    s[1] = _cfg_rd32((r0 + 0xcu));
    s[0] = _cfg_rd32((r5 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r1 + 0xcu), s[0]);
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    _cfg_wr32((r4 + 0x24u), s[0]);
    s[0] = _cfg_rd32((r6 + 0x4u));
    _cfg_wr32((r4 + 0x28u), s[0]);
    s[0] = _cfg_rd32((r6 + 0x8u));
    _cfg_wr32((r4 + 0x2cu), s[0]);
    r4 = (r4) + (0x30u);
    if (!C) { goto L_00303ccc; }
L_00303eb8:;
    sp = (sp) + (0x8u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    s[26] = _cfg_rd32(sp + 40u); s[27] = _cfg_rd32(sp + 44u);
    s[28] = _cfg_rd32(sp + 48u); s[29] = _cfg_rd32(sp + 52u);
    s[30] = _cfg_rd32(sp + 56u); s[31] = _cfg_rd32(sp + 60u);
    sp += 64u;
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
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0037d3cc, 1096)
// 273 ARM instructions through unconditional pop; 4 trailing data bytes.
extern "C" u32 __h18_lift_0037d3cc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("ui_func_0037d3cc");
extern "C" u32 __h18_lift_0037d3cc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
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
    r4 = r0;
    r5 = r2;
    r7 = r1;
    r10 = 0x0u;
    r8 = r10;
    r11 = 0x473540u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x24u);
    r0 = _cfg_rd32((r0 + 0x18u));
    r6 = _cfg_rd32((sp + 0x60u));
    r9 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037d570; }
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = _cfg_rd32((r4 + 0x5cu));
    r0 = (r0) + (r6);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C) { goto L_0037d4b4; }
L_0037d418:;
    r0 = _cfg_rd32((r4 + 0x5cu));
    r1 = _cfg_rd32((r4 + 0x54u));
    r0 = (r0) - (r1);
    r6 = (r6) - (r0);
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037d458; }
    r1 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r4 + 0x58u), r1);
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r0 + 0x10u));
    _cfg_wr32((r4 + 0x5cu), r1);
    r1 = _cfg_rd32((r4 + 0x58u));
    _cfg_wr32((r4 + 0x54u), r1);
    goto L_0037d49c;
L_0037d458:;
    r2 = _cfg_rd32((r4 + 0xc24u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037d558; }
    r0 = _cfg_rd32((r4 + 0x50u));
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd32((r4 + 0xc28u));
    r0 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037d558; }
    r1 = _cfg_rd32(sp);
    _cfg_wr32((r4 + 0x50u), r1);
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x10u));
    _cfg_wr32((r4 + 0x5cu), r0);
    _cfg_wr32((r4 + 0x58u), r10);
    _cfg_wr32((r4 + 0x54u), r10);
L_0037d49c:;
    r1 = _cfg_rd32((r4 + 0x54u));
    r0 = _cfg_rd32((r4 + 0x5cu));
    r8 = (r8) + (0x1u);
    r1 = (r1) + (r6);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_0037d418; }
L_0037d4b4:;
    r0 = _cfg_rd32((r4 + 0x54u));
    r0 = (r0) + (r6);
    _cfg_wr32((r4 + 0x54u), r0);
    r10 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r10 + 0x14u));
    r0 = __h18_call_002c6c10(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x34u), r0);
    r1 = _cfg_rd32((r10 + 0x14u));
    r2 = 0x0u;
    r0 = (r0) * (r1);
    r10 = (r6) - (r0);
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x40u));
    r1 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x34u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0037d57c; }
L_0037d504:;
    r0 = _cfg_rd32((r4 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037d530; }
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_0037d530; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x54u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x44u), r0);
L_0037d530:;
    r0 = _cfg_rd32((r11 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x34u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (C && !Z) { goto L_0037d504; }
    goto L_0037d57c;
L_0037d558:;
    r1 = _cfg_rd32((r4 + 0x5cu));
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x54u), r1);
    _cfg_wr8((r4 + 0x4du), r0);
    _cfg_wr32((r7 + 0x20u), r10);
    goto L_0037d7fc;
L_0037d570:;
    r0 = _cfg_rd8((r4 + 0x4cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r10 = _cfg_rd32((r4 + 0x48u)); }
L_0037d57c:;
    r0 = _cfg_rd32((r4 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037d5ac; }
    r1 = _cfg_rd32((r4 + 0x34u));
    r0 = (r0) - (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_0037d5ac; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x54u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x44u), r0);
L_0037d5ac:;
    r0 = _cfg_rd32((r4 + 0x14u));
    s[16] = _cfg_rd32((r4 + 0x54u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x54u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x3cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (C) { r9 = 0x0u; }
    if (C) { goto L_0037d698; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037d698; }
    r3 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037d644; }
    r0 = (r3) & (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r1 = 0x0u;
    r2 = sp;
    if (!Z) { goto L_0037d614; }
    r12 = _cfg_rd32(r5);
    r1 = 0x1u;
    _cfg_wr32(sp, r12);
L_0037d614:;
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!C || Z) { goto L_0037d644; }
L_0037d61c:;
    r3 = _cfg_rd32((r5 + (r1 << 2u)));
    r0 = (r0) + (0x2u);
    _cfg_wr32((r2 + (r1 << 2u)), r3);
    r1 = (r1) + (0x1u);
    r3 = _cfg_rd32((r5 + (r1 << 2u)));
    _cfg_wr32((r2 + (r1 << 2u)), r3);
    r3 = _cfg_rd32((r4 + 0x20u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (C && !Z) { goto L_0037d61c; }
L_0037d644:;
    r0 = _cfg_rd32((r11 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32((r4 + 0x20u));
    r3 = _cfg_rd32(r0);
    r12 = _cfg_rd32((r3 + 0x10u));
    r3 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037d800; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x54u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x3cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!C || Z) { r0 = _cfg_rd32((r4 + 0x34u)); }
    if (!C || Z) { _cfg_wr32((r4 + 0x38u), r0); }
L_0037d698:;
    r1 = (r4) + (0x34u);
    r0 = _cfg_rd32((r4 + 0x54u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r6 = 0x0u;
    _cfg_wr8((r4 + 0x4cu), r6);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (r9);
    _cfg_wr32((r4 + 0x34u), r1);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    _cfg_wr32((r4 + 0x54u), r0);
    if (!C || Z) { goto L_0037d79c; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd8((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr8((r4 + 0x4du), r0); }
    if (Z) { goto L_0037d79c; }
    r0 = _cfg_rd32((r4 + 0x3cu));
    _cfg_wr32((r4 + 0x34u), r0);
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32((r4 + 0x44u));
    r2 = _cfg_rd32(r0);
    r12 = _cfg_rd32((r2 + 0x40u));
    r2 = 0x0u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037d788; }
    r3 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037d764; }
    r0 = (r3) & (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r1 = 0x0u;
    r2 = sp;
    if (!Z) { goto L_0037d734; }
    r12 = _cfg_rd32(r5);
    r1 = 0x1u;
    _cfg_wr32(sp, r12);
L_0037d734:;
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (!C || Z) { goto L_0037d764; }
L_0037d73c:;
    r12 = _cfg_rd32((r5 + (r1 << 2u)));
    r0 = (r0) + (0x2u);
    _cfg_wr32((r2 + (r1 << 2u)), r12);
    r1 = (r1) + (0x1u);
    r12 = _cfg_rd32((r5 + (r1 << 2u)));
    _cfg_wr32((r2 + (r1 << 2u)), r12);
    r3 = _cfg_rd32((r4 + 0x20u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (C && !Z) { goto L_0037d73c; }
L_0037d764:;
    r0 = _cfg_rd32((r11 + 0x4u));
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32((r4 + 0x20u));
    r3 = _cfg_rd32(r0);
    r12 = _cfg_rd32((r3 + 0x10u));
    r3 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037d800; }
L_0037d788:;
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = 0x1u;
    r1 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((r4 + 0x54u), r1);
    _cfg_wr8((r4 + 0x4cu), r0);
L_0037d79c:;
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037d7dc; }
    r0 = (r0) & (0x1u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { _cfg_wr32((r7 + 0x24u), r6); }
    r1 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C || Z) { goto L_0037d7dc; }
L_0037d7c0:;
    r1 = (r7) + ((r0 << 2u));
    r0 = (r0) + (0x2u);
    _cfg_wr32((r1 + 0x24u), r6);
    _cfg_wr32((r1 + 0x28u), r6);
    r1 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { goto L_0037d7c0; }
L_0037d7dc:;
    r0 = _cfg_rd32((sp + 0x38u));
    _cfg_wr32((r7 + 0x18u), r0);
    _cfg_wr32((r7 + 0x20u), r9);
    _cfg_wr32((r7 + 0x1cu), s[16]);
    _cfg_wr32((r7 + 0x48u), r8);
    _cfg_wr32((r7 + 0x44u), r10);
    r0 = _cfg_rd8((r4 + 0x4du));
    _cfg_wr8((r7 + 0x4cu), r0);
L_0037d7fc:;
    r0 = 0x1u;
L_0037d800:;
    sp = (sp) + (0x24u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x0012fdc4, 1152)
// 286 ARM instructions through unconditional pop; 8 trailing data bytes.
extern "C" u32 __h18_lift_0012fdc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0012fdc4");
extern "C" u32 __h18_lift_0012fdc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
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
    r4 = r0;
    sp = (sp) - (0x2cu);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r0 + 0x28u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012fe48; }
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x5u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x184u));
    r5 = r0;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0xcu;
    _cfg_wr8((r0 + 0x4u), r1);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r5 + 0x10u), r1);
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_002b5124(r0, r1, r2, r3);
    goto L_0012ff14;
L_0012fe48:;
    r0 = _cfg_rd8((r4 + 0x87u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012fe68; }
    r0 = _cfg_rd32((r4 + 0x90u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) - (0x1u); }
    if (!Z) { _cfg_wr32((r4 + 0x90u), r0); }
    if (Z) { goto L_0012fe8c; }
L_0012fe68:;
    r0 = _cfg_rd8((r4 + 0x86u));
    r8 = 0x1u;
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012feb0; }
    r0 = _cfg_rd8((r4 + 0x8au));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0012fedc; }
    goto L_0012feec;
L_0012fe8c:;
    r0 = _cfg_rd8((r4 + 0x8bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_0012fe68; }
    sp = (sp) + (0x2cu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    lr = _cfg_rd32(sp + 24u);
    sp += 28u;
    r1 = 0x0u;
    return __h18_call_002bdc08(r0, r1, r2, r3);
L_0012feb0:;
    r0 = _cfg_rd8((r4 + 0x85u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00130234; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x14u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x1u; }
    if (!Z) { _cfg_wr8((r4 + 0x8au), r8); }
    if (Z) { goto L_00130234; }
L_0012fedc:;
    r0 = _cfg_rd32((r4 + 0x94u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (0x1u); }
    if (!Z) { _cfg_wr32((r4 + 0x94u), r0); }
L_0012feec:;
    r0 = _cfg_rd8((r4 + 0x89u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012ff2c; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0xfu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012ff2c; }
L_0012ff14:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x10u));
    sp = (sp) + (0x2cu);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    lr = _cfg_rd32(sp + 24u);
    sp += 28u;
    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0012ff2c:;
    r0 = _cfg_rd8((r4 + 0x8bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012ff78; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0012ff4c; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0012ff88; }
    goto L_0012ff64;
L_0012ff4c:;
    r0 = _cfg_rd32((r4 + 0x80u));
    r1 = _cfg_rd32((r4 + 0x7cu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r0 = (r0) + (0x1u); }
    if (N != V) { _cfg_wr32((r4 + 0x80u), r0); }
    goto L_0012ff88;
L_0012ff64:;
    r0 = _cfg_rd32((r4 + 0x80u));
    r1 = _cfg_rd32((r4 + 0x7cu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { r0 = (r0) + (0x1u); }
    if (N != V) { _cfg_wr32((r4 + 0x80u), r0); }
L_0012ff78:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x2cu));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_0012ff88:;
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012ffa8; }
    r1 = _cfg_rd32(r0);
    r2 = r4;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x28u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_0012ffa8:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001300b0; }
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    _cfg_wr32(sp, s[1]);
    _cfg_wr32((sp + 0x4u), s[1]);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0xcu), s[0]);
    _cfg_wr32((sp + 0x10u), s[0]);
    _cfg_wr32((sp + 0x14u), s[0]);
    _cfg_wr32((sp + 0x18u), s[0]);
    _cfg_wr32((sp + 0x1cu), r7);
    _cfg_wr32((sp + 0x20u), r7);
    _cfg_wr32((sp + 0x24u), r7);
    r0 = _cfg_rd32((r4 + 0x94u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00130044; }
    r0 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r4 + 0x38u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x3cu));
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32((r4 + 0x40u));
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd32((r4 + 0x44u));
    _cfg_wr32((sp + 0x14u), r0);
    r0 = _cfg_rd32((r4 + 0x48u));
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd32((r4 + 0x4cu));
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd32((r4 + 0x50u));
    _cfg_wr32((sp + 0x20u), r0);
    r0 = _cfg_rd32((r4 + 0x54u));
    _cfg_wr32((sp + 0x24u), r0);
L_00130044:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x28u));
    r2 = _cfg_rd32((r4 + 0x9cu));
    r3 = _cfg_rd32(r0);
    r12 = _cfg_rd32((r3 + 0x8u));
    r3 = sp;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r4 + 0x30u), r0);
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r4 + 0x34u), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((r4 + 0x38u), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((r4 + 0x3cu), r0);
    r0 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((r4 + 0x40u), r0);
    r0 = _cfg_rd32((sp + 0x14u));
    _cfg_wr32((r4 + 0x44u), r0);
    r0 = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((r4 + 0x48u), r0);
    r0 = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r4 + 0x4cu), r0);
    r0 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((r4 + 0x50u), r0);
    r0 = _cfg_rd32((sp + 0x24u));
    _cfg_wr32((r4 + 0x54u), r0);
L_001300b0:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001300d4; }
    r1 = (r0) + (0x48u);
    r0 = _cfg_rd32((r0 + 0x50u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (r4) + (0x58u);
    _cfg_wr32((r4 + 0x60u), r0);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_001300d4:;
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x30u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x88u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00130100; }
    { u32 _a = (r4 + 0x6cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { _cfg_wr8((r4 + 0x88u), r7); }
    if (Z || (N != V)) { goto L_0012ff14; }
L_00130100:;
    /* nop/hint */
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r6 = r0;
    if (Z) { goto L_0013015c; }
    r1 = 0x6u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x184u));
    r5 = r0;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x5u;
    _cfg_wr8((r0 + 0x4u), r1);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r5 + 0x10u), r1);
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_002b5124(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x86u), r8);
    _cfg_wr8((r4 + 0x85u), r7);
L_0013015c:;
    r0 = _cfg_rd8((r4 + 0x8bu));
    r9 = 0x7u;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00130178; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_001301d4; }
    goto L_001301e0;
L_00130178:;
    { u32 _a = (r4 + 0x7cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_001301e0; }
    r1 = 0x6u;
    r0 = r6;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x184u));
    r5 = r0;
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr8((r0 + 0x4u), r9);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r5 + 0x10u), r1);
    r1 = r5;
    r0 = r6;
    _cfg_wr8((r5 + 0x14u), r8);
    r0 = __h18_call_002b5124(r0, r1, r2, r3);
    r0 = 0x2u;
    _cfg_wr8((r4 + 0x8bu), r0);
    goto L_001301e0;
L_001301d4:;
    { u32 _a = (r4 + 0x7cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { _cfg_wr8((r4 + 0x8bu), r7); }
L_001301e0:;
    r0 = _cfg_rd8((r4 + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00130234; }
    r1 = 0x6u;
    r0 = r6;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x184u));
    r5 = r0;
    _cfg_wr32((r0 + 0xcu), r1);
    _cfg_wr8((r0 + 0x4u), r9);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x20u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r5 + 0x10u), r1);
    r1 = r5;
    r0 = r6;
    _cfg_wr8((r5 + 0x14u), r7);
    r0 = __h18_call_002b5124(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x8cu), r7);
L_00130234:;
    sp = (sp) + (0x2cu);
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

// DECOMP_FUNC(0x002a7604, 1180)
// 288 ARM instructions through unconditional pop; 28 trailing data bytes.
extern "C" u32 __h18_lift_002a7604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7604");
extern "C" u32 __h18_lift_002a7604(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_002a4518(r0, r1, r2, r3);
    r3 = r0;
    r0 = (r0) + (0x18u);
    r4 = 0x1u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r7 = 0x0u;
    r1 = r4;
    r2 = (r2) - (r0);
    r12 = (r4) + (_cfg_asr32(r2, 2u));
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = (r4) + (_cfg_asr32(r2, 2u)); }
    if (Z || (N != V)) { goto L_002a765c; }
L_002a7640:;
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xcu), r7); }
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002a7640; }
L_002a765c:;
    r0 = _cfg_rd32((r3 + 0x18u));
    _cfg_wr32((r3 + 0x1cu), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_002a4508(r0, r1, r2, r3);
    r3 = r0;
    r0 = (r0) + (0x18u);
    r1 = 0x1u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r2 = (r2) - (r0);
    r12 = (r4) + (_cfg_asr32(r2, 2u));
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = (r4) + (_cfg_asr32(r2, 2u)); }
    if (Z || (N != V)) { goto L_002a76ac; }
L_002a7690:;
    r2 = _cfg_rd32(r0);
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x4u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r2 + 0xcu), r7); }
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { goto L_002a7690; }
L_002a76ac:;
    r0 = _cfg_rd32((r3 + 0x18u));
    _cfg_wr32((r3 + 0x1cu), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_00152790(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_002a44f8(r0, r1, r2, r3);
    r3 = _cfg_rd32((sp + 0x8u));
    r2 = 0x4dace0u;
    r1 = r0;
    r0 = r5;
    r4 = (r2) + ((r3 << 6u));
    r2 = r4;
    r0 = __h18_call_001568e4(r0, r1, r2, r3);
    r8 = 0x464aa4u;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd32((r8 + (r0 << 2u)));
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z) { r0 = sp; }
    if (!Z) { r0 = __h18_call_002a409c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = 0x464aacu;
    r6 = (r1) + ((r0 << 2u));
    r5 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a7744; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32(r6, r7);
L_002a7744:;
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd32((r8 + (r0 << 2u)));
    r0 = __h18_call_002b2520(r0, r1, r2, r3);
    r4 = 0x464a9cu;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd32((r4 + (r0 << 2u)));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((r4 + (r0 << 2u)), r7);
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_00152d64(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    r12 = 0x4d9880u;
    r3 = 0x4d9d88u;
    r4 = 0x0u;
    r5 = (r0) + ((r0 << 5u));
    r0 = (r5) + ((r0 << 7u));
    r2 = (r12) + (0xa10u);
    r1 = (r3) + (0xa10u);
    r7 = (r12) + ((r0 << 2u));
    r8 = (r3) + ((r0 << 2u));
    r9 = (r2) + ((r0 << 2u));
    r10 = (r1) + ((r0 << 2u));
L_002a77a8:;
    r0 = (r4) + ((r4 << 1u));
    r5 = (r0) + ((r4 << 4u));
    r0 = (r7) + ((r5 << 2u));
    r6 = (r0) + (0x4u);
    r11 = _cfg_rd32((r0 + 0x44u));
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r6) + (0x40u); }
    if (!Z) { _cfg_wr32(sp, r0); }
    if (Z) { goto L_002a77fc; }
    r0 = _cfg_rd32(r11);
    r1 = _cfg_rd32(r0);
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r11 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    r0 = 0x0u;
    _cfg_wr32(r1, r0);
L_002a77fc:;
    r0 = _cfg_rd32((r6 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = (r7) + ((r4 << 2u));
    r6 = _cfg_rd32((r0 + 0x264u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r11 = (r0) + (0x264u); }
    if (Z) { goto L_002a7848; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r11, r0);
L_002a7848:;
    r0 = (r8) + ((r5 << 2u));
    r6 = (r0) + (0x4u);
    r11 = _cfg_rd32((r0 + 0x44u));
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r6) + (0x40u); }
    if (!Z) { _cfg_wr32(sp, r0); }
    if (Z) { goto L_002a7894; }
    r0 = _cfg_rd32(r11);
    r1 = _cfg_rd32(r0);
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r11 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    r0 = 0x0u;
    _cfg_wr32(r1, r0);
L_002a7894:;
    r0 = _cfg_rd32((r6 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = (r8) + ((r4 << 2u));
    r6 = _cfg_rd32((r0 + 0x264u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r11 = (r0) + (0x264u); }
    if (Z) { goto L_002a78e0; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r11, r0);
L_002a78e0:;
    r0 = (r9) + ((r5 << 2u));
    r6 = (r0) + (0x4u);
    r11 = _cfg_rd32((r0 + 0x44u));
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r6) + (0x40u); }
    if (!Z) { _cfg_wr32(sp, r0); }
    if (Z) { goto L_002a792c; }
    r0 = _cfg_rd32(r11);
    r1 = _cfg_rd32(r0);
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r11 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    r0 = 0x0u;
    _cfg_wr32(r1, r0);
L_002a792c:;
    r0 = _cfg_rd32((r6 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = (r9) + ((r4 << 2u));
    r6 = _cfg_rd32((r0 + 0x264u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r11 = (r0) + (0x264u); }
    if (Z) { goto L_002a7978; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r11, r0);
L_002a7978:;
    r0 = (r10) + ((r5 << 2u));
    r5 = (r0) + (0x4u);
    r6 = _cfg_rd32((r0 + 0x44u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r11 = (r5) + (0x40u); }
    if (Z) { goto L_002a79bc; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r11, r0);
L_002a79bc:;
    r0 = _cfg_rd32((r5 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002c4360(r0, r1, r2, r3); }
    r0 = (r10) + ((r4 << 2u));
    r5 = _cfg_rd32((r0 + 0x264u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r0) + (0x264u); }
    if (Z) { goto L_002a7a08; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r6, r0);
L_002a7a08:;
    r0 = (r4) + (0x1u);
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002a77a8; }
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = 0x4daca0u;
    r4 = 0x0u;
    r8 = r4;
    r0 = (r0) + ((r0 << 2u));
    r6 = (r1) + ((r0 << 2u));
L_002a7a30:;
    r0 = (r6) + ((r4 << 2u));
    r5 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r0) + (0x4u); }
    if (Z) { goto L_002a7a6c; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32(r0);
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr32(r7, r8);
L_002a7a6c:;
    r0 = (r4) + (0x1u);
    r4 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_002a7a30; }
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

// DECOMP_FUNC(0x0012de80, 1184)
// 293 ARM instructions through unconditional pop; 12 trailing data bytes.
extern "C" u32 __h18_lift_0012de80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012de80");
extern "C" u32 __h18_lift_0012de80(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = 0x0u;
    r5 = r2; _cfg_logic_f(r5, N, Z);
    _cfg_wr32((sp + 0x4u), r0);
    if (Z) { r0 = 0x471c40u; }
    r3 = _cfg_rd32((r1 + 0xc8u));
    r8 = 0x0u;
    if (Z) { r5 = _cfg_rd32(r0); }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32((r0 + 0x18u));
    r0 = (r1) + (0xc8u);
    if (!Z) { r0 = (r0) + (r3); }
    if (Z) { r0 = r8; }
    { u32 _a = (r0 + (r2 << 2u)); u32 _wb = (r0 + (r2 << 2u)); r2 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r2) + (r0); }
    r0 = _cfg_rd32(r4);
    if (Z) { r6 = r8; }
    r2 = _cfg_rd32((r0 + 0x1cu));
    { u32 _a = (r1 + 0xc0u); u32 _wb = (r1 + 0xc0u); r0 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = 0x0u; }
    if (Z) { goto L_0012df08; }
    r0 = (r0) + ((r2 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r1) + (r0); }
    if (Z) { r7 = r8; }
L_0012df08:;
    r0 = (r7) + (0x284u);
    r1 = _cfg_rd32((r7 + 0x284u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r8; }
    _cfg_wr32((sp + 0x18u), r0);
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002acc58(r0, r1, r2, r3);
    { u32 _a = (r0 + 0x2cu); u32 _wb = (r0 + 0x2cu); r2 = _cfg_rd32(_a); r0 = _wb; }
    r1 = _cfg_rd32((r7 + 0x28cu));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r8; }
    { u32 _a = (r0 + (r1 << 2u)); u32 _wb = (r0 + (r1 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r1) + (r0); }
    r0 = _cfg_rd32(r6);
    if (Z) { r7 = r8; }
    (void)_cfg_sub_f(r0, 0x10000001u, N, Z, C, V);
    if (!Z) { goto L_0012e2ec; }
    r9 = r6;
    r1 = r7;
    r0 = r6;
    r0 = __h18_call_0013fc98(r0, r1, r2, r3);
    r6 = r0;
    r1 = r7;
    r0 = r9;
    r0 = __h18_call_0013fd0c(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r5);
    r10 = (r6) + (r1);
    r2 = 0x4u;
    r1 = r10;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    _cfg_wr32((sp + 0x8u), r0);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    r11 = r0;
    r0 = (r0) + (r10);
    _cfg_wr32((sp + 0xcu), r0);
    r2 = r7;
    r1 = r9;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0014dd64(r0, r1, r2, r3);
    r2 = r7;
    r1 = r9;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_0013fa8c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r10 = 0x3f800000u;
    _cfg_wr32((r0 + 0x60u), r11);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x64u), r6);
    r2 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r2 + 0x60u));
    r0 = (r1) + (r6);
    r1 = _cfg_rd32(sp);
    _cfg_wr32((r2 + 0x68u), r0);
    r0 = _cfg_rd32(r4);
    r6 = r9;
    r3 = (r6) + (0x3cu);
    r2 = r8;
    _cfg_wr32((r0 + 0x6cu), r1);
    r0 = _cfg_rd32(r4);
    _cfg_wr32((r0 + 0x80u), r5);
    r12 = _cfg_rd32(r4);
    r0 = (r12) + (0x2cu);
    _cfg_wr32(sp, r0);
    r1 = _cfg_rd32((r12 + 0x2cu));
    r0 = 0x80000007u;
    lr = (r12) + (0x30u);
    r1 = (r1) & ~(0x3u);
    _cfg_wr32((r12 + 0x2cu), r1);
    _cfg_wr32((r12 + 0x38u), r8);
    _cfg_wr32((r12 + 0x40u), r8);
    _cfg_wr32((r12 + 0x44u), r8);
    _cfg_wr32((r12 + 0x48u), r8);
    _cfg_wr32((r12 + 0x4cu), r8);
    _cfg_wr32((r12 + 0x50u), r8);
    _cfg_wr32((r12 + 0x54u), r8);
    _cfg_wr32((r12 + 0x58u), r8);
    _cfg_wr32((r12 + 0x30u), r0);
    r0 = 0xf02c0u;
    _cfg_wr32((r12 + 0x5cu), r8);
    r1 = (~(0x0u));
    _cfg_wr32((r12 + 0x34u), r0);
    r0 = 0x7f02c1u;
    r8 = r2;
    _cfg_wr32((r12 + 0x3cu), r0);
    r5 = _cfg_rd32((r6 + 0x3cu));
    r0 = 0x0u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r3) + (r5); }
    if (Z) { r3 = r2; }
    r5 = _cfg_rd32(r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r3) + (r5); }
    if (Z) { r3 = r2; }
    r5 = _cfg_rd32((r3 + 0x8u));
    _cfg_logic_f((r5) & (0x2u), N, Z);
    if (!Z) { r0 = r3; }
    if (!Z) { r1 = r2; }
L_0012e0ac:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012e0d8; }
    r5 = _cfg_rd32((r0 + 0x2cu));
    r3 = (r0) + (0x2cu);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r3) + (r5); }
    if (Z) { r3 = r2; }
    { u32 _a = (r3 + (r1 << 2u)); u32 _wb = (r3 + (r1 << 2u)); r5 = _cfg_rd32(_a); r3 = _wb; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0012e0f8; }
    goto L_0012e100;
L_0012e0d8:;
    r5 = _cfg_rd32((r6 + 0x3cu));
    r3 = (r6) + (0x3cu);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r3) + (r5); }
    if (Z) { r3 = r2; }
    { u32 _a = (r3 + (r8 << 2u)); u32 _wb = (r3 + (r8 << 2u)); r5 = _cfg_rd32(_a); r3 = _wb; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012e100; }
L_0012e0f8:;
    r5 = (r5) + (r3);
    goto L_0012e104;
L_0012e100:;
    r5 = r2;
L_0012e104:;
    r3 = _cfg_rd32((r5 + 0x4u));
    r9 = (r7) + (r3);
    r9 = _cfg_rd8s((r9 + 0x4cu));
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0012e280; }
    r9 = _cfg_rd32((r5 + 0x8u));
    r3 = (r3) & (0xffu);
    _cfg_logic_f((r9) & (0x1u), N, Z);
    if (!Z) { r9 = _cfg_rd8((r5 + 0x10u)); }
    if (Z) { r9 = _cfg_rd8((r5 + 0x28u)); }
    if (Z) { r5 = _cfg_rd32((r5 + 0x2cu)); }
    if (Z) { goto L_0012e1bc; }
    (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V);
    if (!C) { switch (r3) { case 0u: goto L_0012e164; case 1u: goto L_0012e16c; case 2u: goto L_0012e174; case 3u: goto L_0012e17c; case 4u: goto L_0012e184; case 5u: goto L_0012e18c; case 6u: goto L_0012e194; case 7u: goto L_0012e1a4; case 8u: goto L_0012e19c; default: break; } }
    goto L_0012e1ac;
L_0012e164:;
    r5 = 0x6u;
    goto L_0012e1b0;
L_0012e16c:;
    r5 = 0x5u;
    goto L_0012e1b0;
L_0012e174:;
    r5 = 0x4u;
    goto L_0012e1b0;
L_0012e17c:;
    r5 = 0x2u;
    goto L_0012e1b0;
L_0012e184:;
    r5 = 0xau;
    goto L_0012e1b0;
L_0012e18c:;
    r5 = 0x9u;
    goto L_0012e1b0;
L_0012e194:;
    r5 = 0x8u;
    goto L_0012e1b0;
L_0012e19c:;
    r5 = 0x7u;
    goto L_0012e1b0;
L_0012e1a4:;
    r5 = (~(0x1u));
    goto L_0012e1b0;
L_0012e1ac:;
    r5 = (~(0x0u));
L_0012e1b0:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N == V) { _cfg_wr32((lr + (r5 << 2u)), r10); }
    goto L_0012e240;
L_0012e1bc:;
    (void)_cfg_sub_f(r3, 0x9u, N, Z, C, V);
    if (!C) { switch (r3) { case 0u: goto L_0012e1ec; case 1u: goto L_0012e1f4; case 2u: goto L_0012e1fc; case 3u: goto L_0012e204; case 4u: goto L_0012e20c; case 5u: goto L_0012e214; case 6u: goto L_0012e21c; case 7u: goto L_0012e22c; case 8u: goto L_0012e224; default: break; } }
    goto L_0012e234;
L_0012e1ec:;
    r11 = 0x6u;
    goto L_0012e238;
L_0012e1f4:;
    r11 = 0x5u;
    goto L_0012e238;
L_0012e1fc:;
    r11 = 0x4u;
    goto L_0012e238;
L_0012e204:;
    r11 = 0x2u;
    goto L_0012e238;
L_0012e20c:;
    r11 = 0xau;
    goto L_0012e238;
L_0012e214:;
    r11 = 0x9u;
    goto L_0012e238;
L_0012e21c:;
    r11 = 0x8u;
    goto L_0012e238;
L_0012e224:;
    r11 = 0x7u;
    goto L_0012e238;
L_0012e22c:;
    r11 = (~(0x1u));
    goto L_0012e238;
L_0012e234:;
    r11 = (~(0x0u));
L_0012e238:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    if (N == V) { _cfg_wr32((lr + (r11 << 2u)), r5); }
L_0012e240:;
    (void)_cfg_sub_f(r9, 0x4u, N, Z, C, V);
    if (!Z) { goto L_0012e280; }
    (void)_cfg_sub_f(r3, 0x3u, N, Z, C, V);
    if (Z) { goto L_0012e25c; }
    (void)_cfg_sub_f(r3, 0x8u, N, Z, C, V);
    if (Z) { goto L_0012e270; }
    goto L_0012e280;
L_0012e25c:;
    r3 = _cfg_rd32((r12 + 0x2cu));
    r5 = (r3) | (0x1u);
    r3 = _cfg_rd32(sp);
    _cfg_wr32(r3, r5);
    goto L_0012e280;
L_0012e270:;
    r3 = _cfg_rd32((r12 + 0x2cu));
    r5 = (r3) | (0x2u);
    r3 = _cfg_rd32(sp);
    _cfg_wr32(r3, r5);
L_0012e280:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012e2a0; }
    r3 = _cfg_rd32((r0 + 0x28u));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { r1 = (~(0x0u)); }
    if (!Z && (N == V)) { goto L_0012e2e4; }
L_0012e2a0:;
    r3 = _cfg_rd32((r6 + 0x38u));
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r3, r8, N, Z, C, V);
    if (Z || (N != V)) { goto L_0012e2ec; }
    r5 = _cfg_rd32((r6 + 0x3cu));
    r3 = (r6) + (0x3cu);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r3) + (r5); }
    if (Z) { r3 = r2; }
    { u32 _a = (r3 + (r8 << 2u)); u32 _wb = (r3 + (r8 << 2u)); r5 = _cfg_rd32(_a); r3 = _wb; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r3) + (r5); }
    if (Z) { r3 = r2; }
    r5 = _cfg_rd32((r3 + 0x8u));
    _cfg_logic_f((r5) & (0x2u), N, Z);
    if (!Z) { r0 = r3; }
    if (!Z) { r1 = r2; }
L_0012e2e4:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (N == V) { goto L_0012e0ac; }
L_0012e2ec:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0012e30c; }
    r1 = _cfg_rd32(r4);
    r2 = r1;
    r1 = _cfg_rd32((r1 + 0x2cu));
    r1 = (r1) | (0x8u);
    _cfg_wr32((r2 + 0x2cu), r1);
L_0012e30c:;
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

extern "C" u32 __h18_call_002ad4c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ad4c0"); // 0x002ad4c0
extern "C" u32 __h18_call_0013afb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013afb8"); // 0x0013afb8
extern "C" u32 __h18_call_0013afc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013afc8"); // 0x0013afc8
extern "C" u32 __h18_call_002c57b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c57b4"); // 0x002c57b4
extern "C" u32 __h18_call_0013b19c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b19c"); // 0x0013b19c
extern "C" u32 __h18_call_002bc9c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bc9c8"); // 0x002bc9c8
extern "C" u32 __h18_call_0013b1fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b1fc"); // 0x0013b1fc
extern "C" u32 __h18_call_002c14a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c14a8"); // 0x002c14a8
extern "C" u32 __h18_call_002bb7a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb7a0"); // 0x002bb7a0
extern "C" u32 __h18_call_002c57a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c57a4"); // 0x002c57a4
extern "C" u32 __h18_call_002c14e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c14e4"); // 0x002c14e4
extern "C" u32 __h18_call_002c14b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c14b8"); // 0x002c14b8
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_0013b210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b210"); // 0x0013b210
extern "C" u32 __h18_call_00139cc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00139cc4"); // 0x00139cc4
extern "C" u32 __h18_call_0013b1cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b1cc"); // 0x0013b1cc
extern "C" u32 __h18_call_0013aff0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013aff0"); // 0x0013aff0
extern "C" u32 __h18_call_0013b000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b000"); // 0x0013b000
extern "C" u32 __h18_call_0013b46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b46c"); // 0x0013b46c
extern "C" u32 __h18_call_002c14f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c14f4"); // 0x002c14f4
extern "C" u32 __h18_call_0013b148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013b148"); // 0x0013b148
extern "C" u32 __h18_call_002b5820(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5820"); // 0x002b5820
extern "C" u32 __h18_call_002b5ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b5ae8"); // 0x002b5ae8
// DECOMP_FUNC(0x00129d08, 1200)
extern "C" u32 __h18_lift_00129d08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00129d08");
extern "C" u32 __h18_lift_00129d08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r5 = 0x1u;
    r0 = __h18_call_002ad4c0(r0, r1, r2, r3);
    r7 = r0;
    r0 = __h18_call_0013afb8(r0, r1, r2, r3);
    r4 = 0x44e3b0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129d40; }
    r1 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x70u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r0 = __h18_call_0013afc8(r0, r1, r2, r3);
L_00129d40:;
    /* nop/hint */
    r0 = __h18_call_002c57b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00129d68; }
    r1 = _cfg_rd32((r4 + 0x3cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x7cu)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    goto L_0012a1a0;
L_00129d68:;
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    r6 = 0x0u;
    if (Z) { goto L_00129db8; }
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    if (Z) { goto L_00129db8; }
    r0 = __h18_call_0013b19c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00129ff8; }
    r0 = __h18_call_0013b19c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_00129e3c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00129f08; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00129f9c; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_00129ecc; }
    goto L_00129fe4;
L_00129db8:;
    /* nop/hint */
    r0 = __h18_call_002bc9c8(r0, r1, r2, r3);
    r5 = r0;
    /* nop/hint */
    r0 = __h18_call_002ad4c0(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_0013b1fc(r0, r1, r2, r3);
    r3 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129dfc; }
    r0 = _cfg_rd32((r4 + 0x4cu));
    r2 = r7;
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129e34; }
L_00129dfc:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129e34; }
    r0 = __h18_call_002c14a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00129e34; }
    r0 = r7;
    r0 = __h18_call_002bb7a0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c14a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { r0 = __h18_call_002c14a8(r0, r1, r2, r3); }
L_00129e34:;
    r5 = r6;
    goto L_0012a1a0;
L_00129e3c:;
    /* nop/hint */
    r0 = __h18_call_002c57b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00129e94; }
    r0 = __h18_call_002c57a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00129eb8; }
    r1 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129e78; }
    r0 = _cfg_rd32((r4 + 0x60u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r5 = r0;
L_00129e78:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00129e94; }
    r0 = __h18_call_002bc9c8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (!Z) { goto L_00129eb8; }
L_00129e94:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129eb8; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_00129ebc; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_00129fe0; }
    goto L_00129fe4;
L_00129eb8:;
    r0 = 0x3u;
L_00129ebc:;
    r0 = __h18_call_002c14e4(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002c14b8(r0, r1, r2, r3);
    goto L_00129fe4;
L_00129ecc:;
    r0 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129fe4; }
    r0 = __h18_call_002c57b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00129fe4; }
    r0 = __h18_call_002c57a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00129fe4; }
    { u32 _a = (r4 + 0x24u); u32 _wb = (r4 + 0x24u); r1 = _cfg_rd32(_a); r4 = _wb; }
    r0 = _cfg_rd32((r4 + 0x40u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_00129fe4;
L_00129f08:;
    r0 = 0x4u;
    r0 = __h18_call_002c14e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129f48; }
    r0 = __h18_call_002c57b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00129f48; }
    r0 = __h18_call_002c57a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00129f48; }
    r1 = _cfg_rd32((r4 + 0x28u));
    r0 = _cfg_rd32((r4 + 0x68u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00129f48:;
    r5 = 0x4c644cu;
    r0 = r5;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r4 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129f7c; }
L_00129f60:;
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0xcu)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r4 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00129f60; }
L_00129f7c:;
    r0 = r5;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0013b210(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00129fe4;
L_00129f9c:;
    /* nop/hint */
    r0 = __h18_call_00139cc4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00129fdc; }
    r0 = __h18_call_002c57b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00129fdc; }
    r0 = __h18_call_002c57a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00129fdc; }
    { u32 _a = (r4 + 0x2cu); u32 _wb = (r4 + 0x2cu); r1 = _cfg_rd32(_a); r4 = _wb; }
    r0 = _cfg_rd32((r4 + 0x40u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_00129fdc:;
    r0 = 0x5u;
L_00129fe0:;
    r0 = __h18_call_002c14e4(r0, r1, r2, r3);
L_00129fe4:;
    /* nop/hint */
    r0 = __h18_call_0013b1cc(r0, r1, r2, r3);
    r5 = 0x0u;
    /* nop/hint */
    goto L_0012a1a0;
L_00129ff8:;
    /* nop/hint */
    r0 = __h18_call_0013aff0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0012a02c; }
    r1 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x74u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r0 = __h18_call_0013b000(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0012a1a0;
L_0012a02c:;
    r0 = (sp) + (0x10u);
    r1 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r2 = 0x42c000u;
    r5 = 0x1u;
    r3 = 0x1000u;
    r1 = (sp) + (0x1cu);
    r0 = (sp) + (0x14u);
    _cfg_wr32((sp + 0x10u), r6);
    r0 = __h18_call_0013b46c(r0, r1, r2, r3);
    r1 = 0x12a060u;
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002c14f4(r0, r1, r2, r3); }
    r0 = _cfg_rd32((sp + 0x1cu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0012a0d8; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_0012a08c; }
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_0012a154; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!Z) { goto L_0012a194; }
    goto L_0012a178;
L_0012a08c:;
    r0 = (sp) + (0x10u);
    r3 = 0x0u;
    { u32 _b = r0;
    r5 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r9 = _cfg_rd32(_b + 8u);
    }
    r2 = r3;
    r8 = 0x42c000u;
    r0 = 0x1u;
    r1 = r7;
    r0 = __h18_call_0013b148(r0, r1, r2, r3);
    r12 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012a0d0; }
    _cfg_wr32(sp, r5);
    r0 = _cfg_rd32((r4 + 0x54u));
    r3 = r9;
    r2 = r8;
    r1 = r7;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
L_0012a0d0:;
    r5 = r6;
    goto L_0012a194;
L_0012a0d8:;
    r0 = 0x42c000u;
    r1 = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((sp + 0x4u), r6);
    r3 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r1, 0x20u, N, Z, C, V);
    r7 = _cfg_rd32((sp + 0x14u));
    if (C) { r1 = _cfg_rd32(r0); }
    if (!C) { r1 = 0x0u; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r5 = r6;
    if (Z) { goto L_0012a110; }
    r0 = _cfg_rd32((r4 + 0x50u));
    r2 = (sp) + (0x4u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
L_0012a110:;
    r3 = 0x0u;
    r2 = r3;
    r1 = r7;
    r0 = 0x1u;
    r0 = __h18_call_0013b148(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x4u));
    { u32 _a = (r4 + 0x90u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = r7;
    _cfg_wr32(sp, r1);
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = 0x0u;
    r2 = r3;
    r1 = 0x3u;
    r0 = __h18_call_002b5820(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0012a194;
L_0012a154:;
    r1 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x58u)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r0 = 0x0u;
    r0 = __h18_call_002b5ae8(r0, r1, r2, r3);
    r5 = 0x0u;
    /* nop/hint */
    goto L_0012a194;
L_0012a178:;
    r0 = 0x1u;
    r0 = __h18_call_002b5ae8(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x5cu)); }
    if (!Z) { r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3); }
    r5 = 0x0u;
L_0012a194:;
    r0 = _cfg_rd32((sp + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { 
#if defined(__arm__)
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x23" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
#else
    r0 = _cfg_svc(0x23u, r0, r1, r2, r3);
#endif
 }
L_0012a1a0:;
    sp = (sp) + (0x24u);
    r0 = r5;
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


// DECOMP_FUNC(0x002063c4, 1200)
// 287 ARM instructions through unconditional pop; 52 trailing data bytes.
extern "C" u32 __h18_lift_002063c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002063c4");
extern "C" u32 __h18_lift_002063c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x434210u;
    r4 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_0020683c; }
    r0 = _cfg_rd32((r4 + 0x2e8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020682c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r7 = 0x0u;
    if (Z) { goto L_00206400; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00206434; }
    goto L_0020682c;
L_00206400:;
    r1 = _cfg_rd32((r4 + 0x2f8u));
    r0 = 0x18u;
    r0 = __h18_call_002a63f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020682c; }
    r0 = r4;
    r0 = __h18_call_0032c630(r0, r1, r2, r3);
    r1 = (r4) + (0x2e8u);
    r0 = 0x2u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    _cfg_wr8((r4 + 0x2f5u), r7);
    goto L_0020682c;
L_00206434:;
    r0 = _cfg_rd8((r4 + 0x2f5u));
    r8 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002064a4; }
    r0 = _cfg_rd32((r4 + 0x2f0u));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00206800; case 1u: goto L_00206800; case 2u: goto L_0020681c; case 3u: goto L_00206548; case 4u: goto L_00206674; case 5u: goto L_00206714; case 6u: goto L_0020681c; case 7u: goto L_0020681c; case 8u: goto L_00206728; case 9u: goto L_0020681c; case 10u: goto L_0020681c; case 11u: goto L_0020681c; case 12u: goto L_00206808; case 13u: goto L_0020681c; case 14u: goto L_0020681c; case 15u: goto L_0020681c; case 16u: goto L_00206808; case 17u: goto L_0020681c; case 18u: goto L_0020681c; case 19u: goto L_0020681c; default: break; } }
    goto L_0020682c;
L_002064a4:;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x20u);
    /* nop/hint */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0020682c; }
    r0 = (r4) + (0x20u);
    r0 = _cfg_rd16s((r0 + 0x5cu));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002064ec; }
    r0 = r4;
    r0 = __h18_call_00199700(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x2f5u), r8);
    /* nop/hint */
    goto L_0020682c;
L_002064ec:;
    r5 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0020682c; }
    r1 = _cfg_rd32((r5 + 0x2f8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00206538; }
    r0 = 0x18u;
    r0 = __h18_call_002aeb2c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r0 + 0x2f4u), r1); }
    r0 = 0x433158u;
    r2 = _cfg_rd32((r5 + 0x2f8u));
    r1 = 0x18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002a6410(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32((r5 + 0x2f8u), r0);
L_00206538:;
    r5 = (r5) + (0x2e8u);
    r0 = 0x3u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_0020682c;
L_00206548:;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0xacu);
    /* nop/hint */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r2 = 0x88888889u;
    r0 = _cfg_rd32((r4 + 0x2ecu));
    r1 = r0;
    { u64 _p = ((static_cast<u64>(r1) << 32) | static_cast<u64>(r7)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r0))); r7 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r2, (_cfg_asr32(r1, 5u)) >= 32u ? 31u : (_cfg_asr32(r1, 5u)));
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    r1 = (r1) - ((r1 << 4u));
    r0 = (r0) + ((r1 << 2u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (N == V) { goto L_002065a4; }
    r0 = (r4) + (0x2fcu);
    s[2] = 0x3ba3d70au;
    s[3] = 0x3c23d70au;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    goto L_00206648;
L_002065a4:;
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (N == V) { goto L_002065c0; }
    s[0] = _cfg_rd32((r4 + 0x300u));
    s[1] = 0x3ba3d70au;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x300u), s[0]);
    goto L_00206648;
L_002065c0:;
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (N == V) { goto L_002065e0; }
    s[2] = _cfg_rd32((r4 + 0x2fcu));
    s[0] = 0x3ba3d70au;
    s[1] = _cfg_rd32((r4 + 0x300u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    goto L_00206640;
L_002065e0:;
    (void)_cfg_sub_f(r0, 0x28u, N, Z, C, V);
    if (N == V) { goto L_00206608; }
    r0 = (r4) + (0x2fcu);
    s[0] = 0x3ba3d70au;
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x2fcu), s[1]);
L_00206600:;
    _cfg_wr32((r4 + 0x300u), s[0]);
    goto L_00206648;
L_00206608:;
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (N == V) { goto L_00206620; }
    s[0] = _cfg_rd32((r4 + 0x300u));
    s[1] = 0x3ba3d70au;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    goto L_00206600;
L_00206620:;
    (void)_cfg_sub_f(r0, 0x3cu, N, Z, C, V);
    if (N == V) { goto L_00206648; }
    s[2] = _cfg_rd32((r4 + 0x2fcu));
    s[0] = _cfg_rd32((r4 + 0x300u));
    s[3] = 0x3c23d70au;
    s[1] = 0x3ba3d70au;
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
L_00206640:;
    _cfg_wr32((r4 + 0x2fcu), s[2]);
    goto L_00206600;
L_00206648:;
    r0 = (r4) + (0x2fcu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002e0d2c(r0, r1, r2, r3);
    r0 = (r4) + (0x2fcu);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002e0d2c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0020682c;
L_00206674:;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r9 = 0x66666667u;
    r5 = 0x0u;
L_00206684:;
    r6 = (r4) + (r5);
    r0 = _cfg_rd8((r6 + 0x2dcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002066b4; }
    r0 = ((r5 << 3u)) - (r5);
    r1 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r1 << 2u));
    r0 = (r0) + (0xacu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r6 + 0x2dcu), r7); }
    goto L_00206704;
L_002066b4:;
    r0 = _cfg_rd32((r4 + 0x2ecu));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r9)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r2, (_cfg_asr32(r1, 2u)) >= 32u ? 31u : (_cfg_asr32(r1, 2u)));
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    r1 = (0x0u) - (r1);
    r1 = (r1) + ((r1 << 2u));
    r0 = _cfg_add_f(r0, (r1 << 1u), N, Z, C, V);
    if (!Z) { goto L_00206704; }
    r0 = 0x3u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00206704; }
    r0 = ((r5 << 3u)) - (r5);
    r1 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r1 << 2u));
    r0 = (r0) + (0xacu);
    r1 = 0x6u;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    _cfg_wr8((r6 + 0x2dcu), r8);
L_00206704:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00206684; }
    goto L_0020682c;
L_00206714:;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0x138u);
    /* nop/hint */
    goto L_00206828;
L_00206728:;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r2 = 0x88888889u;
    r0 = _cfg_rd32((r4 + 0x2ecu));
    r1 = r0;
    { u64 _p = ((static_cast<u64>(r1) << 32) | static_cast<u64>(r7)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r2)) * static_cast<s64>(static_cast<s32>(r0))); r7 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r2, (_cfg_asr32(r1, 7u)) >= 32u ? 31u : (_cfg_asr32(r1, 7u)));
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    r1 = (r1) - ((r1 << 4u));
    r0 = (r0) + ((r1 << 4u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N != V) { s[0] = 0x0u; }
    if (N != V) { goto L_002067e8; }
    (void)_cfg_sub_f(r0, 0x78u, N, Z, C, V);
    if (N == V) { goto L_002067a0; }
    r0 = (r0) - (0x64u);
    s[0] = r0;
    s[3] = 0x3c75c28fu;
    s[1] = 0x3e99999au;
    s[2] = _cfg_rd32((r4 + 0x304u));
    r2 = 0x4048f5c3u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    r0 = s[0];
    _cfg_wr32((r4 + 0x304u), s[0]);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_002067e8; }
L_00206798:;
    s[0] = 0x4048f5c3u;
    goto L_002067e8;
L_002067a0:;
    (void)_cfg_sub_f(r0, 0xdcu, N, Z, C, V);
    if (N != V) { goto L_00206798; }
    (void)_cfg_sub_f(r0, 0xf0u, N, Z, C, V);
    if (N == V) { s[0] = _cfg_rd32((r4 + 0x304u)); }
    if (N == V) { goto L_002067ec; }
    r0 = (r0) - (0xdcu);
    s[0] = r0;
    s[3] = 0x3c75c28fu;
    s[1] = 0x3e99999au;
    s[2] = _cfg_rd32((r4 + 0x304u));
    r2 = 0x40c8f5c3u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    r0 = s[0];
    _cfg_wr32((r4 + 0x304u), s[0]);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = 0x40c8f5c3u; }
L_002067e8:;
    _cfg_wr32((r4 + 0x304u), s[0]);
L_002067ec:;
    r0 = (r4) + (0x20u);
    _cfg_wr32((r0 + 0x30u), s[0]);
    /* nop/hint */
    /* nop/hint */
    goto L_0020682c;
L_00206800:;
    r0 = (r4) + (0x20u);
    goto L_00206828;
L_00206808:;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00206714;
L_0020681c:;
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = (r4) + (0xacu);
L_00206828:;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
L_0020682c:;
    r0 = _cfg_rd32((r4 + 0x2ecu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x2ecu), r0);
    r0 = 0x0u;
L_0020683c:;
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

// DECOMP_FUNC(0x00330cfc, 1208)
// 290 ARM instructions through unconditional pop; 48 trailing data bytes.
extern "C" u32 __h18_lift_00330cfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00330cfc");
extern "C" u32 __h18_lift_00330cfc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x43dd90u;
    r4 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033117c; }
    r9 = 0x44ea00u;
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    r5 = _cfg_rd32(r9);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
    r7 = 0x0u;
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    r2 = _cfg_rd32((r2 + 0x8u));
    r3 = (r5) + ((r1 << 2u));
    _cfg_wr32(r5, r1);
    _cfg_wr32((r3 + 0x8u), r0);
    r1 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_00330d78; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_00330d78:;
    r0 = _cfg_rd32(r6);
    r8 = 0x0u;
    r0 = _cfg_rd16((r0 + 0x1eu));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r8 = 0x28fu; }
    if (Z) { goto L_00330da0; }
    r1 = 0x311u;
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (Z) { r8 = r1; }
L_00330da0:;
    r0 = _cfg_rd8((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00330eb4; }
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z || (N != V)) { r0 = _cfg_rd32((r4 + 0x8u)); }
    if (Z || (N != V)) { (void)_cfg_sub_f(r0, r8, N, Z, C, V); }
    if (N != V) { goto L_00330eb4; }
    r5 = _cfg_rd32(r9);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = _cfg_rd32(r5);
    r1 = (r5) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_00330e08; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_00330e08:;
    r0 = 0x5bu;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = 0x0u;
    r2 = 0x204u;
    r1 = 0x24u;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r5 = _cfg_rd32(r9);
    r2 = 0x0u;
    r1 = 0x7u;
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
    if (Z) { goto L_00330e70; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_00330e70:;
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0xccu);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = 0x60u;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = 0x205u;
    r3 = 0x0u;
    r1 = 0x24u;
    r0 = 0x2u;
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = 0x3f800000u;
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00330eb4:;
    r0 = (r4) + (0x2c8u);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r4) + (0x2c8u);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r5 = r0;
    r10 = 0x65u;
    r3 = r6;
    r2 = 0x1u;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r2 = 0x206u;
    r3 = r6;
    r1 = 0x24u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r10);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0x1eu));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r6 = 0x403404u; }
    if (Z) { goto L_00330f28; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r6 = 0x403414u; }
    if (Z) { goto L_00330f28; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r6 = 0x403424u; }
L_00330f28:;
    r5 = 0x0u;
L_00330f2c:;
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00330f54; }
    if (!Z && (N == V)) { goto L_00330f9c; }
    r1 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd16(r1);
    r2 = (r2) - (0x5u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_00330f70; }
L_00330f54:;
    r2 = 0x0u;
    r1 = r2;
    r0 = r5;
    r0 = __h18_call_00240eb8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00330fac;
L_00330f70:;
    r1 = _cfg_rd16((r1 + 0x2u));
    r1 = (r1) + (0x5u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_00330f9c; }
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_00240eb8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00330fac;
L_00330f9c:;
    r2 = 0x1u;
    r1 = 0x0u;
    r0 = r5;
    r0 = __h18_call_00240eb8(r0, r1, r2, r3);
L_00330fac:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_00330f2c; }
    r0 = (r4) + (0x840u);
    r0 = __h18_call_0029a504(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r6 = 0x66666667u;
    r5 = 0x79u;
    r10 = (r5) + (0x1a4u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    r11 = (r10) | (_cfg_asr32(r5, 2u));
    if (N == V) { goto L_0033101c; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0xf8u);
    r6 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = r4;
    r2 = r10;
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00331120;
L_0033101c:;
    /* nop/hint */
    if (Z || (N != V)) { goto L_00331098; }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x184u);
    r10 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r8 = r0;
    r0 = r10;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x20u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00331074; }
    r0 = _cfg_rd32((r4 + 0x8u));
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r6)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r1, 3u);
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    r1 = (0x0u) - (r1);
    r1 = (r1) + ((r1 << 2u));
    r0 = (r0) + ((r1 << 2u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z || (N != V)) { goto L_00331120; }
    goto L_003310d0;
L_00331074:;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r2 = 0x21eu;
    r3 = r8;
    r1 = 0x24u;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00331120;
L_00331098:;
    r0 = _cfg_rd8((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003310f8; }
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003310f8; }
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r6)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r1, 3u);
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    r1 = (0x0u) - (r1);
    r1 = (r1) + ((r1 << 2u));
    r0 = (r0) + ((r1 << 2u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z || (N != V)) { goto L_00331120; }
L_003310d0:;
    r3 = 0x0u;
    r2 = r11;
    r1 = 0x24u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00331120;
L_003310f8:;
    r3 = 0x0u;
    r2 = r10;
    r1 = 0x24u;
    r0 = 0x2u;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x78u));
    r0 = 0x220u;
    r0 = __h18_call_002cf768(r0, r1, r2, r3);
L_00331120:;
    r0 = _cfg_rd32(r9);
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
    if (Z) { goto L_00331164; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_00331164:;
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r9);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = 0x0u;
L_0033117c:;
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
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}
