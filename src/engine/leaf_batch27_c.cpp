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

extern "C" u32 __h18_call_00354818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00354818"); // 0x00354818
extern "C" u32 __h18_call_002347b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002347b8"); // 0x002347b8
extern "C" u32 __h18_call_002347ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002347ac"); // 0x002347ac
extern "C" u32 __h18_call_00262ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_00262ac0"); // 0x00262ac0
extern "C" u32 __h18_call_003df2f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003df2f0"); // 0x003df2f0
extern "C" u32 __h18_call_003df708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003df708"); // 0x003df708
extern "C" u32 __h18_call_002c6c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c6c00"); // 0x002c6c00
extern "C" u32 __h18_call_002c5218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5218"); // 0x002c5218
extern "C" u32 __h18_call_0026330c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026330c"); // 0x0026330c
extern "C" u32 __h18_call_002bf030(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf030"); // 0x002bf030
extern "C" u32 __h18_call_00296154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296154"); // 0x00296154
extern "C" u32 __h18_call_00296690(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00296690"); // 0x00296690
extern "C" u32 __h18_call_002b90e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b90e0"); // 0x002b90e0
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002b0824(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b0824"); // 0x002b0824
extern "C" u32 __h18_call_0029da10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029da10"); // 0x0029da10
extern "C" u32 __h18_call_0029df14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029df14"); // 0x0029df14
extern "C" u32 __h18_call_0024be90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0024be90"); // 0x0024be90
extern "C" u32 __h18_call_0029c950(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c950"); // 0x0029c950


extern "C" u32 __h18_call_003b0b84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b0b84"); // 0x003b0b84
extern "C" u32 __h18_call_003b236c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b236c"); // 0x003b236c


extern "C" u32 __h18_call_002a2268(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a2268"); // 0x002a2268
extern "C" u32 __h18_call_002b4ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4ddc"); // 0x002b4ddc
extern "C" u32 __h18_call_002c423c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c423c"); // 0x002c423c


extern "C" u32 __h18_call_0022e4e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022e4e8"); // 0x0022e4e8
extern "C" u32 __h18_call_002883bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002883bc"); // 0x002883bc
extern "C" u32 __h18_call_002a13d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a13d0"); // 0x002a13d0
extern "C" u32 __h18_call_002a1578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a1578"); // 0x002a1578
extern "C" u32 __h18_call_002a308c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a308c"); // 0x002a308c
extern "C" u32 __h18_call_002a3098(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a3098"); // 0x002a3098
extern "C" u32 __h18_call_002b6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6d94"); // 0x002b6d94
extern "C" u32 __h18_call_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e60"); // 0x002b6e60
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_003df7fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003df7fc"); // 0x003df7fc


extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8


extern "C" u32 __h18_call_0022a0ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022a0ac"); // 0x0022a0ac
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc



extern "C" u32 __h18_call_00152434(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00152434"); // 0x00152434
extern "C" u32 __h18_call_0015c5c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015c5c8"); // 0x0015c5c8
extern "C" u32 __h18_call_00206184(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00206184"); // 0x00206184
extern "C" u32 __h18_call_00218384(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00218384"); // 0x00218384
extern "C" u32 __h18_call_0022a0c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022a0c4"); // 0x0022a0c4
extern "C" u32 __h18_call_0022a640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlHelp_func_0022a640"); // 0x0022a640
extern "C" u32 __h18_call_0022add0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022add0"); // 0x0022add0
extern "C" u32 __h18_call_0022b130(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0022b130"); // 0x0022b130
extern "C" u32 __h18_call_0022b1f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0022b1f8"); // 0x0022b1f8
extern "C" u32 __h18_call_0022ccec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0022ccec"); // 0x0022ccec
extern "C" u32 __h18_call_0022e4e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022e4e8"); // 0x0022e4e8
extern "C" u32 __h18_call_002315c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002315c8"); // 0x002315c8
extern "C" u32 __h18_call_00231d4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00231d4c"); // 0x00231d4c
extern "C" u32 __h18_call_002333bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_002333bc"); // 0x002333bc
extern "C" u32 __h18_call_00234278(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234278"); // 0x00234278
extern "C" u32 __h18_call_00234840(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00234840"); // 0x00234840
extern "C" u32 __h18_call_002348a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002348a0"); // 0x002348a0
extern "C" u32 __h18_call_002348e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002348e0"); // 0x002348e0
extern "C" u32 __h18_call_00234d4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00234d4c"); // 0x00234d4c
extern "C" u32 __h18_call_00235df8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00235df8"); // 0x00235df8
extern "C" u32 __h18_call_0023ec3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023ec3c"); // 0x0023ec3c
extern "C" u32 __h18_call_0023fce0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023fce0"); // 0x0023fce0
extern "C" u32 __h18_call_00249acc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00249acc"); // 0x00249acc
extern "C" u32 __h18_call_00249b0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249b0c"); // 0x00249b0c
extern "C" u32 __h18_call_00253634(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00253634"); // 0x00253634
extern "C" u32 __h18_call_0026adcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026adcc"); // 0x0026adcc
extern "C" u32 __h18_call_0027368c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027368c"); // 0x0027368c
extern "C" u32 __h18_call_002736fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002736fc"); // 0x002736fc
extern "C" u32 __h18_call_0027375c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027375c"); // 0x0027375c
extern "C" u32 __h18_call_00273760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00273760"); // 0x00273760
extern "C" u32 __h18_call_0027dc58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dc58"); // 0x0027dc58
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_0027dd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dd20"); // 0x0027dd20
extern "C" u32 __h18_call_0027e964(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e964"); // 0x0027e964
extern "C" u32 __h18_call_0028757c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028757c"); // 0x0028757c
extern "C" u32 __h18_call_00289770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289770"); // 0x00289770
extern "C" u32 __h18_call_00289810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289810"); // 0x00289810
extern "C" u32 __h18_call_00289870(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289870"); // 0x00289870
extern "C" u32 __h18_call_0028a180(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a180"); // 0x0028a180
extern "C" u32 __h18_call_0028c204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c204"); // 0x0028c204
extern "C" u32 __h18_call_0028c214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c214"); // 0x0028c214
extern "C" u32 __h18_call_0028c24c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c24c"); // 0x0028c24c
extern "C" u32 __h18_call_0028c850(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028c850"); // 0x0028c850
extern "C" u32 __h18_call_0028cde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028cde4"); // 0x0028cde4
extern "C" u32 __h18_call_0029066c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029066c"); // 0x0029066c
extern "C" u32 __h18_call_00290c38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00290c38"); // 0x00290c38
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_0029423c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029423c"); // 0x0029423c
extern "C" u32 __h18_call_00294334(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00294334"); // 0x00294334
extern "C" u32 __h18_call_00295284(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295284"); // 0x00295284
extern "C" u32 __h18_call_00295300(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00295300"); // 0x00295300
extern "C" u32 __h18_call_002958a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002958a0"); // 0x002958a0
extern "C" u32 __h18_call_00297688(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00297688"); // 0x00297688
extern "C" u32 __h18_call_002a17d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a17d4"); // 0x002a17d4
extern "C" u32 __h18_call_002a23fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a23fc"); // 0x002a23fc
extern "C" u32 __h18_call_002a2414(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a2414"); // 0x002a2414
extern "C" u32 __h18_call_002a4828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a4828"); // 0x002a4828
extern "C" u32 __h18_call_002a6214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a6214"); // 0x002a6214
extern "C" u32 __h18_call_002a7094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a7094"); // 0x002a7094
extern "C" u32 __h18_call_002a71c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a71c0"); // 0x002a71c0
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002ac5d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ac5d8"); // 0x002ac5d8
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002b087c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b087c"); // 0x002b087c
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_002b5124(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5124"); // 0x002b5124
extern "C" u32 __h18_call_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148"); // 0x002b5148
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6d94"); // 0x002b6d94
extern "C" u32 __h18_call_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b6e60"); // 0x002b6e60
extern "C" u32 __h18_call_002b6e78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e78"); // 0x002b6e78
extern "C" u32 __h18_call_002b8b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002b8b44"); // 0x002b8b44
extern "C" u32 __h18_call_002bad80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bad80"); // 0x002bad80
extern "C" u32 __h18_call_002bb218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb218"); // 0x002bb218
extern "C" u32 __h18_call_002bb270(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb270"); // 0x002bb270
extern "C" u32 __h18_call_002bb2f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb2f0"); // 0x002bb2f0
extern "C" u32 __h18_call_002bd630(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd630"); // 0x002bd630
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3b00"); // 0x002c3b00
extern "C" u32 __h18_call_002c423c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c423c"); // 0x002c423c
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c5b04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdTMTexTable_func_002c5b04"); // 0x002c5b04
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_002cffac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002cffac"); // 0x002cffac
extern "C" u32 __h18_call_002cfff8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002cfff8"); // 0x002cfff8
extern "C" u32 __h18_call_002eea2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002eea2c"); // 0x002eea2c
extern "C" u32 __h18_call_0033854c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033854c"); // 0x0033854c
extern "C" u32 __h18_call_00339404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00339404"); // 0x00339404
extern "C" u32 __h18_call_00339444(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00339444"); // 0x00339444
extern "C" u32 __h18_call_00379dec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379dec"); // 0x00379dec
extern "C" u32 __h18_call_00379f0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00379f0c"); // 0x00379f0c
extern "C" u32 __h18_call_0037b350(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b350"); // 0x0037b350
extern "C" u32 __h18_call_0037b7d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037b7d4"); // 0x0037b7d4
extern "C" u32 __h18_call_0037bc74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bc74"); // 0x0037bc74
extern "C" u32 __h18_call_0037bf28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037bf28"); // 0x0037bf28
extern "C" u32 __h18_call_0037c200(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037c200"); // 0x0037c200
extern "C" u32 __h18_call_0037c2d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037c2d4"); // 0x0037c2d4
extern "C" u32 __h18_call_0037c2f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037c2f4"); // 0x0037c2f4
extern "C" u32 __h18_call_0037c3c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037c3c0"); // 0x0037c3c0
extern "C" u32 __h18_call_0037c46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037c46c"); // 0x0037c46c
extern "C" u32 __h18_call_0037e26c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037e26c"); // 0x0037e26c
extern "C" u32 __h18_call_0037f770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037f770"); // 0x0037f770
extern "C" u32 __h18_call_0037fd94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0037fd94"); // 0x0037fd94
extern "C" u32 __h18_call_00380234(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00380234"); // 0x00380234
extern "C" u32 __h18_call_00380420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00380420"); // 0x00380420
extern "C" u32 __h18_call_00380438(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00380438"); // 0x00380438
extern "C" u32 __h18_call_003804a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003804a8"); // 0x003804a8
extern "C" u32 __h18_call_00389378(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00389378"); // 0x00389378
extern "C" u32 __h18_call_003897ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003897ac"); // 0x003897ac
extern "C" u32 __h18_call_003932fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003932fc"); // 0x003932fc
extern "C" u32 __h18_call_00396178(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00396178"); // 0x00396178
extern "C" u32 __h18_call_0039741c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039741c"); // 0x0039741c
extern "C" u32 __h18_call_003a6e68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a6e68"); // 0x003a6e68
extern "C" u32 __h18_call_003a8ee8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a8ee8"); // 0x003a8ee8
extern "C" u32 __h18_call_003af3fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003af3fc"); // 0x003af3fc
extern "C" u32 __h18_call_003c0d08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c0d08"); // 0x003c0d08
extern "C" u32 __h18_call_003db2ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003db2ec"); // 0x003db2ec
extern "C" u32 __h18_call_003db814(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003db814"); // 0x003db814
extern "C" u32 __h18_call_003eb294(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003eb294"); // 0x003eb294
extern "C" u32 __h18_call_003fabcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003fabcc"); // 0x003fabcc


extern "C" u32 engine_func_001a9e24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001a9e24
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360


extern "C" u32 camp_func_00225134(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00225134
extern "C" u32 camp_func_002d01ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002d01ec
extern "C" u32 func_0037e16c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037e16c
extern "C" u32 script_vm_func_002a6fa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a6fa0
extern "C" u32 script_vm_func_002a704c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a704c


extern "C" void AsdMemory_func_00262ac0();
extern "C" void AsdTMTexTable_func_002c5b04();
extern "C" void Tbb_GetDefaultTable18Payload();
extern "C" void Tbb_GetGlobalSubTable();
extern "C" void Tbb_GetPayloadData();
extern "C" void Tbb_GetRowCount();
extern "C" void battle_func_00249b0c();
extern "C" void battle_func_002ae3f0();
extern "C" void battle_func_002b087c();
extern "C" void battle_func_002b6d94();
extern "C" void battle_func_002b6e60();
extern "C" void battle_func_002b8b44();
extern "C" void battle_func_002c45b8();
extern "C" void btlHelp_func_0022a640();
extern "C" void camp_func_00111968();
extern "C" void camp_func_00152434();
extern "C" void camp_func_00218384();
extern "C" void camp_func_0022a0ac();
extern "C" void camp_func_0022a0c4();
extern "C" void camp_func_0022add0();
extern "C" void camp_func_0022e4e8();
extern "C" void camp_func_002315c8();
extern "C" void camp_func_00234840();
extern "C" void camp_func_002348a0();
extern "C" void camp_func_002348e0();
extern "C" void camp_func_00249acc();
extern "C" void camp_func_0024be90();
extern "C" void camp_func_00253634();
extern "C" void camp_func_0026adcc();
extern "C" void camp_func_002883bc();
extern "C" void camp_func_0028a180();
extern "C" void camp_func_0028c204();
extern "C" void camp_func_0028c214();
extern "C" void camp_func_0028c24c();
extern "C" void camp_func_0028c850();
extern "C" void camp_func_0028cde4();
extern "C" void camp_func_00290c38();
extern "C" void camp_func_00297688();
extern "C" void camp_func_0029da10();
extern "C" void camp_func_0029df14();
extern "C" void camp_func_002a6214();
extern "C" void camp_func_002a8a08();
extern "C" void camp_func_002b0824();
extern "C" void camp_func_002b4854();
extern "C" void camp_func_002b9364();
extern "C" void camp_func_002bf030();
extern "C" void camp_func_002bf6d0();
extern "C" void camp_func_002c0e34();
extern "C" void camp_func_002eea2c();
extern "C" void camp_func_00389378();
extern "C" void camp_func_003897ac();
extern "C" void engine_func_0022b130();
extern "C" void engine_func_00234278();
extern "C" void engine_func_002347ac();
extern "C" void engine_func_002347b8();
extern "C" void engine_func_0023fce0();
extern "C" void engine_func_0027e964();
extern "C" void engine_func_0028757c();
extern "C" void engine_func_00294334();
extern "C" void engine_func_002a13d0();
extern "C" void engine_func_002a1578();
extern "C" void engine_func_002a17d4();
extern "C" void engine_func_002a2414();
extern "C" void engine_func_002a308c();
extern "C" void engine_func_002a4828();
extern "C" void engine_func_002a71c0();
extern "C" u32 engine_func_002b5124(void*, void*);
extern "C" void engine_func_002b5148();
extern "C" void engine_func_002bad80();
extern "C" void engine_func_002bb218();
extern "C" void engine_func_002bb270();
extern "C" void engine_func_002bb2f0();
extern "C" void engine_func_002bd630();
extern "C" void engine_func_002c0bcc();
extern "C" void engine_func_002c0c04();
extern "C" void engine_func_002c3a24();
extern "C" void engine_func_002c3aa8();
extern "C" void engine_func_002c4b30();
extern "C" void engine_func_002c583c();
extern "C" void engine_func_00354818();
extern "C" void engine_func_0037e26c();
extern "C" void engine_func_0037fd94();
extern "C" void engine_func_00380438();
extern "C" void engine_func_003df2f0();
extern "C" void engine_func_003df708();
extern "C" void engine_func_003eb294();
extern "C" void func_0015c5c8();
extern "C" void func_00206184();
extern "C" void func_0022ccec();
extern "C" void func_00231d4c();
extern "C" void func_00235df8();
extern "C" void func_002a23fc();
extern "C" void func_002a7094();
extern "C" void func_002ac5d8();
extern "C" void func_002b4ddc();
extern "C" void func_002c423c();
extern "C" void func_002cffac();
extern "C" void func_002cfff8();
extern "C" void func_00379dec();
extern "C" void func_00379f0c();
extern "C" void func_0037b350();
extern "C" void func_0037b7d4();
extern "C" void func_0037bc74();
extern "C" void func_0037bf28();
extern "C" void func_0037c200();
extern "C" void func_0037c2d4();
extern "C" void func_0037c2f4();
extern "C" void func_0037c3c0();
extern "C" void func_0037c46c();
extern "C" void func_0037f770();
extern "C" void func_00380234();
extern "C" void func_00380420();
extern "C" void func_003804a8();
extern "C" void func_003932fc();
extern "C" void func_00396178();
extern "C" void func_0039741c();
extern "C" void func_003a6e68();
extern "C" void func_003a8ee8();
extern "C" void func_003b0b84();
extern "C" void func_003b236c();
extern "C" void func_003df7fc();
extern "C" void func_003fabcc();
extern "C" void script_vm_func_0022b1f8();
extern "C" void script_vm_func_00234d4c();
extern "C" void script_vm_func_0023ec3c();
extern "C" void script_vm_func_0027368c();
extern "C" void script_vm_func_002736fc();
extern "C" void script_vm_func_0027375c();
extern "C" void script_vm_func_00273760();
extern "C" void script_vm_func_00289770();
extern "C" void script_vm_func_00289810();
extern "C" void script_vm_func_00289870();
extern "C" void script_vm_func_0029066c();
extern "C" void script_vm_func_002958a0();
extern "C" void script_vm_func_00296154();
extern "C" void script_vm_func_00296690();
extern "C" void script_vm_func_0029c950();
extern "C" void script_vm_func_002a3098();
extern "C" void script_vm_func_002b66ec();
extern "C" void script_vm_func_002b6e78();
extern "C" void script_vm_func_002b90e0();
extern "C" void script_vm_func_002c0ba8();
extern "C" void script_vm_func_002c6c00();
extern "C" void ui_func_0026330c();
extern "C" void ui_func_0027dc58();
extern "C" void ui_func_0027dca0();
extern "C" void ui_func_0027dd20();
extern "C" void ui_func_00293c98();
extern "C" void ui_func_0029423c();
extern "C" void ui_func_00295284();
extern "C" void ui_func_00295300();
extern "C" void ui_func_002a2268();
extern "C" void ui_func_002c0ac8();
extern "C" void ui_func_002c0c5c();
extern "C" void ui_func_002c3b00();
extern "C" void ui_func_002c5218();
extern "C" u64 ui_func_002c615c(u32 numerator, u32 denominator);
extern "C" void ui_func_0033854c();
extern "C" void ui_func_00339404();
extern "C" void ui_func_00339444();
extern "C" void ui_func_003af3fc();
extern "C" void ui_func_003c0d08();
extern "C" void ui_func_003db2ec();
extern "C" void ui_func_003db814();
extern "C" void unite_func_002333bc();

// DECOMP_FUNC(0x0037e940, 24)
extern "C" u32 func_0037e940(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0037e16c(a0, a1, a2, a3);
    *reinterpret_cast<u32*>(t0) = static_cast<u32>(0x421a48u);
    return t0;
}

// DECOMP_FUNC(0x0037f398, 232)
extern "C" u32 __h18_lift_0037f398(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037f398");
extern "C" u32 __h18_lift_0037f398(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x421a5cu;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r7 = r0;
    r0 = (r1) + (0x30u);
    _cfg_wr32((r7 + 0x44u), r0);
    _cfg_wr32(r7, r1);
    r0 = _cfg_rd8((r7 + 0x50u));
    r5 = r7;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f468; }
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x52u), r0);
    r0 = _cfg_rd32((r5 + 0xd0u));
    r8 = 0x0u;
    r4 = r8;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0037f410; }
L_0037f3dc:;
    r0 = (r4) + ((r4 << 2u));
    r1 = (r0) + ((r4 << 3u));
    r6 = (r5) + ((r1 << 6u));
    r1 = _cfg_rd32((r6 + 0xd8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f400; }
    r0 = _cfg_rd32((r5 + 0x64u));
    r0 = __h18_call_002a2268(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0xd8u), r8);
L_0037f400:;
    r0 = _cfg_rd32((r5 + 0xd0u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_0037f3dc; }
L_0037f410:;
    r0 = _cfg_rd32((r5 + 0xd0u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0037f454; }
L_0037f420:;
    r0 = (r4) + ((r4 << 2u));
    r0 = (r0) + ((r4 << 3u));
    r0 = (r5) + ((r0 << 6u));
    r6 = (r0) + (0xd8u);
    r0 = _cfg_rd32((r0 + 0x108u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037f444; }
    r0 = __h18_call_002b4ddc(r0, r1, r2, r3);
    _cfg_wr32((r6 + 0x30u), r8);
L_0037f444:;
    r0 = _cfg_rd32((r5 + 0xd0u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_0037f420; }
L_0037f454:;
    _cfg_wr32((r5 + 0x64u), r8);
    _cfg_wr8((r5 + 0xcu), r8);
    r0 = r5;
    _cfg_wr8((r5 + 0x50u), r8);
    r0 = __h18_call_002c423c(r0, r1, r2, r3);
L_0037f468:;
    r0 = 0x421a24u;
    _cfg_wr32(r7, r0);
    r0 = r7;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037fbb8, 156)
extern "C" u32 __h18_lift_0037fbb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037fbb8");
extern "C" u32 __h18_lift_0037fbb8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x421aa8u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r5 = r0;
    r0 = (r1) + (0x34u);
    _cfg_wr32((r5 + 0x44u), r0);
    r2 = (r1) + (0x48u);
    _cfg_wr32(r5, r1);
    r0 = 0x1u;
    _cfg_wr32((r5 + 0x50u), r2);
    _cfg_wr8((r5 + 0xfu), r0);
    r0 = r5;
    r0 = __h18_call_0037f770(r0, r1, r2, r3);
    r0 = _cfg_rd8((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037fc08; }
    r0 = __h18_call_002a2414(r0, r1, r2, r3);
    r1 = (r5) + (0x44u);
    r0 = __h18_call_002a23fc(r0, r1, r2, r3);
    r1 = 0x0u;
    _cfg_wr8((r5 + 0xcu), r1);
L_0037fc08:;
    r4 = 0x0u;
L_0037fc0c:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x130u);
    r0 = __h18_call_0037b350(r0, r1, r2, r3);
    r0 = (r5) + ((r4 << 4u));
    r0 = (r0) + (0xf0u);
    r0 = __h18_call_0037bf28(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (!C) { goto L_0037fc0c; }
    r0 = r5;
    r0 = __h18_call_002c423c(r0, r1, r2, r3);
    r0 = 0x421a24u;
    _cfg_wr32(r5, r0);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0037fce8, 136)
extern "C" u32 __h18_lift_0037fce8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037fce8");
extern "C" u32 __h18_lift_0037fce8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r7 = r2;
    r8 = r3;
    r0 = __h18_call_002bb2f0(r0, r1, r2, r3);
    r0 = __h18_call_0037e26c(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_0037fd4c; }
    r0 = 0x1u;
    _cfg_wr8((r4 + 0xc7u), r0);
    r0 = __h18_call_002bb270(r0, r1, r2, r3);
    r3 = 0x2ac550u;
    r2 = r6;
    r1 = r5;
    _cfg_wr32(sp, r4);
    r0 = __h18_call_0015c5c8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0037fd50; }
    _cfg_wr32((r4 + 0x134u), r0);
    r2 = r8;
    r1 = r7;
    r0 = r4;
    r0 = __h18_call_00380234(r0, r1, r2, r3);
    r0 = r4;
L_0037fd4c:;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    r6 = _cfg_rd32(sp + 12u);
    r7 = _cfg_rd32(sp + 16u);
    r8 = _cfg_rd32(sp + 20u);
    r9 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0037fd50:;
    /* nop */
    r0 = __h18_call_002bb2f0(r0, r1, r2, r3);
    r1 = r4;
    /* nop */
    r0 = __h18_call_002ac5d8(r0, r1, r2, r3);
    r0 = 0x0u;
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

// DECOMP_FUNC(0x0037ffec, 144)
extern "C" u32 __h18_lift_0037ffec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0037ffec");
extern "C" u32 __h18_lift_0037ffec(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr32((r0 + 0x120u), r2);
    r6 = r1;
    r5 = r3;
    r0 = (r0) + (0xacu);
    r0 = __h18_call_00380420(r0, r1, r2, r3);
    r0 = 0x414698u;
    s[0] = _cfg_rd32(r0);
    r0 = (r4) + (0x90u);
    r0 = __h18_call_00379dec(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0xf8u), r0);
    r0 = _cfg_rd32((r4 + 0x134u));
    r2 = r5;
    r1 = r6;
    r0 = __h18_call_0037c200(r0, r1, r2, r3);
    r2 = r5;
    r1 = r6;
    r0 = r4;
    r0 = __h18_call_0037fd94(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x124u));
    r0 = _cfg_rd32((r4 + 0x134u));
    r0 = __h18_call_0037c2d4(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x125u));
    r0 = _cfg_rd32((r4 + 0x134u));
    r0 = __h18_call_0037c2f4(r0, r1, r2, r3);
    r1 = _cfg_rd8((r4 + 0x129u));
    r0 = _cfg_rd32((r4 + 0x134u));
    r0 = __h18_call_0037c3c0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x134u));
    r0 = __h18_call_0037c46c(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0xc6u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038069c, 264)
extern "C" u32 __h18_lift_0038069c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038069c");
extern "C" u32 __h18_lift_0038069c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (Z) { goto L_0038079c; }
    r1 = _cfg_rd32(r5);
    r0 = (r4) + (0x1d8u);
    r0 = __h18_call_0037b7d4(r0, r1, r2, r3);
    r2 = (r4) + (0x1b4u);
    r1 = (r4) + (0x1d8u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    }
    r2 = (r4) + (0x1bcu);
    r1 = 0x380894u;
    r3 = (r4) + (0x1ccu);
    r8 = (r4) + (0x400u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r4);
    }
    r8 = (r8) + (0x3cu);
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x1c4u), r1);
    r1 = _cfg_rd32(r5);
    _cfg_wr32((r4 + 0x1c8u), r1);
    r2 = _cfg_rd32((r5 + 0x8u));
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = _cfg_rd32(r7);
    _cfg_wr32((r4 + 0x1d4u), r1);
    { u32 _b = r7;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r5 = _cfg_rd32(_b + 12u);
    r12 = _cfg_rd32(_b + 16u);
    }
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r5);
    _cfg_wr32(_b + 16u, r12);
    }
    _cfg_wr8((r4 + 0x45cu), r0);
    r0 = r6;
    r0 = __h18_call_00379f0c(r0, r1, r2, r3);
    r0 = __h18_call_002bb218(r0, r1, r2, r3);
    r6 = r0;
    r1 = 0x7u;
    r0 = __h18_call_002b5148(r0, r1, r2, r3);
    r1 = _cfg_rd32((r6 + 0x184u));
    r2 = (r4) + (0x198u);
    r5 = r0;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x3bu;
    _cfg_wr8((r0 + 0x4u), r1);
    _cfg_wr32((r0 + 0x18u), r2);
    r0 = __h18_call_002bd630(r0, r1, r2, r3);
    r0 = (r0) + (0x1c4u);
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x458u));
    r2 = (r4) + (0x400u);
    r2 = (r2) + (0x58u);
    r1 = (r0) + (0x1u);
    r0 = r5;
    r5 = (r5) + (0x10u);
    _cfg_wr32((r4 + 0x458u), r1);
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
L_0038079c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00380a74, 48)
extern "C" u32 __h18_lift_00380a74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00380a74");
extern "C" u32 __h18_lift_00380a74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x421b68u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    _cfg_wr32(r0, r1);
    r0 = (r0 + 0x1d8u);
    r0 = __h18_call_0037bc74(r0, r1, r2, r3);
    r0 = (r0) - (0x40u);
    r0 = __h18_call_00235df8(r0, r1, r2, r3);
    r1 = 0x421a24u;
    _cfg_wr32((r0 - 0xa4u), r1);
    r0 = (r0 - 0xa4u);
    r0 = (r0) - (0xf4u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00380ae8, 100)
extern "C" u32 __h18_lift_00380ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00380ae8");
extern "C" u32 __h18_lift_00380ae8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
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
    r6 = (r0) + (0x4u);
    r5 = r1;
    r0 = r6;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r7 = r5;
    r5 = (r4) + (0x4u);
    r9 = 0x380aa4u;
    r8 = 0x0u;
    r0 = r5;
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r3 = r8;
    r2 = r9;
    r1 = r7;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_00380438(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = r6;
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x00380b4c, 64)
extern "C" u32 __h18_lift_00380b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00380b4c");
extern "C" u32 __h18_lift_00380b4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x421ba4u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r2 = 0x0u;
    _cfg_wr32(r0, r1);
    r1 = (r0) + (0x4u);
    _cfg_wr32((r0 + 0x4u), r2);
    r3 = (~(0x0u));
    { u32 _a = (r1 + 0x4u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r0 = (r0) + (0x10u);
    r0 = __h18_call_003804a8(r0, r1, r2, r3);
    r4 = (r0) - (0x10u);
    r0 = (r0) - (0xcu);
    r0 = __h18_call_002c3b00(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003854d8, 384)
extern "C" u32 __h18_lift_003854d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003854d8");
extern "C" u32 __h18_lift_003854d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x405808u;
    r3 = 0x0u;
    sp -= 12u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    r2 = r3;
L_003854e8:;
    r12 = (r0) + ((r3 << 3u));
    { u32 _a = (r1 + 0x8u); r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r12 = (r12) + (0x400u);
    r12 = (r12) + (0x1c8u);
    r3 = (r3) + (0x1u);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = (r1) + (0x8u);
    r6 = (r0) + ((r3 << 3u));
    { u32 _b = r4;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r6 = (r6) + (0x400u);
    r6 = (r6) + (0x1c8u);
    r2 = (r2) + (0x2u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r12);
    }
    (void)_cfg_sub_f(r2, 0x12u, N, Z, C, V);
    r3 = (r3) + (0x1u);
    if (N != V) { goto L_003854e8; }
    r3 = (r1) + (0x10u);
    r4 = (r0) + (0x5d0u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = (r0) + (0x500u);
    r2 = (r2) + (0xf0u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x18u);
    r4 = (r0) + (0x400u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x1d8u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x20u);
    r4 = (r0) + (0x5e0u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x28u);
    r4 = (r0) + (0x400u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x1e8u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x30u);
    r4 = (r0) + (0x400u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x1f8u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    { u32 _a = (r1 + 0x38u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r1) + (0x40u);
    r2 = (r0) + (0x600u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r0) + (0x400u);
    r4 = (r4) + (0x208u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x48u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x50u);
    r4 = (r0) + (0x610u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x58u);
    r4 = (r0) + (0x400u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x218u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x60u);
    r4 = (r2) + (0x20u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x68u);
    r4 = (r2) + (0x28u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x70u);
    r4 = (r2) + (0x30u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x78u);
    r4 = (r2) + (0x40u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x80u);
    r4 = (r2) + (0x48u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + (0x88u);
    r2 = (r2) + (0x38u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r12 = 0x1u;
    { u32 _b = r1;
    r3 = _cfg_rd32(_b + 0u);
    r4 = _cfg_rd32(_b + 4u);
    }
    r1 = 0x0u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32((r0 + 0x4u), r12);
    r0 = (r0 + 0x4u);
    _cfg_wr32((r0 + 0x4u), r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00385e68, 116)
extern "C" u32 __h18_lift_00385e68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00385e68");
extern "C" u32 __h18_lift_00385e68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x94u);
    r7 = r0;
    r4 = r1;
    r5 = r2;
    r6 = r3;
    r1 = 0x80u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r3 = (sp) + (0x10u);
    r2 = r4;
    r1 = 0x20u;
    r0 = r7;
    r0 = __h18_call_002a71c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00385ed0; }
    r0 = 0x0u;
    r1 = 0x4u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0x433130u;
    r3 = r5;
    r2 = r6;
    r1 = (sp) + (0x10u);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00234d4c(r0, r1, r2, r3);
L_00385ed0:;
    sp = (sp) + (0x94u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00386144, 64)
extern "C" u32 script_vm_func_00386144(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x432fc8u));
    u32 t1 = script_vm_func_002a704c(t0, a1, a2, a3);
    if (t1 == 0x0u) return t1;
    u32 t2 = script_vm_func_002a6fa0(a0, 0x1du, a1, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x00387c18, 116)
extern "C" u32 __h18_lift_00387c18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00387c18");
extern "C" u32 __h18_lift_00387c18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x94u);
    r5 = r0;
    r4 = r1;
    r6 = r2;
    r7 = 0xcu;
    r1 = 0x80u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r3 = (sp) + (0x10u);
    r2 = r4;
    r1 = r7;
    r0 = r5;
    r0 = __h18_call_002a71c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00387c80; }
    r3 = (r0) + (0x8u);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0x433130u;
    r2 = 0x80u;
    r1 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32(r0);
    r2 = r6;
    r1 = (sp) + (0x10u);
    r0 = __h18_call_002a4828(r0, r1, r2, r3);
L_00387c80:;
    sp = (sp) + (0x94u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00387c8c, 116)
extern "C" u32 __h18_lift_00387c8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00387c8c");
extern "C" u32 __h18_lift_00387c8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x94u);
    r7 = r0;
    r4 = r1;
    r5 = r2;
    r6 = r3;
    r1 = 0x80u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r3 = (sp) + (0x10u);
    r2 = r4;
    r1 = 0x1eu;
    r0 = r7;
    r0 = __h18_call_002a71c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00387cf4; }
    r0 = 0x0u;
    r1 = 0x4u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0x433130u;
    r3 = r5;
    r2 = r6;
    r1 = (sp) + (0x10u);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00234d4c(r0, r1, r2, r3);
L_00387cf4:;
    sp = (sp) + (0x94u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00387d00, 100)
extern "C" u32 __h18_lift_00387d00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00387d00");
extern "C" u32 __h18_lift_00387d00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x8u);
    r1 = 0x0u;
    _cfg_wr32((r0 + 0x344u), r1);
    _cfg_wr32((r0 + 0x310u), r1);
    r2 = 0x433130u;
    _cfg_wr32((r0 + 0x314u), r1);
    _cfg_wr32((r0 + 0x350u), r1);
    _cfg_wr32((r0 + 0x448u), r1);
    _cfg_wr32((r0 + 0x44cu), r1);
    r2 = _cfg_rd32(r2);
    r3 = 0x1u;
    r4 = (r0) + (0x31cu);
    r2 = (r2) + (0x4400u);
    r2 = (r2) + (0x10cu);
    _cfg_wr8(r2, r3);
    _cfg_wr8((r0 + 0x31cu), r3);
    _cfg_wr32((r0 + 0x328u), r1);
    r0 = sp;
    r0 = __h18_call_002bad80(r0, r1, r2, r3);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00388264, 116)
extern "C" u32 __h18_lift_00388264(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00388264");
extern "C" u32 __h18_lift_00388264(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x94u);
    r7 = r0;
    r4 = r1;
    r5 = r2;
    r6 = r3;
    r1 = 0x80u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r3 = (sp) + (0x10u);
    r2 = r4;
    r1 = 0x1du;
    r0 = r7;
    r0 = __h18_call_002a71c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003882cc; }
    r0 = 0x0u;
    r1 = 0x4u;
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0x433130u;
    r3 = r5;
    r2 = r6;
    r1 = (sp) + (0x10u);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00234d4c(r0, r1, r2, r3);
L_003882cc:;
    sp = (sp) + (0x94u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003882d8, 116)
extern "C" u32 __h18_lift_003882d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003882d8");
extern "C" u32 __h18_lift_003882d8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x94u);
    r7 = r0;
    r4 = r1;
    r5 = r2;
    r6 = r3;
    r1 = 0x80u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r3 = (sp) + (0x10u);
    r2 = r4;
    r1 = 0x8u;
    r0 = r7;
    r0 = __h18_call_002a71c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00388340; }
    r2 = 0x0u;
    r1 = 0x80u;
    r0 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = r5;
    r0 = 0x433130u;
    r2 = r6;
    r1 = (sp) + (0x10u);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00234d4c(r0, r1, r2, r3);
L_00388340:;
    sp = (sp) + (0x94u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038834c, 116)
extern "C" u32 __h18_lift_0038834c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0038834c");
extern "C" u32 __h18_lift_0038834c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x94u);
    r7 = r0;
    r4 = r1;
    r5 = r2;
    r6 = r3;
    r1 = 0x80u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r3 = (sp) + (0x10u);
    r2 = r4;
    r1 = 0x7u;
    r0 = r7;
    r0 = __h18_call_002a71c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003883b4; }
    r2 = 0x0u;
    r1 = 0x80u;
    r0 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r3 = r5;
    r0 = 0x433130u;
    r2 = r6;
    r1 = (sp) + (0x10u);
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00234d4c(r0, r1, r2, r3);
L_003883b4:;
    sp = (sp) + (0x94u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038914c, 328)
extern "C" u32 __h18_lift_0038914c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038914c");
extern "C" u32 __h18_lift_0038914c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[928];
    _cfg_zero_sp(sp_buf, 928u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 928));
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
    r5 = r1;
    sp = (sp) - (0x31cu);
    r1 = 0x0u;
    r0 = __h18_call_002a13d0(r0, r1, r2, r3);
    r4 = r0;
    r6 = 0x0u;
    r0 = 0x20u;
    _cfg_wr32((sp + 0x308u), r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
    r3 = (sp) + (0x8u);
    r2 = (sp) + (0x308u);
    r1 = (r5) + (0x8u);
    r0 = (sp) + (0x310u);
    r0 = __h18_call_003df7fc(r0, r1, r2, r3);
    r2 = (sp) + (0x310u);
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    { u32 _a = (r4 + 0x4u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003891fc; }
    r0 = 0x64u;
    _cfg_wr8(r4, r0);
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r1 = 0xc9413915u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_003891d0; }
    r0 = 0x0u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
L_003891c8:;
    sp = (sp) + (0x31cu);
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
L_003891d0:;
    r0 = 0x432fc8u;
    r1 = 0x6au;
    r0 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r0 + 0x754u));
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { r0 = 0x96u; }
    if (!Z) { r0 = 0x32u; }
    _cfg_wr32((r4 + 0x10u), r0);
    _cfg_wr8(r4, r1);
    sp = (sp) + (0x31cu);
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
L_003891fc:;
    _cfg_wr32((r5 + 0x310u), r6);
    _cfg_wr32((r5 + 0x314u), r6);
    r0 = _cfg_rd32((sp + 0x308u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r7 = (sp) + (0x8u); }
    if (Z || (N != V)) { goto L_003891c8; }
L_00389218:;
    r0 = (r4) + ((r4 << 1u));
    r0 = (r7) + ((r0 << 3u));
    r6 = r0;
    r0 = __h18_call_002a3098(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00389274; }
    r0 = _cfg_rd32((r5 + 0x310u));
    r1 = (r0) + (0x1u);
    _cfg_wr32((r5 + 0x310u), r1);
    r0 = (r0) + ((r0 << 1u));
    { u32 _b = r6;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = (r5) + ((r0 << 3u));
    r0 = (r0) + (0x10u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    _cfg_wr32(_b + 16u, s[4]);
    _cfg_wr32(_b + 20u, s[5]);
    }
    r0 = r6;
    r0 = __h18_call_002a308c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00389274; }
    r0 = _cfg_rd32((r5 + 0x314u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r5 + 0x314u), r0);
L_00389274:;
    r0 = _cfg_rd32((sp + 0x308u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (N != V) { goto L_00389218; }
    sp = (sp) + (0x31cu);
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

// DECOMP_FUNC(0x00389738, 116)
extern "C" u32 __h18_lift_00389738(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00389738");
extern "C" u32 __h18_lift_00389738(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x94u);
    r5 = r0;
    r4 = r1;
    r6 = r2;
    r7 = 0x10u;
    r1 = 0x80u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r3 = (sp) + (0x10u);
    r2 = r4;
    r1 = r7;
    r0 = r5;
    r0 = __h18_call_002a71c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003897a0; }
    r3 = (r0) + (0x8u);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0x433130u;
    r2 = 0x80u;
    r1 = 0x1u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32(r0);
    r2 = r6;
    r1 = (sp) + (0x10u);
    r0 = __h18_call_002a4828(r0, r1, r2, r3);
L_003897a0:;
    sp = (sp) + (0x94u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038992c, 136)
extern "C" u32 __h18_lift_0038992c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0038992c");
extern "C" u32 __h18_lift_0038992c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = ((r1) & 0xFFFFu);
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    r4 = _cfg_rd16s((r0 + 0x88u));
    r0 = __h18_call_002958a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00389964; }
    r0 = 0x432fc8u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002a17d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00389978; }
    goto L_003899a8;
L_00389964:;
    /* nop */
    r0 = __h18_call_002b8b44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00389980; }
L_00389978:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00389980:;
    r0 = r5;
    r1 = 0x16u;
    r2 = (r4) + (0x1u);
    r0 = __h18_call_002a7094(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003899a8; }
    r0 = _cfg_rd8((r0 + 0xdu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00389978; }
L_003899a8:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00389dd8, 124)
extern "C" u32 __h18_lift_00389dd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00389dd8");
extern "C" u32 __h18_lift_00389dd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x90u);
    r6 = r0;
    r4 = r1;
    r5 = r2;
    r7 = r3;
    r8 = 0xcu;
    r1 = 0x80u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r3 = (sp) + (0x10u);
    r2 = r4;
    r1 = r8;
    r0 = r6;
    r0 = __h18_call_002a71c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00389e48; }
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0x433130u;
    r1 = 0x80u;
    r2 = 0x0u;
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r1);
    r0 = _cfg_rd32(r0);
    r3 = r5;
    r2 = r7;
    r1 = (sp) + (0x10u);
    r0 = __h18_call_00234d4c(r0, r1, r2, r3);
L_00389e48:;
    sp = (sp) + (0x90u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038a0e8, 124)
extern "C" u32 __h18_lift_0038a0e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038a0e8");
extern "C" u32 __h18_lift_0038a0e8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x90u);
    r6 = r0;
    r4 = r1;
    r5 = r2;
    r7 = r3;
    r8 = 0x10u;
    r1 = 0x80u;
    r0 = (sp) + (0x10u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r3 = (sp) + (0x10u);
    r2 = r4;
    r1 = r8;
    r0 = r6;
    r0 = __h18_call_002a71c0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038a158; }
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0x433130u;
    r1 = 0x80u;
    r2 = 0x0u;
    _cfg_wr32(sp, r2);
    _cfg_wr32((sp + 0x4u), r1);
    r0 = _cfg_rd32(r0);
    r3 = r5;
    r2 = r7;
    r1 = (sp) + (0x10u);
    r0 = __h18_call_00234d4c(r0, r1, r2, r3);
L_0038a158:;
    sp = (sp) + (0x90u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0038b040, 364)
extern "C" u32 __h18_lift_0038b040(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0038b040");
extern "C" u32 __h18_lift_0038b040(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x48u);
    r0 = 0x432fc8u;
    r8 = _cfg_rd32(r0);
    r0 = (sp) + (0x8u);
    r2 = (r8) + (0x18u);
    r1 = (r8) + (0x20u);
    r0 = __h18_call_00354818(r0, r1, r2, r3);
    { u32 _a = (sp + 0x8u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0038b17c; }
    r2 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd32((r8 + 0x5a8u));
    r0 = (sp) + (0x1cu);
    r0 = __h18_call_002347b8(r0, r1, r2, r3);
    r0 = (sp) + (0x1cu);
    r0 = __h18_call_002347ac(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r0 << 1u);
    r1 = r5;
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    r9 = r0; _cfg_logic_f(r9, N, Z);
    r6 = 0x0u;
    if (Z) { goto L_0038b198; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (C && !Z) { r10 = 0x1u; }
    if (!C || Z) { goto L_0038b12c; }
L_0038b0c0:;
    r3 = (sp) + (0x28u);
    r2 = (sp) + (0x40u);
    r1 = (sp) + (0x1cu);
    r0 = (sp) + (0x20u);
    _cfg_wr32((sp + 0x4u), r5);
    _cfg_wr32(sp, r10);
    r0 = __h18_call_003df2f0(r0, r1, r2, r3);
    { u32 _a = (sp + 0x20u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (!Z) { goto L_0038b15c; }
    r0 = (sp) + (0x28u);
    r0 = __h18_call_002a308c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038b120; }
    r0 = (sp) + (0x28u);
    r0 = _cfg_rd16(r0);
    r1 = (r9) + ((r6 << 1u));
    r6 = (r6) + (0x1u);
    _cfg_wr16(r1, r0);
L_0038b120:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (!C) { goto L_0038b0c0; }
L_0038b12c:;
    r3 = r6;
    r2 = r9;
    r1 = (r8) + (0x20u);
    r0 = sp;
    r0 = __h18_call_003df708(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r4 + 0xcu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (Z) { goto L_0038b184; }
L_0038b15c:;
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = r9;
    /* nop/hint */
    r0 = __h18_call_002c6c00(r0, r1, r2, r3);
    r0 = (sp) + (0x1cu);
    /* nop/hint */
    r0 = r0;
L_0038b17c:;
    sp = (sp) + (0x48u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_0038b184:;
    r0 = 0x0u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = r9;
    /* nop/hint */
    r0 = __h18_call_002c6c00(r0, r1, r2, r3);
L_0038b198:;
    r0 = (sp) + (0x1cu);
    r0 = r0;
    sp = (sp) + (0x48u);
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

// DECOMP_FUNC(0x0038c248, 28)
extern "C" void func_0038c248(u32 base) {
    *reinterpret_cast<u32*>(base + 0x4u) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>(base) = static_cast<u32>(0x421e64u);
    *reinterpret_cast<u32*>(base + 0x8u) = static_cast<u32>(0x0u);
}

// DECOMP_FUNC(0x0038c264, 60)
extern "C" u32 engine_func_0038c264(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x421e64u);
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    if (t0 != 0x0u) {
        u32 t1 = engine_func_001a9e24(t0, a1, a2, a3);
        u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
        u32 t3 = engine_func_002c4360(t2, 0u, 0u, 0u);
        *reinterpret_cast<u32*>((a0 + 0x8u)) = static_cast<u32>(0x0u);
    }
    return a0;
}

// DECOMP_FUNC(0x0038fae8, 84)
extern "C" u32 __h18_lift_0038fae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0038fae8");
extern "C" u32 __h18_lift_0038fae8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r1 = (r0) + (0x1400u);
    r1 = (r1) + (0x398u);
    r3 = 0xcccccccdu;
    r2 = _cfg_rd32(r1);
    r2 = (r2) + (0x1u);
    { u64 _p = (static_cast<u64>(r3) * static_cast<u64>(r2)); r12 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    r3 = (r3 >> 5u);
    r3 = (0x0u) - (r3);
    r3 = (r3) + ((r3 << 2u));
    r2 = (r2) + ((r3 << 3u));
    (void)_cfg_sub_f(r2, 0x14u, N, Z, C, V);
    _cfg_wr32(r1, r2);
    if (!C || Z) { goto L_0038fb30; }
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x200u);
    _cfg_wr32(r0, r1);
L_0038fb30:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00393558, 148)
extern "C" u32 __h18_lift_00393558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_00393558");
extern "C" u32 __h18_lift_00393558(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x0u;
    _cfg_wr32(r0, r5);
    r0 = (r0 + 0x210u);
    r0 = __h18_call_00234278(r0, r1, r2, r3);
    r0 = (r0) + (0x14u);
    r0 = __h18_call_00234278(r0, r1, r2, r3);
    r0 = (r0) + (0x1cu);
    r0 = __h18_call_0028757c(r0, r1, r2, r3);
    r2 = 0x421de4u;
    r0 = (r0) - (0x240u);
    _cfg_wr32((r0 + 0x2b4u), r2);
    r0 = (r0 + 0x2b4u);
    r0 = (r0) + (0x34u);
    r0 = __h18_call_002333bc(r0, r1, r2, r3);
    r1 = 0x421df0u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x68u), r5);
    _cfg_wr32((r0 + 0x6cu), r5);
    _cfg_wr32((r0 + 0x70u), r5);
    _cfg_wr32((r0 + 0xe40u), r5);
    _cfg_wr32((r0 + 0xe44u), r5);
    r1 = 0x1798u;
    _cfg_wr32((r0 + 0xec8u), r5);
    r0 = (r0 + 0xec8u);
    r4 = (r0) - (0x1000u);
    r4 = (r4) - (0x1b0u);
    _cfg_wr32((r0 + 0x5e4u), r5);
    r2 = (r1) + (0x8u);
    r3 = (r2) + (0x490u);
    _cfg_wr32((r1 + r4), r5);
    _cfg_wr32((r2 + r4), r5);
    r0 = r4;
    _cfg_wr32((r3 + r4), r5);
    r0 = __h18_call_003932fc(r0, r1, r2, r3);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00395774, 36)
extern "C" u32 __h18_lift_00395774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00395774");
extern "C" u32 __h18_lift_00395774(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x0u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00396178(r0, r1, r2, r3);
    r1 = 0x421ef8u;
    r2 = (~(0x0u));
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x58u), r2);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00395800, 36)
extern "C" void engine_func_00395800(u32 base) {
    *reinterpret_cast<u8*>(base + 0x4u) = static_cast<u8>(0x0u);
    *reinterpret_cast<u32*>(base) = static_cast<u32>(0x421f1cu);
    *reinterpret_cast<u32*>(base + 0xcu) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>(base + 0x8u) = static_cast<u32>(0x2u);
}

// DECOMP_FUNC(0x00395a28, 32)
extern "C" void engine_func_00395a28(u32 base) {
    *reinterpret_cast<u8*>(base + 0x4u) = static_cast<u8>(0x0u);
    *reinterpret_cast<u32*>(base + 0x8u) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>(base + 0xcu) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>(base) = static_cast<u32>(0x421f34u);
}

// DECOMP_FUNC(0x00396060, 36)
extern "C" void engine_func_00396060(u32 base) {
    *reinterpret_cast<u8*>(base + 0x4u) = static_cast<u8>(0x0u);
    *reinterpret_cast<u32*>(base) = static_cast<u32>(0x421f4cu);
    *reinterpret_cast<u32*>(base + 0xcu) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>(base + 0x8u) = static_cast<u32>(0x1u);
}

// DECOMP_FUNC(0x00396490, 68)
extern "C" u32 __h18_lift_00396490(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00396490");
extern "C" u32 __h18_lift_00396490(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x1u;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    r0 = __h18_call_00396178(r0, r1, r2, r3);
    r3 = 0x421f88u;
    r1 = 0x0u;
    _cfg_wr8((r0 + 0x74u), r1);
    _cfg_wr32((r0 + 0x78u), r1);
    _cfg_wr32(r0, r3);
    _cfg_wr32((r0 + 0x7cu), r1);
    _cfg_wr32((r0 + 0x80u), r1);
    _cfg_wr32((r0 + 0x84u), r1);
    _cfg_wr32((r0 + 0x88u), r1);
    r2 = (~(0x0u));
    _cfg_wr32((r0 + 0x8cu), r1);
    _cfg_wr32((r0 + 0x58u), r2);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039741c, 60)
extern "C" u32 __h18_lift_0039741c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039741c");
extern "C" u32 __h18_lift_0039741c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x421fd0u;
    r2 = (r0) + (0x8u);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = (r0) + (0x8u);
    _cfg_wr32((r0 + 0x8u), r1);
    _cfg_wr32((r0 + 0xcu), r1);
    r3 = 0x0u;
    _cfg_wr32((r0 + 0x10u), r1);
    _cfg_wr8((r0 + 0x14u), r3);
    _cfg_wr32((r0 + 0x18u), r2);
    { u32 _a = (r0 + 0x1cu); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x00399e20, 264)
extern "C" u32 __h18_lift_00399e20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00399e20");
extern "C" u32 __h18_lift_00399e20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x404a74u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    r6 = (r0) + (0x800u);
    r6 = (r6) + (0x314u);
    { u32 _a = r1; r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r12 = 0x1u;
    r2 = (r0) + (0xb00u);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = r12;
L_00399e44:;
    r4 = (r0) + ((r12 << 3u));
    { u32 _b = r1;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x800u);
    r12 = (r12) + (0x1u);
    r4 = (r4) + (0x314u);
    r7 = (r0) + ((r12 << 3u));
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r7 = (r7) + (0x800u);
    { u32 _a = r1; r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r7 = (r7) + (0x314u);
    r3 = (r3) + (0x2u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    (void)_cfg_sub_f(r3, 0xdu, N, Z, C, V);
    r12 = (r12) + (0x1u);
    if (N != V) { goto L_00399e44; }
    r3 = (r1) + (0x8u);
    r0 = (r0) + (0x800u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0x314u);
    r4 = (r2) + (0x1cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x10u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r1) + (0x18u);
    r4 = (r2) + (0x24u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r1) + (0x20u);
    r4 = (r2) + (0x34u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r1) + (0x28u);
    r4 = (r2) + (0x3cu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r1) + (0x30u);
    r4 = (r2) + (0x44u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r1) + (0x38u);
    r4 = (r2) + (0x54u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r1) + (0x40u);
    r4 = (r2) + (0x5cu);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r1) + (0x48u);
    r4 = (r2) + (0x64u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    { u32 _a = (r1 + 0x50u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r2 + 0x6cu); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039ae80, 176)
extern "C" u32 __h18_lift_0039ae80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0039ae80");
extern "C" u32 __h18_lift_0039ae80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r2 = 0x12264u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r3 = _cfg_rd32((r2 + r0));
    r2 = 0x0u;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0039aedc; }
L_0039ae98:;
    r12 = (r0) + ((r2 << 2u));
    r12 = (r12) + (0x10000u);
    r12 = (r12) + (0x2100u);
    r4 = _cfg_rd16((r12 + 0xe4u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039aed0; }
    r12 = _cfg_rd16s((r12 + 0xe6u));
    r4 = _cfg_rd8s((r0 + 0x60u));
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    if (!Z) { goto L_0039aed0; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0039aee8; }
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0039af08; }
L_0039aed0:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0039ae98; }
L_0039aedc:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    r0 = 0x0u;
    return r0;
L_0039aee8:;
    r1 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (N) { goto L_0039aedc; }
    r0 = (r0) + ((r2 << 2u));
    r0 = (r0) + (0x10000u);
    r0 = (r0) + (0x2100u);
    r0 = _cfg_rd16s((r0 + 0xe2u));
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
L_0039af08:;
    r1 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (Z || (N != V)) { goto L_0039aedc; }
    r0 = (r0) + ((r2 << 2u));
    r0 = (r0) + (0x10000u);
    r0 = (r0) + (0x2100u);
    r0 = _cfg_rd16s((r0 + 0xeau));
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x0039fa54, 20)
extern "C" u32 func_0039fa54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cdf0u));
    *reinterpret_cast<u32*>((t0 + 0x28u)) = static_cast<u32>(a1);
    return t0;
}

// DECOMP_FUNC(0x0039fa68, 20)
extern "C" u32 func_0039fa68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cdf0u));
    f32 f0 = *reinterpret_cast<const f32*>((t0 + 0x34u));
    return t0;
}

// DECOMP_FUNC(0x0039fa7c, 20)
extern "C" u32 func_0039fa7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cdf0u));
    *reinterpret_cast<u32*>((t0 + 0x2cu)) = static_cast<u32>(a1);
    return t0;
}

// DECOMP_FUNC(0x003a4734, 228)
extern "C" u32 __h18_lift_003a4734(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003a4734");
extern "C" u32 __h18_lift_003a4734(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x407594u;
    r2 = 0x0u;
    r3 = 0x14u;
L_003a4740:;
    r12 = (r0) + ((r2 << 3u));
    s[0] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r12 + 0x20u), s[0]);
    _cfg_wr32((r12 + 0x24u), s[1]);
    s[0] = _cfg_rd32((r1 + 0xcu));
    s[1] = _cfg_rd32((r1 + 0x10u));
    r12 = (r12) + (0xc0u);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r2 = (r2) + (0x1u);
    if (!Z) { goto L_003a4740; }
    { u32 _a = (r1 + 0x14u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x20u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x1cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x28u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x24u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x30u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x2cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x38u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x34u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x40u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x3cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x48u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x44u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x50u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x4cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x58u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x54u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x60u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x5cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x68u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x5cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x70u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x5cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x78u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x64u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x80u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x6cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xb0u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x74u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x88u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x7cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x90u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x84u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x98u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x8cu); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xa0u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r2 = _cfg_rd32((r1 + 0x98u));
    r1 = _cfg_rd32((r1 + 0x94u));
    _cfg_wr32((r0 + 0xa8u), r1);
    _cfg_wr32((r0 + 0xacu), r2);
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a6e68, 396)
extern "C" u32 __h18_lift_003a6e68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a6e68");
extern "C" u32 __h18_lift_003a6e68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x402374u;
    r2 = 0x0u;
    r3 = 0xeu;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_003a6e78:;
    r12 = (r0) + ((r2 << 3u));
    r4 = (r12) + (0xa500u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0xb8u);
    r12 = (r12) + (0xa600u);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r4 = (r1) + (0x8u);
    r2 = (r2) + (0x1u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r4 = (r12) + (0x28u);
    r12 = (r12) + (0x98u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r4 = (r1) + (0x10u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    if (!Z) { goto L_003a6e78; }
    r3 = (r1) + (0x18u);
    r4 = (r0) + (0xa400u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x1b8u);
    r2 = (r0) + (0xa500u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x20u);
    r4 = (r0) + (0x8000u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x25c0u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x28u);
    r4 = (r0) + (0xa400u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x1c8u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x30u);
    r4 = (r0) + (0xa000u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x5d0u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x38u);
    r4 = (r2) + (0xd8u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x40u);
    r4 = (r2) + (0xe0u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x48u);
    r4 = (r2) + (0xe8u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = (r2) + (0xf0u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x50u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = (r1) + (0x58u);
    r3 = (r0) + (0xa400u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r3 = (r3) + (0x1f8u);
    r0 = (r0) + (0xa600u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    { u32 _a = (r1 + 0x28u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = r0; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x60u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x68u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x10u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x70u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0x18u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x78u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xa0u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x78u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xa8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x80u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xb0u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x80u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xb8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x88u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xc0u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x78u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xc8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x90u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xd0u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x78u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xe0u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x78u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xe8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x78u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r0 + 0xf0u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r2 = _cfg_rd32((r1 + 0x9cu));
    r1 = _cfg_rd32((r1 + 0x98u));
    _cfg_wr32((r0 + 0xd8u), r1);
    _cfg_wr32((r0 + 0xdcu), r2);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a8a44, 44)
extern "C" u32 __h18_lift_003a8a44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003a8a44");
extern "C" u32 __h18_lift_003a8a44(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r0 = __h18_call_0022ccec(r0, r1, r2, r3);
    r1 = 0x422014u;
    r5 = r0;
    _cfg_wr32(r0, r1);
    _cfg_wr8((r0 + 0x5a4u), r4);
    r0 = __h18_call_003a6e68(r0, r1, r2, r3);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003a8ee8, 228)
extern "C" u32 __h18_lift_003a8ee8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a8ee8");
extern "C" u32 __h18_lift_003a8ee8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x40226cu;
    r2 = 0x0u;
    r3 = 0x9u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
L_003a8ef8:;
    r12 = (r0) + ((r2 << 3u));
    r4 = (r12) + (0xa600u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0xc0u);
    r12 = (r12) + (0xa700u);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r4 = (r1) + (0x8u);
    r2 = (r2) + (0x1u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r4 = (r12) + (0x8u);
    r12 = (r12) + (0x50u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r4 = (r1) + (0x10u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    if (!Z) { goto L_003a8ef8; }
    r3 = (r1) + (0x18u);
    r2 = (r0) + (0xa400u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0xa600u);
    r4 = (r0) + (0xc0u);
    r2 = (r2) + (0x2f8u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x20u);
    r4 = (r0) + (0xc8u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x28u);
    r4 = (r0) + (0xd0u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x30u);
    r4 = (r0) + (0xd8u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x28u);
    r4 = (r0) + (0xe0u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x38u);
    r4 = (r0) + (0xe8u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0xf0u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x40u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    { u32 _a = (r1 + 0x48u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r2; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003aa9f4, 76)
extern "C" u32 __h18_lift_003aa9f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003aa9f4");
extern "C" u32 __h18_lift_003aa9f4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r1;
    r0 = __h18_call_0022ccec(r0, r1, r2, r3);
    r1 = 0x422048u;
    r5 = r0;
    _cfg_wr32(r0, r1);
    r0 = __h18_call_003a8ee8(r0, r1, r2, r3);
    r2 = 0xa5b4u;
    r1 = 0x1u;
    _cfg_wr8((r5 + 0x5a4u), r1);
    r3 = (r2) + ((r1 << 2u));
    _cfg_wr32((r2 + r5), r4);
    r12 = 0x0u;
    _cfg_wr8((r3 + r5), r1);
    r0 = r5;
    _cfg_wr32((r5 + 0x590u), r12);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003aaa40, 44)
extern "C" u32 __h18_lift_003aaa40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003aaa40");
extern "C" u32 __h18_lift_003aaa40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r0 = __h18_call_0022ccec(r0, r1, r2, r3);
    r1 = 0x422048u;
    r4 = r0;
    _cfg_wr32(r0, r1);
    r0 = __h18_call_003a8ee8(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r4;
    _cfg_wr8((r4 + 0x5a4u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003aabc4, 200)
extern "C" u32 __h18_lift_003aabc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aabc4");
extern "C" u32 __h18_lift_003aabc4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x18u);
    r4 = r0;
    r0 = __h18_call_00152434(r0, r1, r2, r3);
    r6 = (sp) + (0x14u);
    r5 = (sp) + (0x8u);
    r1 = 0x573u;
    r3 = (sp) + (0x10u);
    r2 = (sp) + (0xcu);
    r0 = 0x1du;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_002315c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    r12 = (sp) + (0xcu);
    r3 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(sp, r0);
    { u32 _b = r12;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_002348e0(r0, r1, r2, r3);
    r1 = 0x574u;
    r3 = (sp) + (0x10u);
    r2 = (sp) + (0xcu);
    r0 = 0x1du;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_002315c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    r12 = (sp) + (0xcu);
    r3 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(sp, r0);
    { u32 _b = r12;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_002348a0(r0, r1, r2, r3);
    r1 = 0x575u;
    r3 = (sp) + (0x10u);
    r2 = (sp) + (0xcu);
    r0 = 0x1du;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r0 = __h18_call_002315c8(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x14u));
    r5 = (sp) + (0xcu);
    r3 = _cfg_rd32((sp + 0x8u));
    _cfg_wr32(sp, r0);
    { u32 _b = r5;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r4;
    r0 = __h18_call_00234840(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003aac8c, 196)
extern "C" u32 __h18_lift_003aac8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aac8c");
extern "C" u32 __h18_lift_003aac8c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x3cu);
    r0 = _cfg_rd32((r0 + 0x50u));
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003aad44; }
    r0 = _cfg_rd32((r4 + 0x64u));
    r1 = (sp) + (0x30u);
    r0 = __h18_call_00231d4c(r0, r1, r2, r3);
    r0 = r4;
    r0 = _cfg_rd16s((r0 + 0x56u));
    r7 = r0;
    r0 = r4;
    r0 = _cfg_rd16s((r0 + 0x54u));
    r6 = r0;
    r0 = r4;
    r0 = _cfg_rd16s((r0 + 0x58u));
    r1 = r0;
    r0 = 0x0u;
    _cfg_wr32((sp + 0x2cu), r0);
    r0 = 0x569u;
    { u32 _a = (sp + 0x20u); _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    _cfg_wr32((sp + 0x28u), r5);
    r2 = (r0) - (0x2u);
    r6 = (r0) | (_cfg_asr32(r0, 5u));
    _cfg_wr32((sp + 0x4u), r6);
    r3 = (r0) - (0x1u);
    r12 = (r0) - (0x3u);
    r5 = (r0) + (0x3u);
    r7 = (r0) + (0x1u);
    { u32 _a = (sp + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x14u), r2);
    _cfg_wr32((sp + 0x10u), r3);
    _cfg_wr32(sp, r7);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = (sp) + (0x30u);
    r3 = 0x1du;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r4 + 0x50u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r1 = s[0];
    r2 = s[1];
    r0 = __h18_call_00290c38(r0, r1, r2, r3);
L_003aad44:;
    sp = (sp) + (0x3cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003aaf30, 40)
extern "C" u32 engine_func_003aaf30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43d9c8u));
    if (t0 == 0x0u) return t0;
    u32 t1 = engine_func_002c4360(t0, a1, a2, a3);
    *reinterpret_cast<u32*>(0x43d9c8u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x003ac484, 480)
extern "C" u32 __h18_lift_003ac484(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003ac484");
extern "C" u32 __h18_lift_003ac484(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_0022ccec(r0, r1, r2, r3);
    r1 = 0x422098u;
    r2 = 0x0u;
    r3 = 0xdu;
    _cfg_wr32(r0, r1);
    r1 = 0x4024c0u;
L_003ac4a0:;
    r12 = (r0) + ((r2 << 3u));
    lr = (r12) + (0xa500u);
    lr = (lr) + (0xb8u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r4 = (r1) + (0x8u);
    r12 = (r12) + (0xa600u);
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r2 = (r2) + (0x1u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r4 = (r12) + (0x20u);
    r12 = (r12) + (0x88u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r4 = (r1) + (0x10u);
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    if (!Z) { goto L_003ac4a0; }
    r3 = (r1) + (0x18u);
    r4 = (r0) + (0xa400u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x1b8u);
    r2 = (r0) + (0xa500u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x20u);
    r4 = (r0) + (0x8000u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x25c0u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x28u);
    r4 = (r0) + (0xa400u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x1c8u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x30u);
    r4 = (r0) + (0xa000u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x5d0u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x38u);
    r4 = (r2) + (0xd8u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x40u);
    r4 = (r2) + (0xe0u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x48u);
    r4 = (r2) + (0xe8u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r2 = (r2) + (0xf0u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x48u);
    r4 = (r0) + (0xa400u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x208u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = (r1) + (0x50u);
    r3 = (r0) + (0xa400u);
    { u32 _b = r2;
    r2 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r3 = (r3) + (0x1f8u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x58u);
    r2 = (r0) + (0xa600u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x60u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x68u);
    r4 = (r0) + (0xa000u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x610u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x70u);
    r4 = (r0) + (0xa400u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0x298u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x70u);
    r4 = (r2) + (0xa0u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x70u);
    r4 = (r2) + (0xa8u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x70u);
    r4 = (r2) + (0xd8u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x78u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r4 = (r2) + (0xb0u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x78u);
    r4 = (r2) + (0xb8u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x70u);
    r4 = (r2) + (0xc0u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x80u);
    r4 = (r2) + (0xc8u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = _cfg_rd32((r1 + 0x74u));
    r1 = _cfg_rd32((r1 + 0x70u));
    _cfg_wr32((r2 + 0xd0u), r1);
    _cfg_wr32((r2 + 0xd4u), r3);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003acd28, 32)
extern "C" u32 __h18_lift_003acd28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003acd28");
extern "C" u32 __h18_lift_003acd28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x43d9e0u;
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd8((r0 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003acd48, 80)
extern "C" u32 __h18_lift_003acd48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003acd48");
extern "C" u32 __h18_lift_003acd48(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43d9e0u;
    r0 = _cfg_rd8s((r5 + 0x1u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003acd84; }
    r1 = 0x0u;
    r0 = 0x22u;
    r0 = __h18_call_002c5b04(r0, r1, r2, r3);
    r4 = 0x0u;
L_003acd6c:;
    r1 = r4;
    r0 = 0x22u;
    r0 = __h18_call_002a6214(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_003acd6c; }
L_003acd84:;
    r0 = _cfg_rd8((r5 + 0x1u));
    r0 = (r0) + (0x1u);
    _cfg_wr8((r5 + 0x1u), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ad05c, 40)
extern "C" u32 engine_func_003ad05c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43d9f8u));
    if (t0 == 0x0u) return t0;
    u32 t1 = engine_func_002c4360(t0, a1, a2, a3);
    *reinterpret_cast<u32*>(0x43d9f8u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x003ad5b0, 76)
extern "C" u32 __h18_lift_003ad5b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003ad5b0");
extern "C" u32 __h18_lift_003ad5b0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x43d9e0u;
    r0 = _cfg_rd8(r5);
    r0 = (r0) - (0x1u);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8(r5, r0);
    if (!Z && (N == V)) { goto L_003ad5f4; }
    r4 = _cfg_rd32((r5 + 0x4u));
    r1 = 0x0u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = r4;
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r5 + 0x4u), r0);
    _cfg_wr8(r5, r0);
L_003ad5f4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003adcd8, 124)
extern "C" u32 __h18_lift_003adcd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003adcd8");
extern "C" u32 __h18_lift_003adcd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_003add10; }
    r0 = 0x525u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003add10; }
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x460u);
    r0 = __h18_call_002cffac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003add18; }
L_003add10:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003add18:;
    r4 = (r4) + (0x7c00u);
    r4 = (r4) + (0x238u);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003add44; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (Z) { goto L_003add44; }
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V); }
    if (!Z) { goto L_003add10; }
L_003add44:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003add54, 236)
extern "C" u32 __h18_lift_003add54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003add54");
extern "C" u32 __h18_lift_003add54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    r2 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ade28; }
    r0 = (r2) + ((r1 << 10u));
    r0 = (r0) + (0x8300u);
    r3 = _cfg_rd8((r0 + 0x48u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ade28; }
    r0 = _cfg_rd8((r0 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ade10; }
    r12 = 0xd5fcu;
    r0 = (r2) + (r1);
    r5 = (r1) + ((r1 << 1u));
    r12 = _cfg_rd8s((r0 + r12));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_003adddc; }
    r0 = (r12) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (!Z && (N == V)) { r3 = (r2) + ((r5 << 6u)); }
    if (Z || (N != V)) { goto L_003adddc; }
L_003addb8:;
    r4 = (r1) + ((r1 << 1u));
    r4 = (r3) + ((r4 << 3u));
    r4 = (r4) + (0xc900u);
    r4 = _cfg_rd8((r4 + 0xf8u));
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ade10; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_003addb8; }
L_003adddc:;
    (void)_cfg_sub_f(r0, r12, N, Z, C, V);
    if (N != V) { r2 = (r2) + ((r5 << 6u)); }
    if (N == V) { goto L_003ade28; }
L_003adde8:;
    r3 = 0xc9f8u;
    r1 = (r0) + ((r0 << 1u));
    r1 = (r2) + ((r1 << 3u));
    r3 = _cfg_rd8((r3 + r1));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ade10; }
    r1 = (r1) + (0xca00u);
    r1 = _cfg_rd8((r1 + 0x10u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ade1c; }
L_003ade10:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x1u;
    return r0;
L_003ade1c:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r12, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003adde8; }
L_003ade28:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ade84, 68)
extern "C" u32 __h18_lift_003ade84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ade84");
extern "C" u32 __h18_lift_003ade84(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x439c88u;
    r4 = r1;
    r1 = _cfg_rd32((sp + 0x18u));
    r5 = r2;
    r0 = _cfg_rd32((r0 + 0x20u));
    r12 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = (r0) + (0x2000u);
    r2 = r4;
    r1 = r5;
    r0 = (r0) + (0x460u);
    r0 = __h18_call_0028a180(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003adec8, 916)
extern "C" u32 __h18_lift_003adec8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("battle_func_003adec8");
extern "C" u32 __h18_lift_003adec8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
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
    sp = (sp) - (0x14u);
    r6 = r1;
    r1 = (sp) + (0x38u);
    r9 = 0x0u;
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r8 = _cfg_rd32(_b + 4u);
    }
    r7 = r2;
    r4 = _cfg_rd32((sp + 0x40u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x439c88u;
    if (Z) { r9 = 0x1u; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r5 = _cfg_rd32((r0 + 0x20u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    if (Z) { goto L_003adf1c; }
    r0 = __h18_call_002c5218(r0, r1, r2, r3);
    r3 = sp;
    r2 = r0;
    r1 = 0x0u;
    r0 = r3;
    r0 = __h18_call_0026330c(r0, r1, r2, r3);
L_003adf1c:;
    r6 = (r5) + ((r6 << 10u));
    r0 = (r6) + (0x8000u);
    r1 = 0x1u;
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr8((r0 + 0x32cu), r1);
    _cfg_wr8((r0 + 0x32du), r4);
    _cfg_wr32((r0 + 0x344u), r7);
    r1 = _cfg_rd32(sp);
    r5 = 0x2710u;
    r11 = 0x0u;
    _cfg_wr32((r0 + 0x320u), r1);
    r1 = _cfg_rd32((sp + 0x4u));
    r4 = 0x4u;
    _cfg_wr32((r0 + 0x324u), r1);
    r1 = _cfg_rd32((sp + 0x8u));
    _cfg_wr8((r0 + 0x348u), r11);
    _cfg_wr32((r0 + 0x328u), r1);
L_003adf60:;
    r0 = (r6) + ((r4 << 2u));
    r0 = (r0) + (0x8000u);
    r1 = 0x3u;
    _cfg_wr32((r0 + 0x330u), r11);
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r6) + ((r0 << 2u));
    r10 = (r0) + (0x7c00u);
    r10 = (r10) + (0x34cu);
    r0 = r10;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r2 = (r4) + (0x400u);
    r2 = (r2) + (0x1au);
    r1 = 0x15u;
    r0 = r10;
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x4u));
    s[1] = _cfg_rd32(sp);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r1 = s[0];
    r0 = s[1];
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = r10;
    r0 = __h18_call_00296690(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ae008; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r1 = r5;
    r0 = r7;
    if (Z) { goto L_003adff4; }
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r1 = (r0) + (0x400u);
    r1 = (r1) + (0x3f8u);
    goto L_003ae024;
L_003adff4:;
    /* nop/hint */
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r1 = (r0) + (0x400u);
    r1 = (r1) + (0x3e4u);
    goto L_003ae024;
L_003ae008:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r1 = r5;
    r0 = r7;
    if (Z) { goto L_003ae0a0; }
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r1 = (r0) + (0x800u);
    r1 = (r1) + (0x2u);
L_003ae024:;
    r0 = r10;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = r5;
    r0 = r7;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r1 = 0x66666667u;
    r2 = (r0) * (r5);
    r4 = _cfg_sub_f(r4, 0x1u, N, Z, C, V);
    { u64 _p = static_cast<u64>(static_cast<s64>(static_cast<s32>(r1)) * static_cast<s64>(static_cast<s32>(r5))); r1 = static_cast<u32>(_p); r0 = static_cast<u32>(_p >> 32); }
    r7 = (r7) - (r2);
    r1 = _cfg_asr32(r0, 2u);
    r5 = (r1) - (_cfg_asr32(r0, 31u));
    if (!N) { goto L_003adf60; }
    r0 = (r6) + (0x8000u);
    r0 = (r0) + (0x208u);
    r4 = r0;
    r1 = 0x9u;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    r0 = (r6) + (0x8000u);
    r0 = (r0) + (0x294u);
    r5 = r0;
    r1 = 0x9u;
    r0 = __h18_call_002bf030(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003ae0fc; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ae0b4; }
    (void)_cfg_sub_f(r8, 0x1u, N, Z, C, V);
    if (Z) { goto L_003ae0d8; }
    goto L_003ae14c;
L_003ae0a0:;
    /* nop/hint */
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r1 = (r0) + (0x700u);
    r1 = (r1) + (0xeeu);
    goto L_003ae024;
L_003ae0b4:;
    r1 = 0x3e8u;
    r0 = r4;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x3eau;
    r0 = r5;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003ae14c;
L_003ae0d8:;
    r1 = 0x420u;
    r0 = r4;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x3ebu;
    r0 = r5;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003ae14c;
L_003ae0fc:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ae110; }
    (void)_cfg_sub_f(r8, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003ae14c; }
    goto L_003ae134;
L_003ae110:;
    r1 = 0x3e9u;
    r0 = r4;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x3ecu;
    r0 = r5;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003ae14c;
L_003ae134:;
    r1 = 0x421u;
    r0 = r4;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
    r1 = 0x3edu;
    r0 = r5;
    r0 = __h18_call_002b90e0(r0, r1, r2, r3);
L_003ae14c:;
    r2 = 0x419u;
    r1 = 0x15u;
    r0 = r4;
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r2 = 0x418u;
    r1 = 0x15u;
    r0 = r5;
    r0 = __h18_call_00296154(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_rd32((r0 + 0x20cu));
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x6u));
    r2 = _cfg_rd16((r0 + 0x4u));
    r0 = (r1) & ~(0x8000u);
    r2 = (r2) & ~(0x8000u);
    r1 = (r0 >> 1u);
    r0 = (r2 >> 1u);
    r2 = (0x0u) - (r1);
    r1 = (0x0u) - (r0);
    r0 = r4;
    r0 = __h18_call_00296690(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x4u));
    s[1] = _cfg_rd32(sp);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r1 = s[0];
    r0 = s[1];
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = r4;
    r0 = __h18_call_00296690(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = _cfg_rd32((r0 + 0x298u));
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x6u));
    r2 = _cfg_rd16((r0 + 0x4u));
    r0 = (r1) & ~(0x8000u);
    r2 = (r2) & ~(0x8000u);
    r1 = (r0 >> 1u);
    r0 = (r2 >> 1u);
    r2 = (0x0u) - (r1);
    r1 = (0x0u) - (r0);
    r0 = r5;
    r0 = __h18_call_00296690(r0, r1, r2, r3);
    s[0] = _cfg_rd32((sp + 0x4u));
    s[1] = _cfg_rd32(sp);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    r1 = s[0];
    r0 = s[1];
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r1)));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = r5;
    r0 = __h18_call_00296690(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x003ae610, 40)
extern "C" u32 func_003ae610(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x4000u);
    u32 t2 = (t1 + 0x3ec0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const s8*>((t2 + 0x8au)));
    u32 t4 = (t3 != 0x0u) ? (0x1u) : (t3);
    return t4;
}

// DECOMP_FUNC(0x003ae7ac, 124)
extern "C" u32 __h18_lift_003ae7ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ae7ac");
extern "C" u32 __h18_lift_003ae7ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = _cfg_rd32((r0 + 0x20u));
    r5 = (r4) + (0x7c00u);
    r5 = (r5) + (0x238u);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_003ae81c; }
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x460u);
    r7 = r0;
    r0 = __h18_call_00206184(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_003ae818; }
    r2 = (r4) + (0x7000u);
    r1 = (r4) + (0x7e00u);
    r2 = (r2) + (0xe50u);
    r1 = (r1) + (0x4eu);
    r0 = r7;
    r0 = __h18_call_0028cde4(r0, r1, r2, r3);
    r0 = 0x7e4eu;
    r0 = _cfg_rd16((r0 + r4));
    (void)_cfg_sub_f(r0, 0xeu, N, Z, C, V);
    if (Z) { r0 = 0xau; }
    if (!Z) { r0 = 0x0u; }
    _cfg_wr32(r5, r0);
L_003ae818:;
    r0 = r6;
L_003ae81c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ae858, 196)
extern "C" u32 __h18_lift_003ae858(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ae858");
extern "C" u32 __h18_lift_003ae858(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    r0 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ae8f8; }
    r2 = (r1) + ((r1 << 2u));
    r3 = (r0) + ((r2 << 5u));
    r2 = 0xbfe4u;
    r2 = _cfg_rd8((r2 + r3));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ae8f4; }
    r2 = 0xe01cu;
    r0 = (r0) + (r1);
    r2 = _cfg_rd8s((r0 + r2));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_003ae8cc; }
    r0 = (r2) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (Z || (N != V)) { goto L_003ae8cc; }
L_003ae8a8:;
    r12 = (r1) + ((r1 << 2u));
    r12 = (r3) + ((r12 << 2u));
    r12 = (r12) + (0xd600u);
    r12 = _cfg_rd8((r12 + 0x18u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003ae8f4; }
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_003ae8a8; }
L_003ae8cc:;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (N == V) { goto L_003ae908; }
L_003ae8d4:;
    r1 = (r0) + ((r0 << 2u));
    r1 = (r3) + ((r1 << 2u));
    r1 = (r1) + (0xd600u);
    r12 = _cfg_rd8((r1 + 0x18u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd8((r1 + 0x2cu)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003ae8fc; }
L_003ae8f4:;
    r0 = 0x1u;
L_003ae8f8:;
    return r0;
L_003ae8fc:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003ae8d4; }
L_003ae908:;
    r0 = 0x0u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ae91c, 36)
extern "C" u32 func_003ae91c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x7e00u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x4bu)));
    u32 t3 = (t2 == 0x0u) ? (0x1u) : (t2);
    u32 t4 = (t2 != 0x0u) ? (0x0u) : (t3);
    return t4;
}

