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

extern "C" u32 __h18_call_00379da4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379da4"); // 0x00379da4
extern "C" u32 __h18_call_002347b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002347b8"); // 0x002347b8
extern "C" u32 __h18_call_003df470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003df470"); // 0x003df470
extern "C" u32 __h18_call_003542e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003542e8"); // 0x003542e8
extern "C" u32 __h18_call_003df544(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003df544"); // 0x003df544
extern "C" u32 __h18_call_003dfb10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dfb10"); // 0x003dfb10
extern "C" u32 __h18_call_00353c84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00353c84"); // 0x00353c84
extern "C" u32 __h18_call_003d618c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d618c"); // 0x003d618c
extern "C" u32 __h18_call_00377968(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00377968"); // 0x00377968
extern "C" u32 __h18_call_00377a28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00377a28"); // 0x00377a28
extern "C" u32 __h18_call_00377a8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00377a8c"); // 0x00377a8c
extern "C" u32 __h18_call_00377924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00377924"); // 0x00377924
extern "C" u32 __h18_call_00355f78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00355f78"); // 0x00355f78
extern "C" u32 __h18_call_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0"); // 0x002b93f0
extern "C" u32 __h18_call_002a4df0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a4df0"); // 0x002a4df0
extern "C" u32 __h18_call_0023a2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_0023a2b0"); // 0x0023a2b0
extern "C" u32 __h18_call_0035a2c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a2c4"); // 0x0035a2c4
extern "C" u32 __h18_call_00239d2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239d2c"); // 0x00239d2c
extern "C" u32 __h18_call_00239c78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00239c78"); // 0x00239c78


extern "C" u32 __h18_call_00231f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231f58"); // 0x00231f58
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c


extern "C" u32 __h18_call_002a89cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a89cc"); // 0x002a89cc
extern "C" u32 __h18_call_002a8a58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a8a58"); // 0x002a8a58
extern "C" u32 __h18_call_002ad5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ad5a0"); // 0x002ad5a0
extern "C" u32 __h18_call_0038149c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038149c"); // 0x0038149c


extern "C" u32 __h18_call_00239fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00239fac"); // 0x00239fac
extern "C" u32 __h18_call_0023a068(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a068"); // 0x0023a068
extern "C" u32 __h18_call_0023a11c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a11c"); // 0x0023a11c
extern "C" u32 __h18_call_0023a270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a270"); // 0x0023a270
extern "C" u32 __h18_call_002b5f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5f84"); // 0x002b5f84
extern "C" u32 __h18_call_002bab5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bab5c"); // 0x002bab5c
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002c57a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c57a4"); // 0x002c57a4
extern "C" u32 __h18_call_002c57b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c57b4"); // 0x002c57b4


extern "C" u32 __h18_call_00262b60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00262b60"); // 0x00262b60
extern "C" u32 __h18_call_002b45f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b45f8"); // 0x002b45f8
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4


extern "C" u32 __h18_call_0025c0f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0025c0f0"); // 0x0025c0f0
extern "C" u32 __h18_call_0028c880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c880"); // 0x0028c880
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8


extern "C" u32 __h18_call_00123858(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00123858"); // 0x00123858
extern "C" u32 __h18_call_0012fbf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012fbf4"); // 0x0012fbf4
extern "C" u32 __h18_call_00226690(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00226690"); // 0x00226690
extern "C" u32 __h18_call_0022add0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022add0"); // 0x0022add0
extern "C" u32 __h18_call_00237a94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00237a94"); // 0x00237a94
extern "C" u32 __h18_call_00250aac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00250aac"); // 0x00250aac
extern "C" u32 __h18_call_0027dc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dc58"); // 0x0027dc58
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_0027dd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dd20"); // 0x0027dd20
extern "C" u32 __h18_call_0027e964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e964"); // 0x0027e964
extern "C" u32 __h18_call_00288424(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00288424"); // 0x00288424
extern "C" u32 __h18_call_00293ca8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293ca8"); // 0x00293ca8
extern "C" u32 __h18_call_002a1578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a1578"); // 0x002a1578
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002ba9d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ba9d8"); // 0x002ba9d8
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bb09c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb09c"); // 0x002bb09c
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_00353b9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00353b9c"); // 0x00353b9c
extern "C" u32 __h18_call_003df5a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003df5a8"); // 0x003df5a8
extern "C" u32 __h18_call_003df5e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003df5e0"); // 0x003df5e0
extern "C" u32 __h18_call_003df6a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003df6a4"); // 0x003df6a4
extern "C" u32 __h18_call_003e00cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e00cc"); // 0x003e00cc
extern "C" u32 __h18_call_003e0368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e0368"); // 0x003e0368


extern "C" u32 __h18_call_00227414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227414"); // 0x00227414
extern "C" u32 __h18_call_0022b818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022b818"); // 0x0022b818
extern "C" u32 __h18_call_0022ba54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022ba54"); // 0x0022ba54
extern "C" u32 __h18_call_00231d4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231d4c"); // 0x00231d4c
extern "C" u32 __h18_call_00231f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231f58"); // 0x00231f58
extern "C" u32 __h18_call_00231f6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231f6c"); // 0x00231f6c
extern "C" u32 __h18_call_002327ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002327ec"); // 0x002327ec
extern "C" u32 __h18_call_002358dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002358dc"); // 0x002358dc
extern "C" u32 __h18_call_00249fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EftLoadFile_func_00249fac"); // 0x00249fac
extern "C" u32 __h18_call_0024a80c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024a80c"); // 0x0024a80c
extern "C" u32 __h18_call_0024c500(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024c500"); // 0x0024c500
extern "C" u32 __h18_call_0026fbd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fbd0"); // 0x0026fbd0
extern "C" u32 __h18_call_0026fc24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026fc24"); // 0x0026fc24
extern "C" u32 __h18_call_00276488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276488"); // 0x00276488
extern "C" u32 __h18_call_00287afc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287afc"); // 0x00287afc
extern "C" u32 __h18_call_00290694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00290694"); // 0x00290694
extern "C" u32 __h18_call_00297128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00297128"); // 0x00297128
extern "C" u32 __h18_call_0029c650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c650"); // 0x0029c650
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4"); // 0x002aa7f4
extern "C" u32 __h18_call_002b45f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b45f8"); // 0x002b45f8
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c1de4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c1de4"); // 0x002c1de4
extern "C" u32 __h18_call_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2b1c"); // 0x002c2b1c
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_00360e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360e7c"); // 0x00360e7c
extern "C" u32 __h18_call_003bb58c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bb58c"); // 0x003bb58c


extern "C" u32 __h18_call_00235f4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235f4c"); // 0x00235f4c
extern "C" u32 __h18_call_00249fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EftLoadFile_func_00249fac"); // 0x00249fac
extern "C" u32 __h18_call_0024a80c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024a80c"); // 0x0024a80c
extern "C" u32 __h18_call_00282600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282600"); // 0x00282600
extern "C" u32 __h18_call_0029bddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029bddc"); // 0x0029bddc
extern "C" u32 __h18_call_002a89cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a89cc"); // 0x002a89cc
extern "C" u32 __h18_call_002a8a58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a8a58"); // 0x002a8a58
extern "C" u32 __h18_call_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4"); // 0x002aa7f4
extern "C" u32 __h18_call_002b45f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b45f8"); // 0x002b45f8
extern "C" u32 __h18_call_002b67c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b67c0"); // 0x002b67c0
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_00377860(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00377860"); // 0x00377860
extern "C" u32 __h18_call_0038a364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038a364"); // 0x0038a364


extern "C" u32 __h18_call_00157348(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00157348"); // 0x00157348
extern "C" u32 __h18_call_0015736c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015736c"); // 0x0015736c
extern "C" u32 __h18_call_001573b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001573b0"); // 0x001573b0
extern "C" u32 __h18_call_001573d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001573d4"); // 0x001573d4
extern "C" u32 __h18_call_0015743c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015743c"); // 0x0015743c
extern "C" u32 __h18_call_00157528(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00157528"); // 0x00157528
extern "C" u32 __h18_call_0015754c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015754c"); // 0x0015754c
extern "C" u32 __h18_call_00157588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00157588"); // 0x00157588
extern "C" u32 __h18_call_00249fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("EftLoadFile_func_00249fac"); // 0x00249fac
extern "C" u32 __h18_call_0024a80c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024a80c"); // 0x0024a80c
extern "C" u32 __h18_call_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4"); // 0x002aa7f4
extern "C" u32 __h18_call_002ad5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ad5a0"); // 0x002ad5a0
extern "C" u32 __h18_call_002b45f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b45f8"); // 0x002b45f8
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000"); // 0x002c0000
extern "C" u32 __h18_call_002c00d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c00d4"); // 0x002c00d4
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_0037fd88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037fd88"); // 0x0037fd88
extern "C" u32 __h18_call_003e7430(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e7430"); // 0x003e7430



extern "C" u32 __h18_call_00150b50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00150b50"); // 0x00150b50
extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_001db340(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdCec_func_001db340"); // 0x001db340
extern "C" u32 __h18_call_001db440(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001db440"); // 0x001db440
extern "C" u32 __h18_call_001db4b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001db4b0"); // 0x001db4b0
extern "C" u32 __h18_call_001e2878(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001e2878"); // 0x001e2878
extern "C" u32 __h18_call_001ff814(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ff814"); // 0x001ff814
extern "C" u32 __h18_call_002200f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002200f8"); // 0x002200f8
extern "C" u32 __h18_call_0022788c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022788c"); // 0x0022788c
extern "C" u32 __h18_call_002298e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002298e8"); // 0x002298e8
extern "C" u32 __h18_call_00229a34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00229a34"); // 0x00229a34
extern "C" u32 __h18_call_0022a4ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022a4ec"); // 0x0022a4ec
extern "C" u32 __h18_call_0022a53c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a53c"); // 0x0022a53c
extern "C" u32 __h18_call_0022a594(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0022a594"); // 0x0022a594
extern "C" u32 __h18_call_0022af18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022af18"); // 0x0022af18
extern "C" u32 __h18_call_0022b130(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022b130"); // 0x0022b130
extern "C" u32 __h18_call_0022b1f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022b1f8"); // 0x0022b1f8
extern "C" u32 __h18_call_0022b2e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022b2e0"); // 0x0022b2e0
extern "C" u32 __h18_call_0022b818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022b818"); // 0x0022b818
extern "C" u32 __h18_call_0022b90c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022b90c"); // 0x0022b90c
extern "C" u32 __h18_call_0022cc38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022cc38"); // 0x0022cc38
extern "C" u32 __h18_call_0022d944(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022d944"); // 0x0022d944
extern "C" u32 __h18_call_00230e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00230e54"); // 0x00230e54
extern "C" u32 __h18_call_002315b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002315b4"); // 0x002315b4
extern "C" u32 __h18_call_002315c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002315c8"); // 0x002315c8
extern "C" u32 __h18_call_00231b38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231b38"); // 0x00231b38
extern "C" u32 __h18_call_00231b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231b54"); // 0x00231b54
extern "C" u32 __h18_call_00231d4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231d4c"); // 0x00231d4c
extern "C" u32 __h18_call_00231d60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00231d60"); // 0x00231d60
extern "C" u32 __h18_call_00231f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231f58"); // 0x00231f58
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_002335c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002335c0"); // 0x002335c0
extern "C" u32 __h18_call_00235a4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235a4c"); // 0x00235a4c
extern "C" u32 __h18_call_0023ec74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023ec74"); // 0x0023ec74
extern "C" u32 __h18_call_0023f440(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023f440"); // 0x0023f440
extern "C" u32 __h18_call_00240e8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00240e8c"); // 0x00240e8c
extern "C" u32 __h18_call_002467b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002467b0"); // 0x002467b0
extern "C" u32 __h18_call_00249c70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00249c70"); // 0x00249c70
extern "C" u32 __h18_call_00249f34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Shake_func_00249f34"); // 0x00249f34
extern "C" u32 __h18_call_0024a964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0024a964"); // 0x0024a964
extern "C" u32 __h18_call_0024df00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0024df00"); // 0x0024df00
extern "C" u32 __h18_call_00252520(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00252520"); // 0x00252520
extern "C" u32 __h18_call_00256464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00256464"); // 0x00256464
extern "C" u32 __h18_call_0025c294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0025c294"); // 0x0025c294
extern "C" u32 __h18_call_0025c524(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025c524"); // 0x0025c524
extern "C" u32 __h18_call_0025c550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdListBox_func_0025c550"); // 0x0025c550
extern "C" u32 __h18_call_0025c7c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025c7c4"); // 0x0025c7c4
extern "C" u32 __h18_call_00262b40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00262b40"); // 0x00262b40
extern "C" u32 __h18_call_0026330c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026330c"); // 0x0026330c
extern "C" u32 __h18_call_00263720(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00263720"); // 0x00263720
extern "C" u32 __h18_call_002637b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002637b4"); // 0x002637b4
extern "C" u32 __h18_call_0026394c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_IsActive"); // 0x0026394c
extern "C" u32 __h18_call_00263e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00263e48"); // 0x00263e48
extern "C" u32 __h18_call_00273bdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273bdc"); // 0x00273bdc
extern "C" u32 __h18_call_00273bfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273bfc"); // 0x00273bfc
extern "C" u32 __h18_call_00276488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276488"); // 0x00276488
extern "C" u32 __h18_call_00276c24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276c24"); // 0x00276c24
extern "C" u32 __h18_call_0027dc18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dc18"); // 0x0027dc18
extern "C" u32 __h18_call_0027e92c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e92c"); // 0x0027e92c
extern "C" u32 __h18_call_00282d98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282d98"); // 0x00282d98
extern "C" u32 __h18_call_00287d54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00287d54"); // 0x00287d54
extern "C" u32 __h18_call_00288424(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00288424"); // 0x00288424
extern "C" u32 __h18_call_00289770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289770"); // 0x00289770
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_0028d908(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028d908"); // 0x0028d908
extern "C" u32 __h18_call_0028f758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028f758"); // 0x0028f758
extern "C" u32 __h18_call_00291018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291018"); // 0x00291018
extern "C" u32 __h18_call_00291a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a08"); // 0x00291a08
extern "C" u32 __h18_call_00292c7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00292c7c"); // 0x00292c7c
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_00298fec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00298fec"); // 0x00298fec
extern "C" u32 __h18_call_0029bdb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bdb4"); // 0x0029bdb4
extern "C" u32 __h18_call_0029bddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029bddc"); // 0x0029bddc
extern "C" u32 __h18_call_0029c56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c56c"); // 0x0029c56c
extern "C" u32 __h18_call_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c660"); // 0x0029c660
extern "C" u32 __h18_call_0029ebc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0029ebc4"); // 0x0029ebc4
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a06dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a06dc"); // 0x002a06dc
extern "C" u32 __h18_call_002a0c54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a0c54"); // 0x002a0c54
extern "C" u32 __h18_call_002a49d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a49d0"); // 0x002a49d0
extern "C" u32 __h18_call_002a5058(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a5058"); // 0x002a5058
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a7604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7604"); // 0x002a7604
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002a7d80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7d80"); // 0x002a7d80
extern "C" u32 __h18_call_002a88dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a88dc"); // 0x002a88dc
extern "C" u32 __h18_call_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4"); // 0x002aa7f4
extern "C" u32 __h18_call_002ad5a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002ad5a0"); // 0x002ad5a0
extern "C" u32 __h18_call_002ae074(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae074"); // 0x002ae074
extern "C" u32 __h18_call_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae16c"); // 0x002ae16c
extern "C" u32 __h18_call_002af854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002af854"); // 0x002af854
extern "C" u32 __h18_call_002b2ccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2ccc"); // 0x002b2ccc
extern "C" u32 __h18_call_002b45f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b45f8"); // 0x002b45f8
extern "C" u32 __h18_call_002b50c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b50c8"); // 0x002b50c8
extern "C" u32 __h18_call_002b67e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b67e0"); // 0x002b67e0
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c"); // 0x002bd25c
extern "C" u32 __h18_call_002bd3ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd3ec"); // 0x002bd3ec
extern "C" u32 __h18_call_002bd688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd688"); // 0x002bd688
extern "C" u32 __h18_call_002bd9ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd9ec"); // 0x002bd9ec
extern "C" u32 __h18_call_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bdac0"); // 0x002bdac0
extern "C" u32 __h18_call_002be744(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002be744"); // 0x002be744
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002be7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be7fc"); // 0x002be7fc
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bef88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bef88"); // 0x002bef88
extern "C" u32 __h18_call_002befdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002befdc"); // 0x002befdc
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6c8"); // 0x002bf6c8
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bffbc"); // 0x002bffbc
extern "C" u32 __h18_call_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0128"); // 0x002c0128
extern "C" u32 __h18_call_002c01b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c01b0"); // 0x002c01b0
extern "C" u32 __h18_call_002c0b1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0b1c"); // 0x002c0b1c
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c1740(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c1740"); // 0x002c1740
extern "C" u32 __h18_call_002c1774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1774"); // 0x002c1774
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c1ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1ffc"); // 0x002c1ffc
extern "C" u32 __h18_call_002c20a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c20a8"); // 0x002c20a8
extern "C" u32 __h18_call_002c2210(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2210"); // 0x002c2210
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c31d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31d8"); // 0x002c31d8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_002c3b48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b48"); // 0x002c3b48
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5218"); // 0x002c5218
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_002c5f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f58"); // 0x002c5f58
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002d595c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdGxRenderSystem_func_002d595c"); // 0x002d595c
extern "C" u32 __h18_call_003399ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003399ec"); // 0x003399ec
extern "C" u32 __h18_call_00340a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00340a08"); // 0x00340a08
extern "C" u32 __h18_call_0034b22c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034b22c"); // 0x0034b22c
extern "C" u32 __h18_call_00357a28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00357a28"); // 0x00357a28
extern "C" u32 __h18_call_0035a01c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035a01c"); // 0x0035a01c
extern "C" u32 __h18_call_0035a09c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0035a09c"); // 0x0035a09c
extern "C" u32 __h18_call_0036ee9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0036ee9c"); // 0x0036ee9c
extern "C" u32 __h18_call_003797c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003797c0"); // 0x003797c0
extern "C" u32 __h18_call_00379b14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379b14"); // 0x00379b14
extern "C" u32 __h18_call_00379e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379e08"); // 0x00379e08
extern "C" u32 __h18_call_00379e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379e28"); // 0x00379e28
extern "C" u32 __h18_call_00379ea0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379ea0"); // 0x00379ea0
extern "C" u32 __h18_call_0037a26c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037a26c"); // 0x0037a26c
extern "C" u32 __h18_call_0037a2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037a2f4"); // 0x0037a2f4
extern "C" u32 __h18_call_0037b384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b384"); // 0x0037b384
extern "C" u32 __h18_call_0037c15c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037c15c"); // 0x0037c15c
extern "C" u32 __h18_call_0037fce8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037fce8"); // 0x0037fce8
extern "C" u32 __h18_call_0037ffec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037ffec"); // 0x0037ffec
extern "C" u32 __h18_call_00380654(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00380654"); // 0x00380654
extern "C" u32 __h18_call_0038069c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038069c"); // 0x0038069c
extern "C" u32 __h18_call_003807a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003807a4"); // 0x003807a4
extern "C" u32 __h18_call_003808b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003808b0"); // 0x003808b0
extern "C" u32 __h18_call_00395828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00395828"); // 0x00395828
extern "C" u32 __h18_call_0039b864(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0039b864"); // 0x0039b864
extern "C" u32 __h18_call_0039c618(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0039c618"); // 0x0039c618
extern "C" u32 __h18_call_0039d758(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039d758"); // 0x0039d758
extern "C" u32 __h18_call_003aa264(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003aa264"); // 0x003aa264
extern "C" u32 __h18_call_003aea58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aea58"); // 0x003aea58
extern "C" u32 __h18_call_003af1a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003af1a8"); // 0x003af1a8
extern "C" u32 __h18_call_003b84e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003b84e4"); // 0x003b84e4
extern "C" u32 __h18_call_003b8d2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003b8d2c"); // 0x003b8d2c
extern "C" u32 __h18_call_003bc204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003bc204"); // 0x003bc204
extern "C" u32 __h18_call_003bc35c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bc35c"); // 0x003bc35c
extern "C" u32 __h18_call_003bc3c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bc3c0"); // 0x003bc3c0
extern "C" u32 __h18_call_003bc470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bc470"); // 0x003bc470
extern "C" u32 __h18_call_003c3034(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003c3034"); // 0x003c3034
extern "C" u32 __h18_call_003c303c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003c303c"); // 0x003c303c
extern "C" u32 __h18_call_003d8704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003d8704"); // 0x003d8704
extern "C" u32 __h18_call_003e62f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e62f0"); // 0x003e62f0
extern "C" u32 __h18_call_003e6560(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e6560"); // 0x003e6560
extern "C" u32 __h18_call_003e66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e66ec"); // 0x003e66ec


// Batch 36 B: exact ARM encodings with terminal returns and at most 64 bytes of bounded trailing data.

// DECOMP_FUNC(0x003772d4, 56)
extern "C" u32 __h18_lift_003772d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003772d4");
extern "C" u32 __h18_lift_003772d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x4215b8u;
    s[0] = 0x3f490fdbu;
    s[1] = 0x3f060a92u;
    _cfg_wr32(r0, r1);
    s[2] = 0x40060a92u;
    s[3] = 0x0u;
    r1 = (r0) + (0x4u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e1050, 60)
extern "C" u32 __h18_lift_003e1050(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e1050");
extern "C" u32 __h18_lift_003e1050(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = _cfg_rd32((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xd820ebf8u; }
    if (Z) { goto L_003e107c; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { r0 = 0xe0e0ebf6u; }
    if (Z) { goto L_003e107c; }
    (void)_cfg_sub_f(r3, 0x10u, N, Z, C, V);
    if (C && !Z) { r0 = 0xe0e0ebecu; }
    if (!C || Z) { r0 = 0x0u; }
L_003e107c:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00379da4, 72)
extern "C" u32 __h18_lift_00379da4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379da4");
extern "C" u32 __h18_lift_00379da4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x41479cu;
    s[1] = 0x477fff00u;
    r2 = 0x7fu;
    r1 = _cfg_rd32((r1 + 0x1fcu));
    _cfg_wr32((r0 + 0x10u), r1);
    r1 = 0x0u;
    _cfg_wr16((r0 + 0x14u), r1);
    _cfg_wr32((r0 + 0x8u), s[1]);
    _cfg_wr8((r0 + 0x18u), r2);
    _cfg_wr32((r0 + 0xcu), s[1]);
    s[1] = 0x41200000u;
    _cfg_wr8(r0, r1);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x4u), s[0]);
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

// DECOMP_FUNC(0x0034cc48, 120)
extern "C" u32 __h18_lift_0034cc48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034cc48");
extern "C" u32 __h18_lift_0034cc48(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x48u);
    _cfg_wr16((r4 + 0x40u), r1);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x2cu), r0);
    r1 = (0x34cc68u) + (0x2cu);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x24u), r0);
    r1 = r0;
    r3 = 0x34d744u;
    r2 = 0x1u;
    r0 = (sp) + (0x8u);
    _cfg_wr32(sp, r4);
    r0 = __h18_call_002b67c0(r0, r1, r2, r3);
    sp = (sp) + (0x48u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00379e28, 120)
extern "C" u32 __h18_lift_00379e28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379e28");
extern "C" u32 __h18_lift_00379e28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x7fu, N, Z, C, V);
    if (Z) { s[0] = 0x477fff00u; }
    if (Z) { goto L_00379e84; }
    (void)_cfg_sub_f(r1, 0x7eu, N, Z, C, V);
    if (Z) { s[0] = 0x41c00000u; }
    if (Z) { goto L_00379e84; }
    (void)_cfg_sub_f(r1, 0x32u, N, Z, C, V);
    s[0] = 0x3e4ccccdu;
    if (N == V) { goto L_00379e6c; }
    r2 = 0x1u;
    r1 = (r2) + ((r1 << 1u));
    s[1] = r1;
    s[2] = 0x3c000000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    goto L_00379e84;
L_00379e6c:;
    r1 = (0x7eu) - (r1);
    s[1] = r1;
    s[2] = 0x42700000u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
L_00379e84:;
    _cfg_wr32((r0 + 0x8u), s[0]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038ba08, 140)
extern "C" u32 __h18_lift_0038ba08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038ba08");
extern "C" u32 __h18_lift_0038ba08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x88u);
    r4 = r0;
    r1 = 0x80u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x38u), r0);
    _cfg_wr32((r4 + 0x3cu), r0);
    _cfg_wr32((r4 + 0x40u), r0);
    _cfg_wr8((r4 + 0x44u), r0);
    _cfg_wr8((r4 + 0x45u), r0);
    r3 = (0x38ba40u) + (0x38u);
    r2 = (r4) + (0x24u);
    r1 = (0x38ba48u) + (0x40u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = 0x80u;
    r1 = (r4) + (0x38u);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x433130u;
    r3 = 0x1u;
    r2 = (r4) + (0x48u);
    r1 = (sp) + (0x8u);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0038a364(r0, r1, r2, r3);
    sp = (sp) + (0x88u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00397090, 144)
extern "C" u32 __h18_lift_00397090(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00397090");
extern "C" u32 __h18_lift_00397090(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r1 = 0x1c0u;
    r0 = (0x3970a4u) + (0x4cu);
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x98u), r0);
    r1 = _cfg_rd32(r0);
    r5 = 0x0u;
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x1c0u;
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r5);
    r0 = (0x3970d0u) + (0x38u);
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x9cu), r0);
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00343e90, 148)
extern "C" u32 __h18_lift_00343e90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00343e90");
extern "C" u32 __h18_lift_00343e90(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r0 = 0x4057c8u;
    sp = (sp) - (0x40u);
    r4 = r1;
    r1 = (sp) + (0x20u);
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
    r6 = r3;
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
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    s[6] = _cfg_rd32(_b + 24u);
    s[7] = _cfg_rd32(_b + 28u);
    }
    r0 = 0x44d1f0u;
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
    r1 = _cfg_rd32((r0 + (r2 << 2u)));
    r0 = sp;
    r0 = __h18_call_002b67e0(r0, r1, r2, r3);
    r0 = 0x44d6f8u;
    r1 = _cfg_rd32((r0 + (r4 << 2u)));
    r0 = sp;
    r0 = __h18_call_002b67e0(r0, r1, r2, r3);
    r1 = (0x343ee8u) + (0x2cu);
    r0 = sp;
    r0 = __h18_call_002b67e0(r0, r1, r2, r3);
    r3 = r6;
    r2 = sp;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_0023f440(r0, r1, r2, r3);
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bc094, 156)
extern "C" u32 __h18_lift_003bc094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CecIcon48_func_003bc094");
extern "C" u32 __h18_lift_003bc094(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x42066cu;
    r1 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32(r0, r2);
    _cfg_wr32((r0 + 0x8u), r1);
    r0 = (r0 + 0x8u);
    r0 = (r0) + (0x4u);
    r0 = __h18_call_00263720(r0, r1, r2, r3);
    r4 = (r0) - (0xcu);
    r0 = __h18_call_001db440(r0, r1, r2, r3);
    r0 = __h18_call_001db340(r0, r1, r2, r3);
    r0 = (0x3bc0c8u) + (0x30u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = (0x3bc0d4u) + (0x3cu);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = 0xe5cu;
    r0 = __h18_call_00357a28(r0, r1, r2, r3);
    r1 = 0x43ddb8u;
    r1 = _cfg_rd32(r1);
    r0 = __h18_call_0022af18(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034a444, 156)
extern "C" u32 __h18_lift_0034a444(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034a444");
extern "C" u32 __h18_lift_0034a444(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x420524u;
    s[0] = 0x3f666666u;
    s[2] = 0x4039999au;
    _cfg_wr32(r0, r1);
    r1 = 0x24u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), s[0]);
    s[1] = 0x3ecccccdu;
    _cfg_wr32((r0 + 0xcu), s[2]);
    _cfg_wr32((r0 + 0x10u), s[1]);
    s[0] = 0x0u;
    _cfg_wr32((r0 + 0x1cu), s[1]);
    s[2] = 0xc0e00000u;
    _cfg_wr32((r0 + 0x20u), s[0]);
    _cfg_wr32((r0 + 0x24u), s[2]);
    s[1] = 0xc1300000u;
    _cfg_wr32((r0 + 0x28u), s[0]);
    r1 = (r0) + (0x2cu);
    s[2] = 0xbf4ccccdu;
    s[3] = 0x42480000u;
    s[4] = 0x42000000u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (r0) + (0x34u);
    s[1] = 0x3ca3d70au;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r1 = (r0) + (0x14u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c1b8c, 200)
extern "C" u32 __h18_lift_003c1b8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003c1b8c");
extern "C" u32 __h18_lift_003c1b8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x4342c8u;
    s[2] = 0x3f000000u;
    s[0] = 0x3bb60b61u;
    s[1] = 0x40490fdbu;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd32(r0);
    s[16] = 0x3dcccccdu;
    r4 = (r0) + (0x400u);
    r0 = _cfg_rd32((r0 + 0x570u));
    s[3] = _cfg_rd32((r4 + 0x1a8u));
    s[17] = r0;
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_00288424(r0, r1, r2, r3);
    s[1] = 0x42f00000u;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    s[2] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[17]) / _cfg_f32(s[2]));
    if (Z) { s[16] = s[0]; }
    if (Z) { goto L_003c1c28; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_003c1bfc; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003c1c28; }
    goto L_003c1c14;
L_003c1bfc:;
    s[1] = _cfg_rd32((r4 + 0x198u));
    s[3] = 0x41700000u;
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[16] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    goto L_003c1c28;
L_003c1c14:;
    s[1] = _cfg_rd32((r4 + 0x198u));
    s[3] = 0xc1a00000u;
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[16] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
L_003c1c28:;
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039be44, 220)
extern "C" u32 __h18_lift_0039be44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0039be44");
extern "C" u32 __h18_lift_0039be44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039be80; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0039be7c; }
    r0 = r4;
    r0 = __h18_call_0039c618(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { r0 = 0x2u; }
    if (!Z) { goto L_0039be7c; }
L_0039be78:;
    _cfg_wr32((r4 + 0x8u), r0);
L_0039be7c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_0039be80:;
    r0 = 0x0u;
    _cfg_wr8((r4 + 0x5bu), r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r0 = (r0) | (0x1000u);
    r0 = (r0) | (0x8u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = (r4) + (0x178u);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r4) + (0x178u);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    r0 = (r4) + (0x800u);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r0) + (0xd4u);
    r0 = __h18_call_002af854(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = (r4) + (0x960u);
    r0 = __h18_call_002bdac0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    goto L_0039be78;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r1 = _cfg_rd32((r0 + 0x10u));
    if (!Z) { r1 = (r1) | (0x20u); }
    if (Z) { r1 = (r1) & ~(0x20u); }
    _cfg_wr32((r0 + 0x10u), r1);
    return r0;
    r1 = 0x1u;
    _cfg_wr8((r0 + 0x9edu), r1);
    r0 = (r0) + (0x800u);
    r2 = 0x0u;
    r1 = 0x6u;
    r0 = (r0) + (0x1f8u);
    return __h18_call_002bdac0(r0, r1, r2, r3);
    r1 = 0x100u;
    r0 = (r0) + (0x62u);
    return __h18_call_002c3b48(r0, r1, r2, r3);
    return r0;
}

// DECOMP_FUNC(0x0035495c, 232)
extern "C" u32 __h18_lift_0035495c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0035495c");
extern "C" u32 __h18_lift_0035495c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x40u);
    r7 = r0;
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
    _cfg_wr32((sp + 0x30u), r0);
    _cfg_wr32((sp + 0x34u), r0);
    _cfg_wr32((sp + 0x38u), r0);
    _cfg_wr32((sp + 0x3cu), r0);
    r4 = _cfg_rd32((r1 + 0x4u));
    r8 = (0x3549b8u) + (0x78u);
    r5 = 0x0u;
    r6 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00354a18; }
L_003549c4:;
    r0 = _cfg_rd32(r4);
    r2 = 0x40u;
    r1 = r8;
    r0 = _cfg_rd32((r0 + (r5 << 3u)));
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003549f4; }
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r6, r5, N, Z, C, V);
    if (C && !Z) { goto L_003549c4; }
    goto L_00354a18;
L_003549f4:;
    r0 = _cfg_rd32(r4);
    r1 = 0x4u;
    r1 = (r1) + ((r5 << 3u));
    r1 = _cfg_rd32((r0 + r1));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00354a18; }
    r2 = 0x40u;
    r0 = sp;
    r0 = __h18_call_00262b60(r0, r1, r2, r3);
L_00354a18:;
    r2 = 0x40u;
    r1 = sp;
    r0 = r7;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00340588, 236)
extern "C" u32 __h18_lift_00340588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00340588");
extern "C" u32 __h18_lift_00340588(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[4] = 0x3a83126fu;
    s[1] = 0x3b808081u;
    s[3] = 0x46c7c400u;
    r4 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    r1 = 0x0u;
    s[2] = _cfg_rd32((r0 + 0x50u));
    s[0] = _cfg_rd32((r0 + 0x54u));
    s[7] = _cfg_rd32((r0 + 0x44u));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[8] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[6] = _cfg_rd32((r0 + 0x48u));
    s[5] = _cfg_rd32((r0 + 0x4cu));
    s[7] = _cfg_u32(static_cast<float>(static_cast<s32>(s[7])));
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[6])));
    r0 = r1;
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    s[16] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[1]));
    s[17] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[1]));
    s[0] = s[2];
    s[18] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[8]) * _cfg_f32(s[4])));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[5])));
    s[19] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[20] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    r0 = __h18_call_001db4b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = 0x3f800000u;
    r1 = (r0) + (0xb4u);
    _cfg_wr32((r0 + 0xbcu), s[20]);
    _cfg_wr32((r0 + 0xc0u), s[0]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r1 = _cfg_rd32((r0 + 0xc8u));
    r0 = (r0 + 0xc8u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    r1 = _cfg_rd32((r4 + 0x40u));
    if (Z) { r0 = 0x0u; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x1u; }
    if (Z) { _cfg_wr32(r0, r1); }
    if (Z) { goto L_0034064c; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x2u; }
    if (Z) { goto L_00340648; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { r1 = 0x3u; }
    if (!Z) { goto L_0034064c; }
L_00340648:;
    _cfg_wr32(r0, r1);
L_0034064c:;
    r1 = (r0) + (0x4u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[18]);
    _cfg_wr32(_b + 4u, s[19]);
    }
    r1 = _cfg_rd32((r4 + 0x58u));
    _cfg_wr32((r0 + 0xcu), r1);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d7238, 256)
extern "C" u32 __h18_lift_003d7238(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d7238");
extern "C" u32 __h18_lift_003d7238(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = (r0) + (0x400u);
    r1 = _cfg_rd32((r0 + 0x1a8u));
    r2 = (r1) + (0xc0000000u);
    r2 = _cfg_sub_f(r2, 0x20c0000u, N, Z, C, V);
    if (!Z) { goto L_003d7324; }
    s[1] = _cfg_rd32((r0 + 0x180u));
    s[0] = 0x0u;
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = _cfg_rd32((r0 + 0x184u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_003d7324; }
    r1 = _cfg_rd32((r0 + 0x188u));
    r2 = (r1) + (0x40000000u);
    r2 = _cfg_add_f(r2, 0x800000u, N, Z, C, V);
    if (Z) { s[1] = _cfg_rd32((r0 + 0x168u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_003d7324; }
    r1 = _cfg_rd32((r0 + 0x16cu));
    r2 = 0x40c9999au;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (!Z) { goto L_003d7324; }
    r2 = _cfg_rd32((r0 + 0x170u));
    r1 = 0x42320000u;
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r0 + 0x198u)); }
    if (Z) { (void)_cfg_sub_f(r2, r1, N, Z, C, V); }
    if (!Z) { goto L_003d7324; }
    s[1] = _cfg_rd32((r0 + 0x2e4u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = _cfg_rd32((r0 + 0x2e8u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_003d7324; }
    s[1] = _cfg_rd32((r0 + 0x2ecu));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = _cfg_rd32((r0 + 0x298u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_003d7324; }
    s[1] = _cfg_rd32((r0 + 0x2a8u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = _cfg_rd32((r0 + 0x2ccu)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_003d7324; }
    s[1] = _cfg_rd32((r0 + 0x2d0u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[1] = _cfg_rd32((r0 + 0x2d4u)); }
    if (Z) { _cfg_vcmp_f(s[1], s[0], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_003d7328; }
L_003d7324:;
    r0 = 0x0u;
L_003d7328:;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038be98, 268)
extern "C" u32 __h18_lift_0038be98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038be98");
extern "C" u32 __h18_lift_0038be98(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r1 = 0x1u;
    _cfg_wr8(r0, r1);
    r0 = (r0 + 0x4u);
    r0 = __h18_call_002bb09c(r0, r1, r2, r3);
    r6 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r6);
    r4 = (r0) - (0x4u);
    _cfg_wr32((r0 + 0xcu), r6);
    r1 = r6;
    r0 = sp;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x432fc8u;
    r5 = _cfg_rd32(r0);
    r0 = __h18_call_00123858(r0, r1, r2, r3);
    r1 = (r5) + (0x7cu);
    r0 = sp;
    r0 = __h18_call_00353b9c(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u);
    _cfg_logic_f((r0) ^ (0x1u), N, Z);
    if (!Z) { _cfg_wr8(r4, r6); }
    if (!Z) { goto L_0038bf30; }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r1 = 0xc9213801u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = 0x67u; }
    if (Z) { goto L_0038bf2c; }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = 0x64u;
L_0038bf2c:;
    _cfg_wr8(r4, r0);
L_0038bf30:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00360f64, 272)
extern "C" u32 __h18_lift_00360f64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360f64");
extern "C" u32 __h18_lift_00360f64(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    s[2] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_vcmp_f(s[1], s[5], N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    s[6] = 0x42800000u;
    s[16] = 0x43400000u;
    s[17] = 0x43800000u;
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00360fe8; }
    _cfg_vcmp_f(s[0], s[5], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00360fb8; }
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { s[3] = s[1]; }
    if (N == V) { s[1] = s[0]; }
    if (N == V) { s[16] = s[5]; }
    if (N != V) { s[3] = s[0]; }
    if (N != V) { s[16] = s[6]; }
    if (N == V) { goto L_0036103c; }
    goto L_00360fd4;
L_00360fb8:;
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { s[3] = s[2]; }
    if (N != V) { goto L_0036103c; }
    s[3] = s[1];
    s[1] = s[2];
    s[16] = s[17];
L_00360fd4:;
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[3]));
    r0 = __h18_call_00237a94(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[0]));
    /* nop/hint */
    goto L_00361048;
L_00360fe8:;
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_vcmp_f(s[0], s[5], N, Z, C, V);
    s[4] = 0x43000000u;
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00361020; }
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { s[3] = s[1]; }
    if (N == V) { s[1] = s[0]; }
    if (N == V) { s[16] = s[4]; }
    if (N != V) { s[3] = s[0]; }
    if (N != V) { s[16] = s[6]; }
    if (N == V) { goto L_00360fd4; }
    goto L_0036103c;
L_00361020:;
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { s[3] = s[2]; }
    if (N != V) { goto L_00360fd4; }
    s[3] = s[1];
    s[1] = s[2];
    s[16] = s[4];
L_0036103c:;
    s[0] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[3]));
    r0 = __h18_call_00237a94(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
L_00361048:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    r0 = ((r0) & 0xFFFFu);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    if (Z) { r0 = (r0) & (r0); }
    
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif

    return r0;
}

// DECOMP_FUNC(0x0034b22c, 272)
extern "C" u32 __h18_lift_0034b22c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034b22c");
extern "C" u32 __h18_lift_0034b22c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = 0x0u;
    r2 = 0x420548u;
    _cfg_wr32((r4 + 0x8u), r0);
    s[16] = 0x0u;
    _cfg_wr32((r4 + 0x4u), r1);
    _cfg_wr32(r4, r2);
    _cfg_wr32((r4 + 0xcu), s[16]);
    _cfg_wr32((r4 + 0x10u), s[16]);
    _cfg_wr32((r4 + 0x14u), s[16]);
    _cfg_wr32((r4 + 0x3cu), s[16]);
    _cfg_wr32((r4 + 0x40u), s[16]);
    _cfg_wr32((r4 + 0x44u), s[16]);
    _cfg_wr32((r4 + 0x48u), s[16]);
    _cfg_wr32((r4 + 0x4cu), s[16]);
    _cfg_wr32((r4 + 0x50u), s[16]);
    _cfg_wr32((r4 + 0x54u), s[16]);
    _cfg_wr32((r4 + 0x58u), s[16]);
    _cfg_wr32((r4 + 0x5cu), s[16]);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = (r4) + (0x30u);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_001ff814(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = (r4) + (0x18u);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002b2ccc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x24u), s[16]);
    _cfg_wr32((r4 + 0x28u), s[16]);
    _cfg_wr32((r4 + 0x2cu), s[16]);
    s[1] = 0x3f000000u;
    s[0] = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32((r4 + 0xcu), s[16]);
    r1 = 0x1u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x10u), s[1]);
    _cfg_wr32((r4 + 0x14u), s[16]);
    r0 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr32((r4 + 0x90u), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr32((r4 + 0x94u), r0);
    r0 = _cfg_rd32((r4 + 0x20u));
    _cfg_wr32((r4 + 0x98u), r0);
    _cfg_wr32((r4 + 0x9cu), s[16]);
    _cfg_wr32((r4 + 0xa0u), s[16]);
    _cfg_wr32((r4 + 0xa4u), s[16]);
    r0 = _cfg_rd32((r4 + 0x30u));
    _cfg_wr32((r4 + 0xa8u), r0);
    _cfg_wr32((r4 + 0xacu), s[0]);
    r0 = _cfg_rd32((r4 + 0x38u));
    _cfg_wr32((r4 + 0xb0u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = (r2) & ~(0x2u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r1);
    r0 = r4;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00380234, 276)
extern "C" u32 __h18_lift_00380234(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00380234");
extern "C" u32 __h18_lift_00380234(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    r6 = (r4) + (0x12cu);
    _cfg_wr32((r4 + 0x138u), r5);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = 0x1u;
    _cfg_wr8((r4 + 0xc5u), r5);
    _cfg_wr8((r4 + 0xc8u), r3);
    _cfg_wr8((r4 + 0xc9u), r5);
    _cfg_wr8((r4 + 0xcau), r5);
    _cfg_wr8((r4 + 0x7cu), r5);
    _cfg_wr32((r4 + 0x78u), r5);
    r0 = 0x3cu;
    _cfg_wr32((r4 + 0x120u), r5);
    _cfg_wr8((r4 + 0x126u), r0);
    s[1] = 0x3f800000u;
    _cfg_wr8((r4 + 0x127u), r0);
    s[0] = 0x0u;
    _cfg_wr32((r4 + 0x100u), s[1]);
    _cfg_wr32((r4 + 0x104u), s[0]);
    r0 = (r4) + (0x108u);
    r1 = 0xffu;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = (r4) + (0x118u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = (r4) + (0x110u);
    _cfg_wr32((r4 + 0xccu), s[1]);
    _cfg_wr32((r4 + 0xf0u), s[0]);
    _cfg_wr32((r4 + 0xd0u), s[1]);
    _cfg_wr32((r4 + 0xd4u), s[0]);
    _cfg_wr32((r4 + 0xd8u), s[0]);
    _cfg_wr32((r4 + 0xdcu), s[0]);
    _cfg_wr8((r4 + 0xcbu), r5);
    _cfg_wr32((r4 + 0xe0u), s[0]);
    _cfg_wr32((r4 + 0xe4u), s[0]);
    _cfg_wr32((r4 + 0xe8u), s[0]);
    _cfg_wr32((r4 + 0xecu), s[0]);
    _cfg_wr8((r4 + 0x110u), r1);
    _cfg_wr8((r4 + 0x111u), r1);
    _cfg_wr16((r0 + 0x2u), r5);
    _cfg_wr16((r0 + 0x4u), r5);
    r0 = 0x414698u;
    _cfg_wr32((r4 + 0xf4u), s[0]);
    _cfg_wr32((r4 + 0xfcu), r5);
    _cfg_wr32((r4 + 0xf8u), r5);
    s[0] = _cfg_rd32(r0);
    r0 = (r4) + (0x90u);
    r0 = __h18_call_00379da4(r0, r1, r2, r3);
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002a49d0(r0, r1, r2, r3);
    r0 = 0x4ea168u;
    _cfg_wr8((r4 + 0xc4u), r5);
    _cfg_wr8((r4 + 0x124u), r5);
    _cfg_wr8((r4 + 0x125u), r5);
    _cfg_wr8((r4 + 0x128u), r5);
    r1 = _cfg_rd8((r0 + 0x2u));
    r0 = 0x0u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { goto L_00380330; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
L_00380330:;
    _cfg_wr8((r4 + 0x129u), r0);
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

// DECOMP_FUNC(0x003848f8, 280)
extern "C" u32 __h18_lift_003848f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003848f8");
extern "C" u32 __h18_lift_003848f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0xd40u));
    sp = (sp) - (0x30u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003849f4; }
    r0 = _cfg_rd8((r5 + 0x21u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00384938; }
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    r4 = r0;
    s[1] = 0x3e99999au;
    s[0] = 0x3e800000u;
    r0 = __h18_call_002c1774(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_00298fec(r0, r1, r2, r3);
L_00384938:;
    r8 = 0x1u;
    r7 = (r5) + (0xc00u);
    r4 = 0x0u;
    r7 = (r7) + (0x3b8u);
    _cfg_wr8((r5 + 0xd40u), r8);
L_0038494c:;
    r2 = (r4) + (0x1u);
    r1 = (0x384958u) + (0xacu);
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0x21u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0038498c; }
    r0 = _cfg_rd32((r5 + 0xfacu));
    r2 = (sp) + (0x20u);
    r1 = sp;
    r0 = _cfg_rd32((r0 + 0x1cu));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002ae074(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003849bc;
L_0038498c:;
    r0 = _cfg_rd32((r5 + 0xfb8u));
    r2 = (sp) + (0x20u);
    r1 = sp;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002ae074(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = _cfg_rd32(r0);
    r1 = (r1) & ~(0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r8);
L_003849bc:;
    r6 = (r5) + ((r4 << 2u));
    r2 = (sp) + (0x20u);
    r0 = _cfg_rd32((r6 + 0xd10u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0xd28u));
    r2 = (sp) + (0x20u);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (!C) { goto L_0038494c; }
L_003849f4:;
    sp = (sp) + (0x30u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00377a8c, 280)
extern "C" u32 __h18_lift_00377a8c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00377a8c");
extern "C" u32 __h18_lift_00377a8c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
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

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
#endif

    
#if defined(__arm__)
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
#endif

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[1] = 0x0u;
    s[2] = _cfg_rd32((r0 + 0x24u));
    s[7] = 0x3f800000u;
    r12 = _cfg_rd32(sp);
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    { u32 _b = r3;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { _cfg_wr32(r12, s[7]); }
    if (Z) { goto L_00377b90; }
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00377acc; }
    s[6] = _cfg_u32(_cfg_f32(s[7]) / _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[6]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[6]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
L_00377acc:;
    r0 = _cfg_rd8((r2 + 0x29u));
    s[6] = 0x3d000000u;
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    if (Z || (N != V)) { goto L_00377b20; }
    s[6] = _cfg_rd32((r2 + 0xcu));
    s[7] = _cfg_rd32((r1 + 0x3cu));
    s[9] = _cfg_rd32((r2 + 0x10u));
    s[6] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[6]));
    s[7] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[7]));
    s[8] = _cfg_rd32((r1 + 0x40u));
    s[10] = _cfg_rd32((r2 + 0x14u));
    s[11] = _cfg_rd32((r1 + 0x44u));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[4]) * _cfg_f32(s[9])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[4]) * _cfg_f32(s[8])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[5]) * _cfg_f32(s[10])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[5]) * _cfg_f32(s[11])));
    s[3] = _cfg_u32((-_cfg_f32(s[6])));
    s[5] = _cfg_u32((-_cfg_f32(s[7])));
    goto L_00377b5c;
L_00377b20:;
    s[3] = _cfg_rd32((r2 + 0xcu));
    r2 = (r2) + (0x10u);
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[3]));
    { u32 _b = r2;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[5]) * _cfg_f32(s[5])));
    s[4] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[3])));
    s[3] = _cfg_u32((-_cfg_f32(s[4])));
    s[4] = _cfg_rd32((r1 + 0x3cu));
    r1 = (r1) + (0x40u);
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[4]));
    { u32 _b = r1;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[5]) * _cfg_f32(s[5])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[6]) * _cfg_f32(s[6])));
    s[5] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[4])));
L_00377b5c:;
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_vcmp_f(s[4], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_00377b8c; }
    _cfg_vcmp_f(s[0], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { s[1] = 0x477fff00u; }
    if (N == V) { goto L_00377b8c; }
    s[3] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[0]));
L_00377b8c:;
    _cfg_wr32(r12, s[1]);
L_00377b90:;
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

// DECOMP_FUNC(0x003790a8, 280)
extern "C" u32 __h18_lift_003790a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003790a8");
extern "C" u32 __h18_lift_003790a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    s[1] = _cfg_rd32((r4 + 0xcu));
    r3 = _cfg_rd8((r0 + 0x2cu));
    r1 = _cfg_rd32((r0 + 0x3cu));
    s[3] = _cfg_u32(static_cast<float>(s[1]));
    r2 = _cfg_rd32((r0 + 0x38u));
    s[0] = _cfg_rd32((r0 + 0x14u));
    r0 = _cfg_rd32((r0 + 0x40u));
    _cfg_wr8((r4 + 0x10cu), r3);
    _cfg_wr32((r4 + 0x100u), r2);
    r3 = 0x409c6a7fu;
    _cfg_wr32((r4 + 0xfcu), s[0]);
    _cfg_wr32((r4 + 0x108u), r0);
    r12 = s[3];
    _cfg_wr32((r4 + 0x104u), r1);
    _cfg_wr32((r4 + 0xf8u), s[1]);
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!Z && (N == V)) { s[1] = _cfg_u32(static_cast<float>(s[1])); }
    s[2] = 0x409c6a7fu;
    s[3] = 0x3e517e1du;
    r8 = _cfg_rd32((r4 + 0x30u));
    if (Z || (N != V)) { s[1] = s[2]; }
    r7 = (r0 << 2u);
    r6 = (r1 << 2u);
    r0 = (r8) + (0x1fu);
    r1 = (r0) & ~(0x1fu);
    r0 = _cfg_rd8((r4 + 0x10du));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    r5 = (r2 << 2u);
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    r12 = s[1];
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    r12 = (r12) + ((r12 << 2u));
    r12 = (r12 << 7u);
    lr = s[1];
    (void)_cfg_sub_f(lr, r3, N, Z, C, V);
    if (!Z && (N == V)) { s[2] = _cfg_u32(static_cast<float>(s[0])); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r3 = s[0];
    r3 = (r3) + ((r3 << 2u));
    lr = (r3 << 7u);
    if (Z || (N != V)) { goto L_003791a0; }
L_00379160:;
    r2 = (r4) + ((r0 << 2u));
    r3 = (r1) + (r12);
    _cfg_wr32((r2 + 0x44u), r1);
    r8 = (r4) + ((r0 << 3u));
    r1 = (r3) + (lr);
    r8 = (r8) + (0x64u);
    _cfg_wr32((r2 + 0x54u), r3);
    r3 = (r1) + (r5);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    }
    r1 = (r3) + (r6);
    _cfg_wr32((r2 + 0x84u), r1);
    r2 = _cfg_rd8((r4 + 0x10du));
    r0 = (r0) + (0x1u);
    r1 = (r1) + (r7);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00379160; }
L_003791a0:;
    r0 = r4;
    r0 = __h18_call_0012fbf4(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x10eu), r0);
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

// DECOMP_FUNC(0x003c3468, 288)
extern "C" u32 __h18_lift_003c3468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c3468");
extern "C" u32 __h18_lift_003c3468(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r0 = 0x3u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x10u);
    r0 = __h18_call_002200f8(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x0u;
    r5 = r0;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003c34b8; }
    r1 = 0x4005b8u;
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = __h18_call_002bd3ec(r0, r1, r2, r3);
    goto L_003c3530;
L_003c34b8:;
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_003c34e4; }
    r1 = 0x4005c0u;
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0xceu));
    /* nop */
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r5 = r0;
    /* nop */
    goto L_003c3534;
L_003c34e4:;
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_003c3510; }
    r1 = 0x4005c8u;
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0xceu));
    /* nop */
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r5 = r0;
    /* nop */
    goto L_003c3534;
L_003c3510:;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003c3534; }
    r1 = 0x4005d0u;
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0xceu));
    /* nop */
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
L_003c3530:;
    r5 = r0;
L_003c3534:;
    s[16] = 0x42280000u;
    s[17] = 0x43640000u;
    r0 = sp;
    s[1] = s[16];
    s[0] = s[17];
    r0 = __h18_call_00256464(r0, r1, r2, r3);
    s[2] = r6;
    r0 = r5;
    s[0] = _cfg_u32(static_cast<float>(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    s[0] = s[17];
    r0 = __h18_call_00256464(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x003db484, 288)
extern "C" u32 __h18_lift_003db484(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003db484");
extern "C" u32 __h18_lift_003db484(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[328];
    _cfg_zero_sp(sp_buf, 328u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 328));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r1;
    r1 = (r0) + (0x3000u);
    r4 = (r0) + (0x3000u);
    r2 = _cfg_rd32((r1 + 0x28u));
    sp = (sp) - (0xc8u);
    r4 = (r4) + (0x218u);
    r2 = (r2) & ~(0x30000u);
    _cfg_wr32((r1 + 0x28u), r2);
    r1 = 0xffu;
    r0 = (r0) + (0x3000u);
    _cfg_wr8(r4, r1);
    r1 = 0x80u;
    r0 = (r0) + (0x220u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003db4d8; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r6);
L_003db4d8:;
    _cfg_wr8((r4 + 0x88u), r6);
    _cfg_wr32(sp, r6);
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32((sp + 0x8u), r6);
    _cfg_wr32((sp + 0xcu), r6);
    _cfg_wr32((sp + 0x10u), r6);
    _cfg_wr32((sp + 0x14u), r6);
    _cfg_wr32((sp + 0x18u), r6);
    _cfg_wr32((sp + 0x1cu), r6);
    _cfg_wr32((sp + 0x20u), r6);
    _cfg_wr32((sp + 0x24u), r6);
    _cfg_wr32((sp + 0x28u), r6);
    r1 = 0x80u;
    r0 = (sp) + (0x40u);
    _cfg_wr32((sp + 0x2cu), r6);
    _cfg_wr32((sp + 0x30u), r6);
    _cfg_wr32((sp + 0x34u), r6);
    _cfg_wr32((sp + 0x38u), r6);
    _cfg_wr32((sp + 0x3cu), r6);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x400910u;
    r2 = r5;
    r0 = (sp) + (0x40u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = (sp) + (0x40u);
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r5 = sp;
    r0 = r5;
    r1 = 0x2fu;
    r0 = __h18_call_00252520(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    /* nop */
    r0 = __h18_call_0024a964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003db594; }
    r2 = 0x0u;
    r1 = (r4) + (0x4u);
    r0 = r5;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x88u));
    r0 = (r0) | (0x1u);
    _cfg_wr8((r4 + 0x88u), r0);
L_003db594:;
    sp = (sp) + (0xc8u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036014c, 292)
extern "C" u32 __h18_lift_0036014c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0036014c");
extern "C" u32 __h18_lift_0036014c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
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
    sp = (sp) - (0x4cu);
    r1 = _cfg_rd32((sp + 0x58u));
    _cfg_wr32((sp + 0x14u), r2);
    r6 = _cfg_rd32((sp + 0x80u));
    r3 = _cfg_rd16s((r1 + 0x2u));
    r12 = _cfg_rd16s((r1 + 0x4u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00360248; }
L_00360170:;
    { u32 _a = r0; u32 _wb = (r0 + 0x1u); r7 = _cfg_rd8(_a); r0 = _wb; }
    r1 = _cfg_rd32((sp + 0x14u));
    r5 = r0;
    r11 = (r7) & (0xfu);
    r0 = (r7 >> 4u);
    r2 = (sp) + (0x18u);
    r0 = (r1) + ((r0 << 2u));
    r1 = 0x7u;
    r8 = _cfg_rd16s(r0);
    r9 = _cfg_rd16s((r0 + 0x2u));
    r0 = r5;
L_0036019c:;
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    { u32 _a = r0; u32 _wb = (r0 + 0x1u); r4 = _cfg_rd8(_a); r0 = _wb; }
    r10 = (r4 >> 4u);
    r4 = (r4) & (0xfu);
    _cfg_wr16(r2, r10);
    _cfg_wr16((r2 + 0x2u), r4);
    r2 = (r2) + (0x4u);
    if (!Z) { goto L_0036019c; }
    (void)_cfg_sub_f(r6, 0xeu, N, Z, C, V);
    r0 = (r5) + (0x7u);
    r10 = 0xeu;
    if (N == V) { r6 = (r6) - (0xeu); }
    if (N == V) { goto L_003601dc; }
    r10 = _cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (Z || (N != V)) { goto L_00360248; }
L_003601dc:;
    r4 = _cfg_rd32((sp + 0x50u));
    r5 = (sp) + (0x18u);
    r1 = r10;
    r11 = (0x11u) - (r11);
L_003601ec:;
    { u32 _a = r5; u32 _wb = (r5 + 0x2u); lr = _cfg_rd16(_a); r5 = _wb; }
    r2 = static_cast<u32>((static_cast<s32>(static_cast<s16>(r3))) * (static_cast<s32>(static_cast<s16>(r8))));
    lr = (lr << 28u);
    r2 = r2 + static_cast<u32>((static_cast<s32>(static_cast<s16>(r12))) * (static_cast<s32>(static_cast<s16>(r9))));
    r12 = _cfg_asr32(lr, ((r11) & 0xFFu) >= 32u ? 31u : ((r11) & 0xFFu));
    r12 = (r12) + (0x400u);
    r2 = (r2) + (r12);
    r2 = _cfg_asr32(r2, 11u);
    (void)_cfg_add_f(r2, 0x8000u, N, Z, C, V);
    if (N != V) { r2 = 0xffff8000u; }
    if (N != V) { goto L_00360220; }
    (void)_cfg_sub_f(r2, 0x8000u, N, Z, C, V);
    if (N == V) { r2 = 0x7fffu; }
L_00360220:;
    r12 = r3;
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr16(r4, r2);
    r4 = (r4 + 0x2u);
    r3 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r2)));
    if (!Z) { goto L_003601ec; }
    r1 = _cfg_rd32((sp + 0x50u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = (r1) + ((r10 << 1u));
    _cfg_wr32((sp + 0x50u), r1);
    if (!Z && (N == V)) { goto L_00360170; }
L_00360248:;
    r0 = _cfg_rd32((sp + 0x58u));
    _cfg_wr16(r0, r7);
    r0 = _cfg_rd32((sp + 0x58u));
    _cfg_wr16((r0 + 0x2u), r3);
    r0 = _cfg_rd32((sp + 0x58u));
    _cfg_wr16((r0 + 0x4u), r12);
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

// DECOMP_FUNC(0x0039af30, 292)
extern "C" u32 __h18_lift_0039af30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039af30");
extern "C" u32 __h18_lift_0039af30(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r1 = _cfg_rd32((r0 + 0x10u));
    r4 = r0;
    _cfg_logic_f((r1) & (0x1000u), N, Z);
    if (!Z) { goto L_0039afbc; }
    r5 = 0x49f91cu;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x13u, N, Z, C, V);
    if (Z) { goto L_0039afa4; }
L_0039af58:;
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (Z) { goto L_0039b02c; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = __h18_call_00231b54(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0039af88; }
    r0 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039af94; }
L_0039af88:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (Z || (N != V)) { goto L_0039afc8; }
L_0039af94:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) & ~(0x10u);
    _cfg_wr32((r4 + 0x10u), r0);
    goto L_0039b02c;
L_0039afa4:;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_0039afbc; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (!Z) { goto L_0039af58; }
L_0039afbc:;
    sp = (sp) + (0xcu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_0039afc8:;
    s[0] = r0;
    s[4] = _cfg_rd32((r4 + 0x28u));
    s[5] = _cfg_rd32((r4 + 0x20u));
    s[2] = _cfg_rd32((r4 + 0x24u));
    s[3] = _cfg_rd32((r4 + 0x1cu));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = 0x3d888889u;
    r0 = (r4) + (0x100u);
    r1 = sp;
    r0 = (r0) + (0x62u);
    s[3] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x4u), s[0]);
    s[2] = _cfg_rd32((r4 + 0x1cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32(sp, s[1]);
    s[1] = _cfg_rd32((r4 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x4u), s[0]);
    r0 = __h18_call_00231b38(r0, r1, r2, r3);
L_0039b02c:;
    r0 = r4;
    r0 = __h18_call_0039b864(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = __h18_call_0039d758(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0034dc1c, 296)
extern "C" u32 __h18_lift_0034dc1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0034dc1c");
extern "C" u32 __h18_lift_0034dc1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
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
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r2 = _cfg_rd32((r0 + 0x4u));
    r12 = (r1) + ((r1 << 2u));
    r4 = (r1) + ((r1 << 2u));
    r0 = r2;
    r2 = (r2) + (0x1c00u);
    r2 = (r2) + (0x298u);
    r12 = (r12) + ((r1 << 6u));
    r4 = (r4) + ((r1 << 6u));
    r0 = (r0) + (0x1c00u);
    r1 = _cfg_rd32(r2);
    r0 = (r0) + (0x298u);
    r3 = 0x439ce0u;
    r2 = _cfg_rd32(r0);
    r0 = (r1) + ((r12 << 2u));
    r1 = _cfg_rd32((r0 + 0x6cu));
    r0 = (r2) + ((r4 << 2u));
    r3 = _cfg_rd32((r3 + 0x18u));
    r0 = _cfg_rd32((r0 + 0x64u));
    (void)_cfg_sub_f(r1, r3, N, Z, C, V);
    if (Z) { goto L_0034dd34; }
    r2 = (r0) & (0xff0000u);
    r12 = (r0) & (0xff00u);
    r3 = (((r0 >> 24u)) >= 32u ? 0u : ((r3) >> (((r0 >> 24u)) & 31u)));
    r0 = (r0) & (0xffu);
    s[0] = r0;
    r0 = (r1) & (0xff0000u);
    r2 = (((r2 >> 16u)) >= 32u ? 0u : ((r2) >> (((r2 >> 16u)) & 31u)));
    s[1] = r3;
    s[2] = r2;
    r3 = (((r0 >> 16u)) >= 32u ? 0u : ((r3) >> (((r0 >> 16u)) & 31u)));
    r2 = (r1) & (0xff00u);
    r0 = (((r1 >> 24u)) >= 32u ? 0u : ((r0) >> (((r1 >> 24u)) & 31u)));
    s[6] = r0;
    r2 = (((r2 >> 8u)) >= 32u ? 0u : ((r2) >> (((r2 >> 8u)) & 31u)));
    s[7] = r3;
    s[8] = r2;
    r1 = (r1) & (0xffu);
    s[5] = r1;
    s[9] = _cfg_u32(static_cast<float>(s[6]));
    r12 = (((r12 >> 8u)) >= 32u ? 0u : ((r12) >> (((r12 >> 8u)) & 31u)));
    s[6] = _cfg_u32(static_cast<float>(s[7]));
    s[7] = _cfg_u32(static_cast<float>(s[8]));
    s[3] = r12;
    s[8] = _cfg_u32(static_cast<float>(s[5]));
    s[4] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = 0x3b808081u;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[5] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[0] = static_cast<u32>(_cfg_f32(s[1]));
    s[1] = static_cast<u32>(_cfg_f32(s[2]));
    s[2] = static_cast<u32>(_cfg_f32(s[3]));
    s[3] = static_cast<u32>(_cfg_f32(s[4]));
    r0 = s[0];
    r1 = s[1];
    r2 = s[2];
    r0 = (((r0 << 24u)) >= 32u ? 0u : ((r0) << (((r0 << 24u)) & 31u)));
    r3 = s[3];
    r0 = (r0) + ((r1 << 16u));
    r0 = (r0) + ((r2 << 8u));
    r0 = (r0) + (r3);
L_0034dd34:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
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

// DECOMP_FUNC(0x0036a54c, 312)
extern "C" u32 __h18_lift_0036a54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036a54c");
extern "C" u32 __h18_lift_0036a54c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = _cfg_rd32((r0 + 0x3cu));
    r1 = 0x10u;
    r1 = (r1) & ~(r2); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0036a674; }
    r2 = (r0) + (0x10u);
    s[2] = _cfg_rd32((r0 + 0x4u));
    s[4] = _cfg_rd32((r0 + 0x18u));
    s[8] = _cfg_rd32((r0 + 0x8u));
    s[7] = _cfg_rd32(r0);
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[4]));
    { u32 _b = r2;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    }
    r1 = (r0) + (0x20u);
    r3 = 0x40b718u;
    s[3] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[6]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - (_cfg_f32(s[8]) * _cfg_f32(s[6])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[7]) * _cfg_f32(s[4])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[2]) * _cfg_f32(s[5])));
    _cfg_wr32((r0 + 0x20u), s[0]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x24u), s[3]);
    _cfg_wr32((r0 + 0x28u), s[1]);
    s[4] = _cfg_rd32(r0);
    s[6] = _cfg_rd32((r0 + 0x4u));
    s[5] = _cfg_rd32((r0 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[6]) * _cfg_f32(s[6])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[1] = _cfg_rd32(r3);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[5]) * _cfg_f32(s[5])));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_0036a5e0; }
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_0036a5e8; }
L_0036a5e0:;
    r0 = 0x0u;
    return r0;
L_0036a5e8:;
    s[5] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    s[3] = 0x3f800000u;
    r3 = r0;
    s[1] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[5]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    _cfg_wr32(r0, s[2]);
    s[2] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x4u), s[2]);
    s[2] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x8u), s[1]);
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[1]));
    s[1] = _cfg_rd32(r1);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_wr32(r1, s[1]);
    s[2] = _cfg_rd32((r1 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x4u), s[2]);
    s[3] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    _cfg_wr32((r1 + 0x8u), s[0]);
    s[8] = _cfg_rd32((r0 + 0x4u));
    s[7] = _cfg_rd32((r3 + 0x8u));
    s[6] = _cfg_rd32(r0);
    s[5] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[8]));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[7]));
    s[4] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - (_cfg_f32(s[2]) * _cfg_f32(s[6])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[0]) * _cfg_f32(s[8])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - (_cfg_f32(s[1]) * _cfg_f32(s[7])));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[3]);
    _cfg_wr32(_b + 4u, s[4]);
    _cfg_wr32(_b + 8u, s[5]);
    }
    r1 = _cfg_rd32((r0 + 0x3cu));
    r1 = (r1) | (0x800u);
    _cfg_wr32((r0 + 0x3cu), r1);
L_0036a674:;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d9050, 316)
extern "C" u32 __h18_lift_003d9050(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003d9050");
extern "C" u32 __h18_lift_003d9050(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x9u;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003d9084; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    _cfg_wr32((r4 + 0x8u), r0);
    if (C) { r0 = 0x0u; }
    if (C) { _cfg_wr32((r4 + 0x8u), r0); }
L_003d9084:;
    r0 = 0x44ea00u;
    r5 = 0xff7fu;
    s[17] = 0x3f800000u;
    s[18] = 0x43700000u;
    r0 = _cfg_rd32(r0);
    r1 = 0x0u;
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    s[19] = 0x43480000u;
    s[4] = 0x0u;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003d90c0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003d9160; }
    goto L_003d90e4;
L_003d90c0:;
    s[0] = s[19];
    s[1] = s[4];
    s[2] = s[17];
    s[3] = s[18];
    r3 = r5;
    r2 = r3;
    r0 = r5;
    r1 = r2;
    goto L_003d915c;
L_003d90e4:;
    s[16] = s[4];
    r3 = r5;
    s[2] = s[17];
    s[3] = s[18];
    r2 = r3;
    r1 = r2;
    s[1] = s[16];
    s[0] = 0x42c80000u;
    s[20] = 0x43960000u;
    r0 = r1;
    r0 = __h18_call_002c0b1c(r0, r1, r2, r3);
    r3 = r5;
    s[2] = s[17];
    s[3] = s[18];
    s[4] = s[16];
    r2 = r3;
    s[1] = s[16];
    s[0] = s[19];
    r1 = r2;
    r0 = r1;
    r0 = __h18_call_002c0b1c(r0, r1, r2, r3);
    r3 = r5;
    s[2] = s[17];
    s[3] = s[18];
    s[4] = s[16];
    r2 = r3;
    s[1] = s[16];
    s[0] = s[20];
    r1 = r2;
    r0 = r1;
L_003d915c:;
    r0 = __h18_call_002c0b1c(r0, r1, r2, r3);
L_003d9160:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    sp += 24u;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003dc3c8, 316)
extern "C" u32 __h18_lift_003dc3c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dc3c8");
extern "C" u32 __h18_lift_003dc3c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[424];
    _cfg_zero_sp(sp_buf, 424u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 424));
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
    sp = (sp) - (0x124u);
    r7 = r0;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r5 = 0x0u;
    r11 = 0x7cu;
    r9 = r5;
    r10 = (sp) + (0x80u);
    r8 = (r7) + (0x3000u);
    _cfg_wr32((sp + 0x100u), r0);
L_003dc3f0:;
    r0 = _cfg_rd32((r8 + 0x54u));
    r1 = (r11) + ((r5 << 3u));
    _cfg_wr32((sp + 0x108u), r9);
    _cfg_wr32((sp + 0x10cu), r9);
    _cfg_wr32((sp + 0x110u), r9);
    _cfg_wr32((sp + 0x114u), r9);
    r1 = _cfg_rd32((r0 + r1));
    r0 = _cfg_rd32((sp + 0x100u));
    r0 = __h18_call_003399ec(r0, r1, r2, r3);
    r1 = (r0) + (0x4u);
    r0 = (sp) + (0x108u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = ((r5 << 3u)) - (r5);
    r1 = 0x80u;
    r0 = (r0) + ((r0 << 2u));
    r4 = (r7) + ((r0 << 2u));
    r4 = (r4) + (0x3000u);
    r4 = (r4) + (0x70u);
    r0 = 0xffu;
    _cfg_wr8(r4, r0);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dc45c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r9);
L_003dc45c:;
    r1 = 0x80u;
    r0 = sp;
    _cfg_wr8((r4 + 0x88u), r9);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r6 = (sp) + (0x108u);
    r1 = 0x80u;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x400910u;
    r2 = r6;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = r10;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r6 = sp;
    r0 = r6;
    r1 = 0x2fu;
    r0 = __h18_call_00252520(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    /* nop */
    r0 = __h18_call_0024a964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003dc4e8; }
    r2 = 0x0u;
    r1 = (r4) + (0x4u);
    r0 = r6;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x88u));
    r0 = (r0) | (0x1u);
    _cfg_wr8((r4 + 0x88u), r0);
L_003dc4e8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003dc3f0; }
    sp = (sp) + (0x124u);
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

// DECOMP_FUNC(0x0037e2b4, 324)
extern "C" u32 __h18_lift_0037e2b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0037e2b4");
extern "C" u32 __h18_lift_0037e2b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x1u;
    _cfg_wr8(r0, r4);
    r1 = 0x2u;
    _cfg_wr8((r0 + 0x1u), r2);
    s[0] = 0x0u;
    _cfg_wr8((r0 + 0x2u), r1);
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), r4);
    _cfg_wr32((r0 + 0x10u), r4);
    _cfg_wr32((r0 + 0x14u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), r4);
    r3 = r1;
    _cfg_wr32((r0 + 0x20u), r4);
    r0 = (r0 + 0x20u);
    r1 = 0x14e560u;
    r2 = 0x10u;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r1 = 0x14e560u;
    r3 = 0x2u;
    r2 = 0x10u;
    r0 = (r0) + (0x20u);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r1 = 0x3f7558u;
    r3 = 0x2u;
    r2 = 0xcu;
    r0 = (r0) + (0x20u);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r1 = 0x17f5e8u;
    r3 = 0x2u;
    r2 = 0x8u;
    r0 = (r0) + (0x22cu);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r1 = 0x37e2a4u;
    r3 = 0x4u;
    r2 = 0x8u;
    r0 = (r0) + (0x10u);
    r0 = __h18_call_002c5f58(r0, r1, r2, r3);
    r0 = (r0) - (0x2a0u);
    s[0] = 0x3f800000u;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x8u), s[0]);
    _cfg_wr32((r0 + 0xcu), r4);
    _cfg_wr32((r0 + 0x10u), r4);
    _cfg_wr32((r0 + 0x14u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[0]);
    _cfg_wr32((r0 + 0x1cu), r4);
    _cfg_wr32((r0 + 0x20u), r4);
L_0037e384:;
    r2 = (r0) + ((r1 << 4u));
    r7 = (r2) + (0x24u);
    r2 = (r2) + (0x44u);
    _cfg_wr32(r7, s[0]);
    _cfg_wr32((r7 + 0x4u), s[0]);
    _cfg_wr32((r7 + 0x8u), r4);
    _cfg_wr32((r7 + 0xcu), r4);
    _cfg_wr32(r2, s[0]);
    _cfg_wr32((r2 + 0x4u), s[0]);
    r5 = (r0) + ((r1 << 2u));
    _cfg_wr32((r2 + 0x8u), r4);
    r6 = (r0) + ((r1 << 3u));
    _cfg_wr32((r2 + 0xcu), r4);
    r3 = 0x0u;
    r6 = (r6) + (0x290u);
    _cfg_wr32((r5 + 0x7cu), r4);
    r12 = r3;
    _cfg_wr32((r5 + 0x284u), r4);
    r1 = (r1) + (0x1u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0037e384; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037e018, 332)
extern "C" u32 __h18_lift_0037e018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037e018");
extern "C" u32 __h18_lift_0037e018(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[0] = 0x3f800000u;
    r5 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = 0x1u;
    s[16] = 0x0u;
    _cfg_wr32((r4 + 0x8u), s[0]);
    _cfg_wr32((r4 + 0xcu), s[0]);
    _cfg_wr32((r4 + 0x10u), s[16]);
    _cfg_wr32((r4 + 0x14u), s[16]);
    _cfg_wr32((r4 + 0x18u), s[0]);
    _cfg_wr32((r4 + 0x1cu), r5);
    _cfg_wr32((r4 + 0x20u), r5);
    _cfg_wr8((r4 + 0x24u), r0);
    _cfg_wr8((r4 + 0x25u), r0);
    _cfg_wr8((r4 + 0x26u), r5);
    _cfg_wr8((r4 + 0x27u), r5);
    _cfg_wr8((r4 + 0x40u), r5);
    _cfg_wr32((r4 + 0x44u), r5);
    _cfg_wr8((r4 + 0x48u), r5);
    _cfg_wr8((r4 + 0x49u), r5);
    _cfg_wr8((r4 + 0x4au), r5);
    _cfg_wr8((r4 + 0x4bu), r5);
    _cfg_wr8((r4 + 0x4cu), r5);
    _cfg_wr8((r4 + 0x4du), r5);
    r0 = (r4) + (0x54u);
    _cfg_wr32((r4 + 0x50u), r5);
    r0 = __h18_call_002a49d0(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x64u), r5);
    _cfg_wr32((r4 + 0x68u), s[16]);
    r1 = 0x7fu;
    _cfg_wr8((r4 + 0x6cu), r1);
    _cfg_wr8((r4 + 0x6du), r1);
    _cfg_wr16((r4 + 0x6eu), r5);
    _cfg_wr16((r4 + 0x70u), r5);
    _cfg_wr8((r4 + 0x72u), r5);
    _cfg_wr8((r4 + 0x73u), r5);
    _cfg_wr16((r4 + 0x74u), r5);
    _cfg_wr16((r4 + 0x76u), r5);
    _cfg_wr8((r4 + 0x78u), r5);
    _cfg_wr8((r4 + 0x79u), r5);
    _cfg_wr16((r4 + 0x7au), r5);
    _cfg_wr16((r4 + 0x7cu), r5);
    _cfg_wr8((r4 + 0x84u), r1);
    _cfg_wr8((r4 + 0x85u), r1);
    _cfg_wr8((r4 + 0x7eu), r5);
    _cfg_wr8((r4 + 0x7fu), r5);
    _cfg_wr16((r4 + 0x80u), r5);
    r0 = 0x2u;
    _cfg_wr16((r4 + 0x82u), r5);
    _cfg_wr8((r4 + 0x86u), r0);
    _cfg_wr8((r4 + 0x87u), r5);
    r2 = 0x40u;
    _cfg_wr8((r4 + 0x88u), r5);
    r3 = 0x3cu;
    _cfg_wr8((r4 + 0x89u), r2);
    _cfg_wr8((r4 + 0x8au), r3);
    r0 = 0xffu;
    _cfg_wr8((r4 + 0x8bu), r5);
    _cfg_wr8((r4 + 0x8cu), r0);
    _cfg_wr8((r4 + 0x8du), r0);
    _cfg_wr8((r4 + 0x8eu), r0);
    _cfg_wr8((r4 + 0x8fu), r0);
    _cfg_wr16((r4 + 0x90u), r0);
    _cfg_wr8((r4 + 0x92u), r1);
    _cfg_wr8((r4 + 0x93u), r5);
    _cfg_wr8((r4 + 0x94u), r5);
    _cfg_wr32((r4 + 0x98u), s[16]);
    _cfg_wr8((r4 + 0x95u), r5);
    _cfg_wr32((r4 + 0x9cu), s[16]);
    r0 = 0x0u;
    r1 = (~(0x0u));
L_0037e13c:;
    r2 = (r4) + ((r0 << 1u));
    r0 = (r0) + (0x2u);
    _cfg_wr16((r2 + 0xa0u), r1);
    _cfg_wr16((r2 + 0xa2u), r1);
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (N != V) { goto L_0037e13c; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038bfa8, 336)
extern "C" u32 __h18_lift_0038bfa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038bfa8");
extern "C" u32 __h18_lift_0038bfa8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r6 = r1;
    sp = (sp) - (0x5cu);
    r1 = 0x1u;
    _cfg_wr8(r0, r1);
    r0 = (r0 + 0x4u);
    r0 = __h18_call_002bb09c(r0, r1, r2, r3);
    r7 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r7);
    r4 = (r0) - (0x4u);
    _cfg_wr32((r0 + 0xcu), r7);
    r1 = r7;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x432fc8u;
    r5 = _cfg_rd32(r0);
    r0 = __h18_call_00123858(r0, r1, r2, r3);
    r2 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd32((r5 + 0x5a8u));
    r0 = (sp) + (0x4u);
    r0 = __h18_call_002347b8(r0, r1, r2, r3);
    r1 = (sp) + (0x4u);
    r0 = (sp) + (0x34u);
    r0 = __h18_call_003df470(r0, r1, r2, r3);
    r1 = (sp) + (0x34u);
    r3 = (sp) + (0x10u);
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
    r1 = (sp) + (0x10u);
    r2 = (r5) + (0x18u);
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
    r1 = (r5) + (0x7cu);
    r0 = _cfg_rd32((sp + 0x54u));
    _cfg_wr32((sp + 0x30u), r0);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_003542e8(r0, r1, r2, r3);
    { u32 _a = (sp + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { _cfg_wr8(r4, r7); }
    if (Z) { goto L_0038c07c; }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r1 = 0xc9213801u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = 0x67u; }
    if (Z) { goto L_0038c078; }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = 0x64u;
L_0038c078:;
    _cfg_wr8(r4, r0);
L_0038c07c:;
    r0 = (sp) + (0x4u);
    r0 = r0;
    sp = (sp) + (0x5cu);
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

// DECOMP_FUNC(0x003958a8, 340)
extern "C" u32 __h18_lift_003958a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003958a8");
extern "C" u32 __h18_lift_003958a8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x49f91cu;
    r1 = _cfg_rd8((r0 + 0x348u));
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = (r0) + (0x24u);
    if (!Z) { goto L_00395924; }
    r6 = 0x49f91cu;
    r0 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00395924; }
    r0 = _cfg_rd32((r5 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00395928; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00395924; }
    r0 = r5;
    r0 = __h18_call_00395828(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x4u));
    s[1] = _cfg_rd32((r5 + 0x10u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x4u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[1] = _cfg_rd32((r5 + 0x14u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x8u), s[0]);
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_rd32((r5 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xcu), s[0]);
L_00395924:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00395928:;
    r0 = _cfg_rd32((r6 + 0x25cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00395924; }
    r3 = 0x88888889u;
    r0 = _cfg_rd32((r4 + 0x34u));
    r2 = 0x0u;
    r1 = r0;
    { u64 _p = ((static_cast<u64>(r1) << 32) | static_cast<u64>(r2)) + static_cast<u64>(static_cast<s64>(static_cast<s32>(r3)) * static_cast<s64>(static_cast<s32>(r0))); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r2 = _cfg_asr32(r2, (_cfg_asr32(r1, 3u)) >= 32u ? 31u : (_cfg_asr32(r1, 3u)));
    r1 = (r2) - (_cfg_asr32(r1, 31u));
    r1 = (r1) - ((r1 << 4u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00395924; }
    r0 = 0x64u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    /* nop */
    if (C) { goto L_00395924; }
    r0 = 0x447e88u;
    r0 = _cfg_rd32(r0);
    r0 = (r0) + (0x1cu);
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x4u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00287d54(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r6 + 0x254u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00395924; }
    r0 = _cfg_rd32((r6 + 0x258u));
    r1 = (r4) + (0x4u);
    s[2] = 0x3eaaaaabu;
    _cfg_wr32((r5 + 0x20u), r0);
    r0 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_sub_f(r0, 0x3cu, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x3cu; }
    _cfg_wr32((r4 + 0x34u), r0);
    s[3] = _cfg_rd32((r4 + 0xcu));
    r0 = _cfg_rd32((r4 + 0x3cu));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = 0x1u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    r0 = __h18_call_001e2878(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x1cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r5 + 0x1cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b9b4c, 344)
extern "C" u32 __h18_lift_003b9b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003b9b4c");
extern "C" u32 __h18_lift_003b9b4c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x80u);
    r4 = r0;
    r0 = __h18_call_0022b90c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r7 = (r4) + (0xc00u);
    r5 = (r4) + (0xc00u);
    r6 = (r4) + (0xc00u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    r7 = (r7) + (0x1bcu);
    r5 = (r5) + (0x1b4u);
    r6 = (r6) + (0x1b8u);
    if (Z) { goto L_003b9bd4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003b9bcc; }
    r0 = _cfg_rd32((r4 + 0xdbcu));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003b9bcc; }
    r0 = _cfg_rd32((r4 + 0xdbcu));
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32(r7, r8);
    r0 = _cfg_rd32((r4 + 0xdb4u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32(r5, r8);
    r0 = _cfg_rd32((r4 + 0xdb8u));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r4 = (r4) + (0x28u);
    r0 = 0x5u;
    _cfg_wr32(r6, r8);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
L_003b9bcc:;
    sp = (sp) + (0x80u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003b9bd4:;
    r6 = 0x49fa1cu;
    _cfg_wr16((r6 + 0x64u), r8);
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r6 + 0x66u));
    r1 = (0x3b9becu) + (0x88u);
    r0 = sp;
    r3 = r2;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = sp;
    /* nop */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xdb4u), r0);
    r2 = _cfg_rd16s((r6 + 0x66u));
    r1 = (0x3b9c10u) + (0x7cu);
    r0 = sp;
    r3 = r2;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = sp;
    /* nop */
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    r1 = r0;
    _cfg_wr32((r4 + 0xdb8u), r0);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0xdbcu), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32(r5);
    r1 = (r6) + (0x68u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r2 = _cfg_rd32(r7);
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x2cu), r0);
    sp = (sp) + (0x80u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038d43c, 348)
extern "C" u32 __h18_lift_0038d43c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038d43c");
extern "C" u32 __h18_lift_0038d43c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r6 = r1;
    sp = (sp) - (0x5cu);
    r1 = 0x1u;
    _cfg_wr8(r0, r1);
    r0 = (r0 + 0x4u);
    r0 = __h18_call_002bb09c(r0, r1, r2, r3);
    r7 = 0x0u;
    _cfg_wr32((r0 + 0x8u), r7);
    r4 = (r0) - (0x4u);
    _cfg_wr32((r0 + 0xcu), r7);
    r1 = r7;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = 0x432fc8u;
    r5 = _cfg_rd32(r0);
    r0 = __h18_call_00123858(r0, r1, r2, r3);
    r2 = _cfg_rd32((r6 + 0x14u));
    r1 = _cfg_rd32((r5 + 0x5b0u));
    r0 = (sp) + (0x4u);
    r0 = __h18_call_003df544(r0, r1, r2, r3);
    r1 = (sp) + (0x4u);
    r0 = (sp) + (0x34u);
    r0 = __h18_call_003dfb10(r0, r1, r2, r3);
    r1 = (sp) + (0x34u);
    r2 = (sp) + (0x10u);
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
    r1 = (r5) + (0x400u);
    r1 = (r1) + (0x294u);
    r3 = (sp) + (0x10u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    _cfg_wr32(_b + 24u, s[6]);
    _cfg_wr32(_b + 28u, s[7]);
    }
    r2 = (r5) + (0x18u);
    r0 = _cfg_rd32((sp + 0x54u));
    _cfg_wr32(sp, r1);
    r1 = (r5) + (0x7cu);
    _cfg_wr32((sp + 0x30u), r0);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_00353c84(r0, r1, r2, r3);
    { u32 _a = (sp + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { _cfg_wr8(r4, r7); }
    if (Z) { goto L_0038d51c; }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r1 = 0xc9213801u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { r0 = 0x67u; }
    if (Z) { goto L_0038d518; }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = 0x64u;
L_0038d518:;
    _cfg_wr8(r4, r0);
L_0038d51c:;
    r0 = (sp) + (0x4u);
    r0 = r0;
    sp = (sp) + (0x5cu);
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

// DECOMP_FUNC(0x003ae638, 348)
extern "C" u32 __h18_lift_003ae638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003ae638");
extern "C" u32 __h18_lift_003ae638(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r10 = r1;
    r0 = 0x439c88u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x10u);
    r4 = _cfg_rd32((r0 + 0x20u));
L_003ae654:;
    r0 = 0x53u;
    r0 = (r6) * (r0);
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0xe100u);
    r0 = _cfg_rd16((r0 + 0xc4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ae68c; }
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0xcu, N, Z, C, V);
    if (N != V) { goto L_003ae654; }
L_003ae67c:;
    sp = (sp) + (0x10u);
    r0 = (~(0x0u));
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
L_003ae68c:;
    (void)_cfg_sub_f(r6, 0xcu, N, Z, C, V);
    if (C) { goto L_003ae67c; }
    r0 = 0x53u;
    r9 = 0x0u;
    r1 = (r6) * (r0);
    r0 = 0x2u;
    s[16] = 0x0u;
    r5 = (r4) + ((r1 << 2u));
    r8 = (r5) + (0xe100u);
    r7 = (r5) + (0xe000u);
    _cfg_wr16((r8 + 0xc4u), r0);
    _cfg_wr16((r8 + 0xc6u), r9);
    _cfg_wr32((r7 + 0x1c8u), s[16]);
    _cfg_wr8((r7 + 0x1ccu), r9);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    r3 = sp;
    r2 = r0;
    r1 = 0x0u;
    r0 = r3;
    r0 = __h18_call_0026330c(r0, r1, r2, r3);
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (r5) + (0xe000u);
    r0 = (r0) + (0x1d0u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r0 = (r5) + (0xe000u);
    r0 = (r0) + (0x1dcu);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32(r0, s[16]);
    r0 = (r5) + (0xe000u);
    r0 = (r0) + (0x1e8u);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r7 + 0x1f4u), r10);
    r0 = _cfg_rd32(r10);
    r0 = (r0) & ~(0x2000000u);
    _cfg_wr32(r10, r0);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003ae75c; }
    r0 = 0x5u;
    _cfg_wr8((r7 + 0x1ccu), r9);
    _cfg_wr16((r8 + 0xc4u), r0);
    r0 = _cfg_rd32((r7 + 0x1f4u));
    r2 = _cfg_rd32(r0);
    r2 = (r2) | (0x2000000u);
    _cfg_wr32(r0, r2);
    goto L_003ae77c;
L_003ae75c:;
    r0 = (r5) + (0xe000u);
    r0 = (r0) + (0xacu);
    r1 = 0xbu;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = (r5) + (0xe000u);
    r0 = (r0) + (0x138u);
    r1 = 0xcu;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
L_003ae77c:;
    sp = (sp) + (0x10u);
    r0 = r6;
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

// DECOMP_FUNC(0x003db880, 352)
extern "C" u32 __h18_lift_003db880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003db880");
extern "C" u32 __h18_lift_003db880(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = (r0) + (0x1c00u);
    r4 = (r4) + (0xfcu);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003db8a8; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003db8b0; }
L_003db8a8:;
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003db8b0:;
    r6 = 0x270fu;
    r0 = _cfg_rd32(r4);
    r5 = 0x0u;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003db8f8; }
    r0 = _cfg_rd32(r4);
    r1 = (0x3db8d8u) + (0x104u);
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003db8f8; }
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd16s((r0 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z && (N == V)) { r5 = r0; }
L_003db8f8:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x16u);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003db940; }
    r0 = _cfg_rd32(r4);
    r1 = (0x3db91cu) + (0xc0u);
    r0 = (r0) + (0x16u);
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003db940; }
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd16s((r0 + 0x26u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { (void)_cfg_sub_f(r0, r5, N, Z, C, V); }
    if (!Z && (N == V)) { r5 = r0; }
L_003db940:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x2cu);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003db988; }
    r0 = _cfg_rd32(r4);
    r1 = (0x3db964u) + (0x78u);
    r0 = (r0) + (0x2cu);
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003db988; }
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd16s((r0 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { (void)_cfg_sub_f(r0, r5, N, Z, C, V); }
    if (!Z && (N == V)) { r5 = r0; }
L_003db988:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x42u);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003db9d0; }
    r0 = _cfg_rd32(r4);
    r1 = (0x3db9acu) + (0x30u);
    r0 = (r0) + (0x42u);
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003db9d0; }
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd16s((r0 + 0x52u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { (void)_cfg_sub_f(r0, r5, N, Z, C, V); }
    if (!Z && (N == V)) { r5 = r0; }
L_003db9d0:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00379484, 356)
extern "C" u32 __h18_lift_00379484(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00379484");
extern "C" u32 __h18_lift_00379484(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r2 = 0x4216c8u;
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32(r0, r2);
    r2 = (r0) + (0xcu);
    r4 = 0x3cu;
    r5 = 0xfa0u;
    r12 = 0x64u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r12);
    }
    r5 = (r0) + (0x100u);
    s[1] = 0x3f000000u;
    r3 = 0x4d4668u;
    s[0] = 0x3ecccccdu;
    _cfg_wr32((r0 + 0x18u), s[1]);
    s[2] = 0x3f19999au;
    _cfg_wr32((r0 + 0x1cu), s[0]);
    _cfg_wr32((r0 + 0x20u), r3);
    _cfg_wr32((r0 + 0x24u), s[2]);
    _cfg_wr32((r0 + 0x28u), s[0]);
    _cfg_wr8((r0 + 0x2cu), r1);
    _cfg_wr8((r0 + 0x2du), r1);
    _cfg_wr32((r0 + 0x30u), r1);
    r12 = _cfg_rd32(r3);
    { u32 _a = (r3 + 0x4u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    _cfg_wr32((r0 + 0xe8u), r1);
    _cfg_wr32((r0 + 0x38u), r12);
    _cfg_wr32((r0 + 0xecu), r1);
    _cfg_wr32((r0 + 0xf0u), r1);
    _cfg_wr32((r0 + 0xf4u), r1);
    { u32 _a = (r0 + 0x3cu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = 0xbe0u;
    r4 = 0xe60u;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    }
    r12 = 0x820u;
    r3 = 0x4u;
    _cfg_wr32((r0 + 0x108u), r12);
    _cfg_wr8((r0 + 0x10du), r3);
    r2 = 0xa0u;
    r3 = (r0) + (0xa8u);
    _cfg_wr8((r0 + 0x10eu), r1);
    _cfg_wr32((r0 + 0xa4u), r2);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = (r0) + (0xb0u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = (r0) + (0xc8u);
    _cfg_wr32((r0 + 0xbcu), r1);
    _cfg_wr32((r0 + 0xc4u), r1);
    _cfg_wr32((r0 + 0xb8u), r2);
    _cfg_wr32((r0 + 0xc0u), r1);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr32((r0 + 0xd0u), r1);
    _cfg_wr32((r0 + 0xd4u), r1);
    _cfg_wr32((r0 + 0x44u), r1);
    _cfg_wr32((r0 + 0x54u), r1);
    _cfg_wr32((r0 + 0x64u), r1);
    _cfg_wr32((r0 + 0x68u), r1);
    _cfg_wr32((r0 + 0x84u), r1);
    _cfg_wr32((r0 + 0x94u), r1);
    _cfg_wr32((r0 + 0xd8u), r1);
    _cfg_wr32((r0 + 0x48u), r1);
    _cfg_wr32((r0 + 0x58u), r1);
    _cfg_wr32((r0 + 0x6cu), r1);
    _cfg_wr32((r0 + 0x70u), r1);
    _cfg_wr32((r0 + 0x88u), r1);
    _cfg_wr32((r0 + 0x98u), r1);
    _cfg_wr32((r0 + 0xdcu), r1);
    _cfg_wr32((r0 + 0x4cu), r1);
    _cfg_wr32((r0 + 0x5cu), r1);
    _cfg_wr32((r0 + 0x74u), r1);
    _cfg_wr32((r0 + 0x78u), r1);
    _cfg_wr32((r0 + 0x8cu), r1);
    _cfg_wr32((r0 + 0x9cu), r1);
    _cfg_wr32((r0 + 0xe0u), r1);
    _cfg_wr32((r0 + 0x50u), r1);
    _cfg_wr32((r0 + 0x60u), r1);
    _cfg_wr32((r0 + 0x7cu), r1);
    _cfg_wr32((r0 + 0x80u), r1);
    _cfg_wr32((r0 + 0x90u), r1);
    _cfg_wr32((r0 + 0xa0u), r1);
    _cfg_wr32((r0 + 0xe4u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003cbda4, 364)
extern "C" u32 __h18_lift_003cbda4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003cbda4");
extern "C" u32 __h18_lift_003cbda4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r0 = 0x434290u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e92c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r7 = 0x439ca8u; }
    if (Z || (N != V)) { r4 = 0x0u; }
    if (!Z && (N == V)) { goto L_003cbe20; }
L_003cbdcc:;
    r0 = _cfg_rd32(r7);
    r1 = r4;
    r0 = __h18_call_003aea58(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003cbe24; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003cbdcc; }
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_003af1a8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003cbe24; }
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x1080u), N, Z);
    if (!Z) { goto L_003cbe28; }
    r0 = __h18_call_00229a34(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003cbe28; }
L_003cbe20:;
    r0 = 0x0u;
L_003cbe24:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003cbe28:;
    r1 = _cfg_rd32(r5);
    r4 = 0x0u;
    r0 = r4;
    r12 = r1;
    r1 = (r1) + (0x1fc0u);
    r2 = _cfg_rd32(r1);
L_003cbe40:;
    r1 = (r0) + ((r0 << 4u));
    r1 = (r1) + ((r0 << 6u));
    r1 = (r2) + ((r1 << 3u));
    r3 = _cfg_rd32(r1);
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (Z) { goto L_003cbe70; }
    _cfg_logic_f((r3) & (0x40u), N, Z);
    if (!Z) { goto L_003cbe70; }
    r1 = (r1) + (0x100u);
    r1 = _cfg_rd16((r1 + 0xc6u));
    _cfg_logic_f((r1) & (0x10u), N, Z);
    if (!Z) { r4 = (r4) + (0x1u); }
L_003cbe70:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003cbe40; }
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (Z) { goto L_003cbe9c; }
    r1 = (r12) + (0x4000u);
    r1 = (r1) + (0x4a0u);
    r2 = _cfg_rd32(r1);
    r2 = (r2) & ~(0x10000000u);
    _cfg_wr32(r1, r2);
    goto L_003cbeb0;
L_003cbe9c:;
    r12 = (r12) + (0x4000u);
    r12 = (r12) + (0x4a0u);
    r0 = _cfg_rd32(r12);
    _cfg_logic_f((r0) & (0x10000000u), N, Z);
    if (Z) { goto L_003cbec8; }
L_003cbeb0:;
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_002298e8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003cbef8;
L_003cbec8:;
    r1 = _cfg_rd32(r12);
    r2 = 0x3c7u;
    r1 = (r1) | (0x10000000u);
    _cfg_wr32(r12, r1);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x84u));
    r0 = 0x434278u;
    r1 = (r1) * (r2);
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = (r0) + ((r1 << 2u));
    r1 = 0x1fu;
    _cfg_wr8((r0 + 0x9u), r1);
L_003cbef8:;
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

// DECOMP_FUNC(0x00359d8c, 364)
extern "C" u32 __h18_lift_00359d8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00359d8c");
extern "C" u32 __h18_lift_00359d8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r2;
    r4 = r0;
    r11 = r1;
    r0 = __h18_call_0035a01c(r0, r1, r2, r3);
    r2 = 0xc8e10be9u;
    r0 = 0x1u;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0x131u), r0);
    if (Z) { goto L_00359de8; }
    (void)_cfg_sub_f(r5, 0x70u, N, Z, C, V);
    if (!C) { goto L_00359de8; }
    (void)_cfg_sub_f(r5, 0x19000u, N, Z, C, V);
    if (C && !Z) { goto L_00359de8; }
    r0 = _cfg_rd16(r11);
    r10 = 0xe0e10bfdu;
    r1 = r11;
    r3 = (r0) - (0x6000u);
    r3 = _cfg_sub_f(r3, 0x60u, N, Z, C, V);
    if (!Z) { goto L_00359e2c; }
    r0 = _cfg_rd32((r1 + 0x4u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!C || Z) { goto L_00359df0; }
L_00359de8:;
    r0 = r2;
L_00359dec:;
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
L_00359df0:;
    r7 = _cfg_rd32((r1 + 0xcu));
    r8 = _cfg_rd32((r1 + 0x8u));
    r2 = (r7) + (r8);
    r2 = (r2) + (0x20u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (C && !Z) { r0 = 0xc8810befu; }
    if (C && !Z) { goto L_00359dec; }
    r2 = 0x70u;
    r0 = r4;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r6 = _cfg_sub_f(r8, 0x70u, N, Z, C, V);
    if (!Z) { r5 = (r11) + (0x70u); }
    if (Z) { goto L_00359e64; }
L_00359e24:;
    (void)_cfg_sub_f(r6, 0xcu, N, Z, C, V);
    if (C) { goto L_00359e34; }
L_00359e2c:;
    r0 = r10;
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
L_00359e34:;
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (r5) + (0x8u);
    r0 = r4;
    r9 = r2;
    r0 = __h18_call_0035a09c(r0, r1, r2, r3);
    r0 = (r9) + (0x3u);
    r0 = (r0) & ~(0x3u);
    r0 = (r0) + (0x8u);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (C && !Z) { r6 = (r6) - (r0); }
    if (C && !Z) { r5 = (r5) + (r0); }
    if (C && !Z) { goto L_00359e24; }
L_00359e64:;
    r1 = (r11) + (r8);
    r3 = (r4) + (0x13cu);
    r2 = 0x20u;
    r0 = (r1) + (r7);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32((r4 + 0x138u), r1); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { _cfg_wr32((r4 + 0x134u), r7); }
    if (Z) { _cfg_wr32((r4 + 0x134u), r0); }
    if (Z) { _cfg_wr32((r4 + 0x138u), r0); }
    r0 = 0x130u;
    r2 = 0x70u;
    r0 = _cfg_rd8s((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x0u; }
    if (Z) { goto L_00359ed0; }
L_00359ea8:;
    r3 = (r1) + ((r1 << 1u));
    r12 = (r2) + (0x8u);
    r2 = (r4) + ((r3 << 2u));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r2 = _cfg_rd32((r2 + 0x74u));
    r1 = (r1) + (0x1u);
    r2 = (r2) + (0x3u);
    r2 = (r2) & ~(0x3u);
    r2 = (r2) + (r12);
    if (!Z) { goto L_00359ea8; }
L_00359ed0:;
    r0 = _cfg_rd32((r4 + 0x134u));
    r1 = (r2) + (0x20u);
    r4 = (r4) + (0x4u);
    r0 = (r0) + (r1);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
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

// DECOMP_FUNC(0x003d74c4, 364)
extern "C" u32 __h18_lift_003d74c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d74c4");
extern "C" u32 __h18_lift_003d74c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = r1;
    r1 = _cfg_rd32((r0 + 0x680u));
    r4 = r0;
    r0 = 0x0u;
    r0 = __h18_call_00227414(r0, r1, r2, r3);
    r0 = (r4) + (0x400u);
    r1 = (r4) + (0x800u);
    r0 = (r0) + (0x3f4u);
    s[3] = _cfg_rd32(r1);
    s[6] = _cfg_rd32(r0);
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[4] = _cfg_rd32((r0 + 0x8u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[6]));
    s[5] = _cfg_rd32((r0 + 0x4u));
    r0 = (r4) + (0x400u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[4]));
    s[4] = _cfg_rd32((r0 + 0x3f4u));
    s[2] = _cfg_rd32((r1 + 0x4u));
    r1 = (r4) + (0x800u);
    r2 = (r4) + (0x830u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    r1 = (r1) + (0x24u);
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x3e8u), s[4]);
    s[3] = _cfg_rd32((r0 + 0x3f8u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x3ecu), s[3]);
    s[2] = _cfg_rd32((r0 + 0x3fcu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x3f0u), s[2]);
    s[3] = _cfg_rd32(r2);
    s[4] = _cfg_rd32(r1);
    s[5] = _cfg_rd32((r1 + 0x4u));
    s[6] = _cfg_rd32((r1 + 0x8u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[4]));
    r1 = (r4) + (0x800u);
    s[2] = _cfg_rd32((r2 + 0x4u));
    s[4] = _cfg_rd32((r1 + 0x24u));
    s[1] = _cfg_rd32((r2 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[6]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    _cfg_wr32((r1 + 0x18u), s[4]);
    s[3] = _cfg_rd32((r1 + 0x28u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r1 + 0x1cu), s[3]);
    s[2] = _cfg_rd32((r1 + 0x2cu));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[0])));
    _cfg_wr32((r1 + 0x20u), s[2]);
    r1 = (r0) + (0x3d4u);
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r1 = (r0) + (0x3c8u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x3d0u), s[1]);
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r1 = (r0) + (0x3b0u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x3c4u), s[1]);
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r1 = (r0) + (0x398u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x3acu), s[1]);
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r0 + 0x394u), s[1]);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
    r3 = (r0) + (0x400u);
    r3 = (r3) + (0x1acu);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    _cfg_wr32((r0 + 0x6d8u), r1);
    r1 = (r0) + (0x400u);
    s[0] = 0x0u;
    r1 = (r1) + (0x2ccu);
    _cfg_wr32((r0 + 0x6e0u), r2);
    _cfg_wr32((r1 + 0x8u), s[0]);
    _cfg_wr32((r1 + 0x4u), s[0]);
    _cfg_wr32(r1, s[0]);
    r2 = 0x0u;
    r1 = (r0) + (0x400u);
    _cfg_wr32((r0 + 0x810u), r2);
    r0 = _cfg_rd32((r0 + 0x634u));
    r1 = (r1) + (0x234u);
    r0 = (r0) | (0x1000u);
    _cfg_wr32(r1, r0);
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

// DECOMP_FUNC(0x003786b4, 372)
extern "C" u32 __h18_lift_003786b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003786b4");
extern "C" u32 __h18_lift_003786b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r1 = (sp) + (0x30u);
    r7 = r0;
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    r8 = _cfg_rd32(_b + 8u);
    }
    r4 = r2;
    r1 = _cfg_rd8((r3 + 0x4u));
    r9 = 0x0u;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r2 = 0x0u; }
    if (Z) { goto L_003786f4; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { r0 = 0xffu; }
    if (Z) { r2 = 0x1u; }
    if (!Z) { goto L_00378814; }
L_003786f4:;
    r1 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r12 = r1;
    if (!Z) { r1 = _cfg_rd8s(r0); }
    r10 = (~(0x0u));
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r12 = _cfg_rd32((r0 + 0x4u)); r0 = (r0 + 0x4u); }
    if (!Z) { r10 = _cfg_rd32((r0 + 0x4u)); }
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0xcu), r10);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r1 = (r7) + (0x88u);
    r0 = _cfg_rd16(r3);
    r2 = _cfg_rd16((r3 + 0x2u));
    r3 = r0;
    r0 = r6;
    r0 = __h18_call_0037a26c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { r5 = 0x1u; }
    if (Z) { goto L_00378764; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_0037875c; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_00378764; }
L_0037875c:;
    r5 = 0x0u;
    r8 = r5;
L_00378764:;
    r0 = 0x2bccu;
    r2 = (r6) + (0x2800u);
    r3 = 0x1u;
    r2 = (r2) + (0x1c8u);
    r0 = _cfg_rd32((r0 + r6));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003787b0; }
    r1 = 0x2bd0u;
    r1 = _cfg_rd32((r1 + r6));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003787b0; }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    }
    r3 = 0x200u;
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r7 + 0x4u));
    r0 = __h18_call_00150b50(r0, r1, r2, r3);
    r3 = r0;
    /* nop */
    goto L_003787d0;
L_003787b0:;
    _cfg_wr32((sp + 0x8u), r3);
    _cfg_wr32(sp, r9);
    _cfg_wr32((sp + 0x4u), r9);
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r7 + 0x4u));
    r3 = 0x200u;
    r0 = __h18_call_00150b50(r0, r1, r2, r3);
    r3 = r0;
L_003787d0:;
    r2 = r8;
    r1 = r5;
    r0 = r6;
    r0 = __h18_call_0037a2f4(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x10u));
    s[1] = 0x3c010204u;
    r0 = r6;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_00379b14(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x14u));
    r0 = r6;
    r0 = __h18_call_003797c0(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x15u));
    r0 = r6;
    r0 = __h18_call_002b50c8(r0, r1, r2, r3);
    r0 = r9;
L_00378814:;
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

// DECOMP_FUNC(0x003d618c, 372)
extern "C" u32 __h18_lift_003d618c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d618c");
extern "C" u32 __h18_lift_003d618c(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r4 = (r0) + (0x400u);
    r4 = (r4) + (0x384u);
    s[3] = _cfg_rd32(r1);
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    r3 = (r0) + (0x400u);
    r3 = (r3) + (0x308u);
    r6 = _cfg_rd32((r0 + 0x790u));
    s[2] = r5;
    r12 = _cfg_rd32((r0 + 0x77cu));
    s[1] = 0x0u;
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    _cfg_wr32(r3, s[2]);
    s[2] = _cfg_rd32((r1 + 0x4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((r3 + 0x4u), s[2]);
    s[2] = r6;
    s[3] = _cfg_rd32((r1 + 0x8u));
    r1 = (r0) + (0x400u);
    r1 = (r1) + (0x2e4u);
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    _cfg_wr32((r3 + 0x8u), s[2]);
    s[4] = _cfg_rd32(r2);
    s[7] = _cfg_rd32(r3);
    s[3] = _cfg_rd32((r2 + 0x4u));
    s[5] = _cfg_rd32((r3 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[7]));
    s[2] = _cfg_rd32((r2 + 0x8u));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[5]));
    s[6] = _cfg_rd32((r3 + 0x8u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[6]));
    s[6] = 0x3f800000u;
    s[5] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[4]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[7] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[5])));
    s[5] = _cfg_u32(_cfg_f32(s[6]) / _cfg_f32(s[7]));
    s[6] = _cfg_rd32((r3 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[5]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[5]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_rd32(r3);
    s[2] = _cfg_rd32((r3 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[0]));
    s[4] = r5;
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[6]));
    s[5] = _cfg_rd32(r3);
    s[4] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[4]));
    _cfg_wr32(r3, s[4]);
    s[4] = _cfg_rd32((r3 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[1]));
    s[2] = r12;
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    _cfg_wr32((r3 + 0x4u), s[4]);
    s[4] = r6;
    s[0] = r4;
    s[4] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[4]));
    _cfg_wr32((r3 + 0x8u), s[4]);
    s[4] = _cfg_rd32(r3);
    s[5] = _cfg_rd32(r1);
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32(r3, s[4]);
    s[4] = _cfg_rd32((r3 + 0x4u));
    s[5] = _cfg_rd32((r1 + 0x4u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r3 + 0x4u), s[4]);
    s[4] = _cfg_rd32((r3 + 0x8u));
    s[5] = _cfg_rd32((r1 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32((r3 + 0x8u), s[4]);
    r1 = (r0) + (0x400u);
    r1 = (r1) + (0x2ccu);
    s[0] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[3] = _cfg_rd32(r1);
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x2fcu);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_wr32(r0, s[2]);
    s[2] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x4u), s[1]);
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0x8u), s[0]);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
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

// DECOMP_FUNC(0x003538d4, 380)
extern "C" u32 __h18_lift_003538d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003538d4");
extern "C" u32 __h18_lift_003538d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x1cu);
    r6 = r2;
    r9 = r1;
    r8 = r0;
    r1 = (sp) + (0x8u);
    r0 = __h18_call_003df5a8(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00353a3c; }
    r0 = _cfg_rd32((sp + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0xc8813890u; }
    if (Z) { goto L_00353a3c; }
    r7 = 0x44e5f0u;
    r5 = 0x4d4000u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_003539a4; }
    if (!C || Z) { goto L_0035399c; }
L_00353920:;
    r2 = (r9) + ((r4 << 3u));
    r3 = 0x1u;
    r1 = (sp) + (0x10u);
    r0 = r8;
    r0 = __h18_call_003df5e0(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_00353a3c; }
    r0 = _cfg_rd8((sp + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r3 = 0x8cu; }
    if (Z) { goto L_00353974; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r3 = 0xdu; }
    if (Z) { goto L_00353974; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00353970; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r3 = 0x10u; }
    if (Z) { goto L_00353974; }
L_00353970:;
    r3 = 0x0u;
L_00353974:;
    r1 = _cfg_rd32((sp + 0x10u));
    r0 = _cfg_rd8((sp + 0x15u));
    r2 = (r3) | (0x40000u);
    r1 = (r1) & ~(0xf00000u);
    r3 = (r5) + ((r4 << 3u));
    r0 = (r0) | ((r1 << 8u));
    r4 = (r4) + (0x1u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (!C) { goto L_00353920; }
L_0035399c:;
    _cfg_wr32(r7, r6);
    goto L_00353a38;
L_003539a4:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_00353a34; }
L_003539b0:;
    r3 = 0x1u;
    r2 = (sp) + (0x10u);
    r1 = (sp) + (0xcu);
    r0 = r8;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_003df6a4(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_00353a3c; }
    r0 = _cfg_rd8((sp + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x8cu; }
    if (Z) { goto L_00353a08; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0xdu; }
    if (Z) { goto L_00353a08; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00353a04; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r1 = 0x10u; }
    if (Z) { goto L_00353a08; }
L_00353a04:;
    r1 = 0x0u;
L_00353a08:;
    r0 = _cfg_rd32((sp + 0x10u));
    r2 = _cfg_rd8((sp + 0x15u));
    r3 = (r5) + ((r4 << 3u));
    r0 = (r0) & ~(0xf00000u);
    r1 = (r1) | (0x40000u);
    r0 = (r2) | ((r0 << 8u));
    { u32 _a = r3; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((sp + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { goto L_003539b0; }
L_00353a34:;
    _cfg_wr32(r7, r0);
L_00353a38:;
    r0 = 0x0u;
L_00353a3c:;
    sp = (sp) + (0x1cu);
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

// DECOMP_FUNC(0x003e743c, 380)
extern "C" u32 __h18_lift_003e743c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e743c");
extern "C" u32 __h18_lift_003e743c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0x9cu);
    r6 = 0x0u;
    _cfg_wr8((sp + 0x8cu), r6);
    _cfg_wr8((sp + 0x8du), r6);
    _cfg_wr8((sp + 0x8eu), r6);
    _cfg_wr8((sp + 0x8fu), r6);
    _cfg_wr8((sp + 0x90u), r6);
    r0 = _cfg_rd32((r3 + 0x8u));
    r7 = r1;
    r5 = r3;
    _cfg_wr32(sp, r0);
    r4 = r2;
    r1 = (sp) + (0x80u);
    r0 = r7;
    { u32 _a = r5; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_003e6560(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e75a8; }
    r1 = _cfg_rd32((sp + 0x84u));
    r0 = r4;
    r0 = __h18_call_002a7d80(r0, r1, r2, r3);
    r1 = r0;
    r0 = (sp) + (0x78u);
    r0 = __h18_call_0037b384(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = (sp) + (0x4u);
    r0 = (sp) + (0x78u);
    r0 = __h18_call_003e66ec(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e75a8; }
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = 0x2u;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z && (N == V)) { r0 = r1; }
    r1 = (r5) + (0x14u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_0037fce8(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_003e75a8; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = _cfg_rd8((sp + 0x91u));
    s[1] = 0x35030c28u;
    _cfg_wr8((r4 + 0x126u), r0);
    _cfg_wr8((r4 + 0x127u), r1);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd8((sp + 0x92u));
    r0 = (r0) * (r0);
    r0 = (r1) * (r0);
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x100u), s[0]);
    r0 = _cfg_rd32((sp + 0x88u));
    _cfg_wr32((r4 + 0x10cu), r0);
    r1 = _cfg_rd8((sp + 0x8cu));
    r0 = (r4) + (0x90u);
    r0 = __h18_call_00379ea0(r0, r1, r2, r3);
    r1 = _cfg_rd8((sp + 0x8fu));
    r0 = (r4) + (0x90u);
    r0 = __h18_call_00379e08(r0, r1, r2, r3);
    r1 = _cfg_rd8((sp + 0x8du));
    r0 = (r4) + (0x90u);
    r0 = __h18_call_00379e28(r0, r1, r2, r3);
    r1 = _cfg_rd8((sp + 0x8eu));
    r0 = (r4) + (0x90u);
    _cfg_wr8((r0 + 0x18u), r1);
    r1 = _cfg_rd8((sp + 0x90u));
    r0 = (r4) + (0x90u);
    r0 = __h18_call_00235a4c(r0, r1, r2, r3);
    r0 = _cfg_rd8((sp + 0x93u));
    r1 = _cfg_rd32((r5 + 0x10u));
    s[1] = 0x3c820821u;
    r3 = 0x0u;
    r0 = (r0) + (r1);
    r0 = (r0) - (0x40u);
    s[0] = r0;
    r1 = (sp) + (0x4u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x104u), s[0]);
    r0 = _cfg_rd8((sp + 0x95u));
    _cfg_wr8((r4 + 0x128u), r0);
    r0 = _cfg_rd8((sp + 0x94u));
    _cfg_wr8((r4 + 0xcau), r0);
    r0 = _cfg_rd8((sp + 0x96u));
    _cfg_wr8((r4 + 0x129u), r0);
    r2 = _cfg_rd32((r5 + 0xcu));
    r0 = r4;
    r0 = __h18_call_0037ffec(r0, r1, r2, r3);
    r0 = r4;
L_003e75a8:;
    sp = (sp) + (0x9cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00377c20, 396)
extern "C" u32 __h18_lift_00377c20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00377c20");
extern "C" u32 __h18_lift_00377c20(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x2cu);
    r4 = r0;
    r9 = r1;
    r7 = 0x0u;
    r10 = _cfg_rd32((r1 + 0x4u));
    r8 = _cfg_rd32((sp + 0x54u));
    r0 = (~(0x0u));
    r1 = r7;
    { u32 _a = (sp + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = _cfg_rd32(r2);
    r0 = _cfg_rd32((r4 + 0xbcu));
    r5 = r2;
    r6 = r3;
    r0 = __h18_call_003e62f0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r9 + 0x9cu));
    r11 = r0; _cfg_logic_f(r11, N, Z);
    r0 = (sp) + (0x18u);
    r2 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r11);
    }
    if (Z) { goto L_00377c9c; }
    r0 = _cfg_rd32((r4 + 0xbcu));
    r2 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r6);
    r3 = _cfg_add_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r0) + (0xcu); }
    r0 = r11;
    r0 = __h18_call_0037c15c(r0, r1, r2, r3);
    r2 = r0; _cfg_logic_f(r2, N, Z);
    if (Z) { goto L_00377cac; }
    goto L_00377cbc;
L_00377c9c:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x7u; }
    if (Z) { goto L_00377da0; }
    goto L_00377cb8;
L_00377cac:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x8u; }
    if (Z) { goto L_00377da0; }
L_00377cb8:;
    r7 = 0x1u;
L_00377cbc:;
    r0 = _cfg_rd32((sp + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { goto L_00377ce8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00377ce0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00377ce8; }
L_00377ce0:;
    r0 = 0x0u;
    r8 = r0;
L_00377ce8:;
    r3 = _cfg_rd32(r6);
    r1 = (r4) + (0x10u);
    _cfg_wr8((sp + 0x4u), r0);
    _cfg_wr32(sp, r3);
    _cfg_wr32((sp + 0xcu), r1);
    _cfg_wr32((sp + 0x8u), r8);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x10u), r0);
    if (Z) { goto L_00377d44; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = sp;
    r1 = (sp) + (0x20u);
    _cfg_wr32((sp + 0x20u), r0);
    r0 = _cfg_rd32((r4 + 0xbcu));
    _cfg_wr32((sp + 0x24u), r0);
    r0 = (sp) + (0x18u);
    _cfg_wr32((sp + 0x28u), r0);
    r0 = r9;
    r0 = __h18_call_0038069c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00377d54;
L_00377d44:;
    r3 = sp;
    r1 = r11;
    r0 = r9;
    r0 = __h18_call_003808b0(r0, r1, r2, r3);
L_00377d54:;
    s[0] = _cfg_rd32((r5 + 0x10u));
    s[1] = 0x3c010204u;
    r0 = r9;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_00379b14(r0, r1, r2, r3);
    r1 = _cfg_rd8((r5 + 0x14u));
    r0 = r9;
    r0 = __h18_call_003797c0(r0, r1, r2, r3);
    r1 = _cfg_rd8((r5 + 0x15u));
    r0 = r9;
    r0 = __h18_call_002b50c8(r0, r1, r2, r3);
    r1 = _cfg_rd8((r6 + 0x8u));
    r0 = r9;
    r0 = __h18_call_00380654(r0, r1, r2, r3);
    r1 = _cfg_rd8s((r6 + 0x9u));
    r0 = r9;
    r0 = __h18_call_003807a4(r0, r1, r2, r3);
    r0 = 0x0u;
L_00377da0:;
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

// DECOMP_FUNC(0x003d7338, 396)
extern "C" u32 __h18_lift_003d7338(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d7338");
extern "C" u32 __h18_lift_003d7338(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r3);
    _cfg_wr32(sp + 16u, r4);
    _cfg_wr32(sp + 20u, lr);
    r12 = (r0) + (0x400u);
    r4 = 0x0u;
    lr = (r0) + (0x400u);
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[0]); _cfg_wr32(sp + 4u, s[1]);
    _cfg_wr32(sp + 8u, s[2]); _cfg_wr32(sp + 12u, s[3]);
    sp = (sp) - (0xcu);
    lr = (lr) + (0x314u);
    _cfg_wr32((r0 + 0x71cu), r2);
    _cfg_wr32((r0 + 0x724u), r3);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r4 = (r0) + (0x400u);
    r2 = _cfg_rd32((r0 + 0x634u));
    r4 = (r4) + (0x2ccu);
    r1 = (r0) + (0x5f0u);
    r2 = (r2) | (0x10000u);
    _cfg_wr32((r0 + 0x634u), r2);
    { u32 _b = r4;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    }
    r12 = (r12) + (0x324u);
    s[1] = 0x0u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    }
    r4 = (r0) + (0x400u);
    r4 = (r4) + (0x2e4u);
    r1 = 0x493530u;
    { u32 _b = r4;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r4 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r4);
    }
    r3 = _cfg_rd32((r0 + 0x77cu));
    r1 = _cfg_rd32((r0 + 0x788u));
    r4 = _cfg_rd32((r0 + 0x784u));
    s[0] = r3;
    s[2] = r1;
    r2 = _cfg_rd32((r0 + 0x790u));
    s[3] = r2;
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = r4;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    _cfg_wr32(sp, s[2]);
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x4u), s[1]);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x8u), r2);
    r1 = (sp) + (0xcu);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[1] = _cfg_rd32(r12);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    s[2] = r2;
    r2 = sp;
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x8u), s[1]);
    r0 = __h18_call_003d618c(r0, r1, r2, r3);
    sp = (sp) + (0x2cu);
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

// DECOMP_FUNC(0x003d88cc, 404)
//
// Restart/reset half of the result-panel animation state.
//
// The original span is 98 ARM instructions (0x003D88CC..0x003D8A50) followed
// by the three-word literal pool at 0x003D8A54: { +0.0f, 0x004342C8,
// 0x00493518 }.  The body is a leaf: no direct or indirect calls, no stack
// frame beyond `push {r4,r5,r6,r7}` / `pop {r4,r5,r6,r7}`, and no VFP
// arithmetic.  The only VFP instructions load and store the +0.0f literal.
//
// Contract recovered from the instruction stream and both static callers
// (0x00345F88 and 0x003D0554, which both pass r1 = 0):
//   * r0 is the work object; r2 is stored verbatim at +0x680.  r1 is never
//     read (the prologue immediately overwrites it).
//   * Bit 21 (0x00200000) of +0x634 is cleared on every path, before the
//     early test.  If bit 20 (0x00100000) is set the routine returns at once,
//     leaving every other field and both write-once globals untouched.
//   * Otherwise it snapshots the current animation samples into the
//     interpolation bases at +0x5F0/+0x620/+0x62C/+0x630 and in .bss, clears
//     the matching targets, previous-sample slots and phase counters,
//     publishes one word to 0x004342F4, zeroes 0x004342F8, stores 1 at
//     +0x684, stores the r2 argument at +0x680 and sets bit 4 (0x10) of
//     +0x634.
//   * The final `ldr r0,[r0,#0x634]; orr r0,r0,#0x10; str r0,[ip]` leaves the
//     new flag word in r0 on the completed path, while the early path leaves
//     the object pointer in r0.  Neither caller consumes r0, but the
//     reconstruction preserves it and the differential suite compares it.
//
// Offsets are kept as explicit fields because this file has no canonical view
// of the object.  The +0x634/+0x680/+0x684 roles agree with the ResultWork
// description in include/ui/ui_scene_extras.h and with the interpolation
// update at 0x003D58C4; the remaining phase fields are known only by offset.
namespace func_3d88cc {

constexpr u32 kClearPendingFlag = 0x00200000;  // bit 21, cleared on both paths
constexpr u32 kBlockedFlag = 0x00100000;       // bit 20, `tst`/`bne` gate
constexpr u32 kStartedFlag = 0x00000010;       // bit 4, set on completion

// Literal 0x004342C8: the routine writes its +0x2C and +0x30 slots.
constexpr u32 kGlobalSnapshotAddress = 0x004342F4;
constexpr u32 kGlobalScalarAddress = 0x004342F8;

// Literal 0x00493518: .bss animation tracks.  Each base is three f32 lanes;
// the matching target starts 0xC bytes later.
constexpr u32 kTrackABase = 0x00493518;
constexpr u32 kTrackATarget = 0x00493524;
constexpr u32 kTrackBBase = 0x00493530;
constexpr u32 kTrackBTarget = 0x0049353C;

struct ResultWorkView {
    u8 pad_000[0x5A4];
    f32 value_5a4;              // current scalar sample -> +0x62C
    u8 pad_5a8[0x04];
    f32 target_5ac[3];          // zeroed
    u8 pad_5b8[0x24];
    f32 target_5dc;             // zeroed
    u8 pad_5e0[0x08];
    f32 target_5e8;             // zeroed
    f32 target_5ec;             // zeroed
    f32 base_5f0[3];            // <- +0x6CC..+0x6D4
    u8 pad_5fc[0x24];
    f32 base_620;               // <- +0x698
    u8 pad_624[0x08];
    f32 base_62c;               // <- +0x5A4
    f32 base_630;               // <- +0x6A8
    u32 flags_634;              // bit 21 cleared, bit 20 gate, bit 4 set
    u8 pad_638[0x20];
    f32 value_658[3];           // current sample -> 0x00493518
    u8 pad_664[0x0C];
    u32 field_670;              // -> 0x004342F4
    u8 pad_674[0x0C];
    s32 field_680;              // <- r2 argument
    s32 field_684;              // <- 1
    u8 pad_688[0x10];
    f32 value_698;              // current sample -> +0x620
    u8 pad_69c[0x0C];
    f32 value_6a8;              // current sample -> +0x630
    u8 pad_6ac[0x0C];
    f32 field_6b8;              // zeroed
    u8 pad_6bc[0x10];
    f32 value_6cc[3];           // current sample -> +0x5F0
    u8 pad_6d8[0x0C];
    f32 value_6e4[3];           // current sample -> 0x00493530
    u8 pad_6f0[0xA4];
    u32 field_794;              // copied to +0x798
    u32 field_798;
    f32 field_79c;              // zeroed
    u8 pad_7a0[0x04];
    u32 field_7a4;              // zeroed
    u8 pad_7a8[0x04];
    u32 field_7ac;              // copied to +0x7B0
    u32 field_7b0;
    f32 field_7b4;              // zeroed
    u8 pad_7b8[0x04];
    u32 field_7bc;              // zeroed
    u8 pad_7c0[0x04];
    u32 field_7c4;              // copied to +0x7C8
    u32 field_7c8;
    f32 field_7cc;              // zeroed
    u32 field_7d0;              // copied to +0x7D4
    u32 field_7d4;
    f32 field_7d8;              // zeroed
    u8 pad_7dc[0x04];
    u32 field_7e0;              // zeroed
    u8 pad_7e4[0x04];
    u32 field_7e8[3];           // copied to +0x7F4
    u32 field_7f4[3];
    f32 field_800;              // zeroed
    f32 field_804;              // zeroed
    f32 field_808;              // zeroed
    u8 pad_80c[0x04];
    u32 field_810;              // zeroed
    u8 pad_814[0x04];
    u32 field_818[3];           // copied to +0x824
    u32 field_824[3];
    f32 field_830;              // zeroed
    f32 field_834;              // zeroed
    f32 field_838;              // zeroed
    u8 pad_83c[0x04];
    u32 field_840;              // zeroed
};

static_assert(offsetof(ResultWorkView, value_5a4) == 0x5A4);
static_assert(offsetof(ResultWorkView, base_5f0) == 0x5F0);
static_assert(offsetof(ResultWorkView, flags_634) == 0x634);
static_assert(offsetof(ResultWorkView, value_658) == 0x658);
static_assert(offsetof(ResultWorkView, field_680) == 0x680);
static_assert(offsetof(ResultWorkView, field_684) == 0x684);
static_assert(offsetof(ResultWorkView, value_698) == 0x698);
static_assert(offsetof(ResultWorkView, value_6cc) == 0x6CC);
static_assert(offsetof(ResultWorkView, value_6e4) == 0x6E4);
static_assert(offsetof(ResultWorkView, field_794) == 0x794);
static_assert(offsetof(ResultWorkView, field_840) == 0x840);
static_assert(sizeof(ResultWorkView) == 0x844);

}  // namespace func_3d88cc

extern "C" u32 func_003d88cc(u8* object, u32 /*unused*/, s32 value) {
    using namespace func_3d88cc;

    ResultWorkView* const ctx = reinterpret_cast<ResultWorkView*>(object);

    // 0x003D88D4..0x003D88E8: the pending bit is always cleared; the branch
    // tests bit 20 of the cleared word.
    const u32 flags = ctx->flags_634 & ~kClearPendingFlag;
    ctx->flags_634 = flags;
    if ((flags & kBlockedFlag) != 0) {
        return reinterpret_cast<u32>(object);
    }

    // 0x003D88F0..0x003D88F8: reset the scalar sample.
    ctx->field_6b8 = 0.0f;

    // 0x003D8904..0x003D892C: snapshot the four scalar phase samples.
    ctx->field_798 = ctx->field_794;
    ctx->field_7b0 = ctx->field_7ac;
    ctx->field_7d4 = ctx->field_7d0;
    ctx->field_7c8 = ctx->field_7c4;

    // 0x003D8930..0x003D8944: snapshot two three-word phase vectors.
    ctx->field_7f4[0] = ctx->field_7e8[0];
    ctx->field_7f4[1] = ctx->field_7e8[1];
    ctx->field_7f4[2] = ctx->field_7e8[2];
    ctx->field_824[0] = ctx->field_818[0];
    ctx->field_824[1] = ctx->field_818[1];
    ctx->field_824[2] = ctx->field_818[2];

    // 0x003D894C..0x003D8978: clear the per-phase timers.
    ctx->field_79c = 0.0f;
    ctx->field_7b4 = 0.0f;
    ctx->field_7d8 = 0.0f;
    ctx->field_7cc = 0.0f;
    ctx->field_808 = 0.0f;
    ctx->field_804 = 0.0f;
    ctx->field_800 = 0.0f;
    ctx->field_838 = 0.0f;
    ctx->field_834 = 0.0f;
    ctx->field_830 = 0.0f;

    // 0x003D897C..0x003D8990: clear the five phase counters.
    ctx->field_7a4 = 0;
    ctx->field_7bc = 0;
    ctx->field_7e0 = 0;
    ctx->field_810 = 0;
    ctx->field_840 = 0;

    // 0x003D8994..0x003D89B8: current samples become the interpolation bases;
    // one word is published to the global animation state.
    ctx->base_620 = ctx->value_698;
    *reinterpret_cast<u32*>(kGlobalSnapshotAddress) = ctx->field_670;
    ctx->base_630 = ctx->value_6a8;
    ctx->base_62c = ctx->value_5a4;

    // 0x003D89BC..0x003D89EC: the two three-lane samples become bases.
    ctx->base_5f0[0] = ctx->value_6cc[0];
    ctx->base_5f0[1] = ctx->value_6cc[1];
    ctx->base_5f0[2] = ctx->value_6cc[2];

    f32* const track_a_base = reinterpret_cast<f32*>(kTrackABase);
    track_a_base[0] = ctx->value_658[0];
    track_a_base[1] = ctx->value_658[1];
    track_a_base[2] = ctx->value_658[2];

    f32* const track_b_base = reinterpret_cast<f32*>(kTrackBBase);
    track_b_base[0] = ctx->value_6e4[0];
    track_b_base[1] = ctx->value_6e4[1];
    track_b_base[2] = ctx->value_6e4[2];

    // 0x003D89F0..0x003D8A10: clear the scalar targets and the three-lane
    // target block, plus the global scalar.
    ctx->target_5dc = 0.0f;
    *reinterpret_cast<f32*>(kGlobalScalarAddress) = 0.0f;
    ctx->target_5ec = 0.0f;
    ctx->target_5e8 = 0.0f;
    ctx->target_5ac[0] = 0.0f;
    ctx->target_5ac[1] = 0.0f;
    ctx->target_5ac[2] = 0.0f;

    // 0x003D8A14..0x003D8A30: clear both .bss track targets.
    f32* const track_a_target = reinterpret_cast<f32*>(kTrackATarget);
    track_a_target[0] = 0.0f;
    track_a_target[1] = 0.0f;
    track_a_target[2] = 0.0f;

    f32* const track_b_target = reinterpret_cast<f32*>(kTrackBTarget);
    track_b_target[0] = 0.0f;
    track_b_target[1] = 0.0f;
    track_b_target[2] = 0.0f;

    // 0x003D8A34..0x003D8A48: arm the animation and flag it as started.
    ctx->field_684 = 1;
    ctx->field_680 = value;
    const u32 updated = ctx->flags_634 | kStartedFlag;
    ctx->flags_634 = updated;
    return updated;
}

// DECOMP_FUNC(0x0038f950, 408)
//
// Initialises one screen work block (`ctx`).
//
// Layout established from the offsets of this body and its helpers:
//   ctx + 0x035C  0x20-byte sprite-group header (camp_func_002c3344/
//                 camp_func_002c32f8 write 0x20 bytes here)
//   ctx + 0x037C  first of 24 animated sprites, stride 0x8C
//   ctx + 0x109C  one extra sprite, exactly after those 24 entries
//   ctx + 0x11B0  sub-object reset by engine_func_002baacc; its +0x415
//                 byte (ctx + 0x15C5) is cleared again later
//   ctx + 0x17B0  object reset by unite_func_00233600
//   ctx + 0x1C30  u32 handle returned by AsdText_func_002bda1c
//
// The literal pool holds the shared constant block 0x003FF12C (bound into the
// group by camp_func_002c32f8) and the 24-byte, 0/1-valued label table at
// 0x003FF15C, which the original copies to its stack before the loop and reads
// there as signed bytes.
constexpr u32 kGroupOffset = 0x035C;
constexpr u32 kSpriteArrayOffset = 0x037C;
constexpr u32 kSpriteStride = 0x8C;
constexpr s32 kSpriteCount = 24;
constexpr u32 kExtraSpriteOffset = 0x109C;
constexpr u32 kInnerObjectOffset = 0x11B0;
constexpr u32 kInnerObjectTailByte = 0x415;
constexpr u32 kUniteObjectOffset = 0x17B0;
constexpr u32 kTextHandleOffset = 0x1C30;
constexpr u32 kSharedTableAddress = 0x003FF12C;
constexpr u32 kLabelTableAddress = 0x003FF15C;
constexpr u32 kGlobalObjectSlot = 0x00432FC8;
constexpr u32 kGlobalObjectByte = 0xB81;
constexpr u32 kSpriteType = 0x1D;
constexpr u32 kExtraSpriteLabel = 0x7D0;
constexpr s32 kFirstSpriteLabelDelta = 0x7D1;
constexpr u32 kPositionLabelBase = 0x7D5;
constexpr u32 kGroupStackWord = 0x0C;
constexpr u32 kPanel = 0x0B;
constexpr u32 kTextFlags = 0x320202FF;
constexpr u32 kTextColour = 0x646464FF;

extern "C" void camp_func_002c3344(void* group);
extern "C" u32 camp_func_002c32f8(
    void* group, u32 table, u32 count, u32 reg_word,
    u32 stack_0, u32 stack_1, u32 stack_2,
    u32 stack_3, u32 stack_4, u32 stack_5, u32 stack_6);
extern "C" u32 camp_func_002bdb2c(
    u8* sprite, u32 type, u32 index, const u8* group,
    u32 panel, f32 scale);
extern "C" u8* battle_func_002af854(u8* sprite, u32 index, u32 mode);
extern "C" void script_vm_func_00296154(void* dst, u32 arg1, u32 arg2);
extern "C" void engine_func_002baacc(u8* object);
extern "C" u8* AsdText_func_002bda1c(u32 arg);
extern "C" void script_vm_func_002bda10(void* object, u32 value);
extern "C" void ui_func_002bda00(void* object, u32 v1, u32 v2, f32 value);
extern "C" void unite_func_00233600(void* object);

extern "C" void engine_func_0038f950(u8* ctx) {
    camp_func_002c3344(ctx + kGroupOffset);

    camp_func_002c32f8(
        ctx + kGroupOffset,
        0,
        0,
        kSharedTableAddress,
        kGroupStackWord,
        0,
        0,
        0,
        0,
        0,
        0);

    camp_func_002bdb2c(
        ctx + kExtraSpriteOffset,
        kSpriteType,
        kExtraSpriteLabel,
        ctx + kGroupOffset,
        kPanel,
        1.0f);
    battle_func_002af854(ctx + kExtraSpriteOffset, 0, 0);

    // The original copies the six words at 0x003FF15C to its stack once,
    // before the loop, and then reads that snapshot as signed bytes.
    u32 label_bytes[6];
    const u32* const label_source =
        reinterpret_cast<const u32*>(kLabelTableAddress);
    for (u32 word = 0; word < 6; ++word) {
        label_bytes[word] = label_source[word];
    }
    const s8* const entry_ids = reinterpret_cast<const s8*>(label_bytes);

    for (s32 i = 0; i < kSpriteCount; ++i) {
        u8* const sprite = ctx + kSpriteArrayOffset + i * kSpriteStride;
        camp_func_002bdb2c(
            sprite,
            kSpriteType,
            static_cast<u32>(kFirstSpriteLabelDelta +
                             static_cast<s32>(entry_ids[i])),
            ctx + kGroupOffset,
            kPanel,
            1.0f);
        battle_func_002af854(sprite, 0, 0);
        script_vm_func_00296154(
            sprite, kSpriteType, kPositionLabelBase + static_cast<u32>(i));
    }

    engine_func_002baacc(ctx + kInnerObjectOffset);

    ctx[kInnerObjectOffset + kInnerObjectTailByte] = 0;

    u8* const global_object = *reinterpret_cast<u8**>(kGlobalObjectSlot);
    global_object[kGlobalObjectByte] = 0;

    u8** const text_slot = reinterpret_cast<u8**>(ctx + kTextHandleOffset);
    *text_slot = AsdText_func_002bda1c(0);
    script_vm_func_002bda10(*text_slot, kTextFlags);
    ui_func_002bda00(*text_slot, 0, kTextColour, 0.0f);

    unite_func_00233600(ctx + kUniteObjectOffset);
}

// DECOMP_FUNC(0x00360cd8, 420)
extern "C" u32 __h18_lift_00360cd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00360cd8");
extern "C" u32 __h18_lift_00360cd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    s[8] = _cfg_rd32(r1);
    s[9] = _cfg_rd32((r1 + 0x14u));
    s[1] = _cfg_rd32((r1 + 0x28u));
    s[10] = 0x0u;
    s[13] = _cfg_u32(_cfg_f32(s[8]) + _cfg_f32(s[9]));
    s[11] = 0x3f800000u;
    s[0] = 0x3f000000u;
    s[2] = _cfg_rd32((r1 + 0x24u));
    s[3] = _cfg_rd32((r1 + 0x18u));
    s[4] = _cfg_rd32((r1 + 0x8u));
    s[5] = _cfg_rd32((r1 + 0x20u));
    s[6] = _cfg_rd32((r1 + 0x10u));
    s[7] = _cfg_rd32((r1 + 0x4u));
    s[12] = _cfg_u32(_cfg_f32(s[13]) + _cfg_f32(s[1]));
    _cfg_vcmp_f(s[12], s[10], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00360d58; }
    s[1] = _cfg_u32(_cfg_f32(s[12]) + _cfg_f32(s[11]));
    s[8] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[7]));
    s[2] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0xcu), s[3]);
    s[0] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    _cfg_wr32(r0, s[0]);
    _cfg_wr32((r0 + 0x4u), s[2]);
    _cfg_wr32((r0 + 0x8u), s[1]);
    return r0;
L_00360d58:;
    _cfg_vcmp_f(s[9], s[8], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00360dc4; }
    _cfg_vcmp_f(s[1], s[9], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_00360e20; }
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[8]));
    s[1] = _cfg_u32(_cfg_f32(s[9]) - _cfg_f32(s[1]));
    s[8] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[11]));
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[8])));
    s[8] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_vcmp_f(s[1], s[10], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00360d98; }
    s[9] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[1] = s[9];
L_00360d98:;
    s[0] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[7]));
    _cfg_wr32((r0 + 0x4u), s[8]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr32(r0, s[1]);
    return r0;
L_00360dc4:;
    _cfg_vcmp_f(s[1], s[8], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_00360e20; }
    s[1] = _cfg_u32(_cfg_f32(s[9]) + _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[1]));
    s[8] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[11]));
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[8])));
    s[8] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_vcmp_f(s[1], s[10], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00360df8; }
    s[9] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[1] = s[9];
L_00360df8:;
    s[0] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[6]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[5]));
    _cfg_wr32(r0, s[8]);
    r1 = (r0) + (0x4u);
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    return r0;
L_00360e20:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[13]));
    s[8] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[11]));
    s[1] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[8])));
    s[8] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    _cfg_vcmp_f(s[1], s[10], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00360e44; }
    s[9] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[1] = s[9];
L_00360e44:;
    s[0] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[7]));
    s[4] = _cfg_u32(_cfg_f32(s[5]) + _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_wr32((r0 + 0x8u), s[8]);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    _cfg_wr32((r0 + 0xcu), s[0]);
    _cfg_wr32(r0, s[2]);
    _cfg_wr32((r0 + 0x4u), s[1]);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039bc48, 424)
extern "C" u32 __h18_lift_0039bc48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0039bc48");
extern "C" u32 __h18_lift_0039bc48(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = (r0) + (0x164u);
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x54u);
    r1 = (sp) + (0x48u);
    r0 = __h18_call_00231d4c(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r7 = 0x44ea00u;
    r2 = r0;
    r1 = 0x3u;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_002befdc(r0, r1, r2, r3);
    s[18] = 0x3f800000u;
    s[0] = s[18];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x288u);
    r6 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    s[0] = r0;
    s[1] = _cfg_rd32((sp + 0x48u));
    s[3] = _cfg_rd32((sp + 0x4cu));
    r0 = 0xd3u;
    r2 = 0x1cu;
    r1 = r2;
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r0);
    r0 = 0x2u;
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r3 = s[1];
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r1 = 0x111bu;
    r0 = 0x1cu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r1 = 0x404cf0u;
    r2 = 0x2du;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    s[16] = 0x0u;
    r1 = 0x2u;
    r0 = (sp) + (0x8u);
    s[0] = s[16];
    r0 = __h18_call_0028f758(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd32((r5 + 0xcu));
    r0 = _cfg_rd16s(r0);
    r1 = s[0];
    r0 = (r0) - (r1);
    r0 = (r0) + ((r0 >> 31u));
    r0 = _cfg_asr32(r0, (_cfg_asr32(r0, 1u)) >= 32u ? 31u : (_cfg_asr32(r0, 1u)));
    s[0] = r0;
    r0 = r6;
    s[17] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0x8u));
    s[1] = _cfg_rd32((sp + 0x48u));
    s[2] = _cfg_rd32((sp + 0x4cu));
    r0 = (r0) + (r1);
    s[0] = r0;
    r0 = _cfg_rd16s((r5 + 0xau));
    s[4] = s[18];
    s[3] = s[16];
    r2 = (sp) + (0x8u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[1] = r0;
    r0 = 0x44cdc8u;
    r1 = _cfg_rd32((r0 + 0xcu));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = 0x2u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    s[2] = s[16];
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = 0x3u;
    r0 = __h18_call_002bef88(r0, r1, r2, r3);
    s[0] = s[18];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = r6;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0xa86u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039bdcc; }
    r0 = r6;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r4 + 0xa84u), r0); }
L_0039bdcc:;
    sp = (sp) + (0x54u);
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

// DECOMP_FUNC(0x00354660, 440)
extern "C" u32 __h18_lift_00354660(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("engine_func_00354660");
extern "C" u32 __h18_lift_00354660(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    sp = (sp) - (0x8u);
    r6 = r2;
    r9 = r1;
    r7 = _cfg_rd32((sp + 0x28u));
    r10 = r0;
    r8 = r3;
    (void)_cfg_sub_f(r7, 0x14u, N, Z, C, V);
    if (C && !Z) { r1 = 0xe061389cu; }
    if (C && !Z) { goto L_003547c8; }
    r0 = _cfg_rd32(r9);
    r1 = 0x4u;
    r0 = __h18_call_00239fac(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00354788; }
    r5 = 0x4c7030u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_0035472c; }
L_003546ac:;
    r0 = _cfg_rd8((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x8cu; }
    if (Z) { goto L_003546e0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0xdu; }
    if (Z) { goto L_003546e0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003546dc; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x10u; }
    if (Z) { goto L_003546e0; }
L_003546dc:;
    r0 = 0x0u;
L_003546e0:;
    r2 = _cfg_rd32(r6);
    r3 = _cfg_rd8((r6 + 0x5u));
    r12 = (r0) | (0x40000u);
    r2 = (r2) & ~(0xf00000u);
    r0 = (r5) + ((r4 << 5u));
    r2 = (r3) | ((r2 << 8u));
    r3 = (r0) + (0x48u);
    r1 = (r4) + ((r4 << 3u));
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = _cfg_rd32((r8 + (r1 << 2u)));
    r1 = (r8) + ((r1 << 2u));
    r1 = (r1) + (0x4u);
    _cfg_wr32((r0 + 0x50u), r2);
    r0 = (r0 + 0x50u);
    r0 = (r0) + (0x4u);
    r2 = 0x14u;
    r0 = __h18_call_002bab5c(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (!C) { goto L_003546ac; }
L_0035472c:;
    _cfg_wr32((r5 + 0x44u), r7);
    r0 = __h18_call_002b5f84(r0, r1, r2, r3);
    r2 = _cfg_rd32(r9);
    r1 = sp;
    r0 = __h18_call_0023a270(r0, r1, r2, r3);
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    /* nop/hint */
    if (!Z) { goto L_00354788; }
    r0 = _cfg_rd32(sp);
    r2 = 0x44u;
    r1 = (r0) + (0x54u);
    r0 = r5;
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r1 = 0x4c7000u;
    r2 = 0x0u;
    r0 = _cfg_rd8((r0 + 0x98u));
    _cfg_wr8((r5 + 0x2c8u), r0);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_0023a11c(r0, r1, r2, r3);
    r2 = (r0 >> 31u); _cfg_logic_f(r2, N, Z);
    /* nop/hint */
    if (Z) { goto L_0035479c; }
L_00354788:;
    r1 = r0;
    r0 = r10;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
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
L_0035479c:;
    /* nop/hint */
    r0 = __h18_call_002c57b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003547c0; }
    r0 = __h18_call_002c57a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003547d4; }
L_003547c0:;
    r1 = 0xc9413891u;
    r0 = r10;
L_003547c8:;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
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
L_003547d4:;
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd8((r0 + 0x98u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003547f4; }
    r1 = _cfg_rd8((r5 + 0x2c8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x1u; }
    if (!Z) { _cfg_wr8((r0 + 0x98u), r1); }
L_003547f4:;
    r1 = 0x4c7000u;
    r0 = r10;
    r0 = __h18_call_0023a068(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x00340d0c, 444)
extern "C" u32 __h18_lift_00340d0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00340d0c");
extern "C" u32 __h18_lift_00340d0c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x28u);
    r6 = 0x0u;
    r4 = r0;
    s[0] = 0x0u;
    r5 = r3;
    _cfg_wr32((r0 + 0x10u), s[0]);
    _cfg_wr32((r0 + 0x14u), s[0]);
    _cfg_wr8((r0 + 0x1cu), r6);
    _cfg_wr8((r0 + 0x1du), r6);
    r0 = _cfg_rd32((r0 + 0x4u));
    r9 = r1;
    r12 = 0x8u;
    r1 = r12;
    r3 = _cfg_rd32((r0 + 0x10u));
    r0 = 0x3u;
    r7 = 0x1u;
    r8 = _cfg_rd16((r3 + 0x24u));
L_00340d54:;
    r10 = ((r0) >= 32u ? 0u : ((r7) << ((r0) & 31u)));
    (void)_cfg_sub_f(r8, r10, N, Z, C, V);
    if (N == V) { goto L_00340d68; }
    r12 = ((r0) >= 32u ? 0u : ((r7) << ((r0) & 31u)));
    goto L_00340d74;
L_00340d68:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (N != V) { goto L_00340d54; }
L_00340d74:;
    r3 = _cfg_rd16((r3 + 0x26u));
    r0 = 0x3u;
L_00340d7c:;
    r8 = ((r0) >= 32u ? 0u : ((r7) << ((r0) & 31u)));
    (void)_cfg_sub_f(r3, r8, N, Z, C, V);
    if (N == V) { goto L_00340db4; }
    r1 = ((r0) >= 32u ? 0u : ((r7) << ((r0) & 31u)));
    (void)_cfg_sub_f(r1, 0x200u, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0x200u; }
L_00340d94:;
    (void)_cfg_sub_f(r12, 0x200u, N, Z, C, V);
    if (!Z && (N == V)) { r12 = 0x200u; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00340de8; }
    r0 = _cfg_rd16((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0xfu, N, Z, C, V);
    if (!Z) { goto L_00340dd0; }
    goto L_00340dc4;
L_00340db4:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (N != V) { goto L_00340d7c; }
    goto L_00340d94;
L_00340dc4:;
    r1 = 0x200u;
    r12 = r1;
    _cfg_wr8((r4 + 0x1cu), r7);
L_00340dd0:;
    r0 = _cfg_rd16((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x10u, N, Z, C, V);
    if (!Z) { goto L_00340de8; }
    r0 = _cfg_rd8((r5 + 0x98u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr8((r4 + 0x1du), r7); }
L_00340de8:;
    r3 = 0x8033u;
    r0 = 0x81a5u;
    r8 = (sp) + (0x4u);
    _cfg_wr32(sp, r3);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r2 = r9;
    r3 = 0x1908u;
    r0 = r12;
    r0 = __h18_call_002d595c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    /* nop */
    r0 = __h18_call_002c31d8(r0, r1, r2, r3);
    r2 = 0x2020000u;
    r3 = (sp) + (0x18u);
    { u32 _a = (sp + 0x10u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    _cfg_wr32((sp + 0xcu), r6);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r6);
    }
    r1 = r0;
    _cfg_wr8((sp + 0x24u), r6);
    _cfg_wr32((sp + 0x20u), r6);
    _cfg_wr8((sp + 0x25u), r7);
    r2 = _cfg_rd32((r4 + 0x8u));
    r0 = (sp) + (0xcu);
    r2 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((sp + 0x1cu), r2);
    r2 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r2 + 0xcu));
    r2 = _cfg_rd32((r2 + 0x34u));
    r2 = (r2) & (0xffu);
    _cfg_wr32((sp + 0x20u), r2);
    r2 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r2 + 0xcu));
    r2 = _cfg_rd32((r2 + 0x14u));
    _cfg_wr32((sp + 0x10u), r2);
    r2 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r2 + 0xcu));
    r2 = _cfg_rd32((r2 + 0x18u));
    _cfg_wr32((sp + 0xcu), r2);
    r0 = __h18_call_0036ee9c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r0);
    /* nop */
    r0 = __h18_call_002c31d8(r0, r1, r2, r3);
    r1 = r0;
    r2 = r6;
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002bd688(r0, r1, r2, r3);
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_00340a08(r0, r1, r2, r3);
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
    return r0;
}

// DECOMP_FUNC(0x0036b3ac, 452)
extern "C" u32 __h18_lift_0036b3ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0036b3ac");
extern "C" u32 __h18_lift_0036b3ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r1 = _cfg_rd32((r0 + 0xcu));
    r4 = r3;
    sp = (sp) - (0x40u);
    r3 = (r1) + (0x8u);
    r5 = _cfg_rd32((r1 + 0x4u));
    r12 = (sp) + (0xcu);
    { u32 _b = r3;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    _cfg_logic_f((r5) & (0x7u), N, Z);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r3 = _cfg_rd32((r0 + 0xcu));
    r3 = (r3) + (0x14u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    }
    if (Z) { goto L_0036b46c; }
    r1 = r2;
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002a89cc(r0, r1, r2, r3);
    r0 = 0x1u;
    r0 = (r0) & ~(r5); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0036b414; }
    r2 = (sp) + (0xcu);
    r1 = (sp) + (0x18u);
    r0 = r2;
    r0 = __h18_call_002a8a58(r0, r1, r2, r3);
L_0036b414:;
    r0 = 0x2u;
    r0 = (r0) & ~(r5); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0036b430; }
    r2 = sp;
    r1 = (sp) + (0x18u);
    r0 = r2;
    r0 = __h18_call_002a8a58(r0, r1, r2, r3);
L_0036b430:;
    r0 = 0x4u;
    r0 = (r0) & ~(r5); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0036b46c; }
    s[1] = _cfg_rd32(r4);
    s[0] = _cfg_rd32(sp);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(sp, s[0]);
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x4u), s[0]);
    s[1] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x8u), s[0]);
L_0036b46c:;
    s[2] = _cfg_rd32(sp);
    s[1] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_rd32((sp + 0x8u));
    s[10] = 0x3f800000u;
    s[9] = _cfg_rd32((sp + 0x10u));
    s[12] = _cfg_rd32((sp + 0x14u));
    s[11] = _cfg_rd32((sp + 0xcu));
    r0 = (r6) + (0x10u);
    { u32 _b = r4;
    s[8] = _cfg_rd32(_b + 0u);
    r4 = _b + 4u;
    }
    { u32 _b = r4;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    }
    s[4] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[5] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[0])));
    s[3] = _cfg_u32(_cfg_f32(s[10]) / _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[1]));
    s[5] = _cfg_u32(_cfg_f32(s[12]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[2]));
    s[13] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - (_cfg_f32(s[12]) * _cfg_f32(s[2])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - (_cfg_f32(s[11]) * _cfg_f32(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[9]) * _cfg_f32(s[0])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[6]) * _cfg_f32(s[2])));
    s[9] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[4]));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[7]) * _cfg_f32(s[1])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[5]) * _cfg_f32(s[5])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[11] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[9])));
    s[9] = _cfg_u32(_cfg_f32(s[10]) / _cfg_f32(s[11]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[9]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[9]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[9]));
    _cfg_wr32((r6 + 0x8u), s[3]);
    s[9] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[10] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    s[11] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[12] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[4]));
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    }
    _cfg_wr32((r6 + 0x20u), s[0]);
    _cfg_wr32((r6 + 0x24u), s[2]);
    _cfg_wr32((r6 + 0x28u), s[1]);
    s[9] = _cfg_u32(_cfg_f32(s[9]) - (_cfg_f32(s[1]) * _cfg_f32(s[5])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) - (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) - (_cfg_f32(s[2]) * _cfg_f32(s[4])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[6]) * _cfg_f32(s[5])));
    s[4] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[9]));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[9]);
    _cfg_wr32(_b + 4u, s[10]);
    _cfg_wr32(_b + 8u, s[11]);
    }
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[7]) * _cfg_f32(s[3])));
    s[3] = _cfg_u32((-_cfg_f32(s[13])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[6]) * _cfg_f32(s[10])));
    s[0] = _cfg_u32((-_cfg_f32(s[12])));
    _cfg_wr32((r6 + 0xcu), s[0]);
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[7]) * _cfg_f32(s[11])));
    s[0] = _cfg_u32((-_cfg_f32(s[4])));
    _cfg_wr32((r6 + 0x1cu), s[0]);
    _cfg_wr32((r6 + 0x2cu), s[3]);
    sp = (sp) + (0x40u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e0368, 456)
extern "C" u32 __h18_lift_003e0368(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e0368");
extern "C" u32 __h18_lift_003e0368(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r0;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_003e0388; }
    r0 = _cfg_rd32((r4 + 0x20u));
    r2 = 0x1u;
    r0 = __h18_call_00226690(r0, r1, r2, r3);
L_003e0388:;
    r1 = _cfg_rd32((r4 + 0x16u));
    r2 = _cfg_rd8((r4 + 0x19u));
    r1 = (r1) & ~(0xff000000u);
    r2 = (r1) | ((r2 << 24u));
    r1 = 0xf0091u;
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_ror32(r1, 16u);
    r1 = 0xf0092u;
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V); }
    if (Z) { goto L_003e04b4; }
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (!Z) { r2 = 0x0u; }
    if (Z) { goto L_003e04b4; }
L_003e03d4:;
    r3 = _cfg_rd8((r4 + 0xbu));
    r12 = _cfg_rd8((r4 + 0x8u));
    r2 = (r2 << 2u);
    r5 = _cfg_rd8((r4 + 0xau));
    (void)_cfg_sub_f(r12, 0xcu, N, Z, C, V);
    r2 = (r2) | ((r3 << 1u));
    if (Z) { r3 = 0x2u; }
    if (!Z) { r3 = 0x0u; }
    r12 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V); }
    r2 = (r2) | ((r3 << 4u));
    r2 = (r2) | ((r12 << 8u));
    if (Z) { r1 = 0x1u; }
    if (!Z) { r1 = 0x0u; }
    r2 = (r2) | ((r5 << 12u));
    r2 = (r2) | ((r1 << 24u));
    r1 = 0xf0093u;
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    r3 = 0xf0094u;
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r2 = _cfg_rd8((r4 + 0xcu));
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003e04d8; }
    s[1] = _cfg_rd32((r4 + 0x10u));
    s[2] = 0x0u;
    r2 = s[1];
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_003e04c8; }
    r2 = (r2 << 1u);
    r12 = 0xffu;
    (void)_cfg_sub_f(r12, (r2 >> 24u), N, Z, C, V);
    if (Z) { goto L_003e04c8; }
    r2 = 0x45800000u;
    s[0] = 0x41800000u;
    s[4] = 0x43800000u;
    s[3] = 0x45800000u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[2]; }
    if (!Z && (N == V)) { goto L_003e04bc; }
    r1 = s[0];
    (void)_cfg_sub_f(r1, 0x46000000u, N, Z, C, V);
    if (N != V) { r1 = s[0]; }
    if (N == V) { s[0] = 0x45fff800u; }
    if (N != V) { (void)_cfg_sub_f(r1, r2, N, Z, C, V); }
    if (N != V) { goto L_003e04bc; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = s[0];
    goto L_003e04c8;
L_003e04b4:;
    r2 = 0x1u;
    goto L_003e03d4;
L_003e04bc:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = s[0];
L_003e04c8:;
    r2 = _cfg_rd8((r4 + 0x15u));
    r12 = _cfg_rd8((r4 + 0x14u));
    r1 = (r1) | ((r2 << 16u));
    r1 = (r1) | ((r12 << 24u));
L_003e04d8:;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    r0 = _b + 8u;
    }
    r3 = _cfg_rd32(r4);
    r2 = 0xf0095u;
    r3 = (r3 >> 3u);
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    r1 = (r2) + (0x1u);
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    r2 = _cfg_rd8((r4 + 0x8u));
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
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

// DECOMP_FUNC(0x0037e5e0, 464)
extern "C" u32 __h18_lift_0037e5e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037e5e0");
extern "C" u32 __h18_lift_0037e5e0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    sp = (sp) - (0x14u);
    r0 = _cfg_rd32((r0 + 0x98u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037e790; }
    r0 = _cfg_rd8((r6 + 0x91u));
    s[3] = _cfg_rd32((r6 + 0x18u));
    s[4] = _cfg_rd32((r6 + 0x88u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!C || Z) { r0 = (r0) - (0x3fu); }
    s[16] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    if (C && !Z) { r0 = (r0) - (0x40u); }
    s[3] = r0;
    s[21] = 0x0u;
    s[2] = 0x3c820821u;
    s[4] = _cfg_rd32((r6 + 0x60u));
    s[0] = s[21];
    r0 = _cfg_rd8((r6 + 0x92u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[23] = _cfg_rd32((r6 + 0x14u));
    s[1] = 0x3f800000u;
    (void)_cfg_sub_f(r0, 0x3fu, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    s[3] = _cfg_rd32((r6 + 0x1cu));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[17] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[0]));
    if (C && !Z) { goto L_0037e668; }
    s[3] = r0;
    s[0] = s[21];
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[3]) * _cfg_f32(s[2])));
    goto L_0037e680;
L_0037e668:;
    r0 = (r0) + (0x1u);
    s[2] = r0;
    s[0] = s[21];
    s[3] = 0x3c800000u;
    s[2] = _cfg_u32(static_cast<float>(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
L_0037e680:;
    r0 = _cfg_rd8((r6 + 0x93u));
    s[4] = _cfg_rd32((r6 + 0x20u));
    s[22] = 0x3c010204u;
    s[2] = r0;
    s[3] = _cfg_rd32((r6 + 0x30u));
    r0 = _cfg_rd8((r6 + 0x94u));
    r9 = _cfg_rd8((r6 + 0x2cu));
    s[24] = _cfg_rd32((r6 + 0x24u));
    s[20] = _cfg_rd32((r6 + 0x28u));
    s[18] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[0]));
    s[0] = _cfg_u32(static_cast<float>(s[2]));
    _cfg_wr8(sp, r0);
    r0 = _cfg_rd8((r6 + 0x95u));
    r4 = 0x0u;
    r7 = (sp) + (0x8u);
    r8 = sp;
    _cfg_wr8((sp + 0x1u), r0);
    s[1] = _cfg_u32((-_cfg_f32(s[1])) + (_cfg_f32(s[0]) * _cfg_f32(s[22])));
    s[19] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
L_0037e6cc:;
    r0 = _cfg_rd8((r8 + r4));
    r5 = (r7) + ((r4 << 2u));
    r1 = (r4) & (0xffu);
    s[0] = r0;
    r0 = r6;
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = s[21];
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[22])));
    _cfg_wr32(r5, s[0]);
    r0 = __h18_call_003e7430(r0, r1, r2, r3);
    s[1] = _cfg_rd32(r5);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(r5, s[0]);
    if (N != V) { goto L_0037e6cc; }
    r0 = _cfg_rd32((r6 + 0x98u));
    r1 = _cfg_rd8((r6 + 0x34u));
    s[0] = s[20];
    _cfg_wr8((r0 + 0x124u), r1);
    r0 = _cfg_rd32((r6 + 0x98u));
    r1 = _cfg_rd8((r6 + 0x35u));
    _cfg_wr8((r0 + 0x125u), r1);
    r0 = _cfg_rd32((r6 + 0x98u));
    r1 = r9;
    _cfg_wr32((r0 + 0xccu), s[23]);
    r0 = _cfg_rd32((r6 + 0x98u));
    _cfg_wr32((r0 + 0xd0u), s[16]);
    r0 = _cfg_rd32((r6 + 0x98u));
    _cfg_wr32((r0 + 0xd4u), s[17]);
    r0 = _cfg_rd32((r6 + 0x98u));
    _cfg_wr32((r0 + 0xdcu), s[24]);
    r0 = _cfg_rd32((r6 + 0x98u));
    r0 = __h18_call_0037fd88(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x98u));
    _cfg_wr32((r0 + 0xe4u), s[19]);
    r0 = _cfg_rd32((r6 + 0x98u));
    s[0] = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((r0 + 0xe8u), s[0]);
    r0 = _cfg_rd32((r6 + 0x98u));
    s[0] = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((r0 + 0xecu), s[0]);
    r0 = _cfg_rd32((r6 + 0x98u));
    _cfg_wr32((r0 + 0xd8u), s[18]);
    r0 = _cfg_rd32((r6 + 0x98u));
    r6 = (r6) + (0x78u);
    { u32 _b = r6;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r0 = (r0) + (0xacu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
L_0037e790:;
    sp = (sp) + (0x14u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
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

// DECOMP_FUNC(0x003db5d0, 472)
extern "C" u32 __h18_lift_003db5d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003db5d0");
extern "C" u32 __h18_lift_003db5d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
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
    r6 = (r0) + (0x1c00u);
    r6 = (r6) + (0xfcu);
    r7 = r0;
    r0 = _cfg_rd32(r6);
    sp = (sp) - (0x104u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003db790; }
    r8 = 0x435d00u;
    r4 = 0x0u;
    r9 = 0x58u;
    r10 = (sp) + (0x80u);
L_003db600:;
    r1 = (r4) + ((r4 << 1u));
    r0 = _cfg_rd32(r6);
    r1 = (r1) + ((r4 << 3u));
    r1 = (r9) + ((r1 << 1u));
    r5 = (r0) + (r1);
    r0 = r5;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003db784; }
    r1 = 0x400960u;
    r0 = r5;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003db784; }
    r0 = 0x400958u;
    r1 = r5;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003db784; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003db684; }
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32(r8);
    r0 = r5;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003db784; }
L_003db684:;
    r0 = r5; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003db6a0; }
    r1 = _cfg_rd32((r8 + 0x10u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003db784; }
L_003db6a0:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003db6cc; }
    r0 = _cfg_rd32((r8 + 0xcu));
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32((r8 + 0xcu));
    r0 = r5;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003db784; }
L_003db6cc:;
    r0 = r5; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003db6e8; }
    r1 = _cfg_rd32((r8 + 0x14u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003db784; }
L_003db6e8:;
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x80u;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x400910u;
    r2 = r5;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = r10;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = sp;
    /* nop/hint */
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003db784; }
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r7) + ((r0 << 2u));
    r5 = (r0) + (0x1000u);
    r5 = (r5) + (0xf30u);
    r11 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd8(r11);
    (void)_cfg_sub_f(r0, 0x56u, N, Z, C, V);
    if (!Z) { goto L_003db784; }
    r0 = _cfg_rd8((r11 + 0x1u));
    (void)_cfg_sub_f(r0, 0x45u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r11 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x52u, N, Z, C, V); }
    if (!Z) { goto L_003db784; }
    r0 = (r5) + (0x8u);
    r0 = __h18_call_0024a80c(r0, r1, r2, r3);
    r1 = r11;
    _cfg_wr8(r5, r0);
    r0 = __h18_call_00249fac(r0, r1, r2, r3);
    _cfg_wr8(r5, r0);
L_003db784:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003db600; }
L_003db790:;
    sp = (sp) + (0x104u);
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

// DECOMP_FUNC(0x003dc504, 472)
extern "C" u32 __h18_lift_003dc504(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dc504");
extern "C" u32 __h18_lift_003dc504(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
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
    r6 = (r0) + (0x1c00u);
    r6 = (r6) + (0xfcu);
    r7 = r0;
    r0 = _cfg_rd32(r6);
    sp = (sp) - (0x104u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dc6c4; }
    r8 = 0x435d00u;
    r4 = 0x0u;
    r9 = 0xb0u;
    r10 = (sp) + (0x80u);
L_003dc534:;
    r1 = (r4) + ((r4 << 1u));
    r0 = _cfg_rd32(r6);
    r1 = (r1) + ((r4 << 3u));
    r1 = (r9) + ((r1 << 1u));
    r5 = (r0) + (r1);
    r0 = r5;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dc6b8; }
    r1 = 0x400960u;
    r0 = r5;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dc6b8; }
    r0 = 0x400958u;
    r1 = r5;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dc6b8; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dc5b8; }
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32(r8);
    r0 = r5;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dc6b8; }
L_003dc5b8:;
    r0 = r5; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003dc5d4; }
    r1 = _cfg_rd32((r8 + 0x10u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dc6b8; }
L_003dc5d4:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dc600; }
    r0 = _cfg_rd32((r8 + 0xcu));
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32((r8 + 0xcu));
    r0 = r5;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dc6b8; }
L_003dc600:;
    r0 = r5; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003dc61c; }
    r1 = _cfg_rd32((r8 + 0x14u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dc6b8; }
L_003dc61c:;
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x80u;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x400910u;
    r2 = r5;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = r10;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = sp;
    /* nop/hint */
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dc6b8; }
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r7) + ((r0 << 2u));
    r5 = (r0) + (0x2000u);
    r5 = (r5) + (0x160u);
    r11 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd8(r11);
    (void)_cfg_sub_f(r0, 0x56u, N, Z, C, V);
    if (!Z) { goto L_003dc6b8; }
    r0 = _cfg_rd8((r11 + 0x1u));
    (void)_cfg_sub_f(r0, 0x45u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r11 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x52u, N, Z, C, V); }
    if (!Z) { goto L_003dc6b8; }
    r0 = (r5) + (0x8u);
    r0 = __h18_call_0024a80c(r0, r1, r2, r3);
    r1 = r11;
    _cfg_wr8(r5, r0);
    r0 = __h18_call_00249fac(r0, r1, r2, r3);
    _cfg_wr8(r5, r0);
L_003dc6b8:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003dc534; }
L_003dc6c4:;
    sp = (sp) + (0x104u);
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

// DECOMP_FUNC(0x00380d3c, 472)
extern "C" u32 __h18_lift_00380d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00380d3c");
extern "C" u32 __h18_lift_00380d3c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r5 = r0;
    r6 = r1;
    r7 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x44u);
    r0 = r2;
    r0 = __h18_call_002358dc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0xcu));
    s[2] = 0x0u;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { s[0] = _cfg_rd32(r7); }
    s[1] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[1];
    s[1] = r0;
    r1 = (r0) + ((r0 << 2u));
    r1 = (r7) + ((r1 << 2u));
    r4 = (r1) + (0x10u);
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[16] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_vcmp_f(s[16], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_00380dd8; }
    r0 = _cfg_rd32(r4);
    r1 = (sp) + (0x30u);
    _cfg_wr32((sp + 0x30u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    _cfg_wr32((sp + 0x34u), r0);
    r0 = _cfg_rd32((r4 + 0x8u));
    _cfg_wr32((sp + 0x38u), r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = sp;
    r0 = __h18_call_00360e7c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32(r6);
    r0 = (r0) | (r1);
    _cfg_wr32(r6, r0);
    goto L_00380eb8;
L_00380dd8:;
    s[1] = _cfg_rd32((r7 + 0x4u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_00380e30; }
    r0 = (r0) + (0x1u);
    r1 = (sp) + (0x30u);
    r0 = (r0) + ((r0 << 2u));
    r4 = (r7) + ((r0 << 2u));
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_wr32((sp + 0x30u), r0);
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((sp + 0x34u), r0);
    r0 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr32((sp + 0x38u), r0);
    r0 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = sp;
    r0 = __h18_call_00360e7c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = _cfg_rd32(r6);
    r0 = (r0) | (r1);
    goto L_00380eb4;
L_00380e30:;
    s[1] = 0x3f800000u;
    r0 = r7;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r0 = __h18_call_002358dc(r0, r1, r2, r3);
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    { u32 _b = r4;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r2 = (sp) + (0x30u);
    r1 = (sp) + (0x30u);
    r0 = s[0];
    s[0] = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + ((r0 << 2u));
    r7 = (r7) + ((r0 << 2u));
    r7 = (r7) + (0x10u);
    r0 = (r7) + (0x8u);
    { u32 _b = r7;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r0;
    s[4] = _cfg_rd32(_b + 0u);
    s[5] = _cfg_rd32(_b + 4u);
    }
    r0 = sp;
    s[6] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[1]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[2]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[3]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[16]) * _cfg_f32(s[6])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[16]) * _cfg_f32(s[7])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[16]) * _cfg_f32(s[4])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[16]) * _cfg_f32(s[5])));
    _cfg_wr32((sp + 0x3cu), s[0]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[1]);
    _cfg_wr32(_b + 4u, s[2]);
    _cfg_wr32(_b + 8u, s[3]);
    }
    r0 = __h18_call_00360e7c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((r7 + 0x10u));
    r2 = _cfg_rd32(r6);
    r0 = (r0) & (r1);
    r0 = (r0) | (r2);
L_00380eb4:;
    _cfg_wr32(r6, r0);
L_00380eb8:;
    r0 = _cfg_rd32(sp);
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((r5 + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((r5 + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((r5 + 0x10u), r0);
    r0 = _cfg_rd32((sp + 0x14u));
    _cfg_wr32((r5 + 0x14u), r0);
    r0 = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((r5 + 0x18u), r0);
    r0 = _cfg_rd32((sp + 0x20u));
    _cfg_wr32((r5 + 0x20u), r0);
    r0 = _cfg_rd32((sp + 0x24u));
    _cfg_wr32((r5 + 0x24u), r0);
    r0 = _cfg_rd32((sp + 0x28u));
    _cfg_wr32((r5 + 0x28u), r0);
    sp = (sp) + (0x44u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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

// DECOMP_FUNC(0x003ba680, 476)
extern "C" u32 __h18_lift_003ba680(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003ba680");
extern "C" u32 __h18_lift_003ba680(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    sp = (sp) - (0x20u);
    r0 = (r0) + (0x9cu);
    r0 = __h18_call_0022b2e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ba6d8; }
    r0 = _cfg_rd32((r4 + 0xd5cu));
    r1 = (0x3ba6a8u) + (0x38u);
    r2 = (r0) + (0x20u);
    r0 = sp;
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xd6cu));
    r1 = sp;
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0xd74u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = 0x4u;
    r1 = 0x0u;
    { u32 _a = (r4 + 0x28u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
L_003ba6d8:;
    sp = (sp) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    if (Z) { r7 = (r0) & ((r5 >> 6u)); }
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x20u));
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (!Z) { goto L_003ba704; }
    r0 = __h18_call_00282d98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ba760; }
L_003ba704:;
    r0 = _cfg_rd32((r4 + 0x20u));
    r5 = 0x0u;
    _cfg_logic_f((r0) & (0x400000u), N, Z);
    if (Z) { goto L_003ba764; }
    r1 = (r4) + (0xd00u);
    r0 = _cfg_rd16((r1 + 0x78u));
    r0 = (r0) + (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    _cfg_wr16((r1 + 0x78u), r0);
    if (N != V) { goto L_003ba760; }
    r1 = 0x1u;
    r0 = 0x0u;
    r0 = __h18_call_00249c70(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) & ~(0x400000u);
    _cfg_wr32((r4 + 0x20u), r0);
    r4 = (r4) + (0x28u);
    r0 = 0x5u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
L_003ba760:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003ba764:;
    _cfg_logic_f((r0) & (0x200000u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x40000u), N, Z); }
    r6 = 0x11u;
    if (!Z) { goto L_003ba7c8; }
    _cfg_logic_f((r0) & (0x800000u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x4000000u), N, Z); }
    if (!Z) { goto L_003ba7c8; }
    _cfg_logic_f((r0) & (0x1000000u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x2000000u), N, Z); }
    if (!Z) { goto L_003ba7c8; }
    _cfg_logic_f((r0) & (0x8000000u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x20000000u), N, Z); }
    if (!Z) { goto L_003ba7c8; }
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003ba7c8; }
    _cfg_logic_f((r0) & (0x80000u), N, Z);
    if (Z) { goto L_003ba7d4; }
    r0 = 0x49fd14u;
    r2 = 0x0u;
    r1 = r2;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N == V) { r0 = 0x8u; }
    if (N != V) { r0 = 0x6u; }
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
L_003ba7c8:;
    _cfg_wr32((r4 + 0x28u), r6);
    r4 = (r4 + 0x28u);
    _cfg_wr32((r4 + 0x4u), r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_003ba7d4:;
    _cfg_logic_f((r0) & (0x100000u), N, Z);
    if (Z) { goto L_003ba81c; }
    r0 = _cfg_rd16s((r4 + 0x42u));
    r7 = 0x1u;
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N != V) { goto L_003ba804; }
    if (Z) { goto L_003ba7fc; }
    r2 = (~(0x0u));
    r1 = 0x1u;
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
L_003ba7fc:;
    _cfg_wr8((r4 + 0x48u), r7);
    goto L_003ba7c8;
L_003ba804:;
    r2 = _cfg_rd16s((r4 + 0x46u));
    r1 = _cfg_rd16s((r4 + 0x44u));
    r0 = __h18_call_00276c24(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x49u), r7);
    /* nop */
    goto L_003ba7c8;
L_003ba81c:;
    r0 = r4;
    r0 = __h18_call_003b8d2c(r0, r1, r2, r3);
    r1 = (r4) + (0x42u);
    r0 = (r4) + (0x3cu);
    r0 = __h18_call_002bd9ec(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = __h18_call_003b84e4(r0, r1, r2, r3);
    r1 = (r4) + (0x28u);
    r0 = 0x2u;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) & ~(0x10u);
    _cfg_wr32((r4 + 0x20u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

extern "C" u32 __h18_call_002b5f84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5f84"); // 0x002b5f84
extern "C" u32 __h18_call_0023a270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a270"); // 0x0023a270
extern "C" u32 __h18_call_00262b60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00262b60"); // 0x00262b60
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290
extern "C" u32 __h18_call_0023a2ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023a2ec"); // 0x0023a2ec
// DECOMP_FUNC(0x00353578, 488)
extern "C" u32 __h18_lift_00353578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00353578");
extern "C" u32 __h18_lift_00353578(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x2cu);
    r5 = r0;
    r4 = r1;
    r6 = r2;
    r0 = __h18_call_002b5f84(r0, r1, r2, r3);
    r2 = _cfg_rd32(r5);
    r1 = (sp) + (0x28u);
    r0 = __h18_call_0023a270(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_0035373c; }
    r0 = _cfg_rd32((sp + 0x28u));
    r2 = 0x20u;
    r1 = r6;
    r9 = (r0) + (0x54u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_00262b60(r0, r1, r2, r3);
    r6 = 0x0u;
    r1 = 0x407f84u;
    r0 = (sp) + (0x8u);
    r2 = sp;
    _cfg_wr8((sp + 0x27u), r6);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00100c45u)(r0, r1, r2, r3);
    r8 = r0;
    r1 = 0x407f84u;
    r2 = sp;
    r0 = 0x0u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00100c45u)(r0, r1, r2, r3);
    r10 = r0;
    _cfg_wr8((r4 + 0x20u), r6);
    r0 = _cfg_rd8((r9 + 0x40u));
    r1 = (r0) - (0x1u);
    (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V);
    if (C) { goto L_00353688; }
    r1 = 0x407f74u;
    r5 = _cfg_rd8s((r1 + r0));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V); }
    if (Z) { goto L_00353688; }
    r0 = r8;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r7 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r11 = 0xaaaaaaabu; }
    _cfg_wr32(sp, r6);
    _cfg_wr8(sp, r5);
    r5 = 0x0u;
    if (!C || Z) { goto L_00353698; }
    goto L_00353650;
L_00353638:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00353650; }
    r2 = 0x2u;
    r1 = sp;
    r0 = (r4) + (0x20u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002a23d9u)(r0, r1, r2, r3);
L_00353650:;
    r0 = (r7) - (r5);
    { u64 _p = (static_cast<u64>(r11) * static_cast<u64>(r0)); r2 = static_cast<u32>(_p); r1 = static_cast<u32>(_p >> 32); }
    r1 = (r1 >> 1u);
    r1 = (r1) - ((r1 << 2u));
    r6 = _cfg_add_f(r1, r0, N, Z, C, V);
    if (Z) { r6 = 0x3u; }
    r1 = (r8) + (r5);
    r2 = r6;
    r0 = (r4) + (0x20u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002a23d9u)(r0, r1, r2, r3);
    r5 = (r5) + (r6);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (!C) { goto L_00353638; }
    goto L_00353698;
L_00353688:;
    r2 = 0x40u;
    r1 = r8;
    r0 = (r4) + (0x20u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002a23d9u)(r0, r1, r2, r3);
L_00353698:;
    r0 = _cfg_rd8((r9 + 0x40u));
    r1 = (r0) - (0x2u);
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (C) { goto L_00353718; }
    r1 = 0x407f7bu;
    r5 = _cfg_rd8s((r1 + r0));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_00353718; }
    r0 = (r4) + (0x20u);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    r1 = 0x40u;
    if (C && !Z) { r0 = r1; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r6 = r0;
    r7 = (0x40u) - (r0);
    if (Z) { r0 = 0x407f8cu; }
    if (Z) { r10 = (r0) + (0x4u); }
    if (Z) { goto L_003536f8; }
    r0 = r10;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x407f88u; }
    if (!Z) { r0 = 0x407f8cu; }
L_003536f8:;
    r2 = 0x407f94u;
    r3 = r5;
    _cfg_wr32((sp + 0x4u), r0);
    r0 = (r4) + (r6);
    r0 = (r0) + (0x20u);
    r1 = r7;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_0023a2ec(r0, r1, r2, r3);
L_00353718:;
    r2 = 0x20u;
    r1 = r9;
    r0 = r4;
    r0 = __h18_call_00262b60(r0, r1, r2, r3);
    r2 = 0x20u;
    r1 = (r9) + (0x20u);
    r0 = (r4) + (0x60u);
    r0 = __h18_call_00262b60(r0, r1, r2, r3);
    r0 = 0x0u;
L_0035373c:;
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


// DECOMP_FUNC(0x003bc8b0, 492)
extern "C" u32 __h18_lift_003bc8b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bc8b0");
extern "C" u32 __h18_lift_003bc8b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r4 = r0;
    r6 = r2;
    r9 = r3;
    r7 = _cfg_rd32((sp + 0x2cu));
    r8 = _cfg_rd32((sp + 0x28u));
    r1 = 0x74u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32(r4, r0);
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r4 + 0xcu), r0);
    _cfg_wr32((r4 + 0x10u), r0);
    s[0] = 0x3f800000u;
    _cfg_wr32((r4 + 0x14u), r0);
    _cfg_wr32((r4 + 0x30u), s[0]);
    _cfg_wr32((r4 + 0x34u), s[0]);
    r1 = r9;
    r0 = r6;
    r0 = __h18_call_002ba9d8(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x2u;
    r0 = r1;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r10 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r9 = r0;
    if (N != V) { goto L_003bc95c; }
    r0 = r10;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    r1 = r5;
    if (!C || Z) { goto L_003bc95c; }
    r0 = 0x433158u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0022add0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r9 = r0; }
    if (Z) { r0 = ((r5 << 3u)) - (r5); }
    if (Z) { r9 = (r9) + ((r0 << 2u)); }
L_003bc95c:;
    r0 = (r9) + (0x4u);
    r1 = _cfg_rd32(r9);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r10 = _cfg_rd32((r9 + 0x14u));
    r9 = _cfg_rd32((r9 + 0x18u));
    _cfg_logic_f((r0) & (0xffu), N, Z);
    if (!Z) { goto L_003bc998; }
    r11 = _cfg_rd8((r6 + 0x2u));
    lr = _cfg_rd8((r6 + 0x3u));
    r0 = (r0) & ~(0xffu);
    r0 = (r0) | (r11);
    r0 = (r0) & ~(0xff00u);
    lr = (lr << 8u);
    r11 = (lr) & (0xff00u);
    r0 = (r0) | (r11);
L_003bc998:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_003bc9c0; }
    r8 = (r8) & (0xffu);
    r0 = (r0) & ~(0xffu);
    r7 = (r7 << 8u);
    r0 = (r0) | (r8);
    r7 = (r7) & (0xff00u);
    r0 = (r0) & ~(0xff00u);
    r0 = (r0) | (r7);
L_003bc9c0:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r2 = _cfg_rd32((r6 + 0x4u)); }
    _cfg_wr16((r4 + 0x18u), r5);
    r5 = ((r3) & 0xFFFFu);
    r6 = ((r12) & 0xFFFFu);
    r11 = (r4) + (0x4u);
    r3 = (r3 >> 16u);
    r12 = (r12 >> 16u);
    _cfg_wr32(r4, r5);
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r12);
    }
    r6 = (r4) + (0x10u);
    r7 = ((r10) & 0xFFFFu);
    r8 = (r10 >> 16u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
    r3 = 0x0u;
    r12 = (r0 << 16u);
    _cfg_wr8((r4 + 0x38u), r3);
    _cfg_wr8((r4 + 0x1fu), r0);
    r12 = _cfg_asr32(r12, 24u);
    _cfg_wr8((r4 + 0x20u), r12);
    _cfg_wr32((r4 + 0x24u), r2);
    r2 = _cfg_rd32((r4 + 0x18u));
    r0 = (r1 << 27u);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r0 = (r0 >> 29u);
    r2 = (r2) | (0x40000000u);
    r0 = (r0) - (0x1u);
    _cfg_wr32((r4 + 0x18u), r2);
    _cfg_wr8((r4 + 0x1eu), r0);
    if (Z) { goto L_003bca40; }
    r2 = (r2) | (0x10000u);
    _cfg_wr32((r4 + 0x18u), r2);
L_003bca40:;
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (Z) { goto L_003bca50; }
    r1 = (r2) | (0x20000u);
    _cfg_wr32((r4 + 0x18u), r1);
L_003bca50:;
    r1 = (r9 >> 16u);
    _cfg_wr16((r4 + 0x50u), r9);
    _cfg_wr16((r4 + 0x52u), r1);
    r0 = _cfg_rd32((r4 + 0x1cu));
    _cfg_wr16((r4 + 0x28u), r3);
    _cfg_wr16((r4 + 0x2au), r3);
    r1 = (r0) & ~(0x4u);
    r1 = (r1) & ~(0x38u);
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr8((r4 + 0x2cu), r3);
    _cfg_wr8((r4 + 0x2du), r3);
    _cfg_wr8((r4 + 0x2eu), r3);
    _cfg_wr8((r4 + 0x2fu), r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) | (0x100000u);
    _cfg_wr32((r4 + 0x18u), r0);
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

// DECOMP_FUNC(0x00377080, 496)
extern "C" u32 __h18_lift_00377080(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_00377080");
extern "C" u32 __h18_lift_00377080(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    r8 = (r1) + (0xcu);
    r9 = r1;
    r11 = r0;
    r10 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x34u);
    s[16] = 0x0u;
    { u32 _a = (sp + 0x60u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    _cfg_logic_f((r4) & (0x1u), N, Z);
    if (!Z) { _cfg_wr32(r5, s[16]); }
    _cfg_logic_f((r4) & (0x2u), N, Z);
    if (Z) { goto L_003770c0; }
    r0 = _cfg_rd32((r9 + 0x1cu));
    r0 = (0x0u) - (r0);
    _cfg_wr32((r5 + 0x20u), r0);
L_003770c0:;
    _cfg_logic_f((r4) & (0x10u), N, Z);
    if (!Z) { _cfg_wr32((r5 + 0x18u), s[16]); }
    r0 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!C || Z) { goto L_003770d8; }
    r4 = (r4) & ~(0x2cu);
L_003770d8:;
    r6 = _cfg_rd32((r8 + 0x4u));
    r0 = (r8) + (0x4u);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (Z) { goto L_00377260; }
L_003770e8:;
    s[17] = s[16];
    _cfg_logic_f((r4) & (0x33u), N, Z);
    r7 = (r6) - (0x64u);
    if (Z) { goto L_00377138; }
    s[0] = _cfg_rd32(r10);
    s[1] = _cfg_rd32((r7 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x18u), s[0]);
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[0]));
    s[0] = _cfg_rd32((r10 + 0x4u));
    s[2] = _cfg_rd32((r7 + 0x34u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x1cu), s[0]);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_rd32((r10 + 0x8u));
    s[2] = _cfg_rd32((r7 + 0x38u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x20u), s[0]);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[17] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
L_00377138:;
    _cfg_logic_f((r4) & (0x3u), N, Z);
    if (Z) { goto L_003771a0; }
    r0 = (sp) + (0x4u);
    _cfg_wr32(sp, r0);
    s[0] = s[17];
    r3 = (sp) + (0x28u);
    r2 = r10;
    r1 = r7;
    r0 = r9;
    r0 = __h18_call_00377968(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0x1u), N, Z);
    /* nop/hint */
    if (Z) { goto L_00377184; }
    s[0] = _cfg_rd32(r5);
    s[1] = _cfg_rd32((sp + 0x28u));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { s[0] = s[1]; }
    _cfg_wr32(r5, s[0]);
L_00377184:;
    _cfg_logic_f((r4) & (0x2u), N, Z);
    if (Z) { goto L_003771a0; }
    r0 = _cfg_rd32((r5 + 0x20u));
    r1 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { r0 = r1; }
    _cfg_wr32((r5 + 0x20u), r0);
L_003771a0:;
    _cfg_logic_f((r4) & (0xcu), N, Z);
    if (Z) { goto L_003771e0; }
    r1 = (sp) + (0x28u);
    r0 = (sp) + (0xcu);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r3 = (r11) + (0x4u);
    r2 = r10;
    r1 = r7;
    r0 = r9;
    r0 = __h18_call_00377a28(r0, r1, r2, r3);
    _cfg_logic_f((r4) & (0x4u), N, Z);
    if (!Z) { r0 = _cfg_rd32((sp + 0xcu)); }
    if (!Z) { _cfg_wr32((r5 + 0x8u), r0); }
    _cfg_logic_f((r4) & (0x8u), N, Z);
    if (!Z) { r0 = _cfg_rd32((sp + 0x28u)); }
    if (!Z) { _cfg_wr32((r5 + 0xcu), r0); }
L_003771e0:;
    _cfg_logic_f((r4) & (0x20u), N, Z);
    if (Z) { goto L_00377210; }
    r0 = (sp) + (0x2cu);
    s[0] = s[17];
    _cfg_wr32(sp, r0);
    r3 = (sp) + (0x18u);
    r2 = r10;
    r1 = r7;
    r0 = r9;
    r0 = __h18_call_00377a8c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x2cu));
    _cfg_wr32((r5 + 0x4u), r0);
L_00377210:;
    _cfg_logic_f((r4) & (0x10u), N, Z);
    if (Z) { goto L_00377250; }
    s[0] = s[17];
    r3 = sp;
    r2 = r10;
    r1 = r7;
    r0 = r9;
    r0 = __h18_call_00377924(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + 0x28u));
    _cfg_wr32((r5 + 0x1cu), r0);
    s[1] = _cfg_rd32((r5 + 0x18u));
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[0] = s[1]; }
    _cfg_wr32((r5 + 0x18u), s[0]);
L_00377250:;
    r6 = _cfg_rd32(r6);
    r0 = (r8) + (0x4u);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_003770e8; }
L_00377260:;
    sp = (sp) + (0x34u);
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

extern "C" u32 __h18_call_00231664(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00231664"); // 0x00231664
extern "C" u32 __h18_call_00231628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00231628"); // 0x00231628
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_0024c500(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024c500"); // 0x0024c500
// DECOMP_FUNC(0x0039ce04, 500)
extern "C" u32 __h18_lift_0039ce04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0039ce04");
extern "C" u32 __h18_lift_0039ce04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x44u);
    r8 = r0;
    r0 = 0x0u;
    r6 = r0;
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
    r5 = r0;
    _cfg_wr32((sp + 0x2cu), r0);
    _cfg_wr32((sp + 0x30u), r0);
    _cfg_wr32((sp + 0x34u), r0);
    _cfg_wr32((sp + 0x38u), r0);
    _cfg_wr32((sp + 0x3cu), r0);
    r9 = r1;
    r0 = (sp) + (0x40u);
    r0 = __h18_call_00231664(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r11 = 0x49f91cu; }
    if (!Z && (N == V)) { r10 = sp; }
    if (Z || (N != V)) { goto L_0039cfe0; }
L_0039ce78:;
    r1 = r5;
    r0 = (sp) + (0x40u);
    r0 = __h18_call_00231628(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd8s(r0);
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (!Z) { goto L_0039cf34; }
    r0 = _cfg_rd32((r11 + 0x3e0u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0039cef4; }
    r0 = _cfg_rd16((r7 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039cec0; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0039cf34; }
L_0039cec0:;
    r0 = _cfg_rd16((r7 + 0x6u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039cedc; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0039cf34; }
L_0039cedc:;
    r1 = _cfg_rd8((r7 + 0x2u));
    r0 = _cfg_rd8((r7 + 0x1u));
    r0 = __h18_call_0024c500(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0039cf34; }
L_0039cef4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0039cf24; }
    r2 = _cfg_rd8s((r7 + 0x3u));
    r0 = sp;
    r1 = r6;
L_0039cf08:;
    { u32 _a = r0; u32 _wb = (r0 + 0x2u); r3 = _cfg_rd16s(_a); r0 = _wb; }
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (Z) { r4 = 0x1u; }
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0039cf08; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0039cf34; }
L_0039cf24:;
    r0 = _cfg_rd8s((r7 + 0x3u));
    r1 = (r10) + ((r6 << 1u));
    r6 = (r6) + (0x1u);
    _cfg_wr16(r1, r0);
L_0039cf34:;
    r5 = (r5) + (0x1u);
    r0 = (sp) + (0x40u);
    r0 = __h18_call_00231664(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_0039ce78; }
    r5 = (r6) - (0x1u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_0039cfa4; }
L_0039cf5c:;
    r0 = (r6) - (r4);
    r1 = (r0) - (0x1u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0039cf98; }
    r3 = (r10) + ((r4 << 1u));
    r2 = r1;
    r0 = (r3) + (0x2u);
L_0039cf78:;
    r1 = _cfg_rd16s(r3);
    r12 = _cfg_rd16s(r0);
    (void)_cfg_sub_f(r12, r1, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr16(r3, r12); }
    if (!Z && (N == V)) { _cfg_wr16(r0, r1); }
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x2u);
    if (!Z) { goto L_0039cf78; }
L_0039cf98:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0039cf5c; }
L_0039cfa4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0039cfe0; }
    r0 = sp;
    r1 = r6;
    r2 = 0x0u;
    r12 = 0x1u;
L_0039cfbc:;
    r3 = (r8) + ((r2 << 2u));
    r3 = (r3) + (0x10000u);
    r3 = (r3) + (0x2100u);
    r1 = _cfg_sub_f(r1, 0x1u, N, Z, C, V);
    _cfg_wr16((r3 + 0xe4u), r12);
    { u32 _a = r0; u32 _wb = (r0 + 0x2u); r4 = _cfg_rd16(_a); r0 = _wb; }
    r2 = (r2) + (0x1u);
    _cfg_wr16((r3 + 0xe6u), r4);
    if (!Z) { goto L_0039cfbc; }
L_0039cfe0:;
    r0 = 0x12264u;
    _cfg_wr32((r0 + r8), r6);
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


// DECOMP_FUNC(0x003ba1f8, 512)
extern "C" u32 __h18_lift_003ba1f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003ba1f8");
extern "C" u32 __h18_lift_003ba1f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x24u);
    r0 = _cfg_rd32((r0 + 0x2cu));
    r8 = 0x432fc8u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ba2e8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003ba308; }
    r0 = _cfg_rd32(r8);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00273bfc(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    r6 = 0x0u;
    if (Z) { goto L_003ba3b8; }
    r0 = _cfg_rd32(r8);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00291a08(r0, r1, r2, r3);
    r7 = 0x49fd14u;
    s[0] = 0x0u;
    r0 = 0x3u;
    r9 = 0x5u;
    r1 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003ba310; }
    _cfg_wr8((sp + 0x1u), r6);
    _cfg_wr8((sp + 0x2u), r6);
    _cfg_wr8((sp + 0x3u), r6);
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0xcu), s[0]);
    _cfg_wr8(sp, r0);
    r0 = _cfg_rd16((r4 + 0x3cu));
    _cfg_wr8((sp + 0x1u), r0);
    r0 = _cfg_rd16((r4 + 0x40u));
    _cfg_wr8((sp + 0x2u), r0);
    r0 = sp;
    r0 = __h18_call_00273bdc(r0, r1, r2, r3);
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = (sp) + (0x18u);
    _cfg_wr16((sp + 0x18u), r0);
    r0 = _cfg_rd32((r7 + 0x4u));
    _cfg_wr16((sp + 0x1au), r0);
    r0 = _cfg_rd32((r7 + 0x8u));
    _cfg_wr16((sp + 0x1cu), r0);
    r0 = (r4) + (0x42u);
    r0 = __h18_call_002bd9ec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) | (0x10u);
    _cfg_wr32((r4 + 0x20u), r0);
    r1 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r1, 0xc8u, N, Z, C, V);
    if (N == V) { goto L_003ba2dc; }
    r0 = (r0) | (0x100000u);
    r0 = (r0) | (0x100u);
    _cfg_wr32((r4 + 0x20u), r0);
L_003ba2dc:;
    _cfg_wr32((r4 + 0x2cu), r6);
    _cfg_wr32((r4 + 0x28u), r9);
    goto L_003ba3b0;
L_003ba2e8:;
    r0 = 0x0u;
    r0 = __h18_call_0022b130(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    r1 = 0x1u;
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_0028d908(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x2cu), r0);
L_003ba308:;
    sp = (sp) + (0x24u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_003ba310:;
    r1 = 0x49f91cu;
    r1 = _cfg_rd32((r1 + 0x54u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ba388; }
    _cfg_wr8((sp + 0x1u), r6);
    _cfg_wr8((sp + 0x2u), r6);
    _cfg_wr8((sp + 0x3u), r6);
    _cfg_wr32((sp + 0x4u), s[0]);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32((sp + 0xcu), s[0]);
    _cfg_wr8(sp, r0);
    r0 = _cfg_rd16((r4 + 0x3cu));
    _cfg_wr8((sp + 0x1u), r0);
    r0 = _cfg_rd16((r4 + 0x40u));
    _cfg_wr8((sp + 0x2u), r0);
    r0 = sp;
    r0 = __h18_call_00273bdc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = __h18_call_0022b818(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) | (0x40000u);
    r0 = (r0) | (0x100u);
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr32((r4 + 0x2cu), r6);
    _cfg_wr32((r4 + 0x28u), r9);
    goto L_003ba3b0;
L_003ba388:;
    /* nop */
    r0 = __h18_call_00289770(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    r0 = __h18_call_0022b130(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = __h18_call_0022b1f8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r6);
    _cfg_wr32((r4 + 0x28u), r9);
L_003ba3b0:;
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (Z) { goto L_003ba3d4; }
L_003ba3b8:;
    r0 = _cfg_rd32(r8);
    r2 = _cfg_rd32((r0 + 0x754u));
    r1 = (r2) & (0x10u);
    r2 = (r2) & ~(0x70u);
    r1 = (((r1 >> 4u)) >= 32u ? 0u : ((r1) >> (((r1 >> 4u)) & 31u))); _cfg_logic_f(r1, N, Z);
    _cfg_wr32((r0 + 0x754u), r2);
    if (Z) { goto L_003ba308; }
L_003ba3d4:;
    r4 = (r4) + (0x28u);
    r0 = 0xfu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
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

// DECOMP_FUNC(0x0038149c, 516)
extern "C" u32 __h18_lift_0038149c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038149c");
extern "C" u32 __h18_lift_0038149c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0xcu);
    s[4] = _cfg_rd32(r1);
    s[6] = _cfg_rd32(r2);
    s[3] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((r1 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[6]));
    s[5] = _cfg_rd32((r2 + 0x4u));
    s[2] = _cfg_rd32((r2 + 0x8u));
    s[6] = 0x3f800000u;
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[5]));
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = 0x0u;
    _cfg_vcmp_f(s[4], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { _cfg_vcmp_f(s[2], s[1], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (!Z) { goto L_00381578; }
    _cfg_vcmp_f(s[3], s[1], N, Z, C, V);
    s[0] = 0xbf800000u;
    _cfg_wr32(r4, s[6]);
    _cfg_wr32((r4 + 0x4u), s[1]);
    _cfg_wr32((r4 + 0x8u), s[1]);
    /* vmrs apsr_nzcv, fpscr */
    s[2] = _cfg_rd32(r5);
    s[2] = _cfg_u32((-_cfg_f32(s[2])));
    _cfg_wr32((r4 + 0xcu), s[2]);
    _cfg_wr32((r4 + 0x10u), s[1]);
    _cfg_wr32((r4 + 0x14u), s[1]);
    _cfg_wr32((r4 + 0x20u), s[1]);
    _cfg_wr32((r4 + 0x28u), s[1]);
    if (C && !Z) { goto L_00381550; }
    _cfg_wr32((r4 + 0x18u), s[6]);
    s[1] = _cfg_rd32((r5 + 0x8u));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32((r4 + 0x1cu), s[1]);
    _cfg_wr32((r4 + 0x24u), s[0]);
    r1 = _cfg_rd32((r1 + 0x4u));
    _cfg_wr32((r4 + 0x2cu), r1);
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_00381550:;
    _cfg_wr32((r4 + 0x18u), s[0]);
    r1 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r4 + 0x1cu), r1);
    _cfg_wr32((r4 + 0x24u), s[6]);
    s[0] = _cfg_rd32((r5 + 0x4u));
    s[0] = _cfg_u32((-_cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x2cu), s[0]);
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_00381578:;
    s[7] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[4]));
    s[5] = _cfg_u32((-_cfg_f32(s[4])));
    r1 = (sp) + (0x4u);
    r0 = sp;
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[2]) * _cfg_f32(s[2])));
    s[8] = _cfg_u32(__builtin_sqrtf(_cfg_f32(s[7])));
    s[7] = _cfg_u32(_cfg_f32(s[6]) / _cfg_f32(s[8]));
    s[20] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[7]));
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[18] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[7]));
    s[19] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[7]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[5]) * _cfg_f32(s[5])));
    s[4] = _cfg_u32(__builtin_sqrtf(_cfg_f32(s[3])));
    s[3] = _cfg_u32(_cfg_f32(s[6]) / _cfg_f32(s[4]));
    s[16] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[17] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[3]));
    s[22] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[16]));
    s[23] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[1]));
    s[21] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[17]));
    s[22] = _cfg_u32(_cfg_f32(s[22]) - (_cfg_f32(s[18]) * _cfg_f32(s[17])));
    s[23] = _cfg_u32(_cfg_f32(s[23]) - (_cfg_f32(s[20]) * _cfg_f32(s[16])));
    s[21] = _cfg_u32(_cfg_f32(s[21]) - (_cfg_f32(s[19]) * _cfg_f32(s[1])));
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = (r5) + (0x4u);
    r0 = r4;
    s[3] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[0]));
    s[4] = _cfg_u32(_cfg_f32(s[23]) * _cfg_f32(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[1]));
    s[6] = _cfg_u32(_cfg_f32(s[23]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[22]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[16])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - (_cfg_f32(s[0]) * _cfg_f32(s[16])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) - (_cfg_f32(s[0]) * _cfg_f32(s[17])));
    s[0] = _cfg_u32(_cfg_f32(s[22]) * _cfg_f32(s[1]));
    _cfg_wr32(r4, s[3]);
    _cfg_wr32((r4 + 0x4u), s[2]);
    _cfg_wr32((r4 + 0x8u), s[4]);
    s[1] = _cfg_rd32(r5);
    { u32 _b = r1;
    s[7] = _cfg_rd32(_b + 0u);
    s[8] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[3]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[7]) * _cfg_f32(s[2])));
    s[1] = _cfg_u32((-_cfg_f32(s[1])) - (_cfg_f32(s[8]) * _cfg_f32(s[4])));
    _cfg_wr32((r4 + 0xcu), s[1]);
    _cfg_wr32((r4 + 0x10u), s[5]);
    _cfg_wr32((r4 + 0x14u), s[0]);
    _cfg_wr32((r4 + 0x18u), s[6]);
    s[1] = _cfg_rd32(r5);
    { u32 _b = r1;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[6])));
    s[0] = _cfg_u32((-_cfg_f32(s[1])));
    _cfg_wr32((r4 + 0x1cu), s[0]);
    _cfg_wr32((r4 + 0x20u), s[18]);
    _cfg_wr32((r4 + 0x24u), s[20]);
    _cfg_wr32((r4 + 0x28u), s[19]);
    s[0] = _cfg_rd32(r5);
    s[2] = _cfg_rd32((r5 + 0x4u));
    s[1] = _cfg_rd32((r5 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[18]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[20])));
    s[0] = _cfg_u32((-_cfg_f32(s[0])) - (_cfg_f32(s[1]) * _cfg_f32(s[19])));
    _cfg_wr32((r4 + 0x2cu), s[0]);
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003e0530, 520)
extern "C" u32 __h18_lift_003e0530(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e0530");
extern "C" u32 __h18_lift_003e0530(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = __h18_call_00226690(r0, r1, r2, r3);
    r1 = r0;
    r2 = 0x0u;
    r0 = r4;
    r0 = __h18_call_003e00cc(r0, r1, r2, r3);
    r1 = r0;
    r2 = 0x0u;
    r0 = (r4) + (0x3cu);
    r0 = __h18_call_003e0368(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x60u);
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r2 = 0x0u;
    r0 = r0;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r0;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_003e0590; }
    r0 = _cfg_rd32((r4 + 0x20u));
    r2 = 0x1u;
    r0 = __h18_call_00226690(r0, r1, r2, r3);
L_003e0590:;
    r1 = _cfg_rd32((r4 + 0x16u));
    r2 = _cfg_rd8((r4 + 0x19u));
    r1 = (r1) & ~(0xff000000u);
    r2 = (r1) | ((r2 << 24u));
    r1 = 0xf0099u;
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = _cfg_ror32(r1, 16u);
    r1 = 0xf009au;
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V); }
    if (Z) { goto L_003e06bc; }
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (!Z) { r2 = 0x0u; }
    if (Z) { goto L_003e06bc; }
L_003e05dc:;
    r3 = _cfg_rd8((r4 + 0xbu));
    r12 = _cfg_rd8((r4 + 0x8u));
    r2 = (r2 << 2u);
    r5 = _cfg_rd8((r4 + 0xau));
    (void)_cfg_sub_f(r12, 0xcu, N, Z, C, V);
    r2 = (r2) | ((r3 << 1u));
    if (Z) { r3 = 0x2u; }
    if (!Z) { r3 = 0x0u; }
    r12 = _cfg_rd8((r4 + 0x9u));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V); }
    r2 = (r2) | ((r3 << 4u));
    r2 = (r2) | ((r12 << 8u));
    if (Z) { r1 = 0x1u; }
    if (!Z) { r1 = 0x0u; }
    r2 = (r2) | ((r5 << 12u));
    r2 = (r2) | ((r1 << 24u));
    r1 = 0xf009bu;
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    r3 = 0xf009cu;
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r2 = _cfg_rd8((r4 + 0xcu));
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003e06e0; }
    s[1] = _cfg_rd32((r4 + 0x10u));
    s[2] = 0x0u;
    r2 = s[1];
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_003e06d0; }
    r2 = (r2 << 1u);
    r12 = 0xffu;
    (void)_cfg_sub_f(r12, (r2 >> 24u), N, Z, C, V);
    if (Z) { goto L_003e06d0; }
    r2 = 0x45800000u;
    s[0] = 0x41800000u;
    s[4] = 0x43800000u;
    s[3] = 0x45800000u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[2]; }
    if (!Z && (N == V)) { goto L_003e06c4; }
    r1 = s[0];
    (void)_cfg_sub_f(r1, 0x46000000u, N, Z, C, V);
    if (N != V) { r1 = s[0]; }
    if (N == V) { s[0] = 0x45fff800u; }
    if (N != V) { (void)_cfg_sub_f(r1, r2, N, Z, C, V); }
    if (N != V) { goto L_003e06c4; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = s[0];
    goto L_003e06d0;
L_003e06bc:;
    r2 = 0x1u;
    goto L_003e05dc;
L_003e06c4:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = s[0];
L_003e06d0:;
    r2 = _cfg_rd8((r4 + 0x15u));
    r12 = _cfg_rd8((r4 + 0x14u));
    r1 = (r1) | ((r2 << 16u));
    r1 = (r1) | ((r12 << 24u));
L_003e06e0:;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    r0 = _b + 8u;
    }
    r3 = _cfg_rd32(r4);
    r2 = 0xf009du;
    r3 = (r3 >> 3u);
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    r1 = (r2) + (0x1u);
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    r2 = _cfg_rd8((r4 + 0x8u));
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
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

// DECOMP_FUNC(0x0037ece4, 520)
extern "C" u32 __h18_lift_0037ece4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037ece4");
extern "C" u32 __h18_lift_0037ece4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r7 = r0;
    sp -= 40u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    sp = (sp) - (0xcu);
    r0 = _cfg_rd8(r1);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037eecc; }
    r1 = _cfg_rd8((r6 + 0xdu));
    s[5] = 0x3c010204u;
    s[0] = _cfg_rd32((r7 + 0x14u));
    s[3] = r1;
    r0 = _cfg_rd8((r6 + 0xeu));
    s[4] = _cfg_rd32((r6 + 0x14u));
    s[1] = _cfg_rd32((r7 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!C || Z) { r0 = (r0) - (0x3fu); }
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    if (C && !Z) { r0 = (r0) - (0x40u); }
    s[2] = 0x3c820821u;
    s[18] = 0x3f800000u;
    r9 = _cfg_rd8((r7 + 0x2cu));
    s[17] = _cfg_rd32((r7 + 0x18u));
    s[19] = 0x0u;
    s[20] = _cfg_rd32((r7 + 0x30u));
    s[23] = _cfg_rd32((r7 + 0x28u));
    r4 = 0x0u;
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[5]));
    r8 = sp;
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32((r6 + 0x18u));
    s[24] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = r0;
    r0 = _cfg_rd8((r6 + 0xfu));
    (void)_cfg_sub_f(r0, 0x3fu, N, Z, C, V);
    if (C && !Z) { r0 = (r0) + (0x1u); }
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    s[0] = _cfg_rd32((r6 + 0x1cu));
    if (C && !Z) { s[2] = 0x3c800000u; }
    s[16] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    s[1] = r0;
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[2])));
    s[2] = _cfg_rd32((r7 + 0x20u));
    s[1] = _cfg_rd32((r7 + 0x24u));
    s[21] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[18]));
    s[22] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[0]));
L_0037eda4:;
    r5 = (r8) + ((r4 << 2u));
    r1 = (r4) & (0xffu);
    _cfg_wr32(r5, s[19]);
    r0 = r7;
    r0 = __h18_call_003e7430(r0, r1, r2, r3);
    s[1] = _cfg_rd32(r5);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(r5, s[0]);
    if (N != V) { goto L_0037eda4; }
    r0 = _cfg_rd8((r6 + 0xcu));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[19] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[18])); }
    if (!Z && (N == V)) { s[18] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[18])); }
    if (Z || (N != V)) { goto L_0037eecc; }
L_0037ede8:;
    r0 = (r6) + ((r5 << 2u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r7 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037eebc; }
    s[0] = s[24];
    r0 = r7;
    r0 = __h18_call_00157588(r0, r1, r2, r3);
    s[0] = s[17];
    r0 = r7;
    r0 = __h18_call_00157528(r0, r1, r2, r3);
    s[0] = s[21];
    r0 = r7;
    r0 = __h18_call_00157348(r0, r1, r2, r3);
    s[0] = s[23];
    r1 = r9;
    r0 = r7;
    r0 = __h18_call_001573d4(r0, r1, r2, r3);
    s[0] = s[20];
    r0 = r7;
    r0 = __h18_call_0015736c(r0, r1, r2, r3);
    r4 = 0x0u;
L_0037ee40:;
    r1 = (r4) & (0xffu);
    r0 = (r8) + ((r4 << 2u));
    s[0] = _cfg_rd32(r0);
    r0 = r7;
    r0 = __h18_call_0015754c(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_0037ee40; }
    r0 = _cfg_rd8((r6 + 0xcu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_0037ee78; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0037ee90; }
    goto L_0037eeb0;
L_0037ee78:;
    s[0] = s[16];
    r0 = r7;
    r0 = __h18_call_0015743c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0037eeb0;
L_0037ee90:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    s[0] = s[16];
    if (Z) { s[0] = s[18]; }
    if (Z) { goto L_0037eea8; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { s[0] = s[19]; }
L_0037eea8:;
    r0 = r7;
    r0 = __h18_call_0015743c(r0, r1, r2, r3);
L_0037eeb0:;
    s[0] = s[22];
    r0 = r7;
    r0 = __h18_call_001573b0(r0, r1, r2, r3);
L_0037eebc:;
    r0 = _cfg_rd8((r6 + 0xcu));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0037ede8; }
L_0037eecc:;
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    s[24] = _cfg_rd32(sp + 32u); s[25] = _cfg_rd32(sp + 36u);
    sp += 40u;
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

// DECOMP_FUNC(0x003dcf3c, 528)
extern "C" u32 __h18_lift_003dcf3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dcf3c");
extern "C" u32 __h18_lift_003dcf3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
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
    r6 = (r0) + (0x1c00u);
    r6 = (r6) + (0xfcu);
    r7 = r0;
    r0 = _cfg_rd32(r6);
    sp = (sp) - (0x104u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dd134; }
    r8 = 0x435d00u;
    r4 = 0x0u;
    r9 = 0x108u;
    r10 = (sp) + (0x80u);
L_003dcf6c:;
    r1 = (r4) + ((r4 << 1u));
    r0 = _cfg_rd32(r6);
    r1 = (r1) + ((r4 << 3u));
    r1 = (r9) + ((r1 << 1u));
    r5 = (r0) + (r1);
    r0 = r5;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dd128; }
    r1 = 0x400960u;
    r0 = r5;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dd128; }
    r0 = 0x400958u;
    r1 = r5;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dd128; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dcff0; }
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32(r8);
    r0 = r5;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dd128; }
L_003dcff0:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dd028; }
    r1 = _cfg_rd32((r8 + 0x4u));
    r0 = r5;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dd128; }
    r1 = _cfg_rd32((r8 + 0x8u));
    r0 = r5;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dd128; }
L_003dd028:;
    r0 = r5; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003dd044; }
    r1 = _cfg_rd32((r8 + 0x10u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dd128; }
L_003dd044:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dd070; }
    r0 = _cfg_rd32((r8 + 0xcu));
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32((r8 + 0xcu));
    r0 = r5;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dd128; }
L_003dd070:;
    r0 = r5; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003dd08c; }
    r1 = _cfg_rd32((r8 + 0x14u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dd128; }
L_003dd08c:;
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x80u;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x400910u;
    r2 = r5;
    r0 = (sp) + (0x80u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = r10;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = sp;
    /* nop/hint */
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dd128; }
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r7) + ((r0 << 2u));
    r5 = (r0) + (0x2000u);
    r5 = (r5) + (0x390u);
    r11 = _cfg_rd32((r5 + 0x4u));
    r0 = _cfg_rd8(r11);
    (void)_cfg_sub_f(r0, 0x56u, N, Z, C, V);
    if (!Z) { goto L_003dd128; }
    r0 = _cfg_rd8((r11 + 0x1u));
    (void)_cfg_sub_f(r0, 0x45u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r11 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x52u, N, Z, C, V); }
    if (!Z) { goto L_003dd128; }
    r0 = (r5) + (0x8u);
    r0 = __h18_call_0024a80c(r0, r1, r2, r3);
    r1 = r11;
    _cfg_wr8(r5, r0);
    r0 = __h18_call_00249fac(r0, r1, r2, r3);
    _cfg_wr8(r5, r0);
L_003dd128:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003dcf6c; }
L_003dd134:;
    sp = (sp) + (0x104u);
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

// DECOMP_FUNC(0x00377638, 552)
extern "C" u32 __h18_lift_00377638(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00377638");
extern "C" u32 __h18_lift_00377638(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[6] = s[1];
    s[1] = s[0];
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0xcu);
    s[21] = s[2];
    s[19] = s[3];
    s[20] = s[4];
    s[22] = s[5];
    s[0] = s[6];
    r4 = r1;
    r5 = r2;
    r2 = (sp) + (0x4u);
    r1 = sp;
    r0 = __h18_call_00377860(r0, r1, r2, r3);
    s[6] = _cfg_u32((-_cfg_f32(s[20])));
    s[0] = _cfg_rd32(sp);
    s[1] = s[19];
    s[5] = _cfg_u32((-_cfg_f32(s[19])));
    s[2] = 0x0u;
    s[3] = 0xbf800000u;
    _cfg_vcmp_f(s[0], s[6], N, Z, C, V);
    s[18] = 0x3f800000u;
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_003776bc; }
    s[4] = s[3];
    s[3] = s[2];
    s[2] = s[6];
    s[1] = 0xc0490fdbu;
    r0 = __h18_call_00235f4c(r0, r1, r2, r3);
    s[17] = s[0];
    s[16] = s[18];
    goto L_003777d0;
L_003776bc:;
    r1 = 0xbfc90fdbu;
    r0 = s[0];
    s[7] = 0xbfc90fdbu;
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C) { goto L_003776f4; }
    s[17] = s[3];
    s[4] = s[2];
    s[3] = s[18];
    s[2] = s[7];
    s[1] = s[6];
    r0 = __h18_call_00235f4c(r0, r1, r2, r3);
    s[16] = s[0];
    /* nop/hint */
    goto L_003777d0;
L_003776f4:;
    _cfg_vcmp_f(s[0], s[5], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00377724; }
    s[17] = s[3];
    s[4] = s[3];
    s[3] = s[2];
    s[2] = s[5];
    s[1] = s[7];
    r0 = __h18_call_00235f4c(r0, r1, r2, r3);
    s[16] = s[0];
    /* nop/hint */
    goto L_003777d0;
L_00377724:;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00377750; }
    s[2] = s[1];
    s[4] = s[18];
    s[16] = s[3];
    s[1] = s[5];
    r0 = __h18_call_00235f4c(r0, r1, r2, r3);
    s[17] = s[0];
    /* nop/hint */
    goto L_003777d0;
L_00377750:;
    r1 = 0x3fc90fdbu;
    r0 = s[0];
    s[5] = 0x3fc90fdbu;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_00377780; }
    s[4] = s[2];
    s[17] = s[18];
    s[2] = s[5];
    r0 = __h18_call_00235f4c(r0, r1, r2, r3);
    s[16] = s[0];
    /* nop/hint */
    goto L_003777d0;
L_00377780:;
    s[1] = s[20];
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_003777b4; }
    s[4] = s[18];
    s[3] = s[2];
    s[2] = s[20];
    s[1] = s[5];
    s[17] = s[4];
    r0 = __h18_call_00235f4c(r0, r1, r2, r3);
    s[16] = s[0];
    /* nop/hint */
    goto L_003777d0;
L_003777b4:;
    s[4] = s[2];
    s[3] = s[18];
    s[1] = s[20];
    s[2] = 0x40490fdbu;
    r0 = __h18_call_00235f4c(r0, r1, r2, r3);
    s[17] = s[0];
    s[16] = s[18];
L_003777d0:;
    s[0] = s[19];
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[19] = s[0];
    s[0] = s[20];
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[19]) + _cfg_f32(s[0]));
    s[1] = 0x3f000000u;
    s[19] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = s[20];
    r0 = __h18_call_00282600(r0, r1, r2, r3);
    s[2] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[0]));
    s[1] = _cfg_rd32((sp + 0x4u));
    s[3] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[21]));
    s[0] = _cfg_u32(_cfg_f32(s[19]) / _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[21]));
    s[4] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[2])));
    _cfg_wr32(r4, s[1]);
    s[0] = _cfg_u32(_cfg_f32(s[4]) + _cfg_f32(s[18]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[22]));
    _cfg_wr32(r5, s[0]);
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00395548, 556)
extern "C" u32 __h18_lift_00395548(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00395548");
extern "C" u32 __h18_lift_00395548(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, lr);
    r4 = r0;
    s[0] = 0x42480000u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xcu);
    r0 = _cfg_rd32((r0 + 0x70u));
    s[17] = 0x0u;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_00395590; }
    s[1] = _cfg_rd32((r4 + 0x78u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x78u), s[1]);
    _cfg_vcmp_f(s[1], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_00395590; }
    _cfg_wr32((r4 + 0x78u), s[17]);
    r0 = (r0) & ~(0x1u);
    _cfg_wr32((r4 + 0x70u), r0);
L_00395590:;
    r0 = _cfg_rd32((r4 + 0x58u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (C) { goto L_003955b4; }
    s[1] = _cfg_rd32((r4 + 0x78u));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x78u), s[0]);
    r0 = _cfg_rd32((r4 + 0x70u));
    r0 = (r0) | (0x2u);
    _cfg_wr32((r4 + 0x70u), r0);
L_003955b4:;
    r0 = _cfg_rd32((r4 + 0x6cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00395710; }
    s[0] = _cfg_rd32((r4 + 0x28u));
    s[1] = _cfg_rd32((r4 + 0x74u));
    r5 = 0x4474f4u;
    r1 = 0x3f666666u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(sp, s[0]);
    s[0] = _cfg_rd32((r4 + 0x2cu));
    s[1] = _cfg_rd32((r4 + 0x78u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x4u), s[0]);
    s[1] = _cfg_rd32((r4 + 0x30u));
    s[2] = _cfg_rd32((r4 + 0x7cu));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x8u), s[1]);
    r0 = _cfg_rd32(r5);
    s[1] = _cfg_rd32((r0 + 0x2bcu));
    r0 = s[1];
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_00395690; }
    s[3] = 0x3f666666u;
    s[2] = 0x41200000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[16] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    _cfg_vcmp_f(s[16], s[17], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { s[16] = s[17]; }
    if (!C) { goto L_00395638; }
    r0 = s[16];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[16] = 0x3f800000u; }
L_00395638:;
    s[1] = 0x42c80000u;
    r2 = sp;
    r1 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[16]) * _cfg_f32(s[1])));
    _cfg_wr32((sp + 0x4u), s[0]);
    r0 = _cfg_rd32((r4 + 0x6cu));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    r1 = _cfg_rd32(r5);
    s[0] = 0xc2700000u;
    s[1] = 0x43340000u;
    r0 = _cfg_rd32((r4 + 0x6cu));
    s[2] = _cfg_rd32((r1 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[0]));
    r1 = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    s[2] = s[17];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003956bc;
L_00395690:;
    r0 = _cfg_rd32((r4 + 0x6cu));
    r2 = sp;
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x6cu));
    r1 = (r4) + (0x40u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c880(r0, r1, r2, r3);
L_003956bc:;
    r0 = _cfg_rd32((r4 + 0x6cu));
    r2 = (r4) + (0x4cu);
    r1 = 0x0u;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0025c0f0(r0, r1, r2, r3);
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x22u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x6cu));
    r1 = _cfg_rd32(r0);
    r2 = (r1) & (0x2u);
    if (Z) { goto L_0039571c; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00395710; }
    r2 = (r1) | (0x2u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r1);
L_00395710:;
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    { 
#if defined(__arm__)
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
#endif
 return r0; }
L_0039571c:;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00395710; }
    r2 = (r1) & ~(0x2u);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r1);
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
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

// DECOMP_FUNC(0x0034a218, 556)
extern "C" u32 __h18_lift_0034a218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0034a218");
extern "C" u32 __h18_lift_0034a218(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = r1;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0x34u);
    r0 = 0xb4u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_0034a24c; }
    r1 = r4;
    r0 = __h18_call_0034b22c(r0, r1, r2, r3);
    r4 = r0;
L_0034a24c:;
    r0 = _cfg_rd32((r5 + 0x4u));
    s[17] = 0x3f800000u;
    s[16] = 0x0u;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = __h18_call_0027dc18(r0, r1, r2, r3);
    s[1] = 0x43800000u;
    r1 = 0x1u;
    r0 = sp;
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = s[16];
    s[0] = s[16];
    r0 = __h18_call_00292c7c(r0, r1, r2, r3);
    s[5] = _cfg_rd32(sp);
    s[4] = _cfg_rd32((sp + 0x10u));
    s[3] = _cfg_rd32((sp + 0x4u));
    s[18] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[17]));
    s[19] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[17]));
    s[1] = _cfg_rd32((sp + 0x14u));
    s[2] = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_rd32((sp + 0x18u));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[3]) * _cfg_f32(s[16])));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[1]) * _cfg_f32(s[16])));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[2]) * _cfg_f32(s[16])));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[0]) * _cfg_f32(s[16])));
    r0 = __h18_call_0027dc18(r0, r1, r2, r3);
    s[20] = 0x3f000000u;
    s[21] = 0x40000000u;
    s[1] = _cfg_rd32((r5 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[20]));
    s[2] = _cfg_rd32((r4 + 0x34u));
    s[3] = _cfg_rd32((r4 + 0x30u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[20]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[20]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[20])));
    _cfg_wr32((r4 + 0xcu), s[1]);
    _cfg_wr32((r4 + 0x10u), s[0]);
    _cfg_wr32((r4 + 0x14u), s[16]);
    r0 = __h18_call_0027dc18(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r5 + 0x18u));
    s[1] = _cfg_u32((-_cfg_f32(s[1])));
    s[18] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_0027dc18(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[20]));
    s[1] = _cfg_rd32((r5 + 0x14u));
    s[2] = 0x3f360b61u;
    r0 = sp;
    r1 = 0x1u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[1] = s[16];
    r0 = __h18_call_00292c7c(r0, r1, r2, r3);
    s[8] = _cfg_rd32(sp);
    s[7] = _cfg_rd32((sp + 0x10u));
    s[6] = _cfg_rd32((sp + 0x20u));
    s[18] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[16]));
    s[19] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[16]));
    s[22] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[16]));
    s[5] = _cfg_rd32((sp + 0x4u));
    s[4] = _cfg_rd32((sp + 0x14u));
    s[3] = _cfg_rd32((sp + 0x24u));
    s[2] = _cfg_rd32((sp + 0x8u));
    s[1] = _cfg_rd32((sp + 0x18u));
    s[0] = _cfg_rd32((sp + 0x28u));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[5]) * _cfg_f32(s[17])));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[4]) * _cfg_f32(s[17])));
    s[22] = _cfg_u32(_cfg_f32(s[22]) + (_cfg_f32(s[3]) * _cfg_f32(s[17])));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[2]) * _cfg_f32(s[16])));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[1]) * _cfg_f32(s[16])));
    s[22] = _cfg_u32(_cfg_f32(s[22]) + (_cfg_f32(s[0]) * _cfg_f32(s[16])));
    r0 = __h18_call_0027dc18(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[20]));
    r0 = (r5) + (0xcu);
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[19]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[22]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x3cu), s[0]);
    _cfg_wr32((r4 + 0x40u), s[2]);
    _cfg_wr32((r4 + 0x44u), s[1]);
    r0 = __h18_call_0027dc18(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[20]));
    s[16] = _cfg_rd32((r5 + 0x1cu));
    s[1] = _cfg_rd32((r5 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[1]) * _cfg_f32(s[0])));
    r0 = __h18_call_0027dc18(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[20]));
    s[17] = _cfg_rd32((r5 + 0x20u));
    s[1] = _cfg_rd32((r5 + 0x2cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[1]) * _cfg_f32(s[0])));
    r0 = __h18_call_0027dc18(r0, r1, r2, r3);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[20]));
    s[1] = _cfg_rd32((r5 + 0x24u));
    s[2] = _cfg_rd32((r5 + 0x30u));
    r0 = (r4) + (0x54u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[0])));
    _cfg_wr32((r4 + 0x5cu), s[1]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r0 = _cfg_rd32((r5 + 0x34u));
    _cfg_wr32((r4 + 0x48u), r0);
    r0 = _cfg_rd32((r5 + 0x38u));
    _cfg_wr32((r4 + 0x4cu), r0);
    r0 = _cfg_rd32((r5 + 0x3cu));
    _cfg_wr32((r4 + 0x50u), r0);
    sp = (sp) + (0x34u);
    r0 = r4;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036a314, 568)
extern "C" u32 __h18_lift_0036a314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036a314");
extern "C" u32 __h18_lift_0036a314(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    r4 = (r0) + (0x30u);
    { u32 _b = r1;
    r2 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    s[2] = 0x4222f983u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r2 = (r1) + (0xcu);
    s[3] = _cfg_rd32((r1 + 0x14u));
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r2 = 0x47800000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[3] = 0x0u;
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    _cfg_vcmp_f(s[1], s[3], N, Z, C, V);
    if (!C) { r4 = 0x1u; }
    if (C) { r4 = 0x0u; }
    r3 = s[0];
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[3], N, Z, C, V);
    if (!C) { r5 = 0x1u; }
    if (C) { r5 = 0x0u; }
    /* vmrs apsr_nzcv, fpscr */
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[2])));
    s[3] = 0x47800000u;
    if (!C) { r6 = 0x1u; }
    if (C) { r6 = 0x0u; }
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (N != V) { goto L_0036a3a4; }
L_0036a394:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r3 = s[0];
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (N == V) { goto L_0036a394; }
L_0036a3a4:;
    r3 = s[1];
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (N != V) { goto L_0036a3c0; }
L_0036a3b0:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r3 = s[1];
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (N == V) { goto L_0036a3b0; }
L_0036a3c0:;
    r3 = s[2];
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (N != V) { goto L_0036a3dc; }
L_0036a3cc:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r3 = s[2];
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (N == V) { goto L_0036a3cc; }
L_0036a3dc:;
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r2 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r2 = ((r2) & 0xFFFFu);
    r3 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r3 = ((r3) & 0xFFFFu);
    s[4] = r3;
    r3 = (r3) & (0xffu);
    r12 = s[3];
    s[3] = r2;
    s[5] = _cfg_u32(static_cast<float>(s[4]));
    r2 = (r2) & (0xffu);
    r12 = ((r12) & 0xFFFFu);
    s[4] = r12;
    r7 = (r12) & (0xffu);
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    r12 = 0x407fc0u;
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    r3 = (r12) + ((r3 << 4u));
    r2 = (r12) + ((r2 << 4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    r12 = (r12) + ((r7 << 4u));
    s[7] = _cfg_rd32((r3 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32(r3);
    r3 = (r3) + (0x8u);
    s[5] = _cfg_rd32(r2);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[4]));
    s[6] = _cfg_rd32(r12);
    s[8] = _cfg_rd32((r2 + 0x8u));
    s[4] = _cfg_rd32((r12 + 0x4u));
    r12 = (r12) + (0x8u);
    { u32 _b = r3;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[0]) * _cfg_f32(s[8])));
    s[9] = _cfg_rd32((r2 + 0x4u));
    s[10] = _cfg_rd32((r2 + 0xcu));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    { u32 _b = r12;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[0]) * _cfg_f32(s[10])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[1]) * _cfg_f32(s[12])));
    r2 = 0x0u;
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[2]) * _cfg_f32(s[13])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { s[6] = _cfg_u32((-_cfg_f32(s[6]))); }
    s[2] = _cfg_u32((-_cfg_f32(s[3])));
    s[8] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[4]));
    s[1] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[7]));
    s[0] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[6]));
    s[10] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[6]));
    _cfg_wr32((r0 + 0x20u), s[2]);
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[7]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[7]));
    s[7] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[7]));
    _cfg_wr32(r0, s[4]);
    s[2] = s[0];
    _cfg_wr32((r0 + 0x10u), s[6]);
    _cfg_wr32((r0 + 0x24u), s[5]);
    _cfg_wr32((r0 + 0x28u), s[7]);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[8]) * _cfg_f32(s[3])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[0] = s[10];
    s[0] = _cfg_u32((-_cfg_f32(s[0])) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[1] = _cfg_u32((-_cfg_f32(s[1])) + (_cfg_f32(s[10]) * _cfg_f32(s[3])));
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr32((r0 + 0x18u), s[1]);
    _cfg_wr32((r0 + 0x8u), s[2]);
    _cfg_wr32((r0 + 0x14u), s[8]);
    _cfg_wr32((r0 + 0xcu), r2);
    _cfg_wr32((r0 + 0x1cu), r2);
    _cfg_wr32((r0 + 0x2cu), r2);
    { u32 _a = (r1 + 0x18u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r1 = _cfg_rd32((r1 + 0x20u));
    _cfg_wr32((r0 + 0x2cu), r1);
    _cfg_wr32((r0 + 0xcu), r2);
    _cfg_wr32((r0 + 0x1cu), r3);
    r1 = _cfg_rd32((r0 + 0x3cu));
    r1 = (r1) | (0x800u);
    _cfg_wr32((r0 + 0x3cu), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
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

// DECOMP_FUNC(0x003c3218, 584)
extern "C" u32 __h18_lift_003c3218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c3218");
extern "C" u32 __h18_lift_003c3218(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 344));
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
    r7 = r1;
    r0 = 0x435dc0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xd8u);
    r0 = _cfg_rd32(r0);
    s[16] = 0x43800000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003c325c; }
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    s[0] = s[16];
    s[1] = 0x0u;
    r0 = __h18_call_00256464(r0, r1, r2, r3);
L_003c3250:;
    sp = (sp) + (0xd8u);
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
L_003c325c:;
    r0 = sp;
    r1 = 0x74u;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r10 = 0x0u;
    r8 = 0x434388u;
    s[0] = 0x3f800000u;
    _cfg_wr32(sp, r10);
    _cfg_wr32((sp + 0x4u), r10);
    _cfg_wr32((sp + 0x8u), r10);
    _cfg_wr32((sp + 0xcu), r10);
    _cfg_wr32((sp + 0x10u), r10);
    _cfg_wr32((sp + 0x14u), r10);
    _cfg_wr32((sp + 0x30u), s[0]);
    _cfg_wr32((sp + 0x34u), s[0]);
    r0 = _cfg_rd8(r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = r7;
    if (Z) { goto L_003c3320; }
    r0 = __h18_call_003bc35c(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = r3;
    r1 = r7;
    r0 = sp;
    r0 = __h18_call_003bc470(r0, r1, r2, r3);
L_003c32bc:;
    r5 = 0x0u;
    r0 = 0x3u;
    r0 = __h18_call_002200f8(r0, r1, r2, r3);
    r6 = r0;
    r4 = 0x0u;
    r9 = sp;
L_003c32d4:;
    r0 = _cfg_rd32((r9 + (r4 << 2u)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c3300; }
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r1 = (r6) * (r5);
    s[0] = r1;
    s[1] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = s[16];
    r0 = __h18_call_00256464(r0, r1, r2, r3);
    r5 = (r5) + (0x1u);
L_003c3300:;
    r0 = (r4) + (0x1u);
    r4 = ((r0) & 0xFFFFu);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (!C) { goto L_003c32d4; }
    r0 = _cfg_rd8(r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003c33e0; }
    goto L_003c3340;
L_003c3320:;
    /* nop */
    r0 = __h18_call_0023ec74(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_003bc204(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003c32bc;
L_003c3340:;
    r0 = 0x4004f4u;
    r1 = (sp) + (0x78u);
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
    r1 = (sp) + (0x98u);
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
    r0 = r7;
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
    r0 = __h18_call_003bc3c0(r0, r1, r2, r3);
    s[17] = 0x43000000u;
    s[0] = s[16];
    r1 = (sp) + (0x78u);
    s[1] = s[17];
    r0 = (r1) + ((r0 << 5u));
    r0 = __h18_call_00256464(r0, r1, r2, r3);
    r0 = r7;
    /* nop */
    r0 = __h18_call_0025c294(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r2 = r0;
    _cfg_wr32((sp + 0xb8u), r10);
    _cfg_wr32((sp + 0xbcu), r10);
    _cfg_wr32((sp + 0xc0u), r10);
    r1 = (0x3c33b0u) + (0x94u);
    r0 = (sp) + (0xb8u);
    _cfg_wr32((sp + 0xc4u), r10);
    _cfg_wr32((sp + 0xc8u), r10);
    _cfg_wr32((sp + 0xccu), r10);
    _cfg_wr32((sp + 0xd0u), r10);
    _cfg_wr32((sp + 0xd4u), r10);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    s[0] = r6;
    r0 = (sp) + (0xb8u);
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    s[0] = s[16];
    r0 = __h18_call_00256464(r0, r1, r2, r3);
L_003c33e0:;
    s[17] = 0x432a0000u;
    s[0] = s[16];
    r0 = (0x3c33f0u) + (0x64u);
    s[1] = s[17];
    r0 = __h18_call_00256464(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r8 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003c3250; }
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    s[0] = r6;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[17]));
    s[0] = s[16];
    r0 = __h18_call_00256464(r0, r1, r2, r3);
    sp = (sp) + (0xd8u);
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

// DECOMP_FUNC(0x003bcbf8, 584)
extern "C" u32 __h18_lift_003bcbf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bcbf8");
extern "C" u32 __h18_lift_003bcbf8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x20u));
    sp = (sp) - (0x18u);
    r6 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x20u)); }
    if (!Z) { goto L_003bcd04; }
    r0 = __h18_call_002a5058(r0, r1, r2, r3);
    r0 = 0x407eb4u;
    r1 = 0x0u;
    r0 = __h18_call_002a0c54(r0, r1, r2, r3);
    r0 = 0x407ea0u;
    r0 = __h18_call_00263e48(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = __h18_call_002a06dc(r0, r1, r2, r3);
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    r5 = r0;
    r0 = (sp) + (0x10u);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x18u));
    r3 = (sp) + (0xcu);
    r2 = (sp) + (0x14u);
    r1 = (sp) + (0x8u);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002a88dc(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x8u));
    s[1] = 0x43340000u;
    s[2] = 0x3ea2f983u;
    r2 = (sp) + (0xcu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r1 = 0x1u;
    r0 = r5;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x8u), s[0]);
    { u32 _b = r2;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_002c1ffc(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_00298fec(r0, r1, r2, r3);
    r0 = 0x407e8cu;
    r1 = 0x38u;
    r0 = __h18_call_0029bddc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bccf0; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x1u;
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { goto L_003bccf0; }
    r1 = (r1) & ~(0x4u);
    _cfg_wr32(r0, r1);
    r1 = _cfg_rd32((r0 + 0x8u));
    s[0] = 0x3f800000u;
    _cfg_wr32((r1 + 0x74u), s[0]);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[0] = _cfg_rd32((r0 + 0x78u));
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
L_003bccf0:;
    _cfg_wr8(r4, r6);
    _cfg_wr8((r4 + 0x2u), r6);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x20u), r0);
L_003bcd04:;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003bce00; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = __h18_call_0026394c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { goto L_003bcd2c; }
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bcd44; }
L_003bcd2c:;
    r0 = _cfg_rd8((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bcd6c; }
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003bcd64; }
L_003bcd44:;
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
L_003bcd64:;
    _cfg_wr8((r4 + 0x1u), r6);
    _cfg_wr8((r4 + 0x24u), r5);
L_003bcd6c:;
    /* nop */
    r0 = __h18_call_00282d98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003bce00; }
    r0 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bce00; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    _cfg_wr32((r4 + 0x28u), r0);
    if (N != V) { goto L_003bce00; }
    _cfg_wr8((r4 + 0x1u), r5);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r5);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_00152af8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    /* nop */
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r5);
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = 0x0u;
    r0 = __h18_call_0029c56c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    /* nop */
    r0 = __h18_call_002637b4(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x18u), r5);
    r0 = __h18_call_002a7604(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x3u), r6);
L_003bce00:;
    r0 = 0x0u;
    r0 = __h18_call_002bffbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003bce20; }
    r0 = __h18_call_00282d98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x24u), r6); }
L_003bce20:;
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003dbe48, 588)
extern "C" u32 __h18_lift_003dbe48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dbe48");
extern "C" u32 __h18_lift_003dbe48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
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
    r7 = (r0) + (0x1c00u);
    r7 = (r7) + (0xfcu);
    r8 = r0;
    r0 = _cfg_rd32(r7);
    sp = (sp) - (0x104u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dc078; }
    r9 = 0x435d00u;
    r11 = 0x4006b0u;
    r6 = 0x0u;
    r10 = (sp) + (0x80u);
L_003dbe78:;
    r0 = _cfg_rd32(r7);
    r1 = (r6) + ((r6 << 1u));
    r1 = (r1) + ((r6 << 3u));
    r4 = (r0) + ((r1 << 1u));
    r0 = r4;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dc06c; }
    r1 = (0x3dbea4u) + (0x1e4u);
    r0 = r4;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dc06c; }
    r0 = 0x400958u;
    r1 = r4;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dc06c; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dbef8; }
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32(r9);
    r0 = r4;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dc06c; }
L_003dbef8:;
    r0 = r4; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003dbf14; }
    r1 = _cfg_rd32((r9 + 0x10u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dc06c; }
L_003dbf14:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dbf40; }
    r0 = _cfg_rd32((r9 + 0xcu));
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32((r9 + 0xcu));
    r0 = r4;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dc06c; }
L_003dbf40:;
    r0 = r4; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003dbf5c; }
    r1 = _cfg_rd32((r9 + 0x14u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dc06c; }
L_003dbf5c:;
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x80u;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x400910u;
    r2 = r4;
    r0 = (sp) + (0x80u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = r10;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = sp;
    /* nop/hint */
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dc06c; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x80u), r4);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_003dc024; }
L_003dbfb8:;
    r5 = (r11) + ((r4 << 5u));
    r0 = r5;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = r5;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003dbff0; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xbu, N, Z, C, V);
    if (N != V) { goto L_003dbfb8; }
    goto L_003dc024;
L_003dbff0:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003dc024; }
    r0 = ((r4 << 3u)) - (r4);
    r1 = ((r6 << 3u)) - (r6);
    r0 = (r0) + ((r0 << 2u));
    r1 = (r1) + ((r1 << 2u));
    r0 = (r8) + ((r0 << 2u));
    r0 = (r0) + (0x25c0u);
    r1 = (r8) + ((r1 << 2u));
    r0 = _cfg_rd8(r0);
    r1 = (r1) + (0x1d00u);
    _cfg_wr8(r1, r0);
    goto L_003dc06c;
L_003dc024:;
    r0 = ((r6 << 3u)) - (r6);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r8) + ((r0 << 2u));
    r4 = (r0) + (0x1d00u);
    r5 = _cfg_rd32((r4 + 0x4u));
    r0 = _cfg_rd8(r5);
    (void)_cfg_sub_f(r0, 0x56u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0x1u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x45u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd8((r5 + 0x2u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x52u, N, Z, C, V); }
    if (!Z) { goto L_003dc06c; }
    r0 = (r4) + (0x8u);
    r0 = __h18_call_0024a80c(r0, r1, r2, r3);
    r1 = r5;
    _cfg_wr8(r4, r0);
    r0 = __h18_call_00249fac(r0, r1, r2, r3);
    _cfg_wr8(r4, r0);
L_003dc06c:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003dbe78; }
L_003dc078:;
    sp = (sp) + (0x104u);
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

// DECOMP_FUNC(0x003da814, 608)
extern "C" u32 __h18_lift_003da814(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003da814");
extern "C" u32 __h18_lift_003da814(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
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
    r7 = (r0) + (0x1c00u);
    r7 = (r7) + (0xfcu);
    r8 = r0;
    r0 = _cfg_rd32(r7);
    sp = (sp) - (0x104u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003daa58; }
    r9 = 0x435d00u;
    r5 = 0x0u;
    r10 = 0x58u;
    r11 = (sp) + (0x80u);
L_003da844:;
    r1 = (r5) + ((r5 << 1u));
    r0 = _cfg_rd32(r7);
    r1 = (r1) + ((r5 << 3u));
    r1 = (r10) + ((r1 << 1u));
    r6 = (r0) + (r1);
    r0 = r6;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003daa48; }
    r1 = (0x3da874u) + (0x1f0u);
    r0 = r6;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003daa48; }
    r0 = 0x400958u;
    r1 = r6;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003daa48; }
    r0 = r6; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003da8b8; }
    r1 = _cfg_rd32((r9 + 0x10u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003daa48; }
L_003da8b8:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003da8e4; }
    r0 = _cfg_rd32((r9 + 0xcu));
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32((r9 + 0xcu));
    r0 = r6;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003daa48; }
L_003da8e4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003da948; }
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32(r9);
    r0 = r6;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_003da948; }
L_003da910:;
    r1 = 0x400950u;
    r2 = _cfg_rd32(r9);
    r3 = r4;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = r6;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003da9fc; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xbu, N, Z, C, V);
    if (N != V) { goto L_003da910; }
L_003da948:;
    r0 = r6; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003da964; }
    r1 = _cfg_rd32((r9 + 0x14u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003daa48; }
L_003da964:;
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x80u;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x400910u;
    r2 = r6;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = r11;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = sp;
    /* nop */
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003daa48; }
    r0 = ((r5 << 3u)) - (r5);
    r6 = sp;
    r0 = (r0) + ((r0 << 2u));
    r1 = 0x2fu;
    r0 = (r8) + ((r0 << 2u));
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0xf30u);
    r0 = r6;
    r0 = __h18_call_00252520(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    /* nop */
    r0 = __h18_call_0024a964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003daa2c; }
    goto L_003daa48;
L_003da9fc:;
    r6 = r8;
    r0 = r8;
    r0 = __h18_call_0022788c(r0, r1, r2, r3);
    r0 = (r4) & (0xffu);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = __h18_call_002467b0(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r6) + (0x3000u);
    _cfg_wr32((r0 + 0x34u), r1);
    _cfg_wr8((r0 + 0x38u), r4);
    goto L_003daa48;
L_003daa2c:;
    r2 = 0x0u;
    r1 = (r4) + (0x4u);
    r0 = r6;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x88u));
    r0 = (r0) | (0x1u);
    _cfg_wr8((r4 + 0x88u), r0);
L_003daa48:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003da844; }
    r0 = 0x1u;
L_003daa58:;
    sp = (sp) + (0x104u);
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

// DECOMP_FUNC(0x003dba08, 608)
extern "C" u32 __h18_lift_003dba08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dba08");
extern "C" u32 __h18_lift_003dba08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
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
    r7 = (r0) + (0x1c00u);
    r7 = (r7) + (0xfcu);
    r8 = r0;
    r0 = _cfg_rd32(r7);
    sp = (sp) - (0x104u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dbc4c; }
    r9 = 0x435d00u;
    r5 = 0x0u;
    r10 = 0xb0u;
    r11 = (sp) + (0x80u);
L_003dba38:;
    r1 = (r5) + ((r5 << 1u));
    r0 = _cfg_rd32(r7);
    r1 = (r1) + ((r5 << 3u));
    r1 = (r10) + ((r1 << 1u));
    r6 = (r0) + (r1);
    r0 = r6;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dbc3c; }
    r1 = (0x3dba68u) + (0x1f0u);
    r0 = r6;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dbc3c; }
    r0 = 0x400958u;
    r1 = r6;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dbc3c; }
    r0 = r6; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003dbaac; }
    r1 = _cfg_rd32((r9 + 0x10u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dbc3c; }
L_003dbaac:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dbad8; }
    r0 = _cfg_rd32((r9 + 0xcu));
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32((r9 + 0xcu));
    r0 = r6;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dbc3c; }
L_003dbad8:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dbb3c; }
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32(r9);
    r0 = r6;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_003dbb3c; }
L_003dbb04:;
    r1 = 0x400950u;
    r2 = _cfg_rd32(r9);
    r3 = r4;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = r6;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dbbf0; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xbu, N, Z, C, V);
    if (N != V) { goto L_003dbb04; }
L_003dbb3c:;
    r0 = r6; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003dbb58; }
    r1 = _cfg_rd32((r9 + 0x14u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dbc3c; }
L_003dbb58:;
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x80u;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x400910u;
    r2 = r6;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = r11;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = sp;
    /* nop */
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dbc3c; }
    r0 = ((r5 << 3u)) - (r5);
    r6 = sp;
    r0 = (r0) + ((r0 << 2u));
    r1 = 0x2fu;
    r0 = (r8) + ((r0 << 2u));
    r4 = (r0) + (0x2000u);
    r4 = (r4) + (0x160u);
    r0 = r6;
    r0 = __h18_call_00252520(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    /* nop */
    r0 = __h18_call_0024a964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dbc20; }
    goto L_003dbc3c;
L_003dbbf0:;
    r6 = r8;
    r0 = r8;
    r0 = __h18_call_0022788c(r0, r1, r2, r3);
    r0 = (r4) & (0xffu);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = __h18_call_002467b0(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r6) + (0x3000u);
    _cfg_wr32((r0 + 0x34u), r1);
    _cfg_wr8((r0 + 0x38u), r4);
    goto L_003dbc3c;
L_003dbc20:;
    r2 = 0x0u;
    r1 = (r4) + (0x4u);
    r0 = r6;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x88u));
    r0 = (r0) | (0x1u);
    _cfg_wr8((r4 + 0x88u), r0);
L_003dbc3c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003dba38; }
    r0 = 0x1u;
L_003dbc4c:;
    sp = (sp) + (0x104u);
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

// DECOMP_FUNC(0x00352b30, 616)
extern "C" u32 __h18_lift_00352b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00352b30");
extern "C" u32 __h18_lift_00352b30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[368];
    _cfg_zero_sp(sp_buf, 368u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 368));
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
    sp = (sp) - (0xecu);
    r5 = r0;
    r4 = (sp) + (0x58u);
    r2 = (0x352b48u) + (0x230u);
    r1 = 0x30u;
    r0 = (sp) + (0xb8u);
    r0 = __h18_call_0023a2ec(r0, r1, r2, r3);
    r2 = 0x30u;
    r1 = (sp) + (0xb8u);
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002acb3du)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x50u), r0);
    { u32 _a = r5; r6 = _cfg_rd32(_a); r7 = _cfg_rd32(_a + 4u); }
    r0 = (sp) + (0x58u);
    r9 = 0x4u;
    r4 = (sp) + (0x50u);
    _cfg_wr32((sp + 0x40u), r0);
    _cfg_wr32((sp + 0x3cu), r9);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b5c2du)(r0, r1, r2, r3);
    r0 = (r0) + (0x1u);
    r3 = (sp) + (0x3cu);
    r0 = (r0 << 1u);
    _cfg_wr32((sp + 0x44u), r0);
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r2 = r7;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_00355f78(r0, r1, r2, r3);
    r1 = (r0) & (0x3fc00u);
    r1 = (r1 >> 10u);
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_00352bf8; }
    r1 = (r0 << 22u);
    r1 = (r1 >> 22u);
    (void)_cfg_sub_f(r1, 0x64u, N, Z, C, V);
    if (N != V) { goto L_00352bf8; }
    (void)_cfg_sub_f(r1, 0xb3u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00352bf8; }
    r0 = _cfg_rd32((sp + 0x50u));
    r4 = 0xd901388bu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00352d6c; }
L_00352be4:;
    /* nop/hint */
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00352d6c;
L_00352bf8:;
    r4 = r0;
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00352c14; }
    r0 = _cfg_rd32((sp + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00352d6c; }
    goto L_00352be4;
L_00352c14:;
    r1 = 0x34u;
    r0 = (sp) + (0x8u);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0x0u;
    r1 = _cfg_rd32((sp + 0x50u));
    r3 = r2;
    r0 = (sp) + (0x54u);
    r0 = __h18_call_002a4df0(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (Z) { goto L_00352c54; }
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00352d6c; }
    goto L_00352be4;
L_00352c54:;
    r4 = 0x34u;
    r10 = 0x0u;
    r0 = __h18_call_0023a2b0(r0, r1, r2, r3);
    r8 = r0;
    /* nop/hint */
    r0 = __h18_call_0035a2c4(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((sp + 0x38u));
    r7 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r11 = (sp) + (0x3cu); }
    if (!C || Z) { goto L_00352d10; }
L_00352c84:;
    _cfg_wr32(sp, r11);
    r1 = _cfg_rd32((sp + 0x50u));
    r2 = r4;
    r3 = r10;
    r0 = (sp) + (0x54u);
    _cfg_wr32((sp + 0x4u), r9);
    r0 = __h18_call_002a4df0(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (Z) { goto L_00352cc0; }
    r4 = r0;
    r0 = _cfg_rd32((sp + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00352d6c; }
    goto L_00352be4;
L_00352cc0:;
    r0 = _cfg_rd16s((sp + 0x3eu));
    r4 = _cfg_add_f(r4, 0x4u, N, Z, C, V);
    r10 = (r10) + (0x0u) + (C ? 1u : 0u);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (Z) { r0 = _cfg_rd16s((sp + 0x3cu)); }
    if (Z) { (void)_cfg_sub_f(r0, r6, N, Z, C, V); }
    if (!Z) { goto L_00352d00; }
    r0 = _cfg_rd16((sp + 0x3eu));
    r4 = 0x0u;
    _cfg_wr16((r5 + 0x4au), r0);
    r0 = _cfg_rd16((sp + 0x3cu));
    _cfg_wr16((r5 + 0x48u), r0);
    r0 = _cfg_rd32((sp + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00352be4; }
    goto L_00352d6c;
L_00352d00:;
    r0 = _cfg_rd32((sp + 0x38u));
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (C && !Z) { goto L_00352c84; }
L_00352d10:;
    r0 = 0x0u;
    r1 = (sp) + (0x8u);
L_00352d18:;
    r2 = (r1) + ((r0 << 2u));
    r2 = _cfg_rd16s((r2 + 0x14u));
    (void)_cfg_sub_f(r2, r6, N, Z, C, V);
    if (!Z) { goto L_00352d50; }
    r0 = (r1) + ((r0 << 2u));
    r4 = 0x0u;
    r1 = _cfg_rd16((r0 + 0x16u));
    _cfg_wr16((r5 + 0x4au), r1);
    r0 = _cfg_rd16((r0 + 0x14u));
    _cfg_wr16((r5 + 0x48u), r0);
    r0 = _cfg_rd32((sp + 0x50u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00352be4; }
    goto L_00352d6c;
L_00352d50:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (N != V) { goto L_00352d18; }
    r0 = _cfg_rd32((sp + 0x50u));
    r4 = 0xd901388bu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00352be4; }
L_00352d6c:;
    sp = (sp) + (0xecu);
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

// DECOMP_FUNC(0x003a9868, 624)
extern "C" u32 __h18_lift_003a9868(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a9868");
extern "C" u32 __h18_lift_003a9868(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r5 = r0;
    r4 = _cfg_rd32((r0 + 0x594u));
    s[1] = 0x3b800000u;
    sp = (sp) - (0x4cu);
    r0 = (0x100u) - (r4);
    s[0] = r0;
    r3 = 0x0u;
    r2 = r3;
    r1 = 0xdu;
    r0 = (r5) + (0xc8u);
    _cfg_wr32(sp, r4);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[16] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    r0 = __h18_call_00230e54(r0, r1, r2, r3);
    r7 = (r5) + (0xa600u);
    r8 = 0x1u;
    r0 = _cfg_rd8((r7 + 0xbeu));
    r3 = 0x0u;
    r2 = r3;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r6 = 0x1025u; }
    if (!Z) { r6 = 0x1023u; }
    r0 = (r5) + (0xc8u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = (r6) - (0x4u);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = r3;
    r1 = r6;
    r0 = (r5) + (0xc8u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r0 = _cfg_rd8((r7 + 0xbeu));
    r3 = 0x0u;
    r2 = r3;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r6 = 0x1026u; }
    if (!Z) { r6 = 0x1024u; }
    r0 = (r5) + (0xc8u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = (r6) - (0x4u);
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r3 = 0x0u;
    r2 = r3;
    r1 = r6;
    r0 = (r5) + (0xc8u);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = __h18_call_00231d60(r0, r1, r2, r3);
    r0 = 0xa5b4u;
    r1 = _cfg_rd32((r0 + r5));
    r0 = (sp) + (0x48u);
    r0 = __h18_call_0022cc38(r0, r1, r2, r3);
    r1 = 0x43d990u;
    r2 = r0;
    r0 = (sp) + (0x8u);
    r3 = _cfg_rd32((r1 + 0x4u));
    r1 = (0x3a9958u) + (0x168u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = 0x102bu;
    r0 = (r5) + (0xc8u);
    r0 = __h18_call_002bf6c8(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x2u;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002335c0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r6 + 0xcu));
    r12 = _cfg_rd16s((r6 + 0xau));
    r3 = (r0) + ((r0 >> 31u));
    r1 = _cfg_rd16s((r6 + 0x8u));
    r0 = _cfg_rd16s(r2);
    s[0] = r12;
    s[2] = s[16];
    s[4] = 0x3f800000u;
    r0 = (r0) + ((r0 >> 31u));
    r2 = (~(0x0u));
    r0 = (r1) + (_cfg_asr32(r0, 1u));
    r0 = (r0) - (_cfg_asr32(r3, 1u));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = r0;
    r3 = (sp) + (0x8u);
    s[3] = 0x0u;
    r1 = 0x2u;
    r0 = (r5) + (0xc8u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002be744(r0, r1, r2, r3);
    r9 = (r4) + (0x1u);
    r0 = (r5) + (0x20u);
    r0 = __h18_call_0029ebc4(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r5) + (0x24u);
    r4 = 0x0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N != V) { r6 = r0; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r8 = (r5) + (0x400u); }
    if (!Z && (N == V)) { r8 = (r8) + (0x1a8u); }
    if (Z || (N != V)) { goto L_003a9a40; }
L_003a99f8:;
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003a9a18; }
    r0 = (r5) + (0x20u);
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a9a34; }
L_003a9a18:;
    r0 = (r7) + (r4);
    r2 = 0x0u;
    r0 = (r8) + ((r0 << 5u));
    r1 = (r4) + (0x1u);
    r3 = _cfg_rd16s((r0 + 0x4u));
    r0 = r5;
    r0 = __h18_call_003aa264(r0, r1, r2, r3);
L_003a9a34:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r6, N, Z, C, V);
    if (N != V) { goto L_003a99f8; }
L_003a9a40:;
    r0 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a9a8c; }
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003a9a8c; }
    r0 = (r5) + (0x20u);
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r4 = 0x5acu;
    r0 = (r0) + (r7);
    r0 = (r5) + ((r0 << 5u));
    r4 = _cfg_rd16s((r0 + r4));
    r0 = (r5) + (0x20u);
    r0 = __h18_call_00240e8c(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r3 = r4;
    r2 = 0x1u;
    r0 = r5;
    r0 = __h18_call_003aa264(r0, r1, r2, r3);
L_003a9a8c:;
    r1 = r9;
    r0 = r5;
    r0 = __h18_call_0022d944(r0, r1, r2, r3);
    sp = (sp) + (0x4cu);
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

// DECOMP_FUNC(0x003c4970, 628)
extern "C" u32 __h18_lift_003c4970(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c4970");
extern "C" u32 __h18_lift_003c4970(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r2 = r3;
    r1 = 0x73u;
    r0 = __h18_call_0025c7c4(r0, r1, r2, r3);
    r1 = 0x4351a8u;
    r2 = 0x10u;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = __h18_call_0025c550(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0025c524(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (0x3c49b8u) + (0x210u);
    r0 = __h18_call_00262b40(r0, r1, r2, r3);
    r6 = 0x4398d4u;
    r7 = 0x3e7u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x0u;
    r5 = _cfg_rd32(r6);
    r8 = (_cfg_asr32(r7, 10u)) - (r7);
    r3 = r7;
    r5 = (r5) + (0x90u);
    r2 = r8;
    s[0] = _cfg_rd32(r5);
    r0 = __h18_call_0022a4ec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    s[0] = _cfg_rd32((r5 + 0x4u));
    r3 = r7;
    r2 = r8;
    r1 = 0x1u;
    r0 = __h18_call_0022a4ec(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    s[0] = _cfg_rd32((r5 + 0x8u));
    r3 = r7;
    r2 = r8;
    r1 = 0x2u;
    r0 = __h18_call_0022a4ec(r0, r1, r2, r3);
    r5 = 0x0u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd32(r6);
    r3 = r5;
    r1 = 0x3u;
    r2 = _cfg_rd32((r0 + 0x40u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r7 = 0xffu;
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32(r6);
    r3 = 0x0u;
    r1 = 0x4u;
    r2 = _cfg_rd32((r0 + 0x44u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32(r6);
    r3 = 0x0u;
    r1 = 0x5u;
    r2 = _cfg_rd32((r0 + 0x48u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32(r6);
    r3 = 0x0u;
    r1 = 0x6u;
    r2 = _cfg_rd32((r0 + 0x4cu));
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r8 = 0x2710u;
    _cfg_wr32((sp + 0x4u), r5);
    r3 = 0x0u;
    _cfg_wr32(sp, r8);
    r0 = _cfg_rd32(r6);
    r1 = 0x7u;
    r2 = _cfg_rd32((r0 + 0x50u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r8);
    r0 = _cfg_rd32(r6);
    r3 = 0x0u;
    r1 = 0x8u;
    r2 = _cfg_rd32((r0 + 0x54u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r3 = 0xau;
    r2 = 0x0u;
    r1 = 0x9u;
    s[0] = _cfg_rd32((r0 + 0x58u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a4ec(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32(r6);
    r3 = 0x0u;
    r1 = 0xau;
    r2 = _cfg_rd32((r0 + 0x5cu));
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32(r6);
    r3 = 0x0u;
    r1 = 0xbu;
    r2 = _cfg_rd32((r0 + 0x60u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32(r6);
    r3 = 0x0u;
    r1 = 0xcu;
    r2 = _cfg_rd32((r0 + 0x64u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32(r6);
    r3 = 0x0u;
    r1 = 0xdu;
    r2 = _cfg_rd32((r0 + 0x68u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32(r6);
    r3 = 0x0u;
    r1 = 0xeu;
    r2 = _cfg_rd32((r0 + 0x6cu));
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32(r6);
    r3 = 0x0u;
    r1 = 0xfu;
    r2 = _cfg_rd32((r0 + 0x70u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x003d6da8, 628)
extern "C" u32 __h18_lift_003d6da8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003d6da8");
extern "C" u32 __h18_lift_003d6da8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r0);
    _cfg_wr32(sp + 4u, r1);
    _cfg_wr32(sp + 8u, r2);
    _cfg_wr32(sp + 12u, r4);
    _cfg_wr32(sp + 16u, r5);
    _cfg_wr32(sp + 20u, lr);
    r3 = (r0) + (0x720u);
    r5 = 0x0u;
    lr = (r0) + (0x400u);
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[0]); _cfg_wr32(sp + 4u, s[1]);
    _cfg_wr32(sp + 8u, s[2]); _cfg_wr32(sp + 12u, s[3]);
    sp = (sp) - (0xcu);
    lr = (lr) + (0x314u);
    s[0] = _cfg_rd32((sp + 0xcu));
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r5 = (r0) + (0x400u);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r5 = (r5) + (0x31cu);
    s[1] = 0x0u;
    r4 = s[0];
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    }
    r4 = (r0) + (0x400u);
    r1 = _cfg_rd32((r0 + 0x634u));
    r4 = (r4) + (0x2ccu);
    r1 = (r1) | (0x10000u);
    _cfg_wr32((r0 + 0x634u), r1);
    { u32 _b = r4;
    r2 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r1 = (r0) + (0x5f0u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r12);
    }
    r4 = (r0) + (0x400u);
    r4 = (r4) + (0x2e4u);
    r1 = 0x493530u;
    { u32 _b = r4;
    r2 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    _cfg_wr32(_b + 8u, r12);
    }
    r4 = _cfg_rd32((r0 + 0x77cu));
    r1 = _cfg_rd32((r0 + 0x788u));
    r12 = _cfg_rd32((r0 + 0x784u));
    s[0] = r4;
    s[2] = r1;
    r2 = _cfg_rd32((r0 + 0x790u));
    s[3] = r2;
    s[2] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = r12;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[3] = 0x3f000000u;
    _cfg_wr32(sp, s[2]);
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x4u), s[1]);
    _cfg_wr32((sp + 0x8u), s[0]);
    _cfg_wr32(sp, r1);
    _cfg_wr32((sp + 0x8u), r2);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[1])));
    s[1] = r1;
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[2])));
    s[2] = _cfg_rd32(r3);
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[2] = r2;
    r2 = sp;
    _cfg_wr32(sp, s[1]);
    r1 = _cfg_rd32((r0 + 0x724u));
    s[1] = r1;
    r1 = (sp) + (0xcu);
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x8u), s[1]);
    r0 = __h18_call_003d618c(r0, r1, r2, r3);
    sp = (sp) + (0x28u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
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

// DECOMP_FUNC(0x003c0d08, 656)
extern "C" u32 __h18_lift_003c0d08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c0d08");
extern "C" u32 __h18_lift_003c0d08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = r0;
    r4 = r1;
    r8 = 0x439ce0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r0 = _cfg_rd32((r1 + 0x50u));
    r0 = (r0) | (0x2u);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    _cfg_wr32((r4 + 0x50u), r0);
    if (!Z) { goto L_003c0efc; }
    _cfg_logic_f((r0) & (0x8000u), N, Z);
    if (!Z) { goto L_003c0e9c; }
    r1 = _cfg_rd32((r8 + 0x8u));
    r5 = 0x0u;
    r7 = 0x1u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r0 = 0x2u;
    if (N == V) { goto L_003c0dd8; }
    r1 = _cfg_rd8s((r6 + 0xe6u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003c0d74; }
    if (Z) { goto L_003c0dc8; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_003c0dd0; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003c0df4; }
    goto L_003c0df0;
L_003c0d74:;
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0027e964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_003c0dd0; }
    r1 = 0x1u;
    r0 = r6;
    r0 = __h18_call_0027e964(r0, r1, r2, r3);
    r1 = 0x1fc0u;
    r2 = (r0) + ((r0 << 4u));
    r1 = _cfg_rd32((r1 + r6));
    r0 = (r2) + ((r0 << 6u));
    r3 = 0xceu;
    r0 = (r3) + ((r0 << 3u));
    r0 = _cfg_rd16((r1 + r0));
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x9eu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_003c0dd0; }
L_003c0dc8:;
    _cfg_wr8((r4 + 0x3cu), r7);
    goto L_003c0df4;
L_003c0dd0:;
    _cfg_wr8((r4 + 0x3cu), r5);
    goto L_003c0df4;
L_003c0dd8:;
    /* nop/hint */
    if (Z) { goto L_003c0dd0; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_003c0dc8; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003c0df4; }
L_003c0df0:;
    _cfg_wr8((r4 + 0x3cu), r0);
L_003c0df4:;
    s[0] = 0x0u;
    r0 = 0x4342c8u;
    _cfg_wr32((r4 + 0xcu), s[0]);
    _cfg_wr32((r4 + 0x10u), s[0]);
    _cfg_wr32((r4 + 0x14u), s[0]);
    r0 = _cfg_rd32(r0);
    s[2] = 0x3f000000u;
    s[1] = 0x3bb60b61u;
    r5 = (r0) + (0x400u);
    s[0] = 0x40490fdbu;
    s[3] = _cfg_rd32((r5 + 0x1a8u));
    r0 = _cfg_rd32((r0 + 0x570u));
    r7 = _cfg_rd8s((r4 + 0x3cu));
    s[2] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    s[17] = r0;
    s[16] = 0x3dcccccdu;
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    r0 = __h18_call_00288424(r0, r1, r2, r3);
    s[1] = 0x42f00000u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    s[2] = _cfg_u32(_cfg_f32(s[1]) / _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[17]) / _cfg_f32(s[2]));
    if (Z) { s[16] = s[0]; }
    if (Z) { goto L_003c0e98; }
    (void)_cfg_sub_f(r7, 0x1u, N, Z, C, V);
    if (Z) { goto L_003c0e6c; }
    (void)_cfg_sub_f(r7, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003c0e98; }
    goto L_003c0e84;
L_003c0e6c:;
    s[1] = _cfg_rd32((r5 + 0x198u));
    s[3] = 0x41700000u;
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[16] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    goto L_003c0e98;
L_003c0e84:;
    s[1] = _cfg_rd32((r5 + 0x198u));
    s[3] = 0xc1a00000u;
    s[2] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    s[16] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
L_003c0e98:;
    _cfg_wr32((r4 + 0x40u), s[16]);
L_003c0e9c:;
    r0 = _cfg_rd32((r8 + 0x18u));
    r1 = r4;
    _cfg_wr32((r4 + 0x64u), r0);
    _cfg_wr32((r4 + 0x68u), r0);
    r0 = r6;
    r0 = __h18_call_0027dd20(r0, r1, r2, r3);
    r5 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16s((r4 + 0x62u));
    if (N != V) { r5 = 0x0u; }
    r0 = r6;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r0 = (r0) + ((r5 << 2u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = r6;
    r0 = __h18_call_0027dc58(r0, r1, r2, r3);
    r1 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00293ca8(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = s[0];
    r0 = (r0) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x5au), r0);
L_003c0efc:;
    r0 = _cfg_rd32((r4 + 0x50u));
    _cfg_logic_f((r0) & (0x8000u), N, Z);
    if (Z) { goto L_003c0f40; }
    r0 = _cfg_rd32((r8 + 0x18u));
    r2 = (r0) & (0xff0000u);
    r1 = (r0 >> 24u);
    r3 = (r0) & (0xff00u);
    r2 = (r2 >> 16u);
    r12 = (r1 << 24u);
    r1 = (r3 >> 8u);
    r2 = (r12) + ((r2 << 16u));
    r1 = (r2) + ((r1 << 8u));
    _cfg_wr32((r4 + 0x64u), r1);
    { u32 _a = (r4 + 0x84u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16((r4 + 0x58u));
    r0 = (r0) | (0x800u);
    _cfg_wr16((r4 + 0x58u), r0);
L_003c0f40:;
    r0 = 0xffu;
    _cfg_wr32((r4 + 0x80u), r0);
    r0 = _cfg_rd32((r8 + 0x18u));
    _cfg_wr32((r4 + 0x6cu), r0);
    _cfg_wr32((r4 + 0x8cu), r0);
    _cfg_wr32((r4 + 0x90u), r0);
    r0 = _cfg_rd32((r4 + 0x54u));
    r0 = (r0) & ~(0x2u);
    r0 = (r0) | (0x4u);
    _cfg_wr32((r4 + 0x54u), r0);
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

// DECOMP_FUNC(0x00374260, 664)
extern "C" u32 __h18_lift_00374260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00374260");
extern "C" u32 __h18_lift_00374260(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    s[17] = s[0];
    s[18] = s[1];
    s[21] = s[3];
    s[19] = s[4];
    s[0] = 0x4222f983u;
    s[22] = 0x3f000000u;
    s[16] = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[20] = 0x3f800000u;
    sp = (sp) - (0x8u);
    r4 = r0;
    if (Z) { goto L_003742c0; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00374354; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_003743d4; }
    r0 = 0x476638u;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_003744c0; }
    goto L_00374460;
L_003742c0:;
    r1 = (sp) + (0x4u);
    r0 = sp;
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x4u));
    s[1] = 0xbf000000u;
    s[2] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    _cfg_wr32(r4, s[2]);
    s[2] = _cfg_rd32(sp);
    _cfg_wr32((r4 + 0x14u), s[3]);
    _cfg_wr32((r4 + 0x38u), s[16]);
    s[3] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[22]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x3cu), s[20]);
    s[2] = _cfg_u32(-(_cfg_f32(s[17]) * _cfg_f32(s[2])));
    _cfg_wr32((r4 + 0x34u), s[16]);
    _cfg_wr32((r4 + 0x30u), s[16]);
    _cfg_wr32((r4 + 0x2cu), s[16]);
    _cfg_wr32((r4 + 0x24u), s[16]);
    _cfg_wr32((r4 + 0x20u), s[16]);
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[0]) * _cfg_f32(s[22])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - (_cfg_f32(s[0]) * _cfg_f32(s[22])));
    _cfg_wr32((r4 + 0x18u), s[16]);
    _cfg_wr32((r4 + 0x8u), s[16]);
    _cfg_wr32((r4 + 0x28u), s[20]);
    _cfg_wr32((r4 + 0x4u), s[2]);
    _cfg_wr32((r4 + 0x10u), s[4]);
    s[0] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[22]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[22]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[21]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[19]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[18]));
    _cfg_wr32((r4 + 0xcu), s[0]);
    _cfg_wr32((r4 + 0x1cu), s[1]);
    goto L_003744cc;
L_00374354:;
    r1 = (sp) + (0x4u);
    r0 = sp;
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(-(_cfg_f32(s[0]) * _cfg_f32(s[21])));
    _cfg_wr32(r4, s[1]);
    s[1] = _cfg_rd32(sp);
    _cfg_wr32((r4 + 0x14u), s[3]);
    _cfg_wr32((r4 + 0x38u), s[16]);
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[21]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[1]) * _cfg_f32(s[19])));
    _cfg_wr32((r4 + 0x3cu), s[20]);
    s[4] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x34u), s[16]);
    s[1] = _cfg_u32(-(_cfg_f32(s[18]) * _cfg_f32(s[1])));
    _cfg_wr32((r4 + 0x30u), s[16]);
    _cfg_wr32((r4 + 0x2cu), s[16]);
    _cfg_wr32((r4 + 0x24u), s[16]);
    _cfg_wr32((r4 + 0x20u), s[16]);
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    _cfg_wr32((r4 + 0x18u), s[16]);
    _cfg_wr32((r4 + 0x8u), s[16]);
    _cfg_wr32((r4 + 0x28u), s[20]);
    _cfg_wr32((r4 + 0x4u), s[4]);
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[17]));
    _cfg_wr32((r4 + 0x10u), s[1]);
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[18]));
    _cfg_wr32((r4 + 0xcu), s[0]);
    _cfg_wr32((r4 + 0x1cu), s[1]);
    goto L_003744cc;
L_003743d4:;
    r1 = (sp) + (0x4u);
    r0 = sp;
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[2] = _cfg_u32((-_cfg_f32(s[21])));
    { u32 _b = sp;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((r4 + 0x38u), s[16]);
    _cfg_wr32((r4 + 0x3cu), s[20]);
    _cfg_wr32((r4 + 0x34u), s[16]);
    s[4] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[22]));
    s[5] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(-(_cfg_f32(s[17]) * _cfg_f32(s[0])));
    s[6] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[22]));
    _cfg_wr32((r4 + 0x30u), s[16]);
    _cfg_wr32((r4 + 0x2cu), s[16]);
    _cfg_wr32((r4 + 0x24u), s[16]);
    _cfg_wr32((r4 + 0x20u), s[16]);
    s[7] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x18u), s[16]);
    _cfg_wr32((r4 + 0x8u), s[16]);
    _cfg_wr32((r4 + 0x28u), s[20]);
    _cfg_wr32((r4 + 0x4u), s[3]);
    _cfg_wr32(r4, s[4]);
    _cfg_wr32((r4 + 0x10u), s[5]);
    _cfg_wr32((r4 + 0x14u), s[0]);
    s[7] = _cfg_u32(_cfg_f32(s[7]) - (_cfg_f32(s[6]) * _cfg_f32(s[1])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[1])));
    s[0] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[22]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[22]));
    _cfg_wr32((r4 + 0xcu), s[0]);
    _cfg_wr32((r4 + 0x1cu), s[1]);
    goto L_003744cc;
L_00374460:;
    r0 = 0x476638u;
    r0 = __h18_call_002c00d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003744c0; }
    r0 = 0x4efd9cu;
    _cfg_wr32(r0, s[20]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0xcu), s[16]);
    _cfg_wr32((r0 + 0x10u), s[16]);
    _cfg_wr32((r0 + 0x14u), s[20]);
    _cfg_wr32((r0 + 0x18u), s[16]);
    _cfg_wr32((r0 + 0x1cu), s[16]);
    _cfg_wr32((r0 + 0x20u), s[16]);
    _cfg_wr32((r0 + 0x24u), s[16]);
    _cfg_wr32((r0 + 0x28u), s[20]);
    _cfg_wr32((r0 + 0x2cu), s[16]);
    _cfg_wr32((r0 + 0x30u), s[16]);
    _cfg_wr32((r0 + 0x34u), s[16]);
    _cfg_wr32((r0 + 0x38u), s[16]);
    _cfg_wr32((r0 + 0x3cu), s[20]);
    r0 = 0x476638u;
    r0 = r0;
L_003744c0:;
    r1 = 0x4efd9cu;
    r0 = r4;
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
L_003744cc:;
    sp = (sp) + (0x8u);
    r0 = r4;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003dc8b8, 664)
extern "C" u32 __h18_lift_003dc8b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dc8b8");
extern "C" u32 __h18_lift_003dc8b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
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
    r7 = (r0) + (0x1c00u);
    r7 = (r7) + (0xfcu);
    r8 = r0;
    r0 = _cfg_rd32(r7);
    sp = (sp) - (0x104u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dcb34; }
    r9 = 0x435d00u;
    r5 = 0x0u;
    r10 = 0x108u;
    r11 = (sp) + (0x80u);
L_003dc8e8:;
    r1 = (r5) + ((r5 << 1u));
    r0 = _cfg_rd32(r7);
    r1 = (r1) + ((r5 << 3u));
    r1 = (r10) + ((r1 << 1u));
    r6 = (r0) + (r1);
    r0 = r6;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dcb24; }
    r1 = (0x3dc918u) + (0x228u);
    r0 = r6;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dcb24; }
    r0 = 0x400958u;
    r1 = r6;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dcb24; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dc978; }
    r1 = _cfg_rd32((r9 + 0x4u));
    r0 = r6;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dcb24; }
    r1 = _cfg_rd32((r9 + 0x8u));
    r0 = r6;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dcb24; }
L_003dc978:;
    r0 = r6; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003dc994; }
    r1 = _cfg_rd32((r9 + 0x10u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dcb24; }
L_003dc994:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dc9c0; }
    r0 = _cfg_rd32((r9 + 0xcu));
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32((r9 + 0xcu));
    r0 = r6;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dcb24; }
L_003dc9c0:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dca24; }
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32(r9);
    r0 = r6;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_003dca24; }
L_003dc9ec:;
    r1 = 0x400950u;
    r2 = _cfg_rd32(r9);
    r3 = r4;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = r6;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dcad8; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xbu, N, Z, C, V);
    if (N != V) { goto L_003dc9ec; }
L_003dca24:;
    r0 = r6; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003dca40; }
    r1 = _cfg_rd32((r9 + 0x14u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dcb24; }
L_003dca40:;
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x80u;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x400910u;
    r2 = r6;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = r11;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = sp;
    /* nop */
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dcb24; }
    r1 = ((r5 << 3u)) - (r5);
    r6 = sp;
    r1 = (r1) + ((r1 << 2u));
    r0 = (r8) + ((r1 << 2u));
    r4 = (r0) + (0x2000u);
    r4 = (r4) + (0x390u);
    r0 = r6;
    r1 = 0x2fu;
    r0 = __h18_call_00252520(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    /* nop */
    r0 = __h18_call_0024a964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dcb08; }
    goto L_003dcb24;
L_003dcad8:;
    r6 = r8;
    r0 = r8;
    r0 = __h18_call_0022788c(r0, r1, r2, r3);
    r0 = (r4) & (0xffu);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = __h18_call_002467b0(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r6) + (0x3000u);
    _cfg_wr32((r0 + 0x34u), r1);
    _cfg_wr8((r0 + 0x38u), r4);
    goto L_003dcb24;
L_003dcb08:;
    r2 = 0x0u;
    r1 = (r4) + (0x4u);
    r0 = r6;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x88u));
    r0 = (r0) | (0x1u);
    _cfg_wr8((r4 + 0x88u), r0);
L_003dcb24:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003dc8e8; }
    r0 = 0x1u;
L_003dcb34:;
    sp = (sp) + (0x104u);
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

// DECOMP_FUNC(0x003e00cc, 668)
extern "C" u32 __h18_lift_003e00cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e00cc");
extern "C" u32 __h18_lift_003e00cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = r1;
    if (Z) { goto L_003e00ec; }
    r0 = _cfg_rd32((r4 + 0x38u));
    r2 = 0x1u;
    r0 = __h18_call_00226690(r0, r1, r2, r3);
L_003e00ec:;
    r12 = _cfg_rd32((r4 + 0x16u));
    lr = _cfg_rd8((r4 + 0x19u));
    r3 = 0xf0081u;
    r12 = (r12) & ~(0xff000000u);
    r2 = 0x0u;
    r12 = (r12) | ((lr << 24u));
    _cfg_wr32(r0, r12);
    r0 = (r0 + 0x4u);
    r1 = (r3) + (0x1u);
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    r3 = _cfg_rd32((r4 + 0x4u));
    r3 = _cfg_ror32(r3, 16u);
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r3 = _cfg_rd8((r4 + 0x1cu));
    r1 = _cfg_rd8((r4 + 0xcu));
    (void)_cfg_sub_f(r3, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r3, 0x4u, N, Z, C, V); }
    if (Z) { r2 = 0x1u; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V); }
    if (Z) { goto L_003e0234; }
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (!Z) { r12 = 0x0u; }
    if (Z) { goto L_003e0234; }
L_003e014c:;
    r5 = _cfg_rd8((r4 + 0x8u));
    lr = _cfg_rd8((r4 + 0xbu));
    r12 = (r12 << 2u);
    (void)_cfg_sub_f(r5, 0xcu, N, Z, C, V);
    if (Z) { r5 = 0x2u; }
    if (!Z) { r5 = 0x0u; }
    r12 = (r12) | ((lr << 1u));
    lr = _cfg_rd8((r4 + 0x9u));
    r6 = _cfg_rd8((r4 + 0xau));
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V); }
    r12 = (r12) | ((r5 << 4u));
    r12 = (r12) | ((lr << 8u));
    r12 = (r12) | ((r6 << 12u));
    if (Z) { r1 = 0x1u; }
    if (!Z) { r1 = 0x0u; }
    r2 = (r12) | ((r2 << 20u));
    r2 = (r2) | ((r1 << 24u));
    r1 = 0xf0083u;
    r2 = (r2) | ((r3 << 28u));
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    r3 = 0xf0084u;
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r2 = _cfg_rd8((r4 + 0xcu));
    r1 = 0x0u;
    (void)_cfg_sub_f(r2, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003e0258; }
    s[1] = _cfg_rd32((r4 + 0x10u));
    s[2] = 0x0u;
    r2 = s[1];
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_003e0248; }
    r2 = (r2 << 1u);
    r12 = 0xffu;
    (void)_cfg_sub_f(r12, (r2 >> 24u), N, Z, C, V);
    if (Z) { goto L_003e0248; }
    r2 = 0x45800000u;
    s[0] = 0x41800000u;
    s[4] = 0x43800000u;
    s[3] = 0x45800000u;
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { s[0] = s[2]; }
    if (!Z && (N == V)) { goto L_003e023c; }
    r1 = s[0];
    (void)_cfg_sub_f(r1, 0x46000000u, N, Z, C, V);
    if (N != V) { r1 = s[0]; }
    if (N == V) { s[0] = 0x45fff800u; }
    if (N != V) { (void)_cfg_sub_f(r1, r2, N, Z, C, V); }
    if (N != V) { goto L_003e023c; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = s[0];
    goto L_003e0248;
L_003e0234:;
    r12 = 0x1u;
    goto L_003e014c;
L_003e023c:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = s[0];
L_003e0248:;
    r2 = _cfg_rd8((r4 + 0x15u));
    r12 = _cfg_rd8((r4 + 0x14u));
    r1 = (r1) | ((r2 << 16u));
    r1 = (r1) | ((r12 << 24u));
L_003e0258:;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    r0 = _b + 8u;
    }
    r1 = _cfg_rd8((r4 + 0x1cu));
    r2 = 0xf0085u;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V); }
    if (Z) { goto L_003e0284; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, 0x4u, N, Z, C, V); }
    if (Z) { goto L_003e0298; }
    goto L_003e0314;
L_003e0284:;
    r1 = _cfg_rd32(r4);
    r1 = (r1 >> 3u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (r0) + (0x4u);
    goto L_003e0310;
L_003e0298:;
    r1 = _cfg_rd32((r4 + 0x20u));
    r1 = (r1 >> 3u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
    r1 = (~(0x1fc00000u));
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    r2 = _cfg_rd32((r4 + 0x24u));
    r3 = (r1) & ((r2 >> 3u));
    r2 = 0xf0086u;
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    r2 = _cfg_rd32((r4 + 0x28u));
    r3 = (r1) & ((r2 >> 3u));
    r2 = 0xf0087u;
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    r2 = _cfg_rd32((r4 + 0x2cu));
    r3 = (r1) & ((r2 >> 3u));
    r2 = 0xf0088u;
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    r2 = _cfg_rd32((r4 + 0x30u));
    r3 = (r1) & ((r2 >> 3u));
    r2 = 0xf0089u;
    _cfg_wr32(r0, r3);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    r2 = _cfg_rd32((r4 + 0x34u));
    r2 = (r1) & ((r2 >> 3u));
    r1 = 0xf008au;
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
L_003e0310:;
    r0 = (r0) + (0x4u);
L_003e0314:;
    r2 = _cfg_rd8((r4 + 0x8u));
    r1 = 0xf008eu;
    _cfg_wr32(r0, r2);
    r0 = (r0 + 0x4u);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x4u);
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

// DECOMP_FUNC(0x0039ed68, 676)
extern "C" u32 __h18_lift_0039ed68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0039ed68");
extern "C" u32 __h18_lift_0039ed68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0xcu);
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r0 = (r6) + (0x100u);
    r0 = (r0) + (0x62u);
    r5 = r0;
    r0 = __h18_call_00231f6c(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002327ec(r0, r1, r2, r3);
    s[16] = _cfg_rd32(r0);
    s[17] = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = __h18_call_00231f58(r0, r1, r2, r3);
    s[19] = 0x0u;
    r1 = sp;
    { u32 _b = r0;
    s[20] = _cfg_rd32(_b + 0u);
    s[21] = _cfg_rd32(_b + 4u);
    }
    s[18] = s[19];
    r0 = (r6) + (0x164u);
    s[22] = s[18];
    r0 = __h18_call_00231d4c(r0, r1, r2, r3);
    r0 = 0x5a88u;
    (void)_cfg_sub_f(r4, 0x65u, N, Z, C, V);
    r7 = _cfg_rd32((r0 + r6));
    if (Z) { goto L_0039edf0; }
    (void)_cfg_sub_f(r4, 0x66u, N, Z, C, V);
    s[0] = 0xc684d000u;
    s[1] = 0x3c311fd4u;
    if (Z) { goto L_0039ee14; }
    (void)_cfg_sub_f(r4, 0x67u, N, Z, C, V);
    if (Z) { goto L_0039ee30; }
    goto L_0039ee48;
L_0039edf0:;
    s[0] = 0xc6c73800u;
    s[1] = 0xc6908800u;
    s[3] = 0x3c300effu;
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[1]));
    s[2] = 0x3c2c7692u;
    s[22] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[18] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[1]));
    goto L_0039ee48;
L_0039ee14:;
    s[2] = 0xc68ca000u;
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[0]));
    s[3] = 0x3c278a24u;
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[2]));
    s[22] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[18] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    goto L_0039ee48;
L_0039ee30:;
    s[2] = 0xc6947000u;
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[0]));
    s[3] = 0x3c2d1fd0u;
    s[2] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[2]));
    s[22] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[18] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
L_0039ee48:;
    s[0] = 0x43200000u;
    s[1] = 0x42f00000u;
    r8 = 0x0u;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r5 = r8;
    s[0] = _cfg_u32(_cfg_f32(s[22]) - _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[18]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[20]) - _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[21]) - _cfg_f32(s[1]));
    s[16] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[17] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    if (Z || (N != V)) { goto L_0039efb4; }
    r10 = 0x49f91cu;
    r9 = 0x1u;
    r11 = (~(0x0u));
L_0039ee84:;
    r0 = (r5) + ((r5 << 1u));
    r0 = (r0) + ((r5 << 4u));
    r1 = _cfg_rd32((r10 + 0x3e0u));
    r0 = (r6) + ((r0 << 2u));
    r4 = (r0) + (0xc00u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = (r4) + (0x288u);
    if (!Z) { goto L_0039eefc; }
    r1 = _cfg_rd8((r4 + 0x5u));
    r0 = _cfg_rd8((r4 + 0x4u));
    r0 = __h18_call_0024c500(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0039eef4; }
    r0 = _cfg_rd16s((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039eed8; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0039eef4; }
L_0039eed8:;
    r0 = _cfg_rd16s((r4 + 0x32u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039eefc; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0039eefc; }
L_0039eef4:;
    _cfg_wr16((r4 + 0x34u), r8);
    goto L_0039ef00;
L_0039eefc:;
    _cfg_wr16((r4 + 0x34u), r9);
L_0039ef00:;
    r0 = _cfg_rd16((r4 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039efa8; }
    s[5] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[17])));
    s[1] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_rd32((r4 + 0x10u));
    s[3] = _cfg_rd32((r4 + 0x14u));
    s[2] = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd16((r4 + 0x8u));
    { u32 _b = sp;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr16((r4 + 0x36u), r0);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[5]));
    s[8] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[4]));
    s[5] = static_cast<u32>(_cfg_f32(s[3]));
    s[4] = static_cast<u32>(_cfg_f32(s[2]));
    _cfg_wr32((r4 + 0x48u), r11);
    r0 = (r4) + (0x38u);
    s[0] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[8]));
    _cfg_wr32((r4 + 0x40u), s[5]);
    _cfg_wr32((r4 + 0x44u), s[4]);
    s[3] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[3]));
    s[7] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    s[6] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_vcmp_f(s[3], s[19], N, Z, C, V);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[6]);
    _cfg_wr32(_b + 4u, s[7]);
    }
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_0039efa4; }
    r0 = 0x43a00000u;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0039efa4; }
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_vcmp_f(s[0], s[19], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!C) { goto L_0039efa4; }
    r1 = s[1];
    r0 = (r0) - (0x300000u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_0039efa8; }
L_0039efa4:;
    _cfg_wr16((r4 + 0x34u), r8);
L_0039efa8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (N != V) { goto L_0039ee84; }
L_0039efb4:;
    r6 = (r6) + (0x5a00u);
    r6 = (r6) + (0x8du);
    _cfg_wr8(r6, r8);
    sp = (sp) + (0xcu);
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

// DECOMP_FUNC(0x003dad58, 684)
extern "C" u32 __h18_lift_003dad58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003dad58");
extern "C" u32 __h18_lift_003dad58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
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
    r7 = (r0) + (0x1c00u);
    r7 = (r7) + (0xfcu);
    r8 = r0;
    r0 = _cfg_rd32(r7);
    sp = (sp) - (0x104u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dafe4; }
    r9 = 0x435d00u;
    r11 = 0x4006b0u;
    r6 = 0x0u;
    r10 = (sp) + (0x80u);
L_003dad88:;
    r0 = _cfg_rd32(r7);
    r1 = (r6) + ((r6 << 1u));
    r1 = (r1) + ((r6 << 3u));
    r5 = (r0) + ((r1 << 1u));
    r0 = r5;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dafd4; }
    r1 = (0x3dadb4u) + (0x240u);
    r0 = r5;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dafd4; }
    r0 = 0x400958u;
    r1 = r5;
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dafd4; }
    r0 = r5; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003dadf8; }
    r1 = _cfg_rd32((r9 + 0x10u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dafd4; }
L_003dadf8:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dae24; }
    r0 = _cfg_rd32((r9 + 0xcu));
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32((r9 + 0xcu));
    r0 = r5;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dafd4; }
L_003dae24:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_003dae88; }
    r0 = _cfg_rd32(r9);
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = _cfg_rd32(r9);
    r0 = r5;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (!Z) { goto L_003dae88; }
L_003dae50:;
    r1 = 0x400950u;
    r2 = _cfg_rd32(r9);
    r3 = r4;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = r5;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003daf7c; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xbu, N, Z, C, V);
    if (N != V) { goto L_003dae50; }
L_003dae88:;
    r0 = r5; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003daea4; }
    r1 = _cfg_rd32((r9 + 0x14u));
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dafd4; }
L_003daea4:;
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x80u;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = 0x400910u;
    r2 = r5;
    r0 = (sp) + (0x80u);
    r0 = __h18_call_002be7fc(r0, r1, r2, r3);
    r1 = r10;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = sp;
    /* nop */
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dafd4; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    _cfg_wr32((sp + 0x80u), r5);
    if (Z) { goto L_003daf34; }
L_003daf00:;
    r5 = (r11) + ((r4 << 5u));
    r0 = r5;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r0 = _cfg_rd32((sp + 0x80u));
    r1 = r5;
    r0 = __h18_call_002b45f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003dafac; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0xbu, N, Z, C, V);
    if (N != V) { goto L_003daf00; }
L_003daf34:;
    r0 = ((r6 << 3u)) - (r6);
    r5 = sp;
    r0 = (r0) + ((r0 << 2u));
    r1 = 0x2fu;
    r0 = (r8) + ((r0 << 2u));
    r4 = (r0) + (0x1d00u);
    r0 = r5;
    r0 = __h18_call_00252520(r0, r1, r2, r3);
    r1 = (r0) + (0x1u);
    r0 = (r4) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = (r4) + (0x8u);
    /* nop */
    r0 = __h18_call_0024a964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_003dafd4; }
    goto L_003dafb8;
L_003daf7c:;
    r5 = r8;
    r0 = r8;
    r0 = __h18_call_0022788c(r0, r1, r2, r3);
    r0 = (r4) & (0xffu);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = __h18_call_002467b0(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r5) + (0x3000u);
    _cfg_wr32((r0 + 0x34u), r1);
    _cfg_wr8((r0 + 0x38u), r4);
    goto L_003dafd4;
L_003dafac:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003dafd4; }
    goto L_003daf34;
L_003dafb8:;
    r2 = 0x0u;
    r1 = (r4) + (0x4u);
    r0 = r5;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x88u));
    r0 = (r0) | (0x1u);
    _cfg_wr8((r4 + 0x88u), r0);
L_003dafd4:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x4u, N, Z, C, V);
    if (N != V) { goto L_003dad88; }
    r0 = 0x1u;
L_003dafe4:;
    sp = (sp) + (0x104u);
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

// DECOMP_FUNC(0x003428a4, 688)
extern "C" u32 __h18_lift_003428a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003428a4");
extern "C" u32 __h18_lift_003428a4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    s[0] = _cfg_rd32((r0 + 0x124u));
    s[16] = 0x3f800000u;
    r1 = 0x41f00000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    r0 = s[0];
    _cfg_wr32((r4 + 0x124u), s[0]);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_003428dc; }
    s[1] = 0x41f00000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x124u), s[0]);
L_003428dc:;
    s[0] = _cfg_rd32((r4 + 0x128u));
    s[1] = 0x41400000u;
    r1 = 0x43b40000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r0 = s[0];
    _cfg_wr32((r4 + 0x128u), s[0]);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_00342908; }
    s[1] = 0x43b40000u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x128u), s[0]);
L_00342908:;
    r0 = _cfg_rd8((r4 + 0xe5u));
    s[2] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = (r4) + (0xe8u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    if (Z) { goto L_00342948; }
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00342940; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    _cfg_wr32((r4 + 0xe8u), s[0]);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { _cfg_wr32((r4 + 0xe8u), s[2]); }
L_00342940:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00342948:;
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00342940; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    r0 = 0x1u;
    _cfg_wr32((r4 + 0xe8u), s[0]);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_003429bc; }
    _cfg_wr8((r4 + 0xe5u), r0);
    s[0] = 0x43c80000u;
    r1 = 0x0u;
    _cfg_wr32((r4 + 0xf4u), s[0]);
    _cfg_wr32((r4 + 0xf0u), s[0]);
    r0 = r1;
L_00342984:;
    r2 = (r4) + ((r1 << 2u));
    r1 = (r1) + (0x1u);
    r0 = (r0) + (0x2u);
    r3 = (r4) + ((r1 << 2u));
    _cfg_wr32((r2 + 0x100u), s[16]);
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    _cfg_wr32((r3 + 0x100u), s[16]);
    if (N != V) { goto L_00342984; }
    _cfg_wr32((r4 + 0xe8u), s[2]);
    s[0] = 0x42200000u;
    _cfg_wr32((r4 + 0xecu), s[0]);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003429bc:;
    s[3] = _cfg_rd32((r4 + 0xf4u));
    s[4] = _cfg_rd32((r4 + 0xf0u));
    r1 = _cfg_rd32((r4 + 0xfcu));
    s[2] = _cfg_u32(_cfg_f32(s[3]) / _cfg_f32(s[1]));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[4]));
    _cfg_wr32((r4 + 0xf0u), s[2]);
    if (Z) { goto L_00342ab4; }
    r1 = 0x37u;
    r0 = 0x14u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0xfcu));
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (N == V) { goto L_00342a60; }
    r2 = _cfg_rd16((r0 + 0x4u));
    s[1] = _cfg_rd32((r4 + 0xf4u));
    s[2] = _cfg_rd32((r4 + 0xf0u));
    r2 = (r2) & ~(0x8000u);
    s[0] = _cfg_rd32((r4 + 0xd8u));
    r1 = (r2) * (r1);
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[2]));
    s[1] = r1;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00342a60; }
L_00342a28:;
    r1 = _cfg_rd32((r4 + 0xfcu));
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    _cfg_wr32((r4 + 0xfcu), r1);
    if (N == V) { goto L_00342a60; }
    r2 = _cfg_rd16((r0 + 0x4u));
    r2 = (r2) & ~(0x8000u);
    r1 = (r2) * (r1);
    s[1] = r1;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { goto L_00342a28; }
L_00342a60:;
    r0 = _cfg_rd8((r4 + 0xe4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0xfcu));
    if (Z) { goto L_00342ae4; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r2 = 0x0u; }
    if (Z || (N != V)) { goto L_00342940; }
L_00342a7c:;
    r1 = (r4) + ((r2 << 2u));
    s[0] = _cfg_rd32((r4 + 0xf8u));
    s[1] = _cfg_rd32((r1 + 0x100u));
    r2 = (r2) + (0x1u);
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    r3 = s[0];
    _cfg_wr32((r1 + 0x100u), s[0]);
    (void)_cfg_sub_f(r3, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = s[16]; }
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r1 + 0x100u), s[0]);
    if (!Z) { goto L_00342a7c; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_00342ab4:;
    s[2] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[2]));
    s[4] = _cfg_rd32((r4 + 0xd8u));
    _cfg_vcmp_f(s[2], s[4], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C && !Z) { goto L_00342a60; }
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    s[2] = 0x3e000000u;
    _cfg_wr32((r4 + 0xfcu), r0);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[16]) / _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0xf8u), s[1]);
    goto L_00342a60;
L_00342ae4:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r2 = 0x0u; }
    if (Z || (N != V)) { goto L_00342940; }
L_00342af0:;
    r1 = (0x7u) - (r2);
    s[1] = _cfg_rd32((r4 + 0xf8u));
    r1 = (r4) + ((r1 << 2u));
    r2 = (r2) + (0x1u);
    s[0] = _cfg_rd32((r1 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    r3 = s[0];
    _cfg_wr32((r1 + 0x100u), s[0]);
    (void)_cfg_sub_f(r3, 0x3f800000u, N, Z, C, V);
    if (!Z && (N == V)) { s[0] = s[16]; }
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r1 + 0x100u), s[0]);
    if (!Z) { goto L_00342af0; }
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003d5a5c, 704)
extern "C" u32 __h18_lift_003d5a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003d5a5c");
extern "C" u32 __h18_lift_003d5a5c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = 0x0u;
    r4 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x18u);
    r1 = r2;
    r0 = __h18_call_003d8704(r0, r1, r2, r3);
    s[16] = 0x0u;
    r5 = (r4) + (0x400u);
    r0 = (r4) + (0x400u);
    _cfg_wr32((r5 + 0x394u), s[16]);
    _cfg_wr32((r5 + 0x3acu), s[16]);
    _cfg_wr32((r5 + 0x3d0u), s[16]);
    r0 = (r0) + (0x3e8u);
    _cfg_wr32((r5 + 0x3c4u), s[16]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32(r0, s[16]);
    r0 = (r4) + (0x800u);
    r0 = (r0) + (0x18u);
    r6 = 0x0u;
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r4 + 0x7a4u), r6);
    _cfg_wr32((r4 + 0x7bcu), r6);
    _cfg_wr32((r4 + 0x7e0u), r6);
    _cfg_wr32((r4 + 0x810u), r6);
    s[0] = 0x3f800000u;
    _cfg_wr32((r4 + 0x840u), r6);
    _cfg_wr32((sp + 0xcu), s[16]);
    _cfg_wr32((sp + 0x10u), s[0]);
    r1 = (r5) + (0x168u);
    _cfg_wr32((sp + 0x14u), s[16]);
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = (r4) + (0x580u);
    s[0] = _cfg_rd32((r5 + 0x198u));
    { u32 _b = r0;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    s[3] = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x58u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_rd32(sp);
    s[1] = _cfg_u32(_cfg_f32(s[3]) + _cfg_f32(s[1]));
    _cfg_wr32(sp, s[1]);
    s[1] = r1;
    r1 = 0x1u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[2]));
    _cfg_wr32((sp + 0x4u), s[1]);
    s[1] = r2;
    r2 = (r5) + (0x160u);
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    s[1] = 0x3f4ccccdu;
    _cfg_wr32((sp + 0x8u), s[0]);
    s[0] = 0x40a00000u;
    _cfg_wr32((r5 + 0x1a4u), s[16]);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = __h18_call_002c2210(r0, r1, r2, r3);
    r1 = (r4) + (0x400u);
    r3 = (sp) + (0xcu);
    r2 = sp;
    r1 = (r1) + (0x168u);
    r0 = (r4) + (0x58u);
    r0 = __h18_call_002c20a8(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r5 + 0x1a8u));
    s[3] = 0x3fd55555u;
    r1 = 0x1u;
    s[2] = 0x46c80000u;
    s[1] = 0x3dcccccdu;
    r0 = (r4) + (0x58u);
    r0 = __h18_call_002c1ffc(r0, r1, r2, r3);
    r0 = (r4) + (0x58u);
    r0 = __h18_call_00298fec(r0, r1, r2, r3);
    r0 = (r4) + (0x58u);
    r0 = __h18_call_002c1740(r0, r1, r2, r3);
    r0 = (r4) + (0x640u);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32(r0, s[16]);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x288u);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32(r0, s[16]);
    r0 = _cfg_rd32((r4 + 0x634u));
    r0 = (r0) | (0x80u);
    _cfg_wr32((r4 + 0x634u), r0);
    _cfg_wr32((r5 + 0x270u), s[16]);
    _cfg_wr32((r5 + 0x298u), s[16]);
    _cfg_wr32((r5 + 0x2a8u), s[16]);
    _cfg_wr32((r5 + 0x2b8u), s[16]);
    _cfg_wr32((r5 + 0x1a4u), s[16]);
    _cfg_wr32((r4 + 0x8u), s[16]);
    r0 = (r4) + (0x400u);
    _cfg_wr32((r4 + 0x4u), s[16]);
    r0 = (r0) + (0x258u);
    _cfg_wr32(r4, s[16]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32(r0, s[16]);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x2ccu);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32(r0, s[16]);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x2e4u);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r4 + 0x14u), s[16]);
    _cfg_wr32((r4 + 0x10u), s[16]);
    _cfg_wr32((r4 + 0xcu), s[16]);
    _cfg_wr32((r4 + 0x20u), s[16]);
    _cfg_wr32((r4 + 0x1cu), s[16]);
    r0 = (r4) + (0x400u);
    _cfg_wr32((r4 + 0x18u), s[16]);
    r0 = (r0) + (0x338u);
    _cfg_wr32((r4 + 0x24u), r6);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32(r0, s[16]);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x364u);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32(r0, s[16]);
    r0 = (r4) + (0x770u);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32(r0, s[16]);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x37cu);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32(r0, s[16]);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x388u);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32(r0, s[16]);
    _cfg_wr32((r4 + 0x6a0u), r6);
    _cfg_wr32((r4 + 0x6b0u), r6);
    _cfg_wr32((r4 + 0x6c0u), r6);
    _cfg_wr32((r4 + 0x6dcu), r6);
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x6f4u), r6);
    _cfg_wr32((r4 + 0x75cu), r0);
    _cfg_wr32((r4 + 0x728u), r6);
    _cfg_wr32((r4 + 0x760u), r0);
    r0 = __h18_call_00249f34(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = __h18_call_0024df00(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), r6);
    _cfg_wr32((r4 + 0x34u), r6);
    _cfg_wr32((r4 + 0x38u), r6);
    _cfg_wr32((r4 + 0x3cu), r6);
    _cfg_wr32((r4 + 0x40u), r6);
    _cfg_wr32((r4 + 0x44u), r6);
    _cfg_wr32((r4 + 0x48u), r6);
    _cfg_wr32((r4 + 0x4cu), r6);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x50u), r6);
    _cfg_wr32((r4 + 0x28u), r0);
    r4 = (r4 + 0x28u);
    _cfg_wr32((r4 + 0x2cu), r6);
    sp = (sp) + (0x18u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0036a9b0, 720)
extern "C" u32 __h18_lift_0036a9b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0036a9b0");
extern "C" u32 __h18_lift_0036a9b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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

    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r5 = r0;
    r7 = r1;
    r1 = r2;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0x44u);
    r4 = r3;
    r0 = _cfg_rd32((r0 + 0xcu));
    s[22] = 0x4222f983u;
    r6 = _cfg_rd32((r0 + 0x4u));
    _cfg_logic_f((r6) & (0x3u), N, Z);
    if (Z) { goto L_0036aaec; }
    s[4] = _cfg_rd32(r4);
    s[5] = _cfg_rd32((r0 + 0x8u));
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_rd32((r4 + 0x8u));
    s[17] = _cfg_u32(_cfg_f32(s[4]) - _cfg_f32(s[5]));
    s[3] = _cfg_rd32((r0 + 0xcu));
    s[1] = _cfg_rd32((r0 + 0x10u));
    s[20] = 0x0u;
    s[18] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[16] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    _cfg_vcmp_f(s[17], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { s[0] = s[16]; }
    if (Z) { _cfg_vcmp_f(s[0], s[20], N, Z, C, V); }
    if (Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { r0 = _cfg_rd32((r5 + 0xcu)); }
    if (Z) { goto L_0036aaec; }
    r0 = (sp) + (0x18u);
    r0 = __h18_call_002a89cc(r0, r1, r2, r3);
    s[1] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[17]));
    s[4] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32((-_cfg_f32(s[17])));
    s[19] = 0x3f800000u;
    r0 = _cfg_rd32((r5 + 0xcu));
    r1 = (sp) + (0x40u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[18]) * _cfg_f32(s[18])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[20]) * _cfg_f32(s[20])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[16]) * _cfg_f32(s[16])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    s[6] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[4])));
    s[3] = _cfg_u32(_cfg_f32(s[19]) / _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[17]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[3]));
    s[5] = _cfg_u32(_cfg_f32(s[19]) / _cfg_f32(s[6]));
    s[16] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[5]));
    s[4] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[5]));
    s[17] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[0] = _cfg_rd32((r0 + 0x14u));
    r0 = (sp) + (0x3cu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[22]));
    s[20] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[21] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    s[18] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[17]));
    s[20] = _cfg_u32(_cfg_f32(s[20]) - (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    s[21] = _cfg_u32(_cfg_f32(s[21]) - (_cfg_f32(s[2]) * _cfg_f32(s[16])));
    s[18] = _cfg_u32(_cfg_f32(s[18]) - (_cfg_f32(s[3]) * _cfg_f32(s[4])));
    r0 = __h18_call_002ad5a0(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x40u));
    s[1] = _cfg_rd32((sp + 0x3cu));
    s[2] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[21]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[20]) * _cfg_f32(s[0]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - (_cfg_f32(s[1]) * _cfg_f32(s[16])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    _cfg_wr32((sp + 0xcu), s[2]);
    _cfg_wr32((sp + 0x10u), s[0]);
    _cfg_wr32((sp + 0x14u), s[3]);
    r2 = _cfg_rd32((r5 + 0xcu));
    r2 = (r2) + (0x8u);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = 0x1u;
    r0 = (r0) & ~(r6); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0036ab10; }
    goto L_0036ab30;
L_0036aaec:;
    s[0] = _cfg_rd32((r0 + 0x14u));
    r2 = (r0) + (0x8u);
    r1 = r3;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[22]));
    r0 = r7;
    r0 = __h18_call_0038149c(r0, r1, r2, r3);
    sp = (sp) + (0x44u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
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
L_0036ab10:;
    r2 = sp;
    r1 = (sp) + (0x18u);
    r0 = r2;
    r0 = __h18_call_002a8a58(r0, r1, r2, r3);
    r2 = (sp) + (0xcu);
    r1 = (sp) + (0x18u);
    r0 = r2;
    r0 = __h18_call_002a8a58(r0, r1, r2, r3);
L_0036ab30:;
    r0 = 0x2u;
    r0 = (r0) & ~(r6); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0036ab6c; }
    s[1] = _cfg_rd32(r4);
    s[0] = _cfg_rd32(sp);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(sp, s[0]);
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x4u), s[0]);
    s[1] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x8u), s[0]);
L_0036ab6c:;
    s[2] = _cfg_rd32(sp);
    s[1] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_rd32((sp + 0x8u));
    s[11] = _cfg_rd32((sp + 0x14u));
    s[9] = _cfg_rd32((sp + 0xcu));
    r0 = (r7) + (0x14u);
    { u32 _b = r4;
    s[8] = _cfg_rd32(_b + 0u);
    r4 = _b + 4u;
    }
    { u32 _b = r4;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[2]));
    s[4] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[1]));
    s[0] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[2]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[5] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    s[3] = _cfg_u32(_cfg_f32(s[19]) / _cfg_f32(s[5]));
    s[5] = _cfg_rd32((sp + 0x10u));
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[3]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[10] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[4] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[2]));
    s[13] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[2]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) - (_cfg_f32(s[11]) * _cfg_f32(s[0])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) - (_cfg_f32(s[5]) * _cfg_f32(s[2])));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - (_cfg_f32(s[9]) * _cfg_f32(s[1])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[6]) * _cfg_f32(s[0])));
    s[5] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[10]));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[7]) * _cfg_f32(s[1])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[3]) * _cfg_f32(s[3])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[4]) * _cfg_f32(s[4])));
    s[11] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[5])));
    s[9] = _cfg_u32(_cfg_f32(s[19]) / _cfg_f32(s[11]));
    s[5] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[9]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[9]));
    s[4] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[9]));
    s[11] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[5]));
    s[10] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[9] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    s[12] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[4]));
    _cfg_wr32(r7, s[4]);
    _cfg_wr32((r7 + 0x4u), s[3]);
    _cfg_wr32((r7 + 0x8u), s[5]);
    s[11] = _cfg_u32(_cfg_f32(s[11]) - (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) - (_cfg_f32(s[0]) * _cfg_f32(s[4])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) - (_cfg_f32(s[2]) * _cfg_f32(s[5])));
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[6]) * _cfg_f32(s[3])));
    s[3] = _cfg_u32((-_cfg_f32(s[13])));
    _cfg_wr32((r7 + 0x10u), s[11]);
    s[4] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[11]));
    _cfg_wr32((r7 + 0x20u), s[2]);
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[7]) * _cfg_f32(s[5])));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[9]);
    _cfg_wr32(_b + 4u, s[10]);
    }
    r0 = (r7) + (0x24u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[6]) * _cfg_f32(s[9])));
    s[0] = _cfg_u32((-_cfg_f32(s[12])));
    _cfg_wr32((r7 + 0xcu), s[0]);
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[7]) * _cfg_f32(s[10])));
    s[0] = _cfg_u32((-_cfg_f32(s[4])));
    _cfg_wr32((r7 + 0x1cu), s[0]);
    _cfg_wr32((r7 + 0x2cu), s[3]);
    sp = (sp) + (0x44u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    s[20] = _cfg_rd32(sp + 16u); s[21] = _cfg_rd32(sp + 20u);
    s[22] = _cfg_rd32(sp + 24u); s[23] = _cfg_rd32(sp + 28u);
    sp += 32u;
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

// DECOMP_FUNC(0x003431f4, 728)
extern "C" u32 __h18_lift_003431f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003431f4");
extern "C" u32 __h18_lift_003431f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r1 = (0x343204u) + (0x2bcu);
    r0 = 0x4203d0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x20u);
    _cfg_wr32(r4, r0);
    r0 = (r4) + (0x4u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = (0x343220u) + (0x2a0u);
    r0 = (r4) + (0x2cu);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x28u), r1);
    _cfg_wr8((r4 + 0x24u), r0);
    _cfg_wr8((r4 + 0x4cu), r0);
    r6 = 0x2u;
    _cfg_wr8((r4 + 0x4du), r1);
    r7 = 0x3u;
    _cfg_wr8((r4 + 0x4eu), r6);
    r2 = 0x4u;
    _cfg_wr8((r4 + 0x4fu), r7);
    r3 = 0x5u;
    _cfg_wr8((r4 + 0x50u), r2);
    _cfg_wr8((r4 + 0x51u), r3);
    _cfg_wr8((r4 + 0x52u), r0);
    _cfg_wr8((r4 + 0x53u), r1);
    _cfg_wr8((r4 + 0x54u), r0);
    _cfg_wr8((r4 + 0x55u), r0);
    _cfg_wr8((r4 + 0x56u), r0);
    _cfg_wr8((r4 + 0x57u), r0);
    _cfg_wr8((r4 + 0x58u), r0);
    _cfg_wr8((r4 + 0x59u), r0);
    r0 = 0x401854u;
    r5 = 0x0u;
    r8 = sp;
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
L_00343290:;
    r0 = 0x14u;
    r1 = _cfg_rd32((r8 + (r5 << 2u)));
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r4) + ((r5 << 3u));
    r5 = (r5) + (0x1u);
    s[0] = r2;
    (void)_cfg_sub_f(r5, 0x8u, N, Z, C, V);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x98u), s[0]);
    r0 = _cfg_rd16s((r0 + 0xau));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x9cu), s[0]);
    if (N != V) { goto L_00343290; }
    r1 = 0x46u;
    r0 = 0x14u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x8u));
    s[0] = r1;
    r1 = 0x47u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x80u), s[0]);
    r0 = _cfg_rd16s((r0 + 0xau));
    s[0] = r0;
    r0 = 0x14u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x84u), s[0]);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x8u));
    s[0] = r1;
    r1 = 0x48u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x88u), s[0]);
    r0 = _cfg_rd16s((r0 + 0xau));
    s[0] = r0;
    r0 = 0x14u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x8cu), s[0]);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x8u));
    s[0] = r1;
    r1 = 0x51u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x90u), s[0]);
    r0 = _cfg_rd16s((r0 + 0xau));
    s[0] = r0;
    r0 = 0x14u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x94u), s[0]);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x8u));
    s[0] = r1;
    r1 = 0x52u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x70u), s[0]);
    r0 = _cfg_rd16s((r0 + 0xau));
    s[0] = r0;
    r0 = 0x14u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x74u), s[0]);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r0 + 0x8u));
    s[0] = r1;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x78u), s[0]);
    r1 = _cfg_rd16s((r0 + 0xau));
    s[0] = r1;
    r1 = 0x6bu;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x7cu), s[0]);
    _cfg_wr32((r4 + 0x74u), s[0]);
    r0 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd16s(r0);
    s[0] = r0;
    r0 = 0x14u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0xd8u), s[0]);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0xcu));
    s[16] = 0x437f0000u;
    r1 = (r0) + (0x18u);
    s[3] = _cfg_rd32((r0 + 0x10u));
    s[2] = _cfg_rd32((r0 + 0x14u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[4] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    s[3] = static_cast<u32>(_cfg_f32(s[3]));
    s[2] = static_cast<u32>(_cfg_f32(s[2]));
    s[1] = static_cast<u32>(_cfg_f32(s[0]));
    s[0] = static_cast<u32>(_cfg_f32(s[4]));
    r0 = s[3];
    r2 = s[2];
    r1 = s[1];
    r0 = (((r0 << 24u)) >= 32u ? 0u : ((r0) << (((r0 << 24u)) & 31u)));
    r3 = s[0];
    r0 = (r0) | ((r2 << 16u));
    r0 = (r0) | ((r1 << 8u));
    r0 = (r0) | (r3);
    _cfg_wr32((r4 + 0xdcu), r0);
    r1 = 0x6eu;
    r0 = 0x14u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0xcu));
    r1 = (r0) + (0x18u);
    r0 = (r0) + (0x10u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r0;
    s[2] = _cfg_rd32(_b + 0u);
    s[3] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[16]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[16]));
    s[4] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[16]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    s[1] = static_cast<u32>(_cfg_f32(s[1]));
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    s[2] = static_cast<u32>(_cfg_f32(s[4]));
    r2 = s[0];
    r3 = s[1];
    r0 = s[3];
    r1 = s[2];
    r0 = (((r0 << 24u)) >= 32u ? 0u : ((r0) << (((r0 << 24u)) & 31u)));
    r0 = (r0) | ((r1 << 16u));
    r0 = (r0) | ((r2 << 8u));
    r0 = (r0) | (r3);
    _cfg_wr32((r4 + 0xe0u), r0);
    r1 = 0x3u;
    r0 = 0x14u;
    r0 = __h18_call_002c1de4(r0, r1, r2, r3);
    _cfg_wr32((r0 + 0x38u), r7);
    r1 = 0x2u;
    r0 = 0x14u;
    r0 = __h18_call_002c1de4(r0, r1, r2, r3);
    _cfg_wr32((r0 + 0x38u), r6);
    sp = (sp) + (0x20u);
    r0 = r4;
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

// DECOMP_FUNC(0x0039b58c, 728)
extern "C" u32 __h18_lift_0039b58c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039b58c");
extern "C" u32 __h18_lift_0039b58c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x20u);
    r0 = __h18_call_0039b864(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0039b844; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r6 = 0x49f91cu;
    s[16] = 0x0u;
    r5 = (r4) + (0x100u);
    _cfg_logic_f((r0) & (0x20000u), N, Z);
    r5 = (r5) + (0x62u);
    if (Z) { goto L_0039b650; }
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_002c01b0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039b5e4; }
    r0 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039b708; }
L_0039b5e4:;
    r1 = (sp) + (0x8u);
    r0 = (sp) + (0xcu);
    r0 = __h18_call_003c303c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r6 + 0x18u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0039b640; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) & ~(0x20000u);
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = _cfg_rd8s((r4 + 0x54u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z && (N == V)) { _cfg_wr32((r4 + 0x3cu), s[16]); }
    if (!Z && (N == V)) { _cfg_wr32((r4 + 0x40u), s[16]); }
    if (!Z && (N == V)) { goto L_0039b640; }
    s[2] = _cfg_rd32((r4 + 0x44u));
    s[3] = _cfg_rd32((r4 + 0x4cu));
    s[1] = _cfg_rd32((r4 + 0x48u));
    s[0] = _cfg_rd32((r4 + 0x50u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    _cfg_wr32((r4 + 0x3cu), s[2]);
    _cfg_wr32((r4 + 0x40u), s[0]);
L_0039b640:;
    r0 = _cfg_rd32((r4 + 0x10u));
    _cfg_logic_f((r0) & (0x20000u), N, Z);
    if (Z) { goto L_0039b7b4; }
    goto L_0039b844;
L_0039b650:;
    r1 = (sp) + (0x14u);
    r0 = (sp) + (0x10u);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = 0xfa4u;
    r3 = (sp) + (0xcu);
    r2 = (sp) + (0x8u);
    r0 = 0x1cu;
    r0 = __h18_call_002315c8(r0, r1, r2, r3);
    r12 = (sp) + (0x8u);
    { u32 _b = r12;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    }
    r0 = __h18_call_002315b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_0039b640; }
    r0 = _cfg_rd8((r6 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0039b640; }
    r1 = (sp) + (0x4u);
    r0 = sp;
    r0 = __h18_call_003c3034(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    r0 = r5;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x2cu), s[0]);
    s[0] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x30u), s[0]);
    r0 = __h18_call_00231f58(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x34u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    s[0] = _cfg_rd32(sp);
    r1 = (r4) + (0x4cu);
    r0 = 0x0u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x44u), s[1]);
    s[1] = _cfg_rd32((sp + 0x4u));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((r4 + 0x48u), s[2]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr8((r4 + 0x54u), r0);
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = (r0) | (0x20000u);
    _cfg_wr32((r4 + 0x10u), r0);
    goto L_0039b640;
L_0039b708:;
    s[0] = _cfg_rd32((sp + 0xcu));
    s[2] = _cfg_rd32((r4 + 0x2cu));
    s[1] = _cfg_rd32((r4 + 0x34u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = sp;
    r0 = r5;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32(sp, s[0]);
    s[0] = _cfg_rd32((sp + 0x8u));
    s[2] = _cfg_rd32((r4 + 0x30u));
    s[1] = _cfg_rd32((r4 + 0x38u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[2]));
    s[0] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x4u), s[0]);
    r0 = __h18_call_00231b38(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0xcu));
    s[1] = _cfg_rd32((r4 + 0x44u));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_vcmp_f(s[1], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_0039b790; }
    s[2] = _cfg_rd32((sp + 0x8u));
    s[3] = _cfg_rd32((r4 + 0x48u));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    _cfg_vcmp_f(s[3], s[2], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_0039b790; }
    r0 = _cfg_rd8s((r4 + 0x54u));
    (void)_cfg_sub_f(r0, 0x63u, N, Z, C, V);
    if (N != V) { r0 = (r0) + (0x1u); }
    if (N != V) { _cfg_wr8((r4 + 0x54u), r0); }
    goto L_0039b640;
L_0039b790:;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = _cfg_rd32((r4 + 0x48u));
    _cfg_wr32((r4 + 0x4cu), s[1]);
    _cfg_wr32((r4 + 0x50u), r0);
    _cfg_wr32((r4 + 0x44u), s[0]);
    s[0] = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r4 + 0x48u), s[0]);
    goto L_0039b640;
L_0039b7b4:;
    s[0] = _cfg_rd32((r4 + 0x3cu));
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    r0 = s[1];
    (void)_cfg_sub_f(r0, 0x3f000000u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0039b7e4; }
    s[1] = _cfg_rd32((r4 + 0x40u));
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    r0 = s[1];
    (void)_cfg_sub_f(r0, 0x3f000000u, N, Z, C, V);
    if (Z || (N != V)) { _cfg_wr32((r4 + 0x3cu), s[16]); }
    if (Z || (N != V)) { _cfg_wr32((r4 + 0x40u), s[16]); }
    if (Z || (N != V)) { goto L_0039b844; }
L_0039b7e4:;
    r0 = 0x44cdc8u;
    s[1] = _cfg_rd32(r0);
    r0 = r5;
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x3cu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x40u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x40u), s[0]);
    r0 = __h18_call_00231f58(r0, r1, r2, r3);
    r1 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x4u));
    s[0] = r1;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    s[1] = _cfg_rd32((r4 + 0x3cu));
    r1 = sp;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(sp, s[0]);
    s[0] = r0;
    s[1] = _cfg_rd32((r4 + 0x40u));
    r0 = r5;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x4u), s[0]);
    r0 = __h18_call_00231b38(r0, r1, r2, r3);
L_0039b844:;
    sp = (sp) + (0x20u);
    r0 = 0x0u;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b94d4, 752)
extern "C" u32 __h18_lift_003b94d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003b94d4");
extern "C" u32 __h18_lift_003b94d4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x20u);
    r0 = (r0) + (0x9cu);
    r0 = __h18_call_003bb58c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b97ac; }
    r0 = _cfg_rd32((r4 + 0x20u));
    r8 = 0x0u;
    r6 = 0x1u;
    _cfg_logic_f((r0) & (0x1000000u), N, Z);
    r5 = (r4) + (0xd60u);
    if (Z) { goto L_003b9528; }
    r0 = _cfg_rd32((r4 + 0xd60u));
    r2 = 0x4u;
    r1 = sp;
    r0 = _cfg_rd16((r0 + 0x54u));
    _cfg_wr32(sp, r0);
    r0 = 0xau;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    goto L_003b9784;
L_003b9528:;
    _cfg_logic_f((r0) & (0x2000000u), N, Z);
    if (Z) { goto L_003b9550; }
    r0 = _cfg_rd32((r4 + 0xd60u));
    r2 = 0x4u;
    r1 = sp;
    r0 = _cfg_rd16((r0 + 0x54u));
    r0 = (r0) + (0x64u);
    _cfg_wr32(sp, r0);
    r0 = 0xau;
    goto L_003b9600;
L_003b9550:;
    _cfg_logic_f((r0) & (0x8000000u), N, Z);
    if (Z) { goto L_003b9598; }
    r0 = _cfg_rd32((r4 + 0xd60u));
    r2 = 0x2u;
    r1 = sp;
    r0 = _cfg_rd16((r0 + 0x54u));
    _cfg_wr16(sp, r0);
    r0 = 0x12u;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003b9784;
L_003b9598:;
    _cfg_logic_f((r0) & (0x4000000u), N, Z);
    if (Z) { goto L_003b95c8; }
    r0 = _cfg_rd32((r4 + 0xd60u));
    r2 = _cfg_rd16((r0 + 0x54u));
    r0 = 0x0u;
    r1 = r0;
    _cfg_wr32(sp, r2);
    { u32 _a = (sp + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r2 = 0xcu;
    r1 = sp;
    r0 = 0x10u;
    goto L_003b9600;
L_003b95c8:;
    _cfg_logic_f((r0) & (0x200000u), N, Z);
    r7 = (~(0x0u));
    if (Z) { goto L_003b9608; }
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xd60u));
    r0 = _cfg_rd32((r0 + 0x40u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = _cfg_rd32(r5);
    r1 = (r0) + (0x44u);
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r2 = 0x20u;
    r1 = sp;
    r0 = 0x4u;
L_003b9600:;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    goto L_003b9784;
L_003b9608:;
    r5 = 0x49f91cu;
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (Z) { goto L_003b963c; }
    r0 = __h18_call_00276488(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x54u));
    r1 = (r5) + (0x5cu);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r2 = 0x20u;
    r1 = sp;
    r0 = 0x4u;
    goto L_003b9600;
L_003b963c:;
    _cfg_logic_f((r0) & (0x800000u), N, Z);
    if (Z) { goto L_003b9660; }
    r0 = _cfg_rd32((r4 + 0xd60u));
    r2 = 0x4u;
    r1 = sp;
    r0 = _cfg_rd16((r0 + 0x54u));
    _cfg_wr32(sp, r0);
    r0 = 0xdu;
    goto L_003b9600;
L_003b9660:;
    _cfg_logic_f((r0) & (0x20000000u), N, Z);
    if (Z) { goto L_003b967c; }
    r2 = 0x4u;
    r1 = sp;
    r0 = 0x14u;
    _cfg_wr32(sp, r8);
    goto L_003b9600;
L_003b967c:;
    r0 = _cfg_rd8((r4 + 0x49u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b9698; }
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x6u;
    goto L_003b9600;
L_003b9698:;
    r0 = _cfg_rd8((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b96b4; }
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x8u;
    goto L_003b9600;
L_003b96b4:;
    r0 = _cfg_rd8((r4 + 0x4au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b96e0; }
    r0 = 0x49fd14u;
    r2 = 0x4u;
    r1 = sp;
    r0 = _cfg_rd32(r0);
    r0 = (r0) - (0xc8u);
    _cfg_wr32(sp, r0);
    r0 = 0xeu;
    goto L_003b9600;
L_003b96e0:;
    r0 = _cfg_rd8((r4 + 0xdacu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b9744; }
    r0 = __h18_call_00290694(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop/hint */
    if (Z) { goto L_003b9784; }
    r0 = __h18_call_00287afc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003b9784; }
    r0 = (r4) + (0x9cu);
    r0 = __h18_call_0022ba54(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xd60u), r0);
    r0 = r4;
    r0 = __h18_call_0022b818(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r0 = (r0) + (0x100u);
    r0 = _cfg_rd16((r0 + 0x48u));
    r0 = __h18_call_0026fbd0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003b9784;
L_003b9744:;
    r0 = _cfg_rd8((r4 + 0x4bu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b9784; }
    r0 = __h18_call_0026fc24(r0, r1, r2, r3);
    r0 = 0xfu;
    /* nop/hint */
    r0 = __h18_call_0029c650(r0, r1, r2, r3);
    r0 = (0x3b9768u) + (0x54u);
    _cfg_wr8((r5 + 0x34u), r6);
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = 0x20u;
    { u32 _a = (sp + 0x8u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r1 = sp;
    r0 = 0x4u;
    goto L_003b9600;
L_003b9784:;
    r0 = _cfg_rd32((r4 + 0x20u));
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { goto L_003b979c; }
    r0 = (r0) & ~(0x40u);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = __h18_call_00297128(r0, r1, r2, r3);
L_003b979c:;
    _cfg_wr8((r4 + 0x24u), r6);
    r4 = (r4) + (0x28u);
    r0 = 0x12u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
L_003b97ac:;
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

// DECOMP_FUNC(0x0039cff8, 756)
extern "C" u32 __h18_lift_0039cff8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0039cff8");
extern "C" u32 __h18_lift_0039cff8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = __h18_call_002c2b1c(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r4) + (0x100u);
    r0 = (r0) + (0x62u);
    r0 = __h18_call_00231f58(r0, r1, r2, r3);
    r2 = _cfg_rd8((r5 + 0xd5au));
    r3 = 0x49fc1cu;
    s[4] = 0x43200000u;
    s[2] = 0x42f00000u;
    (void)_cfg_sub_f(r2, 0xcu, N, Z, C, V);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = (r4) + (0x12000u);
    if (Z) { goto L_0039d134; }
    r0 = _cfg_rd32((r4 + 0xb80u));
    r2 = 0x0u;
    r0 = (r0) + ((r0 >> 31u));
    r0 = _cfg_asr32(r0, 1u);
    s[3] = r0;
    r0 = _cfg_rd32((r4 + 0xb84u));
    r0 = (r0) + ((r0 >> 31u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    r0 = _cfg_asr32(r0, 1u);
    s[0] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[0]));
    s[3] = r0;
    r0 = _cfg_rd32((r1 + 0x1b4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[1]));
    s[3] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    if (!Z && (N == V)) { s[1] = 0x3f000000u; }
    if (Z || (N != V)) { goto L_0039d2c8; }
L_0039d080:;
    r0 = (r2) + ((r2 << 1u));
    r0 = (r4) + ((r0 << 4u));
    r0 = (r0) + (0x6000u);
    r0 = (r0) + (0x1b4u);
    r12 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd8((r0 + 0x1u)); }
    if (!Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { r12 = _cfg_rd8((r3 + 0xe4u)); }
    if (Z) { (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0039d2b8; }
    r12 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_add_f(r12, 0x1u, N, Z, C, V);
    if (Z) { goto L_0039d268; }
    s[7] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[9] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    r12 = _cfg_rd32((r1 + 0x1b8u));
    s[5] = _cfg_rd32((r0 + 0x18u));
    s[6] = _cfg_rd32((r0 + 0x14u));
    r12 = (r12) + ((r12 >> 31u));
    r12 = _cfg_asr32(r12, 1u);
    s[8] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[4]));
    s[7] = _cfg_u32(_cfg_f32(s[9]) - _cfg_f32(s[2]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[8]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[7]));
    s[7] = r12;
    s[7] = _cfg_u32(static_cast<float>(static_cast<s32>(s[7])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[7]));
    s[6] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[6])));
    _cfg_wr32((r0 + 0x1cu), s[6]);
    r12 = _cfg_rd32((r1 + 0x1b8u));
    r12 = (r12) + ((r12 >> 31u));
    r12 = _cfg_asr32(r12, 1u);
    s[6] = r12;
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[6])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[6]));
    s[5] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[5])));
    _cfg_wr32((r0 + 0x20u), s[5]);
    r12 = _cfg_rd32((r1 + 0x1b8u));
    r12 = (r12) + (0xcu);
    _cfg_wr32((r0 + 0x24u), r12);
    r12 = _cfg_rd32((r1 + 0x1b8u));
    r12 = (r12) + (0xcu);
    _cfg_wr32((r0 + 0x28u), r12);
    goto L_0039d2b8;
L_0039d134:;
    r0 = (r4) + (0xb80u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    s[3] = r0;
    s[5] = r2;
    r0 = _cfg_rd32((r1 + 0x1b4u));
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[5])));
    if (!Z && (N == V)) { r12 = 0x18u; }
    s[0] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    if (Z || (N != V)) { goto L_0039d2c8; }
L_0039d170:;
    r0 = (r2) + ((r2 << 1u));
    r0 = (r4) + ((r0 << 4u));
    r0 = (r0) + (0x6000u);
    r0 = (r0) + (0x1b4u);
    lr = _cfg_rd8(r0);
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { lr = _cfg_rd8((r0 + 0x1u)); }
    if (!Z) { (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V); }
    if (Z) { lr = _cfg_rd8((r3 + 0xe4u)); }
    if (Z) { (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0039d254; }
    lr = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_add_f(lr, 0x1u, N, Z, C, V);
    if (Z) { goto L_0039d20c; }
    s[7] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[6] = _cfg_rd32((r1 + 0x1b8u));
    s[3] = _cfg_rd32((r0 + 0xcu));
    s[9] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[6] = _cfg_u32(static_cast<float>(static_cast<s32>(s[6])));
    s[5] = _cfg_rd32((r0 + 0x10u));
    s[8] = _cfg_u32(_cfg_f32(s[7]) - _cfg_f32(s[4]));
    s[7] = _cfg_u32(_cfg_f32(s[9]) - _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[8]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[7]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[6]));
    s[3] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[3])));
    _cfg_wr32((r0 + 0x1cu), s[3]);
    s[3] = _cfg_rd32((r1 + 0x1b8u));
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    s[3] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[3]));
    s[3] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[3])));
    _cfg_wr32((r0 + 0x20u), s[3]);
    lr = _cfg_rd32((r1 + 0x1b8u));
    lr = (r12) + ((lr << 1u));
    _cfg_wr32((r0 + 0x24u), lr);
    lr = _cfg_rd32((r1 + 0x1b8u));
    lr = (r12) + ((lr << 1u));
    _cfg_wr32((r0 + 0x28u), lr);
    goto L_0039d254;
L_0039d20c:;
    s[8] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[10] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[3] = _cfg_rd32((r0 + 0xcu));
    s[5] = _cfg_rd32((r0 + 0x10u));
    s[7] = _cfg_rd32((r0 + 0x14u));
    s[6] = _cfg_rd32((r0 + 0x18u));
    s[7] = static_cast<u32>(_cfg_f32(s[7]));
    s[6] = static_cast<u32>(_cfg_f32(s[6]));
    s[9] = _cfg_u32(_cfg_f32(s[8]) - _cfg_f32(s[4]));
    s[8] = _cfg_u32(_cfg_f32(s[10]) - _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x24u), s[7]);
    _cfg_wr32((r0 + 0x28u), s[6]);
    s[3] = _cfg_u32(_cfg_f32(s[3]) - _cfg_f32(s[9]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[8]));
    s[3] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[3])));
    s[5] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[5])));
    _cfg_wr32((r0 + 0x1cu), s[3]);
    _cfg_wr32((r0 + 0x20u), s[5]);
L_0039d254:;
    r0 = _cfg_rd32((r1 + 0x1b4u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0039d170; }
    goto L_0039d2c8;
L_0039d268:;
    s[9] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[10] = _cfg_u32(static_cast<float>(static_cast<s32>(s[3])));
    r5 = (r0) + (0xcu);
    s[7] = _cfg_rd32((r0 + 0x18u));
    s[8] = _cfg_rd32((r0 + 0x14u));
    r0 = (r0) + (0x1cu);
    { u32 _b = r5;
    s[5] = _cfg_rd32(_b + 0u);
    s[6] = _cfg_rd32(_b + 4u);
    }
    s[11] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[1]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[1]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[1]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) - _cfg_f32(s[4]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[1]));
    s[7] = _cfg_u32(_cfg_f32(s[10]) - _cfg_f32(s[2]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[9]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) - _cfg_f32(s[7]));
    s[7] = static_cast<u32>(_cfg_f32(s[8]));
    s[8] = static_cast<u32>(_cfg_f32(s[11]));
    s[5] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[5])));
    s[6] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[6])));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    _cfg_wr32(_b + 8u, s[7]);
    _cfg_wr32(_b + 12u, s[8]);
    }
L_0039d2b8:;
    r2 = (r2) + (0x1u);
    r0 = _cfg_rd32((r1 + 0x1b4u));
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0039d080; }
L_0039d2c8:;
    r4 = (r4) + (0x5a00u);
    r4 = (r4) + (0x8fu);
    r0 = 0x0u;
    _cfg_wr8(r4, r0);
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

// DECOMP_FUNC(0x003c3fcc, 776)
extern "C" u32 __h18_lift_003c3fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c3fcc");
extern "C" u32 __h18_lift_003c3fcc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x8u);
    r2 = r3;
    r1 = 0x73u;
    r0 = __h18_call_0025c7c4(r0, r1, r2, r3);
    r1 = 0x434a88u;
    r2 = 0x16u;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = __h18_call_0025c550(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0025c524(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (0x3c4014u) + (0x288u);
    r0 = __h18_call_00262b40(r0, r1, r2, r3);
    r1 = 0x439ce8u;
    r7 = 0x0u;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = _cfg_rd32(r1);
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = (~(0x0u));
    r1 = r7;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r0 = 0x439cf8u;
    r8 = 0xffu;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r8);
    r3 = (r0) & (0xff0000u);
    r1 = (r0) & (0xff00u);
    r2 = (((r0 >> 24u)) >= 32u ? 0u : ((r2) >> (((r0 >> 24u)) & 31u)));
    r5 = (((r3 >> 16u)) >= 32u ? 0u : ((r5) >> (((r3 >> 16u)) & 31u)));
    r6 = (((r1 >> 8u)) >= 32u ? 0u : ((r6) >> (((r1 >> 8u)) & 31u)));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = 0x0u;
    r1 = 0x1u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r8);
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = 0x0u;
    r2 = r5;
    r1 = 0x2u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r8);
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = 0x0u;
    r2 = r6;
    r1 = 0x3u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r1 = 0x439ce0u;
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r8);
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd8(r1);
    r3 = 0x0u;
    r1 = 0x4u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r1 = 0x439ce1u;
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r8);
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd8(r1);
    r3 = 0x0u;
    r1 = 0x5u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r1 = 0x439ce2u;
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r8);
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd8(r1);
    r3 = 0x0u;
    r1 = 0x6u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r1 = 0x439ce3u;
    _cfg_wr32((sp + 0x4u), r7);
    _cfg_wr32(sp, r8);
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd8(r1);
    r3 = 0x0u;
    r1 = 0x7u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r1 = 0x439cf0u;
    r0 = 0x78u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32(r1);
    r3 = 0x0u;
    r1 = 0x8u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r1 = 0x439cf4u;
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = 0x1u;
    r2 = 0x0u;
    s[0] = _cfg_rd32(r1);
    r1 = 0x9u;
    r0 = __h18_call_0022a4ec(r0, r1, r2, r3);
    r5 = 0x5dcu;
    r6 = 0x439a50u;
    r1 = 0xau;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r8 = (r7) - (r5);
    r2 = _cfg_rd16s(r6);
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r8;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = _cfg_rd16s((r6 + 0x4u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r8;
    r1 = 0xbu;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = _cfg_rd16s((r6 + 0x2u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r8;
    r1 = 0xcu;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = _cfg_rd16s((r6 + 0x6u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r8;
    r1 = 0xdu;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = _cfg_rd16s((r6 + 0x8u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r8;
    r1 = 0xeu;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = _cfg_rd16s((r6 + 0xcu));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r8;
    r1 = 0xfu;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = _cfg_rd16s((r6 + 0xau));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r8;
    r1 = 0x10u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = _cfg_rd16s((r6 + 0xeu));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r8;
    r1 = 0x11u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = _cfg_rd16s((r6 + 0x10u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r8;
    r1 = 0x12u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = _cfg_rd16s((r6 + 0x14u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r8;
    r1 = 0x13u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = _cfg_rd16s((r6 + 0x12u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r8;
    r1 = 0x14u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r7);
    }
    r2 = _cfg_rd16s((r6 + 0x16u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r8;
    r1 = 0x15u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x00355bfc, 788)
extern "C" u32 __h18_lift_00355bfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00355bfc");
extern "C" u32 __h18_lift_00355bfc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x5cu);
    r5 = r0;
    r8 = _cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r7 = 0x0u;
    r9 = r2;
    r10 = 0x4414u;
    r4 = r7;
    if (!Z && (N == V)) { r11 = 0x1u; }
    if (Z || (N != V)) { goto L_00355cc4; }
L_00355c24:;
    r1 = (r4) + ((r4 << 2u));
    r1 = (r1) + ((r4 << 6u));
    r0 = _cfg_rd32((r5 + 0x4u));
    r6 = (r9) + ((r1 << 3u));
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = (r0) + (0x20u);
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = r10; }
    if (Z) { goto L_00355c88; }
    r2 = (sp) + (0x20u);
    _cfg_wr32((sp + 0x4u), r1);
    _cfg_wr32(sp, r2);
    r3 = r6;
    r2 = (sp) + (0x10u);
    r1 = (sp) + (0x24u);
    r0 = __h18_call_00239d2c(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (N) { goto L_00355c88; }
    r1 = _cfg_rd32((sp + 0x20u));
    r0 = r7;
    r2 = (r1) & ~(0x1u);
    _cfg_wr16((r6 + r2), r7);
    r1 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((r5 + 0x8u), r1);
L_00355c88:;
    r1 = (r0) & (0x3fc00u);
    r1 = (r1 >> 10u);
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_00355cb0; }
    r0 = (r0 << 22u);
    r0 = (r0 >> 22u);
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (N != V) { goto L_00355cb0; }
    (void)_cfg_sub_f(r0, 0x1du, N, Z, C, V);
    if (Z || (N != V)) { goto L_00355cc4; }
L_00355cb0:;
    r4 = (r4) + (0x1u);
    _cfg_wr8((r6 + 0x21cu), r11);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    _cfg_wr8((r6 + 0x21au), r7);
    if (N != V) { goto L_00355c24; }
L_00355cc4:;
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N == V) { goto L_00355ef0; }
L_00355ccc:;
    r6 = _cfg_rd32((r5 + 0xcu));
    r0 = (r4) + ((r4 << 2u));
    r0 = (r0) + ((r4 << 6u));
    r1 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_add_f(r6, 0x1u, N, Z, C, V);
    r7 = (r9) + ((r0 << 3u));
    if (Z) { r0 = 0x4414u; }
    r11 = (r1) + (0x20u);
    if (Z) { goto L_00355db8; }
    r1 = 0x0u;
    _cfg_wr32((sp + 0x2cu), r1);
    _cfg_wr32((sp + 0x24u), r7);
    r3 = _cfg_rd32((r11 + 0x38u));
    r2 = _cfg_rd32((r11 + 0x3cu));
    r1 = (sp) + (0x30u);
    r0 = _cfg_add_f(r3, r6, N, Z, C, V);
    _cfg_wr32((sp + 0x20u), r0);
    r3 = (r2) + (0x0u) + (C ? 1u : 0u);
    r0 = 0x20u;
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32(sp, r1);
    r2 = _cfg_rd32((sp + 0x20u));
    r0 = _cfg_rd32((r11 + 0x44u));
    r10 = r3;
    r0 = __h18_call_00239c78(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (N) { goto L_00355d84; }
    r0 = _cfg_rd32((sp + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00355d80; }
    r1 = _cfg_rd32((sp + 0x4cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x2cu), r1);
    if (Z) { goto L_00355d80; }
    r0 = _cfg_rd32((sp + 0x24u));
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd32((sp + 0x20u));
    r2 = _cfg_add_f(r0, 0x20u, N, Z, C, V);
    r0 = _cfg_rd32((r11 + 0x44u));
    r3 = (r10) + (0x0u) + (C ? 1u : 0u);
    r0 = __h18_call_00239c78(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (N) { goto L_00355d84; }
L_00355d80:;
    r0 = 0x0u;
L_00355d84:;
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00355d98; }
    r0 = _cfg_rd32((sp + 0x34u));
    _cfg_wr32((sp + 0x50u), r0);
    r0 = 0x0u;
L_00355d98:;
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00355db8; }
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = 0x0u;
    r2 = (r1) & ~(0x1u);
    _cfg_wr16((r7 + r2), r0);
    r1 = _cfg_rd32((sp + 0x50u));
    _cfg_wr32((r5 + 0xcu), r1);
L_00355db8:;
    r1 = (r0) & (0x3fc00u);
    r1 = (r1 >> 10u);
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (!Z) { goto L_00355de0; }
    r0 = (r0 << 22u);
    r0 = (r0 >> 22u);
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (N != V) { goto L_00355de0; }
    (void)_cfg_sub_f(r0, 0x1du, N, Z, C, V);
    if (Z || (N != V)) { goto L_00355ef0; }
L_00355de0:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r3 = 0x20u;
    r10 = (r0) + (0x20u);
    r0 = (sp) + (0x30u);
    r2 = _cfg_rd32((r10 + 0x38u));
    r1 = _cfg_rd32((r10 + 0x3cu));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r2 = _cfg_add_f(r2, r6, N, Z, C, V);
    r1 = (r1) + (0x0u) + (C ? 1u : 0u);
    r0 = _cfg_rd32((r10 + 0x44u));
    r3 = r1;
    r0 = __h18_call_00239c78(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x0u; }
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00355e3c; }
    r0 = _cfg_rd32((sp + 0x30u));
    r11 = _cfg_rd32((sp + 0x40u));
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd32((sp + 0x44u));
    _cfg_wr32((sp + 0x24u), r0);
    r0 = 0x0u;
L_00355e3c:;
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (!N) { goto L_00355ea8; }
    r1 = (r0) & (0x3fc00u);
    r1 = (r1 >> 10u);
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (Z) { r1 = (r0 << 22u); }
    if (Z) { r1 = (r1 >> 22u); }
    if (Z) { (void)_cfg_sub_f(r1, 0x6fu, N, Z, C, V); }
    if (!Z) { goto L_00355ea8; }
    r0 = 0x0u;
    r3 = r0;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = (sp) + (0x30u);
    r1 = (sp) + (0x1cu);
    r0 = r10;
    r0 = __h18_call_00239d2c(r0, r1, r2, r3);
    r1 = (r0) & (0x80000000u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0xe0c04702u; }
    if (N == V) { goto L_00355ea8; }
    r1 = (r0) & (0x3fc00u);
    r1 = (r1 >> 10u);
    (void)_cfg_sub_f(r1, 0x11u, N, Z, C, V);
    if (Z) { r1 = (r0 << 22u); }
    if (Z) { r1 = (r1 >> 22u); }
    if (Z) { (void)_cfg_sub_f(r1, 0x6fu, N, Z, C, V); }
    if (Z) { r0 = 0xc8804470u; }
L_00355ea8:;
    r1 = (r0) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00355ec0; }
    _cfg_wr32((sp + 0x10u), r11);
    r0 = _cfg_rd32((sp + 0x24u));
    _cfg_wr32((sp + 0xcu), r0);
    r0 = 0x0u;
L_00355ec0:;
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { goto L_00355efc; }
    r3 = (sp) + (0xcu);
    r0 = 0x0u;
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    _cfg_wr32((r7 + 0x224u), r1);
    _cfg_wr32((r7 + 0x220u), r2);
    _cfg_wr8((r7 + 0x21cu), r0);
    _cfg_wr8((r7 + 0x21au), r0);
    if (N != V) { goto L_00355ccc; }
L_00355ef0:;
    r0 = _cfg_rd32((sp + 0x60u));
    _cfg_wr32(r0, r4);
    r0 = 0x0u;
L_00355efc:;
    sp = (sp) + (0x6cu);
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

// DECOMP_FUNC(0x003b6c7c, 840)
extern "C" u32 __h18_lift_003b6c7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003b6c7c");
extern "C" u32 __h18_lift_003b6c7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r7 = r0;
    r6 = r2;
    r1 = 0xcau;
    r0 = 0x28u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x4cu);
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0x65u;
    r2 = 0xc2u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x28u;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0x6au;
    r2 = 0xc3u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x28u;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0x6fu;
    r2 = 0xc4u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x28u;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0x74u;
    r2 = 0xc5u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x28u;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0x79u;
    r2 = 0xc6u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x28u;
    r3 = (r0) + (r5);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r7 = (r7) + (0xd000u);
    r7 = (r7) + (0x550u);
    r1 = 0xcbu;
    r0 = _cfg_rd32(r7);
    r7 = (r0 >> 12u);
    r0 = 0x270fu;
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (C && !Z) { r7 = r0; }
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r9 = r0;
    r0 = 0x10624dd3u;
    r11 = 0x7a4c00ffu;
    s[17] = 0x3f800000u;
    s[16] = 0x0u;
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r7)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r8 = (r0 >> 6u); _cfg_logic_f(r8, N, Z);
    r0 = (~(0x7cu));
    r0 = (r8) * (r0);
    r7 = (r7) + ((r0 << 3u));
    if (Z) { goto L_003b6e18; }
    r1 = (sp) + (0x8u);
    r0 = r8;
    r0 = __h18_call_00250aac(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = _cfg_rd16s((r9 + 0xau));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r3 = _cfg_rd16s((r9 + 0x8u));
    r0 = (r0) + (r1);
    r0 = (r0) + (r6);
    r1 = (r2) + (r3);
    r1 = (r1) + (r5);
    s[1] = r0;
    s[0] = r1;
    s[2] = s[16];
    s[4] = s[17];
    r2 = (sp) + (0x8u);
    r1 = r11;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = s[2];
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_003b6e18:;
    r0 = 0x51eb851fu;
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r7)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r9 = (r0 >> 5u);
    r0 = (~(0x18u));
    r10 = (r8) | (r9); _cfg_logic_f(r10, N, Z);
    r0 = (r9) * (r0);
    r7 = (r7) + ((r0 << 2u));
    if (Z) { goto L_003b6ea0; }
    r1 = 0xc9u;
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r8 = r0;
    r1 = (sp) + (0x8u);
    r0 = r9;
    r0 = __h18_call_00250aac(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = _cfg_rd16s((r8 + 0xau));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r3 = _cfg_rd16s((r8 + 0x8u));
    r0 = (r0) + (r1);
    r0 = (r0) + (r6);
    r1 = (r2) + (r3);
    r1 = (r1) + (r5);
    s[1] = r0;
    s[0] = r1;
    s[2] = s[16];
    s[4] = s[17];
    r2 = (sp) + (0x8u);
    r1 = r11;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = s[2];
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_003b6ea0:;
    r0 = 0xcccccccdu;
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r7)); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r8 = (r0 >> 3u);
    r0 = (0x0u) - (r8);
    r0 = (r0) + ((r0 << 2u));
    r9 = (r7) + ((r0 << 1u));
    r0 = (r10) | (r8); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003b6f28; }
    r1 = 0xc8u;
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r1 = (sp) + (0x8u);
    r0 = r8;
    r0 = __h18_call_00250aac(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = _cfg_rd16s((r7 + 0xau));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r3 = _cfg_rd16s((r7 + 0x8u));
    r0 = (r0) + (r1);
    r0 = (r0) + (r6);
    r1 = (r2) + (r3);
    r1 = (r1) + (r5);
    s[1] = r0;
    s[0] = r1;
    s[2] = s[16];
    s[4] = s[17];
    r2 = (sp) + (0x8u);
    r1 = r11;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = s[2];
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
L_003b6f28:;
    r1 = 0xc7u;
    r0 = 0x28u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r7 = r0;
    r1 = (sp) + (0x8u);
    r0 = r9;
    r0 = __h18_call_00250aac(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = _cfg_rd16s((r7 + 0xau));
    r2 = _cfg_rd16s((r4 + 0x8u));
    r3 = _cfg_rd16s((r7 + 0x8u));
    r0 = (r0) + (r1);
    r0 = (r0) + (r6);
    r1 = (r2) + (r3);
    r1 = (r1) + (r5);
    s[1] = r0;
    s[0] = r1;
    s[2] = s[16];
    s[4] = s[17];
    r2 = (sp) + (0x8u);
    r1 = r11;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[3] = s[2];
    r0 = 0x3u;
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    sp = (sp) + (0x4cu);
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

// DECOMP_FUNC(0x003c55ac, 852)
extern "C" u32 __h18_lift_003c55ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c55ac");
extern "C" u32 __h18_lift_003c55ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r1 + 0x5cu));
    r3 = 0x0u;
    sp = (sp) - (0x8u);
    r2 = r3;
    r1 = 0x73u;
    r0 = __h18_call_0025c7c4(r0, r1, r2, r3);
    r1 = 0x435448u;
    r2 = 0x1au;
    _cfg_wr32((r4 + 0x10u), r0);
    r0 = __h18_call_0025c550(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = 0x1u;
    r0 = __h18_call_0025c524(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (0x3c55f8u) + (0x2f4u);
    r0 = __h18_call_00262b40(r0, r1, r2, r3);
    r5 = (r5) + (0x2000u);
    r1 = 0x0u;
    r0 = _cfg_rd32((r5 + 0x2a8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x2acu));
    r1 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x2b0u));
    r1 = 0x2u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r6 = 0x0u;
    r8 = 0x9u;
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r8);
    r2 = _cfg_rd32((r5 + 0x2b4u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = r6;
    r1 = 0x3u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r7 = 0x2u;
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32((r5 + 0x2b8u));
    r3 = 0x0u;
    r1 = 0x4u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x2bcu));
    r1 = 0x5u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x2c0u));
    r1 = 0x6u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x2c4u));
    r1 = 0x7u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x2c8u));
    r1 = 0x8u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r0 = 0x3e7u;
    r3 = 0x0u;
    r1 = 0x9u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = _cfg_rd32((r5 + 0x2ccu));
    r0 = _cfg_rd32((r4 + 0x10u));
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r0 = 0x4u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = _cfg_rd32((r5 + 0x2d0u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = 0x0u;
    r1 = 0xau;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r0 = 0x1fu;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = _cfg_rd32((r5 + 0x2d4u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = 0x0u;
    r1 = 0xbu;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r7);
    r2 = _cfg_rd32((r5 + 0x2d8u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = 0x0u;
    r1 = 0xcu;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r0 = 0x7u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32((r5 + 0x2dcu));
    r3 = 0x0u;
    r1 = 0xdu;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x2e0u));
    r1 = 0xeu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r7);
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32((r5 + 0x2e4u));
    r3 = 0x0u;
    r1 = 0xfu;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r7);
    r2 = _cfg_rd32((r5 + 0x2e8u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = 0x0u;
    r1 = 0x10u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x2ecu));
    r1 = 0x11u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r0 = 0x3u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32((r5 + 0x2f0u));
    r3 = 0x0u;
    r1 = 0x12u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r7);
    r2 = _cfg_rd32((r5 + 0x2f4u));
    r0 = _cfg_rd32((r4 + 0x10u));
    r3 = 0x0u;
    r1 = 0x13u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x2f8u));
    r1 = 0x14u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x2fcu));
    r1 = 0x15u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x300u));
    r1 = 0x16u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x304u));
    r1 = 0x17u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x308u));
    r1 = 0x18u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x10u));
    if (!Z) { r2 = 0x1u; }
    if (Z) { r2 = 0x0u; }
    r0 = __h18_call_0022a594(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x4u), r6);
    _cfg_wr32(sp, r8);
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32((r5 + 0x30cu));
    r3 = 0x0u;
    r1 = 0x19u;
    r0 = __h18_call_0022a53c(r0, r1, r2, r3);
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