// DECOMP_FUNC(0x003ae9dc, 100)
extern "C" u32 __h18_lift_003ae9dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ae9dc");
extern "C" u32 __h18_lift_003ae9dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x20u));
    r2 = (r0) + (0x400u);
    r3 = (r0) + (0xc00u);
    r12 = (r0) + (0x1000u);
    r4 = (r0) + (0x1000u);
    r2 = (r2) + (0x204u);
    r0 = (r0) + (0x5d00u);
    r3 = (r3) + (0x8u);
    r2 = (r2) + (0x5d00u);
    r12 = (r12) + (0x20cu);
    r3 = (r3) + (0x5d00u);
    _cfg_wr16((r0 + 0xa6u), r1);
    r4 = (r4) + (0x810u);
    r12 = (r12) + (0x5d00u);
    _cfg_wr16((r2 + 0xa6u), r1);
    r4 = (r4) + (0x5d00u);
    _cfg_wr16((r3 + 0xa6u), r1);
    _cfg_wr16((r12 + 0xa6u), r1);
    _cfg_wr16((r4 + 0xa6u), r1);
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003aeb0c, 368)
extern "C" u32 __h18_lift_003aeb0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003aeb0c");
extern "C" u32 __h18_lift_003aeb0c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r0 = 0x0u;
    r2 = sp;
    r1 = (sp) + (0x4u);
    r7 = 0x439c88u;
    r4 = _cfg_rd32((r7 + 0x20u));
    r5 = (r4) + (0x7c00u);
    r5 = (r5) + (0x248u);
    _cfg_wr8(r5, r0);
    _cfg_wr16((sp + 0x4u), r0);
    _cfg_wr16(sp, r0);
    r0 = (r4) + (0x2000u);
    r0 = (r0) + (0x460u);
    r6 = r0;
    r0 = __h18_call_0028cde4(r0, r1, r2, r3);
    r0 = _cfg_rd16s((sp + 0x4u));
    r9 = 0x2u;
    r10 = 0x3u;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    r11 = 0x4u;
    r8 = 0x1u;
    if (Z) { goto L_003aeb78; }
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003aeb9c; }
    goto L_003aebec;
L_003aeb78:;
    r0 = _cfg_rd16s(sp);
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x28u));
    r0 = (((r0 << 23u)) >= 32u ? 0u : ((r0) << (((r0 << 23u)) & 31u)));
    (void)_cfg_sub_f(r9, (r0 >> 28u), N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r10, (r0 >> 28u), N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r11, (r0 >> 28u), N, Z, C, V); }
    if (!Z) { goto L_003aebec; }
    goto L_003aebcc;
L_003aeb9c:;
    r0 = _cfg_rd16s(sp);
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003aebd4; }
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r0 + 0x28u));
    r0 = (((r0 << 23u)) >= 32u ? 0u : ((r0) << (((r0 << 23u)) & 31u)));
    (void)_cfg_sub_f(r9, (r0 >> 28u), N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r10, (r0 >> 28u), N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r11, (r0 >> 28u), N, Z, C, V); }
    if (!Z) { goto L_003aebec; }
L_003aebcc:;
    _cfg_wr8(r5, r8);
    goto L_003aebec;
L_003aebd4:;
    r0 = _cfg_rd16s(sp);
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x6au));
    r0 = (r0) & (0x7fu);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003aebcc; }
L_003aebec:;
    r0 = 0x7e48u;
    r0 = _cfg_rd8((r0 + r4));
    r4 = (r4) + (0x7c00u);
    r4 = (r4) + (0x238u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003aec1c; }
    r0 = 0xcu;
    _cfg_wr32(r4, r0);
    r0 = r6;
    r0 = __h18_call_00218384(r0, r1, r2, r3);
L_003aec14:;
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
L_003aec1c:;
    r0 = 0x8u;
    _cfg_wr32(r4, r0);
    r0 = r6;
    r0 = __h18_call_0028c24c(r0, r1, r2, r3);
    r4 = _cfg_rd32((r7 + 0x20u));
    r0 = (r4) + (0x8u);
    r0 = __h18_call_0028c850(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003aec14; }
    r0 = (r4) + (0x2200u);
    r0 = __h18_call_00249acc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003aec14; }
    r0 = (r4) + (0x8u);
    r0 = __h18_call_0028c214(r0, r1, r2, r3);
    r0 = (r4) + (0x2200u);
    /* nop */
    r0 = __h18_call_0028c204(r0, r1, r2, r3);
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

// DECOMP_FUNC(0x003aec7c, 52)
extern "C" u32 engine_func_003aec7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x8u);
    u32 t2 = camp_func_00225134(t1, a1, a2, a3);
    if (t2 == 0x0u) return t2;
    u32 t3 = (t0 + 0x7c00u);
    u32 t4 = (t3 + 0x238u);
    *reinterpret_cast<u32*>(t4) = static_cast<u32>(0x0u);
    return t2;
}

// DECOMP_FUNC(0x003aecc4, 80)
extern "C" u32 __h18_lift_003aecc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003aecc4");
extern "C" u32 __h18_lift_003aecc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    u32 s[32] = {};
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    sp = (sp) - (0x30u);
    lr = (sp) + (0x38u);
    r0 = _cfg_rd32((r0 + 0x20u));
    { u32 _b = lr;
    r4 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    lr = (sp) + (0x8u);
    _cfg_wr16(sp, r1);
    r0 = (r0) + (0x2000u);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    r1 = sp;
    _cfg_wr32((sp + 0x14u), r2);
    _cfg_wr16((sp + 0x4u), r4);
    r0 = (r0) + (0x460u);
    _cfg_wr16((sp + 0x2u), r3);
    _cfg_wr16((sp + 0x6u), r12);
    r0 = __h18_call_002cfff8(r0, r1, r2, r3);
    sp = (sp) + (0x30u);
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003aed28, 52)
extern "C" u32 engine_func_003aed28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x8u);
    u32 t2 = camp_func_002d01ec(t1, a1, a2, a3);
    if (t2 == 0x0u) return t2;
    u32 t3 = (t0 + 0x7c00u);
    u32 t4 = (t3 + 0x238u);
    *reinterpret_cast<u32*>(t4) = static_cast<u32>(0x0u);
    return t2;
}

// DECOMP_FUNC(0x003aed5c, 40)
extern "C" u32 engine_func_003aed5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x7c00u);
    u32 t2 = (t1 + 0x238u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    u32 t4 = (t3 == 0x0u) ? (0x1u) : (t3);
    u32 t5 = (t3 != 0x0u) ? (0x0u) : (t4);
    return t5;
}

// DECOMP_FUNC(0x003af15c, 40)
extern "C" u32 engine_func_003af15c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x7c00u);
    u32 t2 = (t1 + 0x238u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    u32 t4 = (t3 == 0x0u) ? (0x1u) : (t3);
    u32 t5 = (t3 != 0x0u) ? (0x0u) : (t4);
    return t5;
}

// DECOMP_FUNC(0x003af1a8, 108)
extern "C" u32 __h18_lift_003af1a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003af1a8");
extern "C" u32 __h18_lift_003af1a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    r1 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_003af204; }
L_003af1bc:;
    r2 = 0x53u;
    r3 = 0xe1c4u;
    r2 = (r0) * (r2);
    r2 = (r1) + ((r2 << 2u));
    r3 = _cfg_rd16((r3 + r2));
    r3 = (r3) - (0x1u);
    (void)_cfg_sub_f(r3, 0x4u, N, Z, C, V);
    if (!C) { goto L_003af1f0; }
    r2 = (r2) + (0xe300u);
    r2 = _cfg_rd16((r2 + 0x10u));
    r2 = (r2) - (0x1u);
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (C) { goto L_003af1f8; }
L_003af1f0:;
    r0 = 0x0u;
    return r0;
L_003af1f8:;
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (N != V) { goto L_003af1bc; }
L_003af204:;
    r0 = 0x1u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003af214, 72)
extern "C" u32 __h18_lift_003af214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003af214");
extern "C" u32 __h18_lift_003af214(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    _cfg_wr32((sp - 0x4u), r4);
    sp = (sp - 0x4u);
    r12 = 0x7e49u;
    r0 = _cfg_rd32((r0 + 0x20u));
    r4 = (r0) + (0x7c00u);
    r12 = _cfg_rd8((r12 + r0));
    r4 = (r4) + (0x228u);
    r0 = (r0) + (0x7000u);
    _cfg_wr8(r1, r12);
    { u32 _b = r4;
    r1 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0xe30u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r12);
    }
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = r3; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r4 = _cfg_rd32(sp + 0u);
    sp += 4u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003af2a4, 44)
extern "C" u32 __h18_lift_003af2a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003af2a4");
extern "C" u32 __h18_lift_003af2a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r0 = 0x439c88u;
    r0 = _cfg_rd32((r0 + 0x20u));
    r0 = (r0) + (0x7c00u);
    r0 = (r0) + (0x238u);
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0xcu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V); }
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = 0x1u; }
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b0fd8, 464)
extern "C" u32 __h18_lift_003b0fd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b0fd8");
extern "C" u32 __h18_lift_003b0fd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp -= 56u;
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
    _cfg_wr32(sp + 48u, r12);
    _cfg_wr32(sp + 52u, lr);
    r4 = r0;
    r5 = (r4) + (0x1400u);
    r7 = (r4) + (0x1400u);
    r9 = (r0) + (0x1400u);
    r6 = (r4) + (0x1400u);
    r0 = _cfg_rd32(r2);
    r1 = _cfg_rd32((sp + 0xcu));
    r8 = r2;
    r10 = 0x10000u;
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r9 = (r9) + (0x87u);
    r7 = (r7) + (0x89u);
    r5 = (r5) + (0x7cu);
    r6 = (r6) + (0x78u);
    if (C) { goto L_003b111c; }
    r1 = (r0) + (0x1u);
    _cfg_wr32(r8, r1);
    r1 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd8((r1 + r0));
    r0 = 0x1485u;
    r2 = (r1) & (0x2u);
    r3 = (r1) & (0x1u);
    r2 = (r2 >> 1u);
    _cfg_wr8(r7, r2);
    _cfg_wr8((r0 + r4), r3);
    r0 = _cfg_rd32(r6);
    r12 = (r1 >> 2u);
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    if (Z) { _cfg_wr32(r6, r12); }
    if (!Z) { (void)_cfg_sub_f(r0, r12, N, Z, C, V); }
    if (Z) { goto L_003b10e4; }
    r1 = (r4) + (0x8u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r3 = (r1) | (r2); _cfg_logic_f(r3, N, Z);
    if (!Z) { goto L_003b109c; }
    r1 = 0x0u;
    r2 = r1;
    r3 = r1;
    r12 = r1;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r8 = 0x40u;
    r0 = 0x46u;
    _cfg_wr32(r6, r8);
    _cfg_wr32(r5, r10);
    _cfg_wr8(r9, r1);
    _cfg_wr8(r7, r1);
L_003b1094:;
    sp = (sp) + (0x10u);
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
L_003b109c:;
    r11 = (r12) - (r0);
    r0 = r1;
    lr = 0x0u;
    { u64 _p = (static_cast<u64>(r0) * static_cast<u64>(r11)); r1 = static_cast<u32>(_p); r3 = static_cast<u32>(_p >> 32); }
    { u32 _b = r4;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r11 = r3 + (r2 * r11);
    r2 = s[1];
    r11 = r11 + (r0 * lr);
    r0 = s[0];
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    r1 = (r11) + (r2) + (C ? 1u : 0u);
    { u32 _a = r4; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = r4;
    _cfg_wr32(r6, r12);
    r0 = __h18_call_003b0b84(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003b1188; }
L_003b10e4:;
    r0 = 0x1489u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b1194; }
    r0 = _cfg_rd32(r8);
    r1 = _cfg_rd32((sp + 0x4u));
    r1 = (r1) + (r0);
    r0 = (r0) + (0x2u);
    r2 = _cfg_rd16(r1);
    _cfg_wr32(r8, r0);
    r1 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    r0 = _cfg_rev16(r2);
    if (!C || Z) { goto L_003b1150; }
L_003b111c:;
    r1 = 0x0u;
    r2 = r1;
    r3 = r1;
    r12 = r1;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r8 = 0x40u;
    r0 = 0x43u;
    _cfg_wr32(r6, r8);
    _cfg_wr32(r5, r10);
    _cfg_wr8(r9, r1);
    _cfg_wr8(r7, r1);
    sp = (sp) + (0x10u);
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
L_003b1150:;
    r1 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r1, 0x10000u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (0x1u); }
    if (!Z) { r1 = ((r1) & 0xFFFFu); }
    if (Z) { r1 = r0; }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { _cfg_wr32(r5, r0); }
    if (Z) { goto L_003b1194; }
    r0 = r4;
    _cfg_wr32(r5, r10);
    r0 = __h18_call_003b236c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x50u; }
    if (!Z) { goto L_003b1094; }
L_003b1188:;
    sp = (sp) + (0x10u);
    r0 = 0x44u;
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
L_003b1194:;
    sp = (sp) + (0x10u);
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

// DECOMP_FUNC(0x003b3250, 304)
extern "C" u32 __h18_lift_003b3250(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003b3250");
extern "C" u32 __h18_lift_003b3250(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r0 = 0x0u;
    r6 = r1;
    r7 = r2;
    r1 = r0;
    r2 = r0;
    r3 = r0;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    }
    r5 = (r4) + (0x1400u);
    r8 = r0;
    r5 = (r5) + (0x14u);
    _cfg_wr32((r4 + 0x10u), r0);
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r8);
    }
    r1 = 0x1u;
    r0 = 0x1484u;
    _cfg_wr32((r5 + 0x14u), r8);
    _cfg_wr32((r5 + 0x18u), r8);
    _cfg_wr8((r5 + 0x1cu), r1);
    r0 = _cfg_rd8((r0 + r4));
    _cfg_wr8((r5 + 0x1du), r0);
    _cfg_wr32((r5 + 0x10u), r8);
    _cfg_wr32((r5 + 0xcu), r8);
    r0 = r5;
    _cfg_wr32((r5 + 0x8u), r8);
    r0 = __h18_call_003fabcc(r0, r1, r2, r3);
    _cfg_wr32((r5 + 0x14u), r0);
    _cfg_wr32((r0 + 0x4u), r8);
    r0 = _cfg_rd32((r5 + 0x14u));
    _cfg_wr32((r0 + 0x8u), r0);
    r0 = _cfg_rd32((r5 + 0x14u));
    _cfg_wr32((r0 + 0xcu), r0);
    r0 = (r4) + (0x1400u);
    r0 = (r0) + (0x34u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r8);
    }
    _cfg_wr32((r0 + 0x8u), r8);
    _cfg_wr32((r0 + 0xcu), r8);
    r0 = (r4) + (0x1400u);
    r0 = (r0) + (0x44u);
    r0 = __h18_call_0039741c(r0, r1, r2, r3);
    r1 = 0x421fc4u;
    r1 = 0x421facu;
    r12 = 0x146cu;
    r2 = 0x10000u;
    _cfg_wr32(r0, r1);
    _cfg_wr32((r0 + 0x24u), r6);
    r0 = (r0) - (0x1400u);
    r0 = (r0) - (0x44u);
    r1 = 0x40u;
    _cfg_wr32((r12 + r0), r6);
    r12 = (r12) + (_cfg_asr32(r1, 4u));
    r3 = 0x1u;
    _cfg_wr32((r12 + r0), r8);
    r12 = (r12) | (_cfg_asr32(r1, 4u));
    _cfg_wr32((r12 + r0), r8);
    r12 = (r12) + (_cfg_asr32(r1, 4u));
    _cfg_wr32((r12 + r0), r1);
    r1 = (r12) | (_cfg_asr32(r1, 4u));
    _cfg_wr32((r1 + r0), r2);
    r1 = 0x1480u;
    _cfg_wr32((r1 + r0), r7);
    r1 = (r1) | (_cfg_asr32(r1, 10u));
    _cfg_wr8((r1 + r0), r3);
    r1 = (r1) + (0x1u);
    r2 = (r1) | (_cfg_asr32(r1, 10u));
    _cfg_wr8((r1 + r0), r8);
    r1 = (r1) + (0x2u);
    _cfg_wr8((r2 + r0), r8);
    r2 = (r1) | (_cfg_asr32(r1, 12u));
    _cfg_wr8((r1 + r0), r8);
    _cfg_wr8((r2 + r0), r8);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003b9d68, 184)
extern "C" u32 __h18_lift_003b9d68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003b9d68");
extern "C" u32 __h18_lift_003b9d68(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x2cu));
    r5 = 0x432fc8u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b9dc8; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003b9dc4; }
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00273760(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003b9dc4; }
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_002736fc(r0, r1, r2, r3);
    r0 = __h18_call_0029066c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { goto L_003b9dec; }
    r4 = (r4) + (0x28u);
    r0 = 0xdu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
L_003b9dc4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003b9dc8:;
    r0 = 0x0u;
    r0 = __h18_call_0022b130(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x1u;
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_0027368c(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x2cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003b9dec:;
    /* nop */
    r0 = __h18_call_00289770(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    r0 = __h18_call_0022b130(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = __h18_call_0022b1f8(r0, r1, r2, r3);
    r4 = (r4) + (0x28u);
    r0 = 0x5u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003ba5ac, 212)
extern "C" u32 __h18_lift_003ba5ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003ba5ac");
extern "C" u32 __h18_lift_003ba5ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = 0x432fc8u;
    r1 = _cfg_rd32((r0 + 0x2cu));
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ba60c; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_003ba608; }
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_0027375c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003ba608; }
    r0 = _cfg_rd32(r5);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00289810(r0, r1, r2, r3);
    r0 = __h18_call_0029066c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { goto L_003ba64c; }
    r4 = (r4) + (0x28u);
    r0 = 0xdu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
L_003ba608:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003ba60c:;
    r0 = _cfg_rd32((r0 + 0x754u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x8u), N, Z); }
    if (!Z) { goto L_003ba608; }
    r0 = 0x0u;
    r0 = __h18_call_0022b130(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x754u));
    r1 = (r1) & ~(0x70u);
    _cfg_wr32((r0 + 0x754u), r1);
    r1 = 0x1u;
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00289870(r0, r1, r2, r3);
    r0 = 0x1u;
    _cfg_wr32((r4 + 0x2cu), r0);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003ba64c:;
    /* nop */
    r0 = __h18_call_00289770(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop */
    r0 = __h18_call_0022b130(r0, r1, r2, r3);
    r0 = r4;
    /* nop */
    r0 = __h18_call_0022b1f8(r0, r1, r2, r3);
    r4 = (r4) + (0x28u);
    r0 = 0x5u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bb2cc, 324)
extern "C" u32 __h18_lift_003bb2cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003bb2cc");
extern "C" u32 __h18_lift_003bb2cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    r1 = 0x404d7cu;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    r6 = (r0) + (0xdc0u);
    r3 = 0x1u;
    { u32 _a = r1; r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r12 = (r0) + (0xd00u);
    r2 = r3;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
L_003bb2ec:;
    r4 = (r0) + ((r3 << 3u));
    { u32 _b = r1;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    }
    r4 = (r4) + (0xdc0u);
    r3 = (r3) + (0x1u);
    r2 = (r2) + (0x2u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    }
    r7 = (r0) + ((r3 << 3u));
    { u32 _a = r1; r4 = _cfg_rd32(_a); r5 = _cfg_rd32(_a + 4u); }
    r7 = (r7) + (0xdc0u);
    (void)_cfg_sub_f(r2, 0x13u, N, Z, C, V);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = (r3) + (0x1u);
    if (N != V) { goto L_003bb2ec; }
    { u32 _a = (r1 + 0x8u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r4 = (r0) + (0xc00u);
    r4 = (r4) + (0x1c8u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    }
    r4 = (r0) + (0xc00u);
    { u32 _a = (r1 + 0x10u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r4 = (r4) + (0x1f8u);
    { u32 _a = (r12 + 0xd0u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x18u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r12 + 0xd8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x20u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r12 + 0xe0u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x28u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r12 + 0xe8u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x30u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r12 + 0xf0u); _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    { u32 _a = (r1 + 0x38u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r1) + (0x40u);
    r2 = (r0) + (0xe00u);
    { u32 _b = r3;
    r3 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0xe00u);
    r4 = (r2) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r12);
    }
    r3 = (r1) + (0x48u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r1) + (0x50u);
    r4 = (r2) + (0x10u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r1) + (0x58u);
    r4 = (r2) + (0x18u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r1) + (0x60u);
    r4 = (r2) + (0x20u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r1) + (0x68u);
    r4 = (r2) + (0x28u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r1) + (0x70u);
    r4 = (r2) + (0x30u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r1) + (0x78u);
    r4 = (r2) + (0x38u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    r3 = (r1) + (0x80u);
    r4 = (r2) + (0x40u);
    { u32 _b = r3;
    r0 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r3);
    }
    { u32 _a = (r1 + 0x88u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r2 + 0x48u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bc35c, 100)
extern "C" u32 __h18_lift_003bc35c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bc35c");
extern "C" u32 __h18_lift_003bc35c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x0u;
    r0 = 0x3u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r5 = r0;
    if (N != V) { goto L_003bc394; }
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_003bc39c; }
L_003bc394:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003bc39c:;
    r0 = 0x433158u;
    r1 = r4;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003897ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (r4) + ((r4 << 1u)); }
    if (Z) { r0 = (r5) + ((r0 << 5u)); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bc3c0, 176)
extern "C" u32 __h18_lift_003bc3c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bc3c0");
extern "C" u32 __h18_lift_003bc3c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x2u;
    r0 = r1;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r5 = r0;
    if (N != V) { goto L_003bc418; }
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { goto L_003bc418; }
    r0 = 0x433158u;
    r1 = r4;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0022add0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = r0; }
    if (Z) { r0 = ((r4 << 3u)) - (r4); }
    if (Z) { r5 = (r5) + ((r0 << 2u)); }
L_003bc418:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_003bc464; }
L_003bc424:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bc458; }
    r0 = __h18_call_002b087c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003bc458; }
    r0 = _cfg_rd8((r0 + 0x3u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003bc458; }
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003bc458:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_003bc424; }
L_003bc464:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bca9c, 100)
extern "C" u32 __h18_lift_003bca9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bca9c");
extern "C" u32 __h18_lift_003bca9c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x1u;
    r0 = 0x2u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r6 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r5 = r0;
    if (N != V) { goto L_003bcad4; }
    r0 = r6;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_003bcadc; }
L_003bcad4:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003bcadc:;
    r0 = 0x433158u;
    r1 = r4;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00389378(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = ((r4 << 4u)) - (r4); }
    if (Z) { r0 = (r5) + ((r0 << 2u)); }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bf2cc, 320)
extern "C" u32 __h18_lift_003bf2cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003bf2cc");
extern "C" u32 __h18_lift_003bf2cc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = (r0) + (0x4400u);
    r1 = (r1) + (0xacu);
    r4 = r0;
    r1 = _cfg_rd32(r1);
    r1 = (r1) & (0x20u);
    r0 = r1; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003bf30c; }
    r4 = (r4) + (0x2000u);
    r4 = (r4) + (0xf30u);
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (C) { r0 = 0x2u; }
    if (C) { _cfg_wr32(r4, r0); }
    goto L_003bf3f0;
L_003bf30c:;
    r0 = 0x44a0u;
    r0 = _cfg_rd32((r0 + r4));
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (Z) { _cfg_logic_f((r0) & (0x40000u), N, Z); }
    if (Z) { _cfg_logic_f((r0) & (0x400000u), N, Z); }
    if (!Z) { goto L_003bf3f8; }
    r1 = _cfg_rd32((r4 + 0xc0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003bf340; }
    r0 = 0x44b7u;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (C) { goto L_003bf3f8; }
L_003bf340:;
    r2 = (r4) + (0x100u);
    r0 = _cfg_rd16((r2 + 0x1au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bf368; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003bf3d8; }
    r1 = _cfg_rd32((r4 + 0xc4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003bf3ec; }
    goto L_003bf3f8;
L_003bf368:;
    r6 = (r4) + (0x4400u);
    r6 = (r6) + (0xa8u);
    r5 = _cfg_rd16((r2 + 0x18u));
    r0 = _cfg_rd32(r6);
    r0 = (r0) & (0x20000000u);
    r0 = (r0) | (r5); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003bf3f4; }
    r0 = 0x63u;
    r0 = __h18_call_0023ec3c(r0, r1, r2, r3);
    r1 = 0x44b5u;
    r2 = _cfg_rd32(r6);
    r1 = _cfg_rd8((r1 + r4));
    _cfg_logic_f((r2) & (0x20000000u), N, Z);
    if (!Z) { r0 = (~(0x0u)); }
    r1 = (r1) + ((r1 << 1u));
    r1 = (r1) + (r5);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N == V) { goto L_003bf3f8; }
    r0 = (r4) + (0x144u);
    r2 = 0x1u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_00253634(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003bf3f4; }
    r1 = _cfg_rd32((r4 + 0xc0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003bf3e0; }
L_003bf3d8:;
    _cfg_wr32((r4 + 0xc0u), r0);
    goto L_003bf3f0;
L_003bf3e0:;
    r1 = _cfg_rd32((r4 + 0xc4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003bf3f8; }
L_003bf3ec:;
    _cfg_wr32((r4 + 0xc4u), r0);
L_003bf3f0:;
    r0 = 0x1u;
L_003bf3f4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003bf3f8:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003bf40c, 616)
extern "C" u32 __h18_lift_003bf40c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003bf40c");
extern "C" u32 __h18_lift_003bf40c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((r0 + 0xe0u));
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    if (!Z) { goto L_003bf460; }
    r0 = 0x44a0u;
    r0 = _cfg_rd32((r0 + r7));
    _cfg_logic_f((r0) & (0x40000u), N, Z);
    _cfg_wr32((sp + 0x4u), r0);
    if (!Z) { goto L_003bf44c; }
    r0 = 0x44a8u;
    r0 = _cfg_rd32((r0 + r7));
    _cfg_logic_f((r0) & (0x400000u), N, Z);
    if (Z) { goto L_003bf458; }
L_003bf44c:;
    sp = (sp) + (0xcu);
    r0 = 0x64u;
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
L_003bf458:;
    _cfg_logic_f((r0) & (0x800000u), N, Z);
    if (Z) { goto L_003bf46c; }
L_003bf460:;
    sp = (sp) + (0xcu);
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
    return r0;
L_003bf46c:;
    r0 = 0x1fc0u;
    r1 = 0x44b6u;
    r4 = _cfg_rd32((r0 + r7));
    r0 = 0x0u;
    r8 = r0;
    r1 = _cfg_rd8((r1 + r7));
    r5 = r0;
    r9 = r0;
    _cfg_wr32(sp, r1);
    r1 = _cfg_rd32(r4);
    r10 = r0;
    r11 = r0;
    _cfg_logic_f((r1) & (0x1u), N, Z);
    r6 = r0;
    if (Z) { goto L_003bf4c0; }
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (!Z) { goto L_003bf4c0; }
    r1 = (r4) + (0x100u);
    r6 = 0x1u;
    r0 = _cfg_rd16s((r1 + 0xc2u));
    r5 = _cfg_rd16s((r1 + 0xc4u));
L_003bf4c0:;
    r2 = _cfg_rd32((r4 + 0x288u));
    r1 = (r4) + (0x288u);
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_003bf4f0; }
    _cfg_logic_f((r2) & (0x40u), N, Z);
    if (!Z) { goto L_003bf4f0; }
    r1 = (r1) + (0x100u);
    r6 = (r6) + (0x1u);
    r2 = _cfg_rd16s((r1 + 0xc2u));
    r1 = _cfg_rd16s((r1 + 0xc4u));
    r0 = (r0) + (r2);
    r5 = (r5) + (r1);
L_003bf4f0:;
    r2 = _cfg_rd32((r4 + 0x510u));
    r1 = (r4) + (0x510u);
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_003bf520; }
    _cfg_logic_f((r2) & (0x40u), N, Z);
    if (!Z) { goto L_003bf520; }
    r1 = (r1) + (0x100u);
    r6 = (r6) + (0x1u);
    r2 = _cfg_rd16s((r1 + 0xc2u));
    r1 = _cfg_rd16s((r1 + 0xc4u));
    r0 = (r0) + (r2);
    r5 = (r5) + (r1);
L_003bf520:;
    r2 = _cfg_rd32((r4 + 0x798u));
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x398u);
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_003bf554; }
    _cfg_logic_f((r2) & (0x40u), N, Z);
    if (!Z) { goto L_003bf554; }
    r1 = (r1) + (0x100u);
    r6 = (r6) + (0x1u);
    r2 = _cfg_rd16s((r1 + 0xc2u));
    r1 = _cfg_rd16s((r1 + 0xc4u));
    r0 = (r0) + (r2);
    r5 = (r5) + (r1);
L_003bf554:;
    r1 = r6;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x8u), r0);
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r6 = r0;
    r5 = 0x0u;
    r0 = 0x4u;
L_003bf578:;
    r1 = (r0) + ((r0 << 4u));
    r1 = (r1) + ((r0 << 6u));
    r1 = (r4) + ((r1 << 3u));
    r2 = _cfg_rd32(r1);
    _cfg_logic_f((r2) & (0x1u), N, Z);
    if (Z) { goto L_003bf5b0; }
    _cfg_logic_f((r2) & (0x40u), N, Z);
    if (!Z) { goto L_003bf5b0; }
    r1 = (r1) + (0x100u);
    r5 = (r5) + (0x1u);
    r2 = _cfg_rd16s((r1 + 0xc2u));
    r1 = _cfg_rd16s((r1 + 0xc4u));
    r8 = (r8) + (r2);
    r9 = (r9) + (r1);
L_003bf5b0:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x36u, N, Z, C, V);
    if (N != V) { goto L_003bf578; }
    r1 = r5;
    r0 = r8;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r4 = r0;
    r1 = r5;
    r0 = r9;
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = (r6) - (r0);
    r0 = (r0) + ((r0 >> 31u));
    r1 = (r1) - (r4);
    r4 = (r1) + (_cfg_asr32(r0, 1u));
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = 0x1u;
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (!Z) { r10 = 0x0u; }
    r0 = r7;
    r0 = __h18_call_0027e964(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(sp);
    r1 = (r4) + (r10);
    if (N == V) { r11 = (~(0x31u)); }
    r0 = (r0) + ((r0 << 2u));
    r0 = (r1) + ((r0 << 1u));
    r0 = (r0) + (r11);
    r4 = (r0) + (0x32u);
    r0 = __h18_call_00297688(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003bf64c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003bf644; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003bf654; }
L_003bf644:;
    r4 = 0x0u;
    goto L_003bf65c;
L_003bf64c:;
    r4 = 0x64u;
    goto L_003bf65c;
L_003bf654:;
    (void)_cfg_sub_f(r4, 0x64u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003bf64c; }
L_003bf65c:;
    sp = (sp) + (0xcu);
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

// DECOMP_FUNC(0x003c05b8, 140)
extern "C" u32 __h18_lift_003c05b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c05b8");
extern "C" u32 __h18_lift_003c05b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r7 = r0;
    r4 = r1;
    r5 = r2;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = 0x44a0u;
    r1 = _cfg_rd32((r1 + r0));
    _cfg_logic_f((r1) & (0x40u), N, Z);
    if (Z) { _cfg_logic_f((r1) & (0x100u), N, Z); }
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_003c0638; }
    r1 = 0x2240u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r6 = _cfg_rd32((r1 + r0));
    if (N != V) { goto L_003c0618; }
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    _cfg_wr32((sp + 0x8u), r4);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r3 = r6;
    r2 = r7;
    r1 = 0x0u;
    r0 = 0x1u;
    goto L_003c0634;
L_003c0618:;
    r0 = (~(0x0u));
    r1 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
    r3 = r6;
    r2 = r7;
    r0 = r1;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
L_003c0634:;
    r0 = __h18_call_0022a640(r0, r1, r2, r3);
L_003c0638:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c1974, 536)
extern "C" u32 __h18_lift_003c1974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003c1974");
extern "C" u32 __h18_lift_003c1974(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r4 = r1;
    r3 = _cfg_rd32((r1 + 0x54u));
    _cfg_logic_f((r3) & (0x1u), N, Z);
    if (Z) { r0 = r3; }
    if (Z) { goto L_003c19d8; }
    r1 = 0x1e98u;
    r0 = 0x0u;
    r2 = _cfg_rd32((r1 + r5));
L_003c199c:;
    r1 = (r0) + ((r0 << 2u));
    r1 = (r1) + ((r0 << 6u));
    r1 = (r2) + ((r1 << 2u));
    r12 = _cfg_rd32((r1 + 0x50u));
    _cfg_logic_f((r12) & (0x1u), N, Z);
    if (Z) { goto L_003c19c0; }
    r1 = _cfg_rd32((r1 + 0x54u));
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { goto L_003c1b7c; }
L_003c19c0:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x6du, N, Z, C, V);
    if (N != V) { goto L_003c199c; }
    r0 = (r3) & ~(0x1u);
    r0 = (r0) | (0x12u);
    _cfg_wr32((r4 + 0x54u), r0);
L_003c19d8:;
    _cfg_logic_f((r0) & (0x2u), N, Z);
    r8 = 0x0u;
    if (Z) { goto L_003c1b5c; }
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_003c1a3c; }
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_0027dd20(r0, r1, r2, r3);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16s((r4 + 0x62u));
    if (N != V) { r6 = 0x0u; }
    r0 = r5;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r6 = (r0) + ((r6 << 2u));
    r0 = r5;
    r1 = _cfg_rd32((r6 + 0xcu));
    r0 = __h18_call_00339404(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x54u));
    if (Z) { goto L_003c1a84; }
    r1 = (r0) | (0x300u);
    _cfg_wr32((r4 + 0x54u), r1);
L_003c1a30:;
    r0 = _cfg_rd32((r4 + 0x54u));
    r0 = (r0) & ~(0x10u);
    _cfg_wr32((r4 + 0x54u), r0);
L_003c1a3c:;
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_0027dd20(r0, r1, r2, r3);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = _cfg_rd16s((r4 + 0x62u));
    if (N != V) { r6 = 0x0u; }
    r0 = r5;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r6 = (r0) + ((r6 << 2u));
    r7 = r0;
    r1 = _cfg_rd32((r6 + 0xcu));
    r0 = r5;
    r0 = __h18_call_0027dc58(r0, r1, r2, r3);
    r9 = r0;
    r0 = _cfg_rd32((r4 + 0x54u));
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { goto L_003c1ac0; }
    goto L_003c1aec;
L_003c1a84:;
    r1 = (r0) & ~(0x300u);
    _cfg_wr32((r4 + 0x54u), r1);
    r0 = _cfg_rd32((r6 + 0xcu));
    r1 = 0x1u;
    r0 = __h18_call_00294334(r0, r1, r2, r3);
    r1 = r0;
    r0 = r5;
    r0 = __h18_call_00339444(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0xcu));
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r0 = r5;
    r0 = __h18_call_0033854c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003c1a30;
L_003c1ac0:;
    r0 = r9;
    r0 = __h18_call_00295300(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003c1b5c; }
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = (r0) | (0x100u);
    _cfg_wr32((r4 + 0x54u), r1);
    r1 = 0x7u;
    r0 = r9;
    r0 = __h18_call_0029423c(r0, r1, r2, r3);
L_003c1aec:;
    r0 = _cfg_rd32((r4 + 0x54u));
    _cfg_logic_f((r0) & (0x200u), N, Z);
    if (!Z) { goto L_003c1b20; }
    r0 = r9;
    r0 = __h18_call_00295284(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003c1b5c; }
    r0 = r9;
    r0 = __h18_call_0023fce0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x54u));
    r1 = (r0) | (0x200u);
    _cfg_wr32((r4 + 0x54u), r1);
L_003c1b20:;
    r0 = 0x439ca8u;
    r1 = _cfg_rd16((r7 + 0x2u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003af3fc(r0, r1, r2, r3);
    r2 = _cfg_rd32((r6 + 0xcu));
    r6 = 0x435d18u;
    r1 = r4;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_003db814(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = r4;
    r0 = __h18_call_003db2ec(r0, r1, r2, r3);
    r1 = r4;
    r0 = r5;
    r0 = __h18_call_003c0d08(r0, r1, r2, r3);
L_003c1b5c:;
    r0 = _cfg_rd32((r4 + 0x54u));
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_003c1b7c; }
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (!Z) { goto L_003c1b7c; }
    _cfg_wr32((r4 + 0x48u), r8);
    r4 = (r4 + 0x48u);
    r0 = (r0) & ~(0x4u);
    _cfg_wr32((r4 + 0xcu), r0);
L_003c1b7c:;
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

// DECOMP_FUNC(0x003c23c4, 372)
extern "C" u32 __h18_lift_003c23c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003c23c4");
extern "C" u32 __h18_lift_003c23c4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0xcu);
    r5 = r0;
    r4 = r1;
    r6 = 0x0u;
    r0 = sp;
    r0 = __h18_call_003eb294(r0, r1, r2, r3);
    r11 = _cfg_rd16s((r5 + 0x4u));
    r0 = 0x3e7u;
    r1 = 0x0u;
    _cfg_wr16(sp, r11);
    r7 = _cfg_rd16s((r5 + 0x6u));
    (void)_cfg_sub_f(r11, r0, N, Z, C, V);
    _cfg_wr16((sp + 0x2u), r7);
    r8 = _cfg_rd16s((r5 + 0x8u));
    _cfg_wr16((sp + 0x4u), r8);
    r9 = _cfg_rd16s((r5 + 0xau));
    _cfg_wr16((sp + 0x6u), r9);
    r10 = _cfg_rd16s((r5 + 0xcu));
    _cfg_wr16((sp + 0x8u), r10);
    if (N == V) { _cfg_wr8(r4, r1); }
    r2 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r7, r0, N, Z, C, V);
    if (N == V) { _cfg_wr8((r4 + 0x1u), r1); }
    r3 = _cfg_rd8((r4 + 0x1u));
    (void)_cfg_sub_f(r8, r0, N, Z, C, V);
    if (N == V) { _cfg_wr8((r4 + 0x2u), r1); }
    r2 = (r2) + (r3);
    r3 = _cfg_rd8((r4 + 0x2u));
    (void)_cfg_sub_f(r9, r0, N, Z, C, V);
    if (N == V) { _cfg_wr8((r4 + 0x3u), r1); }
    r2 = (r2) + (r3);
    r3 = _cfg_rd8((r4 + 0x3u));
    (void)_cfg_sub_f(r10, r0, N, Z, C, V);
    if (N == V) { _cfg_wr8((r4 + 0x4u), r1); }
    r1 = _cfg_rd8((r4 + 0x4u));
    r0 = (r3) + (r2);
    r0 = (r0) + (r1);
    r0 = (r0) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (C && !Z) { r0 = (r11) + (0x1u); }
    if (C && !Z) { _cfg_wr16(sp, r0); }
    if (C && !Z) { goto L_003c2500; }
    r2 = _cfg_rd8((r4 + 0x1u));
    r6 = 0x1u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = (r1) + (r2);
    if (!Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (C && !Z) { r0 = (r7) + (0x1u); }
    if (C && !Z) { _cfg_wr16((sp + 0x2u), r0); }
    if (C && !Z) { goto L_003c2500; }
    r2 = _cfg_rd8((r4 + 0x2u));
    r6 = 0x2u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = (r1) + (r2);
    if (!Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (C && !Z) { r0 = (r8) + (0x1u); }
    if (C && !Z) { _cfg_wr16((sp + 0x4u), r0); }
    if (C && !Z) { goto L_003c2500; }
    r2 = _cfg_rd8((r4 + 0x3u));
    r6 = 0x3u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = (r1) + (r2);
    if (!Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (C && !Z) { r0 = (r9) + (0x1u); }
    if (C && !Z) { _cfg_wr16((sp + 0x6u), r0); }
    if (C && !Z) { goto L_003c2500; }
    r2 = _cfg_rd8((r4 + 0x4u));
    r6 = 0x4u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r1 = (r1) + (r2);
    if (!Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (C && !Z) { r0 = (r10) + (0x1u); }
    if (!C || Z) { r6 = 0x5u; }
    if (C && !Z) { _cfg_wr16((sp + 0x8u), r0); }
L_003c2500:;
    r1 = _cfg_rd16(sp);
    r0 = (r6) & (0xffu);
    _cfg_wr16((r5 + 0x4u), r1);
    r1 = _cfg_rd16((sp + 0x2u));
    _cfg_wr16((r5 + 0x6u), r1);
    r1 = _cfg_rd16((sp + 0x4u));
    _cfg_wr16((r5 + 0x8u), r1);
    r1 = _cfg_rd16((sp + 0x6u));
    _cfg_wr16((r5 + 0xau), r1);
    r1 = _cfg_rd16((sp + 0x8u));
    _cfg_wr16((r5 + 0xcu), r1);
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

extern "C" u32 __h18_call_002c0e84(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetDefaultTable18Payload"); // 0x002c0e84
extern "C" u32 __h18_call_002c0e34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c0e34"); // 0x002c0e34
extern "C" u32 __h18_call_002c0c04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0c04"); // 0x002c0c04
extern "C" u32 __h18_call_002c0c5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0c5c"); // 0x002c0c5c
extern "C" u32 __h18_call_00111968(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00111968"); // 0x00111968
extern "C" u32 __h18_call_002c0bcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0bcc"); // 0x002c0bcc
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
// DECOMP_FUNC(0x003c2818, 696)
extern "C" u32 __h18_lift_003c2818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003c2818");
extern "C" u32 __h18_lift_003c2818(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002c0e84(r0, r1, r2, r3);
    r8 = r0;
    r0 = __h18_call_002c0e34(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (!Z && (N == V)) { r10 = 0x0u; }
    _cfg_wr32((sp + 0x8u), r0);
    if (Z || (N != V)) { goto L_003c2abc; }
L_003c2840:;
    r0 = (r5) + ((r5 << 2u));
    r1 = (r0) + ((r5 << 5u));
    r0 = (r8) + ((r1 << 2u));
    r7 = _cfg_rd8((r8 + (r1 << 2u)));
    r6 = _cfg_rd8((r0 + 0x1u));
    r4 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c2878; }
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_003c2880; }
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    if (Z) { r4 = 0x1u; }
    goto L_003c2880;
L_003c2878:;
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    if (Z) { r4 = 0x6u; }
L_003c2880:;
    r2 = r4;
    r1 = r7;
    r0 = r6;
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x3u));
    _cfg_wr16(r0, r10);
    _cfg_wr8((r0 + 0x2u), r10);
    r1 = (r1) & ~(0x3fu);
    _cfg_wr8((r0 + 0x3u), r1);
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r6 = r4;
    r0 = __h18_call_002c0c5c(r0, r1, r2, r3);
    r7 = r0;
    r2 = r6;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    r4 = r0;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x2u), r10); }
    r0 = _cfg_rd8((r4 + 0x3u));
    r1 = (r0) & (0x1fu);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!C || Z) { goto L_003c28f4; }
    r1 = (r0) - (0x1u);
    r0 = (r0) & ~(0x1fu);
    r1 = (r1) & (0x1fu);
    r0 = (r0) | (r1);
    _cfg_wr8((r4 + 0x3u), r0);
    goto L_003c2aac;
L_003c28f4:;
    r0 = (r0) & ~(0x1fu);
    _cfg_wr8((r4 + 0x3u), r0);
    r2 = r6;
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = __h18_call_00111968(r0, r1, r2, r3);
    r1 = (r7) + ((r7 << 1u));
    r9 = _cfg_rd16(r4);
    r1 = (r0) + ((r1 << 1u));
    r11 = (r1) + (0x4u);
    r1 = _cfg_rd16((r1 + 0x6u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r9 = 0x0u; }
    if (Z) { goto L_003c2a00; }
    (void)_cfg_sub_f(r1, 0x3e8u, N, Z, C, V);
    if (C) { goto L_003c2954; }
    r0 = 0x63u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r1 = _cfg_rd16((r11 + 0x2u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C || Z) { goto L_003c2a00; }
    r0 = _cfg_rd16(r11);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r9 = r0; }
    goto L_003c2a00;
L_003c2954:;
    r3 = 0x4189u;
    r2 = _cfg_rd8((r4 + 0x2u));
    r3 = (r1) * (r3);
    r1 = 0x1u;
    r3 = (r3) + (0x4100u);
    r3 = (r3) + (0x89u);
    r3 = (r3 >> 24u);
    r12 = (r3) - (0x1u);
    r1 = (((r12) & 0xFFu) >= 32u ? 0u : ((r1) << ((r12) & 31u)));
    _cfg_logic_f((r2) & (r1), N, Z);
    _cfg_wr32((sp + 0xcu), r1);
    if (!Z) { goto L_003c2a00; }
    r2 = (r7) + (0x1u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (Z || (N != V)) { goto L_003c29d8; }
    lr = (~(0x7cu));
    r7 = (r3) + (0x1u);
    lr = (r3) * (lr);
    r1 = (r7) + ((r7 << 1u));
    r12 = (r3) + ((r3 << 1u));
    r0 = (r0) + (0x6u);
    r7 = ((r7 << 7u)) - (r1);
    r12 = ((r3 << 7u)) - (r12);
L_003c29b4:;
    r3 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r3, (r12 << 3u), N, Z, C, V);
    if (Z || (N != V)) { goto L_003c29cc; }
    (void)_cfg_sub_f(r3, (r7 << 3u), N, Z, C, V);
    if (N != V) { r6 = (r6) + ((lr << 3u)); }
    if (N != V) { r6 = (r6) + (r3); }
L_003c29cc:;
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x6u);
    if (!Z) { goto L_003c29b4; }
L_003c29d8:;
    r0 = 0x63u;
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (C) { goto L_003c2a00; }
    r1 = _cfg_rd8((r4 + 0x2u));
    r0 = _cfg_rd32((sp + 0xcu));
    r9 = _cfg_rd16(r11);
    r0 = (r0) | (r1);
    _cfg_wr8((r4 + 0x2u), r0);
L_003c2a00:;
    r0 = 0x668u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c2a5c; }
    r0 = 0x1d7u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003c2a5c; }
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c2a40; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003c2a50; }
    goto L_003c2a5c;
L_003c2a40:;
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003c2a74; }
    goto L_003c2a5c;
L_003c2a50:;
    r0 = _cfg_rd32((sp + 0x4u));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_003c2a74; }
L_003c2a5c:;
    r0 = _cfg_rd16(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c2a88; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c2a90; }
    goto L_003c2aac;
L_003c2a74:;
    r0 = _cfg_rd8((r4 + 0x3u));
    _cfg_wr16(r4, r10);
    _cfg_wr8((r4 + 0x2u), r10);
    r0 = (r0) & ~(0x3fu);
    goto L_003c2aa8;
L_003c2a88:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c2aac; }
L_003c2a90:;
    _cfg_wr16(r4, r9);
    r0 = _cfg_rd16((r11 + 0x4u));
    r1 = _cfg_rd8((r4 + 0x3u));
    r0 = (r0) & (0x1fu);
    r1 = (r1) & ~(0x1fu);
    r0 = (r0) | (r1);
L_003c2aa8:;
    _cfg_wr8((r4 + 0x3u), r0);
L_003c2aac:;
    r0 = _cfg_rd32((sp + 0x8u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (N != V) { goto L_003c2840; }
L_003c2abc:;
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


// DECOMP_FUNC(0x003c3118, 76)
extern "C" u32 __h18_lift_003c3118(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003c3118");
extern "C" u32 __h18_lift_003c3118(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd16s((r0 + 0x56u));
    r1 = _cfg_rd16s((r0 + 0x54u));
    sp = (sp) - (0x10u);
    r12 = 0x1u;
    r3 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r4 = r3;
    r3 = _cfg_rd16s((r0 + 0x58u));
    r12 = _cfg_rd32((r0 + 0x50u));
    r0 = (r0 + 0x50u);
    r0 = (r0) + (0xcu);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = r12;
    r0 = __h18_call_0026adcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x1u; }
    sp = (sp) + (0x10u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c31b4, 92)
extern "C" u32 __h18_lift_003c31b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c31b4");
extern "C" u32 __h18_lift_003c31b4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r2 = r0;
    r1 = 0x0u;
    r0 = r1;
L_003c31d0:;
    r3 = (r2) + (r0);
    r3 = (r3) + (0x9000u);
    r3 = _cfg_rd8s((r3 + 0xf0u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (N != V) { goto L_003c31f4; }
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    r1 = (r1) + (0x1u);
    if (N != V) { goto L_003c31d0; }
L_003c31f4:;
    r0 = 0x910bu;
    r0 = _cfg_rd8((r0 + r4));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { r0 = 0x1u; }
    if (N == V) { r0 = 0x0u; }
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c859c, 64)
extern "C" u32 __h18_lift_003c859c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c859c");
extern "C" u32 __h18_lift_003c859c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r0 = (r0) + (0x600u);
    r1 = _cfg_rd16((r0 + 0x8u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (Z) { goto L_003c85d4; }
    r1 = _cfg_rd16((r0 + 0xau));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = _cfg_rd16((r0 + 0xcu)); }
    if (Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd16((r0 + 0xeu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = 0x1u; }
    if (!Z) { goto L_003c85d8; }
L_003c85d4:;
    r0 = 0x0u;
L_003c85d8:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c8608, 72)
extern "C" u32 __h18_lift_003c8608(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c8608");
extern "C" u32 __h18_lift_003c8608(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r0 = __h18_call_002b6e78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c8648; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003c8644; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003c8648; }
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r0 = __h18_call_0022a0c4(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x2u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003c8648; }
L_003c8644:;
    r4 = 0x1u;
L_003c8648:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c8650, 272)
extern "C" u32 __h18_lift_003c8650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c8650");
extern "C" u32 __h18_lift_003c8650(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r4 = r0;
    r6 = (~(0x0u));
    r0 = 0x0u;
L_003c8668:;
    r1 = (r4) + ((r0 << 1u));
    r1 = (r1) + (0x600u);
    r1 = _cfg_rd16((r1 + 0xau));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_003c8698; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x76u));
    r0 = r5;
    r0 = __h18_call_002eea2c(r0, r1, r2, r3);
    r6 = r0;
    /* nop */
    goto L_003c86a4;
L_003c8698:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003c8668; }
L_003c86a4:;
    r1 = 0x604u;
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_002b6d94(r0, r1, r2, r3);
    r1 = (r4) + (0x600u);
    r2 = 0x4b1u;
    _cfg_wr16((r1 + 0x4u), r5);
    _cfg_wr16((r1 + 0x6u), r6);
    _cfg_wr16((r4 + 0x46u), r2);
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) & (0x7fu);
    _cfg_wr8((r4 + 0x48u), r1);
    r1 = _cfg_rd16((r0 + 0x14u));
    _cfg_wr16(r4, r1);
    r2 = _cfg_rd16((r0 + 0x16u));
    _cfg_wr16((r4 + 0x2u), r2);
    r3 = _cfg_rd16((r0 + 0x18u));
    _cfg_wr16((r4 + 0x4u), r3);
    r12 = _cfg_rd16((r0 + 0x1cu));
    _cfg_wr16((r4 + 0x8u), r12);
    r5 = _cfg_rd16((r0 + 0x1eu));
    _cfg_wr16((r4 + 0xau), r5);
    r6 = _cfg_rd16((r0 + 0x20u));
    _cfg_wr16((r4 + 0xcu), r6);
    r0 = _cfg_rd16((r0 + 0x1au));
    _cfg_wr16((r4 + 0x6u), r0);
    _cfg_wr16((r4 + 0x1cu), r1);
    _cfg_wr16((r4 + 0xeu), r1);
    _cfg_wr16((r4 + 0x1eu), r2);
    _cfg_wr16((r4 + 0x10u), r2);
    _cfg_wr16((r4 + 0x20u), r3);
    _cfg_wr16((r4 + 0x12u), r3);
    _cfg_wr16((r4 + 0x24u), r12);
    _cfg_wr16((r4 + 0x16u), r12);
    _cfg_wr16((r4 + 0x26u), r5);
    _cfg_wr16((r4 + 0x18u), r5);
    _cfg_wr16((r4 + 0x28u), r6);
    _cfg_wr16((r4 + 0x1au), r6);
    _cfg_wr16((r4 + 0x22u), r0);
    _cfg_wr16((r4 + 0x14u), r0);
    _cfg_wr16((r4 + 0x2au), r1);
    _cfg_wr16((r4 + 0x2cu), r2);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c8760, 144)
extern "C" u32 __h18_lift_003c8760(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c8760");
extern "C" u32 __h18_lift_003c8760(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c87d4; }
    r0 = (r0) + (0x600u);
    r0 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c87d4; }
    r0 = (r4) + (0x600u);
    r1 = _cfg_rd16((r0 + 0x6u));
    r0 = _cfg_rd16s((r0 + 0x4u));
    r0 = __h18_call_002b6d94(r0, r1, r2, r3);
    r0 = (r0) + ((r5 << 1u));
    r1 = _cfg_rd16(sp);
    r2 = _cfg_rd16((r0 + 0x24u));
    r1 = (r1) & (0xfc00u);
    r2 = (r2) & ~(0xfc00u);
    r1 = (r1) | (r2);
    _cfg_wr16(sp, r1);
    r2 = _cfg_rd16((r0 + 0x24u));
    r0 = (r1) & ~(0xfc00u);
    r1 = (r2) & (0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16(sp, r0);
    goto L_003c87e4;
L_003c87d4:;
    r1 = r4;
    r2 = r5;
    r0 = sp;
    r0 = __h18_call_0022e4e8(r0, r1, r2, r3);
L_003c87e4:;
    r0 = _cfg_rd16(sp);
    r0 = (r0) & ~(0xfc00u);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c881c, 56)
extern "C" u32 __h18_lift_003c881c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c881c");
extern "C" u32 __h18_lift_003c881c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r0 = __h18_call_002b6e78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_003c884c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003c884c; }
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r0 = __h18_call_0022a0c4(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0xau));
L_003c884c:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c8854, 144)
extern "C" u32 __h18_lift_003c8854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_003c8854");
extern "C" u32 __h18_lift_003c8854(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x46u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c88c8; }
    r0 = (r0) + (0x600u);
    r0 = _cfg_rd16((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c88c8; }
    r0 = (r4) + (0x600u);
    r1 = _cfg_rd16((r0 + 0x6u));
    r0 = _cfg_rd16s((r0 + 0x4u));
    r0 = __h18_call_002b6d94(r0, r1, r2, r3);
    r0 = (r0) + ((r5 << 1u));
    r1 = _cfg_rd16(sp);
    r2 = _cfg_rd16((r0 + 0x24u));
    r1 = (r1) & (0xfc00u);
    r2 = (r2) & ~(0xfc00u);
    r1 = (r1) | (r2);
    _cfg_wr16(sp, r1);
    r2 = _cfg_rd16((r0 + 0x24u));
    r0 = (r1) & ~(0xfc00u);
    r1 = (r2) & (0xfc00u);
    r0 = (r0) | (r1);
    _cfg_wr16(sp, r0);
    goto L_003c88d8;
L_003c88c8:;
    r1 = r4;
    r2 = r5;
    r0 = sp;
    r0 = __h18_call_0022e4e8(r0, r1, r2, r3);
L_003c88d8:;
    r0 = _cfg_rd16(sp);
    r0 = (r0 >> 10u);
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c88e4, 404)
extern "C" u32 __h18_lift_003c88e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c88e4");
extern "C" u32 __h18_lift_003c88e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r0) + (0x600u);
    r1 = 0x0u;
    r2 = _cfg_rd16((r0 + 0xau));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r2 = _cfg_rd16((r0 + 0xcu));
    r0 = _cfg_rd16((r0 + 0xeu));
    if (!Z) { r1 = 0x1u; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (0x1u); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (0x1u); }
    r0 = (r1) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0x0u;
L_003c8930:;
    r1 = (r4) + ((r0 << 1u));
    r1 = (r1) + (0x600u);
    r1 = _cfg_rd16((r1 + 0xau));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c8950; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) - (0x1u); }
    if (Z) { goto L_003c8960; }
L_003c8950:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003c8930; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_003c8960:;
    r5 = 0x60au;
    r0 = (r4) + ((r0 << 1u));
    r5 = _cfg_rd16s((r0 + r5));
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r4 = r0;
    r6 = (~(0x0u));
    r0 = 0x0u;
L_003c897c:;
    r1 = (r4) + ((r0 << 1u));
    r1 = (r1) + (0x600u);
    r1 = _cfg_rd16((r1 + 0xau));
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!Z) { goto L_003c89ac; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r1 = _cfg_rd8((r0 + 0x76u));
    r0 = r5;
    r0 = __h18_call_002eea2c(r0, r1, r2, r3);
    r6 = r0;
    /* nop */
    goto L_003c89b8;
L_003c89ac:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (N != V) { goto L_003c897c; }
L_003c89b8:;
    r1 = 0x604u;
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_002b6d94(r0, r1, r2, r3);
    r1 = (r4) + (0x600u);
    r2 = 0x4b1u;
    _cfg_wr16((r1 + 0x4u), r5);
    _cfg_wr16((r1 + 0x6u), r6);
    _cfg_wr16((r4 + 0x46u), r2);
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = (r1) & (0x7fu);
    _cfg_wr8((r4 + 0x48u), r1);
    r1 = _cfg_rd16((r0 + 0x14u));
    _cfg_wr16(r4, r1);
    r2 = _cfg_rd16((r0 + 0x16u));
    _cfg_wr16((r4 + 0x2u), r2);
    r3 = _cfg_rd16((r0 + 0x18u));
    _cfg_wr16((r4 + 0x4u), r3);
    r12 = _cfg_rd16((r0 + 0x1cu));
    _cfg_wr16((r4 + 0x8u), r12);
    r5 = _cfg_rd16((r0 + 0x1eu));
    _cfg_wr16((r4 + 0xau), r5);
    r6 = _cfg_rd16((r0 + 0x20u));
    _cfg_wr16((r4 + 0xcu), r6);
    r0 = _cfg_rd16((r0 + 0x1au));
    _cfg_wr16((r4 + 0x6u), r0);
    _cfg_wr16((r4 + 0x1cu), r1);
    _cfg_wr16((r4 + 0xeu), r1);
    _cfg_wr16((r4 + 0x1eu), r2);
    _cfg_wr16((r4 + 0x10u), r2);
    _cfg_wr16((r4 + 0x20u), r3);
    _cfg_wr16((r4 + 0x12u), r3);
    _cfg_wr16((r4 + 0x24u), r12);
    _cfg_wr16((r4 + 0x16u), r12);
    _cfg_wr16((r4 + 0x26u), r5);
    _cfg_wr16((r4 + 0x18u), r5);
    _cfg_wr16((r4 + 0x28u), r6);
    _cfg_wr16((r4 + 0x1au), r6);
    _cfg_wr16((r4 + 0x22u), r0);
    _cfg_wr16((r4 + 0x14u), r0);
    _cfg_wr16((r4 + 0x2au), r1);
    _cfg_wr16((r4 + 0x2cu), r2);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c8aa8, 56)
extern "C" u32 __h18_lift_003c8aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c8aa8");
extern "C" u32 __h18_lift_003c8aa8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r0 = __h18_call_002b6e78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_003c8ad8; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003c8ad8; }
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r0 = __h18_call_0022a0c4(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0xcu));
L_003c8ad8:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c8ae0, 56)
extern "C" u32 __h18_lift_003c8ae0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003c8ae0");
extern "C" u32 __h18_lift_003c8ae0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r0 = __h18_call_002b6e78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (Z) { goto L_003c8b10; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_003c8b10; }
    r0 = __h18_call_002b6e60(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
    r0 = __h18_call_0022a0c4(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0xeu));
L_003c8b10:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c8b18, 144)
extern "C" u32 __h18_lift_003c8b18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c8b18");
extern "C" u32 __h18_lift_003c8b18(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r2;
    r0 = __h18_call_0022a0ac(r0, r1, r2, r3);
    r4 = _cfg_rd8((r0 + 0x1u));
    r0 = _cfg_rd16((r6 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd16((r5 + 0x46u));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd8((r7 + 0x2u));
    (void)_cfg_sub_f(r1, 0x23u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd8((r0 + 0x2u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x23u, N, Z, C, V); }
    r0 = _cfg_rd16((r6 + 0x44u));
    if (Z) { r4 = (((r4 >> 1u)) >= 32u ? 0u : ((r4) >> (((r4 >> 1u)) & 31u))); }
    _cfg_logic_f((r0) & (0x2u), N, Z);
    r0 = _cfg_rd16((r5 + 0x44u));
    r0 = (r0) & (0x2u);
    if (Z) { goto L_003c8b80; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c8b88; }
    r0 = 0xaaabu;
    r0 = (r4) * (r0);
    r4 = (((r0 >> 17u)) >= 32u ? 0u : ((r4) >> (((r0 >> 17u)) & 31u)));
    goto L_003c8b8c;
L_003c8b80:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c8b8c; }
L_003c8b88:;
    r4 = (((r4 >> 1u)) >= 32u ? 0u : ((r4) >> (((r4 >> 1u)) & 31u)));
L_003c8b8c:;
    r0 = (r4) - (0x1u);
    r0 = ((r0) & 0xFFFFu);
    r0 = __h18_call_002c0bcc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c8ba8, 400)
extern "C" u32 __h18_lift_003c8ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c8ba8");
extern "C" u32 __h18_lift_003c8ba8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[1680];
    _cfg_zero_sp(sp_buf, 1680u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 1680));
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
    sp = (sp) - (0x610u);
    r0 = 0x0u;
    r5 = r2;
    _cfg_wr32((r2 + 0x4cu), r0);
    _cfg_wr32((r2 + 0x50u), r0);
    _cfg_wr32((r2 + 0x54u), r0);
    _cfg_wr32((r2 + 0x58u), r0);
    _cfg_wr32((r2 + 0x5cu), r0);
    _cfg_wr32((r2 + 0x60u), r0);
    _cfg_wr32((r2 + 0x64u), r0);
    _cfg_wr32((r2 + 0x68u), r0);
    _cfg_wr32((r2 + 0x6cu), r0);
    _cfg_wr32((r2 + 0x70u), r0);
    _cfg_wr32((r2 + 0x74u), r0);
    _cfg_wr32((r2 + 0x78u), r0);
    _cfg_wr32((r2 + 0x7cu), r0);
    _cfg_wr32((r2 + 0x80u), r0);
    _cfg_wr32((r5 + 0x84u), r0);
    r7 = r1;
    _cfg_wr32((r5 + 0x88u), r0);
    r1 = 0x500u;
    r0 = (r5) + (0x8cu);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r6 = 0x0u;
    r9 = sp;
    r8 = (r5) + (0x8cu);
L_003c8c14:;
    r0 = (r7) + ((r6 << 1u));
    r2 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c8d04; }
    r0 = (r7) + (r6);
    r0 = _cfg_rd8((r0 + 0x1au));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003c8c48; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_003c8c5c; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003c8c78; }
    goto L_003c8c88;
L_003c8c48:;
    r0 = r2;
    r0 = __h18_call_002b0824(r0, r1, r2, r3);
    r4 = r0;
    /* nop/hint */
    goto L_003c8c88;
L_003c8c5c:;
    r4 = r9;
    r1 = r9;
    r0 = r2;
    r0 = __h18_call_0029da10(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003c8c88;
L_003c8c78:;
    r1 = r9;
    r0 = r2;
    r0 = __h18_call_0029df14(r0, r1, r2, r3);
    r4 = r9;
L_003c8c88:;
    r0 = 0x0u;
L_003c8c8c:;
    r1 = (r5) + (r0);
    r2 = (r4) + (r0);
    r3 = _cfg_rd8((r1 + 0x4cu));
    r12 = _cfg_rd8((r2 + 0x4cu));
    r0 = (r0) + (0x2u);
    (void)_cfg_sub_f(r0, 0x40u, N, Z, C, V);
    r3 = (r3) | (r12);
    _cfg_wr8((r1 + 0x4cu), r3);
    r3 = _cfg_rd8((r1 + 0x4du));
    r2 = _cfg_rd8((r2 + 0x4du));
    r2 = (r2) | (r3);
    _cfg_wr8((r1 + 0x4du), r2);
    if (N != V) { goto L_003c8c8c; }
    r0 = 0x0u;
L_003c8cc4:;
    r1 = (r4) + (r0);
    r2 = (r5) + (r0);
    r1 = _cfg_rd8((r1 + 0x8cu));
    r3 = _cfg_rd8((r2 + 0x8cu));
    r0 = (r0) + (0x1u);
    r1 = (r1) + (r3);
    (void)_cfg_sub_f(r1, 0xffu, N, Z, C, V);
    if (!Z && (N == V)) { r1 = 0xffu; }
    (void)_cfg_sub_f(r0, 0x500u, N, Z, C, V);
    _cfg_wr8((r2 + 0x8cu), r1);
    if (N != V) { goto L_003c8cc4; }
    r1 = _cfg_rd16((r4 + 0x46u));
    r0 = _cfg_rd8((r1 + r8));
    (void)_cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (!C) { r0 = (r0) + (0x1u); }
    if (!C) { _cfg_wr8((r1 + r8), r0); }
L_003c8d04:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0xcu, N, Z, C, V);
    if (N != V) { goto L_003c8c14; }
    r0 = _cfg_rd16(r7);
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = _cfg_rd16((r0 + 0x38u));
    r0 = r5;
    r0 = __h18_call_0024be90(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_0029c950(r0, r1, r2, r3);
    sp = (sp) + (0x610u);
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

// DECOMP_FUNC(0x003c8d38, 168)
extern "C" u32 __h18_lift_003c8d38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003c8d38");
extern "C" u32 __h18_lift_003c8d38(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x38u);
    r0 = r1;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_003c8dd4; }
    r0 = _cfg_rd16((r4 + 0x36u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c8d68; }
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003c8dd4; }
L_003c8d68:;
    r0 = _cfg_rd16((r4 + 0x34u));
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_003c8dc8; }
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_003c8da4; }
    r0 = (r0 >> 1u);
    r1 = sp;
    r0 = __h18_call_002883bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c8dd4; }
    r0 = _cfg_rd16((sp + 0x2eu));
    _cfg_logic_f((r0) & (0xfcu), N, Z);
    if (Z) { goto L_003c8dd4; }
    goto L_003c8dc8;
L_003c8da4:;
    r0 = _cfg_rd16(r4);
    r1 = sp;
    r0 = __h18_call_002883bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003c8dd4; }
    r0 = _cfg_rd16((sp + 0x2eu));
    _cfg_logic_f((r0) & (0xfcu), N, Z);
    if (Z) { goto L_003c8dd4; }
L_003c8dc8:;
    sp = (sp) + (0x38u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_003c8dd4:;
    sp = (sp) + (0x38u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
}

// DECOMP_FUNC(0x003c8de0, 20)
extern "C" u32 camp_func_003c8de0(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>((a0 + 0x118u)) = static_cast<u8>(a1);
    *reinterpret_cast<u16*>((0x11au + a0)) = static_cast<u16>(a2);
    return a0;
}
