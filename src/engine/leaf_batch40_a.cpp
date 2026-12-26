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

extern "C" u32 __h18_call_00234304(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00234304"); // 0x00234304
extern "C" u32 __h18_call_002344c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002344c4"); // 0x002344c4
extern "C" u32 __h18_call_002345f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002345f0"); // 0x002345f0
extern "C" u32 __h18_call_002345fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002345fc"); // 0x002345fc
extern "C" u32 __h18_call_0023466c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023466c"); // 0x0023466c
extern "C" u32 __h18_call_00262ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_00262ac0"); // 0x00262ac0
extern "C" u32 __h18_call_002a1578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a1578"); // 0x002a1578
extern "C" u32 __h18_call_002a308c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a308c"); // 0x002a308c
extern "C" u32 __h18_call_002a3098(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a3098"); // 0x002a3098
extern "C" u32 __h18_call_002b4d64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b4d64"); // 0x002b4d64
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c6c00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c6c00"); // 0x002c6c00
extern "C" u32 __h18_call_00352974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00352974"); // 0x00352974
extern "C" u32 __h18_call_0038c0fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("aocIcon_func_0038c0fc"); // 0x0038c0fc
extern "C" u32 __h18_call_003df544(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003df544"); // 0x003df544
extern "C" u32 __h18_call_003df868(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003df868"); // 0x003df868
extern "C" u32 __h18_call_003df874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003df874"); // 0x003df874
extern "C" u32 __h18_call_003dfa00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003dfa00"); // 0x003dfa00
extern "C" u32 __h18_call_003dfa7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003dfa7c"); // 0x003dfa7c


extern "C" u32 __h18_call_0022f9c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022f9c8"); // 0x0022f9c8
extern "C" u32 __h18_call_0022fbc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0022fbc0"); // 0x0022fbc0
extern "C" u32 __h18_call_0022fc8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fc8c"); // 0x0022fc8c
extern "C" u32 __h18_call_0022fc98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fc98"); // 0x0022fc98
extern "C" u32 __h18_call_0022fcc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fcc8"); // 0x0022fcc8
extern "C" u32 __h18_call_0022fcf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fcf8"); // 0x0022fcf8
extern "C" u32 __h18_call_0022fd54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fd54"); // 0x0022fd54
extern "C" u32 __h18_call_0023046c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0023046c"); // 0x0023046c
extern "C" u32 __h18_call_002305c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002305c8"); // 0x002305c8
extern "C" u32 __h18_call_00230680(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00230680"); // 0x00230680
extern "C" u32 __h18_call_002306ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002306ec"); // 0x002306ec
extern "C" u32 __h18_call_00230a90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00230a90"); // 0x00230a90
extern "C" u32 __h18_call_00230aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00230aa8"); // 0x00230aa8
extern "C" u32 __h18_call_002329dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002329dc"); // 0x002329dc
extern "C" u32 __h18_call_00232a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00232a48"); // 0x00232a48
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_002338c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_002338c4"); // 0x002338c4
extern "C" u32 __h18_call_0023e55c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023e55c"); // 0x0023e55c
extern "C" u32 __h18_call_00241e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00241e74"); // 0x00241e74
extern "C" u32 __h18_call_00256750(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00256750"); // 0x00256750
extern "C" u32 __h18_call_0025b988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025b988"); // 0x0025b988
extern "C" u32 __h18_call_0026a86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a86c"); // 0x0026a86c
extern "C" u32 __h18_call_0026a904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026a904"); // 0x0026a904
extern "C" u32 __h18_call_00276550(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00276550"); // 0x00276550
extern "C" u32 __h18_call_002840b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002840b8"); // 0x002840b8
extern "C" u32 __h18_call_0029957c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029957c"); // 0x0029957c
extern "C" u32 __h18_call_00299974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00299974"); // 0x00299974
extern "C" u32 __h18_call_0029a020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a020"); // 0x0029a020
extern "C" u32 __h18_call_0029a25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029a25c"); // 0x0029a25c
extern "C" u32 __h18_call_0029a2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2b0"); // 0x0029a2b0
extern "C" u32 __h18_call_0029ccf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029ccf8"); // 0x0029ccf8
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_0029ec14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ec14"); // 0x0029ec14
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a37a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a37a4"); // 0x002a37a4
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae16c"); // 0x002ae16c
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002ae64c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002ae64c"); // 0x002ae64c
extern "C" u32 __h18_call_002b03b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b03b0"); // 0x002b03b0
extern "C" u32 __h18_call_002b43b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b43b0"); // 0x002b43b0
extern "C" u32 __h18_call_002b4454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4454"); // 0x002b4454
extern "C" u32 __h18_call_002b4fb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4fb0"); // 0x002b4fb0
extern "C" u32 __h18_call_002b71f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b71f8"); // 0x002b71f8
extern "C" u32 __h18_call_002b777c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b777c"); // 0x002b777c
extern "C" u32 __h18_call_002c0000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c0000"); // 0x002c0000
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0c04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c0c04"); // 0x002c0c04
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_00343e10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00343e10"); // 0x00343e10
extern "C" u32 __h18_call_003a04a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003a04a0"); // 0x003a04a0
extern "C" u32 __h18_call_003a6640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a6640"); // 0x003a6640
extern "C" u32 __h18_call_003a6694(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003a6694"); // 0x003a6694


extern "C" u32 __h18_call_002a5078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002a5078"); // 0x002a5078
extern "C" u32 __h18_call_002ad6d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ad6d8"); // 0x002ad6d8


extern "C" u32 __h18_call_00138330(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00138330"); // 0x00138330
extern "C" u32 __h18_call_001384b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001384b8"); // 0x001384b8
extern "C" u32 __h18_call_00138b38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00138b38"); // 0x00138b38
extern "C" u32 __h18_call_00138c30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00138c30"); // 0x00138c30
extern "C" u32 __h18_call_0014ec68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdModel_func_0014ec68"); // 0x0014ec68
extern "C" u32 __h18_call_002a9498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a9498"); // 0x002a9498
extern "C" u32 __h18_call_002b2814(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdList_func_002b2814"); // 0x002b2814
extern "C" u32 __h18_call_002b288c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b288c"); // 0x002b288c
extern "C" u32 __h18_call_002b2928(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMdlManager_func_002b2928"); // 0x002b2928
extern "C" u32 __h18_call_002b2b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdModel_func_002b2b78"); // 0x002b2b78
extern "C" u32 __h18_call_002b2ccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2ccc"); // 0x002b2ccc
extern "C" u32 __h18_call_002b2cec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b2cec"); // 0x002b2cec
extern "C" u32 __h18_call_002b2d48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2d48"); // 0x002b2d48


extern "C" u32 __h18_call_002c31e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31e8"); // 0x002c31e8
extern "C" u32 __h18_call_002c3290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3290"); // 0x002c3290


extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_00198e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00198e7c"); // 0x00198e7c
extern "C" u32 __h18_call_0019de0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0019de0c"); // 0x0019de0c
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_001ad1d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ad1d8"); // 0x001ad1d8
extern "C" u32 __h18_call_001dd86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dd86c"); // 0x001dd86c
extern "C" u32 __h18_call_001dd938(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001dd938"); // 0x001dd938
extern "C" u32 __h18_call_001ee114(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ee114"); // 0x001ee114
extern "C" u32 __h18_call_001ee1d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ee1d0"); // 0x001ee1d0
extern "C" u32 __h18_call_001ee2f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ee2f0"); // 0x001ee2f0
extern "C" u32 __h18_call_00202f58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00202f58"); // 0x00202f58
extern "C" u32 __h18_call_00203078(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00203078"); // 0x00203078
extern "C" u32 __h18_call_00203198(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00203198"); // 0x00203198
extern "C" u32 __h18_call_00223fa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00223fa0"); // 0x00223fa0
extern "C" u32 __h18_call_0023cd5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0023cd5c"); // 0x0023cd5c
extern "C" u32 __h18_call_0023ce64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023ce64"); // 0x0023ce64
extern "C" u32 __h18_call_0023f440(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023f440"); // 0x0023f440
extern "C" u32 __h18_call_0023f518(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023f518"); // 0x0023f518
extern "C" u32 __h18_call_00241e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00241e74"); // 0x00241e74
extern "C" u32 __h18_call_0024d7d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024d7d0"); // 0x0024d7d0
extern "C" u32 __h18_call_00254c6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00254c6c"); // 0x00254c6c
extern "C" u32 __h18_call_0025b988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025b988"); // 0x0025b988
extern "C" u32 __h18_call_0026e910(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0026e910"); // 0x0026e910
extern "C" u32 __h18_call_0026e9c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0026e9c4"); // 0x0026e9c4
extern "C" u32 __h18_call_0027375c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027375c"); // 0x0027375c
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_00286834(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00286834"); // 0x00286834
extern "C" u32 __h18_call_00289654(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289654"); // 0x00289654
extern "C" u32 __h18_call_00289770(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289770"); // 0x00289770
extern "C" u32 __h18_call_002897dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002897dc"); // 0x002897dc
extern "C" u32 __h18_call_002897fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002897fc"); // 0x002897fc
extern "C" u32 __h18_call_00289810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289810"); // 0x00289810
extern "C" u32 __h18_call_00289870(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289870"); // 0x00289870
extern "C" u32 __h18_call_00289924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289924"); // 0x00289924
extern "C" u32 __h18_call_00289984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289984"); // 0x00289984
extern "C" u32 __h18_call_002899c4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002899c4"); // 0x002899c4
extern "C" u32 __h18_call_00289a18(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289a18"); // 0x00289a18
extern "C" u32 __h18_call_00289a28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289a28"); // 0x00289a28
extern "C" u32 __h18_call_00289a38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289a38"); // 0x00289a38
extern "C" u32 __h18_call_00289a48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289a48"); // 0x00289a48
extern "C" u32 __h18_call_00289a58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289a58"); // 0x00289a58
extern "C" u32 __h18_call_00289ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289ac0"); // 0x00289ac0
extern "C" u32 __h18_call_00289ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289ae8"); // 0x00289ae8
extern "C" u32 __h18_call_00289b4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("CommonBg_func_00289b4c"); // 0x00289b4c
extern "C" u32 __h18_call_00289f00(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289f00"); // 0x00289f00
extern "C" u32 __h18_call_00289fc0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("unite_func_00289fc0"); // 0x00289fc0
extern "C" u32 __h18_call_00289fdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289fdc"); // 0x00289fdc
extern "C" u32 __h18_call_0028a04c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028a04c"); // 0x0028a04c
extern "C" u32 __h18_call_0028a0bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028a0bc"); // 0x0028a0bc
extern "C" u32 __h18_call_0028a338(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a338"); // 0x0028a338
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_0028d974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ButtonHelp_Init"); // 0x0028d974
extern "C" u32 __h18_call_0028df0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028df0c"); // 0x0028df0c
extern "C" u32 __h18_call_0028f914(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028f914"); // 0x0028f914
extern "C" u32 __h18_call_0029066c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029066c"); // 0x0029066c
extern "C" u32 __h18_call_00291018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291018"); // 0x00291018
extern "C" u32 __h18_call_002912ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002912ac"); // 0x002912ac
extern "C" u32 __h18_call_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291a5c"); // 0x00291a5c
extern "C" u32 __h18_call_00291be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291be8"); // 0x00291be8
extern "C" u32 __h18_call_00292ae8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00292ae8"); // 0x00292ae8
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00297004(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297004"); // 0x00297004
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_002972f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("scrScriptProcess_func_002972f8"); // 0x002972f8
extern "C" u32 __h18_call_002994b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002994b4"); // 0x002994b4
extern "C" u32 __h18_call_0029a2b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2b0"); // 0x0029a2b0
extern "C" u32 __h18_call_0029d8fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029d8fc"); // 0x0029d8fc
extern "C" u32 __h18_call_0029eba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029eba8"); // 0x0029eba8
extern "C" u32 __h18_call_0029ebf8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029ebf8"); // 0x0029ebf8
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a5a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a5a54"); // 0x002a5a54
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002aa7f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aa7f4"); // 0x002aa7f4
extern "C" u32 __h18_call_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae16c"); // 0x002ae16c
extern "C" u32 __h18_call_002aec80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aec80"); // 0x002aec80
extern "C" u32 __h18_call_002b03b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b03b0"); // 0x002b03b0
extern "C" u32 __h18_call_002b2ccc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2ccc"); // 0x002b2ccc
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0128"); // 0x002c0128
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c0ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c0ba8"); // 0x002c0ba8
extern "C" u32 __h18_call_002c0e4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetRowCount"); // 0x002c0e4c
extern "C" u32 __h18_call_002c0e9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetPayloadData"); // 0x002c0e9c
extern "C" u32 __h18_call_002c0ec4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Tbb_GetGlobalSubTable"); // 0x002c0ec4
extern "C" u32 __h18_call_002c1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1abc"); // 0x002c1abc
extern "C" u32 __h18_call_002c1b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1b64"); // 0x002c1b64
extern "C" u32 __h18_call_002c1ca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c1ca0"); // 0x002c1ca0
extern "C" u32 __h18_call_002c1d3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1d3c"); // 0x002c1d3c
extern "C" u32 __h18_call_002c1de4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c1de4"); // 0x002c1de4
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c2bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2bd0"); // 0x002c2bd0
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4450(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c4450"); // 0x002c4450
extern "C" u32 __h18_call_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c45b8"); // 0x002c45b8
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdSequence_func_002c59b8"); // 0x002c59b8
extern "C" u32 __h18_call_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c5e2c"); // 0x002c5e2c
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002cba20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002cba20"); // 0x002cba20
extern "C" u32 __h18_call_002ccb78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002ccb78"); // 0x002ccb78
extern "C" u32 __h18_call_002e1fb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002e1fb4"); // 0x002e1fb4
extern "C" u32 __h18_call_002f5988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002f5988"); // 0x002f5988
extern "C" u32 __h18_call_0031bfcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0031bfcc"); // 0x0031bfcc
extern "C" u32 __h18_call_0031ecb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0031ecb0"); // 0x0031ecb0
extern "C" u32 __h18_call_00328578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00328578"); // 0x00328578
extern "C" u32 __h18_call_00335484(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00335484"); // 0x00335484
extern "C" u32 __h18_call_00335600(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00335600"); // 0x00335600
extern "C" u32 __h18_call_003897ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003897ac"); // 0x003897ac
extern "C" u32 __h18_call_003add54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003add54"); // 0x003add54


extern "C" u32 __h18_call_00152af8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00152af8"); // 0x00152af8
extern "C" u32 __h18_call_00254c6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00254c6c"); // 0x00254c6c
extern "C" u32 __h18_call_002637b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002637b4"); // 0x002637b4
extern "C" u32 __h18_call_0026394c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("PlaceWin_IsActive"); // 0x0026394c
extern "C" u32 __h18_call_00263e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00263e48"); // 0x00263e48
extern "C" u32 __h18_call_002872a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002872a4"); // 0x002872a4
extern "C" u32 __h18_call_00287990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287990"); // 0x00287990
extern "C" u32 __h18_call_0029a2d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0029a2d0"); // 0x0029a2d0
extern "C" u32 __h18_call_0029bdb4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029bdb4"); // 0x0029bdb4
extern "C" u32 __h18_call_0029c56c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029c56c"); // 0x0029c56c
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a06dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a06dc"); // 0x002a06dc
extern "C" u32 __h18_call_002a0790(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a0790"); // 0x002a0790
extern "C" u32 __h18_call_002a0c54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a0c54"); // 0x002a0c54
extern "C" u32 __h18_call_002a5a54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a5a54"); // 0x002a5a54
extern "C" u32 __h18_call_002a7604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7604"); // 0x002a7604
extern "C" u32 __h18_call_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a7aa0"); // 0x002a7aa0
extern "C" u32 __h18_call_002ae16c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ae16c"); // 0x002ae16c
extern "C" u32 __h18_call_002ae18c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ae18c"); // 0x002ae18c
extern "C" u32 __h18_call_002b2d48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b2d48"); // 0x002b2d48
extern "C" u32 __h18_call_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c0ac8"); // 0x002c0ac8
extern "C" u32 __h18_call_002c1774(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1774"); // 0x002c1774
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c1ffc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c1ffc"); // 0x002c1ffc
extern "C" u32 __h18_call_002c20a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c20a8"); // 0x002c20a8
extern "C" u32 __h18_call_002f5070(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002f5070"); // 0x002f5070


extern "C" u32 __h18_call_00150b50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00150b50"); // 0x00150b50
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700


extern "C" u32 __h18_call_0015c434(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015c434"); // 0x0015c434
extern "C" u32 __h18_call_002a21b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a21b8"); // 0x002a21b8
extern "C" u32 __h18_call_002bd448(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bd448"); // 0x002bd448
extern "C" u32 __h18_call_002c31bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c31bc"); // 0x002c31bc


extern "C" u32 __h18_call_00288380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00288380"); // 0x00288380
extern "C" u32 __h18_call_002b5b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b5b44"); // 0x002b5b44
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002c5468(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5468"); // 0x002c5468
extern "C" u32 __h18_call_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c5ff4"); // 0x002c5ff4


extern "C" u32 __h18_call_00141968(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00141968"); // 0x00141968
extern "C" u32 __h18_call_00141984(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00141984"); // 0x00141984
extern "C" u32 __h18_call_0014be3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014be3c"); // 0x0014be3c
extern "C" u32 __h18_call_0014be88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014be88"); // 0x0014be88
extern "C" u32 __h18_call_0014bfb0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014bfb0"); // 0x0014bfb0
extern "C" u32 __h18_call_0014bfdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014bfdc"); // 0x0014bfdc
extern "C" u32 __h18_call_0014f7ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014f7ec"); // 0x0014f7ec
extern "C" u32 __h18_call_0014f8b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014f8b8"); // 0x0014f8b8
extern "C" u32 __h18_call_0014f8c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014f8c8"); // 0x0014f8c8
extern "C" u32 __h18_call_0014fc3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014fc3c"); // 0x0014fc3c
extern "C" u32 __h18_call_002acb8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002acb8c"); // 0x002acb8c
extern "C" u32 __h18_call_002bf75c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf75c"); // 0x002bf75c


extern "C" u32 __h18_call_002b9708(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002b9708"); // 0x002b9708
extern "C" u32 __h18_call_002ba46c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002ba46c"); // 0x002ba46c
extern "C" u32 __h18_call_002c3ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c3ba8"); // 0x002c3ba8


extern "C" u32 __h18_call_0023a478(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a478"); // 0x0023a478
extern "C" u32 __h18_call_0023a4e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a4e4"); // 0x0023a4e4
extern "C" u32 __h18_call_0023a50c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a50c"); // 0x0023a50c
extern "C" u32 __h18_call_0023a54c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a54c"); // 0x0023a54c
extern "C" u32 __h18_call_0023a620(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023a620"); // 0x0023a620


extern "C" u32 __h18_call_00132b10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00132b10"); // 0x00132b10
extern "C" u32 __h18_call_00132be0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00132be0"); // 0x00132be0
extern "C" u32 __h18_call_0014154c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014154c"); // 0x0014154c
extern "C" u32 __h18_call_0014178c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014178c"); // 0x0014178c
extern "C" u32 __h18_call_001417b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_001417b8"); // 0x001417b8
extern "C" u32 __h18_call_00141940(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00141940"); // 0x00141940
extern "C" u32 __h18_call_0014ce9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014ce9c"); // 0x0014ce9c
extern "C" u32 __h18_call_0014d290(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014d290"); // 0x0014d290
extern "C" u32 __h18_call_0014d390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d390"); // 0x0014d390
extern "C" u32 __h18_call_0014d404(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d404"); // 0x0014d404
extern "C" u32 __h18_call_00152218(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00152218"); // 0x00152218
extern "C" u32 __h18_call_00152298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00152298"); // 0x00152298
extern "C" u32 __h18_call_00155ef4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155ef4"); // 0x00155ef4
extern "C" u32 __h18_call_00159f40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00159f40"); // 0x00159f40
extern "C" u32 __h18_call_0015a420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a420"); // 0x0015a420
extern "C" u32 __h18_call_0015a48c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0015a48c"); // 0x0015a48c
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_002215a0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002215a0"); // 0x002215a0
extern "C" u32 __h18_call_002273ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("nn_sdk_func_002273ac"); // 0x002273ac
extern "C" u32 __h18_call_002273e0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002273e0"); // 0x002273e0
extern "C" u32 __h18_call_002283b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002283b4"); // 0x002283b4
extern "C" u32 __h18_call_00228b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00228b30"); // 0x00228b30
extern "C" u32 __h18_call_00236420(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236420"); // 0x00236420
extern "C" u32 __h18_call_00236454(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00236454"); // 0x00236454
extern "C" u32 __h18_call_002364b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002364b0"); // 0x002364b0
extern "C" u32 __h18_call_00237f10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237f10"); // 0x00237f10
extern "C" u32 __h18_call_00238c44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00238c44"); // 0x00238c44
extern "C" u32 __h18_call_0023db14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023db14"); // 0x0023db14
extern "C" u32 __h18_call_0023f640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023f640"); // 0x0023f640
extern "C" u32 __h18_call_0023f65c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0023f65c"); // 0x0023f65c
extern "C" u32 __h18_call_0023f8f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023f8f8"); // 0x0023f8f8
extern "C" u32 __h18_call_0023fc3c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0023fc3c"); // 0x0023fc3c
extern "C" u32 __h18_call_0023fd38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0023fd38"); // 0x0023fd38
extern "C" u32 __h18_call_00240158(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00240158"); // 0x00240158
extern "C" u32 __h18_call_00240578(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00240578"); // 0x00240578
extern "C" u32 __h18_call_00240618(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00240618"); // 0x00240618
extern "C" u32 __h18_call_002407a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002407a8"); // 0x002407a8
extern "C" u32 __h18_call_002409dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002409dc"); // 0x002409dc
extern "C" u32 __h18_call_00240ac0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00240ac0"); // 0x00240ac0
extern "C" u32 __h18_call_0024abd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0024abd0"); // 0x0024abd0
extern "C" u32 __h18_call_00254a64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00254a64"); // 0x00254a64
extern "C" u32 __h18_call_00257bf0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00257bf0"); // 0x00257bf0
extern "C" u32 __h18_call_00259a38(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00259a38"); // 0x00259a38
extern "C" u32 __h18_call_0025b920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0025b920"); // 0x0025b920
extern "C" u32 __h18_call_0026ad50(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026ad50"); // 0x0026ad50
extern "C" u32 __h18_call_0026d810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026d810"); // 0x0026d810
extern "C" u32 __h18_call_0026f174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f174"); // 0x0026f174
extern "C" u32 __h18_call_0026f3f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026f3f8"); // 0x0026f3f8
extern "C" u32 __h18_call_0026f460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026f460"); // 0x0026f460
extern "C" u32 __h18_call_0026f474(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026f474"); // 0x0026f474
extern "C" u32 __h18_call_0026fa70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0026fa70"); // 0x0026fa70
extern "C" u32 __h18_call_00270298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00270298"); // 0x00270298
extern "C" u32 __h18_call_0027dbfc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027dbfc"); // 0x0027dbfc
extern "C" u32 __h18_call_0027e5fc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e5fc"); // 0x0027e5fc
extern "C" u32 __h18_call_0027e628(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e628"); // 0x0027e628
extern "C" u32 __h18_call_0027e668(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e668"); // 0x0027e668
extern "C" u32 __h18_call_0027e92c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0027e92c"); // 0x0027e92c
extern "C" u32 __h18_call_00282e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00282e54"); // 0x00282e54
extern "C" u32 __h18_call_00287a68(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287a68"); // 0x00287a68
extern "C" u32 __h18_call_00288380(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00288380"); // 0x00288380
extern "C" u32 __h18_call_00289924(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289924"); // 0x00289924
extern "C" u32 __h18_call_0028a5d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028a5d0"); // 0x0028a5d0
extern "C" u32 __h18_call_0028ab8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("Camp_Calc"); // 0x0028ab8c
extern "C" u32 __h18_call_0028fde4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0028fde4"); // 0x0028fde4
extern "C" u32 __h18_call_00291018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291018"); // 0x00291018
extern "C" u32 __h18_call_00291140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291140"); // 0x00291140
extern "C" u32 __h18_call_00291154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291154"); // 0x00291154
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_002954b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002954b8"); // 0x002954b8
extern "C" u32 __h18_call_002954cc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002954cc"); // 0x002954cc
extern "C" u32 __h18_call_00295904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295904"); // 0x00295904
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_00297674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297674"); // 0x00297674
extern "C" u32 __h18_call_00297704(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297704"); // 0x00297704
extern "C" u32 __h18_call_0029bf90(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029bf90"); // 0x0029bf90
extern "C" u32 __h18_call_0029ea14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ea14"); // 0x0029ea14
extern "C" u32 __h18_call_0029ec6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0029ec6c"); // 0x0029ec6c
extern "C" u32 __h18_call_0029f088(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f088"); // 0x0029f088
extern "C" u32 __h18_call_002a2db4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a2db4"); // 0x002a2db4
extern "C" u32 __h18_call_002a2ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a2ddc"); // 0x002a2ddc
extern "C" u32 __h18_call_002a4db0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a4db0"); // 0x002a4db0
extern "C" u32 __h18_call_002a6d94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002a6d94"); // 0x002a6d94
extern "C" u32 __h18_call_002a7c04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7c04"); // 0x002a7c04
extern "C" u32 __h18_call_002a7d80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7d80"); // 0x002a7d80
extern "C" u32 __h18_call_002a7e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a7e08"); // 0x002a7e08
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a08"); // 0x002a8a08
extern "C" u32 __h18_call_002a8a1c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a8a1c"); // 0x002a8a1c
extern "C" u32 __h18_call_002aac10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aac10"); // 0x002aac10
extern "C" u32 __h18_call_002ac614(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac614"); // 0x002ac614
extern "C" u32 __h18_call_002ac6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac6d0"); // 0x002ac6d0
extern "C" u32 __h18_call_002aca0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aca0c"); // 0x002aca0c
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002ae650(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002ae650"); // 0x002ae650
extern "C" u32 __h18_call_002ae818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002ae818"); // 0x002ae818
extern "C" u32 __h18_call_002aec80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002aec80"); // 0x002aec80
extern "C" u32 __h18_call_002b4854(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b4854"); // 0x002b4854
extern "C" u32 __h18_call_002b492c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b492c"); // 0x002b492c
extern "C" u32 __h18_call_002b6700(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6700"); // 0x002b6700
extern "C" u32 __h18_call_002b6e78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e78"); // 0x002b6e78
extern "C" u32 __h18_call_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b8b78"); // 0x002b8b78
extern "C" u32 __h18_call_002b93f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b93f0"); // 0x002b93f0
extern "C" u32 __h18_call_002bb988(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bb988"); // 0x002bb988
extern "C" u32 __h18_call_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bce48"); // 0x002bce48
extern "C" u32 __h18_call_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c"); // 0x002bd25c
extern "C" u32 __h18_call_002bd348(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd348"); // 0x002bd348
extern "C" u32 __h18_call_002bd4a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bd4a4"); // 0x002bd4a4
extern "C" u32 __h18_call_002be828(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002be828"); // 0x002be828
extern "C" u32 __h18_call_002bf85c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf85c"); // 0x002bf85c
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002c23f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("AsdMemory_func_002c23f8"); // 0x002c23f8
extern "C" u32 __h18_call_002c2ba4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2ba4"); // 0x002c2ba4
extern "C" u32 __h18_call_002c2bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2bd0"); // 0x002c2bd0
extern "C" u32 __h18_call_002c2be8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c2be8"); // 0x002c2be8
extern "C" u32 __h18_call_002c3714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002c3714"); // 0x002c3714
extern "C" u32 __h18_call_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3a24"); // 0x002c3a24
extern "C" u32 __h18_call_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3aa8"); // 0x002c3aa8
extern "C" u32 __h18_call_002c3b44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002c3b44"); // 0x002c3b44
extern "C" u32 __h18_call_002c3b88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b88"); // 0x002c3b88
extern "C" u32 __h18_call_002c3b98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c3b98"); // 0x002c3b98
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4b30"); // 0x002c4b30
extern "C" u32 __h18_call_0031124c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0031124c"); // 0x0031124c
extern "C" u32 __h18_call_00334374(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00334374"); // 0x00334374
extern "C" u32 __h18_call_0033445c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0033445c"); // 0x0033445c
extern "C" u32 __h18_call_00334a6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00334a6c"); // 0x00334a6c
extern "C" u32 __h18_call_003400a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003400a4"); // 0x003400a4
extern "C" u32 __h18_call_00348dd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00348dd4"); // 0x00348dd4
extern "C" u32 __h18_call_0036a314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0036a314"); // 0x0036a314
extern "C" u32 __h18_call_0038b2d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038b2d0"); // 0x0038b2d0
extern "C" u32 __h18_call_0038bf40(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038bf40"); // 0x0038bf40
extern "C" u32 __h18_call_0038c094(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038c094"); // 0x0038c094
extern "C" u32 __h18_call_0038c3d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038c3d4"); // 0x0038c3d4
extern "C" u32 __h18_call_0038d3a4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038d3a4"); // 0x0038d3a4
extern "C" u32 __h18_call_0038d534(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038d534"); // 0x0038d534
extern "C" u32 __h18_call_0038d718(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038d718"); // 0x0038d718
extern "C" u32 __h18_call_0038e41c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0038e41c"); // 0x0038e41c
extern "C" u32 __h18_call_003bcb94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bcb94"); // 0x003bcb94
extern "C" u32 __h18_call_003be874(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003be874"); // 0x003be874
extern "C" u32 __h18_call_003bf798(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_003bf798"); // 0x003bf798
extern "C" u32 __h18_call_003e9ad8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e9ad8"); // 0x003e9ad8
extern "C" u32 __h18_call_003e9ba8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e9ba8"); // 0x003e9ba8
extern "C" u32 __h18_call_003e9e34(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e9e34"); // 0x003e9e34
extern "C" u32 __h18_call_003e9ff8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e9ff8"); // 0x003e9ff8
extern "C" u32 __h18_call_003ea084(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ea084"); // 0x003ea084
extern "C" u32 __h18_call_003ea174(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003ea174"); // 0x003ea174
extern "C" u32 __h18_call_003f73b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003f73b8"); // 0x003f73b8



extern "C" u32 __h18_call_0014c168(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014c168"); // 0x0014c168
extern "C" u32 __h18_call_0014c2d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014c2d0"); // 0x0014c2d0
extern "C" u32 __h18_call_0014d2e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d2e4"); // 0x0014d2e4
extern "C" u32 __h18_call_0014d314(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d314"); // 0x0014d314
extern "C" u32 __h18_call_0014d960(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d960"); // 0x0014d960
extern "C" u32 __h18_call_0014d9ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014d9ec"); // 0x0014d9ec
extern "C" u32 __h18_call_00152298(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00152298"); // 0x00152298
extern "C" u32 __h18_call_001522dc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001522dc"); // 0x001522dc
extern "C" u32 __h18_call_0015b5b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015b5b8"); // 0x0015b5b8
extern "C" u32 __h18_call_0015b79c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015b79c"); // 0x0015b79c
extern "C" u32 __h18_call_0015b8f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0015b8f8"); // 0x0015b8f8
extern "C" u32 __h18_call_0019dfbc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019dfbc"); // 0x0019dfbc
extern "C" u32 __h18_call_001ab8d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001ab8d8"); // 0x001ab8d8
extern "C" u32 __h18_call_001ab8ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_001ab8ec"); // 0x001ab8ec
extern "C" u32 __h18_call_001ad3bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001ad3bc"); // 0x001ad3bc
extern "C" u32 __h18_call_001d29c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("btlUnit_CheckPartyActive"); // 0x001d29c8
extern "C" u32 __h18_call_00201458(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00201458"); // 0x00201458
extern "C" u32 __h18_call_0020146c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0020146c"); // 0x0020146c
extern "C" u32 __h18_call_00224bf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00224bf4"); // 0x00224bf4
extern "C" u32 __h18_call_0022a60c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022a60c"); // 0x0022a60c
extern "C" u32 __h18_call_0022e8d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022e8d4"); // 0x0022e8d4
extern "C" u32 __h18_call_0022e9ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022e9ac"); // 0x0022e9ac
extern "C" u32 __h18_call_0022ebcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022ebcc"); // 0x0022ebcc
extern "C" u32 __h18_call_0022fe4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0022fe4c"); // 0x0022fe4c
extern "C" u32 __h18_call_002303c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002303c8"); // 0x002303c8
extern "C" u32 __h18_call_0023046c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0023046c"); // 0x0023046c
extern "C" u32 __h18_call_002313d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002313d4"); // 0x002313d4
extern "C" u32 __h18_call_002333d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002333d4"); // 0x002333d4
extern "C" u32 __h18_call_0023abd4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023abd4"); // 0x0023abd4
extern "C" u32 __h18_call_0023adc4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023adc4"); // 0x0023adc4
extern "C" u32 __h18_call_0023af8c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0023af8c"); // 0x0023af8c
extern "C" u32 __h18_call_00240ea4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00240ea4"); // 0x00240ea4
extern "C" u32 __h18_call_00249b0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00249b0c"); // 0x00249b0c
extern "C" u32 __h18_call_00249b54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00249b54"); // 0x00249b54
extern "C" u32 __h18_call_00249bac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00249bac"); // 0x00249bac
extern "C" u32 __h18_call_002508c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002508c0"); // 0x002508c0
extern "C" u32 __h18_call_0025779c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0025779c"); // 0x0025779c
extern "C" u32 __h18_call_00262498(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00262498"); // 0x00262498
extern "C" u32 __h18_call_00262648(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00262648"); // 0x00262648
extern "C" u32 __h18_call_00262664(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00262664"); // 0x00262664
extern "C" u32 __h18_call_00263194(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00263194"); // 0x00263194
extern "C" u32 __h18_call_00269e54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00269e54"); // 0x00269e54
extern "C" u32 __h18_call_0027dca0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dca0"); // 0x0027dca0
extern "C" u32 __h18_call_0027dd20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0027dd20"); // 0x0027dd20
extern "C" u32 __h18_call_0027e9e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e9e4"); // 0x0027e9e4
extern "C" u32 __h18_call_0027ea24(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027ea24"); // 0x0027ea24
extern "C" u32 __h18_call_00282b94(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00282b94"); // 0x00282b94
extern "C" u32 __h18_call_00282e6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00282e6c"); // 0x00282e6c
extern "C" u32 __h18_call_002840b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002840b8"); // 0x002840b8
extern "C" u32 __h18_call_00289640(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00289640"); // 0x00289640
extern "C" u32 __h18_call_0028c8a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0028c8a8"); // 0x0028c8a8
extern "C" u32 __h18_call_0028d974(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ButtonHelp_Init"); // 0x0028d974
extern "C" u32 __h18_call_0028df54(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_0028df54"); // 0x0028df54
extern "C" u32 __h18_call_00291018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291018"); // 0x00291018
extern "C" u32 __h18_call_0029111c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_0029111c"); // 0x0029111c
extern "C" u32 __h18_call_00291140(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291140"); // 0x00291140
extern "C" u32 __h18_call_00291154(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00291154"); // 0x00291154
extern "C" u32 __h18_call_002934d4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002934d4"); // 0x002934d4
extern "C" u32 __h18_call_00293c98(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00293c98"); // 0x00293c98
extern "C" u32 __h18_call_00295904(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295904"); // 0x00295904
extern "C" u32 __h18_call_00295e48(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e48"); // 0x00295e48
extern "C" u32 __h18_call_00295e74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295e74"); // 0x00295e74
extern "C" u32 __h18_call_00295fac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00295fac"); // 0x00295fac
extern "C" u32 __h18_call_00296f60(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00296f60"); // 0x00296f60
extern "C" u32 __h18_call_00297128(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_00297128"); // 0x00297128
extern "C" u32 __h18_call_002971e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002971e4"); // 0x002971e4
extern "C" u32 __h18_call_00297674(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00297674"); // 0x00297674
extern "C" u32 __h18_call_00299000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00299000"); // 0x00299000
extern "C" u32 __h18_call_00299558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00299558"); // 0x00299558
extern "C" u32 __h18_call_0029c660(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0029c660"); // 0x0029c660
extern "C" u32 __h18_call_0029cee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029cee4"); // 0x0029cee4
extern "C" u32 __h18_call_0029d8c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029d8c0"); // 0x0029d8c0
extern "C" u32 __h18_call_0029e3bc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029e3bc"); // 0x0029e3bc
extern "C" u32 __h18_call_0029ebdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ebdc"); // 0x0029ebdc
extern "C" u32 __h18_call_0029ee4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029ee4c"); // 0x0029ee4c
extern "C" u32 __h18_call_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f10c"); // 0x0029f10c
extern "C" u32 __h18_call_0029f260(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0029f260"); // 0x0029f260
extern "C" u32 __h18_call_002a0678(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002a0678"); // 0x002a0678
extern "C" u32 __h18_call_002a06c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002a06c8"); // 0x002a06c8
extern "C" u32 __h18_call_002a755c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002a755c"); // 0x002a755c
extern "C" u32 __h18_call_002a89e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a89e4"); // 0x002a89e4
extern "C" u32 __h18_call_002ac864(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac864"); // 0x002ac864
extern "C" u32 __h18_call_002ac880(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac880"); // 0x002ac880
extern "C" u32 __h18_call_002ac8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac8e4"); // 0x002ac8e4
extern "C" u32 __h18_call_002aca0c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aca0c"); // 0x002aca0c
extern "C" u32 __h18_call_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae3f0"); // 0x002ae3f0
extern "C" u32 __h18_call_002ae464(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ae464"); // 0x002ae464
extern "C" u32 __h18_call_002af604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af604"); // 0x002af604
extern "C" u32 __h18_call_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b66ec"); // 0x002b66ec
extern "C" u32 __h18_call_002b6e44(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b6e44"); // 0x002b6e44
extern "C" u32 __h18_call_002b71f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002b71f8"); // 0x002b71f8
extern "C" u32 __h18_call_002b8ce4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b8ce4"); // 0x002b8ce4
extern "C" u32 __h18_call_002b9364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002b9364"); // 0x002b9364
extern "C" u32 __h18_call_002bb0b4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bb0b4"); // 0x002bb0b4
extern "C" u32 __h18_call_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bcf58"); // 0x002bcf58
extern "C" u32 __h18_call_002bd020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd020"); // 0x002bd020
extern "C" u32 __h18_call_002bd25c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bd25c"); // 0x002bd25c
extern "C" u32 __h18_call_002be77c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002be77c"); // 0x002be77c
extern "C" u32 __h18_call_002bef14(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002bef14"); // 0x002bef14
extern "C" u32 __h18_call_002bef70(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_002bef70"); // 0x002bef70
extern "C" u32 __h18_call_002bef7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bef7c"); // 0x002bef7c
extern "C" u32 __h18_call_002bef88(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bef88"); // 0x002bef88
extern "C" u32 __h18_call_002befdc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002befdc"); // 0x002befdc
extern "C" u32 __h18_call_002bf460(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf460"); // 0x002bf460
extern "C" u32 __h18_call_002bf558(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002bf558"); // 0x002bf558
extern "C" u32 __h18_call_002bf6d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002bf6d0"); // 0x002bf6d0
extern "C" u32 __h18_call_002bf710(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf710"); // 0x002bf710
extern "C" u32 __h18_call_002bf86c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bf86c"); // 0x002bf86c
extern "C" u32 __h18_call_002bf9f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bf9f0"); // 0x002bf9f0
extern "C" u32 __h18_call_002c1f28(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c1f28"); // 0x002c1f28
extern "C" u32 __h18_call_002c2bd0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002c2bd0"); // 0x002c2bd0
extern "C" u32 __h18_call_002c4360(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c4360"); // 0x002c4360
extern "C" u32 __h18_call_002c583c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c583c"); // 0x002c583c
extern "C" u32 __h18_call_002c5f7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c5f7c"); // 0x002c5f7c
extern "C" u32 __h18_call_002c5fa4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002c5fa4"); // 0x002c5fa4
extern "C" u32 __h18_call_002c615c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002c615c"); // 0x002c615c
extern "C" u32 __h18_call_0032b4ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0032b4ac"); // 0x0032b4ac
extern "C" u32 __h18_call_00336dcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00336dcc"); // 0x00336dcc
extern "C" u32 __h18_call_003a39c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a39c0"); // 0x003a39c0
extern "C" u32 __h18_call_003a39f0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003a39f0"); // 0x003a39f0
extern "C" u32 __h18_call_003be9f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_003be9f8"); // 0x003be9f8
extern "C" u32 __h18_call_003e7214(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003e7214"); // 0x003e7214


// Batch 40 A: 100 fully decoded ARM functions with explicit returns, encoded byte-for-byte.

// DECOMP_FUNC(0x002889f8, 180)
extern "C" u32 __h18_lift_002889f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002889f8");
extern "C" u32 __h18_lift_002889f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[256];
    _cfg_zero_sp(sp_buf, 256u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 256));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { return r0; }
    r12 = r2;
    _cfg_wr32((sp - 0x4u), lr);
    sp = (sp - 0x4u);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    sp = (sp) - (0xcu);
    r2 = 0x0u;
    if (!C) { switch (r0) { case 0u: goto L_00288a8c; case 1u: goto L_00288a48; case 2u: goto L_00288a80; case 3u: goto L_00288a88; case 4u: goto L_00288a50; case 5u: goto L_00288a58; case 6u: goto L_00288a60; case 7u: goto L_00288a8c; case 8u: goto L_00288a68; case 9u: goto L_00288a70; case 10u: goto L_00288a78; default: break; } }
    goto L_00288a8c;
L_00288a48:;
    r2 = 0x5u;
    goto L_00288a8c;
L_00288a50:;
    r2 = 0x8u;
    goto L_00288a8c;
L_00288a58:;
    r2 = 0x2u;
    goto L_00288a8c;
L_00288a60:;
    r2 = 0x1u;
    goto L_00288a8c;
L_00288a68:;
    r2 = 0x3u;
    goto L_00288a8c;
L_00288a70:;
    r2 = 0x4u;
    goto L_00288a8c;
L_00288a78:;
    r2 = 0x13u;
    goto L_00288a8c;
L_00288a80:;
    r2 = 0x6u;
    goto L_00288a8c;
L_00288a88:;
    r2 = 0x22u;
L_00288a8c:;
    _cfg_wr32((sp + 0x4u), r3);
    r3 = r1;
    r1 = 0x13u;
    r0 = 0x2u;
    _cfg_wr32(sp, r12);
    r0 = __h18_call_002aec80(r0, r1, r2, r3);
    sp = (sp) + (0xcu);
    sp += 4u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00289870, 180)
extern "C" u32 __h18_lift_00289870(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00289870");
extern "C" u32 __h18_lift_00289870(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0xbu;
    _cfg_wr8((r4 + 0x8u), r1);
    r5 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r0);
    _cfg_wr32(r4, r5);
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002898a0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xcu), r5);
L_002898a0:;
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002898b4; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x10u), r5);
L_002898b4:;
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002898c8; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x14u), r5);
L_002898c8:;
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_0028d974(r0, r1, r2, r3); }
    r0 = 0xcu;
    _cfg_wr32((r4 + 0x4u), r0);
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_002898fc; }
    r1 = 0x5u;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
L_002898fc:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00289920; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r1 = 0x5u;
    r0 = 0x1u;
    return __h18_call_002a0678(r0, r1, r2, r3);
L_00289920:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00210364, 184)
extern "C" u32 __h18_lift_00210364(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00210364");
extern "C" u32 __h18_lift_00210364(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    if (!N) { goto L_00210404; }
    r0 = __h18_call_00254a64(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002103f8; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x8u), r0);
L_002103f8:;
    sp = (sp) + (0x8u);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00210404:;
    r0 = 0x0u;
    r4 = r0;
    r0 = __h18_call_002c3714(r0, r1, r2, r3);
    sp = (sp) + (0x8u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00227df4, 184)
extern "C" u32 __h18_lift_00227df4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227df4");
extern "C" u32 __h18_lift_00227df4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r2;
    r10 = r1;
    r9 = _cfg_rd32((sp + 0x20u));
    r0 = _cfg_rd32(r0);
    r1 = r2;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_00227ea8; }
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (!Z) { goto L_00227ea8; }
    r1 = (r5) + ((r5 << 2u));
    _cfg_logic_f((r0) & (0x10u), N, Z);
    r1 = (r10) + ((r1 << 1u));
    r1 = (r1) + (0x900u);
    r8 = _cfg_rd16((r1 + 0xd2u));
    if (Z) { goto L_00227e68; }
    r0 = _cfg_rd32(r4);
    r1 = r5;
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r7 = r0; _cfg_logic_f(r7, N, Z);
    if (Z) { goto L_00227e68; }
    r0 = r6;
    r0 = __h18_call_003be9f8(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r7 + 0x2u));
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_00336dcc(r0, r1, r2, r3);
L_00227e68:;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002934d4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    r1 = (r5) + ((r5 << 2u));
    r1 = (r1) + ((r5 << 6u));
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    if (!Z) { r8 = (r9) + (0xfu); }
    r0 = _cfg_rd32(r0);
    r3 = 0x0u;
    r2 = (r0) + ((r1 << 2u));
    r1 = r10;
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
    return __h18_call_002508c0(r0, r1, r2, r3);
L_00227ea8:;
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
};

// DECOMP_FUNC(0x002305c8, 184)
extern "C" u32 __h18_lift_002305c8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002305c8");
extern "C" u32 __h18_lift_002305c8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    _cfg_wr8((r0 + 0xeu), r1);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r0 = (r4) + (0x10u);
    if (Z) { goto L_00230614; }
    r0 = __h18_call_0029f260(r0, r1, r2, r3);
L_002305e8:;
    r1 = _cfg_rd8(r4);
    r6 = r0;
    r0 = (r4) + (0x10u);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00230628; }
    r0 = __h18_call_0029e3bc(r0, r1, r2, r3);
L_00230600:;
    r5 = r0;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00230654; }
    goto L_0023063c;
L_00230614:;
    /* nop */
    r0 = __h18_call_0029ebdc(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002305e8;
L_00230628:;
    /* nop */
    r0 = __h18_call_00240ea4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00230600;
L_0023063c:;
    r1 = r6;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_00299000(r0, r1, r2, r3);
    r1 = r5;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_0029d8c0(r0, r1, r2, r3);
L_00230654:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0023067c; }
    r1 = r6;
    r0 = (r4) + (0x10u);
    r0 = __h18_call_0022a60c(r0, r1, r2, r3);
    r1 = r5;
    r0 = (r4) + (0x10u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00299558(r0, r1, r2, r3);
L_0023067c:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0021904c, 192)
extern "C" u32 __h18_lift_0021904c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_0021904c");
extern "C" u32 __h18_lift_0021904c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r4);
    if (Z) { goto L_00219078; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0x22u));
    goto L_00219084;
L_00219078:;
    /* nop */
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r6 = _cfg_rd16((r0 + 0x24u));
L_00219084:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae464(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd32(r5);
    if (Z) { goto L_002190a8; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x22u));
    /* nop */
    goto L_002190b4;
L_002190a8:;
    /* nop */
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x24u));
L_002190b4:;
    r0 = _cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_00219108; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r6 = r4;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r4 = 0x0u; }
    if (N != V) { goto L_002190d8; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = _cfg_rd16((r0 + 0x46u));
L_002190d8:;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r0 = 0x0u; }
    if (N != V) { goto L_002190f0; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x46u));
L_002190f0:;
    r0 = _cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_00219108; }
    r1 = r5;
    r0 = r6;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0025779c(r0, r1, r2, r3);
L_00219108:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002a2ddc, 196)
extern "C" u32 __h18_lift_002a2ddc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002a2ddc");
extern "C" u32 __h18_lift_002a2ddc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r2 = _cfg_rd32(r0);
    r3 = 0x0u;
    r12 = _cfg_rd32((r2 + 0x8u));
    r2 = (r2 + 0x8u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r12); }
    r12 = _cfg_rd32(r1);
    if (Z) { r2 = r3; }
    r2 = (r2) + (0x1cu);
    (void)_cfg_sub_f(r12, 0x20000004u, N, Z, C, V);
    if (!Z) { r12 = r1; }
    if (Z) { goto L_002a2e3c; }
L_002a2e0c:;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r12 = (r12) - (r2); }
    if (Z) { _cfg_wr32(r2, r3); }
    if (!Z) { _cfg_wr32(r2, r12); }
    r0 = _cfg_rd32(r0);
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x80000000u, N, Z, C, V);
    if (!Z) { goto L_002a2e9c; }
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x20000004u, N, Z, C, V);
    if (!Z) { goto L_002a2e64; }
    goto L_002a2e54;
L_002a2e3c:;
    lr = _cfg_rd32((r1 + 0x1cu));
    r12 = (r1) + (0x1cu);
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { r12 = (r12) + (lr); }
    if (Z) { r12 = r3; }
    goto L_002a2e0c;
L_002a2e54:;
    r2 = _cfg_rd32((r1 + 0x1cu));
    r1 = (r1 + 0x1cu);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r3 = (r2) + (r1); }
    r1 = r3;
L_002a2e64:;
    r2 = _cfg_rd32(r1);
    (void)_cfg_sub_f(r2, 0x20000009u, N, Z, C, V);
    if (Z) { goto L_002a2e94; }
    r2 = (r2) - (0x10u);
    r2 = _cfg_sub_f(r2, 0x20000001u, N, Z, C, V);
    if (Z) { goto L_002a2e8c; }
    (void)_cfg_sub_f(r2, 0x10u, N, Z, C, V);
    if (!Z) { goto L_002a2e9c; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0015b8f8(r0, r1, r2, r3);
L_002a2e8c:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0015b79c(r0, r1, r2, r3);
L_002a2e94:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0015b5b8(r0, r1, r2, r3);
L_002a2e9c:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0020f484, 224)
extern "C" __attribute__((naked)) void battle_func_0020f484() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0xc58e, 0xeb02\n"
        ".hword 0x4000, 0xe1a0, 0x0034, 0xe590\n"
        ".hword 0xbfe0, 0xeb02, 0x0000, 0xe350\n"
        ".hword 0x0002, 0x0a00, 0x0034, 0xe594\n"
        ".hword 0x1000, 0xe3a0, 0xd442, 0xeb02\n"
        ".hword 0x70a0, 0xe59f, 0x4000, 0xe3a0\n"
        ".hword 0x1001, 0xe3a0, 0x0184, 0xe797\n"
        ".hword 0xc520, 0xebfe, 0x4001, 0xe284\n"
        ".hword 0x0002, 0xe354, 0xfff9, 0xbaff\n"
        ".hword 0x4000, 0xe3a0, 0x8004, 0xe1a0\n"
        ".hword 0x5184, 0xe087, 0x0004, 0xe595\n"
        ".hword 0x0000, 0xe350, 0x0002, 0x0a00\n"
        ".hword 0x1000, 0xe590, 0x1008, 0xe591\n"
        ".hword 0xff31, 0xe12f, 0x6000, 0xe595\n"
        ".hword 0x0000, 0xe356, 0x0009, 0x0a00\n"
        ".hword 0x0000, 0xe596, 0x1000, 0xe590\n"
        ".hword 0x0006, 0xe1a0, 0xff31, 0xe12f\n"
        ".hword 0x0004, 0xe596, 0x1000, 0xe590\n"
        ".hword 0x200c, 0xe591, 0x1006, 0xe1a0\n"
        ".hword 0xff32, 0xe12f, 0x8000, 0xe585\n"
        ".hword 0x4001, 0xe284, 0x0002, 0xe354\n"
        ".hword 0xffe8, 0xbaff, 0x4020, 0xe59f\n"
        ".hword 0x0004, 0xe594, 0x0000, 0xe350\n"
        ".hword 0x0002, 0x0a00, 0x1000, 0xe590\n"
        ".hword 0x1004, 0xe591, 0xff31, 0xe12f\n"
        ".hword 0x8004, 0xe584, 0x81f0, 0xe8bd\n"
        ".hword 0x356c, 0x0049, 0x9ce0, 0x0043\n"
        ".hword 0x0000, 0xe3a0, 0xff1e, 0xe12f\n"
    );
};

// DECOMP_FUNC(0x002b7118, 224)
extern "C" __attribute__((naked)) void engine_func_002b7118() {
    asm volatile(
        ".arm\n"
        ".hword 0x40f0, 0xe92d, 0xd034, 0xe24d\n"
        ".hword 0x7000, 0xe1a0, 0x0001, 0xe1a0\n"
        ".hword 0xdf04, 0xebff, 0x6008, 0xe590\n"
        ".hword 0x5000, 0xe3a0, 0x4005, 0xe1a0\n"
        ".hword 0x2030, 0xe3a0, 0x1006, 0xe1a0\n"
        ".hword 0x0008, 0xe28d, 0xdee6, 0xebff\n"
        ".hword 0x0018, 0xe28d, 0xdee1, 0xebff\n"
        ".hword 0x2010, 0xe59d, 0x0008, 0xe28d\n"
        ".hword 0x7008, 0xe58d, 0x1002, 0xe1a0\n"
        ".hword 0x0001, 0xe312, 0x00c1, 0xe080\n"
        ".hword 0x0017, 0x0a00, 0x0012, 0xea00\n"
        ".hword 0xf000, 0xe320, 0xff31, 0xe12f\n"
        ".hword 0x2000, 0xe1b0, 0x000a, 0x1352\n"
        ".hword 0x0013, 0x0a00, 0x0000, 0xe596\n"
        ".hword 0x1018, 0xe28d, 0x3040, 0xe590\n"
        ".hword 0x0006, 0xe1a0, 0xff33, 0xe12f\n"
        ".hword 0x3010, 0xe59d, 0x21de, 0xe1dd\n"
        ".hword 0x0008, 0xe28d, 0x1003, 0xe1a0\n"
        ".hword 0x0001, 0xe313, 0x5001, 0xe285\n"
        ".hword 0x4002, 0xe084, 0x00c1, 0xe080\n"
        ".hword 0x0003, 0x0a00, 0x1000, 0xe590\n"
        ".hword 0x200c, 0xe59d, 0x1002, 0xe791\n"
        ".hword 0xffe8, 0xeaff, 0x100c, 0xe59d\n"
        ".hword 0xffe6, 0xeaff, 0x0000, 0xe355\n"
        ".hword 0x0003, 0xda00, 0x4a10, 0xee00\n"
        ".hword 0x0ac0, 0xeeb8, 0x0ac0, 0xeebd\n"
        ".hword 0x4a10, 0xee10, 0xd034, 0xe28d\n"
        ".hword 0x0004, 0xe1a0, 0x80f0, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x00235e08, 228)
extern "C" u32 __h18_lift_00235e08(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00235e08");
extern "C" u32 __h18_lift_00235e08(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = _cfg_rd32((r0 + 0x4u));
    r4 = r0;
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00235e50; }
    r12 = (((r1 >> 24u)) >= 32u ? 0u : ((r12) >> (((r1 >> 24u)) & 31u)));
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    r5 = 0x0u;
    if (Z) { goto L_00235e5c; }
    (void)_cfg_sub_f(r12, 0x3u, N, Z, C, V);
    r0 = (~(0x0u));
    if (Z) { goto L_00235e74; }
    (void)_cfg_sub_f(r12, 0x5u, N, Z, C, V);
    r2 = 0x0u;
    if (Z) { goto L_00235e90; }
    (void)_cfg_sub_f(r12, 0x6u, N, Z, C, V);
    if (Z) { goto L_00235eb0; }
L_00235e50:;
    sp = (sp) + (0x1cu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_00235e5c:;
    r2 = sp;
    r0 = r3;
    r0 = __h18_call_0014d314(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00235ec0;
L_00235e74:;
    _cfg_wr32(sp, r0);
    r2 = sp;
    r0 = r3;
    r0 = __h18_call_0014d2e4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00235ec0;
L_00235e90:;
    _cfg_wr8((sp + 0x8u), r2);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = sp;
    r0 = __h18_call_00152298(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_00235ec0;
L_00235eb0:;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = sp;
    r0 = __h18_call_003e7214(r0, r1, r2, r3);
L_00235ec0:;
    r1 = _cfg_rd32(sp);
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_00235ee0; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32((r0 + 0x10u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r5 = r0;
L_00235ee0:;
    sp = (sp) + (0x1cu);
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002b4eb8, 240)
extern "C" u32 __h18_lift_002b4eb8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002b4eb8");
extern "C" u32 __h18_lift_002b4eb8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r1)));
    r7 = r1;
    r9 = r0;
    r0 = __h18_call_0014f8b8(r0, r1, r2, r3);
    r4 = 0x0u;
    r10 = 0x2u;
    r6 = (r8) + ((r7 << 4u));
L_002b4edc:;
    r0 = (r6) + ((r4 << 3u));
    r5 = (r0) + (0x2a0u);
    r0 = _cfg_rd8((r0 + 0x2a4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002b4f24; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4f04; }
    (void)_cfg_sub_f(r4, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002b4f24; }
    goto L_002b4f18;
L_002b4f04:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0014f7ec(r0, r1, r2, r3);
    r4 = 0x1u;
    _cfg_wr8((r5 + 0x4u), r10);
    goto L_002b4edc;
L_002b4f18:;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0014f8c8(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x4u), r10);
L_002b4f24:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x2u, N, Z, C, V);
    if (N != V) { goto L_002b4edc; }
    r0 = (r7) + ((r7 << 1u));
    r5 = (r8) + ((r0 << 2u));
    r0 = _cfg_rd32((r5 + 0x64u));
    r5 = (r5 + 0x64u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b4fa4; }
    r0 = r9;
    r0 = __h18_call_0014fc3c(r0, r1, r2, r3);
    r2 = (r8) + ((r7 << 3u));
    r0 = 0x0u;
    r2 = (r2) + (0x290u);
    r1 = r0;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    r0 = (r5) + (0x4u);
    r4 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { goto L_002b4f90; }
L_002b4f70:;
    r1 = _cfg_rd32((r4 - 0x4u));
    r0 = (r4) - (0x4u);
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r4 = _cfg_rd32(r4);
    r0 = (r5) + (0x4u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z) { goto L_002b4f70; }
L_002b4f90:;
    r1 = _cfg_rd32((r5 + 0x4u));
    r0 = r5;
    r2 = (r5) + (0x4u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_002acb8c(r0, r1, r2, r3);
L_002b4fa4:;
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
};

// DECOMP_FUNC(0x002bba04, 256)
extern "C" u32 __h18_lift_002bba04(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002bba04");
extern "C" u32 __h18_lift_002bba04(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = 0x0u;
    r4 = r0;
    _cfg_wr32(sp, r6);
    r0 = _cfg_rd32(r0);
    r7 = r1;
    r2 = r6;
    r3 = r6;
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_002bba74; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002bba64; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
L_002bba64:;
    r0 = r5;
    r1 = 0x2bba70u;
    r2 = (((r5 >> 31u)) >= 32u ? 0u : ((r2) >> (((r5 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bb988(r0, r1, r2, r3); }
L_002bba74:;
    r0 = 0x1u;
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32(r4);
    r3 = 0x14u;
    r2 = r7;
    r1 = (sp) + (0x4u);
    r12 = _cfg_rd32((r0 + 0x34u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r0) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (!N) { goto L_002bbad8; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002bbac8; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
L_002bbac8:;
    r0 = r5;
    r1 = 0x2bbad4u;
    r2 = (((r5 >> 31u)) >= 32u ? 0u : ((r2) >> (((r5 >> 31u)) & 31u))); _cfg_logic_f(r2, N, Z);
    if (!Z) { r0 = __h18_call_002bb988(r0, r1, r2, r3); }
L_002bbad8:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = (r0) & ~(0x1u); _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_002bbafc; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { r0 = __h18_call_002bce48(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = (r0) & ~(0x1u);
    r0 = __h18_call_002b93f0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
L_002bbafc:;
    sp = (sp) + (0xcu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002aac10, 260)
extern "C" u32 __h18_lift_002aac10(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002aac10");
extern "C" u32 __h18_lift_002aac10(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x1cu);
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = r2;
    r7 = r1;
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r0;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_002aad08; }
    r1 = 0x0u;
    r0 = (~(0x0u));
    _cfg_wr8((sp + 0x18u), r1);
    _cfg_wr32((sp + 0x10u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = (sp) + (0x10u);
    r1 = r7;
    r0 = __h18_call_00152298(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aad00; }
    r0 = _cfg_rd8((sp + 0x18u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002aacfc; }
    r2 = 0x1u;
    r1 = r6;
    r0 = sp;
    r0 = __h18_call_002a7e08(r0, r1, r2, r3);
    (void)_cfg_add_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_002aacb8; }
    r2 = _cfg_rd8((sp + 0xcu));
    r0 = sp;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aad08; }
    r0 = __h18_call_002a7d80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aad08; }
    goto L_002aacfc;
L_002aacb8:;
    r0 = sp;
    r0 = __h18_call_0014d290(r0, r1, r2, r3);
    r5 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (!C || Z) { goto L_002aacfc; }
L_002aaccc:;
    r2 = _cfg_rd8((sp + 0xcu));
    r0 = sp;
    r1 = r4;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aad08; }
    r0 = __h18_call_002a7d80(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002aad08; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r5, r4, N, Z, C, V);
    if (C && !Z) { goto L_002aaccc; }
L_002aacfc:;
    r0 = 0x1u;
L_002aad00:;
    sp = (sp) + (0x1cu);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_002aad08:;
    sp = (sp) + (0x1cu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002abc9c, 276)
extern "C" __attribute__((naked)) void func_002abc9c() {
    asm volatile(
        ".arm\n"
        ".hword 0x000f, 0xe92d, 0x4ff0, 0xe92d\n"
        ".hword 0xd00c, 0xe24d, 0x8001, 0xe1a0\n"
        ".hword 0xa003, 0xe1a0, 0xb002, 0xe1a0\n"
        ".hword 0x000b, 0xe151, 0x0035, 0x0a00\n"
        ".hword 0x0004, 0xe598, 0x0500, 0xe1b0\n"
        ".hword 0x0005, 0x5a00, 0x0000, 0xe598\n"
        ".hword 0x100a, 0xe1a0, 0x2000, 0xe590\n"
        ".hword 0x2000, 0xe592, 0xff32, 0xe12f\n"
        ".hword 0x0029, 0xea00, 0x0008, 0xe598\n"
        ".hword 0x600a, 0xe1a0, 0x0000, 0xe58d\n"
        ".hword 0x900c, 0xe598, 0x7009, 0xe1a0\n"
        ".hword 0x1158, 0xe599, 0x40d8, 0xe1c1\n"
        ".hword 0x0004, 0xe58d, 0x0005, 0xe154\n"
        ".hword 0x0009, 0x0a00, 0x0000, 0xe594\n"
        ".hword 0x3006, 0xe1a0, 0x1007, 0xe1a0\n"
        ".hword 0x2000, 0xe590, 0xc000, 0xe592\n"
        ".hword 0x2004, 0xe59d, 0xff3c, 0xe12f\n"
        ".hword 0x4004, 0xe284, 0x0005, 0xe154\n"
        ".hword 0xfff5, 0x1aff, 0x0040, 0xe59d\n"
        ".hword 0x1000, 0xe59d, 0x2009, 0xe1a0\n"
        ".hword 0x7247, 0xebfa, 0x115c, 0xe599\n"
        ".hword 0x0000, 0xe59d, 0x6009, 0xe1a0\n"
        ".hword 0x700a, 0xe1a0, 0x40d8, 0xe1c1\n"
        ".hword 0x9000, 0xe1a0, 0x0005, 0xe154\n"
        ".hword 0x0009, 0x0a00, 0x0000, 0xe594\n"
        ".hword 0x3007, 0xe1a0, 0x1006, 0xe1a0\n"
        ".hword 0x2000, 0xe590, 0xc000, 0xe592\n"
        ".hword 0x2009, 0xe1a0, 0xff3c, 0xe12f\n"
        ".hword 0x4004, 0xe284, 0x0005, 0xe154\n"
        ".hword 0xfff5, 0x1aff, 0x8010, 0xe288\n"
        ".hword 0x000b, 0xe158, 0xffc9, 0x1aff\n"
        ".hword 0x0030, 0xe59d, 0xa000, 0xe580\n"
        ".hword 0x1040, 0xe59d, 0x1004, 0xe580\n"
        ".hword 0xd00c, 0xe28d, 0x0ff0, 0xe8bd\n"
        ".hword 0xf014, 0xe49d\n"
    );
};

// DECOMP_FUNC(0x00234160, 280)
extern "C" u32 __h18_lift_00234160(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00234160");
extern "C" u32 __h18_lift_00234160(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[264];
    _cfg_zero_sp(sp_buf, 264u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 264));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    if (!C) { switch (r1) { case 0u: goto L_00234190; case 1u: goto L_002341ac; case 2u: goto L_002341c8; case 3u: goto L_002341e4; case 4u: goto L_00234200; case 5u: goto L_0023421c; case 6u: goto L_00234238; case 7u: goto L_00234254; default: break; } }
    goto L_00234270;
L_00234190:;
    r0 = 0x20u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00234274; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0038d718(r0, r1, r2, r3);
L_002341ac:;
    r0 = 0x1cu;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00234274; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0038d3a4(r0, r1, r2, r3);
L_002341c8:;
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00234274; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0038c094(r0, r1, r2, r3);
L_002341e4:;
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00234274; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0038b2d0(r0, r1, r2, r3);
L_00234200:;
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00234274; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0038c3d4(r0, r1, r2, r3);
L_0023421c:;
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00234274; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0038bf40(r0, r1, r2, r3);
L_00234238:;
    r0 = 0x1cu;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00234274; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0038e41c(r0, r1, r2, r3);
L_00234254:;
    r0 = 0x18u;
    r0 = __h18_call_002c23f8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00234274; }
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0038d534(r0, r1, r2, r3);
L_00234270:;
    r0 = 0x0u;
L_00234274:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002226b8, 292)
extern "C" u32 __h18_lift_002226b8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002226b8");
extern "C" u32 __h18_lift_002226b8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r8 = r1;
    r1 = _cfg_rd32((r0 + 0x10u));
    r2 = _cfg_rd32((r0 + 0x18u));
    r3 = _cfg_rd32((r0 + 0x1cu));
    r0 = _cfg_rd32((r0 + 0x14u));
    r12 = (r2) ^ (r1);
    r0 = (r0) ^ (r3);
    r0 = (r0) | (r12); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_0022271c; }
    r7 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r4) + (0x8u);
    r5 = _cfg_sub_f(r1, r2, N, Z, C, V);
    { u32 _a = r0; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    (void)_cfg_sub_f(r5, r7, N, Z, C, V);
    if (C && !Z) { r5 = r7; }
    { u32 _a = r4; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!C || Z) { goto L_00222724; }
    r0 = _cfg_rd32((r4 + 0x4cu));
    { register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; asm volatile("svc #0x18" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    if (!Z) { r0 = __h18_call_002c5468(r0, r1, r2, r3); }
L_0022271c:;
    r0 = 0x0u;
L_00222720:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_00222724:;
    { u32 _a = r4; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = 0x40000u;
    r3 = 0x0u;
    r0 = __h18_call_002b5b44(r0, r1, r2, r3);
    r0 = (r2) + (r5);
    (void)_cfg_sub_f(r0, 0x40000u, N, Z, C, V);
    if (!C || Z) { r0 = _cfg_rd32((r4 + 0x20u)); }
    r6 = r2;
    if (!C || Z) { r0 = (r0) + (r2); }
    if (!C || Z) { goto L_002227d0; }
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (C) { goto L_002227a0; }
    r1 = _cfg_rd32((r4 + 0x24u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00222774; }
    r0 = _cfg_rd32((r4 + 0x3cu));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00222774:;
    r0 = _cfg_rd32((r4 + 0x3cu));
    r1 = _cfg_rd32((r4 + 0x2cu));
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32(r2);
    r2 = 0x4u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x24u), r0);
    if (!Z) { r0 = _cfg_rd32((r4 + 0x2cu)); }
    if (!Z) { _cfg_wr32((r4 + 0x28u), r0); }
    if (Z) { goto L_00222720; }
L_002227a0:;
    r1 = _cfg_rd32((r4 + 0x20u));
    r7 = (0x40000u) - (r6);
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = (r1) + (r6);
    r2 = r7;
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = _cfg_rd32((r4 + 0x20u));
    r2 = (r5) - (r7);
    r0 = (r0) + (r7);
    r0 = __h18_call_002c5ff4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x24u));
L_002227d0:;
    _cfg_wr32(r8, r0);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002ac8e4, 296)
extern "C" u32 __h18_lift_002ac8e4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002ac8e4");
extern "C" u32 __h18_lift_002ac8e4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r2;
    sp = (sp) - (0x18u);
    r0 = _cfg_rd32(r0);
    r7 = _cfg_rd32((sp + 0x38u));
    r10 = r1;
    r8 = r3;
    r2 = _cfg_rd32((r0 + 0x10u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002ac9f8; }
    r0 = (~(0x0u));
    r1 = (sp) + (0xcu);
    r9 = 0x0u;
    _cfg_wr32((sp + 0x8u), r0);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r2 = (sp) + (0x8u);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = r10;
    r0 = __h18_call_00152218(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32((sp + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V); }
    if (!Z) { (void)_cfg_add_f(r4, 0x1u, N, Z, C, V); }
    if (Z) { goto L_002aca00; }
    r0 = _cfg_rd32(r6);
    r1 = r4;
    r2 = _cfg_rd32((r0 + 0x8u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (Z) { goto L_002aca00; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ac9a0; }
    r0 = __h18_call_002c3b98(r0, r1, r2, r3);
    r7 = r0;
    r0 = __h18_call_002c3b88(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, r6, N, Z, C, V);
    r1 = (r0) + (r7);
    if (C && !Z) { goto L_002ac998; }
    r0 = (r6) + (r4);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C || Z) { goto L_002ac9a0; }
L_002ac998:;
    r6 = r9;
    goto L_002ac9d4;
L_002ac9a0:;
    r3 = r4;
    r2 = r6;
    r1 = r10;
    r0 = r5;
    _cfg_wr32((sp + 0x4u), r8);
    _cfg_wr32(sp, r9);
    r0 = __h18_call_002a7c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002aca00; }
    r1 = r4;
    r0 = r6;
    r0 = __h18_call_002a4db0(r0, r1, r2, r3);
L_002ac9d4:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002aca00; }
    r0 = _cfg_rd32(r5);
    r2 = r6;
    r1 = r10;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r0 = r6;
L_002ac9f8:;
    sp = (sp) + (0x18u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_002aca00:;
    sp = (sp) + (0x18u);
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
};

// DECOMP_FUNC(0x00250fcc, 308)
extern "C" u32 __h18_lift_00250fcc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00250fcc");
extern "C" u32 __h18_lift_00250fcc(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r7 = r0;
    r0 = __h18_call_002b492c(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (!Z) { r6 = _cfg_rd8((r4 + 0x8u)); }
    if (Z) { goto L_002510d4; }
    r0 = __h18_call_00282e54(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0xcu, N, Z, C, V);
    if (!C) { switch (r6) { case 0u: goto L_002510a0; case 1u: goto L_00251028; case 2u: goto L_00251030; case 3u: goto L_00251038; case 4u: goto L_00251040; case 5u: goto L_00251048; case 6u: goto L_00251054; case 7u: goto L_00251060; case 8u: goto L_0025106c; case 9u: goto L_00251078; case 10u: goto L_00251084; case 11u: goto L_00251090; default: break; } }
    goto L_0025109c;
L_00251028:;
    r0 = (r0) + (0xf0u);
    goto L_002510a0;
L_00251030:;
    r0 = (r0) + (0x168u);
    goto L_002510a0;
L_00251038:;
    r0 = (r0) + (0x258u);
    goto L_002510a0;
L_00251040:;
    r0 = (r0) + (0x348u);
    goto L_002510a0;
L_00251048:;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x38u);
    goto L_002510a0;
L_00251054:;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x128u);
    goto L_002510a0;
L_00251060:;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x218u);
    goto L_002510a0;
L_0025106c:;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x308u);
    goto L_002510a0;
L_00251078:;
    r0 = (r0) + (0x400u);
    r0 = (r0) + (0x36cu);
    goto L_002510a0;
L_00251084:;
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0xfcu);
    goto L_002510a0;
L_00251090:;
    r0 = (r0) + (0xc00u);
    r0 = (r0) + (0x33cu);
    goto L_002510a0;
L_0025109c:;
    r0 = 0x0u;
L_002510a0:;
    r1 = _cfg_rd32(r4);
    r2 = _cfg_rd8((r4 + 0x9u));
    r1 = (r7) - (r1);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_002510d8; }
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002510d4; }
    r0 = (r0) + ((r1 << 1u));
    r1 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (!C) { r1 = 0x0u; }
    if (C) { r1 = (r1) - (r5); }
    _cfg_wr16(r0, r1);
L_002510d4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002510d8:;
    r2 = _cfg_asr32(r2, (_cfg_asr32(r1, 31u)) >= 32u ? 31u : (_cfg_asr32(r1, 31u)));
    r3 = 0x1u;
    r2 = (r1) + ((r2 >> 29u));
    r0 = (r0) + (_cfg_asr32(r2, 3u));
    r2 = (r2) & ~(0x7u);
    r1 = (r1) - (r2);
    r2 = _cfg_rd8(r0);
    r1 = (r2) & ~(((r1 >= 32u) ? 0u : (r3 << (r1 & 31u))));
    _cfg_wr8(r0, r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0023c584, 316)
extern "C" u32 __h18_lift_0023c584(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0023c584");
extern "C" u32 __h18_lift_0023c584(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r4 = r0;
    r8 = (r0) + ((r5 << 4u));
    sp = (sp) - (0x1cu);
    r0 = _cfg_rd32((r8 + 0x960u));
    r9 = (r8) + (0x960u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0023c6b8; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r1 = 0x1u; }
    if (N != V) { r0 = __h18_call_002a06c8(r0, r1, r2, r3); }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1c00u);
    r0 = (r0) + (0x298u);
    r1 = (r5) + ((r5 << 2u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r5 << 6u));
    r5 = (r0) + ((r1 << 2u));
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = r5;
    r0 = __h18_call_0027dd20(r0, r1, r2, r3);
    r6 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { r6 = 0x0u; }
    r7 = 0x0u;
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r5 + 0x62u));
    r0 = __h18_call_0027dca0(r0, r1, r2, r3);
    r0 = (r0) + ((r6 << 2u));
    r1 = _cfg_rd32((r0 + 0xcu));
    r0 = 0x0u;
L_0023c608:;
    r2 = (r0) + ((r0 << 1u));
    r2 = (r4) + ((r2 << 4u));
    r2 = (r2) + (0x1000u);
    r2 = _cfg_rd32((r2 + 0x398u));
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!Z) { goto L_0023c634; }
    r0 = (r0) + ((r0 << 1u));
    r0 = (r4) + ((r0 << 4u));
    r7 = (r0) + (0x1000u);
    r7 = (r7) + (0x398u);
    goto L_0023c640;
L_0023c634:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x32u, N, Z, C, V);
    if (N != V) { goto L_0023c608; }
L_0023c640:;
    s[0] = _cfg_rd32((r5 + 0x40u));
    r1 = (sp) + (0xcu);
    r0 = (r7) + (0x8u);
    r0 = __h18_call_0023abd4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x960u));
    r2 = (sp) + (0xcu);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0023af8c(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r5 + 0x40u));
    r1 = sp;
    r0 = (r7) + (0x8u);
    r0 = __h18_call_0023adc4(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r5 + 0xcu));
    s[0] = _cfg_rd32(sp);
    r2 = sp;
    r1 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32(sp, s[0]);
    s[1] = _cfg_rd32((r5 + 0x10u));
    s[0] = _cfg_rd32((sp + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x4u), s[0]);
    s[1] = _cfg_rd32((r5 + 0x14u));
    s[0] = _cfg_rd32((sp + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((sp + 0x8u), s[0]);
    r0 = _cfg_rd32(r9);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
L_0023c6b8:;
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
};

// DECOMP_FUNC(0x00219ec8, 332)
extern "C" __attribute__((naked)) void engine_func_00219ec8() {
    asm volatile(
        ".arm\n"
        ".hword 0x4070, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x31b2, 0xe1d0, 0x20fc, 0xe1d0\n"
        ".hword 0x10fa, 0xe1d0, 0x00f8, 0xe1d0\n"
        ".hword 0xb513, 0xebff, 0x5000, 0xe1a0\n"
        ".hword 0x0014, 0xe594, 0x0000, 0xe350\n"
        ".hword 0x0014, 0x1585, 0x3e17, 0x1b01\n"
        ".hword 0x1000, 0xe594, 0x0018, 0xe591\n"
        ".hword 0x0000, 0xe350, 0x0007, 0x0a00\n"
        ".hword 0x0001, 0xe200, 0x0001, 0xe350\n"
        ".hword 0x0004, 0x1a00, 0x2000, 0xe595\n"
        ".hword 0x1048, 0xe591, 0x2048, 0xe592\n"
        ".hword 0x10b0, 0xe1d1, 0x10b0, 0xe1c2\n"
        ".hword 0x1000, 0xe594, 0x1018, 0xe591\n"
        ".hword 0x0000, 0xe151, 0x2002, 0x83a0\n"
        ".hword 0x0013, 0x9a00, 0x3000, 0xe594\n"
        ".hword 0x1000, 0xe595, 0x3048, 0xe593\n"
        ".hword 0xc048, 0xe591, 0x1080, 0xe082\n"
        ".hword 0x3080, 0xe083, 0xc080, 0xe08c\n"
        ".hword 0x30b0, 0xe1d3, 0x0002, 0xe280\n"
        ".hword 0x30b0, 0xe1cc, 0xc000, 0xe594\n"
        ".hword 0x3000, 0xe595, 0xc048, 0xe59c\n"
        ".hword 0x3048, 0xe593, 0xc0b1, 0xe19c\n"
        ".hword 0xc0b1, 0xe183, 0x1000, 0xe594\n"
        ".hword 0x1018, 0xe591, 0x0000, 0xe151\n"
        ".hword 0xffeb, 0x8aff, 0x00f8, 0xe1d4\n"
        ".hword 0x0000, 0xe350, 0x0000, 0xd3a0\n"
        ".hword 0x0006, 0xda00, 0x0001, 0xe200\n"
        ".hword 0x0001, 0xe350, 0x0003, 0x1a00\n"
        ".hword 0x1004, 0xe594, 0x2004, 0xe595\n"
        ".hword 0x0a04, 0xec91, 0x0a04, 0xec82\n"
        ".hword 0x10f8, 0xe1d4, 0x0000, 0xe151\n"
        ".hword 0x2010, 0xc3a0, 0x0010, 0xda00\n"
        ".hword 0x1004, 0xe594, 0x3004, 0xe595\n"
        ".hword 0x1200, 0xe081, 0x0a04, 0xec91\n"
        ".hword 0x1200, 0xe083, 0x3200, 0xe082\n"
        ".hword 0x0002, 0xe280, 0x0a04, 0xec81\n"
        ".hword 0x1004, 0xe594, 0xc004, 0xe595\n"
        ".hword 0x1003, 0xe081, 0x0a04, 0xec91\n"
        ".hword 0x1003, 0xe08c, 0x0a04, 0xec81\n"
        ".hword 0x10f8, 0xe1d4, 0x0000, 0xe151\n"
        ".hword 0xffee, 0xcaff, 0x0005, 0xe1a0\n"
        ".hword 0x8070, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x0028efe0, 340)
extern "C" u32 __h18_lift_0028efe0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028efe0");
extern "C" u32 __h18_lift_0028efe0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[392];
    _cfg_zero_sp(sp_buf, 392u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 392));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    sp = (sp) - (0x104u);
    r7 = r2; _cfg_logic_f(r7, N, Z);
    r5 = r1;
    r4 = r0;
    r6 = 0x0u;
    if (Z) { goto L_0028f080; }
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r0) + (0x38u); }
    r1 = r6;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = (sp) + (0x80u);
    r0 = sp;
    r0 = __h18_call_002bd348(r0, r1, r2, r3);
    r1 = (sp) + (0x80u);
    r0 = 0x28u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
L_0028f02c:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_0028f12c; }
    r0 = r4;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_0028f12c; }
L_0028f048:;
    r5 = (r6) + ((r4 << 3u));
    r0 = (r5) + (0x100u);
    r1 = _cfg_rd16((r0 + 0x6cu));
    (void)_cfg_sub_f(r1, 0x8u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_0028f120; case 1u: goto L_0028f0a8; case 2u: goto L_0028f0cc; case 3u: goto L_0028f120; case 4u: goto L_0028f120; case 5u: goto L_0028f10c; case 6u: goto L_0028f0ec; case 7u: goto L_0028f0a8; default: break; } }
    goto L_0028f120;
L_0028f080:;
    /* nop/hint */
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (r0) + (0x8u); }
    r1 = r6;
    r0 = 0x28u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028f02c;
L_0028f0a8:;
    r0 = _cfg_rd16((r0 + 0x6eu));
    r1 = r7;
    r0 = __h18_call_002be828(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = r4;
    goto L_0028f0e8;
L_0028f0cc:;
    r0 = _cfg_rd16((r0 + 0x6eu));
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = (r4) + (0x8u);
L_0028f0e8:;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
L_0028f0ec:;
    r1 = _cfg_rd32((r5 + 0x170u));
    r3 = 0x0u;
    r2 = (~(0x0u));
    r0 = (r4) + (0x18u);
    r0 = __h18_call_0029f088(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0028f120;
L_0028f10c:;
    r0 = _cfg_rd16((r0 + 0x6eu));
    r0 = __h18_call_0026ad50(r0, r1, r2, r3);
    r1 = r0;
    r0 = (r4) + (0x29u);
    r0 = __h18_call_00295904(r0, r1, r2, r3);
L_0028f120:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0028f048; }
L_0028f12c:;
    sp = (sp) + (0x104u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002c9c58, 340)
extern "C" u32 __h18_lift_002c9c58(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c9c58");
extern "C" u32 __h18_lift_002c9c58(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r4 = r0;
    r0 = __h18_call_00289640(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (Z) { goto L_002c9c8c; }
    r0 = __h18_call_002b8ce4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c9ce0; }
L_002c9c84:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
L_002c9c8c:;
    /* nop */
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002c9cc4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002c9c84; }
    r2 = (~(0x0u));
    r1 = r4;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002c9d38;
L_002c9cc4:;
    r2 = 0xffu;
    r1 = r4;
    r0 = 0x0u;
    r0 = __h18_call_0029c660(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002c9d38;
L_002c9ce0:;
    /* nop */
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002c9d38; }
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002c9d14; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002c9d38; }
    goto L_002c9d2c;
L_002c9d14:;
    r1 = 0xffu;
    r0 = 0x0u;
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002c9d38;
L_002c9d2c:;
    r1 = (~(0x0u));
    r0 = 0x0u;
    r0 = __h18_call_00282e6c(r0, r1, r2, r3);
L_002c9d38:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    r0 = 0x43da10u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r2 = 0x1u;
    r1 = (~(0x0u));
    r4 = _cfg_rd32(r0);
    _cfg_wr8((r4 + 0xcu), r2);
    _cfg_wr32((r0 + 0x4u), r1);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c9d94; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c9d8c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002c9d8c:;
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x18u), r0);
L_002c9d94:;
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
    return __h18_call_002c583c(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00206fd8, 352)
extern "C" u32 __h18_lift_00206fd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00206fd8");
extern "C" u32 __h18_lift_00206fd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00207028; case 1u: goto L_00207030; case 2u: goto L_00207048; case 3u: goto L_00207040; case 4u: goto L_00207038; case 5u: goto L_00207020; default: break; } }
    goto L_00207048;
L_00207020:;
    r1 = 0x1u;
    goto L_0020704c;
L_00207028:;
    r1 = 0x2u;
    goto L_0020704c;
L_00207030:;
    r1 = 0x3u;
    goto L_0020704c;
L_00207038:;
    r1 = 0x4u;
    goto L_0020704c;
L_00207040:;
    r1 = 0x5u;
    goto L_0020704c;
L_00207048:;
    r1 = 0x0u;
L_0020704c:;
    r0 = _cfg_rd8((r6 + 0x23u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0020707c; case 1u: goto L_00207084; case 2u: goto L_0020709c; case 3u: goto L_00207094; case 4u: goto L_0020708c; case 5u: goto L_00207074; default: break; } }
    goto L_0020709c;
L_00207074:;
    r0 = 0x1u;
    goto L_002070a0;
L_0020707c:;
    r0 = 0x2u;
    goto L_002070a0;
L_00207084:;
    r0 = 0x3u;
    goto L_002070a0;
L_0020708c:;
    r0 = 0x4u;
    goto L_002070a0;
L_00207094:;
    r0 = 0x5u;
    goto L_002070a0;
L_0020709c:;
    r0 = 0x0u;
L_002070a0:;
    r0 = _cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_002070c8; }
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_002ae818(r0, r1, r2, r3);
    r0 = _cfg_rd16((r0 + 0x24u));
    r1 = _cfg_rd16((r4 + 0x24u));
    r0 = (r0) - (r1);
L_002070c8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    r2 = r0;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r1;
    r2 = _cfg_rd32(r2);
    r1 = _cfg_rd32(r1);
    r0 = 0x0u;
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (N == V) { goto L_002070f8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = 0x1u; }
L_002070f4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002070f8:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (~(0x0u)); }
    if (N != V) { goto L_002070f4; }
    r0 = r2;
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16((r5 + 0x46u));
    r0 = __h18_call_00288380(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16((r4 + 0x46u));
    r0 = __h18_call_00288380(r0, r1, r2, r3);
    r0 = (r0) - (r5);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002c028c, 352)
extern "C" u32 __h18_lift_002c028c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002c028c");
extern "C" u32 __h18_lift_002c028c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r7 = 0x0u;
    r0 = _cfg_rd32((r0 + 0xcu));
    r8 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c02c8; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002c02c0; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c02c8; }
L_002c02c0:;
    r0 = 0x0u;
L_002c02c4:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_002c02c8:;
    r0 = _cfg_rd32((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r7; }
    if (!Z) { goto L_002c02c4; }
    r2 = _cfg_rd32((r4 + 0x18u));
    { u32 _a = (r4 + 0x1cu); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r9 = 0x1u;
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_002c03c4; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r6 = (((r0 << 1u)) >= 32u ? 0u : ((r6) << (((r0 << 1u)) & 31u))); }
    if (Z) { r6 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (N == V) { goto L_002c03c4; }
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c0328; }
    r1 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    r9 = r8;
    if (Z) { goto L_002c0330; }
L_002c0328:;
    r9 = r7;
    goto L_002c03dc;
L_002c0330:;
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (((r6 << 2u)) >= 32u ? 0u : ((r1) << (((r6 << 2u)) & 31u)));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r2 = (r4) + (0x18u);
    r7 = r0;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r8 = 0x0u;
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r7; }
    if (Z) { goto L_002c038c; }
L_002c0360:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_002c0360; }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) - (r1);
    r8 = _cfg_asr32(r8, (_cfg_asr32(r0, 2u)) >= 32u ? 31u : (_cfg_asr32(r0, 2u)));
L_002c038c:;
    r1 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_002c03a8; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_002c03a8:;
    r0 = (r7) + ((r8 << 2u));
    _cfg_wr32((r4 + 0x1cu), r0);
    _cfg_wr32((r4 + 0x18u), r7);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r6);
    _cfg_wr32((r4 + 0x20u), r0);
L_002c03c4:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r5); }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x1cu), r0);
L_002c03dc:;
    r0 = r9; _cfg_logic_f(r0, N, Z);
    if (!Z) { r1 = _cfg_rd32((r4 + 0x10u)); }
    if (!Z) { _cfg_wr32((r5 + 0xcu), r1); }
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
};

// DECOMP_FUNC(0x00157f80, 364)
extern "C" u32 __h18_lift_00157f80(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00157f80");
extern "C" u32 __h18_lift_00157f80(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    r10 = r3;
    r11 = r2;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xcu);
    r0 = _cfg_rd8((r0 + 0x50u));
    s[16] = _cfg_rd32((sp + 0x38u));
    s[17] = _cfg_rd32((sp + 0x44u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001580ac; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00158090; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_00158060; }
    r0 = _cfg_rd32((r5 + 0xd0u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00158060; }
    r0 = (r11) + ((r11 << 1u));
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((sp + 0x3cu));
    r0 = (r10) - (r0);
    _cfg_wr32(sp, r0);
L_00157fe0:;
    r0 = (r4) + ((r4 << 2u));
    r0 = (r0) + ((r4 << 3u));
    r1 = _cfg_rd32((r5 + 0x94u));
    r7 = (r5) + ((r0 << 6u));
    r2 = _cfg_rd32((sp + 0x3cu));
    r0 = _cfg_rd32((r7 + 0xd8u));
    r9 = r10;
    r8 = r0 + (r1 * r11);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015801c; }
    r1 = _cfg_rd8((r5 + 0x7cu));
    r0 = r2;
    r0 = __h18_call_002a21b8(r0, r1, r2, r3);
    r9 = _cfg_rd32(sp);
    r8 = (r8) + (r0);
L_0015801c:;
    r0 = _cfg_rd32((sp + 0x4u));
    r6 = (r7) + ((r0 << 3u));
    r6 = (r6) + (0x10cu);
    r0 = r6;
    r0 = __h18_call_002bd448(r0, r1, r2, r3);
    { u32 _a = r6; _cfg_wr32(_a, r8); _cfg_wr32(_a + 4u, r9); }
    r0 = _cfg_rd32((sp + 0x40u));
    r1 = r6;
    r0 = _cfg_rd32((r0 + (r4 << 2u)));
    _cfg_wr32((r6 + 0x8u), r0);
    r2 = _cfg_rd32((sp + 0x48u));
    r0 = (r7) + (0xd8u);
    r0 = __h18_call_0015c434(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0xd0u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_00157fe0; }
L_00158060:;
    r0 = (r5) + ((r11 << 3u));
    r1 = _cfg_rd32((sp + 0x48u));
    r0 = (r0) + (0x1800u);
    r0 = (r0) + (0x358u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r5 + 0x55u), r0); }
    r0 = _cfg_rd8((r5 + 0x51u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001580b8; }
    goto L_001580dc;
L_00158090:;
    r0 = 0x1u;
    _cfg_wr8((r5 + 0xfu), r0);
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x14u));
    r0 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
L_001580ac:;
    sp = (sp) + (0xcu);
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
L_001580b8:;
    r0 = _cfg_rd32((r5 + 0x5cu));
    r0 = _cfg_sub_f(r0, 0x1u, N, Z, C, V);
    _cfg_wr32((r5 + 0x5cu), r0);
    if (Z) { goto L_001580d4; }
    r0 = _cfg_rd8((r5 + 0x55u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001580dc; }
L_001580d4:;
    r0 = 0x1u;
    _cfg_wr8((r5 + 0x51u), r0);
L_001580dc:;
    sp = (sp) + (0xcu);
    r0 = 0x1u;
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
};

// DECOMP_FUNC(0x002a7c04, 380)
extern "C" u32 __h18_lift_002a7c04(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) __asm__("engine_func_002a7c04");
extern "C" u32 __h18_lift_002a7c04(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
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
    sp = (sp) - (0xcu);
    r6 = r0;
    r0 = (sp) + (0x28u);
    r8 = r3;
    { u32 _b = r0;
    r5 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    }
    r9 = r2;
    r0 = 0x0u;
    r3 = (sp) + (0x4u);
    r2 = 0x1u;
    _cfg_wr32(sp, r0);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = 0x200u;
    r0 = _cfg_rd32((r6 + 0x4u));
    r2 = (r6) + (0x8u);
    r0 = __h18_call_00150b50(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_002a7d3c; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x4cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a7cbc; }
    r1 = _cfg_rd32(r4);
    r0 = r4;
    r1 = _cfg_rd32((r1 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a7cbc; }
    r1 = _cfg_rd32(r4);
    r0 = r4;
    r2 = 0x0u;
    r3 = _cfg_rd32((r1 + 0x40u));
    r1 = r5;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a7cd4; }
    r5 = _cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { r6 = (r6) + (0x200u); }
    if (Z || (N != V)) { goto L_002a7d60; }
L_002a7ca4:;
    r0 = _cfg_rd8((r6 + 0xau));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002a7d04; }
    r0 = r4; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_002a7d3c; }
    goto L_002a7cc4;
L_002a7cbc:;
    r0 = r4; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_002a7d3c; }
L_002a7cc4:;
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x38u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    goto L_002a7d3c;
L_002a7cd4:;
    r1 = (r8) + (0x1fu);
    r2 = (r1) & ~(0x1fu);
    r1 = _cfg_rd32(r4);
    r0 = r4;
    r3 = _cfg_rd32((r1 + 0x24u));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_002a7d60; }
    r0 = r4; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_002a7d3c; }
    goto L_002a7cc4;
L_002a7d04:;
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r7, r5, N, Z, C, V);
    if (!Z && (N == V)) { r0 = r5; }
    if (Z || (N != V)) { r0 = r7; }
    r3 = _cfg_rd32((r1 + 0x24u));
    r0 = (r0) + (0x1fu);
    r2 = (r0) & ~(0x1fu);
    r0 = r4;
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_002a7d48; }
    r0 = r4; _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_002a7cc4; }
L_002a7d3c:;
    sp = (sp) + (0xcu);
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
L_002a7d48:;
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (Z || (N != V)) { goto L_002a7d60; }
    r5 = (r5) - (r0);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r9 = (r9) + (r0);
    if (!Z && (N == V)) { goto L_002a7ca4; }
L_002a7d60:;
    r0 = r4; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_002a7d74; }
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x38u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_002a7d74:;
    sp = (sp) + (0xcu);
    r0 = r8;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0012f588, 384)
extern "C" u32 __h18_lift_0012f588(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0012f588");
extern "C" u32 __h18_lift_0012f588(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd8((r0 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012f608; }
    r0 = 0x4ea4b4u;
    r1 = 0x20u;
    s[0] = 0x3f666666u;
    { u32 _a = (r4 + 0x18u); _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    s[1] = 0x0u;
    r0 = (r4) + (0x20u);
    r5 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((r4 + 0x28u), r5);
L_0012f5c0:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012f5e4; }
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = (r4) + (0xcu);
    r0 = __h18_call_002b777c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0012f5c0;
L_0012f5e4:;
    r1 = (r4) + (0x2cu);
    r0 = (r4) + (0x8u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002b4fb0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r5);
    _cfg_wr32((r4 + 0x30u), r5);
    _cfg_wr32((r4 + 0x34u), r5);
    r0 = 0x1u;
    _cfg_wr8((r4 + 0x38u), r5);
L_0012f608:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x001f6204, 384)
extern "C" u32 __h18_lift_001f6204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_001f6204");
extern "C" u32 __h18_lift_001f6204(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = r0;
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (!Z) { r0 = _cfg_rd8((r6 + 0x6u)); }
    if (Z) { goto L_001f637c; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_001f6274; case 1u: goto L_001f62b4; case 2u: goto L_001f628c; case 3u: goto L_001f6294; case 4u: goto L_001f627c; case 5u: goto L_001f6284; case 6u: goto L_001f626c; case 7u: goto L_001f629c; case 8u: goto L_001f62a4; case 9u: goto L_001f62ac; default: break; } }
    goto L_001f62b4;
L_001f626c:;
    r0 = 0x1u;
    goto L_001f62b8;
L_001f6274:;
    r0 = 0x2u;
    goto L_001f62b8;
L_001f627c:;
    r0 = 0x3u;
    goto L_001f62b8;
L_001f6284:;
    r0 = 0x4u;
    goto L_001f62b8;
L_001f628c:;
    r0 = 0x5u;
    goto L_001f62b8;
L_001f6294:;
    r0 = 0x6u;
    goto L_001f62b8;
L_001f629c:;
    r0 = 0x7u;
    goto L_001f62b8;
L_001f62a4:;
    r0 = 0x8u;
    goto L_001f62b8;
L_001f62ac:;
    r0 = 0x9u;
    goto L_001f62b8;
L_001f62b4:;
    r0 = 0x0u;
L_001f62b8:;
    r1 = _cfg_rd8((r1 + 0x6u));
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_001f62f8; case 1u: goto L_001f6338; case 2u: goto L_001f6310; case 3u: goto L_001f6318; case 4u: goto L_001f6300; case 5u: goto L_001f6308; case 6u: goto L_001f62f0; case 7u: goto L_001f6320; case 8u: goto L_001f6328; case 9u: goto L_001f6330; default: break; } }
    goto L_001f6338;
L_001f62f0:;
    r1 = 0x1u;
    goto L_001f633c;
L_001f62f8:;
    r1 = 0x2u;
    goto L_001f633c;
L_001f6300:;
    r1 = 0x3u;
    goto L_001f633c;
L_001f6308:;
    r1 = 0x4u;
    goto L_001f633c;
L_001f6310:;
    r1 = 0x5u;
    goto L_001f633c;
L_001f6318:;
    r1 = 0x6u;
    goto L_001f633c;
L_001f6320:;
    r1 = 0x7u;
    goto L_001f633c;
L_001f6328:;
    r1 = 0x8u;
    goto L_001f633c;
L_001f6330:;
    r1 = 0x9u;
    goto L_001f633c;
L_001f6338:;
    r1 = 0x0u;
L_001f633c:;
    r0 = _cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_001f6378; }
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001f637c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001f6378; }
    r1 = _cfg_rd16((r4 + 0x4u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r0 = (r1) - (r0);
L_001f6378:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_001f637c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002b5148, 384)
extern "C" u32 __h18_lift_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002b5148");
extern "C" u32 __h18_lift_002b5148(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r0 = __h18_call_0014c2d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r8 = 0x0u; }
    if (!Z) { goto L_002b52c4; }
L_002b5164:;
    r1 = sp;
    r0 = (r4) + (0xb4u);
    r0 = __h18_call_0014d960(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002b51c0; }
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = _cfg_rd32((r0 + 0x8u));
    _cfg_wr32((r4 + 0x178u), r2);
    if (Z) { goto L_002b5164; }
L_002b5190:;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r1; }
    if (!Z) { goto L_002b5190; }
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r4 + 0x188u), r0);
    _cfg_wr8((r4 + 0x18cu), r8);
    r1 = _cfg_rd32((r4 + 0x184u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x188u), r8); }
    if (Z) { _cfg_wr32((r4 + 0x184u), r8); }
    goto L_002b5164;
L_002b51c0:;
    r1 = r7;
    r0 = r4;
    r0 = __h18_call_0014c2d0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r9 = 0x1u; }
    if (Z) { r6 = (r4) + (0x100u); }
    if (!Z) { goto L_002b52c4; }
L_002b51dc:;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_002bb0b4(r0, r1, r2, r3);
    r5 = r0;
L_002b51ec:;
    r0 = (r4) + (0xb4u);
    r0 = __h18_call_0014d9ec(r0, r1, r2, r3);
    r3 = _cfg_rd32((r0 + 0x8u));
    r2 = r0; _cfg_logic_f(r2, N, Z);
    _cfg_wr32((r4 + 0x178u), r3);
    if (Z) { goto L_002b5230; }
L_002b5204:;
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r1; }
    if (!Z) { goto L_002b5204; }
    r0 = _cfg_rd32((r0 + 0xcu));
    _cfg_wr32((r4 + 0x188u), r0);
    _cfg_wr8((r4 + 0x18cu), r8);
    r1 = _cfg_rd32((r4 + 0x184u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { _cfg_wr32((r4 + 0x188u), r8); }
    if (Z) { _cfg_wr32((r4 + 0x184u), r8); }
L_002b5230:;
    r0 = _cfg_rd32((r2 + 0x8u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_002b51ec; }
    r0 = _cfg_rd8((r6 + 0x8cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (!Z) { goto L_002b51dc; }
    r1 = (r4) + (0x184u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (!C || Z) { goto L_002b526c; }
    r3 = (r1) + (r7);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!C || Z) { goto L_002b527c; }
    goto L_002b52bc;
L_002b526c:;
    r12 = _cfg_rd32((r4 + 0x180u));
    r3 = (r1) + (r7);
    (void)_cfg_sub_f(r12, r3, N, Z, C, V);
    if (!C) { goto L_002b528c; }
L_002b527c:;
    r2 = _cfg_rd32((r4 + 0x17cu));
    _cfg_wr32((r4 + 0x184u), r3);
    r0 = (r2) + ((r1 << 2u));
    goto L_002b52a4;
L_002b528c:;
    (void)_cfg_sub_f(r2, r7, N, Z, C, V);
    r1 = r7;
    if (!C) { goto L_002b52bc; }
    r0 = r1;
    _cfg_wr32((r4 + 0x184u), r0);
    r0 = _cfg_rd32((r4 + 0x17cu));
L_002b52a4:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b51dc; }
    r1 = (r4) + (0x184u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x18cu), r9); }
L_002b52bc:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002b51dc; }
L_002b52c4:;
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
};

// DECOMP_FUNC(0x0025067c, 388)
extern "C" u32 __h18_lift_0025067c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025067c");
extern "C" u32 __h18_lift_0025067c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = r1; _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00250734; }
    r0 = __h18_call_002b4854(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    if (Z) { goto L_00250734; }
    r0 = _cfg_rd8((r4 + 0x6du));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_002506b4; }
    r0 = _cfg_rd8((r4 + 0x6bu));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002506bc; }
L_002506b4:;
    r0 = 0x2u;
L_002506b8:;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002506bc:;
    r0 = _cfg_rd16((r4 + 0x62u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002507c4; }
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop/hint */
    if (Z) { goto L_00250734; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = 0x2u;
    r6 = 0x3u;
    r0 = (((r0 << 21u)) >= 32u ? 0u : ((r0) << (((r0 << 21u)) & 31u)));
    (void)_cfg_sub_f(r1, (r0 >> 30u), N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r6, (r0 >> 30u), N, Z, C, V); }
    if (!Z) { r0 = r1; }
    if (!Z) { goto L_002506b8; }
    r0 = _cfg_rd8((r4 + 0x23u));
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0025073c; case 1u: goto L_0025073c; case 2u: goto L_0025073c; case 3u: goto L_00250744; case 4u: goto L_00250744; case 5u: goto L_0025073c; case 6u: goto L_0025073c; case 7u: goto L_00250744; case 8u: goto L_00250744; case 9u: goto L_00250744; case 10u: goto L_0025073c; default: break; } }
    goto L_00250744;
L_00250734:;
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_0025073c:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00250744:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2000000u), N, Z);
    if (!Z) { goto L_0025073c; }
    r0 = _cfg_rd8((r4 + 0x23u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002507a8; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r0 = (((r0 << 23u)) >= 32u ? 0u : ((r0) << (((r0 << 23u)) & 31u)));
    r0 = (((r0 >> 28u)) >= 32u ? 0u : ((r0) >> (((r0 >> 28u)) & 31u)));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0025073c; case 1u: goto L_0025073c; case 2u: goto L_002507a8; case 3u: goto L_0025073c; case 4u: goto L_0025073c; case 5u: goto L_0025073c; case 6u: goto L_0025073c; case 7u: goto L_002507a8; case 8u: goto L_0025073c; default: break; } }
    goto L_002507a8;
L_002507a8:;
    r2 = r4;
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_0023db14(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r6; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_002507c4:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4400u);
    r0 = (r0) + (0xa8u);
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2000000u), N, Z);
    if (!Z) { goto L_0025073c; }
    r3 = 0x1u;
    r2 = r4;
    r1 = r3;
    r0 = r5;
    r0 = __h18_call_003400a4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x3u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0013fe4c, 392)
extern "C" u32 __h18_lift_0013fe4c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0013fe4c");
extern "C" u32 __h18_lift_0013fe4c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x14u);
    r4 = r2;
    r6 = r0;
    r5 = r3;
    r0 = _cfg_rd32((sp + 0x18u));
    r0 = __h18_call_00141968(r0, r1, r2, r3);
    r11 = r0;
    r9 = _cfg_rd32(r4);
    r0 = (r0) + ((r11 << 3u));
    r0 = (r9) + ((r0 << 3u));
    r0 = (r0) + (0x3u);
    r0 = (r0) & ~(0x3u);
    r1 = (r0) - (r5);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0013ffc8; }
    _cfg_wr32(r4, r0);
    _cfg_wr32((r6 + 0x20u), r11);
    r6 = (r6 + 0x20u);
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    _cfg_wr32((r6 + 0x4u), r9);
    if (!C || Z) { goto L_0013ffbc; }
L_0013fea4:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r9; }
    if (Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_0014be88(r0, r1, r2, r3); }
    r1 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x8u), r1);
    _cfg_wr32((sp + 0xcu), r1);
    r0 = _cfg_rd32((sp + 0x18u));
    r1 = (r8) | (0x4000000u);
    r2 = (sp) + (0x8u);
    r0 = __h18_call_00141984(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0013ffac; }
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_0014be3c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0013ffac; }
    r0 = _cfg_rd32((sp + 0x8u));
    r10 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0013ffa0; }
L_0013ff08:;
    r0 = _cfg_rd32(r4);
    r6 = _cfg_rd32((sp + 0xcu));
    r1 = (r0) + (0x23u);
    r1 = (r1) & ~(0x3u);
    r2 = (r1) - (r5);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0013ffc8; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = 0x0u; }
    _cfg_wr32(r4, r1);
    if (Z) { goto L_0013ff3c; }
    r0 = __h18_call_0014bfdc(r0, r1, r2, r3);
    r7 = r0;
L_0013ff3c:;
    r0 = _cfg_rd32(r4);
    r0 = (r0) + (0x1fu);
    r1 = (r0) & ~(0x1fu);
    r0 = (r1) + (r6);
    r0 = (r0) + (0x3u);
    r0 = (r0) & ~(0x3u);
    r2 = (r0) - (r5);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    _cfg_wr32(r4, r1);
    if (!Z && (N == V)) { goto L_0013ffc8; }
    _cfg_wr32(r4, r0);
    r2 = r6;
    r0 = r7;
    r0 = __h18_call_0014bfb0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0013ffc8; }
    r1 = r7; _cfg_logic_f(r1, N, Z);
    if (Z) { goto L_0013ffc8; }
    r0 = _cfg_rd32(sp);
    r0 = __h18_call_002bf75c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x8u));
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0013ff08; }
L_0013ffa0:;
    r1 = r0;
    r0 = _cfg_rd32(sp);
    _cfg_wr32((r0 + 0x28u), r1);
L_0013ffac:;
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r8, r11, N, Z, C, V);
    r9 = (r9) + (0x48u);
    if (!C) { goto L_0013fea4; }
L_0013ffbc:;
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
    sp += 36u;
    return r0;
L_0013ffc8:;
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
    sp += 36u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00155d6c, 392)
extern "C" u32 __h18_lift_00155d6c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00155d6c");
extern "C" u32 __h18_lift_00155d6c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r7 = r2;
    r8 = r3;
    r0 = (r0) + (0x10u);
    r0 = __h18_call_002c3aa8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0015a48c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (!Z) { goto L_00155df0; }
    r1 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r1 + 0x20u));
    r2 = (r0) - (0x7f00u);
    r2 = _cfg_sub_f(r2, 0xffu, N, Z, C, V);
    if (Z) { goto L_00155db4; }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (Z || (N != V)) { goto L_00155dc4; }
L_00155db4:;
    r0 = (r5) + (0x10u);
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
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
L_00155dc4:;
    r9 = (r1) + (0x2cu);
    r4 = r1;
    { u32 _b = r9;
    r9 = _cfg_rd32(_b + 0u);
    r10 = _cfg_rd32(_b + 4u);
    }
    r0 = r5;
    r0 = __h18_call_00155ef4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00155df0; }
    r1 = r10;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r9)(r0, r1, r2, r3);
L_00155df0:;
    r1 = _cfg_rd32(r5);
    r4 = 0x0u;
    r0 = (r1) + (0x1u);
    r0 = (r0) & ~(r1);
    r0 = _cfg_clz32(r0);
    r0 = (0x1fu) - (r0);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00155e48; }
    (void)_cfg_sub_f(r0, 0x18u, N, Z, C, V);
    if (N == V) { goto L_00155e48; }
    r3 = 0x1u;
    r1 = (r1) | (((r0 >= 32u) ? 0u : (r3 << (r0 & 31u))));
    r2 = (r5) + ((r0 << 2u));
    _cfg_wr32(r5, r1);
    r0 = _cfg_rd16((r5 + 0xcu));
    r2 = (r2) + (0x1400u);
    r2 = (r2) + (0x1dcu);
    r0 = (r0) + (0x1u);
    _cfg_wr16((r5 + 0xcu), r0);
    r4 = _cfg_rd32(r2);
    r0 = r4;
    r0 = __h18_call_00159f40(r0, r1, r2, r3);
L_00155e48:;
    _cfg_wr32((r4 + 0x20u), r6);
    r0 = _cfg_rd32((r5 + 0x4u));
    r2 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00155eb0; }
L_00155e5c:;
    r1 = _cfg_rd32((r0 + 0x20u));
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00155e90; }
    r1 = _cfg_rd32((r0 + 0x24u));
    _cfg_wr32((r4 + 0x28u), r0);
    r3 = r4;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x24u), r1);
    if (!Z) { _cfg_wr32((r1 + 0x28u), r3); }
    if (Z) { _cfg_wr32((r3 + 0x24u), r2); }
    if (Z) { _cfg_wr32((r5 + 0x4u), r4); }
    _cfg_wr32((r0 + 0x24u), r4);
    goto L_00155ec0;
L_00155e90:;
    r1 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = r1; }
    if (!Z) { goto L_00155e5c; }
    _cfg_wr32((r0 + 0x28u), r4);
    _cfg_wr32((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x28u), r2);
    goto L_00155ebc;
L_00155eb0:;
    _cfg_wr32((r4 + 0x24u), r2);
    _cfg_wr32((r5 + 0x4u), r4);
    _cfg_wr32((r4 + 0x28u), r2);
L_00155ebc:;
    _cfg_wr32((r5 + 0x8u), r4);
L_00155ec0:;
    r0 = (r5) + (0x10u);
    r0 = __h18_call_002c3a24(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x68u));
    r1 = 0x2u;
    r0 = __h18_call_0015a420(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x68u));
    r1 = _cfg_rd16((r0 + 0x4u));
    r1 = (r1) + (0x1u);
    _cfg_wr16((r0 + 0x4u), r1);
    r0 = (r4) + (0x2cu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r7);
    _cfg_wr32(_b + 4u, r8);
    }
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
};

// DECOMP_FUNC(0x002961f8, 408)
extern "C" u32 __h18_lift_002961f8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002961f8");
extern "C" u32 __h18_lift_002961f8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = (r0) + (0xcf00u);
    r4 = r0;
    r0 = _cfg_rd16s((r5 + 0xcau));
    sp = (sp) - (0x20u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16s((r5 + 0xc8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_00296388; }
    r0 = __h18_call_002b6e44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0029626c; }
    r0 = __h18_call_00295e74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00296388; }
    r0 = __h18_call_001ab8d8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x5au, N, Z, C, V);
    if (Z || (N != V)) { goto L_00296388; }
    r0 = __h18_call_00201458(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00296388; }
    r0 = _cfg_rd16s((r5 + 0xcau));
    r1 = _cfg_rd16s((r5 + 0xc8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_00296388; }
    sp = (sp) + (0x20u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00295e48(r0, r1, r2, r3);
L_0029626c:;
    r2 = _cfg_rd16s((r5 + 0xc8u));
    r6 = (r4) + (0x3400u);
    r1 = (~(0x0u));
    r0 = 0x0u;
    r6 = (r6) + (0x16cu);
L_00296280:;
    r3 = (r4) + ((r0 << 1u));
    r3 = (r3) + (0xcf00u);
    r3 = _cfg_rd16s((r3 + 0x96u));
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    if (!Z) { goto L_002962ac; }
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32(r6); }
    if (Z) { r1 = 0xc8u; }
    if (Z) { goto L_00296334; }
    goto L_002962b8;
L_002962ac:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x19u, N, Z, C, V);
    if (N != V) { goto L_00296280; }
L_002962b8:;
    r0 = (r1) - (0x1u);
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x0u;
    _cfg_wr32(sp, r0);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    _cfg_wr32((sp + 0x18u), r0);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = _cfg_rd16((r4 + 0x46u));
    r0 = __h18_call_002bd25c(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x8u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0x46u));
    r1 = 0x0u;
    r0 = __h18_call_002bd020(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r1 = sp;
    r0 = 0x10u;
    r0 = __h18_call_00295904(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = 0xc9u;
L_00296334:;
    r0 = __h18_call_0027ea24(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0xc8u));
    r1 = 0x1u;
    r0 = (r0) + (0x1u);
    _cfg_wr16((r5 + 0xc8u), r0);
    r0 = r1;
    r0 = __h18_call_0027e9e4(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0xcau));
    r1 = _cfg_rd16s((r5 + 0xc8u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_00296378; }
    r0 = (~(0x0u));
    r0 = __h18_call_0020146c(r0, r1, r2, r3);
    sp = (sp) + (0x20u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_001ab8ec(r0, r1, r2, r3);
L_00296378:;
    sp = (sp) + (0x20u);
    r0 = 0x5au;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_0020146c(r0, r1, r2, r3);
L_00296388:;
    sp = (sp) + (0x20u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

extern "C" u32 __h18_call_002af604(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002af604"); // 0x002af604
// DECOMP_FUNC(0x00150164, 444)
extern "C" u32 __h18_lift_00150164(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00150164");
extern "C" u32 __h18_lift_00150164(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x8u));
    r3 = _cfg_rd32((r1 + 0x8u));
    r6 = _cfg_rd32((r2 + 0x20u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0015030c; }
    r5 = _cfg_rd32((r2 + 0x24u));
    r10 = 0x0u;
L_00150188:;
    r12 = (r2) + (0x24u);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (!Z) { r12 = (r12) + (r5); }
    if (Z) { r12 = r10; }
    { u32 _a = (r12 + (r4 << 2u)); u32 _wb = (r12 + (r4 << 2u)); r7 = _cfg_rd32(_a); r12 = _wb; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r12 = (r12) + (r7); }
    if (Z) { r12 = r10; }
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    if (!Z) { goto L_00150310; }
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0xcu));
    r6 = r1;
    r11 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001501e0; }
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0015030c; }
    r0 = __h18_call_002af604(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0015030c; }
L_001501e0:;
    r0 = _cfg_rd32((r6 + 0xcu));
    r9 = (r4) + (0x10u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0015030c; }
    r1 = (r9) + (0xcu);
    r3 = _cfg_rd32((r9 + 0x8u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r4 = (r9) + (0x4u);
    r0 = 0x1u;
    r3 = (r1) - (r3);
    r1 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, _cfg_asr32(r3, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_001502e8; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r1 << 1u); }
    if (Z) { r5 = 0x1u; }
    r1 = (r2) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, r5, N, Z, C, V);
    if (N == V) { goto L_001502e8; }
    r0 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00150244; }
    r0 = (r2) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_0015024c; }
L_00150244:;
    r0 = r10;
    goto L_00150300;
L_0015024c:;
    r0 = _cfg_rd32(r4);
    r1 = (r5 << 2u);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r4) + (0x4u);
    r8 = 0x0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r7; }
    if (Z) { goto L_001502ac; }
L_00150280:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_00150280; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) - (r1);
    r8 = _cfg_asr32(r0, 2u);
L_001502ac:;
    r1 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_001502c8; }
    r0 = _cfg_rd32(r4);
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_001502c8:;
    r0 = (r7) + ((r8 << 2u));
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32((r4 + 0x4u), r7);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0xcu), r0);
    r0 = r11;
L_001502e8:;
    r1 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r1, r6); }
    r1 = _cfg_rd32((r4 + 0x8u));
    r1 = (r1) + (0x4u);
    _cfg_wr32((r4 + 0x8u), r1);
L_00150300:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32(r9); }
    if (!Z) { _cfg_wr32((r6 + 0xcu), r0); }
L_0015030c:;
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
L_00150310:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r6, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00150188; }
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
;

// DECOMP_FUNC(0x002d0204, 448)
extern "C" u32 __h18_lift_002d0204(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_002d0204");
extern "C" u32 __h18_lift_002d0204(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r2 = 0x43dd68u;
    r0 = _cfg_rd16(r0);
    r1 = _cfg_rd16(r1);
    r4 = _cfg_rd32(r2);
    r0 = (r4) + ((r0 << 3u));
    r1 = (r4) + ((r1 << 3u));
    r0 = (r0) + (0x1000u);
    r1 = (r1) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x390u));
    r1 = _cfg_rd32((r1 + 0x390u));
    r0 = (r0 << 17u);
    r8 = (r1 << 17u);
    r0 = (r0 >> 17u);
    r8 = (r8 >> 17u);
    r9 = r0;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r0 = r8;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r10 = r0;
    r0 = _cfg_rd16(r5);
    r0 = __h18_call_00288380(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16(r10);
    r0 = __h18_call_00288380(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z) { goto L_002d02c0; }
    r0 = r9;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r0 = r8;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8((r0 + 0x2u));
    r2 = _cfg_rd8((r5 + 0x2u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002d02c0; }
    r0 = _cfg_rd8((r5 + 0x3u));
    r2 = _cfg_rd8((r1 + 0x3u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002d02c0; }
    r0 = _cfg_rd16(r1);
    r1 = _cfg_rd16(r5);
    r0 = (r0) - (r1);
L_002d02c0:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002d0378; }
    r0 = _cfg_rd16(r6);
    r1 = _cfg_rd16(r7);
    r0 = (r4) + ((r0 << 3u));
    r1 = (r4) + ((r1 << 3u));
    r0 = (r0) + (0x1000u);
    r1 = (r1) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0x390u));
    r1 = _cfg_rd32((r1 + 0x390u));
    r0 = (r0 << 2u);
    r1 = (r1 << 2u);
    r0 = (r0 >> 17u);
    r4 = (r1 >> 17u);
    r5 = r4;
    r7 = r0;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16(r6);
    r0 = __h18_call_00288380(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16(r4);
    r0 = __h18_call_00288380(r0, r1, r2, r3);
    r0 = _cfg_sub_f(r0, r6, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002d0378; }
    r0 = r7;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd8((r0 + 0x2u));
    r2 = _cfg_rd8((r4 + 0x2u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002d0378; }
    r0 = _cfg_rd8((r4 + 0x3u));
    r2 = _cfg_rd8((r1 + 0x3u));
    r0 = _cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { goto L_002d0378; }
    r0 = _cfg_rd16(r1);
    r1 = _cfg_rd16(r4);
    r0 = (r0) - (r1);
L_002d0378:;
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
};

// DECOMP_FUNC(0x0029fae8, 452)
extern "C" u64 ui_func_002c615c(u32 numerator, u32 denominator);
extern "C" void ui_func_00296f18(volatile u8* axis, s32 start, s32 metadata);
extern "C" void ui_func_00296ef8(volatile u8* axis, u8 first, u8 second,
                                  u8 third, u8 fourth);
extern "C" void camp_func_003170a0(volatile u8* axis, u8 first, u8 second,
                                    u8 third, u8 fourth);

extern "C" u32 camp_func_0029fae8(volatile u8* cursor, s32 total_items,
                                   s32 visible_rows, s32 columns,
                                   s32 wrap_row, s32 repeat) {
    const bool use_wrap_ids = wrap_row != 0 && columns <= 1;
    if (total_items <= 0) {
        cursor[0x62] = 1;
        return 1;
    }

    if (columns == 1 && visible_rows > total_items) {
        visible_rows = total_items;
    }
    *reinterpret_cast<volatile s32*>(cursor + 0x50) = total_items;
    cursor[0x62] = 0;

    const u64 quotient_and_remainder = ui_func_002c615c(
        static_cast<u32>(total_items), static_cast<u32>(columns));
    const s32 quotient = static_cast<s32>(static_cast<u32>(quotient_and_remainder));
    const s32 remainder = static_cast<s32>(quotient_and_remainder >> 32);
    const s32 rows = quotient + (remainder > 0 ? 1 : 0);

    ui_func_00296f18(cursor, visible_rows, rows);
    ui_func_00296ef8(cursor, 6, 5, use_wrap_ids ? 3 : 32,
                     use_wrap_ids ? 4 : 32);
    if (repeat != 0) {
        camp_func_003170a0(cursor, 15, 14, use_wrap_ids ? 12 : 32,
                           use_wrap_ids ? 13 : 32);
    }

    volatile u8* const column_axis = cursor + 0x28;
    if (visible_rows == 1 && columns > 1) {
        if (columns > total_items) {
            columns = total_items;
        }
        ui_func_00296f18(column_axis, columns, total_items);
    } else {
        ui_func_00296f18(column_axis, columns, columns);
    }
    ui_func_00296ef8(column_axis, 3, 4, 32, 32);
    if (repeat != 0) {
        camp_func_003170a0(column_axis, 12, 13, 32, 32);
    }

    *reinterpret_cast<volatile u16*>(cursor + 0x5C) = 0;
    *reinterpret_cast<volatile u16*>(cursor + 0x5E) = 0;
    *reinterpret_cast<volatile s32*>(cursor + 0x14) = 1;
    *reinterpret_cast<volatile s32*>(column_axis + 0x14) = 1;
    return reinterpret_cast<u32>(column_axis);
}

// DECOMP_FUNC(0x002ff740, 488)
extern "C" u32 __h18_lift_002ff740(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_002ff740");
extern "C" u32 __h18_lift_002ff740(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = 0x0u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x1u;
    r0 = __h18_call_00296f60(r0, r1, r2, r3);
    r0 = __h18_call_00249bac(r0, r1, r2, r3);
    r2 = sp;
    r1 = (sp) + (0x8u);
    r0 = __h18_call_00249b54(r0, r1, r2, r3);
    r0 = _cfg_rd32(sp);
    r6 = _cfg_rd32((sp + 0x8u));
    r0 = (r0) + (r6);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { r8 = 0x34u; }
    if (Z || (N != V)) { goto L_002ff8b0; }
L_002ff784:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x1fc0u);
    r1 = (r6) + ((r6 << 4u));
    r0 = _cfg_rd32(r0);
    r1 = (r1) + ((r6 << 6u));
    r5 = (r0) + ((r1 << 3u));
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (!Z) { goto L_002ff898; }
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_002ff898; }
    _cfg_logic_f((r0) & (0x40u), N, Z);
    if (Z) { r0 = _cfg_rd16((r5 + 0xceu)); }
    if (Z) { (void)_cfg_sub_f(r0, r7, N, Z, C, V); }
    if (!Z) { goto L_002ff898; }
    r0 = _cfg_rd32((r5 + 0x278u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_002ff808; }
L_002ff7d4:;
    r0 = _cfg_rd32((r5 + 0x278u));
    r1 = (r8) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + r1));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002ff7fc; }
    r0 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002ff900; }
L_002ff7fc:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002ff7d4; }
L_002ff808:;
    r0 = _cfg_rd32((r5 + 0x27cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r4 = 0x0u; }
    if (Z) { goto L_002ff84c; }
L_002ff818:;
    r0 = _cfg_rd32((r5 + 0x27cu));
    r1 = (r8) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + r1));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002ff840; }
    r0 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002ff900; }
L_002ff840:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002ff818; }
L_002ff84c:;
    r0 = _cfg_rd32((r5 + 0x284u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ff898; }
    r0 = _cfg_rd16((r5 + 0xceu));
    r0 = __h18_call_002b9364(r0, r1, r2, r3);
    r5 = r0;
    r4 = 0x0u;
L_002ff868:;
    r0 = (r5) + ((r4 << 1u));
    r0 = _cfg_rd16((r0 + 0x3cu));
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002ff88c; }
    r0 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002ff900; }
L_002ff88c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V);
    if (N != V) { goto L_002ff868; }
L_002ff898:;
    r0 = _cfg_rd32((sp + 0x8u));
    r1 = _cfg_rd32(sp);
    r6 = (r6) + (0x1u);
    r0 = (r0) + (r1);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (N != V) { goto L_002ff784; }
L_002ff8b0:;
    /* nop */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r0 = (r0) + (0x4900u);
    r0 = _cfg_rd8((r0 + 0xc5u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002ff914; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00249b0c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002ff914; }
    r1 = _cfg_rd16((r0 + 0xceu));
    (void)_cfg_sub_f(r1, r7, N, Z, C, V);
    if (!Z) { goto L_002ff914; }
    r0 = __h18_call_001d29c8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002ff914; }
L_002ff900:;
    r0 = 0x1u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
L_002ff914:;
    r0 = 0x0u;
    r0 = __h18_call_0028df54(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    r0 = 0x1u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x0027e668, 492)
extern "C" u32 __h18_lift_0027e668(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0027e668");
extern "C" u32 __h18_lift_0027e668(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = r1;
    r9 = r2;
    r8 = r3;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027e69c; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (!Z) { goto L_0027e84c; }
    r0 = _cfg_rd32((r5 + 0x28u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (N == V) { goto L_0027e84c; }
L_0027e69c:;
    r0 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027e834; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r10 = 0x0u;
    if (!Z) { goto L_0027e6c4; }
    r1 = (r5) + (0x20u);
    r0 = (~(0x0u));
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    _cfg_wr32((r5 + 0x4u), r10);
L_0027e6c4:;
    /* nop/hint */
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r5 + 0x1cu));
    r4 = _cfg_rd32((r5 + 0x18u));
    r6 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0027e84c; }
    r0 = (r9) + ((r9 << 4u));
    r11 = (r0) + ((r9 << 6u));
    r0 = _cfg_rd32(sp);
    r10 = (r0) + (0x1fc0u);
L_0027e6f4:;
    r0 = _cfg_rd8(r4);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (!Z) { goto L_0027e838; }
    (void)_cfg_sub_f(r7, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V); }
    if (Z) { goto L_0027e718; }
    (void)_cfg_sub_f(r7, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x5u, N, Z, C, V); }
    if (!Z) { goto L_0027e7ac; }
L_0027e718:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N != V) { goto L_0027e7ac; }
    r0 = r9;
    r0 = __h18_call_003bf798(r0, r1, r2, r3);
    r1 = r0;
    r2 = _cfg_rd8((r4 + 0x1u));
    r0 = _cfg_rd32(r10);
    (void)_cfg_sub_f(r2, 0x5u, N, Z, C, V);
    r0 = (r0) + ((r11 << 3u));
    if (!C) { switch (r2) { case 0u: goto L_0027e7ac; case 1u: goto L_0027e758; case 2u: goto L_0027e774; case 3u: goto L_0027e790; case 4u: goto L_0027e7a0; default: break; } }
    goto L_0027e7ac;
L_0027e758:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027e838; }
    r0 = _cfg_rd16((r0 + 0xceu));
    r1 = _cfg_rd16((r4 + 0x2u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0027e838; }
    goto L_0027e7ac;
L_0027e774:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0027e838; }
    r0 = _cfg_rd16((r0 + 0xceu));
    r1 = _cfg_rd16((r4 + 0x2u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0027e7ac; }
    goto L_0027e838;
L_0027e790:;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_0027e838; }
    goto L_0027e7ac;
L_0027e7a0:;
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x20u), N, Z);
    if (Z) { goto L_0027e838; }
L_0027e7ac:;
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027e800; }
    (void)_cfg_sub_f(r7, 0xau, N, Z, C, V);
    if (!C) { switch (r7) { case 0u: goto L_0027e7e8; case 1u: goto L_0027e800; case 2u: goto L_0027e800; case 3u: goto L_0027e800; case 4u: goto L_0027e800; case 5u: goto L_0027e7e8; case 6u: goto L_0027e7e8; case 7u: goto L_0027e7e8; case 8u: goto L_0027e7e8; case 9u: goto L_0027e7e8; default: break; } }
    goto L_0027e800;
L_0027e7e8:;
    r0 = _cfg_rd32(sp);
    r1 = (r0) + (0x4000u);
    r1 = (r1) + (0x4a0u);
    r2 = _cfg_rd32(r1);
    r2 = (r2) | (0x100000u);
    _cfg_wr32(r1, r2);
L_0027e800:;
    r0 = _cfg_rd32((r5 + 0x10u));
    r1 = (r4) + (0x4u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_0027e838; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0027e830; }
    r1 = 0x0u;
    _cfg_wr32((r5 + 0x20u), r0);
    _cfg_wr8((r5 + 0x2cu), r1);
    _cfg_wr32((r5 + 0x24u), r7);
L_0027e830:;
    r0 = 0x1u;
L_0027e834:;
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
L_0027e838:;
    r0 = _cfg_rd32((r5 + 0x1cu));
    r6 = (r6) + (0x1u);
    r4 = (r4) + (0x24u);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0027e6f4; }
L_0027e84c:;
    r0 = 0x0u;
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
};

// DECOMP_FUNC(0x002c1830, 504)
extern "C" s32 ui_func_002b902c(u32 id);
extern "C" s32 ui_func_002bffbc(u32 id);
extern "C" u32 ui_func_002c17d4(u32 id);

using H2LogicalFallback = u32 (*)(u32);

extern "C" u32 camp_func_002c1830(u32 id, u32 mode) {
    u32 value = 0;
    if (mode == 0) {
        value = static_cast<u32>(ui_func_002b902c(id));
    } else if (mode == 1) {
        value = static_cast<u32>(ui_func_002bffbc(id));
    } else if (mode == 2) {
        value = ui_func_002c17d4(id);
    } else {
        return 0;
    }
    if (value != 0) {
        return value;
    }

    const u32 fallback_code = static_cast<u32>(id == 0)
                            + (static_cast<u32>(id == 1) << 1)
                            + static_cast<u32>(id == 7) * 6u
                            + static_cast<u32>(id == 8) * 5u
                            + static_cast<u32>(id == 9) * 3u
                            + static_cast<u32>(id == 10) * 4u;
    const u32 secondary_id = id >= 3 && id <= 6 ? id + 9u : 0u;

    if (secondary_id != 0) {
        if (mode == 0) {
            value = static_cast<u32>(ui_func_002b902c(secondary_id));
        } else if (mode == 1) {
            value = static_cast<u32>(ui_func_002bffbc(secondary_id));
        } else {
            value = ui_func_002c17d4(secondary_id);
        }
        if (value != 0) {
            return value;
        }
    }
    if (fallback_code == 0) {
        return 0;
    }

    const u32 fallback_address = mode == 0 ? 0x00125C10u
                              : mode == 1 ? 0x00124FA8u
                                          : 0x00124F0Cu;
    return reinterpret_cast<H2LogicalFallback>(fallback_address)(fallback_code);
}


// DECOMP_FUNC(0x0014056c, 524)
extern "C" u32 __h18_lift_0014056c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0014056c");
extern "C" u32 __h18_lift_0014056c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x3cu);
    r6 = r0;
    r4 = r1;
    r9 = r2;
    r8 = _cfg_rd32((sp + 0x60u));
    r0 = _cfg_rd32((r0 + 0x4u));
    r7 = r3;
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    _cfg_logic_f((r7) & (0x4u), N, Z);
    r5 = r0;
    r11 = 0x0u;
    if (Z) { goto L_001405c0; }
    r3 = r8;
    r2 = r9;
    r1 = r5;
    r0 = r6;
    _cfg_wr32(sp, r11);
    r0 = __h18_call_002ac8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001406f8; }
L_001405c0:;
    _cfg_logic_f((r7) & (0x8u), N, Z);
    if (Z) { goto L_0014076c; }
    r0 = _cfg_rd32(r6);
    r1 = r5;
    r2 = _cfg_rd32((r0 + 0x10u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r10 = 0x1u;
    if (Z) { goto L_00140700; }
    r1 = r0;
    r0 = (sp) + (0x2cu);
    r0 = __h18_call_002ac880(r0, r1, r2, r3);
    r0 = (sp) + (0x2cu);
    /* nop */
    r0 = __h18_call_002ac864(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop */
    if (Z) { goto L_001406f4; }
    r0 = _cfg_rd32(r5);
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0014076c; }
L_0014061c:;
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C || Z) { goto L_001406f4; }
    r0 = (r5) + ((r4 << 3u));
    r0 = _cfg_add_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_001406f4; }
    { u32 _a = r0; r10 = _cfg_rd32(_a); r11 = _cfg_rd32(_a + 4u); }
    r1 = 0x0u;
    r0 = (~(0x0u));
    _cfg_wr8((sp + 0x20u), r1);
    _cfg_wr32((sp + 0x18u), r0);
    r0 = _cfg_rd32((r6 + 0x4u));
    r2 = (sp) + (0x18u);
    r1 = r10;
    r0 = __h18_call_00152298(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001406f4; }
    r0 = _cfg_rd8((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00140698; }
    r3 = r9;
    r2 = r11;
    r1 = r10;
    r0 = r6;
    _cfg_wr32(sp, r8);
    r0 = __h18_call_0014c168(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001406f4; }
    goto L_001406e0;
L_00140698:;
    r1 = r10;
    _cfg_logic_f((r7) & (0x8u), N, Z);
    r11 = r6;
    r10 = r8;
    _cfg_wr32((sp + 0x10u), r9);
    if (Z) { goto L_001406e0; }
    r0 = _cfg_rd32((r11 + 0x4u));
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    r2 = 0x1u;
    r1 = r0;
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32((sp + 0x10u));
    r3 = r10;
    r0 = r11;
    r0 = __h18_call_002ac8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001406f4; }
L_001406e0:;
    r0 = _cfg_rd32(r5);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_0014061c; }
    goto L_0014076c;
L_001406f4:;
    r0 = 0x0u;
L_001406f8:;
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
L_00140700:;
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = r4;
    r0 = __h18_call_001522dc(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd32(r0);
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_0014076c; }
L_00140720:;
    r0 = (r5) + ((r4 << 2u));
    _cfg_logic_f((r7) & (0x8u), N, Z);
    r1 = _cfg_rd32((r0 + 0x4u));
    if (Z) { goto L_0014075c; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    r1 = r0;
    r3 = r8;
    r2 = r9;
    r0 = r6;
    _cfg_wr32(sp, r10);
    r0 = __h18_call_002ac8e4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_001406f8; }
L_0014075c:;
    r0 = _cfg_rd32(r5);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_00140720; }
L_0014076c:;
    sp = (sp) + (0x3cu);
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
};

// DECOMP_FUNC(0x00237c74, 544)
extern "C" u32 __h18_lift_00237c74(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00237c74");
extern "C" u32 __h18_lift_00237c74(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r1 = 0x2u;
    r7 = r2;
    r9 = r0;
    r8 = r3;
    r5 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z) { goto L_00237e80; }
    r1 = _cfg_add_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_00237cbc; }
    _cfg_wr32((r1 + 0x8u), r4);
    _cfg_wr32(r1, r1);
    _cfg_wr32((r1 + 0xcu), r4);
    _cfg_wr32((r1 + 0x4u), r1);
L_00237cbc:;
    r1 = _cfg_rd32(r5);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32(r0);
    r5 = r0;
    _cfg_wr32((r1 + 0x4u), r0);
    r1 = _cfg_rd32((r9 + 0x10u));
    _cfg_wr32((r0 + 0x10u), r1);
    r0 = _cfg_rd32((r9 + 0x8u));
    r1 = 0x1u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00237e80; }
    r1 = _cfg_add_f(r0, 0x8u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r1, r4); }
    if (!Z) { _cfg_wr32((r1 + 0x4u), r4); }
    r2 = _cfg_rd32(r9);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r9);
    }
    _cfg_wr32(r9, r0);
    r1 = _cfg_rd32(r0);
    _cfg_wr32((r1 + 0x4u), r0);
    r1 = _cfg_rd32(r7);
    r0 = (r0) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r5);
    }
    r1 = _cfg_rd32(r8);
    r0 = _cfg_rd32(r7);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { r6 = _cfg_rd32((r0 + 0xcu)); }
    if (Z) { goto L_00237e74; }
    goto L_00237e64;
L_00237d38:;
    r1 = _cfg_rd32((r6 + 0x8u));
    r4 = _cfg_rd32((r9 + 0x4u));
    r0 = r9;
    r2 = 0x0u;
L_00237d48:;
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (Z) { goto L_00237d60; }
    r3 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!Z) { r4 = _cfg_rd32((r4 + 0x4u)); }
    if (!Z) { goto L_00237d48; }
L_00237d60:;
    (void)_cfg_sub_f(r4, r9, N, Z, C, V);
    if (Z) { goto L_00237dcc; }
    r0 = _cfg_rd32((r5 + 0x10u));
    r10 = (r5) + (0x8u);
    r1 = 0x2u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r11 = r0; _cfg_logic_f(r11, N, Z);
    /* nop/hint */
    if (Z) { goto L_00237e88; }
    r0 = _cfg_add_f(r11, 0x8u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00237f10(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r10);
    r2 = sp;
    r1 = (r6) + (0x8u);
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r10);
    }
    _cfg_wr32(r10, r11);
    r0 = _cfg_rd32(r11);
    _cfg_wr32((r0 + 0x4u), r11);
    r0 = _cfg_rd32((r4 + 0xcu));
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd32((r9 + 0x10u));
    r0 = (r11) + (0x8u);
    r0 = __h18_call_003f73b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00237e80; }
    goto L_00237e60;
L_00237dcc:;
    _cfg_wr32((sp + 0x4u), r2);
    r0 = _cfg_rd32((r6 + 0x8u));
    r3 = sp;
    r2 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(r8);
    r1 = (sp) + (0x4u);
    _cfg_wr32(sp, r0);
    r0 = r9;
    r0 = __h18_lift_00237c74(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00237e80; }
    r0 = _cfg_rd32((r5 + 0x10u));
    r4 = (r5) + (0x8u);
    r1 = 0x2u;
    r0 = __h18_call_00238c44(r0, r1, r2, r3);
    r10 = r0; _cfg_logic_f(r10, N, Z);
    /* nop/hint */
    if (Z) { goto L_00237e88; }
    r0 = _cfg_add_f(r10, 0x8u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_00237f10(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r4);
    r2 = sp;
    r1 = (r6) + (0x8u);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r4);
    }
    _cfg_wr32(r4, r10);
    r0 = _cfg_rd32(r10);
    _cfg_wr32((r0 + 0x4u), r10);
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32(sp, r0);
    r3 = _cfg_rd32((r9 + 0x10u));
    r0 = (r10) + (0x8u);
    r0 = __h18_call_003f73b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00237e80; }
L_00237e60:;
    r6 = _cfg_rd32((r6 + 0x4u));
L_00237e64:;
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x8u);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!Z) { goto L_00237d38; }
L_00237e74:;
    r0 = _cfg_rd32((sp + 0x10u));
    _cfg_wr32(r0, r5);
    r0 = 0x1u;
L_00237e80:;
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
L_00237e88:;
    sp = (sp) + (0x1cu);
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
    return r0;
};

// DECOMP_FUNC(0x0016c490, 576)
extern "C" __attribute__((naked)) void func_0016c490() {
    asm volatile(
        ".arm\n"
        ".hword 0x5870, 0xe92d, 0x07f8, 0xeb00\n"
        ".hword 0x5006, 0xe1a0, 0x07f6, 0xeb00\n"
        ".hword 0x9fef, 0xe280, 0x0180, 0xe899\n"
        ".hword 0x5007, 0xe085, 0x6008, 0xe086\n"
        ".hword 0x0060, 0xe884, 0x708b, 0xe085\n"
        ".hword 0x7007, 0xe207, 0x8001, 0xe206\n"
        ".hword 0x7188, 0xe087, 0x000f, 0xe92d\n"
        ".hword 0x2014, 0xe59d, 0x100c, 0xe590\n"
        ".hword 0x0002, 0xe080, 0x000c, 0xe590\n"
        ".hword 0x80c6, 0xe1a0, 0x000b, 0xe080\n"
        ".hword 0x0508, 0xe080, 0x00c5, 0xe080\n"
        ".hword 0x100b, 0xe081, 0x2018, 0xe59d\n"
        ".hword 0x30e8, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8107, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x0000, 0xe59d, 0x2014, 0xe59d\n"
        ".hword 0x1024, 0xe590, 0x0002, 0xe080\n"
        ".hword 0x0024, 0xe590, 0x8146, 0xe1a0\n"
        ".hword 0x00ab, 0xe080, 0x0508, 0xe080\n"
        ".hword 0x0145, 0xe080, 0x10ab, 0xe081\n"
        ".hword 0x2018, 0xe59d, 0x20a2, 0xe1a0\n"
        ".hword 0x30e8, 0xe24f, 0x508b, 0xe085\n"
        ".hword 0x50c5, 0xe1a0, 0x5007, 0xe205\n"
        ".hword 0x80c6, 0xe1a0, 0x8001, 0xe208\n"
        ".hword 0x5188, 0xe085, 0xe008, 0xe28f\n"
        ".hword 0x6000, 0xe1a0, 0x8105, 0xe793\n"
        ".hword 0xf003, 0xe088, 0x2018, 0xe59d\n"
        ".hword 0x20a2, 0xe1a0, 0x0c02, 0xe286\n"
        ".hword 0x1502, 0xe041, 0x1c02, 0xe281\n"
        ".hword 0x3f4a, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8105, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x987f, 0xe8bd, 0x0808, 0x0808\n"
        ".hword 0x0808, 0x0808, 0x0202, 0x0202\n"
        ".hword 0x0303, 0x0606, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0707, 0x0405\n"
        ".hword 0x0909, 0x0909, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0034, 0x0000\n"
        ".hword 0x005c, 0x0000, 0x0074, 0x0000\n"
        ".hword 0x008c, 0x0000, 0x00a4, 0x0000\n"
        ".hword 0x00bc, 0x0000, 0x1740, 0x0000\n"
        ".hword 0x1804, 0x0000, 0x00d4, 0x0000\n"
        ".hword 0x00f0, 0x0000, 0x0301, 0x0504\n"
        ".hword 0x0606, 0x0505, 0x0403, 0x0000\n"
        ".hword 0xe004, 0xe52d, 0x5004, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xe00c, 0xe28f\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xffa5, 0xeaff\n"
        ".hword 0x0620, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x5004, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xff97, 0xebff\n"
        ".hword 0x061a, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x5008, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xff91, 0xebff\n"
        ".hword 0x0614, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x500c, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xff8b, 0xebff\n"
        ".hword 0x060e, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x5010, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xff85, 0xebff\n"
        ".hword 0x0608, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x5014, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xff7f, 0xebff\n"
        ".hword 0x0602, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x0204, 0xeb00\n"
        ".hword 0xba02, 0xe28b, 0x0202, 0xeb00\n"
        ".hword 0xba02, 0xe24b, 0x05fb, 0xeb00\n"
        ".hword 0xf004, 0xe49d, 0xe004, 0xe52d\n"
        ".hword 0x009e, 0xeb00, 0xb008, 0xe28b\n"
        ".hword 0x009c, 0xeb00, 0xb008, 0xe24b\n"
        ".hword 0x05f4, 0xeb00, 0xf004, 0xe49d\n"
    );
};

// DECOMP_FUNC(0x00172a90, 576)
extern "C" __attribute__((naked)) void func_00172a90() {
    asm volatile(
        ".arm\n"
        ".hword 0x5870, 0xe92d, 0x07f8, 0xeb00\n"
        ".hword 0x5006, 0xe1a0, 0x07f6, 0xeb00\n"
        ".hword 0x9fef, 0xe280, 0x0180, 0xe899\n"
        ".hword 0x5007, 0xe085, 0x6008, 0xe086\n"
        ".hword 0x0060, 0xe884, 0x708b, 0xe085\n"
        ".hword 0x7007, 0xe207, 0x8001, 0xe206\n"
        ".hword 0x7188, 0xe087, 0x000f, 0xe92d\n"
        ".hword 0x2014, 0xe59d, 0x100c, 0xe590\n"
        ".hword 0x0002, 0xe080, 0x000c, 0xe590\n"
        ".hword 0x80c6, 0xe1a0, 0x000b, 0xe080\n"
        ".hword 0x0408, 0xe080, 0x00c5, 0xe080\n"
        ".hword 0x100b, 0xe081, 0x2018, 0xe59d\n"
        ".hword 0x30e8, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8107, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x0000, 0xe59d, 0x2014, 0xe59d\n"
        ".hword 0x1024, 0xe590, 0x0002, 0xe080\n"
        ".hword 0x0024, 0xe590, 0x8146, 0xe1a0\n"
        ".hword 0x00ab, 0xe080, 0x0408, 0xe080\n"
        ".hword 0x0145, 0xe080, 0x10ab, 0xe081\n"
        ".hword 0x2018, 0xe59d, 0x20a2, 0xe1a0\n"
        ".hword 0x30e8, 0xe24f, 0x508b, 0xe085\n"
        ".hword 0x50c5, 0xe1a0, 0x5007, 0xe205\n"
        ".hword 0x80c6, 0xe1a0, 0x8001, 0xe208\n"
        ".hword 0x5188, 0xe085, 0xe008, 0xe28f\n"
        ".hword 0x6000, 0xe1a0, 0x8105, 0xe793\n"
        ".hword 0xf003, 0xe088, 0x2018, 0xe59d\n"
        ".hword 0x20a2, 0xe1a0, 0x0080, 0xe286\n"
        ".hword 0x1402, 0xe041, 0x1080, 0xe281\n"
        ".hword 0x3f4a, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8105, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x987f, 0xe8bd, 0x0808, 0x0808\n"
        ".hword 0x0808, 0x0808, 0x0202, 0x0202\n"
        ".hword 0x0303, 0x0606, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0707, 0x0405\n"
        ".hword 0x0909, 0x0909, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0034, 0x0000\n"
        ".hword 0x005c, 0x0000, 0x0074, 0x0000\n"
        ".hword 0x008c, 0x0000, 0x00a4, 0x0000\n"
        ".hword 0x00bc, 0x0000, 0x1740, 0x0000\n"
        ".hword 0x1804, 0x0000, 0x00d4, 0x0000\n"
        ".hword 0x00f0, 0x0000, 0x0301, 0x0504\n"
        ".hword 0x0606, 0x0505, 0x0403, 0x0000\n"
        ".hword 0xe004, 0xe52d, 0x5004, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xe00c, 0xe28f\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xffa5, 0xeaff\n"
        ".hword 0x0620, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x5004, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xff97, 0xebff\n"
        ".hword 0x061a, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x5008, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xff91, 0xebff\n"
        ".hword 0x0614, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x500c, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xff8b, 0xebff\n"
        ".hword 0x060e, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x5010, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xff85, 0xebff\n"
        ".hword 0x0608, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x5014, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xff7f, 0xebff\n"
        ".hword 0x0602, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x0204, 0xeb00\n"
        ".hword 0xbb02, 0xe28b, 0x0202, 0xeb00\n"
        ".hword 0xbb02, 0xe24b, 0x05fb, 0xeb00\n"
        ".hword 0xf004, 0xe49d, 0xe004, 0xe52d\n"
        ".hword 0x009e, 0xeb00, 0xb008, 0xe28b\n"
        ".hword 0x009c, 0xeb00, 0xb008, 0xe24b\n"
        ".hword 0x05f4, 0xeb00, 0xf004, 0xe49d\n"
    );
};

// DECOMP_FUNC(0x00179090, 576)
extern "C" __attribute__((naked)) void func_00179090() {
    asm volatile(
        ".arm\n"
        ".hword 0x5870, 0xe92d, 0x07f8, 0xeb00\n"
        ".hword 0x5006, 0xe1a0, 0x07f6, 0xeb00\n"
        ".hword 0x9fef, 0xe280, 0x0180, 0xe899\n"
        ".hword 0x5007, 0xe085, 0x6008, 0xe086\n"
        ".hword 0x0060, 0xe884, 0x708b, 0xe085\n"
        ".hword 0x7007, 0xe207, 0x8001, 0xe206\n"
        ".hword 0x7188, 0xe087, 0x000f, 0xe92d\n"
        ".hword 0x2014, 0xe59d, 0x100c, 0xe590\n"
        ".hword 0x0002, 0xe080, 0x000c, 0xe590\n"
        ".hword 0x80c6, 0xe1a0, 0x000b, 0xe080\n"
        ".hword 0x0488, 0xe080, 0x00c5, 0xe080\n"
        ".hword 0x100b, 0xe081, 0x2018, 0xe59d\n"
        ".hword 0x30e8, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8107, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x0000, 0xe59d, 0x2014, 0xe59d\n"
        ".hword 0x1024, 0xe590, 0x0002, 0xe080\n"
        ".hword 0x0024, 0xe590, 0x8146, 0xe1a0\n"
        ".hword 0x00ab, 0xe080, 0x0488, 0xe080\n"
        ".hword 0x0145, 0xe080, 0x10ab, 0xe081\n"
        ".hword 0x2018, 0xe59d, 0x20a2, 0xe1a0\n"
        ".hword 0x30e8, 0xe24f, 0x508b, 0xe085\n"
        ".hword 0x50c5, 0xe1a0, 0x5007, 0xe205\n"
        ".hword 0x80c6, 0xe1a0, 0x8001, 0xe208\n"
        ".hword 0x5188, 0xe085, 0xe008, 0xe28f\n"
        ".hword 0x6000, 0xe1a0, 0x8105, 0xe793\n"
        ".hword 0xf003, 0xe088, 0x2018, 0xe59d\n"
        ".hword 0x20a2, 0xe1a0, 0x0c01, 0xe286\n"
        ".hword 0x1482, 0xe041, 0x1c01, 0xe281\n"
        ".hword 0x3f4a, 0xe24f, 0xe004, 0xe28f\n"
        ".hword 0x8105, 0xe793, 0xf003, 0xe088\n"
        ".hword 0x987f, 0xe8bd, 0x0808, 0x0808\n"
        ".hword 0x0808, 0x0808, 0x0202, 0x0202\n"
        ".hword 0x0303, 0x0606, 0x0101, 0x0101\n"
        ".hword 0x0101, 0x0101, 0x0707, 0x0405\n"
        ".hword 0x0909, 0x0909, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x0000, 0x0034, 0x0000\n"
        ".hword 0x005c, 0x0000, 0x0074, 0x0000\n"
        ".hword 0x008c, 0x0000, 0x00a4, 0x0000\n"
        ".hword 0x00bc, 0x0000, 0x1740, 0x0000\n"
        ".hword 0x1804, 0x0000, 0x00d4, 0x0000\n"
        ".hword 0x00f0, 0x0000, 0x0301, 0x0504\n"
        ".hword 0x0606, 0x0505, 0x0403, 0x0000\n"
        ".hword 0xe004, 0xe52d, 0x5004, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xe00c, 0xe28f\n"
        ".hword 0x5870, 0xe92d, 0x9fef, 0xe280\n"
        ".hword 0x0060, 0xe899, 0xffa5, 0xeaff\n"
        ".hword 0x0620, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x5004, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xff97, 0xebff\n"
        ".hword 0x061a, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x5008, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xff91, 0xebff\n"
        ".hword 0x0614, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x500c, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xff8b, 0xebff\n"
        ".hword 0x060e, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x5010, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xff85, 0xebff\n"
        ".hword 0x0608, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x5014, 0xe3a0\n"
        ".hword 0x6010, 0xe3a0, 0xff7f, 0xebff\n"
        ".hword 0x0602, 0xeb00, 0xf004, 0xe49d\n"
        ".hword 0xe004, 0xe52d, 0x0204, 0xeb00\n"
        ".hword 0xba01, 0xe28b, 0x0202, 0xeb00\n"
        ".hword 0xba01, 0xe24b, 0x05fb, 0xeb00\n"
        ".hword 0xf004, 0xe49d, 0xe004, 0xe52d\n"
        ".hword 0x009e, 0xeb00, 0xb008, 0xe28b\n"
        ".hword 0x009c, 0xeb00, 0xb008, 0xe24b\n"
        ".hword 0x05f4, 0xeb00, 0xf004, 0xe49d\n"
    );
};

// DECOMP_FUNC(0x0021813c, 584)
extern "C" u32 __h18_lift_0021813c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0021813c");
extern "C" u32 __h18_lift_0021813c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r4 = r0;
    r9 = 0x0u;
    r6 = _cfg_rd32((sp + 0x30u));
    r0 = r1;
    r10 = r2;
    r5 = r3;
    r3 = r6;
    r2 = (sp) + (0xcu);
    r1 = (sp) + (0x8u);
    _cfg_wr32((sp + 0x8u), r9);
    _cfg_wr32((sp + 0xcu), r9);
    r0 = __h18_call_00224bf4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002182f4; }
    r8 = (r4) + (0x3000u);
    r7 = 0x0u;
    r1 = _cfg_rd32((r8 + 0x48u));
    r0 = r7;
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002181a8; }
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r7 = r0;
    r0 = (r4) + (0xacu);
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
L_002181a8:;
    r6 = (r5) + (r0);
    r0 = 0x35u;
    r3 = (r10) + (r7);
    _cfg_wr32((sp + 0x4u), r0);
    r7 = r3;
    r2 = 0xdeu;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((r8 + 0x48u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002182ac; }
    r0 = (r4) + (0xacu);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop */
    /* nop */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r8 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r4 = _cfg_rd32(r8);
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
    if (Z) { goto L_0021823c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r9);
L_0021823c:;
    r0 = 0x36u;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r7;
    r2 = 0xdeu;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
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
    if (Z) { goto L_002182a4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r9);
L_002182a4:;
    s[0] = 0x3f800000u;
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_002182ac:;
    r0 = 0x37u;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = _cfg_rd32((sp + 0xcu));
    r3 = r10;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x38u;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = _cfg_rd32((sp + 0x8u));
    r3 = r7;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r6);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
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
L_002182f4:;
    r0 = 0x2cu;
    _cfg_wr32((sp + 0x4u), r0);
    r3 = r10;
    r2 = 0xddu;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x2du;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = _cfg_rd32((sp + 0xcu));
    r3 = r10;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = 0x2eu;
    _cfg_wr32((sp + 0x4u), r0);
    r2 = _cfg_rd32((sp + 0x8u));
    r3 = r10;
    r1 = 0x15u;
    r0 = 0x2u;
    _cfg_wr32(sp, r5);
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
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
};

// DECOMP_FUNC(0x0012ea84, 600)
extern "C" u32 __h18_lift_0012ea84(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("func_0012ea84");
extern "C" u32 __h18_lift_0012ea84(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    sp = (sp) - (0x8u);
    r8 = r2;
    r2 = (sp) + (0x20u);
    r12 = _cfg_rd32(r0);
    r4 = r0;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r7 = r1;
    r2 = _cfg_rd32((r0 + 0x4u));
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (0x29cu);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r1 + 0xb4u));
    r5 = (r0) & (0xffu); _cfg_logic_f(r5, N, Z);
    if (!Z) { (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V); }
    if (!Z) { goto L_0012eaf0; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r2) + (r0);
    r0 = (r0) - (0x1u);
    r1 = (r1) - (0x1u);
    r0 = (r1) & ~(r0);
    r0 = (r0) + (0x10u);
    _cfg_wr32(r4, r0);
L_0012eaf0:;
    r0 = _cfg_rd32((r7 + 0xb8u));
    r6 = (r0) & (0xffu); _cfg_logic_f(r6, N, Z);
    if (!Z) { (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V); }
    if (!Z) { goto L_0012eb24; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r4);
    r1 = (r1) + (r0);
    r0 = (r0) - (0x1u);
    r1 = (r1) - (0x1u);
    r0 = (r1) & ~(r0);
    r0 = (r0) + (0x20u);
    _cfg_wr32(r4, r0);
L_0012eb24:;
    r2 = r8;
    r1 = r7;
    r0 = r4;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = __h18_call_002b4454(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r1 = (r1) + (r0);
    r0 = (r0) - (0x1u);
    r1 = (r1) - (0x1u);
    r0 = (r1) & ~(r0);
    r0 = (r0) + (0xc8u);
    _cfg_wr32(r4, r0);
    if (Z) { goto L_0012eb74; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_0012eb90; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0012ebcc; }
    goto L_0012ebb0;
L_0012eb74:;
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (r1);
    r1 = (r1) - (0x1u);
    r0 = (r0) - (0x1u);
    r0 = (r0) & ~(r1);
    r0 = (r0) + (0x18u);
    goto L_0012eba8;
L_0012eb90:;
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (r1);
    r1 = (r1) - (0x1u);
    r0 = (r0) - (0x1u);
    r0 = (r0) & ~(r1);
    r0 = (r0) + (0x20u);
L_0012eba8:;
    _cfg_wr32(r4, r0);
    goto L_0012ebcc;
L_0012ebb0:;
    r1 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + (r1);
    r1 = (r1) - (0x1u);
    r0 = (r0) - (0x1u);
    r0 = (r0) & ~(r1);
    r0 = (r0) + (0x14u);
    _cfg_wr32(r4, r0);
L_0012ebcc:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0012ebe8; }
    (void)_cfg_sub_f(r6, 0x1u, N, Z, C, V);
    if (Z) { goto L_0012ec08; }
    (void)_cfg_sub_f(r6, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0012ec4c; }
    goto L_0012ec2c;
L_0012ebe8:;
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r1) + (r0);
    r0 = (r0) - (0x1u);
    r1 = (r1) - (0x1u);
    r0 = (r1) & ~(r0);
    r0 = (r0) + (0x14u);
    goto L_0012ec24;
L_0012ec08:;
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r1) + (r0);
    r0 = (r0) - (0x1u);
    r1 = (r1) - (0x1u);
    r0 = (r1) & ~(r0);
    r0 = (r0) + (0x1cu);
L_0012ec24:;
    _cfg_wr32(r4, r0);
    goto L_0012ec4c;
L_0012ec2c:;
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = (r1) + (r0);
    r0 = (r0) - (0x1u);
    r1 = (r1) - (0x1u);
    r0 = (r1) & ~(r0);
    r0 = (r0) + (0x1cu);
    _cfg_wr32(r4, r0);
L_0012ec4c:;
    r0 = (r8 << 16u);
    r0 = _cfg_asr32(r0, 24u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r7 + 0x28u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z || (N != V)) { goto L_0012ecd4; }
    r1 = 0x0u;
    r0 = (r0) & ~(0xffu);
    r2 = (r0) | (r1);
    { u32 _a = (r7 + 0x2cu); u32 _wb = (r7 + 0x2cu); r0 = _cfg_rd32(_a); r7 = _wb; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r7); }
    if (Z) { r0 = r1; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r1 = 0x0u; }
    if (Z) { goto L_0012ec98; }
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r3 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r3) + (r0); }
L_0012ec98:;
    r2 = (r2) & ~(0xffu);
    r3 = (r2) | (0x1u);
    r2 = _cfg_rd32((r4 + 0x4u));
    r12 = _cfg_rd32(r4);
    r0 = r4;
    r12 = (r12) + (r2);
    r2 = (r2) - (0x1u);
    r12 = (r12) - (0x1u);
    r2 = (r12) & ~(r2);
    r2 = (r2) + (0x68u);
    _cfg_wr32(r4, r2);
    sp = (sp) + (0x8u);
    r2 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r3)));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002b43b0(r0, r1, r2, r3);
L_0012ecd4:;
    sp = (sp) + (0x8u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x002bbdac, 616)
extern "C" u32 __h18_lift_002bbdac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_002bbdac");
extern "C" u32 __h18_lift_002bbdac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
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
    sp = (sp) - (0x24u);
    r4 = r0;
    r6 = (r0) + (0x1000u);
    r0 = (r0) + (0x400u);
    r7 = r2;
    r5 = (r4) + (0x1000u);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x5b4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r5 = (r5) + (0x18cu);
    _cfg_wr32((sp + 0x4u), r0);
    r2 = _cfg_rd32((r4 + 0x5b8u));
    _cfg_wr32((sp + 0x8u), r2);
    r12 = _cfg_rd32((r4 + 0x5bcu));
    _cfg_wr32((sp + 0xcu), r12);
    r8 = _cfg_rd32((r4 + 0x5c0u));
    _cfg_wr32((sp + 0x10u), r8);
    r9 = _cfg_rd32((r4 + 0x5c4u));
    _cfg_wr32((sp + 0x14u), r9);
    r10 = _cfg_rd32((r4 + 0x5c8u));
    _cfg_wr32((sp + 0x18u), r10);
    r11 = _cfg_rd32((r4 + 0x5ccu));
    _cfg_wr32((sp + 0x1cu), r11);
    lr = _cfg_rd32((r4 + 0x5d0u));
    _cfg_wr32((r6 + 0x18cu), r0);
    r0 = (r6) + (0x190u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r0 = (r6) + (0x198u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r10);
    _cfg_wr32(_b + 12u, r11);
    _cfg_wr32(_b + 16u, lr);
    }
    r0 = (r4) + (0x400u);
    r8 = (r4) + (0x400u);
    r0 = (r0) + (0x1d4u);
    r8 = (r8) + (0x1e4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r8;
    r8 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    r10 = _cfg_rd32(_b + 8u);
    r11 = _cfg_rd32(_b + 12u);
    }
    _cfg_wr32((r6 + 0x1acu), r0);
    _cfg_wr32((r6 + 0x1b0u), r2);
    _cfg_wr32((r6 + 0x1b4u), r3);
    _cfg_wr32((r6 + 0x1b8u), r12);
    _cfg_wr32((r6 + 0x1bcu), r8);
    _cfg_wr32((r6 + 0x1c0u), r9);
    _cfg_wr32((r6 + 0x1c4u), r10);
    _cfg_wr32((r6 + 0x1c8u), r11);
    if (Z) { goto L_002bbeac; }
    { u32 _b = r1;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r8 = _cfg_rd32(_b + 12u);
    r9 = _cfg_rd32(_b + 16u);
    r10 = _cfg_rd32(_b + 20u);
    r11 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    lr = (r6) + (0x14cu);
    { u32 _b = lr;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r8);
    _cfg_wr32(_b + 16u, r9);
    _cfg_wr32(_b + 20u, r10);
    _cfg_wr32(_b + 24u, r11);
    _cfg_wr32(_b + 28u, r12);
    }
    r0 = (r1) + (0x20u);
    r8 = (r1) + (0x30u);
    r11 = (r6) + (0x16cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    r1 = _cfg_rd32((r1 + 0x3cu));
    { u32 _b = r8;
    r8 = _cfg_rd32(_b + 0u);
    r9 = _cfg_rd32(_b + 4u);
    r10 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r6 + 0x188u), r1);
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r3 = (r6) + (0x17cu);
    r2 = (r4) + (0x1000u);
    r0 = r5;
    r2 = (r2) + (0x14cu);
    r1 = r0;
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r10);
    }
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    goto L_002bbef8;
L_002bbeac:;
    s[0] = _cfg_rd32((sp + 0x4u));
    r1 = (r6) + (0x16cu);
    _cfg_wr32((r6 + 0x14cu), s[0]);
    s[0] = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((r6 + 0x150u), s[0]);
    s[0] = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((r6 + 0x154u), s[0]);
    s[0] = _cfg_rd32((sp + 0x10u));
    _cfg_wr32((r6 + 0x158u), s[0]);
    s[0] = _cfg_rd32((sp + 0x14u));
    _cfg_wr32((r6 + 0x15cu), s[0]);
    s[0] = _cfg_rd32((sp + 0x18u));
    _cfg_wr32((r6 + 0x160u), s[0]);
    s[0] = _cfg_rd32((sp + 0x1cu));
    _cfg_wr32((r6 + 0x164u), s[0]);
    _cfg_wr32((r6 + 0x168u), lr);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r1 = (r6) + (0x17cu);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r9);
    _cfg_wr32(_b + 8u, r10);
    _cfg_wr32(_b + 12u, r11);
    }
L_002bbef8:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bbf50; }
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r8 = _cfg_rd32(_b + 16u);
    r9 = _cfg_rd32(_b + 20u);
    r10 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r11 = (r6) + (0x10cu);
    { u32 _b = r11;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r8);
    _cfg_wr32(_b + 20u, r9);
    _cfg_wr32(_b + 24u, r10);
    _cfg_wr32(_b + 28u, r12);
    }
    r0 = (r7) + (0x20u);
    r10 = (r6) + (0x12cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r12 = _cfg_rd32(_b + 16u);
    }
    { u32 _a = (r7 + 0x34u); r8 = _cfg_rd32(_a); r9 = _cfg_rd32(_a + 4u); }
    r7 = _cfg_rd32((r7 + 0x3cu));
    _cfg_wr32((r6 + 0x148u), r7);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r12);
    }
    r6 = (r6) + (0x140u);
    r2 = (r4) + (0x1000u);
    r2 = (r2) + (0x10cu);
    r0 = r5;
    r1 = r5;
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r8);
    _cfg_wr32(_b + 4u, r9);
    }
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_002bbf78;
L_002bbf50:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x1b4u);
    r10 = (r6) + (0x10cu);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r7 = _cfg_rd32(_b + 16u);
    r8 = _cfg_rd32(_b + 20u);
    r9 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r6 = (r6) + (0x12cu);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r7);
    _cfg_wr32(_b + 20u, r8);
    _cfg_wr32(_b + 24u, r9);
    _cfg_wr32(_b + 28u, r12);
    }
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x1d4u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r7 = _cfg_rd32(_b + 16u);
    r8 = _cfg_rd32(_b + 20u);
    r9 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r7);
    _cfg_wr32(_b + 20u, r8);
    _cfg_wr32(_b + 24u, r9);
    _cfg_wr32(_b + 28u, r12);
    }
L_002bbf78:;
    r0 = _cfg_rd32((sp + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002bbfd0; }
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r6 = _cfg_rd32(_b + 12u);
    r7 = _cfg_rd32(_b + 16u);
    r8 = _cfg_rd32(_b + 20u);
    r9 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r10 = (r4) + (0x530u);
    { u32 _b = r10;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r6);
    _cfg_wr32(_b + 16u, r7);
    _cfg_wr32(_b + 20u, r8);
    _cfg_wr32(_b + 24u, r9);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = (r0) + (0x20u);
    r6 = (r0) + (0x30u);
    r9 = (r4) + (0x550u);
    r0 = _cfg_rd32((r0 + 0x3cu));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r6;
    r6 = _cfg_rd32(_b + 0u);
    r7 = _cfg_rd32(_b + 4u);
    r8 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r4 + 0x56cu), r0);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    r1 = (r4) + (0x560u);
    r2 = (r4) + (0x530u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r8);
    }
    sp = (sp) + (0x34u);
    r0 = r5;
    r1 = r5;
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
    return __h18_call_002b71f8(r0, r1, r2, r3);
L_002bbfd0:;
    r0 = _cfg_rd32(sp);
    r9 = (r4) + (0x530u);
    r1 = (r0) + (0x1b4u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r5 = _cfg_rd32(_b + 12u);
    r6 = _cfg_rd32(_b + 16u);
    r7 = _cfg_rd32(_b + 20u);
    r8 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r5);
    _cfg_wr32(_b + 16u, r6);
    _cfg_wr32(_b + 20u, r7);
    _cfg_wr32(_b + 24u, r8);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = (r0) + (0x1d4u);
    r5 = (r0) + (0x1e4u);
    r0 = _cfg_rd32((r0 + 0x1f0u));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r5;
    r5 = _cfg_rd32(_b + 0u);
    r6 = _cfg_rd32(_b + 4u);
    r7 = _cfg_rd32(_b + 8u);
    }
    _cfg_wr32((r4 + 0x56cu), r0);
    r0 = (r4) + (0x550u);
    r4 = (r4) + (0x560u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r5);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r7);
    }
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
};

// DECOMP_FUNC(0x0014154c, 620)
extern "C" u32 __h18_lift_0014154c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014154c");
extern "C" u32 __h18_lift_0014154c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r3 = (((r1 >> 24u)) >= 32u ? 0u : ((r3) >> (((r1 >> 24u)) & 31u)));
    r4 = (~(0x0u));
    (void)_cfg_sub_f(r3, 0x7u, N, Z, C, V);
    r2 = r4;
    if (!C) { switch (r3) { case 0u: goto L_0014177c; case 1u: goto L_00141584; case 2u: goto L_00141680; case 3u: goto L_001415d8; case 4u: goto L_00141728; case 5u: goto L_0014162c; case 6u: goto L_001416d4; default: break; } }
    goto L_0014177c;
L_00141584:;
    r3 = 0x1u;
    (void)_cfg_sub_f(r3, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_0014177c; }
    r3 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_0014177c; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0014177c; }
    r2 = 0x0u;
    r1 = sp;
    r0 = (r0) + (0x14u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00141784; }
    goto L_00141778;
L_001415d8:;
    r3 = 0x3u;
    (void)_cfg_sub_f(r3, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_0014177c; }
    r3 = _cfg_rd32((r0 + 0x14u));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_0014177c; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0014177c; }
    r2 = 0x0u;
    r1 = sp;
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00141784; }
    goto L_00141778;
L_0014162c:;
    r3 = 0x5u;
    (void)_cfg_sub_f(r3, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_0014177c; }
    r3 = _cfg_rd32((r0 + 0x1cu));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_0014177c; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0014177c; }
    r2 = 0x0u;
    r1 = sp;
    r0 = (r0) + (0x8u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00141784; }
    goto L_00141778;
L_00141680:;
    r3 = 0x2u;
    (void)_cfg_sub_f(r3, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_0014177c; }
    r3 = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_0014177c; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0014177c; }
    r2 = 0x0u;
    r1 = sp;
    r0 = (r0) + (0x18u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00141784; }
    goto L_00141778;
L_001416d4:;
    r3 = 0x6u;
    (void)_cfg_sub_f(r3, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_0014177c; }
    r3 = _cfg_rd32((r0 + 0x24u));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_0014177c; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0014177c; }
    r2 = 0x0u;
    r1 = sp;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00141784; }
    goto L_00141778;
L_00141728:;
    r3 = 0x4u;
    (void)_cfg_sub_f(r3, (r1 >> 24u), N, Z, C, V);
    if (!Z) { goto L_0014177c; }
    r3 = _cfg_rd32((r0 + 0x2cu));
    r1 = (r1) & ~(0xff000000u);
    r0 = (r0) + (r3);
    r3 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r3, r1, N, Z, C, V);
    if (!C || Z) { goto L_0014177c; }
    r1 = (r0) + ((r1 << 3u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = _cfg_add_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_0014177c; }
    r2 = 0x0u;
    r1 = sp;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002a6d94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00141784; }
L_00141778:;
    r2 = _cfg_rd32(sp);
L_0014177c:;
    r0 = r2;
    r3 = _cfg_rd32(sp + 0u);
    r4 = _cfg_rd32(sp + 4u);
    r5 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00141784:;
    r2 = r4;
    goto L_0014177c;
    (void)_cfg_add_f(r1, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_001417b4; }
    r2 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_add_f(r0, r2, N, Z, C, V);
    if (Z) { goto L_001417b4; }
    r1 = (r1) + ((r1 << 1u));
    r1 = (r0) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x8u));
    r0 = (r0) + (r1);
L_001417b4:;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00224e7c, 620)
extern "C" u32 __h18_lift_00224e7c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00224e7c");
extern "C" u32 __h18_lift_00224e7c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x44u);
    r7 = r0;
    r9 = r1;
    r4 = 0x44ea00u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c3ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    if (Z) { goto L_00224ebc; }
    r0 = 0x435e20u;
    s[0] = _cfg_rd32(r0);
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r8 = s[0];
L_00224ebc:;
    r11 = sp;
    r2 = (r7) + (0x8000u);
    r12 = (r7) + (0x8000u);
    r1 = r11;
    r0 = 0x0u;
    r5 = 0x10u;
    r2 = (r2) + (0x330u);
    r12 = (r12) + (0x32cu);
    r3 = (sp) + (0x2u);
    r4 = (sp) + (0x1u);
L_00224ee4:;
    _cfg_wr8(r1, r0);
    r6 = _cfg_rd32(r2);
    r1 = (r1) + (0x4u);
    r2 = (r2) + (0x400u);
    _cfg_wr8(r3, r6);
    r6 = _cfg_rd8(r12);
    r3 = (r3) + (0x4u);
    r12 = (r12) + (0x400u);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (!Z) { r6 = 0x1u; }
    r5 = _cfg_sub_f(r5, 0x1u, N, Z, C, V);
    r0 = (r0) + (0x1u);
    _cfg_wr8(r4, r6);
    r4 = (r4 + 0x4u);
    if (!Z) { goto L_00224ee4; }
    r3 = 0x19d62cu;
    r2 = 0x4u;
    r1 = 0x10u;
    r0 = r11;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b7f0bu)(r0, r1, r2, r3);
    r4 = 0x0u;
L_00224f34:;
    r0 = (r11) + ((r4 << 2u));
    r5 = _cfg_rd8s(r0);
    r6 = (r7) + ((r5 << 10u));
    r0 = (r6) + (0x8300u);
    r1 = _cfg_rd8((r0 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00225020; }
    r0 = _cfg_rd8s((r0 + 0x2du));
    (void)_cfg_sub_f(r0, r9, N, Z, C, V);
    if (!Z) { goto L_00225020; }
    r10 = (r6) + (0x8000u);
    r0 = 0x2710u;
    r1 = _cfg_rd32((r10 + 0x344u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00224f84; }
    s[0] = r8;
    r0 = (r6) + (0x8000u);
    r0 = (r0) + (0x17cu);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00224f84:;
    r0 = _cfg_rd32((r10 + 0x344u));
    (void)_cfg_sub_f(r0, 0x3e8u, N, Z, C, V);
    if (N != V) { goto L_00224fa4; }
    s[0] = r8;
    r0 = (r6) + (0x8000u);
    r0 = (r0) + (0xf0u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00224fa4:;
    r0 = _cfg_rd32((r10 + 0x344u));
    (void)_cfg_sub_f(r0, 0x64u, N, Z, C, V);
    if (N != V) { goto L_00224fc4; }
    s[0] = r8;
    r0 = (r6) + (0x8000u);
    r0 = (r0) + (0x64u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00224fc4:;
    r0 = _cfg_rd32((r10 + 0x344u));
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (N != V) { goto L_00224fe4; }
    s[0] = r8;
    r0 = (r6) + (0x7c00u);
    r0 = (r0) + (0x3d8u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00224fe4:;
    s[0] = r8;
    r0 = (r6) + (0x7c00u);
    r0 = (r0) + (0x34cu);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    s[0] = r8;
    r0 = (r6) + (0x8000u);
    r0 = (r0) + (0x208u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
    s[0] = r8;
    r0 = (r6) + (0x8000u);
    r0 = (r0) + (0x294u);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00225020:;
    r0 = (r5) + ((r5 << 2u));
    r0 = (r7) + ((r0 << 5u));
    r1 = (r0) + (0xbf00u);
    r2 = _cfg_rd8((r1 + 0xe4u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00225058; }
    r1 = _cfg_rd8s((r1 + 0xe5u));
    (void)_cfg_sub_f(r1, r9, N, Z, C, V);
    if (!Z) { goto L_00225058; }
    s[0] = r8;
    r0 = (r0) + (0xbc00u);
    r0 = (r0) + (0x34cu);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r0 = __h18_call_002b9708(r0, r1, r2, r3);
L_00225058:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x10u, N, Z, C, V);
    if (N != V) { goto L_00224f34; }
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
};

// DECOMP_FUNC(0x00251100, 700)
extern "C" u32 __h18_lift_00251100(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00251100");
extern "C" u32 __h18_lift_00251100(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r11 = r0;
    r0 = __h18_call_002b6700(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    r9 = 0x1u;
    if (Z) { goto L_002513b8; }
    r0 = _cfg_rd8((r5 + 0x6u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V); }
    if (Z) { goto L_00251140; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (Z) { goto L_00251168; }
    r0 = __h18_call_002b6e78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00251180; }
    goto L_00251194;
L_00251140:;
    /* nop/hint */
    r0 = __h18_call_002b6e78(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0025135c; }
    r0 = __h18_call_00287a68(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002513b4; }
    goto L_0025135c;
L_00251168:;
    /* nop/hint */
    r0 = __h18_call_0027dbfc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002513b4; }
    goto L_0025135c;
L_00251180:;
    /* nop/hint */
    r0 = __h18_call_00287a68(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0025135c; }
L_00251194:;
    r0 = 0x16cu;
    r0 = _cfg_rd16((r0 + r5));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!Z) { r10 = 0x0u; }
    if (Z) { goto L_002511e0; }
L_002511a8:;
    r8 = (r5) + ((r10 << 3u));
    r4 = (r8) + (0x100u);
    r0 = _cfg_rd16((r4 + 0x6cu));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_002513a0; case 1u: goto L_00251288; case 2u: goto L_002512a0; case 3u: goto L_002512e4; case 4u: goto L_002513a0; case 5u: goto L_002513a0; case 6u: goto L_00251300; case 7u: goto L_00251364; default: break; } }
    goto L_002513a0;
L_002511e0:;
    /* nop/hint */
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    r10 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r8 = (r0) + (0x9000u);
    r9 = 0x0u;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r8 = (r8) + (0xf0u);
    r7 = r9;
    if (Z || (N != V)) { goto L_002513b4; }
L_0025120c:;
    r0 = _cfg_rd8s((r8 + r7));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00251278; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r11 = r0;
    r6 = 0x1u;
    r4 = 0x0u;
L_00251228:;
    r0 = (r5) + ((r4 << 3u));
    r0 = (r0) + (0x100u);
    r1 = _cfg_rd16((r0 + 0x6cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025125c; }
    (void)_cfg_sub_f(r1, 0x5u, N, Z, C, V);
    if (!Z) { goto L_0025125c; }
    r1 = _cfg_rd16((r0 + 0x6eu));
    r0 = r11;
    r0 = __h18_call_003bcb94(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00251278; }
L_0025125c:;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_00251278; }
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_00251228; }
    r9 = 0x1u;
    goto L_002513b4;
L_00251278:;
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r7, r10, N, Z, C, V);
    if (N != V) { goto L_0025120c; }
    goto L_002513b4;
L_00251288:;
    r0 = _cfg_rd16((r4 + 0x6eu));
    r0 = __h18_call_0028fde4(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0x170u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { goto L_0025135c; }
    goto L_002513a0;
L_002512a0:;
    r0 = _cfg_rd8((r5 + 0x6u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002512c4; }
    r0 = _cfg_rd16((r4 + 0x6eu));
    r0 = __h18_call_0029bf90(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (N != V) { goto L_0025135c; }
    goto L_002513a0;
L_002512c4:;
    r0 = r11;
    r0 = __h18_call_00348dd4(r0, r1, r2, r3);
    r0 = (r0) + ((r10 << 1u));
    r1 = _cfg_rd32((r8 + 0x170u));
    r0 = _cfg_rd16((r0 + 0x2u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (C && !Z) { goto L_0025135c; }
    goto L_002513a0;
L_002512e4:;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r0 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r8 + 0x170u));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C) { goto L_0025135c; }
    goto L_002513a0;
L_00251300:;
    /* nop/hint */
    r0 = __h18_call_002a8a1c(r0, r1, r2, r3);
    r7 = r0;
    /* nop/hint */
    r0 = __h18_call_002a8a08(r0, r1, r2, r3);
    r6 = (r0) + (0x9000u);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r6 = (r6) + (0xf0u);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_0025135c; }
L_00251328:;
    r0 = _cfg_rd8s((r6 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00251350; }
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r0 = (r0) + (0x4cu);
    /* nop/hint */
    r0 = __h18_call_002215a0(r0, r1, r2, r3);
    r1 = _cfg_rd32((r8 + 0x170u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!C || Z) { goto L_002513a0; }
L_00251350:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r7, N, Z, C, V);
    if (N != V) { goto L_00251328; }
L_0025135c:;
    r9 = 0x0u;
    goto L_002513b4;
L_00251364:;
    r0 = _cfg_rd16((r4 + 0x6eu));
    r0 = __h18_call_002ae650(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0025135c; }
    r0 = _cfg_rd16((r4 + 0x6eu));
    r0 = __h18_call_0025b920(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0025135c; }
    r0 = _cfg_rd16((r4 + 0x6eu));
    r0 = __h18_call_0028fde4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0025135c; }
L_002513a0:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_002513b4; }
    r10 = (r10) + (0x1u);
    (void)_cfg_sub_f(r10, 0x6u, N, Z, C, V);
    if (N != V) { goto L_002511a8; }
L_002513b4:;
    r0 = r9;
L_002513b8:;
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
};

// DECOMP_FUNC(0x00227968, 736)
extern "C" u32 __h18_lift_00227968(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00227968");
extern "C" u32 __h18_lift_00227968(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r9 = r2;
    r4 = r3;
    r1 = _cfg_rd8((r2 + 0x23u));
    r0 = _cfg_rd32((sp + 0x48u));
    r6 = _cfg_rd32((sp + 0x40u));
    (void)_cfg_sub_f(r1, 0xbu, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_002279c0; case 1u: goto L_002279c0; case 2u: goto L_002279cc; case 3u: goto L_00227ac4; case 4u: goto L_00227ac4; case 5u: goto L_00227ac4; case 6u: goto L_00227ac4; case 7u: goto L_00227ac4; case 8u: goto L_00227ac4; case 9u: goto L_00227ac4; case 10u: goto L_00227ac4; default: break; } }
    goto L_002279d4;
L_002279c0:;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00227ac4; }
    goto L_002279d4;
L_002279cc:;
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00227ac4; }
L_002279d4:;
    r0 = _cfg_rd32((r9 + 0x28u));
    r10 = 0x0u;
    r0 = (((r0 << 23u)) >= 32u ? 0u : ((r0) << (((r0 << 23u)) & 31u)));
    r0 = (((r0 >> 28u)) >= 32u ? 0u : ((r0) >> (((r0 >> 28u)) & 31u)));
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00227a18; case 1u: goto L_00227a14; case 2u: goto L_00227ac4; case 3u: goto L_00227ac4; case 4u: goto L_00227ac4; case 5u: goto L_00227a18; case 6u: goto L_00227a14; case 7u: goto L_00227ac4; case 8u: goto L_00227ac4; default: break; } }
    goto L_00227a18;
L_00227a14:;
    r10 = 0x1u;
L_00227a18:;
    r0 = 0x0u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r5 = r0;
    if (C && !Z) { r11 = 0x1u; }
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr8((sp + 0x14u), r0);
    if (!C || Z) { goto L_00227b48; }
L_00227a34:;
    r0 = _cfg_rd32((r4 + (r5 << 2u)));
    r8 = 0x0u;
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x400u), N, Z);
    if (Z) { goto L_00227b3c; }
    r0 = _cfg_rd16((r0 + 0xceu));
    r0 = __h18_call_0029ec6c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00227b3c; }
    r3 = _cfg_rd32((r7 + 0x28u));
    r0 = 0x2u;
    r1 = (sp) + (0x14u);
    r3 = (r3) + (0x100u);
    r2 = 0x0u;
    _cfg_wr16((r3 + 0x4cu), r0);
    r3 = _cfg_rd32((r7 + 0x28u));
    r0 = _cfg_rd16((r9 + 0x20u));
    r3 = (r3) + (0x100u);
    _cfg_wr16((r3 + 0x4eu), r0);
    r0 = _cfg_rd32((r4 + (r5 << 2u)));
    r0 = _cfg_rd16s((r0 + 0x8u));
    _cfg_wr32((sp + 0xcu), r1);
    r1 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r11);
    }
    r2 = 0x2u;
    r0 = _cfg_rd32((r7 + 0x24u));
    r3 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd16((r9 + 0x20u));
    r0 = __h18_call_002283b4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { r8 = 0x1u; }
    _cfg_logic_f((r8) & (r10), N, Z);
    if (Z) { goto L_00227ad0; }
L_00227ac4:;
    r0 = 0x0u;
L_00227ac8:;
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
L_00227ad0:;
    r0 = (r8) & ~(r10); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_00227b3c; }
    r0 = _cfg_rd32((r4 + (r5 << 2u)));
    r2 = 0x0u;
    r1 = r2;
    r0 = _cfg_rd16s((r0 + 0x8u));
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r11);
    }
    r0 = _cfg_rd32((r7 + 0x24u));
    r3 = _cfg_rd16s((r0 + 0x62u));
    r0 = _cfg_rd16((r9 + 0x20u));
    r0 = __h18_call_00228b30(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x44u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00227b10; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_00227b3c; }
L_00227b10:;
    r0 = _cfg_rd8((r9 + 0x2fu));
    r0 = __h18_call_003be874(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + (r5 << 2u)));
    r1 = (r1) + (0x100u);
    r1 = _cfg_rd16((r1 + 0xc6u));
    _cfg_logic_f((r0) & (r1), N, Z);
    if (!Z) { goto L_00227b3c; }
    r0 = 0x1u;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0x10u), r0);
    if (Z) { goto L_00227c0c; }
L_00227b3c:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (!C) { goto L_00227a34; }
L_00227b48:;
    r0 = _cfg_rd32((sp + 0x10u));
    r0 = (r0) & (r10); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00227ac8; }
    r1 = _cfg_rd32((r7 + 0x28u));
    r0 = 0x2u;
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    r1 = (r1) + (0x100u);
    _cfg_wr16((r1 + 0x4cu), r0);
    r0 = _cfg_rd32((r7 + 0x28u));
    r1 = _cfg_rd16((r9 + 0x20u));
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4eu), r1);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00227bb8; }
    r0 = (r6) & (0x1u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (!Z && (N == V)) { r12 = 0x1u; }
    if (!Z && (N == V)) { r2 = (r7) + (0x38u); }
    if (Z || (N != V)) { goto L_00227bb8; }
L_00227b98:;
    r3 = _cfg_rd32((r4 + (r1 << 2u)));
    r1 = (r1) + (0x1u);
    r5 = _cfg_rd32(r3);
    _cfg_logic_f((r5) & (0x400u), N, Z);
    if (!Z) { r3 = _cfg_rd16s((r3 + 0x6eu)); }
    if (!Z) { _cfg_wr8((r3 + r2), r12); }
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00227b98; }
L_00227bb8:;
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!C) { r2 = 0x1u; }
    if (!C) { r3 = (r7) + (0x38u); }
    if (C) { goto L_00227c00; }
L_00227bc8:;
    r1 = _cfg_rd32((r4 + (r0 << 2u)));
    r12 = _cfg_rd32(r1);
    _cfg_logic_f((r12) & (0x400u), N, Z);
    if (!Z) { r1 = _cfg_rd16s((r1 + 0x6eu)); }
    if (!Z) { _cfg_wr8((r1 + r3), r2); }
    r1 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x2u);
    r1 = _cfg_rd32((r1 + 0x4u));
    r12 = _cfg_rd32(r1);
    _cfg_logic_f((r12) & (0x400u), N, Z);
    if (!Z) { r1 = _cfg_rd16s((r1 + 0x6eu)); }
    if (!Z) { _cfg_wr8((r1 + r3), r2); }
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!C) { goto L_00227bc8; }
L_00227c00:;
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
    return r0;
L_00227c0c:;
    r0 = _cfg_rd32((r7 + 0x28u));
    r1 = 0x2u;
    r2 = (r7) + (0x38u);
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4cu), r1);
    r0 = _cfg_rd32((r7 + 0x28u));
    r1 = _cfg_rd16((r9 + 0x20u));
    r0 = (r0) + (0x100u);
    _cfg_wr16((r0 + 0x4eu), r1);
    r0 = _cfg_rd32((r4 + (r5 << 2u)));
    r0 = _cfg_rd16s((r0 + 0x6eu));
    _cfg_wr8((r0 + r2), r11);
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
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00132cc8, 752)
extern "C" u32 __h18_lift_00132cc8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00132cc8");
extern "C" u32 __h18_lift_00132cc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    r5 = r1;
    r6 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00132d40; }
    r0 = __h18_call_002bf85c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_add_f(r5, 0x1u, N, Z, C, V); }
    if (Z) { goto L_00132d40; }
    r0 = (((r5 >> 24u)) >= 32u ? 0u : ((r0) >> (((r5 >> 24u)) & 31u)));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00132d40; case 1u: goto L_00132d20; case 2u: goto L_00132dc4; case 3u: goto L_00132d70; case 4u: goto L_00132d40; case 5u: goto L_00132d84; case 6u: goto L_00132d98; default: break; } }
    goto L_00132d40;
L_00132d20:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = r5;
    r0 = __h18_call_00141940(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00132d48; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00132d5c; }
L_00132d40:;
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00132d48:;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_001417b8(r0, r1, r2, r3);
L_00132d5c:;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00132be0(r0, r1, r2, r3);
L_00132d70:;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    return __h18_call_00132b10(r0, r1, r2, r3);
L_00132d84:;
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
    r2 = (~(0x0u));
    return __h18_call_002aac10(r0, r1, r2, r3);
L_00132d98:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = r5;
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    r2 = _cfg_rd32(r4);
    r1 = r0;
    r0 = r4;
    r2 = _cfg_rd32((r2 + 0x10u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
L_00132dc4:;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    lr = _cfg_rd32(sp + 12u);
    sp += 16u;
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
    sp = (sp) - (0x30u);
    r7 = r0;
    r5 = r2;
    r0 = (~(0x0u));
    r2 = (sp) + (0x4u);
    r9 = 0x0u;
    _cfg_wr32(sp, r0);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r2 = sp;
    r0 = _cfg_rd32((r7 + 0x4u));
    r0 = __h18_call_0014d404(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00132f60; }
    r1 = _cfg_rd32(sp);
    r0 = _cfg_rd32((r7 + 0x4u));
    r0 = __h18_call_00141940(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00132e30; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00132e70; }
    goto L_00132f5c;
L_00132e30:;
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!C) { goto L_00132f5c; }
L_00132e40:;
    r2 = r5;
    r1 = r4;
    r0 = r7;
    r0 = __h18_call_001417b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00132f60; }
    r0 = _cfg_rd32((sp + 0x4u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C || Z) { goto L_00132e40; }
    goto L_00132f5c;
L_00132e70:;
    r0 = _cfg_rd32((sp + 0x4u));
    r6 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!C) { goto L_00132f5c; }
L_00132e80:;
    r0 = _cfg_rd32((r7 + 0x4u));
    r4 = r7;
    r1 = r6;
    r0 = __h18_call_002aca0c(r0, r1, r2, r3);
    r1 = _cfg_rd32(r4);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = r0;
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_logic_f((r5) & (0xau), N, Z);
    r8 = r0;
    if (Z) { goto L_00132eb8; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { goto L_00132f68; }
L_00132eb8:;
    _cfg_logic_f((r5) & (0x8u), N, Z);
    if (Z) { goto L_00132f4c; }
    _cfg_wr8((sp + 0x14u), r9);
    _cfg_wr32((sp + 0x10u), r9);
    _cfg_wr8((sp + 0x15u), r9);
    r0 = _cfg_rd32((r4 + 0x4u));
    r2 = (sp) + (0xcu);
    r1 = r6;
    r0 = __h18_call_0014d390(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00132f68; }
    r10 = _cfg_rd32((sp + 0xcu));
    r1 = r8;
    r0 = (sp) + (0x28u);
    r0 = __h18_call_002ac6d0(r0, r1, r2, r3);
    r12 = 0x0u;
    _cfg_wr8((sp + 0x18u), r12);
    _cfg_wr8((sp + 0x19u), r12);
    _cfg_wr8((sp + 0x1au), r12);
    r3 = r12;
    r2 = r10;
    r1 = (sp) + (0x10u);
    r0 = (sp) + (0x28u);
    _cfg_wr8((sp + 0x1bu), r12);
    _cfg_wr8((sp + 0x1cu), r12);
    r0 = __h18_call_002ac614(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00132f68; }
    r3 = (sp) + (0x10u);
    r0 = r4;
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = __h18_call_002aac10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00132f68; }
L_00132f4c:;
    r0 = _cfg_rd32((sp + 0x4u));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!C || Z) { goto L_00132e80; }
L_00132f5c:;
    r0 = 0x1u;
L_00132f60:;
    sp = (sp) + (0x30u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    sp += 32u;
    return r0;
L_00132f68:;
    sp = (sp) + (0x30u);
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
    r0 = _cfg_rd32((r0 + 0x4u));
    r0 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, lr);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x38u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00132fb4; }
    r0 = _cfg_rd32((r4 + 0x3cu));
    r0 = __h18_call_0014154c(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    r1 = r0;
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00132fb4; }
    r0 = _cfg_rd32((r4 + 0x38u));
    r4 = _cfg_rd32(sp + 0u);
    lr = _cfg_rd32(sp + 4u);
    sp += 8u;
    return __h18_call_0014178c(r0, r1, r2, r3);
L_00132fb4:;
    r4 = _cfg_rd32(sp + 0u);
    sp += 8u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x001df7d0, 780)
extern "C" u32 __h18_lift_001df7d0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_001df7d0");
extern "C" u32 __h18_lift_001df7d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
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
    r8 = 0x0u;
    r9 = (~(0x0u));
    r10 = r9;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x4u);
    r0 = _cfg_rd32((r0 + 0x8u));
    s[17] = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z && (N == V)) { s[19] = 0x3c23d70au; }
    if (!Z && (N == V)) { s[18] = 0x3f800000u; }
    if (Z || (N != V)) { goto L_001dfacc; }
L_001df804:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + ((r8 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001df9c0; }
    r0 = __h18_call_0026a904(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001df9c0; }
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + ((r8 << 1u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + ((r8 << 1u));
    r5 = _cfg_rd16(r0);
    r0 = r5;
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd8((r0 + 0x3u));
    r0 = (r0) & (0x1fu);
    s[0] = r0;
    r0 = r5;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[16] = s[0];
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[0]) * _cfg_f32(s[19])));
    r0 = __h18_call_0026a904(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd8((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z) { s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[18])); }
    r0 = r5;
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r11 = r0; _cfg_logic_f(r11, N, Z);
    /* nop/hint */
    if (Z) { goto L_001df8f0; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001df8f0; }
L_001df8a8:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001df8e0; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    r1 = r11;
    /* nop/hint */
    r0 = __h18_call_0026a86c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001df8e0; }
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[18]));
    goto L_001df8f0;
L_001df8e0:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001df8a8; }
L_001df8f0:;
    r0 = _cfg_rd32((r4 + 0x20u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001df948; }
L_001df900:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_0026a904(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z) { s[16] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[18])); }
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_0029ec14(r0, r1, r2, r3);
    r0 = _cfg_rd8((r0 + 0x2u));
    r1 = _cfg_rd8((r6 + 0x2u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { s[16] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[18])); }
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001df900; }
L_001df948:;
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    r1 = _cfg_rd8((r0 + 0x2u));
    if (N == V) { goto L_001df96c; }
    s[17] = s[16];
    r0 = (r4) + ((r1 << 2u));
    r9 = r8;
    r10 = _cfg_rd32((r0 + 0x30u));
    goto L_001df9c0;
L_001df96c:;
    r0 = (r4) + ((r1 << 2u));
    r0 = _cfg_rd32((r0 + 0x30u));
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001df9c0; }
    if (!Z) { goto L_001df9b4; }
    _cfg_vcmp_f(s[17], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_001df9c0; }
    _cfg_vcmp_f(s[17], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_001df9b4; }
    r1 = _cfg_rd32((r4 + 0x4u));
    r2 = (r1) + ((r8 << 1u));
    r3 = (r1) + ((r9 << 1u));
    r1 = _cfg_rd16(r2);
    r2 = _cfg_rd16(r3);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (C && !Z) { goto L_001df9c0; }
L_001df9b4:;
    s[17] = s[16];
    r9 = r8;
    r10 = r0;
L_001df9c0:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r8 = (r8) + (0x1u);
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001df804; }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (N != V) { goto L_001dfacc; }
    r0 = (r4) + (0x1cu);
    r1 = _cfg_rd32((r4 + 0x4u));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r1 = (r1) + ((r9 << 1u));
    r1 = _cfg_rd16(r1);
    r0 = (r0) + ((r2 << 1u));
    _cfg_wr16(r0, r1);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + ((r9 << 1u));
    r0 = _cfg_rd16(r0);
    r0 = __h18_call_002ae3f0(r0, r1, r2, r3);
    r6 = r0; _cfg_logic_f(r6, N, Z);
    r7 = 0x0u;
    if (Z) { goto L_001dfaa4; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001dfaa4; }
L_001dfa2c:;
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_001dfa94; }
    r0 = __h18_call_002840b8(r0, r1, r2, r3);
    r1 = r6;
    /* nop/hint */
    r0 = __h18_call_0026a86c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_001dfa94; }
    r1 = (r4) + (0x1cu);
    r0 = _cfg_rd32((r4 + 0xcu));
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + ((r5 << 1u));
    r0 = _cfg_rd16(r0);
    r1 = (r1) + ((r2 << 1u));
    _cfg_wr16(r1, r0);
    r0 = _cfg_rd32((r4 + 0x20u));
    r0 = (r0) + (0x1u);
    _cfg_wr32((r4 + 0x20u), r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = (r0) + ((r5 << 1u));
    _cfg_wr16(r0, r7);
    goto L_001dfaa4;
L_001dfa94:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (!Z && (N == V)) { goto L_001dfa2c; }
L_001dfaa4:;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = (r0) + ((r9 << 1u));
    _cfg_wr16(r0, r7);
    sp = (sp) + (0x4u);
    r0 = 0x1u;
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_001dfacc:;
    sp = (sp) + (0x4u);
    r0 = 0x0u;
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x00193e2c, 832)
extern "C" u32 __h18_lift_00193e2c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00193e2c");
extern "C" u32 __h18_lift_00193e2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[280];
    _cfg_zero_sp(sp_buf, 280u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 280));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 24u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, lr);
    r6 = (r0) + (0x200u);
    r4 = r0;
    r5 = r1;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    r7 = 0x0u;
    r0 = _cfg_rd8s((r6 + 0xe1u));
    s[16] = 0x0u;
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (N == V) { goto L_00193ebc; }
    r2 = _cfg_rd32((r4 + 0x2ecu));
    r3 = _cfg_rd32((r4 + 0x314u));
    r0 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    r2 = r4;
    _cfg_wr32((r4 + 0x2ecu), r0);
    if (N == V) { goto L_00193e8c; }
    _cfg_wr32((r4 + 0x2ecu), r7);
    _cfg_wr32((r4 + 0x210u), s[16]);
    _cfg_wr32((r4 + 0x214u), s[16]);
    r0 = r2;
    _cfg_wr32((r4 + 0x218u), s[16]);
    r0 = __h18_call_001ad1d8(r0, r1, r2, r3);
    goto L_00193ebc;
L_00193e8c:;
    s[1] = _cfg_rd32((r4 + 0x23cu));
    s[0] = _cfg_rd32((r4 + 0x210u));
    r0 = (r4) + (0x1e4u);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x240u));
    s[0] = _cfg_rd32((r4 + 0x214u));
    r0 = (r4) + (0x1e8u);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
    s[1] = _cfg_rd32((r4 + 0x244u));
    s[0] = _cfg_rd32((r4 + 0x218u));
    r0 = (r4) + (0x1ecu);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
L_00193ebc:;
    r2 = _cfg_rd8s((r6 + 0xe2u));
    r0 = r4;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N == V) { goto L_00193f10; }
    r2 = _cfg_rd32((r0 + 0x2f0u));
    r3 = _cfg_rd32((r0 + 0x318u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x2f0u), r2);
    if (N == V) { goto L_00193f00; }
    _cfg_wr32((r0 + 0x2f0u), r7);
    _cfg_wr32((r0 + 0x21cu), s[16]);
    r0 = __h18_call_001dd86c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00193f10;
L_00193f00:;
    s[1] = _cfg_rd32((r0 + 0x248u));
    s[0] = _cfg_rd32((r0 + 0x21cu));
    r0 = (r4) + (0x1f0u);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
L_00193f10:;
    r2 = _cfg_rd8s((r6 + 0xe3u));
    r0 = r4;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N == V) { goto L_00193f64; }
    r2 = _cfg_rd32((r0 + 0x2f4u));
    r3 = _cfg_rd32((r0 + 0x31cu));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x2f4u), r2);
    if (N == V) { goto L_00193f54; }
    _cfg_wr32((r0 + 0x2f4u), r7);
    _cfg_wr32((r0 + 0x220u), s[16]);
    r0 = __h18_call_001dd938(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00193f64;
L_00193f54:;
    s[1] = _cfg_rd32((r0 + 0x24cu));
    s[0] = _cfg_rd32((r0 + 0x220u));
    r0 = (r4) + (0x1f4u);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
L_00193f64:;
    r2 = _cfg_rd8s((r6 + 0xe4u));
    r0 = r4;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N == V) { goto L_00193fb8; }
    r2 = _cfg_rd32((r0 + 0x2f8u));
    r3 = _cfg_rd32((r0 + 0x320u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x2f8u), r2);
    if (N == V) { goto L_00193fa8; }
    _cfg_wr32((r0 + 0x2f8u), r7);
    _cfg_wr32((r0 + 0x224u), s[16]);
    r0 = __h18_call_001ee114(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00193fb8;
L_00193fa8:;
    s[1] = _cfg_rd32((r0 + 0x250u));
    s[0] = _cfg_rd32((r0 + 0x224u));
    r0 = (r4) + (0x1f8u);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
L_00193fb8:;
    r2 = _cfg_rd8s((r6 + 0xe5u));
    r0 = r4;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N == V) { goto L_0019400c; }
    r2 = _cfg_rd32((r0 + 0x2fcu));
    r3 = _cfg_rd32((r0 + 0x324u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x2fcu), r2);
    if (N == V) { goto L_00193ffc; }
    _cfg_wr32((r0 + 0x2fcu), r7);
    _cfg_wr32((r0 + 0x228u), s[16]);
    r0 = __h18_call_001ee2f0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019400c;
L_00193ffc:;
    s[1] = _cfg_rd32((r0 + 0x254u));
    s[0] = _cfg_rd32((r0 + 0x228u));
    r0 = (r4) + (0x1fcu);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
L_0019400c:;
    r2 = _cfg_rd8s((r6 + 0xe6u));
    r0 = r4;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N == V) { goto L_00194060; }
    r2 = _cfg_rd32((r0 + 0x300u));
    r3 = _cfg_rd32((r0 + 0x328u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x300u), r2);
    if (N == V) { goto L_00194050; }
    _cfg_wr32((r0 + 0x300u), r7);
    _cfg_wr32((r0 + 0x22cu), s[16]);
    r0 = __h18_call_001ee1d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00194060;
L_00194050:;
    s[1] = _cfg_rd32((r0 + 0x258u));
    s[0] = _cfg_rd32((r0 + 0x22cu));
    r0 = (r4) + (0x200u);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
L_00194060:;
    r2 = _cfg_rd8s((r6 + 0xe7u));
    r0 = r4;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N == V) { goto L_001940b4; }
    r2 = _cfg_rd32((r0 + 0x304u));
    r3 = _cfg_rd32((r0 + 0x32cu));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x304u), r2);
    if (N == V) { goto L_001940a4; }
    _cfg_wr32((r0 + 0x304u), r7);
    _cfg_wr32((r0 + 0x230u), s[16]);
    r0 = __h18_call_00202f58(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001940b4;
L_001940a4:;
    s[1] = _cfg_rd32((r0 + 0x25cu));
    s[0] = _cfg_rd32((r0 + 0x230u));
    r0 = (r4) + (0x204u);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
L_001940b4:;
    r2 = _cfg_rd8s((r6 + 0xe8u));
    r0 = r4;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N == V) { goto L_00194108; }
    r2 = _cfg_rd32((r0 + 0x308u));
    r3 = _cfg_rd32((r0 + 0x330u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x308u), r2);
    if (N == V) { goto L_001940f8; }
    _cfg_wr32((r0 + 0x308u), r7);
    _cfg_wr32((r0 + 0x234u), s[16]);
    r0 = __h18_call_00203078(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00194108;
L_001940f8:;
    s[1] = _cfg_rd32((r0 + 0x260u));
    s[0] = _cfg_rd32((r0 + 0x234u));
    r0 = (r4) + (0x208u);
    r0 = __h18_call_002912ac(r0, r1, r2, r3);
L_00194108:;
    r2 = _cfg_rd8s((r6 + 0xe9u));
    r0 = r4;
    r1 = r5;
    (void)_cfg_sub_f(r2, 0x4u, N, Z, C, V);
    if (N == V) { goto L_00194164; }
    r2 = _cfg_rd32((r0 + 0x30cu));
    r3 = _cfg_rd32((r0 + 0x334u));
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r3, r2, N, Z, C, V);
    _cfg_wr32((r0 + 0x30cu), r2);
    if (N == V) { goto L_0019414c; }
    _cfg_wr32((r0 + 0x30cu), r7);
    _cfg_wr32((r0 + 0x238u), s[16]);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_00203198(r0, r1, r2, r3);
L_0019414c:;
    s[1] = _cfg_rd32((r0 + 0x264u));
    s[0] = _cfg_rd32((r0 + 0x238u));
    r0 = (r4) + (0x20cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    lr = _cfg_rd32(sp + 20u);
    sp += 24u;
    return __h18_call_002912ac(r0, r1, r2, r3);
L_00194164:;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    sp += 24u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x0039bf20, 864)
extern "C" u32 __h18_lift_0039bf20(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0039bf20");
extern "C" u32 __h18_lift_0039bf20(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r0;
    r1 = 0x0u;
    r0 = 0x1u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x74u);
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r2 = r0;
    r0 = 0x44ea00u;
    r1 = 0x3u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002befdc(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    r0 = (r6) + (0x800u);
    r0 = (r0) + (0x1f8u);
    _cfg_wr32((sp + 0x70u), r0);
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r2 = 0xd3u;
    r1 = 0x0u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r3 = r0;
    r2 = 0x1du;
    r1 = 0x1cu;
    r0 = 0x2u;
    r0 = __h18_call_002bf558(r0, r1, r2, r3);
    r9 = 0x44cdc8u;
    r0 = _cfg_rd32((r6 + 0x9f0u));
    r4 = (r6) + (0x9f0u);
    r1 = _cfg_rd32((r9 + 0x4u));
    r0 = (r0) + (0x1u);
    r0 = __h18_call_002c615c(r0, r1, r2, r3);
    r7 = (r6) + (0x800u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r7 = (r7) + (0x1f4u);
    _cfg_wr32(r4, r1);
    if (!Z && (N == V)) { goto L_0039bfc8; }
    r0 = _cfg_rd32((r6 + 0x9f4u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
L_0039bfc8:;
    r0 = _cfg_rd32((r6 + 0x9f4u));
    r4 = 0x0u;
    r10 = (sp) + (0x8u);
    r1 = (r0) & (0x7u);
    r0 = (r1) + (0x1u);
    r8 = (r0) & (0x7u);
    r11 = 0x6u;
    _cfg_wr32(r7, r1);
L_0039bfe8:;
    r1 = (r4) + (0x1000u);
    r1 = (r1) + (0x124u);
    r0 = 0x1cu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r5 = r0;
    r0 = _cfg_rd16s((r0 + 0x8u));
    r1 = (r10) + ((r4 << 3u));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32(r1, s[0]);
    r0 = _cfg_rd16s((r5 + 0xau));
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    _cfg_wr32((r1 + 0x4u), s[0]);
    r0 = _cfg_rd32((sp + 0x70u));
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r2 = _cfg_rd16s((r5 + 0x8u));
    r1 = _cfg_rd16s((r5 + 0xau));
    r3 = (r0) + (r2);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r11);
    }
    r2 = 0x1121u;
    r1 = 0x1cu;
    r0 = 0x1u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N != V) { goto L_0039bfe8; }
    r0 = _cfg_rd32((sp + 0x70u));
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    s[0] = r0;
    r1 = _cfg_rd32((r6 + 0x9f4u));
    r2 = 0x1123u;
    r0 = 0x1u;
    r1 = (r10) + ((r1 << 3u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r1 = 0x1cu;
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r11);
    r3 = s[1];
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x70u));
    /* nop */
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    s[0] = r0;
    r1 = (r10) + ((r8 << 3u));
    r8 = 0x1122u;
    r0 = 0x1u;
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r2 = r8;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r1 = 0x1cu;
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r11);
    r3 = s[1];
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x4u);
    r4 = (r0) & (0x7u);
    r0 = (r4) + (0x1u);
    r5 = (r0) & (0x7u);
    r0 = _cfg_rd32((sp + 0x70u));
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    s[0] = r0;
    r1 = (r10) + ((r4 << 3u));
    r2 = (r8) | (_cfg_asr32(r8, 12u));
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r1 = 0x1cu;
    r0 = 0x1u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r11);
    r3 = s[1];
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x70u));
    /* nop */
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    s[0] = r0;
    r1 = (r10) + ((r5 << 3u));
    r2 = r8;
    { u32 _b = r1;
    s[1] = _cfg_rd32(_b + 0u);
    s[2] = _cfg_rd32(_b + 4u);
    }
    r1 = 0x1cu;
    r0 = 0x1u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[1] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[1])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r11);
    r3 = s[1];
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r1 = (r8) - (0x2u);
    r0 = 0x1cu;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r2 = 0x1bu;
    r1 = (0x39c194u) + (0xb8u);
    r0 = (sp) + (0x50u);
    r0 = __h18_call_002bcf58(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x70u));
    /* nop */
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = _cfg_rd16s((r4 + 0x8u));
    r0 = (r0) - (0xeu);
    s[2] = 0x0u;
    r0 = (r0) + (r1);
    s[0] = r0;
    r0 = _cfg_rd16s((r4 + 0xau));
    s[4] = s[16];
    s[3] = s[2];
    s[1] = r0;
    r1 = _cfg_rd32((r9 + 0x8u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    r2 = (sp) + (0x50u);
    r0 = 0x4u;
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    r0 = __h18_call_002be77c(r0, r1, r2, r3);
    r0 = 0x44ea00u;
    r1 = 0x3u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002bef88(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x70u));
    /* nop */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = _cfg_rd8((r6 + 0x9edu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0039c228; }
    r0 = _cfg_rd32((sp + 0x70u));
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { _cfg_wr8((r6 + 0x9eeu), r0); }
L_0039c228:;
    sp = (sp) + (0x74u);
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
};

// DECOMP_FUNC(0x00297920, 892)
extern "C" u32 __h18_lift_00297920(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00297920");
extern "C" u32 __h18_lift_00297920(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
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
    r8 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x18u);
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297a58; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00297a58; }
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297a54; }
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297a58; }
    r2 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r2 + 0x8u));
    r0 = _cfg_rd32((r0 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00297980; }
    r1 = _cfg_rd32((r5 + 0xcu));
    r0 = r2;
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
L_00297980:;
    s[16] = 0x0u;
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = 0x0u;
    s[2] = s[16];
    s[1] = s[16];
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0029a2b0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_00254c6c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    s[0] = s[16];
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    r0 = _cfg_rd32((r0 + 0x220u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x28u));
    r1 = (r1) | (0x1u);
    _cfg_wr32((r0 + 0x28u), r1);
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r2 = _cfg_rd32((r0 + 0x2cu));
    r0 = _cfg_rd32((r2 + 0x174u));
    r1 = _cfg_rd32((r2 + 0x170u));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00297a20; }
    r2 = _cfg_rd32((r2 + 0x8u));
    r0 = (r2) + (0xb8u);
    r1 = _cfg_rd32((r2 + 0xb8u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r0); }
    r0 = _cfg_rd32((r2 + 0xb4u));
    if (Z) { r1 = r8; }
    r0 = (r1) + ((r0 << 2u));
L_00297a20:;
    r3 = (r0) - (r1);
    r2 = 0x0u;
    (void)_cfg_sub_f(r2, (r3 >> 2u), N, Z, C, V);
    if (N == V) { goto L_00297a54; }
L_00297a30:;
    r0 = (r1) + ((r2 << 2u));
    r2 = (r2) + (0x1u);
    r12 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r12); }
    if (Z) { r0 = r8; }
    (void)_cfg_sub_f(r2, (r3 >> 2u), N, Z, C, V);
    _cfg_wr8((r0 + 0x24u), r8);
    if (N != V) { goto L_00297a30; }
L_00297a54:;
    _cfg_wr32((r5 + 0x4u), r8);
L_00297a58:;
    r7 = 0x0u;
    r6 = r7;
    r9 = 0x3u;
    r10 = 0x1u;
L_00297a68:;
    r0 = (r6) + ((r6 << 2u));
    r4 = (r5) + ((r0 << 4u));
    { u32 _a = (r4 + 0x10u); u32 _wb = (r4 + 0x10u); r0 = _cfg_rd32(_a); r4 = _wb; }
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00297c30; case 1u: goto L_00297a98; case 2u: goto L_00297b54; case 3u: goto L_00297b9c; case 4u: goto L_00297c00; case 5u: goto L_00297bc8; default: break; } }
    goto L_00297c30;
L_00297a98:;
    r0 = _cfg_rd32((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297c30; }
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00297c30; }
    r0 = _cfg_rd32((r5 + 0x8u));
    r2 = sp;
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002b2ccc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r2 = (sp) + (0xcu);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002cba20(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { r1 = _cfg_rd32((r5 + 0xcu)); }
    if (N != V) { r0 = __h18_call_002a06c8(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = sp;
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0028c8a8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r2 = (sp) + (0xcu);
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0023f518(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x8u));
    r0 = _cfg_rd32(r0);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_00297b48; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32(r0);
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r8);
L_00297b48:;
    r7 = 0x1u;
    _cfg_wr32(r4, r8);
    goto L_00297c30;
L_00297b54:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { _cfg_wr32(r4, r9); }
    if (!Z) { goto L_00297c30; }
    r1 = (r1) | (0x2u);
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr8((r0 + 0x1f6u), r8);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { r0 = __h18_call_00152af8(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_00297c30;
L_00297b9c:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r8);
    r0 = _cfg_rd32((r4 + 0xcu));
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = _cfg_rd8((r4 + 0x10u));
    _cfg_wr32((r4 + 0xcu), r8);
    _cfg_wr32(r4, r8);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297c30; }
    goto L_00297be0;
L_00297bc8:;
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00297c30; }
    r0 = _cfg_rd32((r5 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297c30; }
L_00297be0:;
    r3 = _cfg_rd16((r4 + 0x4u));
    r2 = (r4) + (0x10u);
    r1 = r6;
    r0 = r5;
    r0 = __h18_call_0023f440(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00297c30;
L_00297c00:;
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297c30; }
    r0 = __h18_call_0019de0c(r0, r1, r2, r3);
    r12 = _cfg_rd32((r4 + 0xcu));
    r1 = r0;
    r3 = _cfg_rd32((r5 + 0x8u));
    r2 = _cfg_rd16((r4 + 0x4u));
    r0 = r12;
    r0 = __h18_call_00328578(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r0);
    _cfg_wr32(r4, r10);
L_00297c30:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x3u, N, Z, C, V);
    if (N != V) { goto L_00297a68; }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_00297c90; }
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00297c90; }
    r0 = _cfg_rd32((r5 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r5 + 0x60u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00297c90; }
    r0 = _cfg_rd32((r5 + 0xb0u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00297c90; }
    r0 = r5;
    r0 = __h18_call_00335600(r0, r1, r2, r3);
    sp = (sp) + (0x18u);
    r0 = r5;
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_00335484(r0, r1, r2, r3);
L_00297c90:;
    sp = (sp) + (0x18u);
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
};

// DECOMP_FUNC(0x003501ac, 900)
extern "C" u32 __h18_lift_003501ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_003501ac");
extern "C" u32 __h18_lift_003501ac(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x5cu);
    r1 = (sp) + (0x38u);
    r0 = _cfg_rd32((r0 + 0x18u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a4e4(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x20u), r0);
    _cfg_wr32((sp + 0x24u), r0);
    r0 = _cfg_rd32((sp + 0x38u));
    r7 = (sp) + (0x20u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_00350264; }
L_003501e8:;
    r6 = (r4) + ((r5 << 2u));
    r0 = _cfg_rd32((r6 + 0x46cu));
    r6 = (r6 + 0x46cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00350234; }
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x10u));
    r1 = (sp) + (0x4u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x20u));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x4u));
    r0 = (r0) - (r1);
    _cfg_wr32((r7 + (r5 << 2u)), r0);
L_00350234:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (N != V) { goto L_003501e8; }
    r0 = _cfg_rd32((sp + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x24u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00350264; }
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x3u; }
    if (Z) { _cfg_wr32((r4 + 0xcu), r0); }
L_00350264:;
    r0 = 0x0u;
    r10 = (r4) + (0x400u);
    r11 = (r4) + (0x400u);
    r10 = (r10) + (0x158u);
    r11 = (r11) + (0x154u);
    _cfg_wr32((sp + 0x28u), r0);
L_0035027c:;
    r5 = (r4) + ((r0 << 2u));
    r8 = (r5) + (0x400u);
    r0 = _cfg_rd32((r5 + 0x46cu));
    r8 = (r8) + (0x6cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00350460; }
    r0 = (r4) + ((r0 << 2u));
    r2 = (sp) + (0xcu);
    r1 = _cfg_rd32((r0 + 0x44cu));
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a620(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x28u));
    r0 = (sp) + (0x20u);
    r6 = 0x0u;
    r0 = _cfg_rd32((r0 + (r1 << 2u)));
    r1 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!C) { _cfg_wr32((sp + 0xcu), r0); }
    r0 = _cfg_rd32((sp + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_00350460; }
    r0 = _cfg_rd32((sp + 0x28u));
    r7 = (r5) + (0x400u);
    r7 = (r7) + (0x74u);
    r9 = (r4) + ((r0 << 7u));
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x7cu);
    _cfg_wr32((sp + 0x48u), r0);
L_003502f0:;
    r0 = _cfg_rd32((r5 + 0x46cu));
    r3 = (sp) + (0x10u);
    r2 = (sp) + (0x50u);
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x44cu));
    { u32 _a = sp; _cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3); }
    r3 = (sp) + (0x3cu);
    r0 = _cfg_rd32(r0);
    r2 = (sp) + (0x2cu);
    r0 = __h18_call_0023a54c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x50u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_00350384; }
    r1 = _cfg_rd32((r5 + 0x474u));
    r0 = _cfg_rd32((r5 + 0x47cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (!Z) { goto L_00350384; }
    r0 = _cfg_rd32((r5 + 0x46cu));
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x44cu));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a50c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x548u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00350450; }
    r0 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x528u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a478(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00350450;
L_00350384:;
    r0 = _cfg_rd32((r5 + 0x46cu));
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0x14u));
    r1 = _cfg_rd32((sp + 0x2cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r1 = (sp) + (0x10u);
    r0 = _cfg_rd32((r5 + 0x474u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_asr32(r1, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    r1 = (r0) + ((r1 >> 28u));
    r1 = (r1) & ~(0xfu);
    r0 = (r0) - (r1);
    r0 = (r9) + ((r0 << 3u));
    r0 = (r0) + (0x30u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = _cfg_rd32(r8);
    r1 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x44cu));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a50c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r0 = (r0) + (0x1u);
    _cfg_wr32(r7, r0);
    r1 = _cfg_rd32((r4 + 0x554u));
    r0 = _cfg_rd32((sp + 0xcu));
    r0 = (r0) + (r1);
    _cfg_wr32(r11, r0);
    r0 = _cfg_rd32((r4 + 0x558u));
    r1 = _cfg_rd32((sp + 0x3cu));
    r0 = (r0) + (r1);
    _cfg_wr32(r10, r0);
    r0 = _cfg_rd32((r4 + 0xcu));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (!Z) { goto L_00350450; }
    r0 = _cfg_rd32((r5 + 0x46cu));
    r0 = (r0) + ((r0 << 2u));
    r0 = (r4) + ((r0 << 3u));
    r0 = _cfg_add_f(r0, 0x30cu, N, Z, C, V);
    if (Z) { goto L_00350520; }
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_00350520; }
    r0 = _cfg_rd32((r5 + 0x474u));
    r1 = _cfg_rd32((r5 + 0x47cu));
    r0 = (r0) - (r1);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0035047c; }
L_00350450:;
    r0 = _cfg_rd32((sp + 0xcu));
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r0, N, Z, C, V);
    if (!C) { goto L_003502f0; }
L_00350460:;
    r0 = _cfg_rd32((sp + 0x28u));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    _cfg_wr32((sp + 0x28u), r0);
    if (N != V) { goto L_0035027c; }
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
L_0035047c:;
    r0 = _cfg_rd32((sp + 0x28u));
    r1 = (r4) + ((r0 << 2u));
    r2 = (r4) + ((r0 << 7u));
    r1 = _cfg_rd32((r1 + 0x47cu));
    r0 = _cfg_rd32((sp + 0x48u));
    r0 = _cfg_rd32(r0);
    r12 = _cfg_asr32(r12, (_cfg_asr32(r1, 31u)) >= 32u ? 31u : (_cfg_asr32(r1, 31u)));
    r0 = (r0) + (0x1u);
    r12 = (r1) + ((r12 >> 28u));
    r3 = _cfg_asr32(r3, (_cfg_asr32(r0, 31u)) >= 32u ? 31u : (_cfg_asr32(r0, 31u)));
    r12 = (r12) & ~(0xfu);
    r3 = (r0) + ((r3 >> 28u));
    r3 = (r3) & ~(0xfu);
    r1 = (r1) - (r12);
    r3 = (r0) - (r3);
    r0 = (r2) + ((r1 << 3u));
    r1 = (r9) + ((r3 << 3u));
    { u32 _a = (r0 + 0x30u); r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    { u32 _a = (r1 + 0x30u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r0 = (r0) ^ (r2);
    r1 = (r1) ^ (r3);
    r0 = (r0) | (r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_00350520; }
    r0 = _cfg_rd32((r5 + 0x46cu));
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x2ecu));
    r1 = _cfg_rd32(r0);
    r1 = _cfg_rd32((r1 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x47cu));
    r1 = (r0) + (0x1u);
    r0 = _cfg_rd32((sp + 0x48u));
    _cfg_wr32(r0, r1);
    r0 = _cfg_rd32((r4 + 0x548u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00350520; }
    r0 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0x528u));
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0023a478(r0, r1, r2, r3);
L_00350520:;
    r0 = 0x1u;
    _cfg_wr32((r4 + 0xcu), r0);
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
};

// DECOMP_FUNC(0x003e971c, 956)
extern "C" u32 __h18_lift_003e971c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003e971c");
extern "C" u32 __h18_lift_003e971c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32(r0);
    sp = (sp) - (0x14u);
    r1 = _cfg_rd32((r0 + 0x10u));
    (void)_cfg_sub_f(r1, 0x12u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_003e9784; case 1u: goto L_003e9810; case 2u: goto L_003e9828; case 3u: goto L_003e987c; case 4u: goto L_003e98b8; case 5u: goto L_003e98ec; case 6u: goto L_003e9904; case 7u: goto L_003e992c; case 8u: goto L_003e993c; case 9u: goto L_003e994c; case 10u: goto L_003e9978; case 11u: goto L_003e9a08; case 12u: goto L_003e9a20; case 13u: goto L_003e9a38; case 14u: goto L_003e9a80; case 15u: goto L_003e9a98; case 16u: goto L_003e9a50; case 17u: goto L_003e9ab0; default: break; } }
    goto L_003e9820;
L_003e9784:;
    r1 = r2;
    r0 = r4;
    r0 = __h18_call_0036a314(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x3cu));
    r0 = 0x8u;
    r0 = (r0) & ~(r1); _cfg_logic_f(r0, N, Z);
    if (Z) { goto L_003e97ec; }
    r1 = (r1) & ~(0x600u);
    _cfg_wr32((r4 + 0x3cu), r1);
    s[1] = _cfg_rd32((r4 + 0x34u));
    s[0] = _cfg_rd32((r4 + 0x30u));
    r0 = (r4) + (0x30u);
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_003e97ec; }
    s[1] = _cfg_rd32((r0 + 0x8u));
    _cfg_vcmp_f(s[0], s[1], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_003e97ec; }
    r1 = (r1) | (0x400u);
    _cfg_wr32((r4 + 0x3cu), r1);
    r0 = _cfg_rd32(r0);
    r2 = r4;
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z) { r0 = (r1) | (0x200u); }
    if (Z) { _cfg_wr32((r2 + 0x3cu), r0); }
L_003e97ec:;
    r0 = r4;
    r0 = __h18_call_002364b0(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_00236454(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    lr = _cfg_rd32(sp + 8u);
    sp += 12u;
    return __h18_call_00236420(r0, r1, r2, r3);
L_003e9810:;
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_003e9e34(r0, r1, r2, r3);
L_003e9820:;
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9828:;
    r1 = _cfg_rd32((r4 + 0xcu));
    r4 = (r4 + 0xcu);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r4); }
    _cfg_wr32(sp, r1);
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e9820; }
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (r1) + (0xcu);
    r1 = (r1) + (0xcu);
    r5 = sp;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    r4 = r0;
    r1 = r5;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002a2db4(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((r0 + 0x8u), r4);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e987c:;
    _cfg_wr32(sp, r4);
    r1 = _cfg_rd32(r2);
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r2); }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e9820; }
    r0 = _cfg_rd32((r1 + 0x1cu));
    r1 = (r1 + 0x1cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = (r1) + (r0); }
    if (Z) { r1 = 0x0u; }
    r0 = sp;
    r0 = __h18_call_002a2ddc(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e98b8:;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e9820; }
    { u32 _b = r2;
    r1 = _cfg_rd32(_b + 0u);
    r3 = _cfg_rd32(_b + 4u);
    r12 = _cfg_rd32(_b + 8u);
    }
    r0 = (r4) + (0x4u);
    r2 = _cfg_rd32((r2 + 0xcu));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r3);
    _cfg_wr32(_b + 8u, r12);
    }
    r0 = (r4) + (0x4u);
    _cfg_wr32((r4 + 0x10u), r2);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x24u), r0);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e98ec:;
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_003ea174(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9904:;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8(r2); }
    if (Z) { _cfg_wr8((r4 + 0x30u), r0); }
    if (Z) { goto L_003e9820; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8(r2); }
    if (Z) { _cfg_wr8((r4 + 0x1f6u), r0); }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e992c:;
    r0 = _cfg_rd8(r2);
    _cfg_wr8((r4 + 0x24u), r0);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e993c:;
    r0 = _cfg_rd8(r2);
    _cfg_wr8((r4 + 0x4u), r0);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e994c:;
    r0 = _cfg_rd32((r0 + 0x14u));
    r1 = r2;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e9820; }
    r0 = (r4) + (0x4cu);
    r0 = __h18_call_0036a314(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x88u));
    r0 = (r0) | (0x800u);
    _cfg_wr32((r4 + 0x88u), r0);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9978:;
    r1 = _cfg_rd32(r4);
    (void)_cfg_sub_f(r1, 0x80000000u, N, Z, C, V);
    if (Z) { goto L_003e99b4; }
    (void)_cfg_sub_f(r1, 0x20000000u, N, Z, C, V);
    if (Z) { goto L_003e99e8; }
    (void)_cfg_sub_f(r1, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_003e9820; }
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e99f4; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { { u32 _b = r2; r0 = _cfg_rd32(_b + 0u); r1 = _cfg_rd32(_b + 4u); r2 = _cfg_rd32(_b + 8u); } }
    if (Z) { r4 = (r4) + (0x14u); }
    if (!Z) { goto L_003e9820; }
    goto L_003e99fc;
L_003e99b4:;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003e99d4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32(r2); }
    if (Z) { _cfg_wr32((r4 + 0x14u), r0); }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e99d4:;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r4 = (r4) + (0x8u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e99e8:;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003e9820; }
L_003e99f4:;
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r4 = (r4) + (0x8u);
L_003e99fc:;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9a08:;
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_003ea084(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9a20:;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd8s(r2);
    if (Z) { _cfg_wr8((r4 + 0xb4u), r0); }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9a38:;
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_003e9ba8(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9a50:;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e9820; }
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r1 = (r4) + (0xb8u);
    r0 = (r4) + (0xb8u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    }
    _cfg_wr32((r4 + 0xc4u), s[3]);
    r0 = __h18_call_002c2be8(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0xc8u), r0);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9a80:;
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_003e9ad8(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9a98:;
    _cfg_wr32(sp, r0);
    r1 = r4;
    r0 = sp;
    r0 = __h18_call_003e9ff8(r0, r1, r2, r3);
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
L_003e9ab0:;
    r0 = _cfg_rd32((r0 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003e9820; }
    { u32 _b = r2;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r2 = _cfg_rd32((r2 + 0xcu));
    _cfg_wr32((r4 + 0xc0u), r2);
    r4 = (r4) + (0xb4u);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r3);
    }
    sp = (sp) + (0x14u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    sp += 12u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002698f4, 964)
extern "C" u32 __h18_lift_002698f4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_002698f4");
extern "C" u32 __h18_lift_002698f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[272];
    _cfg_zero_sp(sp_buf, 272u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 272));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 16u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (Z) { goto L_00269b28; }
    s[0] = r3;
    r12 = _cfg_rd8(r0);
    s[1] = 0x3f800000u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    s[3] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    if (Z) { goto L_00269b40; }
    (void)_cfg_sub_f(r12, 0x1u, N, Z, C, V);
    s[0] = 0x0u;
    if (Z) { goto L_00269b58; }
    (void)_cfg_sub_f(r12, 0x2u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32((r0 + 0x4u)); }
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (Z) { goto L_00269bc0; }
L_00269934:;
    r7 = (r0) & (0xffu);
    r6 = (r0 << 16u);
    r4 = (r0 << 8u);
    r6 = (r6 >> 24u);
    s[7] = r6;
    s[4] = r7;
    r4 = (r4 >> 24u);
    r5 = (r0 >> 24u);
    s[6] = r4;
    s[5] = r5;
    s[8] = _cfg_u32(static_cast<float>(s[7]));
    s[7] = _cfg_u32(static_cast<float>(s[4]));
    s[2] = 0x3b808081u;
    r0 = 0x4ea81cu;
    s[6] = _cfg_u32(static_cast<float>(s[6]));
    s[5] = _cfg_u32(static_cast<float>(s[5]));
    r4 = (r0) + (0x110u);
    r7 = (r12 << 16u);
    r5 = (r12 >> 24u);
    s[4] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[2]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[2]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[2]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x118u), s[4]);
    _cfg_wr32((r0 + 0x11cu), s[7]);
    s[4] = r5;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, s[5]);
    _cfg_wr32(_b + 4u, s[6]);
    }
    r4 = (r12 << 8u);
    r6 = (r4 >> 24u);
    r4 = (r7 >> 24u);
    r7 = (r12) & (0xffu);
    s[5] = r6;
    s[6] = r4;
    s[7] = r7;
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    r12 = (r0) + (0x100u);
    r4 = (r0) + (0x110u);
    s[5] = _cfg_u32(static_cast<float>(s[5]));
    s[6] = _cfg_u32(static_cast<float>(s[6]));
    s[7] = _cfg_u32(static_cast<float>(s[7]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[2]));
    s[2] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x10cu), s[2]);
    s[2] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[0]));
    { u32 _b = r12;
    _cfg_wr32(_b + 0u, s[4]);
    _cfg_wr32(_b + 4u, s[5]);
    _cfg_wr32(_b + 8u, s[6]);
    }
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x100u), s[4]);
    s[4] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    _cfg_wr32((r12 + 0x4u), s[4]);
    s[4] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[2]));
    _cfg_wr32((r12 + 0x8u), s[4]);
    s[4] = _cfg_rd32((r12 + 0xcu));
    s[2] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    _cfg_wr32((r12 + 0xcu), s[2]);
    s[2] = _cfg_rd32((r0 + 0x110u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x110u), s[2]);
    s[2] = _cfg_rd32((r0 + 0x114u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x114u), s[2]);
    s[2] = _cfg_rd32((r0 + 0x118u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x118u), s[2]);
    s[2] = _cfg_rd32((r0 + 0x11cu));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32((r0 + 0x11cu), s[0]);
    s[2] = _cfg_rd32((r0 + 0x110u));
    s[0] = _cfg_rd32((r0 + 0x100u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x100u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x104u));
    s[2] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x104u), s[0]);
    s[0] = _cfg_rd32((r0 + 0x108u));
    s[2] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x108u), s[0]);
    s[2] = _cfg_rd32((r4 + 0xcu));
    s[0] = _cfg_rd32((r0 + 0x10cu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[2]));
    _cfg_wr32((r0 + 0x10cu), s[0]);
    r0 = (r0) + (0x100u);
    s[0] = 0x437f0000u;
    s[4] = _cfg_rd32((r0 + 0x4u));
    s[5] = _cfg_rd32(r0);
    s[2] = _cfg_rd32((r0 + 0x8u));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[0]));
    s[6] = _cfg_rd32((r0 + 0xcu));
    s[7] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[0]));
    s[2] = static_cast<u32>(_cfg_f32(s[4]));
    s[0] = static_cast<u32>(_cfg_f32(s[5]));
    r12 = s[2];
    r0 = s[0];
    s[2] = static_cast<u32>(_cfg_f32(s[7]));
    s[0] = static_cast<u32>(_cfg_f32(s[6]));
    r5 = (r12) & (0xffu);
    r0 = (r0 << 24u);
    r0 = (r0) | ((r5 << 16u));
    r4 = s[2];
    r12 = s[0];
    s[2] = _cfg_rd32((r1 + 0x8u));
    s[0] = _cfg_rd32((r1 + 0xcu));
    r4 = (r4) & (0xffu);
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[3] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    r12 = (r12) & (0xffu);
    r0 = (r0) | ((r4 << 8u));
    r12 = (r12) | (r0);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[3])));
    r0 = s[0];
    r4 = s[2];
    (void)_cfg_sub_f(r2, r0, N, Z, C, V);
    if (N == V) { goto L_00269c70; }
    s[0] = r2;
    s[1] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
    goto L_00269c94;
L_00269b28:;
    r0 = _cfg_rd32((r0 + 0x4u));
    r1 = _cfg_rd32(r1);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    r0 = (r0) & ~(0xff000000u);
    r0 = (r0) | ((r1 << 24u));
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_00269b40:;
    s[0] = r2;
    r12 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0x8u));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[2]) / _cfg_f32(s[3]));
    goto L_00269934;
L_00269b58:;
    s[2] = _cfg_rd32((r0 + 0x10u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    r4 = s[2];
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_00269b90; }
L_00269b70:;
    s[0] = r2;
    s[2] = r4;
    r12 = _cfg_rd32((r0 + 0x4u));
    r0 = _cfg_rd32((r0 + 0xcu));
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[0] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[2]));
    goto L_00269934;
L_00269b90:;
    r12 = (r3) - (r4);
    s[2] = r12;
    r4 = (r2) - (r4);
    s[4] = r4;
    r0 = (r0) + (0x8u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r12 = _cfg_rd32(_b + 4u);
    }
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    if (!Z) { goto L_00269c60; }
    goto L_00269c68;
L_00269bc0:;
    s[2] = _cfg_rd32((r0 + 0x10u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    r4 = s[2];
    (void)_cfg_sub_f(r4, r2, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00269b70; }
    s[2] = _cfg_rd32((r0 + 0x18u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[3]));
    s[2] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[2])));
    r12 = s[2];
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (Z || (N != V)) { goto L_00269c34; }
    r12 = (r12) - (r4);
    s[2] = r12;
    r4 = (r2) - (r4);
    s[4] = r4;
    r12 = _cfg_rd32((r0 + 0xcu));
    r0 = _cfg_rd32((r0 + 0x14u));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    if (!Z) { goto L_00269c60; }
    goto L_00269c68;
L_00269c34:;
    r5 = (r3) - (r12);
    s[2] = r5;
    r4 = (r2) - (r12);
    s[4] = r4;
    r12 = _cfg_rd32((r0 + 0x14u));
    r0 = _cfg_rd32((r0 + 0x8u));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[4] = _cfg_u32(static_cast<float>(static_cast<s32>(s[4])));
    if (Z) { goto L_00269c68; }
L_00269c60:;
    s[0] = _cfg_u32(_cfg_f32(s[4]) / _cfg_f32(s[2]));
    goto L_00269934;
L_00269c68:;
    s[0] = s[1];
    goto L_00269934;
L_00269c70:;
    (void)_cfg_sub_f(r2, r4, N, Z, C, V);
    if (Z || (N != V)) { goto L_00269c94; }
    r0 = (r3) - (r2);
    r2 = (r3) - (r4);
    s[0] = r0;
    s[1] = r2;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    s[1] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[2]));
L_00269c94:;
    s[0] = _cfg_rd32(r1);
    r1 = (r12) & ~(0xff000000u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 16u;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[0] = static_cast<u32>(_cfg_f32(s[0]));
    r0 = s[0];
    r0 = (r1) | ((r0 << 24u));
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x0036886c, 972)
extern "C" u32 __h18_lift_0036886c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_0036886c");
extern "C" u32 __h18_lift_0036886c(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r6 = r1;
    r0 = _cfg_rd32((r1 + 0x8u));
    r7 = _cfg_rd32((r0 + 0x10u));
    { u32 _a = (r4 + 0x14u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r5 = r7;
    r1 = (r1) - (r0);
    (void)_cfg_sub_f(r7, _cfg_asr32(r1, 2u), N, Z, C, V);
    if (N == V) { goto L_003688a8; }
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (N != V) { r5 = 0x0u; }
    r0 = (r0) + ((r5 << 2u));
    _cfg_wr32((r4 + 0x18u), r0);
    goto L_003688e0;
L_003688a8:;
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_003688d4; }
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003688d0; }
    r2 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r2, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_00368910; }
L_003688d0:;
    r5 = (r1) & ~(0xc0000000u);
L_003688d4:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) + ((r5 << 2u));
    _cfg_wr32((r4 + 0x18u), r0);
L_003688e0:;
    r0 = _cfg_rd32((r4 + 0x54u));
    r11 = _cfg_rd32((r0 + 0x18u));
    { u32 _a = (r4 + 0x24u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r10 = r11;
    r1 = (r1) - (r0);
    (void)_cfg_sub_f(r11, _cfg_asr32(r1, 2u), N, Z, C, V);
    if (N == V) { goto L_003689a0; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (N != V) { r10 = 0x0u; }
    r0 = (r0) + ((r10 << 2u));
    _cfg_wr32((r4 + 0x28u), r0);
    goto L_003689e0;
L_00368910:;
    r1 = _cfg_rd32(r0);
    r2 = 0x20u;
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = (r5 << 2u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = (r4) + (0x14u);
    r8 = r0;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r9 = 0x0u;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { goto L_00368968; }
L_0036893c:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r1); }
    r1 = (r1) + (0x4u);
    if (!Z) { _cfg_wr32(r0, r12); }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (0x4u);
    if (!Z) { goto L_0036893c; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) - (r1);
    r9 = _cfg_asr32(r0, 2u);
L_00368968:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00368980; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00368980:;
    r0 = (r8) + ((r9 << 2u));
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0x14u), r8);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r1 = (r0) & (0xc0000000u);
    r0 = (r1) | (r5);
    _cfg_wr32((r4 + 0x1cu), r0);
    goto L_003688d4;
L_003689a0:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r10, N, Z, C, V);
    if (N == V) { goto L_003689d4; }
    r0 = _cfg_rd32((r4 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003689cc; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    r0 = (r0) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (Z) { goto L_00368abc; }
L_003689cc:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    r10 = (r0) & ~(0xc0000000u);
L_003689d4:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) + ((r10 << 2u));
    _cfg_wr32((r4 + 0x28u), r0);
L_003689e0:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r8 = 0x0u;
    r1 = (~(0x0u));
    if (!Z && (N == V)) { r0 = 0x0u; }
    if (Z || (N != V)) { goto L_00368a0c; }
L_003689f4:;
    r2 = _cfg_rd32((r4 + 0x14u));
    r7 = _cfg_sub_f(r7, 0x1u, N, Z, C, V);
    r2 = (r2) + ((r0 << 2u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r2, r1);
    if (!Z) { goto L_003689f4; }
L_00368a0c:;
    (void)_cfg_sub_f(r11, 0x0u, N, Z, C, V);
    r5 = 0x0u;
    if (!Z && (N == V)) { r10 = 0x0u; }
    if (Z || (N != V)) { goto L_00368c10; }
L_00368a1c:;
    r0 = _cfg_rd32((r4 + 0x54u));
    { u32 _a = (r0 + 0x1cu); u32 _wb = (r0 + 0x1cu); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00368a4c; }
    r0 = (r0) + ((r5 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r0 = r10; }
    if (!Z) { r0 = (r0) + (r1); }
L_00368a4c:;
    r9 = sp;
    { u32 _a = (r0 + 0x4u); u32 _wb = (r0 + 0x4u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r7 = (r1) + (r0); }
    r0 = _cfg_rd32((r6 + 0x8u));
    if (Z) { r7 = r10; }
    { u32 _a = (r0 + 0x14u); u32 _wb = (r0 + 0x14u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r10; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V); }
    _cfg_wr32(sp, r0);
    if (Z) { goto L_00368b50; }
    r0 = r7;
    r0 = __h18_call_002c3290(r0, r1, r2, r3);
    r2 = r0;
    r1 = r7;
    r0 = r9;
    r0 = __h18_call_002c31e8(r0, r1, r2, r3);
    r1 = r0; _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (Z) { goto L_00368b50; }
    r0 = _cfg_rd32(sp);
    r0 = (r1) - (r0);
    r0 = (r0) - (0x1cu);
    r0 = _cfg_asr32(r0, 4u);
    goto L_00368b54;
L_00368abc:;
    r0 = _cfg_rd32((r4 + 0x20u));
    r1 = (r10 << 2u);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r1 = (r4) + (0x24u);
    r5 = r0;
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r8 = 0x0u;
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    if (Z) { goto L_00368b18; }
L_00368aec:;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r1); }
    r1 = (r1) + (0x4u);
    if (!Z) { _cfg_wr32(r0, r12); }
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    r0 = (r0) + (0x4u);
    if (!Z) { goto L_00368aec; }
    r0 = _cfg_rd32((r4 + 0x28u));
    r1 = _cfg_rd32((r4 + 0x24u));
    r0 = (r0) - (r1);
    r8 = _cfg_asr32(r0, 2u);
L_00368b18:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00368b30; }
    r0 = _cfg_rd32((r4 + 0x20u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00368b30:;
    r0 = (r5) + ((r8 << 2u));
    _cfg_wr32((r4 + 0x28u), r0);
    _cfg_wr32((r4 + 0x24u), r5);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = (r0) & (0xc0000000u);
    r0 = (r1) | (r10);
    _cfg_wr32((r4 + 0x2cu), r0);
    goto L_003689d4;
L_00368b50:;
    r0 = (~(0x0u));
L_00368b54:;
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00368bcc; }
    r3 = _cfg_rd32((r4 + 0x14u));
    r8 = (r8) + (0x1u);
    _cfg_wr32((r3 + (r0 << 2u)), r5);
    r2 = _cfg_rd32((r4 + 0x24u));
    _cfg_wr32((r2 + (r5 << 2u)), r0);
    r1 = _cfg_rd32((r6 + 0x8u));
    { u32 _a = (r1 + 0x14u); u32 _wb = (r1 + 0x14u); r2 = _cfg_rd32(_a); r1 = _wb; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r1 = r10; }
    if (!Z) { r1 = (r1) + (r2); }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00368ba0; }
    r0 = (r1) + ((r0 << 4u));
    { u32 _a = (r0 + 0x28u); u32 _wb = (r0 + 0x28u); r1 = _cfg_rd32(_a); r0 = _wb; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { r1 = r10; }
    if (!Z) { r1 = (r1) + (r0); }
L_00368ba0:;
    r0 = _cfg_rd32((r1 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x10u));
    (void)_cfg_sub_f(r1, 0x6u, N, Z, C, V);
    if (!C) { switch (r1) { case 0u: goto L_00368c04; case 1u: goto L_00368bdc; case 2u: goto L_00368be4; case 3u: goto L_00368bf0; case 4u: goto L_00368bf8; case 5u: goto L_00368c00; default: break; } }
    goto L_00368c04;
L_00368bcc:;
    r0 = _cfg_rd32((r4 + 0x24u));
    r1 = (~(0x0u));
    _cfg_wr32((r0 + (r5 << 2u)), r1);
    goto L_00368c04;
L_00368bdc:;
    _cfg_wr32((r0 + 0x2b4u), r10);
    goto L_00368c04;
L_00368be4:;
    _cfg_wr32((r0 + 0x2b0u), r10);
    _cfg_wr32((r0 + 0x2acu), r10);
    goto L_00368c04;
L_00368bf0:;
    _cfg_wr32((r0 + 0x2b0u), r10);
    goto L_00368c04;
L_00368bf8:;
    _cfg_wr32((r0 + 0x2d0u), r10);
    goto L_00368c04;
L_00368c00:;
    _cfg_wr32((r0 + 0x2a8u), r10);
L_00368c04:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r11, N, Z, C, V);
    if (N != V) { goto L_00368a1c; }
L_00368c10:;
    _cfg_wr32((r4 + 0x8u), r6);
    r0 = _cfg_rd32((r4 + 0x54u));
    r0 = _cfg_rd32((r0 + 0x18u));
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { goto L_00368c34; }
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    if (Z) { r0 = 0x80000002u; }
    if (!Z) { r0 = 0x1u; }
L_00368c34:;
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
};

extern "C" u32 __h18_call_0029705c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0029705c"); // 0x0029705c
extern "C" u32 __h18_call_00254810(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00254810"); // 0x00254810
// DECOMP_FUNC(0x00200488, 984)
extern "C" u32 __h18_lift_00200488(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_00200488");
extern "C" u32 __h18_lift_00200488(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r4 = 0x0u;
    r0 = 0x404444u;
    r6 = 0x446fe8u;
    r7 = 0x49f91cu;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0x14u);
    s[16] = s[0];
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    s[17] = s[2];
    r0 = _cfg_rd32((r0 + 0xcu));
    s[18] = 0x457a0000u;
    r5 = sp;
    _cfg_wr32((sp + 0xcu), r0);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = _cfg_rd32((r6 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r8 = 0x49e45cu; }
    if (!C || Z) { goto L_0020057c; }
L_002004d4:;
    r1 = ((r4 << 3u)) - (r4);
    r2 = _cfg_rd32((r6 + 0x18u));
    r0 = _cfg_rd32((r7 + 0x34cu));
    r1 = (r1) + ((r1 << 1u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r12 = (r2) + ((r1 << 3u));
    if (Z) { goto L_00200540; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00200508; }
    r0 = _cfg_rd8((r8 + r4));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_00200540; }
    goto L_0020056c;
L_00200508:;
    s[1] = _cfg_rd32((r12 + 0x8cu));
    s[0] = _cfg_rd32((r12 + 0x94u));
    s[2] = s[18];
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[17]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_00200540; }
    r0 = _cfg_rd8((r8 + r4));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0020056c; }
L_00200540:;
    r12 = (r12) + (0x5cu);
    r0 = (r4) & (0x3u);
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
    }
    s[9] = s[0];
    r0 = _cfg_rd32((r5 + (r0 << 2u)));
    s[11] = s[2];
    s[10] = s[1];
    r3 = r0;
    r2 = r3;
    r1 = r2;
    r0 = __h18_call_0029705c(r0, r1, r2, r3);
L_0020056c:;
    r0 = _cfg_rd32((r6 + 0x4u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { goto L_002004d4; }
L_0020057c:;
    r0 = _cfg_rd32((r6 + 0x8u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r8 = 0x49e65cu; }
    if (!C || Z) { goto L_0020063c; }
L_00200590:;
    r2 = ((r4 << 3u)) - (r4);
    r1 = _cfg_rd32((r6 + 0x1cu));
    r0 = _cfg_rd32((r7 + 0x34cu));
    r2 = (r2) + ((r2 << 1u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r12 = (r1) + ((r2 << 3u));
    if (Z) { goto L_002005fc; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_002005c4; }
    r0 = _cfg_rd8((r8 + r4));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002005fc; }
    goto L_0020062c;
L_002005c4:;
    s[1] = _cfg_rd32((r12 + 0x8cu));
    s[0] = _cfg_rd32((r12 + 0x94u));
    s[2] = s[18];
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[17]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_002005fc; }
    r0 = _cfg_rd8((r8 + r4));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0020062c; }
L_002005fc:;
    r1 = (r12) + (0x5cu);
    r0 = (r4) & (0x3u);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r1 = (r12) + (0x80u);
    r12 = (r12) + (0x74u);
    r0 = _cfg_rd32((r5 + (r0 << 2u)));
    { u32 _b = r1;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    s[8] = _cfg_rd32(_b + 8u);
    }
    r3 = r0;
    r2 = r3;
    { u32 _b = r12;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    s[11] = _cfg_rd32(_b + 8u);
    }
    r1 = r2;
    r0 = __h18_call_0029705c(r0, r1, r2, r3);
L_0020062c:;
    r0 = _cfg_rd32((r6 + 0x8u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!C) { goto L_00200590; }
L_0020063c:;
    r0 = _cfg_rd32((r6 + 0xcu));
    r8 = 0xff00ffu;
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r9 = 0x49e7dcu; }
    if (!C || Z) { goto L_00200708; }
L_00200654:;
    r1 = ((r5 << 3u)) - (r5);
    r2 = _cfg_rd32((r6 + 0x20u));
    r0 = _cfg_rd32((r7 + 0x34cu));
    r1 = (r1) + ((r1 << 1u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r4 = (r2) + ((r1 << 3u));
    if (Z) { goto L_002006c0; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_00200688; }
    r0 = _cfg_rd8((r9 + r5));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002006c0; }
    goto L_002006f8;
L_00200688:;
    s[1] = _cfg_rd32((r4 + 0x8cu));
    s[0] = _cfg_rd32((r4 + 0x94u));
    s[2] = s[18];
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[17]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[2], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z && (N == V)) { goto L_002006c0; }
    r0 = _cfg_rd8((r9 + r5));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002006f8; }
L_002006c0:;
    r1 = (r4) + (0x5cu);
    r0 = r8;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    r1 = (r4) + (0x68u);
    r0 = r8;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    r1 = (r4) + (0x74u);
    r4 = (r4) + (0x5cu);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = r8;
    { u32 _b = r4;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
L_002006f8:;
    r0 = _cfg_rd32((r6 + 0xcu));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!C) { goto L_00200654; }
L_00200708:;
    r0 = _cfg_rd32((r6 + 0x10u));
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (C && !Z) { r9 = 0x49e87cu; }
    if (!C || Z) { goto L_00200854; }
L_0020071c:;
    r0 = ((r5 << 3u)) - (r5);
    r1 = _cfg_rd32((r6 + 0x24u));
    r2 = _cfg_rd32((r7 + 0x34cu));
    r0 = (r0) + ((r0 << 1u));
    (void)_cfg_sub_f(r2, 0x1u, N, Z, C, V);
    r4 = (r1) + ((r0 << 3u));
    if (Z) { goto L_00200778; }
    (void)_cfg_sub_f(r2, 0x2u, N, Z, C, V);
    if (Z) { goto L_00200750; }
    r0 = _cfg_rd8((r9 + r5));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002007fc; }
    goto L_00200844;
L_00200750:;
    s[1] = _cfg_rd32((r4 + 0x8cu));
    s[0] = _cfg_rd32((r4 + 0x94u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[16]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[17]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[1]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[0]) * _cfg_f32(s[0])));
    s[0] = _cfg_u32(_cfg_sqrtf(_cfg_f32(s[1])));
    _cfg_vcmp_f(s[18], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z || (N != V)) { goto L_002007f0; }
L_00200778:;
    r1 = (r4) + (0x5cu);
    r0 = (~(0xff00u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    r1 = (r4) + (0x68u);
    r0 = (~(0xff00u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    r1 = (r4) + (0x74u);
    r0 = (~(0xff00u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    r1 = (r4) + (0x80u);
    r4 = (r4) + (0x5cu);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (~(0xff00u));
    { u32 _b = r4;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_00200844;
L_002007f0:;
    r0 = _cfg_rd8((r9 + r5));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_00200844; }
L_002007fc:;
    r1 = (r4) + (0x5cu);
    r0 = r8;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    r1 = (r4) + (0x68u);
    r0 = r8;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    r1 = (r4) + (0x74u);
    r0 = r8;
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    s[4] = _cfg_rd32(_b + 16u);
    s[5] = _cfg_rd32(_b + 20u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
    r1 = (r4) + (0x80u);
    r4 = (r4) + (0x5cu);
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = r8;
    { u32 _b = r4;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    r0 = __h18_call_00254810(r0, r1, r2, r3);
L_00200844:;
    r0 = _cfg_rd32((r6 + 0x10u));
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!C) { goto L_0020071c; }
L_00200854:;
    sp = (sp) + (0x14u);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    s[18] = _cfg_rd32(sp + 8u); s[19] = _cfg_rd32(sp + 12u);
    sp += 16u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}
;

// DECOMP_FUNC(0x00205020, 996)
extern "C" u32 __h18_lift_00205020(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00205020");
extern "C" u32 __h18_lift_00205020(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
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
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x564u));
    s[17] = 0x0u;
    s[16] = 0x3f800000u;
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    r9 = 0x1u;
    r7 = 0x0u;
    if (!C) { switch (r0) { case 0u: goto L_00205064; case 1u: goto L_002050b8; case 2u: goto L_00205204; case 3u: goto L_002052ec; case 4u: goto L_0020536c; default: break; } }
    goto L_002053f8;
L_00205064:;
    /* nop/hint */
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002053f8; }
    r0 = 0x403754u;
    r1 = 0x0u;
    r0 = __h18_call_002a0c54(r0, r1, r2, r3);
    r0 = 0x40373cu;
    _cfg_wr32((r4 + 0x558u), r7);
    r0 = __h18_call_00263e48(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x55cu), r0);
    r0 = 0x403724u;
    r0 = __h18_call_00263e48(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x560u), r0);
    r0 = 0x40370cu;
    r1 = 0x38u;
    r0 = __h18_call_0029a2d0(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x554u), r0);
    /* nop/hint */
    goto L_002053f8;
L_002050b8:;
    r0 = _cfg_rd32((r4 + 0x554u));
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x154u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002050dc; }
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002053f8; }
L_002050dc:;
    r0 = _cfg_rd32((r4 + 0x554u));
    _cfg_wr32((r4 + 0x570u), r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00205148; }
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_00205148; }
    r1 = 0x1u;
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_00254c6c(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[0] = s[17];
    r1 = _cfg_rd32((r4 + 0x570u));
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[0] = s[17];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002872a4(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[0] = s[16];
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0029bdb4(r0, r1, r2, r3);
L_00205148:;
    r0 = 0x0u;
    r0 = __h18_call_002a0790(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x570u));
    r1 = 0x0u;
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x55cu));
    _cfg_wr32((r4 + 0x558u), r0);
    r0 = __h18_call_002a06dc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x55cu));
    r1 = 0x151404u;
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32((r0 + 0x4cu), r1);
    _cfg_wr8((r0 + 0x58u), r9);
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x10cu);
    _cfg_wr8((r4 + 0x56cu), r9);
    r1 = _cfg_rd32((r4 + 0x558u));
    r6 = r0;
    r0 = __h18_call_002ae18c(r0, r1, r2, r3);
    r5 = (r4) + (0x400u);
    s[1] = s[16];
    s[0] = _cfg_rd32((r5 + 0x150u));
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002c1774(r0, r1, r2, r3);
    r3 = (r4) + (0x400u);
    r2 = (r4) + (0x400u);
    r3 = (r3) + (0x124u);
    r2 = (r2) + (0x118u);
    r1 = r6;
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002c20a8(r0, r1, r2, r3);
    r5 = (r5) + (0x130u);
    r1 = 0x1u;
    { u32 _b = r5;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002c1ffc(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00287990(r0, r1, r2, r3);
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r4 = (r4) + (0x400u);
    r4 = (r4) + (0x164u);
    r0 = 0x2u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
    goto L_002053f8;
L_00205204:;
    r8 = (r4) + (0x400u);
    r0 = _cfg_rd32((r4 + 0x558u));
    r8 = (r8) + (0x158u);
    r0 = __h18_call_0026394c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00205230; }
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002052ec; }
L_00205230:;
    r0 = _cfg_rd32((r4 + 0x554u));
    r6 = (r4) + (0x400u);
    r6 = (r6) + (0x154u);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002b2d48(r0, r1, r2, r3);
    s[18] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = _cfg_rd32(r6);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002f5070(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r4 + 0x570u));
    r5 = (r4) + (0x570u);
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x558u));
    r1 = 0x0u;
    r0 = __h18_call_0029c56c(r0, r1, r2, r3);
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[18])));
    _cfg_wr32(r5, r7);
    r0 = _cfg_rd32(r6);
    r1 = r7;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_002a5a54(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    r1 = 0x0u;
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x55cu));
    _cfg_wr32(r8, r0);
    r0 = __h18_call_002a06dc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    s[2] = s[17];
    r0 = (r4) + ((r0 << 2u));
    r0 = _cfg_rd32((r0 + 0x55cu));
    r5 = _cfg_rd32((r0 + 0x4u));
    r1 = (r5) + (0x44u);
    r0 = _cfg_rd32((r5 + 0x50u));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r1 = _cfg_rd32((r5 + 0x4cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x38u));
    r1 = (r4) + (0x400u);
    r1 = (r1) + (0x164u);
    _cfg_wr32((r5 + 0x3cu), r0);
    _cfg_wr32((r5 + 0x38u), s[0]);
    r0 = 0x3u;
    _cfg_wr8((r5 + 0x58u), r9);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r7);
    }
L_002052ec:;
    r0 = (r4) + (0x400u);
    r0 = (r0) + (0x10cu);
    r1 = _cfg_rd32((r4 + 0x558u));
    r6 = r0;
    r0 = __h18_call_002ae18c(r0, r1, r2, r3);
    r5 = (r4) + (0x400u);
    s[1] = s[16];
    s[0] = _cfg_rd32((r5 + 0x150u));
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002c1774(r0, r1, r2, r3);
    r3 = (r4) + (0x400u);
    r2 = (r4) + (0x400u);
    r3 = (r3) + (0x124u);
    r2 = (r2) + (0x118u);
    r1 = r6;
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002c20a8(r0, r1, r2, r3);
    r5 = (r5) + (0x130u);
    r1 = 0x1u;
    { u32 _b = r5;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    s[3] = _cfg_rd32(_b + 12u);
    }
    r0 = (r4) + (0x4u);
    r0 = __h18_call_002c1ffc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002053f8;
L_0020536c:;
    r0 = _cfg_rd32((r4 + 0x568u));
    r5 = (r4) + (0x400u);
    r5 = (r5) + (0x168u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002053e4; }
    r0 = _cfg_rd8((r4 + 0x56cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00205398; }
    r0 = _cfg_rd32((r4 + 0x558u));
    r1 = 0x0u;
    r0 = __h18_call_0029c56c(r0, r1, r2, r3);
L_00205398:;
    r5 = (r4) + (0x400u);
    r0 = _cfg_rd32((r4 + 0x55cu));
    r5 = (r5) + (0x15cu);
    r0 = __h18_call_002637b4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x560u));
    r6 = (r4) + (0x560u);
    r0 = __h18_call_002637b4(r0, r1, r2, r3);
    _cfg_wr32(r5, r7);
    r0 = 0x0u;
    _cfg_wr32(r6, r7);
    r0 = __h18_call_002a7604(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x554u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = __h18_call_002a7aa0(r0, r1, r2, r3); }
    _cfg_wr32((r4 + 0x558u), r7);
    _cfg_wr32((r4 + 0x554u), r7);
    r0 = (~(0x0u));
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
    sp += 32u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_002053e4:;
    r0 = _cfg_rd32((r4 + 0x554u));
    r0 = __h18_call_00152af8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x568u));
    r0 = (r0) + (0x1u);
    _cfg_wr32(r5, r0);
L_002053f8:;
    r0 = 0x0u;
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
    sp += 32u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x00124714, 1000)
extern "C" u32 __h18_lift_00124714(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00124714");
extern "C" u32 __h18_lift_00124714(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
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
    r0 = 0x4dad60u;
    r10 = 0x200002u;
    sp -= 16u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    sp = (sp) - (0xcu);
    r9 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_001249d4; }
    r11 = 0x1u;
    s[19] = 0x3f800000u;
    s[18] = 0x0u;
L_00124740:;
    r7 = _cfg_rd32((r9 + 0x8u));
    r9 = _cfg_rd32((r9 + 0x18u));
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (Z) { goto L_001249cc; }
    r0 = _cfg_rd32(r7);
    _cfg_logic_f((r0) & (r10), N, Z);
    if (Z) { goto L_00124764; }
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (Z) { goto L_001249cc; }
L_00124764:;
    r5 = _cfg_rd32((r7 + 0x8u));
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (Z) { goto L_001248dc; }
    r0 = (r5) + (0x40u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[19]));
    _cfg_vcmp_f(s[1], s[18], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    _cfg_wr32((r5 + 0x40u), s[0]);
    if (Z) { goto L_001247a0; }
    s[16] = _cfg_u32(_cfg_f32(s[0]) / _cfg_f32(s[1]));
    r0 = s[16];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (Z || (N != V)) { goto L_001247a4; }
L_001247a0:;
    s[16] = s[19];
L_001247a4:;
    r0 = _cfg_rd32((r5 + 0x2cu));
    r1 = 0x0u;
    r2 = _cfg_rd32((r0 + 0x228u));
    s[17] = _cfg_u32(_cfg_f32(s[19]) - _cfg_f32(s[16]));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { r4 = 0x0u; }
    if (Z) { goto L_001247d8; }
    r2 = _cfg_rd32((r0 + 0x28u));
    r0 = _cfg_rd32((r0 + 0x22cu));
    r3 = _cfg_rd32((r2 + 0x28u));
    r2 = _cfg_rd32((r2 + 0x1cu));
    r0 = r1 + (r0 * r3);
    r4 = _cfg_rd32((r2 + (r0 << 2u)));
L_001247d8:;
    r6 = 0x4722a0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001248dc; }
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x8u));
    r0 = r4;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
L_001247f4:;
    (void)_cfg_sub_f(r0, r6, N, Z, C, V);
    if (!Z) { goto L_001248ac; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_001248dc; }
    r0 = s[16];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x24u));
    if (N != V) { goto L_001248bc; }
    s[0] = s[18];
    _cfg_wr32(r0, s[16]);
    r0 = _cfg_rd32((r4 + 0x34u));
    r1 = 0x0u;
    _cfg_wr32(r0, s[16]);
    r0 = _cfg_rd32((r4 + 0x24u));
    _cfg_wr32((r0 + 0x4u), s[0]);
    r0 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32((r0 + 0x4u), s[0]);
    _cfg_wr8((r4 + 0x41u), r11);
    r2 = _cfg_rd32((r5 + 0x50u));
    r6 = _cfg_rd32((r5 + 0x4cu));
    _cfg_wr32((r5 + 0x50u), r1);
    _cfg_wr32((r5 + 0x4cu), r2);
    r0 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr32(r0, r2);
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r0 + 0x4u), r1);
    if (Z) { goto L_00124888; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32(r0);
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = _cfg_rd32((r6 + 0x4u));
    r1 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r1 + 0xcu));
    r1 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00124888:;
    r0 = _cfg_rd32(r5);
    r0 = (r0) & ~(0x1u);
    _cfg_wr32(r5, r0);
    r1 = _cfg_rd32((r5 + 0x38u));
    r0 = r5;
    r0 = __h18_call_0014ec68(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_001248dc;
L_001248ac:;
    r0 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001247f4; }
    goto L_001248dc;
L_001248bc:;
    _cfg_wr32(r0, s[17]);
    r0 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32(r0, s[17]);
    r0 = _cfg_rd32((r4 + 0x24u));
    _cfg_wr32((r0 + 0x4u), s[16]);
    r0 = _cfg_rd32((r4 + 0x34u));
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr8((r4 + 0x41u), r11);
L_001248dc:;
    r0 = r5;
    r0 = __h18_call_002b2d48(r0, r1, r2, r3);
    _cfg_vcmp_f(s[0], s[18], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { goto L_00124928; }
    { u32 _a = (r5 + 0xa0u); u32 _wb = (r5 + 0xa0u); r0 = _cfg_rd32(_a); r5 = _wb; }
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_00124928; }
L_00124900:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = (r4) + ((r4 << 1u));
    { u32 _a = (r0 + (r1 << 2u)); u32 _wb = (r0 + (r1 << 2u)); r1 = _cfg_rd32(_a); r0 = _wb; }
    _cfg_logic_f((r1) & (0x2u), N, Z);
    if (!Z) { r0 = _cfg_rd32((r0 + 0x8u)); }
    if (!Z) { r0 = __h18_call_002b2cec(r0, r1, r2, r3); }
    r0 = _cfg_rd32(r5);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_00124900; }
L_00124928:;
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((r7 + 0x8u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001249cc; }
    r1 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd32((r7 + 0x18u)); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001249cc; }
    r0 = _cfg_rd32((r0 + 0x28u));
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (Z || (N != V)) { goto L_001249cc; }
L_0012495c:;
    r0 = _cfg_rd32((r7 + 0x18u));
    r1 = ((r6 << 3u)) - (r6);
    r4 = 0x0u;
    r5 = (r0) + ((r1 << 2u));
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!C || Z) { goto L_001249a4; }
L_00124978:;
    r0 = _cfg_rd32(r5);
    r1 = (r4) + ((r4 << 5u));
    r3 = r4;
    r0 = (r0) + ((r1 << 2u));
    r2 = r6;
    r1 = r7;
    r0 = __h18_call_00138c30(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x4u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (C && !Z) { goto L_00124978; }
L_001249a4:;
    r0 = _cfg_rd32((r7 + 0x8u));
    r2 = sp;
    r1 = r6;
    r0 = __h18_call_002b2ccc(r0, r1, r2, r3);
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    }
    r0 = (r5) + (0x8u);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    if (N != V) { goto L_0012495c; }
L_001249cc:;
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00124740; }
L_001249d4:;
    r0 = 0x4dad60u;
    r4 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00124a18; }
L_001249e4:;
    r0 = _cfg_rd32((r4 + 0x8u));
    r4 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00124a10; }
    r1 = _cfg_rd32(r0);
    _cfg_logic_f((r1) & (r10), N, Z);
    if (Z) { goto L_00124a08; }
    _cfg_logic_f((r1) & (0x8u), N, Z);
    if (Z) { goto L_00124a10; }
L_00124a08:;
    /* nop/hint */
    r0 = __h18_call_00138b38(r0, r1, r2, r3);
L_00124a10:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001249e4; }
L_00124a18:;
    r8 = 0x4dad6cu;
    r7 = 0x0u;
    r4 = _cfg_rd32(r8);
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { r9 = 0x4dadb0u; }
    if (Z) { goto L_00124ac4; }
L_00124a30:;
    r5 = _cfg_rd32((r4 + 0x8u));
    r6 = _cfg_rd32((r4 + 0x18u));
    r0 = _cfg_rd32((r5 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00124abc; }
    r0 = __h18_call_001384b8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00124abc; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = sp;
    r0 = __h18_call_00138330(r0, r1, r2, r3);
    r1 = _cfg_rd32(sp);
    /* nop/hint */
    r0 = __h18_call_002b2b78(r0, r1, r2, r3);
    r1 = _cfg_rd32((r5 + 0x8u));
    _cfg_wr32((r1 + 0x4u), r0);
    r0 = _cfg_rd32((r5 + 0x8u));
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = ((r1) & 0xFFFFu);
    r0 = __h18_call_002a9498(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_002b2928(r0, r1, r2, r3);
    r1 = r4;
    r0 = r8;
    r0 = __h18_call_002b288c(r0, r1, r2, r3);
    r0 = 0x4dad60u;
    r2 = 0x0u;
    r1 = r5;
    r0 = __h18_call_002b2814(r0, r1, r2, r3);
    r0 = _cfg_rd32((r9 + 0x78u));
    r7 = (r7) + (0x1u);
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z || (N != V)) { goto L_00124ac4; }
L_00124abc:;
    r4 = r6; _cfg_logic_f(r4, N, Z);
    if (!Z) { goto L_00124a30; }
L_00124ac4:;
    sp = (sp) + (0xcu);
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x00259018, 1032)
extern "C" u32 __h18_lift_00259018(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_00259018");
extern "C" u32 __h18_lift_00259018(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[312];
    _cfg_zero_sp(sp_buf, 312u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 312));
    bool N = false, Z = false, C = false, V = false;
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
    r0 = _cfg_sub_f(r1, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    r5 = r4;
    r10 = r3;
    r6 = _cfg_rd32((sp + 0x38u));
    if (N == V) { goto L_00259040; }
    r0 = __h18_call_002b66ec(r0, r1, r2, r3);
    r4 = r0;
    goto L_00259080;
L_00259040:;
    /* nop */
    r0 = __h18_call_002a89e4(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop */
    if (Z) { goto L_00259298; }
    r1 = 0xau;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00259298; }
    r1 = 0x2u;
    r0 = r5;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00259298; }
L_00259080:;
    r7 = 0x0u;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r9 = 0x1u;
    r8 = r7;
    if (Z) { goto L_002590b0; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r7 = _cfg_rd16s((r4 + 0x1cu)); }
    if (Z) { goto L_002590b0; }
    r0 = r4;
    r0 = __h18_call_00262664(r0, r1, r2, r3);
    r7 = r0;
L_002590b0:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    if (Z) { goto L_002590d4; }
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r8 = _cfg_rd16s((r5 + 0xeu)); }
    if (Z) { goto L_002590d4; }
    r0 = r5;
    r0 = __h18_call_00269e54(r0, r1, r2, r3);
    r8 = r0;
L_002590d4:;
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_001ad3bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00259260; }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r11 = 0x1u;
    if (Z) { goto L_002591b0; }
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = _cfg_rd8((r0 + 0x23u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_00259414; }
    r0 = 0x1u;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00259414; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_00259144; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002593e4; }
    r0 = 0x3u;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00259194; }
L_0025913c:;
    _cfg_wr32(r6, r11);
    goto L_002593e4;
L_00259144:;
    r0 = 0x2u;
    r0 = __h18_call_00262648(r0, r1, r2, r3);
    r0 = 0x3u;
    /* nop */
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r4 + 0x2au)); }
    if (!Z) { r0 = (r0) + (0x1u); }
    if (!Z) { goto L_00259180; }
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r7)));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32(sp);
    r0 = __h18_call_00262498(r0, r1, r2, r3);
    r1 = _cfg_rd16((r4 + 0x2au));
    r0 = (r0) + (r1);
L_00259180:;
    _cfg_wr16((r4 + 0x2au), r0);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { _cfg_wr16((r4 + 0x2au), r11); }
    goto L_002593e4;
L_00259194:;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r7)));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32(sp);
    r0 = __h18_call_00262498(r0, r1, r2, r3);
    _cfg_wr32(r6, r0);
    /* nop */
    goto L_002593e4;
L_002591b0:;
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00259414; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025920c; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002593e4; }
    r1 = 0x3u;
    r0 = r5;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_0025913c; }
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r8)));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32(sp);
    r0 = __h18_call_00262498(r0, r1, r2, r3);
    _cfg_wr32(r6, r0);
    /* nop */
    goto L_002593e4;
L_0025920c:;
    r1 = 0x2u;
    r0 = r5;
    r0 = __h18_call_00263194(r0, r1, r2, r3);
    r1 = 0x3u;
    r0 = r5;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd16((r5 + 0x2au)); }
    if (!Z) { r0 = (r0) + (0x1u); }
    if (!Z) { goto L_0025924c; }
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r8)));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32(sp);
    r0 = __h18_call_00262498(r0, r1, r2, r3);
    r1 = _cfg_rd16((r5 + 0x2au));
    r0 = (r0) + (r1);
L_0025924c:;
    _cfg_wr16((r5 + 0x2au), r0);
    r0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { _cfg_wr16((r5 + 0x2au), r11); }
    goto L_002593e4;
L_00259260:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (Z) { goto L_00259280; }
    r0 = 0x1u;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (!Z) { goto L_00259298; }
    goto L_002592c8;
L_00259280:;
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002592a4; }
L_00259298:;
    sp = (sp) + (0x10u);
    r0 = 0x1u;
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
L_002592a4:;
    r1 = _cfg_rd16((r5 + 0x44u));
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_0032b4ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_00259388; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00259384; }
    goto L_00259378;
L_002592c8:;
    r1 = _cfg_rd16((r4 + 0x72u));
    r0 = _cfg_rd32((sp + 0x8u));
    r0 = __h18_call_0032b4ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_002592f0; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { r0 = ((r0) & 0xFFFFu); }
    if (Z) { r0 = __h18_call_00262648(r0, r1, r2, r3); }
    r9 = 0x0u;
L_002592f0:;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r7)));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32(sp);
    r0 = __h18_call_00262498(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    /* nop */
    if (Z) { goto L_0025935c; }
    r0 = 0x3u;
    r0 = __h18_call_00295fac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16s((r4 + 0x2au));
    if (!Z) { r5 = 0x1u; }
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (N == V) { goto L_0025935c; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025934c; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002593e4; }
    r0 = (r7) - (r0);
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (!Z && (N == V)) { r5 = r0; }
    _cfg_wr32(r6, r5);
    goto L_002593e4;
L_0025934c:;
    r0 = (r0) + (r5);
    r9 = 0x0u;
    _cfg_wr16((r4 + 0x2au), r0);
    goto L_00259364;
L_0025935c:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00259414; }
L_00259364:;
    r0 = _cfg_rd16s((r4 + 0x2au));
    (void)_cfg_sub_f(r0, r7, N, Z, C, V);
    if (Z || (N != V)) { r7 = r0; }
    _cfg_wr16((r4 + 0x2au), r7);
    goto L_00259414;
L_00259378:;
    r1 = ((r0) & 0xFFFFu);
    r0 = r5;
    r0 = __h18_call_00263194(r0, r1, r2, r3);
L_00259384:;
    r9 = 0x0u;
L_00259388:;
    r1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r8)));
    r0 = _cfg_rd32((sp + 0x8u));
    r2 = _cfg_rd32(sp);
    r0 = __h18_call_00262498(r0, r1, r2, r3);
    r4 = r0; _cfg_logic_f(r4, N, Z);
    /* nop */
    if (Z) { goto L_002593fc; }
    r1 = 0x3u;
    r0 = r5;
    r0 = __h18_call_0029ee4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = _cfg_rd16s((r5 + 0x2au));
    if (!Z) { r4 = 0x1u; }
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (N == V) { goto L_002593fc; }
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (Z) { goto L_002593ec; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_002593e4; }
    r0 = (r8) - (r0);
    (void)_cfg_sub_f(r4, r0, N, Z, C, V);
    if (!Z && (N == V)) { r4 = r0; }
    _cfg_wr32(r6, r4);
L_002593e4:;
    r9 = 0x0u;
    goto L_00259414;
L_002593ec:;
    r0 = (r0) + (r4);
    r9 = 0x0u;
    _cfg_wr16((r5 + 0x2au), r0);
    goto L_00259404;
L_002593fc:;
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    if (!Z) { goto L_00259414; }
L_00259404:;
    r0 = _cfg_rd16s((r5 + 0x2au));
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (Z || (N != V)) { r8 = r0; }
    _cfg_wr16((r5 + 0x2au), r8);
L_00259414:;
    sp = (sp) + (0x10u);
    r0 = r9;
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
};

// DECOMP_FUNC(0x0025884c, 1036)
extern "C" __attribute__((naked)) void camp_func_0025884c() {
    asm volatile(
        ".arm\n"
        ".hword 0x40f0, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x1000, 0xe3a0, 0x8b02, 0xed2d\n"
        ".hword 0xd054, 0xe24d, 0x0008, 0xe590\n"
        ".hword 0x7275, 0xeb02, 0x0008, 0xe595\n"
        ".hword 0x8aee, 0xeddf, 0x2aee, 0xeddf\n"
        ".hword 0x8aea, 0xed9f, 0x000c, 0xe590\n"
        ".hword 0x3aec, 0xeddf, 0x73b0, 0xe59f\n"
        ".hword 0x3000, 0xe3a0, 0x0a06, 0xed90\n"
        ".hword 0x0a05, 0xedd0, 0x8a03, 0xed8d\n"
        ".hword 0x1ac0, 0xeeb8, 0x0ae0, 0xeef8\n"
        ".hword 0x8a04, 0xed8d, 0x8a06, 0xed8d\n"
        ".hword 0x8a08, 0xed8d, 0x8a0a, 0xed8d\n"
        ".hword 0x8a0b, 0xed8d, 0x8a0e, 0xed8d\n"
        ".hword 0x8a0f, 0xed8d, 0x0ada, 0xed9f\n"
        ".hword 0x3a41, 0xeeb1, 0x1aa0, 0xeec8\n"
        ".hword 0x0040, 0xe28d, 0x2003, 0xe1a0\n"
        ".hword 0x1008, 0xe28d, 0x2a83, 0xee88\n"
        ".hword 0x3aa2, 0xee21, 0x1ae1, 0xee60\n"
        ".hword 0x2a22, 0xee62, 0x0a42, 0xee61\n"
        ".hword 0x3a02, 0xed8d, 0x1a05, 0xedcd\n"
        ".hword 0x2a07, 0xedcd, 0x0a09, 0xedcd\n"
        ".hword 0x0a0c, 0xed8d, 0x3a0d, 0xedcd\n"
        ".hword 0x8a02, 0xec80, 0x0000, 0xe597\n"
        ".hword 0xab14, 0xeb03, 0x4000, 0xe597\n"
        ".hword 0x2000, 0xe3a0, 0x1007, 0xe3a0\n"
        ".hword 0x0006, 0xe3a0, 0xb5a1, 0xeb01\n"
        ".hword 0x4a01, 0xe284, 0x4fab, 0xe284\n"
        ".hword 0x6000, 0xe3a0, 0x1000, 0xe594\n"
        ".hword 0x2001, 0xe281, 0x3101, 0xe084\n"
        ".hword 0x1008, 0xe593, 0x3102, 0xe084\n"
        ".hword 0x2000, 0xe584, 0x0008, 0xe583\n"
        ".hword 0x2018, 0xe5d4, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0x6018, 0xe5c4, 0x0a48, 0xeeb0\n"
        ".hword 0x4000, 0xe597, 0x0006, 0xe3a0\n"
        ".hword 0xb7b0, 0xeb00, 0x4a01, 0xe284\n"
        ".hword 0x4f9b, 0xe284, 0x1000, 0xe594\n"
        ".hword 0x2001, 0xe281, 0x3101, 0xe084\n"
        ".hword 0x1008, 0xe593, 0x3102, 0xe084\n"
        ".hword 0x2000, 0xe584, 0x0008, 0xe583\n"
        ".hword 0x2018, 0xe5d4, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0x6018, 0xe5c4, 0x4000, 0xe597\n"
        ".hword 0x1001, 0xe3a0, 0x0005, 0xe3a0\n"
        ".hword 0xb56e, 0xeb01, 0x4a01, 0xe284\n"
        ".hword 0x4f93, 0xe284, 0x1000, 0xe594\n"
        ".hword 0x2001, 0xe281, 0x3101, 0xe084\n"
        ".hword 0x1008, 0xe593, 0x3102, 0xe084\n"
        ".hword 0x2000, 0xe584, 0x0008, 0xe583\n"
        ".hword 0x2018, 0xe5d4, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0x6018, 0xe5c4, 0x3001, 0xe3a0\n"
        ".hword 0x4000, 0xe597, 0x2003, 0xe1a0\n"
        ".hword 0x1003, 0xe1a0, 0x0003, 0xe1a0\n"
        ".hword 0x92e4, 0xebff, 0x4a01, 0xe284\n"
        ".hword 0x4fa3, 0xe284, 0x1000, 0xe594\n"
        ".hword 0x2001, 0xe281, 0x3101, 0xe084\n"
        ".hword 0x1008, 0xe593, 0x3102, 0xe084\n"
        ".hword 0x2000, 0xe584, 0x0008, 0xe583\n"
        ".hword 0x2018, 0xe5d4, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0x6018, 0xe5c4, 0x0004, 0xe595\n"
        ".hword 0x1a76, 0xeddf, 0x1a76, 0xed9f\n"
        ".hword 0x0010, 0xe590, 0x8a13, 0xed8d\n"
        ".hword 0x8a14, 0xed8d, 0x12f0, 0xe1d0\n"
        ".hword 0x1000, 0xe261, 0x1a10, 0xee00\n"
        ".hword 0x0ac0, 0xeeb8, 0x0a00, 0xee38\n"
        ".hword 0x0a12, 0xed8d, 0x1008, 0xe595\n"
        ".hword 0x100c, 0xe591, 0x0a06, 0xedd1\n"
        ".hword 0x0ae0, 0xeef8, 0x0ae1, 0xee70\n"
        ".hword 0x0a13, 0xedcd, 0x1008, 0xe595\n"
        ".hword 0x02b4, 0xe1d0, 0x100c, 0xe591\n"
        ".hword 0x1014, 0xe591, 0x0000, 0xe041\n"
        ".hword 0x0a90, 0xee00, 0x1000, 0xe3a0\n"
        ".hword 0x0ae0, 0xeef8, 0x0a81, 0xee60\n"
        ".hword 0x0ae0, 0xeefd, 0x0ae0, 0xeef8\n"
        ".hword 0x0a20, 0xee30, 0x0a12, 0xed8d\n"
        ".hword 0x0004, 0xe595, 0x187f, 0xeb06\n"
        ".hword 0x2001, 0xe3a0, 0x2000, 0xe58d\n"
        ".hword 0xc004, 0xe595, 0x0a68, 0xeeb0\n"
        ".hword 0x1000, 0xe1a0, 0x3000, 0xe3e0\n"
        ".hword 0x2048, 0xe28d, 0x000c, 0xe1a0\n"
        ".hword 0x959f, 0xebff, 0x0000, 0xe597\n"
        ".hword 0x4a01, 0xe280, 0x4fa3, 0xe284\n"
        ".hword 0x0000, 0xe594, 0x1100, 0xe084\n"
        ".hword 0x0001, 0xe240, 0x1008, 0xe591\n"
        ".hword 0x0000, 0xe584, 0x0100, 0xe084\n"
        ".hword 0x2018, 0xe5d4, 0x0008, 0xe590\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0002, 0x0a00, 0x101c, 0xe594\n"
        ".hword 0xff31, 0xe12f, 0x6018, 0xe5c4\n"
        ".hword 0x0000, 0xe597, 0x4a01, 0xe280\n"
        ".hword 0x4f9b, 0xe284, 0x0000, 0xe594\n"
        ".hword 0x1100, 0xe084, 0x0001, 0xe240\n"
        ".hword 0x1008, 0xe591, 0x0000, 0xe584\n"
        ".hword 0x0100, 0xe084, 0x2018, 0xe5d4\n"
        ".hword 0x0008, 0xe590, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0x6018, 0xe5c4, 0x0000, 0xe597\n"
        ".hword 0x4a01, 0xe280, 0x4f93, 0xe284\n"
        ".hword 0x0000, 0xe594, 0x1100, 0xe084\n"
        ".hword 0x0001, 0xe240, 0x1008, 0xe591\n"
        ".hword 0x0000, 0xe584, 0x0100, 0xe084\n"
        ".hword 0x2018, 0xe5d4, 0x0008, 0xe590\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0002, 0x0a00, 0x101c, 0xe594\n"
        ".hword 0xff31, 0xe12f, 0x6018, 0xe5c4\n"
        ".hword 0x0000, 0xe597, 0x4a01, 0xe280\n"
        ".hword 0x4fab, 0xe284, 0x0000, 0xe594\n"
        ".hword 0x1100, 0xe084, 0x0001, 0xe240\n"
        ".hword 0x1008, 0xe591, 0x0000, 0xe584\n"
        ".hword 0x0100, 0xe084, 0x2018, 0xe5d4\n"
        ".hword 0x0008, 0xe590, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0x6018, 0xe5c4, 0x0000, 0xe597\n"
        ".hword 0xa3d2, 0xeb01, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0007, 0xea00\n"
        ".hword 0x0000, 0x0000, 0x0000, 0xbf80\n"
        ".hword 0x0000, 0x3f80, 0x0000, 0x4000\n"
        ".hword 0x0000, 0x8000, 0xea00, 0x0044\n"
        ".hword 0x0000, 0x430f, 0x0000, 0x3f00\n"
        ".hword 0x0000, 0xe597, 0xa39b, 0xeb01\n"
        ".hword 0xd054, 0xe28d, 0x8b02, 0xecbd\n"
        ".hword 0x80f0, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x0012ecdc, 1040)
extern "C" __attribute__((naked)) void engine_func_0012ecdc() {
    asm volatile(
        ".arm\n"
        ".hword 0x4fff, 0xe92d, 0x0000, 0xe351\n"
        ".hword 0xd024, 0xe24d, 0x4000, 0xe1a0\n"
        ".hword 0x8002, 0xe1a0, 0x0004, 0x0a00\n"
        ".hword 0x0000, 0xe591, 0x2129, 0xe3a0\n"
        ".hword 0x0000, 0xe1d2, 0x7001, 0x01a0\n"
        ".hword 0x0000, 0x0a00, 0x7000, 0xe3a0\n"
        ".hword 0x0030, 0xe59d, 0x2004, 0xe3a0\n"
        ".hword 0x1fa7, 0xe3a0, 0x0000, 0xe590\n"
        ".hword 0x3008, 0xe590, 0x0030, 0xe59d\n"
        ".hword 0xff33, 0xe12f, 0x0000, 0xe58d\n"
        ".hword 0x00b4, 0xe597, 0x10bc, 0xe597\n"
        ".hword 0xa000, 0xe3a0, 0x20ff, 0xe200\n"
        ".hword 0x0000, 0xe351, 0x00bc, 0xe287\n"
        ".hword 0x1000, 0x1081, 0x100a, 0x01a0\n"
        ".hword 0x0000, 0xe352, 0x0000, 0xe3a0\n"
        ".hword 0x0007, 0x0a00, 0x0001, 0xe352\n"
        ".hword 0x000a, 0x0a00, 0x0002, 0xe352\n"
        ".hword 0x0030, 0x059d, 0x3d2d, 0x0b00\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x0006, 0xea00, 0x0030, 0xe59d\n"
        ".hword 0x3df5, 0xeb00, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0001, 0xea00\n"
        ".hword 0x0030, 0xe59d, 0x3e1d, 0xeb00\n"
        ".hword 0x6000, 0xe1a0, 0x00ff, 0xe3c5\n"
        ".hword 0xb001, 0xe380, 0x00b8, 0xe597\n"
        ".hword 0x10c0, 0xe597, 0x20ff, 0xe200\n"
        ".hword 0x0000, 0xe351, 0x00c0, 0xe287\n"
        ".hword 0x1000, 0x1081, 0x100a, 0x01a0\n"
        ".hword 0x0000, 0xe352, 0x0000, 0xe3a0\n"
        ".hword 0x0007, 0x0a00, 0x0001, 0xe352\n"
        ".hword 0x000a, 0x0a00, 0x0002, 0xe352\n"
        ".hword 0x0030, 0x059d, 0x3df1, 0x0b00\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x0006, 0xea00, 0x0030, 0xe59d\n"
        ".hword 0x3fce, 0xeb00, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0001, 0xea00\n"
        ".hword 0x0030, 0xe59d, 0x3faf, 0xeb00\n"
        ".hword 0x5000, 0xe1a0, 0x00ff, 0xe3c8\n"
        ".hword 0x1001, 0xe3a0, 0x0001, 0xe180\n"
        ".hword 0x000c, 0xe58d, 0x0000, 0xe59d\n"
        ".hword 0x9000, 0xe3a0, 0x0000, 0xe350\n"
        ".hword 0x7000, 0x01a0, 0x0021, 0x0a00\n"
        ".hword 0x5018, 0xe58d, 0x2010, 0xe28d\n"
        ".hword 0xb014, 0xe5cd, 0x3004, 0xe28d\n"
        ".hword 0x101c, 0xe5cd, 0x6010, 0xe58d\n"
        ".hword 0x2000, 0xe58d, 0x1018, 0xe28d\n"
        ".hword 0x0402, 0xe883, 0x500a, 0xe1a0\n"
        ".hword 0x1030, 0xe59d, 0x9001, 0xe3a0\n"
        ".hword 0x6005, 0xe1a0, 0x0a31, 0xed97\n"
        ".hword 0x3008, 0xe1a0, 0x2007, 0xe1a0\n"
        ".hword 0x42d1, 0xeb00, 0x7000, 0xe1a0\n"
        ".hword 0x0010, 0xe59d, 0x0000, 0xe350\n"
        ".hword 0x000c, 0x0a00, 0x0014, 0xe5dd\n"
        ".hword 0x8010, 0xe59d, 0x0000, 0xe350\n"
        ".hword 0x0008, 0x0a00, 0x0000, 0xe598\n"
        ".hword 0x1000, 0xe590, 0x0008, 0xe1a0\n"
        ".hword 0xff31, 0xe12f, 0x0004, 0xe598\n"
        ".hword 0x1000, 0xe590, 0x200c, 0xe591\n"
        ".hword 0x1008, 0xe1a0, 0xff32, 0xe12f\n"
        ".hword 0x0000, 0xe359, 0x0018, 0x159d\n"
        ".hword 0x0000, 0x1350, 0x000c, 0x0a00\n"
        ".hword 0x001c, 0xe5dd, 0x8018, 0xe59d\n"
        ".hword 0x0000, 0xe350, 0x0008, 0x0a00\n"
        ".hword 0x0000, 0xe598, 0x1000, 0xe590\n"
        ".hword 0x0008, 0xe1a0, 0xff31, 0xe12f\n"
        ".hword 0x0004, 0xe598, 0x1000, 0xe590\n"
        ".hword 0x200c, 0xe591, 0x1008, 0xe1a0\n"
        ".hword 0xff32, 0xe12f, 0x0000, 0xe597\n"
        ".hword 0x1030, 0xe59d, 0x2024, 0xe590\n"
        ".hword 0x0007, 0xe1a0, 0xff32, 0xe12f\n"
        ".hword 0x0000, 0xe354, 0x0056, 0x0a00\n"
        ".hword 0x000c, 0xe594, 0x1007, 0xe1a0\n"
        ".hword 0x0000, 0xe350, 0x0005, 0x0a00\n"
        ".hword 0x0001, 0xe150, 0x0050, 0x0a00\n"
        ".hword 0x01b4, 0xeb06, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x004c, 0x1a00\n"
        ".hword 0x000c, 0xe597, 0x9007, 0xe1a0\n"
        ".hword 0x0000, 0xe350, 0x0048, 0x1a00\n"
        ".hword 0x101c, 0xe284, 0x3018, 0xe594\n"
        ".hword 0x0006, 0xe891, 0x0001, 0xe3a0\n"
        ".hword 0x3003, 0xe041, 0x1103, 0xe3c2\n"
        ".hword 0x0143, 0xe151, 0x0037, 0xca00\n"
        ".hword 0x0000, 0xe351, 0x8081, 0x11a0\n"
        ".hword 0x8001, 0x03a0, 0x1103, 0xe3c2\n"
        ".hword 0x0008, 0xe151, 0x0031, 0xaa00\n"
        ".hword 0x0014, 0xe594, 0x0000, 0xe350\n"
        ".hword 0x0002, 0x0a00, 0x0103, 0xe202\n"
        ".hword 0x0101, 0xe350, 0x0001, 0x0a00\n"
        ".hword 0x000a, 0xe1a0, 0x002f, 0xea00\n"
        ".hword 0x0014, 0xe594, 0x1108, 0xe1a0\n"
        ".hword 0x2000, 0xe590, 0x3008, 0xe592\n"
        ".hword 0x2020, 0xe3a0, 0xff33, 0xe12f\n"
        ".hword 0xa000, 0xe1a0, 0x0018, 0xe284\n"
        ".hword 0x1000, 0xe3a0, 0x0005, 0xe890\n"
        ".hword 0x1000, 0xe58d, 0x0002, 0xe150\n"
        ".hword 0x100a, 0x11a0, 0x000b, 0x0a00\n"
        ".hword 0x0000, 0xe351, 0xc000, 0x1590\n"
        ".hword 0x0004, 0xe280, 0xc000, 0x1581\n"
        ".hword 0x0002, 0xe150, 0x1004, 0xe281\n"
        ".hword 0xfff8, 0x1aff, 0x001c, 0xe594\n"
        ".hword 0x1018, 0xe594, 0x0001, 0xe040\n"
        ".hword 0x0140, 0xe1a0, 0x0000, 0xe58d\n"
        ".hword 0x1018, 0xe594, 0x0000, 0xe351\n"
        ".hword 0x0003, 0x0a00, 0x0014, 0xe594\n"
        ".hword 0x2000, 0xe590, 0x200c, 0xe592\n"
        ".hword 0xff32, 0xe12f, 0x0000, 0xe59d\n"
        ".hword 0x0100, 0xe08a, 0x001c, 0xe584\n"
        ".hword 0xa018, 0xe584, 0x0020, 0xe594\n"
        ".hword 0x0103, 0xe200, 0x0008, 0xe180\n"
        ".hword 0x0020, 0xe584, 0x0001, 0xe3a0\n"
        ".hword 0x101c, 0xe594, 0x0000, 0xe351\n"
        ".hword 0x9000, 0x1581, 0x101c, 0xe594\n"
        ".hword 0x1004, 0xe281, 0x101c, 0xe584\n"
        ".hword 0x0000, 0xe350, 0x0010, 0x1594\n"
        ".hword 0x000c, 0x1589, 0x0000, 0xe355\n"
        ".hword 0x000c, 0x0a00, 0x000c, 0xe59d\n"
        ".hword 0x0070, 0xe6af, 0x0000, 0xe350\n"
        ".hword 0x0008, 0x0a00, 0x0000, 0xe595\n"
        ".hword 0x1000, 0xe590, 0x0005, 0xe1a0\n"
        ".hword 0xff31, 0xe12f, 0x0004, 0xe595\n"
        ".hword 0x1000, 0xe590, 0x200c, 0xe591\n"
        ".hword 0x1005, 0xe1a0, 0xff32, 0xe12f\n"
        ".hword 0x0000, 0xe356, 0x007b, 0x16af\n"
        ".hword 0x0000, 0x1350, 0x0008, 0x0a00\n"
        ".hword 0x0000, 0xe596, 0x1000, 0xe590\n"
        ".hword 0x0006, 0xe1a0, 0xff31, 0xe12f\n"
        ".hword 0x0004, 0xe596, 0x1000, 0xe590\n"
        ".hword 0x200c, 0xe591, 0x1006, 0xe1a0\n"
        ".hword 0xff32, 0xe12f, 0xd034, 0xe28d\n"
        ".hword 0x0007, 0xe1a0, 0x8ff0, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x00347d74, 1044)
extern "C" __attribute__((naked)) void ui_func_00347d74() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff0, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x83ac, 0xe59f, 0x8b04, 0xed2d\n"
        ".hword 0xd064, 0xe24d, 0x0060, 0xe590\n"
        ".hword 0x1014, 0xe594, 0x8ae5, 0xed9f\n"
        ".hword 0x8ae3, 0xeddf, 0x0a02, 0xed90\n"
        ".hword 0x0a02, 0xedd1, 0x8a04, 0xed8d\n"
        ".hword 0x8a05, 0xed8d, 0x0a20, 0xee20\n"
        ".hword 0x8a06, 0xed8d, 0x0a07, 0xed8d\n"
        ".hword 0x0060, 0xe594, 0x1014, 0xe594\n"
        ".hword 0x0a03, 0xed90, 0x0a02, 0xedd1\n"
        ".hword 0x8a00, 0xed8d, 0x8a01, 0xed8d\n"
        ".hword 0x0a20, 0xee20, 0x8a02, 0xed8d\n"
        ".hword 0x0a03, 0xed8d, 0x0008, 0xe594\n"
        ".hword 0x1008, 0xe590, 0x0000, 0xe598\n"
        ".hword 0xe7d4, 0xebfd, 0x2018, 0xe284\n"
        ".hword 0x1020, 0xe28d, 0x0004, 0xe1a0\n"
        ".hword 0xce50, 0xebfb, 0x1060, 0xe594\n"
        ".hword 0x6004, 0xe3a0, 0x7008, 0xe3a0\n"
        ".hword 0x0000, 0xe3a0, 0x1000, 0xe591\n"
        ".hword 0x1001, 0xe281, 0x0000, 0xe351\n"
        ".hword 0x0016, 0xda00, 0x1004, 0xe594\n"
        ".hword 0x2100, 0xe080, 0x3064, 0xe594\n"
        ".hword 0xc102, 0xe087, 0xc001, 0xe08c\n"
        ".hword 0x5102, 0xe086, 0x0a00, 0xed9c\n"
        ".hword 0x9102, 0xe081, 0x2005, 0xe081\n"
        ".hword 0x0a28, 0xee30, 0x1080, 0xe080\n"
        ".hword 0x2000, 0xe592, 0x0a00, 0xedd9\n"
        ".hword 0x1101, 0xe083, 0x0001, 0xe280\n"
        ".hword 0x0a00, 0xedc1, 0x2004, 0xe581\n"
        ".hword 0x0a02, 0xed81, 0x1060, 0xe594\n"
        ".hword 0x1000, 0xe591, 0x1001, 0xe281\n"
        ".hword 0x0000, 0xe151, 0xffe8, 0xcaff\n"
        ".hword 0x1060, 0xe594, 0x0064, 0xe594\n"
        ".hword 0x3000, 0xe3a0, 0x1000, 0xe591\n"
        ".hword 0xc001, 0xe281, 0x0000, 0xe35c\n"
        ".hword 0x1000, 0xe1a0, 0x002e, 0x9a00\n"
        ".hword 0x5024, 0xe28d, 0x0a01, 0xed90\n"
        ".hword 0x3a15, 0xeddd, 0x0a02, 0xedd0\n"
        ".hword 0x1a00, 0xed90, 0x3a80, 0xee63\n"
        ".hword 0x4a02, 0xec95, 0x5034, 0xe28d\n"
        ".hword 0x9a16, 0xed9d, 0x3a17, 0xed9d\n"
        ".hword 0x4a00, 0xee24, 0x5a02, 0xecd5\n"
        ".hword 0x5044, 0xe28d, 0x9a14, 0xeddd\n"
        ".hword 0x1a0b, 0xeddd, 0x5a80, 0xee65\n"
        ".hword 0x7a02, 0xec95, 0x3a81, 0xee09\n"
        ".hword 0x3a20, 0xee49, 0x5a08, 0xed9d\n"
        ".hword 0x0a00, 0xee27, 0x2a0f, 0xed9d\n"
        ".hword 0x6a0c, 0xeddd, 0x2a13, 0xeddd\n"
        ".hword 0x8a10, 0xeddd, 0x1a01, 0xee45\n"
        ".hword 0x4aa0, 0xee04, 0x2a81, 0xee06\n"
        ".hword 0x5a20, 0xee46, 0x2a81, 0xee48\n"
        ".hword 0x0aa0, 0xee07, 0x0a83, 0xee73\n"
        ".hword 0x2001, 0xe1a0, 0x3001, 0xe283\n"
        ".hword 0x0003, 0xe15c, 0x100c, 0xe281\n"
        ".hword 0x1a21, 0xee34, 0x000c, 0xe280\n"
        ".hword 0x1a82, 0xee75, 0x2a22, 0xee30\n"
        ".hword 0x0a20, 0xee88, 0x0a00, 0xee61\n"
        ".hword 0x1a80, 0xee21, 0x0a00, 0xee22\n"
        ".hword 0x0a02, 0xed82, 0x0a02, 0xecc2\n"
        ".hword 0xffd0, 0x8aff, 0x1000, 0xe598\n"
        ".hword 0x0060, 0xe594, 0x5a01, 0xe281\n"
        ".hword 0x5fab, 0xe285, 0x0028, 0xe590\n"
        ".hword 0x1000, 0xe595, 0x2001, 0xe281\n"
        ".hword 0x3101, 0xe085, 0x1008, 0xe593\n"
        ".hword 0x3102, 0xe085, 0x2000, 0xe585\n"
        ".hword 0x0008, 0xe583, 0x2018, 0xe5d5\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0003, 0x0a00, 0x101c, 0xe595\n"
        ".hword 0xff31, 0xe12f, 0x0000, 0xe3a0\n"
        ".hword 0x0018, 0xe5c5, 0x0188, 0xe59f\n"
        ".hword 0x1000, 0xe3a0, 0x5000, 0xe590\n"
        ".hword 0x0001, 0xe3a0, 0xf7f1, 0xebfd\n"
        ".hword 0x5a01, 0xe285, 0x5f93, 0xe285\n"
        ".hword 0x1000, 0xe595, 0x2001, 0xe281\n"
        ".hword 0x3101, 0xe085, 0x1008, 0xe593\n"
        ".hword 0x3102, 0xe085, 0x2000, 0xe585\n"
        ".hword 0x0008, 0xe583, 0x2018, 0xe5d5\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0003, 0x0a00, 0x101c, 0xe595\n"
        ".hword 0xff31, 0xe12f, 0x0000, 0xe3a0\n"
        ".hword 0x0018, 0xe5c5, 0xf000, 0xe320\n"
        ".hword 0x3d82, 0xebfc, 0x0064, 0xe594\n"
        ".hword 0x1004, 0xe594, 0x0a02, 0xec90\n"
        ".hword 0x1a02, 0xed90, 0x1a03, 0xedd1\n"
        ".hword 0x2a04, 0xed91, 0x0010, 0xe28d\n"
        ".hword 0xe794, 0xebfb, 0x0060, 0xe594\n"
        ".hword 0x5001, 0xe3a0, 0x0000, 0xe590\n"
        ".hword 0x0001, 0xe280, 0x0001, 0xe350\n"
        ".hword 0xa010, 0xc3a0, 0x800c, 0xc3a0\n"
        ".hword 0x0019, 0xda00, 0x2105, 0xe085\n"
        ".hword 0x3004, 0xe594, 0x1085, 0xe085\n"
        ".hword 0xc102, 0xe08a, 0x0064, 0xe594\n"
        ".hword 0x2102, 0xe088, 0x9101, 0xe087\n"
        ".hword 0xc003, 0xe08c, 0xb101, 0xe086\n"
        ".hword 0x2003, 0xe082, 0x9000, 0xe089\n"
        ".hword 0x300b, 0xe080, 0x0101, 0xe080\n"
        ".hword 0x2a00, 0xed9c, 0x0a00, 0xed90\n"
        ".hword 0x1a00, 0xedd2, 0x1a00, 0xed99\n"
        ".hword 0x0a00, 0xedd3, 0x000d, 0xe1a0\n"
        ".hword 0xe778, 0xebfb, 0x0060, 0xe594\n"
        ".hword 0x5001, 0xe285, 0x0000, 0xe590\n"
        ".hword 0x0001, 0xe280, 0x0005, 0xe150\n"
        ".hword 0xffe5, 0xcaff, 0x1004, 0xe5b4\n"
        ".hword 0x0060, 0xe594, 0x1020, 0xe281\n"
        ".hword 0x000c, 0xe280, 0x1a02, 0xecd1\n"
        ".hword 0x0a03, 0xec90, 0x000d, 0xe1a0\n"
        ".hword 0xe76a, 0xebfb, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x4e2c, 0xebfc\n"
        ".hword 0x5054, 0xe59f, 0x0000, 0xe595\n"
        ".hword 0x4a01, 0xe280, 0x4f93, 0xe284\n"
        ".hword 0x0000, 0xe594, 0x1100, 0xe084\n"
        ".hword 0x0001, 0xe240, 0x1008, 0xe591\n"
        ".hword 0x0000, 0xe584, 0x0100, 0xe084\n"
        ".hword 0x2018, 0xe5d4, 0x0008, 0xe590\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0003, 0x0a00, 0x101c, 0xe594\n"
        ".hword 0xff31, 0xe12f, 0x0000, 0xe3a0\n"
        ".hword 0x0018, 0xe5c4, 0xf000, 0xe320\n"
        ".hword 0x0002, 0xea00, 0x0000, 0xc130\n"
        ".hword 0x0000, 0x3f80, 0xea00, 0x0044\n"
        ".hword 0x0000, 0xe595, 0x4a01, 0xe280\n"
        ".hword 0x4fab, 0xe284, 0x0000, 0xe594\n"
        ".hword 0x1100, 0xe084, 0x0001, 0xe240\n"
        ".hword 0x1008, 0xe591, 0x0000, 0xe584\n"
        ".hword 0x0100, 0xe084, 0x2018, 0xe5d4\n"
        ".hword 0x0008, 0xe590, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0003, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0x0000, 0xe3a0, 0x0018, 0xe5c4\n"
        ".hword 0xd064, 0xe28d, 0x8b04, 0xecbd\n"
        ".hword 0x8ff0, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x003bc470, 1064)
extern "C" u32 __h18_lift_003bc470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("camp_func_003bc470");
extern "C" u32 __h18_lift_003bc470(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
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
    r5 = r1;
    r7 = r2;
    r8 = r3;
    r1 = 0x0u;
    r0 = 0x3u;
    r0 = __h18_call_002c0ec4(r0, r1, r2, r3);
    r9 = r0;
    r0 = __h18_call_002c0e9c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r6 = r0;
    if (N != V) { goto L_003bc4b4; }
    r0 = r9;
    r0 = __h18_call_002c0e4c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (C && !Z) { goto L_003bc5e8; }
L_003bc4b4:;
    r5 = r6;
L_003bc4b8:;
    r1 = 0x74u;
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r6 = 0x0u;
    _cfg_wr32(r4, r6);
    _cfg_wr32((r4 + 0x4u), r6);
    _cfg_wr32((r4 + 0x8u), r6);
    _cfg_wr32((r4 + 0xcu), r6);
    s[0] = 0x3f800000u;
    _cfg_wr32((r4 + 0x10u), r6);
    _cfg_wr32((r4 + 0x14u), r6);
    _cfg_wr32((r4 + 0x30u), s[0]);
    _cfg_wr32((r4 + 0x34u), s[0]);
    r0 = _cfg_rd8s((r5 + 0xdu));
    r1 = 0x80000000u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr8((r4 + 0x1fu), r0);
    r0 = _cfg_rd8s((r5 + 0xeu));
    if (!Z && (N == V)) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    _cfg_wr8((r4 + 0x20u), r0);
    if (Z || (N != V)) { _cfg_wr8((r4 + 0x1fu), r7); }
    if (Z || (N != V)) { _cfg_wr8((r4 + 0x20u), r8); }
    r2 = _cfg_rd32((r5 + 0x10u));
    r0 = 0x40000000u;
    _cfg_wr32((r4 + 0x24u), r2);
    r3 = _cfg_rd32(r5);
    r2 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) & ((r3 << 19u));
    r2 = (r2) & ~(0x40000000u);
    r0 = (r0) | (r2);
    _cfg_wr32((r4 + 0x18u), r0);
    r2 = _cfg_rd32(r5);
    r0 = (r0) & ~(0x80000000u);
    r1 = (r1) & ((r2 << 19u));
    r0 = (r0) | (r1);
    _cfg_wr32((r4 + 0x18u), r0);
    r1 = _cfg_rd16((r5 + 0x14u));
    _cfg_wr32(r4, r1);
    r1 = _cfg_rd16((r5 + 0x16u));
    _cfg_wr32((r4 + 0x4u), r1);
    r1 = _cfg_rd16((r5 + 0x18u));
    _cfg_wr32((r4 + 0x8u), r1);
    r1 = _cfg_rd16((r5 + 0x1au));
    _cfg_wr32((r4 + 0xcu), r1);
    r1 = _cfg_rd16((r5 + 0x1cu));
    _cfg_wr32((r4 + 0x10u), r1);
    r1 = _cfg_rd16((r5 + 0x1eu));
    _cfg_wr32((r4 + 0x14u), r1);
    r1 = _cfg_rd8((r5 + 0x28u));
    (void)_cfg_sub_f(r1, 0x30u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x38u), r6); }
    if (Z) { goto L_003bc598; }
    r1 = (r5) + (0x28u);
    r7 = (r4) + (0x38u);
    { u32 _b = r1;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r12 = _cfg_rd32(_b + 12u);
    }
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r12);
    }
L_003bc598:;
    r1 = _cfg_rd32(r5);
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { r0 = (r0) | (0x10000u); }
    if (!Z) { _cfg_wr32((r4 + 0x18u), r0); }
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x2u), N, Z);
    if (Z) { goto L_003bc5c0; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) | (0x20000u);
    _cfg_wr32((r4 + 0x18u), r0);
L_003bc5c0:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_003bc5d8; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) | (0x600000u);
    _cfg_wr32((r4 + 0x18u), r0);
L_003bc5d8:;
    r0 = _cfg_rd32(r5);
    _cfg_logic_f((r0) & (0x8u), N, Z);
    if (!Z) { goto L_003bc618; }
    goto L_003bc60c;
L_003bc5e8:;
    r0 = 0x433158u;
    r1 = r5;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_003897ac(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = r0; }
    if (Z) { r0 = (r5) + ((r5 << 1u)); }
    if (Z) { r5 = (r6) + ((r0 << 5u)); }
    goto L_003bc4b8;
L_003bc60c:;
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) | (0x40000u);
    _cfg_wr32((r4 + 0x18u), r0);
L_003bc618:;
    r0 = _cfg_rd32(r5);
    r7 = 0x800000u;
    r10 = 0x1000000u;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = 0x2000000u;
    r2 = 0x4000000u;
    if (!Z) { r0 = (r0) | (0x80000u); }
    if (!Z) { _cfg_wr32((r4 + 0x18u), r0); }
    r12 = _cfg_rd32(r5);
    r0 = (r0) & ~(0x800000u);
    r3 = 0x8000000u;
    r8 = 0x4u;
    r7 = (r7) & ((r12 << 15u));
    r0 = (r0) | (r7);
    _cfg_wr32((r4 + 0x18u), r0);
    r11 = _cfg_rd32(r5);
    r0 = (r0) & ~(0x1000000u);
    r12 = 0x20000000u;
    r7 = 0x2u;
    r11 = (r10) & ((r11 << 15u));
    r0 = (r0) | (r11);
    _cfg_wr32((r4 + 0x18u), r0);
    lr = _cfg_rd32(r5);
    r0 = (r0) & ~(0x2000000u);
    r9 = 0x8u;
    r10 = 0x10u;
    r1 = (r1) & ((lr << 20u));
    r0 = (r0) | (r1);
    _cfg_wr32((r4 + 0x18u), r0);
    r1 = _cfg_rd32(r5);
    r0 = (r0) & ~(0x4000000u);
    r11 = 0x20u;
    r1 = (r2) & ((r1 << 20u));
    r0 = (r0) | (r1);
    _cfg_wr32((r4 + 0x18u), r0);
    r1 = _cfg_rd32(r5);
    r0 = (r0) & ~(0x8000000u);
    r1 = (r3) & ((r1 << 20u));
    r0 = (r0) | (r1);
    _cfg_wr32((r4 + 0x18u), r0);
    r1 = _cfg_rd32(r5);
    r0 = (r0) & ~(0x20000000u);
    r1 = (r12) & ((r1 << 19u));
    r0 = (r0) | (r1);
    _cfg_wr32((r4 + 0x18u), r0);
    r2 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r4 + 0x1cu));
    r2 = (r2 << 18u);
    r1 = (r1) & ~(0x1u);
    r1 = (r1) | ((r2 >> 31u));
    _cfg_wr32((r4 + 0x1cu), r1);
    r2 = _cfg_rd32(r5);
    r1 = (r1) & ~(0x2u);
    r2 = (r7) & ((r2 >> 22u));
    r1 = (r1) | (r2);
    _cfg_wr32((r4 + 0x1cu), r1);
    r2 = _cfg_rd32(r5);
    r1 = (r1) & ~(0x4u);
    r2 = (r8) & ((r2 >> 22u));
    r1 = (r1) | (r2);
    _cfg_wr32((r4 + 0x1cu), r1);
    r2 = _cfg_rd16((r5 + 0x4u));
    r1 = (r1) & ~(0x8u);
    _cfg_wr16((r4 + 0x28u), r2);
    r2 = _cfg_rd16((r5 + 0x6u));
    _cfg_wr16((r4 + 0x2au), r2);
    r2 = _cfg_rd32(r5);
    r2 = (r9) & ((r2 >> 22u));
    r1 = (r1) | (r2);
    _cfg_wr32((r4 + 0x1cu), r1);
    r2 = _cfg_rd32(r5);
    r1 = (r1) & ~(0x10u);
    r2 = (r10) & ((r2 >> 22u));
    r1 = (r1) | (r2);
    _cfg_wr32((r4 + 0x1cu), r1);
    r2 = _cfg_rd32(r5);
    r1 = (r1) & ~(0x20u);
    r2 = (r11) & ((r2 >> 22u));
    r1 = (r1) | (r2);
    _cfg_wr32((r4 + 0x1cu), r1);
    r1 = _cfg_rd32(r5);
    r1 = (r1 << 15u);
    r1 = (r1 >> 29u);
    r1 = (r1) - (0x1u);
    _cfg_wr8((r4 + 0x1eu), r1);
    r1 = _cfg_rd8((r5 + 0x8u));
    _cfg_wr8((r4 + 0x2cu), r1);
    r1 = _cfg_rd8((r5 + 0x9u));
    _cfg_wr8((r4 + 0x2du), r1);
    r1 = _cfg_rd8((r5 + 0xau));
    _cfg_wr8((r4 + 0x2eu), r1);
    r1 = _cfg_rd8((r5 + 0xbu));
    _cfg_wr8((r4 + 0x2fu), r1);
    r1 = _cfg_rd16((r5 + 0x38u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) | (0x10000000u); }
    if (!Z) { _cfg_wr16((r4 + 0x48u), r1); }
    if (!Z) { _cfg_wr32((r4 + 0x18u), r0); }
    if (Z) { _cfg_wr16((r4 + 0x48u), r6); }
    r0 = _cfg_rd16((r5 + 0x3au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r4 + 0x4au), r6); }
    if (Z) { goto L_003bc7c8; }
    r1 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr16((r4 + 0x4au), r0);
    r0 = (r1) | (0x10000000u);
    _cfg_wr32((r4 + 0x18u), r0);
L_003bc7c8:;
    r0 = _cfg_rd16((r5 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r4 + 0x4cu), r6); }
    if (Z) { goto L_003bc7e8; }
    r1 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr16((r4 + 0x4cu), r0);
    r0 = (r1) | (0x10000000u);
    _cfg_wr32((r4 + 0x18u), r0);
L_003bc7e8:;
    r0 = _cfg_rd16((r5 + 0x3eu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr16((r4 + 0x4eu), r6); }
    if (Z) { goto L_003bc808; }
    r1 = _cfg_rd32((r4 + 0x18u));
    _cfg_wr16((r4 + 0x4eu), r0);
    r0 = (r1) | (0x10000000u);
    _cfg_wr32((r4 + 0x18u), r0);
L_003bc808:;
    r0 = _cfg_rd8((r5 + 0xcu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003bc828; }
    s[0] = r0;
    s[1] = 0x3c23d70au;
    s[0] = _cfg_u32(static_cast<float>(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x34u), s[0]);
L_003bc828:;
    r0 = _cfg_rd16((r5 + 0x40u));
    r1 = (r5) + (0x48u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x64u; }
    _cfg_wr16((r4 + 0x50u), r0);
    r0 = _cfg_rd16((r5 + 0x40u));
    _cfg_wr16((r4 + 0x52u), r0);
    r0 = _cfg_rd16((r5 + 0x42u));
    _cfg_wr16((r4 + 0x54u), r0);
    r0 = (0x3bc854u) + (0x30u);
    r0 = __h18_call_002aa7f4(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { _cfg_wr8((r4 + 0x56u), r6); }
    if (Z) { goto L_003bc894; }
    r0 = _cfg_rd32((r5 + 0x44u));
    _cfg_wr32((r4 + 0x58u), r0);
    r0 = (r5) + (0x48u);
    r5 = _cfg_rd32((r5 + 0x5cu));
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r12 = _cfg_rd32(_b + 16u);
    }
    goto L_003bc888;
L_003bc888:;
    _cfg_wr32((r4 + 0x70u), r5);
    r4 = (r4) + (0x5cu);
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r12);
    }
L_003bc894:;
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x00191730, 1076)
extern "C" __attribute__((naked)) void battle_func_00191730() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff0, 0xe92d, 0x5001, 0xe1a0\n"
        ".hword 0x8000, 0xe1b0, 0x4002, 0xe1a0\n"
        ".hword 0x7003, 0xe1a0, 0x8b08, 0xed2d\n"
        ".hword 0xd0dc, 0xe24d, 0x0f49, 0xe28d\n"
        ".hword 0xaa40, 0xeef0, 0x8a60, 0xeef0\n"
        ".hword 0x8a41, 0xeeb0, 0x0e40, 0xe890\n"
        ".hword 0x00ea, 0x0a00, 0x03b0, 0xe59f\n"
        ".hword 0xbaec, 0xed9f, 0xbaec, 0xeddf\n"
        ".hword 0x0000, 0xe590, 0x0001, 0xe310\n"
        ".hword 0x0011, 0x1a00, 0x0398, 0xe59f\n"
        ".hword 0xba53, 0xfa04, 0x0000, 0xe350\n"
        ".hword 0x000d, 0x0a00, 0x0394, 0xe59f\n"
        ".hword 0x1014, 0xe280, 0xba02, 0xec80\n"
        ".hword 0xba02, 0xedc0, 0xba03, 0xedc0\n"
        ".hword 0xba04, 0xedc0, 0xba02, 0xec81\n"
        ".hword 0xba07, 0xedc0, 0xba08, 0xedc0\n"
        ".hword 0xba09, 0xedc0, 0x0028, 0xe280\n"
        ".hword 0xba02, 0xec80, 0x0358, 0xe59f\n"
        ".hword 0x0000, 0xe1a0, 0x135c, 0xe59f\n"
        ".hword 0x0040, 0xe28d, 0xba38, 0xeb04\n"
        ".hword 0xaa6b, 0xeef4, 0xfa10, 0xeef1\n"
        ".hword 0x0000, 0x0596, 0x05fe, 0x0350\n"
        ".hword 0x0004, 0x0596, 0x05fe, 0x0350\n"
        ".hword 0x004a, 0x0a00, 0x0a00, 0xedd4\n"
        ".hword 0x2a02, 0xed94, 0x1acc, 0xed9f\n"
        ".hword 0x0a01, 0xed94, 0x1a03, 0xedd4\n"
        ".hword 0x0a01, 0xee42, 0x0000, 0xe3a0\n"
        ".hword 0x0a81, 0xee01, 0x15fe, 0xe3a0\n"
        ".hword 0x0014, 0xe58d, 0x1010, 0xe58d\n"
        ".hword 0x0018, 0xe58d, 0xaac3, 0xed9f\n"
        ".hword 0x2040, 0xe28d, 0x9a60, 0xeeb1\n"
        ".hword 0x9a40, 0xeef1, 0x9a07, 0xed8d\n"
        ".hword 0x02f0, 0xe1cd, 0x0028, 0xe58d\n"
        ".hword 0x9a0b, 0xedcd, 0x0030, 0xe58d\n"
        ".hword 0x03f4, 0xe1cd, 0xaa0f, 0xed8d\n"
        ".hword 0x1010, 0xe28d, 0x0002, 0xe1a0\n"
        ".hword 0x4e08, 0xeb04, 0x00d0, 0xe1c6\n"
        ".hword 0x2040, 0xe28d, 0x0010, 0xe58d\n"
        ".hword 0x0000, 0xe3a0, 0x02f0, 0xe1cd\n"
        ".hword 0x0014, 0xe58d, 0x0018, 0xe58d\n"
        ".hword 0x001c, 0xe58d, 0x0028, 0xe58d\n"
        ".hword 0x002c, 0xe58d, 0x0030, 0xe58d\n"
        ".hword 0x0034, 0xe58d, 0xba0e, 0xed8d\n"
        ".hword 0x003c, 0xe58d, 0x1010, 0xe28d\n"
        ".hword 0x0002, 0xe1a0, 0x4df7, 0xeb04\n"
        ".hword 0x0aa5, 0xed9f, 0x0aa5, 0xeddf\n"
        ".hword 0x1001, 0xe3a0, 0x0a80, 0xee2a\n"
        ".hword 0x0010, 0xe28d, 0x1a20, 0xee20\n"
        ".hword 0x0a6b, 0xeef0, 0x0a6b, 0xeeb0\n"
        ".hword 0x04ef, 0xeb04, 0x2040, 0xe28d\n"
        ".hword 0x1010, 0xe28d, 0x0002, 0xe1a0\n"
        ".hword 0x4dea, 0xeb04, 0x0a49, 0xeef1\n"
        ".hword 0x1000, 0xe3a0, 0x0a69, 0xeeb1\n"
        ".hword 0x05fe, 0xe3a0, 0x01f0, 0xe1cd\n"
        ".hword 0x1018, 0xe58d, 0x0a07, 0xedcd\n"
        ".hword 0x1020, 0xe58d, 0x02f4, 0xe1cd\n"
        ".hword 0x0a0b, 0xed8d, 0x1a4a, 0xeeb1\n"
        ".hword 0x1030, 0xe58d, 0x0038, 0xe58d\n"
        ".hword 0x1034, 0xe58d, 0x2040, 0xe28d\n"
        ".hword 0x1a0f, 0xed8d, 0x1010, 0xe28d\n"
        ".hword 0x0002, 0xe1a0, 0x4dd7, 0xeb04\n"
        ".hword 0x8a04, 0xed8d, 0x0000, 0xe3a0\n"
        ".hword 0x0014, 0xe58d, 0x0018, 0xe58d\n"
        ".hword 0x001c, 0xe58d, 0x0020, 0xe58d\n"
        ".hword 0x8a09, 0xed8d, 0x0028, 0xe58d\n"
        ".hword 0x002c, 0xe58d, 0x0030, 0xe58d\n"
        ".hword 0x0034, 0xe58d, 0x8a0e, 0xed8d\n"
        ".hword 0x2040, 0xe28d, 0x003c, 0xe58d\n"
        ".hword 0x1010, 0xe28d, 0x0002, 0xe1a0\n"
        ".hword 0x4dc6, 0xeb04, 0x0004, 0xe594\n"
        ".hword 0x0a00, 0xedd4, 0x0000, 0xe35a\n"
        ".hword 0x0a22, 0xedcd, 0x008c, 0xe58d\n"
        ".hword 0x8a24, 0xedcd, 0x1a01, 0xed94\n"
        ".hword 0x1a03, 0xedd4, 0x0a00, 0xed94\n"
        ".hword 0x6088, 0xe28d, 0x1a21, 0xee31\n"
        ".hword 0x0a25, 0xed8d, 0x1a26, 0xed8d\n"
        ".hword 0x8a27, 0xedcd, 0x1a00, 0xed94\n"
        ".hword 0x1a02, 0xedd4, 0x0004, 0xe594\n"
        ".hword 0x1a21, 0xee31, 0x1a28, 0xed8d\n"
        ".hword 0x00a4, 0xe58d, 0x8a2a, 0xedcd\n"
        ".hword 0x2a03, 0xedd4, 0x3a02, 0xed94\n"
        ".hword 0x00ac, 0xe28d, 0x1a02, 0xecd4\n"
        ".hword 0x8a2d, 0xedcd, 0x1a83, 0xee71\n"
        ".hword 0x2a22, 0xee32, 0x1a02, 0xecc0\n"
        ".hword 0x0008, 0x0a00, 0x2a58, 0xed9f\n"
        ".hword 0x0a60, 0xee72, 0x0a40, 0xee32\n"
        ".hword 0x1a41, 0xee32, 0x1a61, 0xee72\n"
        ".hword 0x0a22, 0xedcd, 0x0a25, 0xed8d\n"
        ".hword 0x1a28, 0xed8d, 0x1a2b, 0xedcd\n"
        ".hword 0x0000, 0xe359, 0x8a03, 0x0c95\n"
        ".hword 0x0003, 0x0a00, 0x0a01, 0xed95\n"
        ".hword 0x8a00, 0xed95, 0x9a02, 0xed95\n"
        ".hword 0x8a40, 0xeef1, 0x4000, 0xe3a0\n"
        ".hword 0x1040, 0xe28d, 0x0084, 0xe084\n"
        ".hword 0x5100, 0xe086, 0x2005, 0xe1a0\n"
        ".hword 0x0002, 0xe1a0, 0x6f29, 0xeb04\n"
        ".hword 0x0a00, 0xed95, 0x4001, 0xe284\n"
        ".hword 0x0004, 0xe354, 0x0a08, 0xee30\n"
        ".hword 0x0a00, 0xed85, 0x0a01, 0xed95\n"
        ".hword 0x0a28, 0xee30, 0x0a01, 0xed85\n"
        ".hword 0x0a02, 0xed95, 0x0a09, 0xee30\n"
        ".hword 0x0a02, 0xed85, 0xffed, 0xbaff\n"
        ".hword 0x8014, 0xe288, 0x1a02, 0xec97\n"
        ".hword 0x0000, 0xe35b, 0x2a02, 0xedd7\n"
        ".hword 0x2a03, 0xed97, 0x0a02, 0xec98\n"
        ".hword 0x2a22, 0xee71, 0x2a82, 0xee31\n"
        ".hword 0x4ac0, 0xeeb8, 0x3ac0, 0xeeb8\n"
        ".hword 0x3ae0, 0xeef8, 0x0ae0, 0xeeb8\n"
        ".hword 0x6a04, 0xee81, 0x6aa3, 0xeec1\n"
        ".hword 0x8a83, 0xee82, 0x7a00, 0xeec2\n"
        ".hword 0x0002, 0x0a00, 0x0a46, 0xeeb0\n"
        ".hword 0x6a48, 0xeeb0, 0x8a40, 0xeeb0\n"
        ".hword 0x0134, 0xe59d, 0x0000, 0xe350\n"
        ".hword 0x0002, 0x0a00, 0x0a66, 0xeeb0\n"
        ".hword 0x6a67, 0xeef0, 0x7a40, 0xeef0\n"
        ".hword 0x0088, 0xe28d, 0x0000, 0xe359\n"
        ".hword 0x7a03, 0xedcd, 0x8a02, 0xed8d\n"
        ".hword 0x6a01, 0xedcd, 0x8a00, 0xed8d\n"
        ".hword 0x0a0c, 0xec90, 0x0015, 0x0a00\n"
        ".hword 0x7a46, 0xeeb0, 0x0a60, 0xeef1\n"
        ".hword 0x2a42, 0xeeb1, 0x3120, 0xe59d\n"
        ".hword 0x3a63, 0xeef1, 0x5a45, 0xeeb1\n"
        ".hword 0x2003, 0xe1a0, 0x1002, 0xe1a0\n"
        ".hword 0x0001, 0xe1a0, 0xa283, 0xeb04\n"
        ".hword 0xd0dc, 0xe28d, 0x8b08, 0xecbd\n"
        ".hword 0x8ff0, 0xe8bd, 0x6634, 0x0047\n"
        ".hword 0x0000, 0x3f80, 0x0000, 0x0000\n"
        ".hword 0xfd6c, 0x004e, 0x0000, 0x3f00\n"
        ".hword 0x0000, 0x8000, 0x0000, 0x4380\n"
        ".hword 0x0b61, 0x3b36, 0x0000, 0x4381\n"
        ".hword 0x3120, 0xe59d, 0x7a46, 0xeeb0\n"
        ".hword 0x2003, 0xe1a0, 0x1002, 0xe1a0\n"
        ".hword 0x0001, 0xe1a0, 0xa271, 0xeb04\n"
        ".hword 0xd0dc, 0xe28d, 0x8b08, 0xecbd\n"
        ".hword 0x8ff0, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x00334bf4, 1112)
extern "C" u32 __h18_lift_00334bf4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00334bf4");
extern "C" u32 __h18_lift_00334bf4(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    sp = (sp) - (0x84u);
    r0 = _cfg_rd32(r0);
    r5 = r1;
    (void)_cfg_sub_f(r0, 0x11u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_00334c58; case 1u: goto L_00334d04; case 2u: goto L_00334d38; case 3u: goto L_00334d48; case 4u: goto L_00334d70; case 5u: goto L_00334d80; case 6u: goto L_00334d90; case 7u: goto L_00334da0; case 8u: goto L_00334db0; case 9u: goto L_00334e3c; case 10u: goto L_00334e54; case 11u: goto L_00334e64; case 12u: goto L_00334ecc; case 13u: goto L_00334edc; case 14u: goto L_00334f5c; case 15u: goto L_00334f6c; case 16u: goto L_00334f7c; default: break; } }
    goto L_00334fac;
L_00334c58:;
    r7 = 0x435d48u;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00334fac; }
    r0 = _cfg_rd32(r7);
    r3 = 0x0u;
    r2 = (~(0x0u));
    r1 = 0x9u;
    r0 = __h18_call_0027e668(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00334ce4; }
    r6 = (r5) + (0x4000u);
    r6 = (r6) + (0x4a0u);
    r0 = _cfg_rd32(r6);
    _cfg_logic_f((r0) & (0x40000000u), N, Z);
    if (!Z) { goto L_00334cdc; }
    r0 = 0x2u;
    r0 = __h18_call_00270298(r0, r1, r2, r3);
    r1 = _cfg_rd32(r6);
    r0 = 0x1u;
    r1 = (r1) | (0x40000000u);
    _cfg_wr32(r6, r1);
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00334cdc; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_00334cdc:;
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027e5fc(r0, r1, r2, r3);
L_00334ce4:;
    r0 = 0x1u;
    _cfg_wr32(r4, r0);
    r0 = _cfg_rd32(r7);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00334d1c; }
    goto L_00334fac;
L_00334d04:;
    r0 = 0x435d48u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e628(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00334fac; }
L_00334d1c:;
    r0 = 0x2u;
    _cfg_wr32(r4, r0);
    sp = (sp) + (0x84u);
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_00334374(r0, r1, r2, r3);
L_00334d38:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_00334374(r0, r1, r2, r3);
L_00334d48:;
    r2 = 0x1e88u;
    r0 = r4;
    r2 = _cfg_rd32((r2 + r1));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_00334fac; }
    r2 = 0x4u;
    _cfg_wr32(r0, r2);
    sp = (sp) + (0x84u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_00240ac0(r0, r1, r2, r3);
L_00334d70:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_00240ac0(r0, r1, r2, r3);
L_00334d80:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_00334a6c(r0, r1, r2, r3);
L_00334d90:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_0033445c(r0, r1, r2, r3);
L_00334da0:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_002409dc(r0, r1, r2, r3);
L_00334db0:;
    r1 = 0x1u;
    r0 = r5;
    r0 = __h18_call_0023fc3c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00334ec4; }
    r1 = 0x400u;
    r0 = r5;
    r0 = __h18_call_0023f8f8(r0, r1, r2, r3);
    r1 = 0x1e98u;
    r3 = (r5) + (0x1e00u);
    r0 = 0x4u;
    r3 = (r3) + (0x9du);
    r2 = _cfg_rd32((r1 + r5));
L_00334de8:;
    r1 = (r0) + ((r0 << 2u));
    r1 = (r1) + ((r0 << 6u));
    r1 = (r2) + ((r1 << 2u));
    r1 = _cfg_rd32((r1 + 0x50u));
    _cfg_logic_f((r1) & (0x1u), N, Z);
    if (!Z) { _cfg_logic_f((r1) & (0x80u), N, Z); }
    if (!Z) { _cfg_logic_f((r1) & (0x400u), N, Z); }
    if (Z) { goto L_00334e14; }
    r1 = _cfg_rd8(r3);
    r1 = (r1) + (0x1u);
    _cfg_wr8(r3, r1);
L_00334e14:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x36u, N, Z, C, V);
    if (N != V) { goto L_00334de8; }
    r2 = 0xau;
    _cfg_wr32(r4, r2);
    sp = (sp) + (0x84u);
    r0 = r4;
    r1 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_0023f65c(r0, r1, r2, r3);
L_00334e3c:;
    r2 = 0xau;
    _cfg_wr32(r4, r2);
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_0023f65c(r0, r1, r2, r3);
L_00334e54:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_0023f65c(r0, r1, r2, r3);
L_00334e64:;
    r1 = 0x80u;
    r0 = sp;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = r5;
    /* nop/hint */
    r0 = __h18_call_00240578(r0, r1, r2, r3);
    r1 = r0;
    r0 = sp;
    r0 = __h18_call_002bf86c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x4u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00334ea0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x4u), r0);
L_00334ea0:;
    r2 = 0x0u;
    r1 = (r4) + (0x4u);
    r0 = sp;
    r0 = __h18_call_00297704(r0, r1, r2, r3);
    r0 = 0xcu;
    _cfg_wr32(r4, r0);
    r1 = r5;
    r0 = r4;
    r0 = __h18_call_00240158(r0, r1, r2, r3);
L_00334ec4:;
    sp = (sp) + (0x84u);
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_00334ecc:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_00240158(r0, r1, r2, r3);
L_00334edc:;
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00334f00; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x0u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_00334f00:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00334f24; }
    r2 = 0xffu;
    r1 = 0xau;
    r0 = 0x1u;
    r0 = __h18_call_002c2ba4(r0, r1, r2, r3);
L_00334f24:;
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00334ec4; }
    r1 = 0x0u;
    _cfg_wr32((r4 + 0xcu), r1);
    r0 = 0xeu;
    _cfg_wr32(r4, r0);
    sp = (sp) + (0x84u);
    r1 = r5;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_0023fd38(r0, r1, r2, r3);
L_00334f5c:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_0023fd38(r0, r1, r2, r3);
L_00334f6c:;
    sp = (sp) + (0x84u);
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    lr = _cfg_rd32(sp + 16u);
    sp += 20u;
    return __h18_call_002407a8(r0, r1, r2, r3);
L_00334f7c:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = r4;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    _cfg_wr32((r4 + 0x10u), r0);
    if (!C || Z) { goto L_00334fac; }
    r0 = 0x434290u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_0027e92c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_00334fb8; }
L_00334fac:;
    sp = (sp) + (0x84u);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
L_00334fb8:;
    r0 = 0x435d18u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_00240618(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00334ec4; }
    r4 = 0x4342c8u;
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002273e0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00334ec4; }
    r0 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r0 + 0x634u));
    _cfg_logic_f((r0) & (0x80000u), N, Z);
    if (!Z) { goto L_00334fac; }
    r0 = r5;
    r0 = __h18_call_0023f640(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = _cfg_rd32((r0 + 0x634u));
    r1 = (r1) & ~(0x4000u);
    _cfg_wr32((r0 + 0x634u), r1);
    r0 = __h18_call_002273ac(r0, r1, r2, r3);
    sp = (sp) + (0x84u);
    r0 = (~(0x0u));
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x002a409c, 1116)
extern "C" __attribute__((naked)) void script_vm_func_002a409c() {
    asm volatile(
        ".arm\n"
        ".hword 0x40f8, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x7000, 0xe3a0, 0x0000, 0xe590\n"
        ".hword 0x1020, 0xe5b0, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x1080, 0x0007, 0x01a0\n"
        ".hword 0x0000, 0xe350, 0x401c, 0x1280\n"
        ".hword 0x0000, 0xe595, 0x4000, 0x03a0\n"
        ".hword 0x001c, 0xe590, 0x6200, 0xe084\n"
        ".hword 0x0006, 0xe154, 0x000b, 0x0a00\n"
        ".hword 0x100c, 0xe594, 0x000c, 0xe284\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x0007, 0x01a0, 0x0000, 0xe350\n"
        ".hword 0x0000, 0xe58d, 0x000d, 0x11a0\n"
        ".hword 0xcb0f, 0x1bfa, 0x4010, 0xe284\n"
        ".hword 0x0006, 0xe154, 0xfff3, 0x1aff\n"
        ".hword 0x0000, 0xe595, 0x1088, 0xe5b0\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x0007, 0x01a0, 0x0000, 0xe350\n"
        ".hword 0x401c, 0x1280, 0x0000, 0xe595\n"
        ".hword 0x4000, 0x03a0, 0x0084, 0xe590\n"
        ".hword 0x6200, 0xe084, 0x0006, 0xe154\n"
        ".hword 0x000b, 0x0a00, 0x100c, 0xe594\n"
        ".hword 0x000c, 0xe284, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x1080, 0x0007, 0x01a0\n"
        ".hword 0x0000, 0xe350, 0x0000, 0xe58d\n"
        ".hword 0x000d, 0x11a0, 0xf8c5, 0x1bff\n"
        ".hword 0x4010, 0xe284, 0x0006, 0xe154\n"
        ".hword 0xfff3, 0x1aff, 0x0000, 0xe595\n"
        ".hword 0x1080, 0xe5b0, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x1080, 0x0007, 0x01a0\n"
        ".hword 0x0000, 0xe350, 0x401c, 0x1280\n"
        ".hword 0x0000, 0xe595, 0x4000, 0x03a0\n"
        ".hword 0x007c, 0xe590, 0x6200, 0xe084\n"
        ".hword 0x0006, 0xe154, 0x000b, 0x0a00\n"
        ".hword 0x100c, 0xe594, 0x000c, 0xe284\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x0007, 0x01a0, 0x0000, 0xe350\n"
        ".hword 0x0000, 0xe58d, 0x000d, 0x11a0\n"
        ".hword 0xf8ac, 0x1bff, 0x4010, 0xe284\n"
        ".hword 0x0006, 0xe154, 0xfff3, 0x1aff\n"
        ".hword 0x0000, 0xe595, 0x1078, 0xe5b0\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x0007, 0x01a0, 0x0000, 0xe350\n"
        ".hword 0x401c, 0x1280, 0x0000, 0xe595\n"
        ".hword 0x4000, 0x03a0, 0x0074, 0xe590\n"
        ".hword 0x6200, 0xe084, 0x0006, 0xe154\n"
        ".hword 0x000b, 0x0a00, 0x100c, 0xe594\n"
        ".hword 0x000c, 0xe284, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x1080, 0x0007, 0x01a0\n"
        ".hword 0x0000, 0xe350, 0x0000, 0xe58d\n"
        ".hword 0x000d, 0x11a0, 0xf893, 0x1bff\n"
        ".hword 0x4010, 0xe284, 0x0006, 0xe154\n"
        ".hword 0xfff3, 0x1aff, 0x0000, 0xe595\n"
        ".hword 0x1070, 0xe5b0, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x1080, 0x0007, 0x01a0\n"
        ".hword 0x0000, 0xe350, 0x401c, 0x1280\n"
        ".hword 0x0000, 0xe595, 0x4000, 0x03a0\n"
        ".hword 0x006c, 0xe590, 0x6200, 0xe084\n"
        ".hword 0x0006, 0xe154, 0x000b, 0x0a00\n"
        ".hword 0x100c, 0xe594, 0x000c, 0xe284\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x0007, 0x01a0, 0x0000, 0xe350\n"
        ".hword 0x0000, 0xe58d, 0x000d, 0x11a0\n"
        ".hword 0xf87a, 0x1bff, 0x4010, 0xe284\n"
        ".hword 0x0006, 0xe154, 0xfff3, 0x1aff\n"
        ".hword 0x0000, 0xe595, 0x1068, 0xe5b0\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x0007, 0x01a0, 0x0000, 0xe350\n"
        ".hword 0x401c, 0x1280, 0x0000, 0xe595\n"
        ".hword 0x4000, 0x03a0, 0x0064, 0xe590\n"
        ".hword 0x6200, 0xe084, 0x0006, 0xe154\n"
        ".hword 0x000b, 0x0a00, 0x100c, 0xe594\n"
        ".hword 0x000c, 0xe284, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x1080, 0x0007, 0x01a0\n"
        ".hword 0x0000, 0xe350, 0x0000, 0xe58d\n"
        ".hword 0x000d, 0x11a0, 0xf861, 0x1bff\n"
        ".hword 0x4010, 0xe284, 0x0006, 0xe154\n"
        ".hword 0xfff3, 0x1aff, 0x0000, 0xe595\n"
        ".hword 0x1028, 0xe5b0, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x1080, 0x0007, 0x01a0\n"
        ".hword 0x0000, 0xe350, 0x401c, 0x1280\n"
        ".hword 0x0000, 0xe595, 0x4000, 0x03a0\n"
        ".hword 0x0024, 0xe590, 0x6200, 0xe084\n"
        ".hword 0x0006, 0xe154, 0x000b, 0x0a00\n"
        ".hword 0x100c, 0xe594, 0x000c, 0xe284\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x0007, 0x01a0, 0x0000, 0xe350\n"
        ".hword 0x0000, 0xe58d, 0x000d, 0x11a0\n"
        ".hword 0x7c83, 0x1b00, 0x4010, 0xe284\n"
        ".hword 0x0006, 0xe154, 0xfff3, 0x1aff\n"
        ".hword 0x0000, 0xe595, 0x1040, 0xe5b0\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x0007, 0x01a0, 0x0000, 0xe350\n"
        ".hword 0x401c, 0x1280, 0x0000, 0xe595\n"
        ".hword 0x4000, 0x03a0, 0x003c, 0xe590\n"
        ".hword 0x6200, 0xe084, 0x0006, 0xe154\n"
        ".hword 0x000b, 0x0a00, 0x100c, 0xe594\n"
        ".hword 0x000c, 0xe284, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x1080, 0x0007, 0x01a0\n"
        ".hword 0x0000, 0xe350, 0x0000, 0xe58d\n"
        ".hword 0x000d, 0x11a0, 0xcaaf, 0x1bfa\n"
        ".hword 0x4010, 0xe284, 0x0006, 0xe154\n"
        ".hword 0xfff3, 0x1aff, 0x0000, 0xe595\n"
        ".hword 0x1058, 0xe5b0, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x1080, 0x0007, 0x01a0\n"
        ".hword 0x0000, 0xe350, 0x401c, 0x1280\n"
        ".hword 0x0000, 0xe595, 0x4000, 0x03a0\n"
        ".hword 0x0054, 0xe590, 0x6200, 0xe084\n"
        ".hword 0x0006, 0xe154, 0x000b, 0x0a00\n"
        ".hword 0x100c, 0xe594, 0x000c, 0xe284\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x0007, 0x01a0, 0x0000, 0xe350\n"
        ".hword 0x0000, 0xe58d, 0x000d, 0x11a0\n"
        ".hword 0xca19, 0x1bfa, 0x4010, 0xe284\n"
        ".hword 0x0006, 0xe154, 0xfff3, 0x1aff\n"
        ".hword 0x0000, 0xe595, 0x1050, 0xe5b0\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x0007, 0x01a0, 0x0000, 0xe350\n"
        ".hword 0x401c, 0x1280, 0x0000, 0xe595\n"
        ".hword 0x4000, 0x03a0, 0x004c, 0xe590\n"
        ".hword 0x6200, 0xe084, 0x0006, 0xe154\n"
        ".hword 0x000b, 0x0a00, 0x100c, 0xe594\n"
        ".hword 0x000c, 0xe284, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x1080, 0x0007, 0x01a0\n"
        ".hword 0x0000, 0xe350, 0x0000, 0xe58d\n"
        ".hword 0x000d, 0x11a0, 0xca0b, 0x1bfa\n"
        ".hword 0x4010, 0xe284, 0x0006, 0xe154\n"
        ".hword 0xfff3, 0x1aff, 0x0000, 0xe595\n"
        ".hword 0x1030, 0xe5b0, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x1080, 0x0007, 0x01a0\n"
        ".hword 0x0000, 0xe350, 0x401c, 0x1280\n"
        ".hword 0x0000, 0xe595, 0x4000, 0x03a0\n"
        ".hword 0x002c, 0xe590, 0x5200, 0xe084\n"
        ".hword 0x0005, 0xe154, 0x000b, 0x0a00\n"
        ".hword 0x100c, 0xe594, 0x000c, 0xe284\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1080\n"
        ".hword 0x0007, 0x01a0, 0x0000, 0xe350\n"
        ".hword 0x0000, 0xe58d, 0x000d, 0x11a0\n"
        ".hword 0xc9c3, 0x1bfa, 0x4010, 0xe284\n"
        ".hword 0x0005, 0xe154, 0xfff3, 0x1aff\n"
        ".hword 0x80f8, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x0014b6c0, 1120)
extern "C" u32 __h18_lift_0014b6c0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("func_0014b6c0");
extern "C" u32 __h18_lift_0014b6c0(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r1;
    r8 = r2;
    sp = (sp) - (0x10u);
    r1 = _cfg_rd32((r0 + 0x4u));
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r8, 0x0u, N, Z, C, V);
    r7 = r3;
    r2 = (r2) + (r1);
    r1 = (r1) - (0x1u);
    r2 = (r2) - (0x1u);
    r1 = (r2) & ~(r1);
    r2 = _cfg_rd32((r0 + 0x4u));
    r1 = (r1) + (0x58u);
    r6 = r0;
    r1 = (r1) + (r2);
    r2 = (r2) - (0x1u);
    r1 = (r1) - (0x1u);
    r1 = (r1) & ~(r2);
    r1 = (r1) + ((r8 << 2u));
    _cfg_wr32(r0, r1);
    if (Z || (N != V)) { goto L_0014bb18; }
    r0 = _cfg_rd32((r6 + 0x4u));
    r9 = 0x0u;
    r3 = (r0) - (0x1u);
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = 0x2d8u;
    _cfg_wr32(sp, r0);
    r0 = 0x1u;
    r0 = (r0) & ~(r7); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0014b808; }
    r1 = _cfg_rd32((sp + 0x4u));
    r10 = _cfg_rd32((r5 + 0x290u));
    r1 = (r1) + (0x200u);
    r1 = (r1) + (0xd7u);
    r1 = (r1) & ~(r3);
    r0 = (r1) + ((r10 << 2u));
    (void)_cfg_sub_f(r10, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    _cfg_wr32(sp, r0);
    if (Z || (N != V)) { goto L_0014b808; }
    r2 = _cfg_rd32((r5 + 0x294u));
    r4 = 0xcu;
L_0014b770:;
    r0 = (r5) + (0x294u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r9; }
    r12 = _cfg_rd32((r0 + (r1 << 2u)));
    r0 = (r0 + (r1 << 2u));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r12); }
    if (Z) { r0 = r9; }
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = (r0) & (0xffu);
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_0014b7b8; case 1u: goto L_0014b7b8; case 2u: goto L_0014b7c0; case 3u: goto L_0014b7c8; case 4u: goto L_0014b7d0; default: break; } }
    goto L_0014b7d8;
L_0014b7b8:;
    r0 = 0x1u;
    goto L_0014b7dc;
L_0014b7c0:;
    r0 = 0x2u;
    goto L_0014b7dc;
L_0014b7c8:;
    r0 = 0x3u;
    goto L_0014b7dc;
L_0014b7d0:;
    r0 = 0x4u;
    goto L_0014b7dc;
L_0014b7d8:;
    r0 = 0x0u;
L_0014b7dc:;
    r12 = _cfg_rd32((sp + 0x4u));
    lr = _cfg_rd32(sp);
    r0 = (r4) + ((r0 << 2u));
    r1 = (r1) + (0x1u);
    r12 = (r12) + (lr);
    r12 = (r12) - (0x1u);
    r12 = (r12) & ~(r3);
    r0 = (r0) + (r12);
    (void)_cfg_sub_f(r10, r1, N, Z, C, V);
    _cfg_wr32(sp, r0);
    if (!Z && (N == V)) { goto L_0014b770; }
L_0014b808:;
    r0 = 0x20u;
    r0 = (r0) & ~(r7); _cfg_logic_f(r0, N, Z);
    if (Z) { r4 = 0x0u; }
    if (Z) { r10 = 0x274u; }
    if (!Z) { goto L_0014b858; }
L_0014b81c:;
    r0 = (r10) + ((r4 << 2u));
    r0 = (r0) + (r5);
    r1 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0xcu), r0);
    if (Z) { goto L_0014b84c; }
    r1 = sp;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_0014ce9c(r0, r1, r2, r3);
L_0014b84c:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x3u, N, Z, C, V);
    if (N != V) { goto L_0014b81c; }
L_0014b858:;
    r0 = 0x40u;
    r0 = (r0) & ~(r7); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0014b890; }
    r1 = _cfg_rd32((r5 + 0x280u));
    r0 = (r5) + (0x280u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r1); }
    if (Z) { r0 = r9; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((sp + 0xcu), r0);
    if (Z) { goto L_0014b890; }
    r1 = sp;
    r0 = (sp) + (0xcu);
    r0 = __h18_call_0014ce9c(r0, r1, r2, r3);
L_0014b890:;
    _cfg_logic_f((r7) & (0x780u), N, Z);
    if (Z) { goto L_0014bacc; }
    r2 = _cfg_rd32((r5 + 0x288u));
    r0 = (r5) + (0x288u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r9; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014bacc; }
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r3 = (r1) + (r0);
    r1 = (r0) - (0x1u);
    r0 = (r3) - (0x1u);
    r0 = (r0) & ~(r1);
    r0 = (r0) + (0xf4u);
    _cfg_wr32(sp, r0);
    r0 = 0x100u;
    r0 = (r0) & ~(r7); _cfg_logic_f(r0, N, Z);
    if (!Z) { goto L_0014bacc; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    r0 = (r5) + (0x288u);
    if (!Z) { r0 = (r0) + (r2); }
    if (Z) { r0 = r9; }
    r2 = (r0) + (0x28u);
    r3 = _cfg_rd32((r0 + 0x28u));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r9; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014bacc; }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r0 = (r0) + (0x28u);
    if (!Z) { r0 = (r0) + (r3); }
    r2 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_rd32(sp);
    if (Z) { r0 = r9; }
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0x18u);
    _cfg_wr32(sp, r2);
    r2 = _cfg_rd32(r0);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r0); }
    if (Z) { r2 = r9; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014b978; }
    { u32 _a = sp; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0xcu);
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0x10u);
    _cfg_wr32(sp, r2);
L_0014b978:;
    r3 = _cfg_rd32((r0 + 0x4u));
    r2 = (r0) + (0x4u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r9; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014b9bc; }
    { u32 _a = sp; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0xcu);
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0x10u);
    _cfg_wr32(sp, r2);
L_0014b9bc:;
    r2 = _cfg_rd32((r0 + 0x8u));
    r3 = (r0) + (0x8u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r9; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014ba00; }
    { u32 _a = sp; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0xcu);
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0x10u);
    _cfg_wr32(sp, r2);
L_0014ba00:;
    r3 = _cfg_rd32((r0 + 0xcu));
    r2 = (r0) + (0xcu);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r9; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014ba44; }
    { u32 _a = sp; r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u); }
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0xcu);
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0x10u);
    _cfg_wr32(sp, r2);
L_0014ba44:;
    r3 = _cfg_rd32((r0 + 0x10u));
    r2 = (r0) + (0x10u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { r2 = (r2) + (r3); }
    if (Z) { r2 = r9; }
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014ba90; }
    r2 = _cfg_rd32((sp + 0x4u));
    r3 = _cfg_rd32(sp);
    r2 = (r2) + (r3);
    r3 = _cfg_rd32((sp + 0x4u));
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0xcu);
    r2 = (r2) + (r3);
    r2 = (r2) - (0x1u);
    r2 = (r2) & ~(r1);
    r2 = (r2) + (0x10u);
    _cfg_wr32(sp, r2);
L_0014ba90:;
    r2 = _cfg_rd32((r0 + 0x14u));
    r0 = (r0 + 0x14u);
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (!Z) { r9 = (r2) + (r0); }
    (void)_cfg_sub_f(r9, 0x0u, N, Z, C, V);
    if (Z) { goto L_0014bacc; }
    { u32 _b = sp;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (r2);
    r0 = (r0) - (0x1u);
    r0 = (r0) & ~(r1);
    r0 = (r0) + (0xcu);
    r0 = (r0) + (r2);
    r0 = (r0) - (0x1u);
    r0 = (r0) & ~(r1);
    r0 = (r0) + (0x10u);
    _cfg_wr32(sp, r0);
L_0014bacc:;
    r0 = _cfg_rd32((sp + 0x4u));
    r1 = _cfg_rd32(sp);
    r1 = (r1) + (r0);
    r0 = (r0) - (0x1u);
    r1 = (r1) - (0x1u);
    r0 = (r1) & ~(r0);
    r1 = _cfg_rd32((sp + 0x8u));
    r0 = (r0) * (r8);
    _cfg_wr32(sp, r0);
    r2 = _cfg_rd32((r6 + 0x4u));
    r0 = (r0) + (r1);
    r1 = _cfg_rd32(r6);
    r3 = (r2) - (0x1u);
    r0 = (r0) - (r2);
    r1 = (r1) + (r2);
    r1 = (r1) - (0x1u);
    r1 = (r1) & ~(r3);
    r0 = (r0) + (r1);
    _cfg_wr32(r6, r0);
L_0014bb18:;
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
};

// DECOMP_FUNC(0x003a1abc, 1124)
extern "C" u32 __h18_lift_003a1abc(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003a1abc");
extern "C" u32 __h18_lift_003a1abc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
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
    r6 = (r0) + (0x860u);
    r5 = (r4) + (0x15c00u);
    r0 = _cfg_rd32((r0 + 0x860u));
    r5 = (r5) + (0x148u);
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_003a1b54; }
    r0 = __h18_call_0029a25c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a1f1c; }
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a1b38; }
    r0 = __h18_call_002ae16c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a1f1c; }
    r0 = _cfg_rd32(r5);
    r1 = _cfg_rd32((r0 + 0x8u));
    r1 = _cfg_rd32((r1 + 0xcu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N == V) { goto L_003a1b38; }
    r1 = 0x1u;
    r0 = __h18_call_002a06c8(r0, r1, r2, r3);
    s[0] = 0x0u;
    r0 = _cfg_rd32(r5);
    s[1] = 0xc6fa0000u;
    s[2] = s[0];
    r1 = 0x0u;
    r0 = _cfg_rd32((r0 + 0x8u));
    r0 = __h18_call_0029a2b0(r0, r1, r2, r3);
L_003a1b38:;
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_003a1b88; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (!Z) { r0 = 0x0u; }
    r0 = __h18_call_0029a020(r0, r1, r2, r3);
L_003a1b54:;
    r0 = r4;
    r0 = __h18_call_0022fd54(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0022fcf8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0022fcc8(r0, r1, r2, r3);
    r8 = 0x44dfd0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r9 = 0x0u;
    if (!Z) { goto L_003a1bcc; }
    goto L_003a1b9c;
L_003a1b88:;
    r0 = 0x1u;
    r0 = __h18_call_0029a020(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_003a1b54;
L_003a1b9c:;
    r7 = (r4) + (0x10000u);
    r7 = (r7) + (0x5d00u);
    r0 = _cfg_rd16s((r7 + 0x4cu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1bcc; }
    r0 = __h18_call_0022fc98(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003a1cf4; }
    goto L_003a1ce0;
L_003a1bcc:;
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_003a1e18; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00299974(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x860u));
    _cfg_wr8((r4 + 0x1eu), r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a1c4c; }
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a1c5c; }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003a1c5c; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1c5c; }
L_003a1c4c:;
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_003a1c64; }
    goto L_003a1c90;
L_003a1c5c:;
    r0 = _cfg_rd32((r8 + 0x40u));
    goto L_003a1ccc;
L_003a1c64:;
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a1cc8; }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003a1cc8; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1cc8; }
L_003a1c90:;
    r0 = _cfg_rd32((r4 + 0x860u));
    r0 = _cfg_rd32((r8 + (r0 << 3u)));
    _cfg_wr32(r6, r0);
L_003a1c9c:;
    /* nop/hint */
    r0 = __h18_call_0022fc8c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0023046c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_003a1e10; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_003a1cd4; }
    goto L_003a1df0;
L_003a1cc8:;
    r0 = _cfg_rd32((r8 + 0x48u));
L_003a1ccc:;
    _cfg_wr32((r4 + 0x860u), r0);
    goto L_003a1c9c;
L_003a1cd4:;
    r0 = 0x2u;
L_003a1cd8:;
    r0 = __h18_call_0029a020(r0, r1, r2, r3);
    goto L_003a1e18;
L_003a1ce0:;
    r0 = _cfg_rd16s((r7 + 0x4eu));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_003a1e18; }
L_003a1cf4:;
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_003a1e18; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00299974(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x860u));
    _cfg_wr8((r4 + 0x1eu), r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a1d74; }
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a1d84; }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003a1d84; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1d84; }
L_003a1d74:;
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_003a1d8c; }
    goto L_003a1db8;
L_003a1d84:;
    r0 = _cfg_rd32((r8 + 0x44u));
    goto L_003a1e08;
L_003a1d8c:;
    r0 = _cfg_rd8((r4 + 0x14u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003a1e04; }
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_003a1e04; }
    r0 = 0x410u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1e04; }
L_003a1db8:;
    r0 = _cfg_rd32((r4 + 0x860u));
    r0 = (r8) + ((r0 << 3u));
    r0 = _cfg_rd32((r0 + 0x4u));
    _cfg_wr32(r6, r0);
L_003a1dc8:;
    /* nop/hint */
    r0 = __h18_call_0022fc8c(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0023046c(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_003a1e10; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { goto L_003a1cd4; }
L_003a1df0:;
    r0 = 0x0u;
    goto L_003a1cd8;
L_003a1e04:;
    r0 = _cfg_rd32((r8 + 0x4cu));
L_003a1e08:;
    _cfg_wr32((r4 + 0x860u), r0);
    goto L_003a1dc8;
L_003a1e10:;
    r0 = 0x1u;
    goto L_003a1cd8;
L_003a1e18:;
    /* nop/hint */
    r0 = __h18_call_00276550(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1ee0; }
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = 0x0u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r0 = 0x2u; }
    if (Z) { r0 = __h18_call_0029957c(r0, r1, r2, r3); }
    r1 = 0x1u;
    r0 = (r4) + (0x3a8u);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002329dc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x860u));
    r1 = 0x11u;
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    r0 = (r4) + (0x4u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r9);
    }
    if (Z) { goto L_003a1f1c; }
    r6 = (r4) + (0x15c00u);
    r6 = (r6) + (0x124u);
    r0 = _cfg_rd32(r6);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_003a1f10; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x4u; }
    if (Z) { _cfg_wr32(r6, r0); }
    if (Z) { goto L_003a1f10; }
    r0 = __h18_call_0029ccf8(r0, r1, r2, r3);
    r0 = 0x3u;
    _cfg_wr32(r6, r0);
    r0 = 0x0u;
    r0 = __h18_call_002306ec(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a1f04; }
    r0 = __h18_call_002a7aa0(r0, r1, r2, r3);
    _cfg_wr32(r5, r9);
    /* nop/hint */
    goto L_003a1f04;
L_003a1ee0:;
    /* nop/hint */
    r0 = __h18_call_00256750(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a1f04; }
    r0 = __h18_call_00232a48(r0, r1, r2, r3);
    r0 = r4;
    /* nop/hint */
    r0 = __h18_call_0022fbc0(r0, r1, r2, r3);
L_003a1f04:;
    r0 = _cfg_rd32((r4 + 0x860u));
    (void)_cfg_sub_f(r0, 0x7u, N, Z, C, V);
    if (Z) { goto L_003a1f1c; }
L_003a1f10:;
    r0 = r4;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    r10 = _cfg_rd32(sp + 24u);
    lr = _cfg_rd32(sp + 28u);
    sp += 32u;
    return __h18_call_0022f9c8(r0, r1, r2, r3);
L_003a1f1c:;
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
};

// DECOMP_FUNC(0x003a4818, 1124)
extern "C" u32 __h18_lift_003a4818(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_003a4818");
extern "C" u32 __h18_lift_003a4818(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r5 = r0;
    sp = (sp) - (0x5cu);
    r0 = 0x0u;
    r9 = r0;
    _cfg_wr32((sp + 0x50u), r0);
L_003a4830:;
    r1 = (r0) + ((r0 << 11u));
    r0 = (r0) + (0x1u);
    r1 = (r5) + ((r1 << 1u));
    r1 = (r1) + (0x1c00u);
    r1 = (r1) + (0x94u);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    _cfg_wr16(r1, r9);
    if (N != V) { goto L_003a4830; }
    r6 = _cfg_rd8((r5 + 0x14u));
    r8 = _cfg_rd32((r5 + 0x18u));
    r10 = (~(0x0u));
    r1 = 0x0u;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00230aa8(r0, r1, r2, r3);
    r7 = r0;
    r4 = 0x0u;
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00230a90(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z || (N != V)) { goto L_003a48c4; }
L_003a4884:;
    r0 = (r4) + ((r4 << 2u));
    r0 = (r0) + ((r4 << 3u));
    r0 = (r7) + ((r0 << 3u));
    r1 = _cfg_rd16((r0 + 0x24u));
    (void)_cfg_sub_f(r1, r6, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((r0 + 0x20u)); }
    if (Z) { (void)_cfg_sub_f(r0, r8, N, Z, C, V); }
    if (!Z) { goto L_003a48ac; }
    r10 = r4;
    goto L_003a48c4;
L_003a48ac:;
    r4 = (r4) + (0x1u);
    r0 = (sp) + (0x4u);
    r0 = __h18_call_00230a90(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    /* nop/hint */
    if (!Z && (N == V)) { goto L_003a4884; }
L_003a48c4:;
    r1 = r10;
    r0 = (sp) + (0x58u);
    r0 = __h18_call_003a6694(r0, r1, r2, r3);
    r7 = r0;
    r1 = r10;
    r0 = (sp) + (0x58u);
    r0 = __h18_call_003a6640(r0, r1, r2, r3);
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_003a4be0; }
    r0 = (r5) + (0xc00u);
    r0 = (r0) + (0x94u);
    _cfg_wr32((sp + 0x44u), r0);
    r0 = (r5) + (0x1c00u);
    r0 = (r0) + (0x96u);
    _cfg_wr32((sp + 0x3cu), r0);
    r0 = (r5) + (0x2c00u);
    r0 = (r0) + (0x98u);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = (r5) + (0x3c00u);
    r0 = (r0) + (0x9au);
    _cfg_wr32((sp + 0x34u), r0);
    r0 = (r5) + (0x4c00u);
    r0 = (r0) + (0x9cu);
    _cfg_wr32((sp + 0x2cu), r0);
    r0 = (r5) + (0x5c00u);
    r0 = (r0) + (0x9eu);
    _cfg_wr32((sp + 0x24u), r0);
    r0 = (r5) + (0x6000u);
    r0 = (r0) + (0xca0u);
    _cfg_wr32((sp + 0x1cu), r0);
    r0 = (r5) + (0x7c00u);
    r0 = (r0) + (0xa2u);
    _cfg_wr32((sp + 0x14u), r0);
L_003a494c:;
    r0 = (r7) + ((r4 << 3u));
    r6 = _cfg_rd16(r0);
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a4be0; }
    r0 = __h18_call_003a04a0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_003a4bd4; }
    r11 = 0x0u;
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    r10 = r11;
    if (!Z) { goto L_003a498c; }
    r0 = r6;
    r0 = __h18_call_00343e10(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r11 = 0x1u; }
L_003a498c:;
    r0 = r6;
    r0 = __h18_call_002ae64c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_003a4bd4; case 1u: goto L_003a4b8c; case 2u: goto L_003a49c4; case 3u: goto L_003a4a0c; case 4u: goto L_003a4a6c; case 5u: goto L_003a4ab4; case 6u: goto L_003a4afc; case 7u: goto L_003a4b44; case 8u: goto L_003a4a54; default: break; } }
    goto L_003a4bd4;
L_003a49c4:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd8((r5 + 0x14u));
    r2 = 0x0u;
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a49ec; }
    r10 = 0x1u;
    _cfg_wr32((sp + 0x50u), r10);
L_003a49ec:;
    r0 = _cfg_rd16(r0);
    r1 = ((r6) & 0xFFFFu);
    r3 = r10;
    r0 = (r0) & (0xffu);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x44u));
    r2 = r11;
    goto L_003a4bd0;
L_003a4a0c:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd8((r5 + 0x14u));
    r2 = 0x1u;
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a4a34; }
    r10 = 0x1u;
    _cfg_wr32((sp + 0x50u), r10);
L_003a4a34:;
    r0 = _cfg_rd16(r0);
    r1 = ((r6) & 0xFFFFu);
    r3 = r10;
    r0 = (r0) & (0xffu);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x3cu));
    r2 = r11;
    goto L_003a4bd0;
L_003a4a54:;
    r1 = ((r6) & 0xFFFFu);
    r0 = _cfg_rd32((sp + 0xcu));
    r3 = 0x0u;
    r2 = r11;
    _cfg_wr32(sp, r9);
    goto L_003a4bd0;
L_003a4a6c:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd8((r5 + 0x14u));
    r2 = 0x2u;
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a4a94; }
    r10 = 0x1u;
    _cfg_wr32((sp + 0x50u), r10);
L_003a4a94:;
    r0 = _cfg_rd16(r0);
    r1 = ((r6) & 0xFFFFu);
    r3 = r10;
    r0 = (r0) & (0xffu);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x34u));
    r2 = r11;
    goto L_003a4bd0;
L_003a4ab4:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd8((r5 + 0x14u));
    r2 = 0x3u;
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a4adc; }
    r10 = 0x1u;
    _cfg_wr32((sp + 0x50u), r10);
L_003a4adc:;
    r0 = _cfg_rd16(r0);
    r1 = ((r6) & 0xFFFFu);
    r3 = r10;
    r0 = (r0) & (0xffu);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x2cu));
    r2 = r11;
    goto L_003a4bd0;
L_003a4afc:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd8((r5 + 0x14u));
    r2 = 0x4u;
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a4b24; }
    r10 = 0x1u;
    _cfg_wr32((sp + 0x50u), r10);
L_003a4b24:;
    r0 = _cfg_rd16(r0);
    r1 = ((r6) & 0xFFFFu);
    r3 = r10;
    r0 = (r0) & (0xffu);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x24u));
    r2 = r11;
    goto L_003a4bd0;
L_003a4b44:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd8((r5 + 0x14u));
    r2 = 0x5u;
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a4b6c; }
    r10 = 0x1u;
    _cfg_wr32((sp + 0x50u), r10);
L_003a4b6c:;
    r0 = _cfg_rd16(r0);
    r1 = ((r6) & 0xFFFFu);
    r3 = r10;
    r0 = (r0) & (0xffu);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x1cu));
    r2 = r11;
    goto L_003a4bd0;
L_003a4b8c:;
    r1 = _cfg_rd32((r5 + 0x18u));
    r0 = _cfg_rd8((r5 + 0x14u));
    r2 = 0x0u;
    r0 = __h18_call_002c0c04(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = _cfg_rd16(r0); }
    if (!Z) { (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V); }
    if (Z) { goto L_003a4bb4; }
    r10 = 0x1u;
    _cfg_wr32((sp + 0x50u), r10);
L_003a4bb4:;
    r0 = _cfg_rd16(r0);
    r1 = ((r6) & 0xFFFFu);
    r3 = r10;
    r0 = (r0) & (0xffu);
    _cfg_wr32(sp, r0);
    r0 = _cfg_rd32((sp + 0x14u));
    r2 = r11;
L_003a4bd0:;
    r0 = __h18_call_00230680(r0, r1, r2, r3);
L_003a4bd4:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N != V) { goto L_003a494c; }
L_003a4be0:;
    r4 = 0x0u;
    r1 = 0x9u;
    r7 = 0x1u;
L_003a4bec:;
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V); }
    if (!Z) { r0 = 0x0u; }
    if (Z) { goto L_003a4c68; }
L_003a4bfc:;
    r2 = (r4) + ((r4 << 11u));
    _cfg_wr32((sp + 0x4u), r0);
    r0 = (r4) + ((r4 << 1u));
    r2 = (r5) + ((r2 << 1u));
    r0 = ((r4 << 5u)) - (r0);
    r2 = (r2) + (0x1c00u);
    r6 = (r5) + ((r0 << 2u));
    _cfg_wr32(sp, r7);
    r2 = _cfg_rd16((r2 + 0x94u));
    r0 = (r6) + (0x880u);
    r3 = 0x0u;
    r0 = __h18_call_002338c4(r0, r1, r2, r3);
    r0 = (r6) + (0x880u);
    r1 = 0x1u;
    r0 = r0;
    r0 = (r6) + (0x880u);
    r1 = 0x0u;
    _cfg_wr8((r6 + 0x88du), r7);
    r0 = __h18_call_002305c8(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x9u, N, Z, C, V);
    if (N == V) { goto L_003a4c70; }
    (void)_cfg_sub_f(r4, 0x7u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r4, 0x8u, N, Z, C, V); }
    r1 = 0x9u;
    if (Z) { r1 = 0xau; }
    if (!Z) { goto L_003a4bec; }
L_003a4c68:;
    r0 = 0x1u;
    goto L_003a4bfc;
L_003a4c70:;
    r0 = _cfg_rd32((sp + 0x50u));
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
};

// DECOMP_FUNC(0x001191e8, 1160)
extern "C" __attribute__((naked)) void ui_func_001191e8() {
    asm volatile(
        ".arm\n"
        ".hword 0x47f0, 0xe92d, 0x13d8, 0xe59f\n"
        ".hword 0x8b08, 0xed2d, 0xd010, 0xe24d\n"
        ".hword 0x4000, 0xe591, 0xaaf0, 0xeddf\n"
        ".hword 0x8af0, 0xeddf, 0x9a6a, 0xeef0\n"
        ".hword 0x9a68, 0xeeb0, 0x1e94, 0xe5d4\n"
        ".hword 0x0000, 0xe351, 0x0001, 0x1a00\n"
        ".hword 0x0000, 0xe350, 0x9aeb, 0x1ddf\n"
        ".hword 0x0000, 0xe3a0, 0x8a69, 0xeeb0\n"
        ".hword 0x9bae, 0xeb06, 0x6e90, 0xe594\n"
        ".hword 0x0000, 0xe350, 0x0004, 0x1a00\n"
        ".hword 0x0001, 0xe356, 0x0002, 0xda00\n"
        ".hword 0x6001, 0xe246, 0x0001, 0xe356\n"
        ".hword 0x6001, 0xb3a0, 0x9380, 0xe59f\n"
        ".hword 0x1000, 0xe3a0, 0x0001, 0xe3a0\n"
        ".hword 0x5000, 0xe599, 0xb346, 0xeb06\n"
        ".hword 0x5a01, 0xe285, 0x5f93, 0xe285\n"
        ".hword 0x8000, 0xe3a0, 0x1000, 0xe595\n"
        ".hword 0x2001, 0xe281, 0x3101, 0xe085\n"
        ".hword 0x1008, 0xe593, 0x3102, 0xe085\n"
        ".hword 0x2000, 0xe585, 0x0008, 0xe583\n"
        ".hword 0x2018, 0xe5d5, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe595, 0xff31, 0xe12f\n"
        ".hword 0x8018, 0xe5c5, 0x0ed0, 0xe594\n"
        ".hword 0xbaca, 0xeddf, 0xaaca, 0xed9f\n"
        ".hword 0x00ff, 0xe310, 0xa001, 0xe3a0\n"
        ".hword 0x0041, 0x0a00, 0x7fe8, 0xe594\n"
        ".hword 0x0000, 0xe356, 0x0007, 0x0a00\n"
        ".hword 0x6a10, 0xee00, 0x0ac0, 0xeef8\n"
        ".hword 0x0a6b, 0xeeb0, 0x8287, 0xeb06\n"
        ".hword 0x0a80, 0xeec9, 0x9a60, 0xeef0\n"
        ".hword 0x0a00, 0xeec9, 0x9a60, 0xeeb0\n"
        ".hword 0x0a05, 0xedd7, 0x0a06, 0xed97\n"
        ".hword 0xa03c, 0xe587, 0x0ae0, 0xeef8\n"
        ".hword 0x0ac0, 0xeeb8, 0xa040, 0xe587\n"
        ".hword 0x5000, 0xe599, 0x2000, 0xe3a0\n"
        ".hword 0x1001, 0xe3a0, 0x0006, 0xe3a0\n"
        ".hword 0xbaa0, 0xee89, 0x9a00, 0xeec9\n"
        ".hword 0xb321, 0xeb06, 0x5a01, 0xe285\n"
        ".hword 0x5fab, 0xe285, 0x1000, 0xe595\n"
        ".hword 0x2101, 0xe085, 0x1008, 0xe592\n"
        ".hword 0x0008, 0xe582, 0x2018, 0xe5d5\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0002, 0x0a00, 0x101c, 0xe595\n"
        ".hword 0xff31, 0xe12f, 0x8018, 0xe5c5\n"
        ".hword 0x0000, 0xe599, 0x1007, 0xe1a0\n"
        ".hword 0xa277, 0xeb06, 0x6a4a, 0xeef0\n"
        ".hword 0x9a03, 0xedcd, 0x0b03, 0xe284\n"
        ".hword 0x7a69, 0xeef0, 0x7a4b, 0xeeb0\n"
        ".hword 0x6a02, 0xedcd, 0x6a01, 0xedcd\n"
        ".hword 0x6a00, 0xedcd, 0x1ab1, 0xed90\n"
        ".hword 0x3ed0, 0xe594, 0x6a4b, 0xeeb0\n"
        ".hword 0x5a41, 0xeef0, 0x1003, 0xe1a0\n"
        ".hword 0x4a41, 0xeeb0, 0x2a41, 0xeef0\n"
        ".hword 0x5aad, 0xed90, 0x4aa9, 0xedd0\n"
        ".hword 0x3aac, 0xedd0, 0x3aa8, 0xed90\n"
        ".hword 0x2aab, 0xed90, 0x1aa7, 0xedd0\n"
        ".hword 0x0aaa, 0xedd0, 0x0aa6, 0xed90\n"
        ".hword 0x2001, 0xe1a0, 0x0001, 0xe1a0\n"
        ".hword 0x8456, 0xeb06, 0x0ed4, 0xe594\n"
        ".hword 0x00ff, 0xe310, 0x0037, 0x0a00\n"
        ".hword 0x1fdc, 0xe594, 0x0a68, 0xeeb0\n"
        ".hword 0x0014, 0xe281, 0x0a02, 0xecd0\n"
        ".hword 0x803c, 0xe581, 0x8040, 0xe581\n"
        ".hword 0x0000, 0xe599, 0x1ae0, 0xeef8\n"
        ".hword 0x0ac1, 0xeef8, 0x9a21, 0xeec8\n"
        ".hword 0x9a20, 0xee80, 0xa24e, 0xeb06\n"
        ".hword 0x5000, 0xe599, 0x2000, 0xe3a0\n"
        ".hword 0x1007, 0xe3a0, 0x0006, 0xe3a0\n"
        ".hword 0xb2e3, 0xeb06, 0x5a01, 0xe285\n"
        ".hword 0x5fab, 0xe285, 0x1000, 0xe595\n"
        ".hword 0x2101, 0xe085, 0x1008, 0xe592\n"
        ".hword 0x0008, 0xe582, 0x2018, 0xe5d5\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0002, 0x0a00, 0x101c, 0xe595\n"
        ".hword 0xff31, 0xe12f, 0x8018, 0xe5c5\n"
        ".hword 0x0a4a, 0xeeb0, 0x9a03, 0xed8d\n"
        ".hword 0x1b03, 0xe284, 0x3a6a, 0xeef0\n"
        ".hword 0x1a68, 0xeef0, 0x0a02, 0xed8d\n"
        ".hword 0x0a01, 0xed8d, 0x0a00, 0xed8d\n"
        ".hword 0x1ab1, 0xed91, 0x3ed4, 0xe594\n"
        ".hword 0x7a49, 0xeef0, 0x7a69, 0xeeb0\n"
        ".hword 0x0003, 0xe1a0, 0x6a40, 0xeef0\n"
        ".hword 0x6a69, 0xeeb0, 0x5a41, 0xeef0\n"
        ".hword 0x5a63, 0xeeb0, 0x4a61, 0xeef0\n"
        ".hword 0x4a41, 0xeeb0, 0x3a40, 0xeeb0\n"
        ".hword 0x2a41, 0xeef0, 0x2a40, 0xeeb0\n"
        ".hword 0x0a40, 0xeef0, 0x2000, 0xe1a0\n"
        ".hword 0x1000, 0xe1a0, 0x841b, 0xeb06\n"
        ".hword 0x0ed8, 0xe594, 0x00ff, 0xe310\n"
        ".hword 0x003d, 0x0a00, 0x5000, 0xe599\n"
        ".hword 0x2000, 0xe3a0, 0x1001, 0xe3a0\n"
        ".hword 0x0006, 0xe3a0, 0xb2b4, 0xeb06\n"
        ".hword 0x5a01, 0xe285, 0x5fab, 0xe285\n"
        ".hword 0x1000, 0xe595, 0x2101, 0xe085\n"
        ".hword 0x1008, 0xe592, 0x0008, 0xe582\n"
        ".hword 0x2018, 0xe5d5, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe595, 0xff31, 0xe12f\n"
        ".hword 0x8018, 0xe5c5, 0x9a68, 0xeeb0\n"
        ".hword 0x0a6b, 0xeeb0, 0x5fe4, 0xe594\n"
        ".hword 0x0a32, 0xeddf, 0x81f7, 0xeb06\n"
        ".hword 0x0a00, 0xeec8, 0x1a06, 0xedd5\n"
        ".hword 0x1005, 0xe1a0, 0x1ae1, 0xeef8\n"
        ".hword 0x1a00, 0xee89, 0x0a05, 0xed95\n"
        ".hword 0xa03c, 0xe585, 0xa040, 0xe585\n"
        ".hword 0x0ac0, 0xeeb8, 0x0000, 0xe599\n"
        ".hword 0x8a21, 0xee81, 0x9a80, 0xee80\n"
        ".hword 0xa1fb, 0xeb06, 0x0a4a, 0xeeb0\n"
        ".hword 0x8a03, 0xed8d, 0x0b03, 0xe284\n"
        ".hword 0x3a6a, 0xeef0, 0x1a68, 0xeef0\n"
        ".hword 0x0a02, 0xed8d, 0x0a01, 0xed8d\n"
        ".hword 0x0a00, 0xed8d, 0x1ab1, 0xed90\n"
        ".hword 0x3ed8, 0xe594, 0x7a48, 0xeef0\n"
        ".hword 0x7a49, 0xeeb0, 0x0003, 0xe1a0\n"
        ".hword 0x6a40, 0xeef0, 0x6a49, 0xeeb0\n"
        ".hword 0x5a41, 0xeef0, 0x5a63, 0xeeb0\n"
        ".hword 0x4a61, 0xeef0, 0x4a41, 0xeeb0\n"
        ".hword 0x3a40, 0xeeb0, 0x2a41, 0xeef0\n"
        ".hword 0x2a40, 0xeeb0, 0x0a40, 0xeef0\n"
        ".hword 0x2000, 0xe1a0, 0x1000, 0xe1a0\n"
        ".hword 0x83da, 0xeb06, 0x2000, 0xe3a0\n"
        ".hword 0x1007, 0xe3a0, 0x0006, 0xe3a0\n"
        ".hword 0x0007, 0xea00, 0x0000, 0x4370\n"
        ".hword 0x0000, 0x43c8, 0xe278, 0x0043\n"
        ".hword 0x0000, 0x43f0, 0xea00, 0x0044\n"
        ".hword 0x0000, 0x4000, 0x0000, 0x0000\n"
        ".hword 0x0000, 0x3f80, 0x4000, 0xe599\n"
        ".hword 0xb26d, 0xeb06, 0x4a01, 0xe284\n"
        ".hword 0x4fab, 0xe284, 0x1000, 0xe594\n"
        ".hword 0x2101, 0xe084, 0x1008, 0xe592\n"
        ".hword 0x0008, 0xe582, 0x2018, 0xe5d4\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0002, 0x0a00, 0x101c, 0xe594\n"
        ".hword 0xff31, 0xe12f, 0x8018, 0xe5c4\n"
        ".hword 0x0000, 0xe599, 0x4a01, 0xe280\n"
        ".hword 0x4f93, 0xe284, 0x0000, 0xe594\n"
        ".hword 0x1100, 0xe084, 0x0001, 0xe240\n"
        ".hword 0x1008, 0xe591, 0x0000, 0xe584\n"
        ".hword 0x0100, 0xe084, 0x2018, 0xe5d4\n"
        ".hword 0x0008, 0xe590, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0x8018, 0xe5c4, 0xd010, 0xe28d\n"
        ".hword 0x8b08, 0xecbd, 0x87f0, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x003a3570, 1160)
extern "C" u32 __h18_lift_003a3570(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("shop_func_003a3570");
extern "C" u32 __h18_lift_003a3570(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r7 = 0x1u;
    r0 = _cfg_rd32((r0 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a36a8; }
    r9 = 0x323232ffu;
    r5 = (r4) + (0x400u);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    r6 = 0x0u;
    r8 = 0x4u;
    r5 = (r5) + (0x54u);
    if (Z) { goto L_003a3770; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V); }
    if (!Z) { goto L_003a38c8; }
    r0 = _cfg_rd32((r4 + 0x168u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x16cu));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = r5;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r10 = r0;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r10;
    r0 = (r4) + (0x380u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = r5;
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a38c8; }
    r0 = __h18_call_00291154(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a3634; }
    r0 = __h18_call_00291140(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x15c00u);
    r0 = (r0) + (0x12cu);
    r0 = _cfg_rd32(r0);
    r1 = (r0) + (0x4u);
    r0 = sp;
    r0 = __h18_call_0022ebcc(r0, r1, r2, r3);
    r1 = r9;
    r0 = (r0) + (0x40u);
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
L_003a3634:;
    /* nop */
    r0 = __h18_call_0029111c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a38c8; }
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    r1 = r9;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop */
    if (Z) { return __h18_call_003a39c0(r0, r1, r2, r3); }
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x15c00u);
    r0 = (r0) + (0x12cu);
    r1 = 0x1u;
    r0 = _cfg_rd32(r0);
    _cfg_wr32((r4 + 0x860u), r0);
    r0 = r4;
    r0 = __h18_call_0023046c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
    _cfg_wr32((r4 + 0x4u), r8);
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    r0 = r4;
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
    return __h18_call_002303c8(r0, r1, r2, r3);
L_003a36a8:;
    r0 = _cfg_rd32(r4);
    _cfg_logic_f((r0) & (0x4u), N, Z);
    if (Z) { goto L_003a3714; }
    r0 = _cfg_rd32((r4 + 0x160u));
    r1 = (0x3a36c0u) + (0x2d8u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x168u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
L_003a36d0:;
    r0 = _cfg_rd32((r4 + 0x168u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = _cfg_rd32(r4);
    r1 = 0x0u;
    r0 = (r0) | (0x4u);
    _cfg_wr32(r4, r0);
    r0 = r4;
    r0 = __h18_call_0022e9ac(r0, r1, r2, r3);
    r1 = 0x0u;
    r0 = r4;
    r0 = __h18_call_0022e8d4(r0, r1, r2, r3);
    r1 = 0x1u;
    r0 = (r4) + (0x3a8u);
    r0 = __h18_call_002333d4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    return __h18_call_003a39f0(r0, r1, r2, r3);
L_003a3714:;
    r0 = _cfg_rd8((r4 + 0x1du));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003a3748; }
    r0 = _cfg_rd32((r4 + 0x160u));
    r1 = (0x3a372cu) + (0x278u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x168u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003a36d0;
L_003a3748:;
    r0 = _cfg_rd32((r4 + 0x160u));
    r1 = (0x3a3754u) + (0x260u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x168u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    /* nop */
    /* nop */
    goto L_003a36d0;
L_003a3770:;
    r0 = _cfg_rd32((r4 + 0x168u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x16cu));
    /* nop */
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_002bf9f0(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r10 = r0;
    r0 = r5;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r1 = r0;
    r2 = r10;
    r0 = (r4) + (0x380u);
    r0 = __h18_call_002313d4(r0, r1, r2, r3);
    r0 = r5;
    /* nop */
    r0 = _cfg_rd8s((r0 + 0x8au));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a38c8; }
    r0 = _cfg_rd32(r4);
    r0 = (r0) & ~(0xf00u);
    _cfg_wr32(r4, r0);
    r0 = __h18_call_00291154(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a3814; }
    r0 = __h18_call_00291140(r0, r1, r2, r3);
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x15c00u);
    r0 = (r0) + (0x12cu);
    r1 = _cfg_rd32(r0);
    r0 = sp;
    r0 = __h18_call_0022ebcc(r0, r1, r2, r3);
    r1 = r9;
    r0 = (r0) + (0x40u);
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
L_003a3814:;
    /* nop */
    r0 = __h18_call_0029111c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a38c8; }
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    r1 = r9;
    r0 = 0x0u;
    r0 = __h18_call_0029f10c(r0, r1, r2, r3);
    /* nop */
    /* nop */
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    /* nop */
    if (Z) { goto L_003a38b4; }
    r0 = (r4) + ((r0 << 2u));
    r0 = (r0) + (0x15c00u);
    r0 = (r0) + (0x12cu);
    r5 = (r4) + (0x15c00u);
    r0 = _cfg_rd32(r0);
    r9 = (r4) + (0x15c00u);
    r5 = (r5) + (0x13cu);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r9 = (r9) + (0x12cu);
    if (Z) { goto L_003a38cc; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003a3908; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_003a3970; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_003a38c8; }
    r0 = 0x8u;
    _cfg_wr32((r4 + 0x860u), r0);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0022fe4c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r8);
    r4 = (r4 + 0x4u);
    _cfg_wr32((r4 + 0x4u), r6);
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
    return __h18_call_00297128(r0, r1, r2, r3);
L_003a38b4:;
    r0 = 0x1u;
    r0 = __h18_call_0029cee4(r0, r1, r2, r3);
    r4 = (r4) + (0x4u);
    r0 = 0xcu;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r6);
    }
L_003a38c8:;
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
L_003a38cc:;
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0022e9ac(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003a3920; }
    r0 = 0x15d65u;
    r1 = 0x1u;
    r5 = (r4) + (r0);
    r0 = r4;
    _cfg_wr8(r5, r7);
    r0 = __h18_call_0022e8d4(r0, r1, r2, r3);
    r0 = 0x3u;
    _cfg_wr32((r4 + 0x8u), r0);
    goto L_003a3968;
L_003a3908:;
    r1 = 0x2u;
    r0 = r4;
    r0 = __h18_call_0022e9ac(r0, r1, r2, r3);
    r0 = _cfg_rd32(r5);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_003a394c; }
L_003a3920:;
    r0 = _cfg_rd32(r9);
    r1 = 0x1u;
    _cfg_wr32((r4 + 0x860u), r0);
    r0 = r4;
    r0 = __h18_call_0023046c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r6);
    _cfg_wr32((r4 + 0x4u), r8);
    r0 = __h18_call_00297128(r0, r1, r2, r3);
    r0 = r4;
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
    return __h18_call_002303c8(r0, r1, r2, r3);
L_003a394c:;
    r5 = (r4) + (0x15c00u);
    r5 = (r5) + (0x164u);
    r1 = 0x2u;
    r0 = r4;
    _cfg_wr8(r5, r7);
    r0 = __h18_call_0022e8d4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x8u), r8);
L_003a3968:;
    _cfg_wr8(r5, r6);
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
L_003a3970:;
    r0 = 0x7u;
    _cfg_wr32((r4 + 0x860u), r0);
    r1 = 0x1u;
    r0 = r4;
    r0 = __h18_call_0023046c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x4u), r8);
    r4 = (r4 + 0x4u);
    _cfg_wr32((r4 + 0x4u), r6);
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
    return __h18_call_00297128(r0, r1, r2, r3);
    return r0;
};

// DECOMP_FUNC(0x00122990, 1176)
extern "C" u32 __h18_lift_00122990(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_00122990");
extern "C" u32 __h18_lift_00122990(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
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
    r7 = 0x4655c0u;
    r1 = 0x868u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(r7, r0);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r4 = 0x0u;
    r6 = 0x4u;
    r5 = 0x1u;
    _cfg_wr8((r0 + 0x18u), r4);
    _cfg_wr8((r0 + 0x19u), r4);
    _cfg_wr32((r0 + 0x10u), r6);
    _cfg_wr32((r0 + 0x14u), r6);
    _cfg_wr8((r0 + 0x1au), r5);
    _cfg_wr8((r0 + 0x1bu), r4);
    _cfg_wr32((r0 + 0x1cu), r4);
    _cfg_wr8((r0 + 0x30u), r4);
    _cfg_wr32((r0 + 0x20u), r4);
    _cfg_wr32((r0 + 0x24u), r4);
    r2 = 0x405u;
    _cfg_wr32((r0 + 0x28u), r4);
    r3 = (r0) + (0x34u);
    _cfg_wr32((r0 + 0x2cu), r4);
    r1 = (r5) + (0x900u);
    _cfg_wr8((r0 + 0x3cu), r4);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = (r0) + (0x4cu);
    s[16] = 0x0u;
    s[17] = 0x3f800000u;
    _cfg_wr32((r0 + 0x40u), s[16]);
    _cfg_wr32((r0 + 0x44u), s[16]);
    _cfg_wr8((r0 + 0x54u), r4);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r1 = 0x80u;
    _cfg_wr32((r0 + 0x48u), s[16]);
    _cfg_wr32((r0 + 0x58u), r4);
    _cfg_wr32((r0 + 0x5cu), r4);
    _cfg_wr32((r0 + 0x68u), r4);
    _cfg_wr8((r0 + 0x104u), r4);
    _cfg_wr8((r0 + 0x107u), r4);
    _cfg_wr32((r0 + 0xf8u), r4);
    _cfg_wr32((r0 + 0x60u), r4);
    _cfg_wr32((r0 + 0x6cu), r4);
    _cfg_wr8((r0 + 0x105u), r4);
    _cfg_wr8((r0 + 0x108u), r4);
    _cfg_wr32((r0 + 0xfcu), r4);
    _cfg_wr32((r0 + 0x64u), r4);
    _cfg_wr32((r0 + 0x70u), r4);
    _cfg_wr8((r0 + 0x106u), r4);
    _cfg_wr8((r0 + 0x109u), r4);
    _cfg_wr32((r0 + 0x100u), r4);
    r0 = (r0) + (0x74u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
    r2 = 0x10u;
    _cfg_wr32((r0 + 0xf4u), r4);
L_00122a78:;
    r3 = (r0) + ((r1 << 4u));
    r7 = (r3) + (0x2a0u);
    r2 = _cfg_sub_f(r2, 0x1u, N, Z, C, V);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, s[16]);
    _cfg_wr32(_b + 4u, s[17]);
    }
    r1 = (r1) + (0x1u);
    _cfg_wr32((r3 + 0x29cu), s[16]);
    _cfg_wr32((r3 + 0x298u), s[16]);
    if (!Z) { goto L_00122a78; }
L_00122a98:;
    r3 = (r0) + ((r2 << 4u));
    s[0] = _cfg_rd32((r3 + 0x298u));
    r1 = s[0];
    r12 = (r1) & ~(0x80000000u); _cfg_logic_f(r12, N, Z);
    if (Z) { goto L_00122ab8; }
    r12 = (r1 << 1u);
    r12 = (r12 >> 24u);
    r12 = (r12) - (0x40u);
L_00122ab8:;
    lr = (r1 << 9u);
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    lr = (lr >> 16u);
    r1 = (r1 >> 31u);
    if (N == V) { r12 = (lr) | ((r12 << 16u)); }
    if (N == V) { r12 = (r12) | ((r1 << 23u)); }
    s[0] = _cfg_rd32((r3 + 0x29cu));
    if (N != V) { r12 = (r1 << 23u); }
    r1 = s[0];
    lr = (r1) & ~(0x80000000u); _cfg_logic_f(lr, N, Z);
    if (Z) { goto L_00122af0; }
    lr = (r1 << 1u);
    lr = (lr >> 24u);
    lr = (lr) - (0x40u);
L_00122af0:;
    r7 = (r1 << 9u);
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    r7 = (r7 >> 16u);
    r1 = (r1 >> 31u);
    if (N == V) { lr = (r7) | ((lr << 16u)); }
    if (N == V) { lr = (lr) | ((r1 << 23u)); }
    s[0] = _cfg_rd32((r3 + 0x2a0u));
    if (N != V) { lr = (r1 << 23u); }
    r1 = s[0];
    r7 = (r1) & ~(0x80000000u); _cfg_logic_f(r7, N, Z);
    if (Z) { goto L_00122b28; }
    r7 = (r1 << 1u);
    r7 = (r7 >> 24u);
    r7 = (r7) - (0x40u);
L_00122b28:;
    r8 = (r1 << 9u);
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    r8 = (r8 >> 16u);
    r1 = (r1 >> 31u);
    if (N == V) { r7 = (r8) | ((r7 << 16u)); }
    if (N == V) { r7 = (r7) | ((r1 << 23u)); }
    s[0] = _cfg_rd32((r3 + 0x2a4u));
    if (N != V) { r7 = (r1 << 23u); }
    r1 = s[0];
    r3 = (r1) & ~(0x80000000u); _cfg_logic_f(r3, N, Z);
    if (Z) { goto L_00122b60; }
    r3 = (r1 << 1u);
    r3 = (r3 >> 24u);
    r3 = (r3) - (0x40u);
L_00122b60:;
    r8 = (r1 << 9u);
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r8 = (r8 >> 16u);
    if (N == V) { r3 = (r8) | ((r3 << 16u)); }
    r1 = (r1 >> 31u);
    r8 = (lr << 8u);
    if (N == V) { r1 = (r3) | ((r1 << 23u)); }
    if (N != V) { r1 = (r1 << 23u); }
    r9 = (r8 >> 16u);
    r3 = (r7 >> 16u);
    r8 = (r2) + ((r2 << 1u));
    r3 = (r3) | ((r1 << 8u));
    r1 = (r0) + ((r8 << 2u));
    r1 = (r1) + (0x398u);
    r7 = (r9) | ((r7 << 16u));
    r12 = (r12) | ((lr << 24u));
    r2 = (r2) + (0x1u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r3);
    _cfg_wr32(_b + 4u, r7);
    _cfg_wr32(_b + 8u, r12);
    }
    (void)_cfg_sub_f(r2, 0x10u, N, Z, C, V);
    if (N != V) { goto L_00122a98; }
    r12 = 0x1406u;
    r1 = 0x0u;
    r3 = 0x10u;
L_00122bbc:;
    r2 = (r1) + ((r1 << 1u));
    r3 = _cfg_sub_f(r3, 0x1u, N, Z, C, V);
    r2 = (r0) + ((r2 << 3u));
    r1 = (r1) + (0x1u);
    _cfg_wr8((r2 + 0x46du), r4);
    _cfg_wr32((r2 + 0x468u), r4);
    r2 = (r2) + (0x400u);
    r2 = (r2) + (0x5cu);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r6);
    _cfg_wr32(_b + 4u, r12);
    }
    if (!Z) { goto L_00122bbc; }
    _cfg_wr32((r0 + 0x5d8u), r4);
    _cfg_wr32((r0 + 0x5dcu), r4);
    _cfg_wr32((r0 + 0x5e0u), r4);
    _cfg_wr8((r0 + 0x648u), r4);
    _cfg_wr32((r0 + 0x5e4u), r4);
    lr = 0x207u;
    _cfg_wr32((r0 + 0x5e8u), r4);
    _cfg_wr32((r0 + 0x5ecu), r4);
    _cfg_wr32((r0 + 0x5f0u), r4);
    r1 = (r0) + (0x400u);
    _cfg_wr8((r0 + 0x649u), r4);
    _cfg_wr32((r0 + 0x5f4u), lr);
    _cfg_wr32((r1 + 0x1f8u), s[16]);
    _cfg_wr8((r0 + 0x64au), r4);
    r2 = 0x1e00u;
    _cfg_wr32((r0 + 0x5fcu), lr);
    _cfg_wr32((r0 + 0x600u), r4);
    r3 = (~(0x0u));
    _cfg_wr32((r0 + 0x608u), r2);
    _cfg_wr32((r0 + 0x604u), r3);
    _cfg_wr32((r0 + 0x60cu), r2);
    r12 = (lr) & ~(_cfg_asr32(r2, 8u));
    _cfg_wr32((r0 + 0x610u), r2);
    _cfg_wr8((r0 + 0x64bu), r4);
    _cfg_wr32((r0 + 0x614u), r12);
    _cfg_wr8((r0 + 0x64fu), r4);
    _cfg_wr32((r0 + 0x650u), r12);
    _cfg_wr8((r0 + 0x64cu), r4);
    _cfg_wr32((r0 + 0x618u), r5);
    _cfg_wr32((r0 + 0x61cu), r5);
    lr = 0x8006u;
    _cfg_wr32((r0 + 0x620u), r4);
    _cfg_wr32((r0 + 0x624u), r4);
    r2 = 0x1503u;
    r12 = 0x6030u;
    _cfg_wr8((r0 + 0x64du), r4);
    r6 = (r0) + (0x640u);
    _cfg_wr32((r0 + 0x628u), lr);
    _cfg_wr32((r0 + 0x62cu), lr);
    { u32 _b = r6;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r12);
    }
    r2 = (~(0xff000000u));
    _cfg_wr32((r1 + 0x23cu), s[16]);
    _cfg_wr32((r1 + 0x238u), s[16]);
    _cfg_wr32((r1 + 0x234u), s[16]);
    _cfg_wr32((r1 + 0x230u), s[16]);
    _cfg_wr8((r0 + 0x658u), r5);
    _cfg_wr32((r0 + 0x65cu), r3);
    _cfg_wr32((r0 + 0x678u), r4);
    _cfg_wr32((r1 + 0x270u), s[17]);
    _cfg_wr32((r0 + 0x67cu), r2);
    r2 = _cfg_asr32(r2, 8u);
    _cfg_wr32((r0 + 0x680u), r2);
    r3 = (~(0xff000000u));
    _cfg_wr32((r0 + 0x674u), r3);
    _cfg_wr8((r0 + 0x657u), r5);
    _cfg_wr8((r0 + 0x656u), r5);
    _cfg_wr8((r0 + 0x655u), r5);
    _cfg_wr8((r0 + 0x654u), r5);
    _cfg_wr32((r1 + 0x26cu), s[16]);
    _cfg_wr32((r1 + 0x268u), s[16]);
    _cfg_wr32((r1 + 0x264u), s[16]);
    _cfg_wr32((r1 + 0x260u), s[16]);
    _cfg_wr32((r0 + 0x684u), r4);
    _cfg_wr8((r0 + 0x690u), r4);
    _cfg_wr8((r0 + 0x691u), r4);
    _cfg_wr8((r0 + 0x692u), r4);
    _cfg_wr8((r0 + 0x693u), r4);
    _cfg_wr32((r0 + 0x698u), r4);
    r2 = 0x3u;
    _cfg_wr32((r0 + 0x69cu), r4);
    _cfg_wr32((r0 + 0x68cu), r2);
    _cfg_wr32((r0 + 0x688u), r4);
    _cfg_wr32((r0 + 0x6a0u), r4);
    _cfg_wr32((r0 + 0x6e8u), r4);
    _cfg_wr32((r0 + 0x6e4u), r4);
    _cfg_wr32((r1 + 0x32cu), r4);
    _cfg_wr32((r1 + 0x330u), r4);
    _cfg_wr32((r1 + 0x334u), r4);
    _cfg_wr32((r1 + 0x338u), r4);
    _cfg_wr32((r1 + 0x33cu), r4);
    _cfg_wr32((r1 + 0x340u), r4);
    _cfg_wr32((r1 + 0x344u), r4);
    _cfg_wr32((r1 + 0x348u), r4);
    _cfg_wr32((r1 + 0x34cu), r4);
    _cfg_wr32((r1 + 0x350u), r4);
    _cfg_wr32((r1 + 0x354u), r4);
    _cfg_wr32((r1 + 0x358u), r4);
    _cfg_wr32((r1 + 0x35cu), r4);
    _cfg_wr32((r1 + 0x360u), r4);
    goto L_00122d74;
L_00122d74:;
    _cfg_wr32((r1 + 0x364u), r4);
    _cfg_wr32((r1 + 0x368u), r4);
    _cfg_wr32((r1 + 0x2a4u), r4);
    _cfg_wr32((r1 + 0x2a8u), r4);
    _cfg_wr32((r1 + 0x2acu), r4);
    _cfg_wr32((r1 + 0x2b0u), r4);
    _cfg_wr32((r1 + 0x2b4u), r4);
    _cfg_wr32((r1 + 0x2b8u), r4);
    _cfg_wr32((r1 + 0x2bcu), r4);
    _cfg_wr32((r1 + 0x2c0u), r4);
    _cfg_wr32((r1 + 0x2c4u), r4);
    _cfg_wr32((r1 + 0x2c8u), r4);
    _cfg_wr32((r1 + 0x2ccu), r4);
    _cfg_wr32((r1 + 0x2d0u), r4);
    _cfg_wr32((r1 + 0x2d4u), r4);
    _cfg_wr32((r1 + 0x2d8u), r4);
    _cfg_wr32((r1 + 0x2dcu), r4);
    _cfg_wr32((r1 + 0x2e0u), r4);
    _cfg_wr32((r1 + 0x2ecu), r4);
    _cfg_wr32((r1 + 0x2f0u), r4);
    _cfg_wr32((r1 + 0x2f4u), r4);
    _cfg_wr32((r1 + 0x2f8u), r4);
    _cfg_wr32((r1 + 0x2fcu), r4);
    _cfg_wr32((r1 + 0x300u), r4);
    _cfg_wr32((r1 + 0x304u), r4);
    _cfg_wr32((r1 + 0x308u), r4);
    _cfg_wr32((r1 + 0x30cu), r4);
    _cfg_wr32((r1 + 0x310u), r4);
    _cfg_wr32((r1 + 0x314u), r4);
    _cfg_wr32((r1 + 0x318u), r4);
    _cfg_wr32((r1 + 0x31cu), r4);
    _cfg_wr32((r1 + 0x320u), r4);
    _cfg_wr32((r1 + 0x324u), r4);
    _cfg_wr32((r1 + 0x328u), r4);
    _cfg_wr32((r0 + 0x770u), r4);
    _cfg_wr8((r0 + 0x81cu), r4);
    _cfg_wr32((r0 + 0x820u), r4);
    _cfg_wr32((r0 + 0x824u), r4);
    r0 = (r0 + 0x824u);
    r2 = 0xffu;
    r1 = 0x40u;
    r0 = (r0) + (0x4u);
    r0 = __h18_call_002c4450(r0, r1, r2, r3);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r0 = 0x0u;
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
};

extern "C" u32 __h18_call_0026ee9c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0026ee9c"); // 0x0026ee9c
extern "C" u32 __h18_call_002d29ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_002d29ac"); // 0x002d29ac
extern "C" u32 __h18_call_00287b64(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_00287b64"); // 0x00287b64
extern "C" u32 __h18_call_002762e8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002762e8"); // 0x002762e8
// DECOMP_FUNC(0x0028075c, 1180)
extern "C" u32 __h18_lift_0028075c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0028075c");
extern "C" u32 __h18_lift_0028075c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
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
    r1 = r0;
    r0 = 0x0u;
    r2 = (~(0x0u));
    r7 = r0;
    r9 = 0x446fe8u;
    r8 = 0x49f91cu;
    r4 = 0x493c5cu;
    r5 = r0;
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x4u);
    r10 = (r8) + (0x200u);
    _cfg_wr8(r9, r0);
    r6 = _cfg_rd32((r9 + 0x14u));
    s[16] = 0x42340000u;
    { u32 _b = r1;
    s[17] = _cfg_rd32(_b + 0u);
    s[18] = _cfg_rd32(_b + 4u);
    s[19] = _cfg_rd32(_b + 8u);
    }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    _cfg_wr16((r10 + 0x24u), r0);
    if (!Z && (N == V)) { s[20] = 0x0u; }
    _cfg_wr8((r8 + 0x30u), r2);
    if (!Z && (N == V)) { r11 = (r4) + (0xac00u); }
    _cfg_wr8((r8 + 0x32u), r2);
    if (Z || (N != V)) { goto L_00280be8; }
L_002807b8:;
    r0 = _cfg_rd8((r4 + 0x8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00280bd8; }
    s[0] = s[17];
    r0 = (r4) + (0xcu);
    s[1] = s[18];
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    s[5] = _cfg_rd32(_b + 8u);
    }
    s[2] = s[19];
    r0 = _cfg_rd8((r4 + 0x9u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[3]));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[1]) * _cfg_f32(s[4])));
    s[1] = _cfg_rd32((r4 + 0x18u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[5])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    if (Z) { goto L_00280840; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { goto L_0028088c; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_002808f8; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { goto L_00280990; }
    (void)_cfg_sub_f(r0, 0x8u, N, Z, C, V);
    if (Z) { goto L_002809e8; }
    (void)_cfg_sub_f(r0, 0x9u, N, Z, C, V);
    if (Z) { goto L_00280a40; }
    (void)_cfg_sub_f(r0, 0xau, N, Z, C, V);
    if (Z) { goto L_00280aac; }
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (Z) { goto L_00280b04; }
    (void)_cfg_sub_f(r0, 0xdu, N, Z, C, V);
    if (Z) { goto L_00280b70; }
    goto L_00280bd8;
L_00280840:;
    _cfg_logic_f((r7) & (0x2u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N == V) { r7 = (r7) | (0x2u); }
    goto L_00280bd8;
L_0028088c:;
    _cfg_logic_f((r7) & (0x4u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00280bd8; }
    r0 = _cfg_rd16s((r4 + 0x6u));
    r1 = 0x1u;
    r0 = __h18_call_002d29ac(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x6u));
    /* nop/hint */
    r0 = __h18_call_00287b64(r0, r1, r2, r3);
    r7 = (r7) | (0x4u);
    /* nop/hint */
    goto L_00280bd8;
L_002808f8:;
    _cfg_logic_f((r7) & (0x8u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00280bd8; }
    r0 = (r4) + (0x5cu);
    r3 = (r11) + (0x320u);
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    }
    r12 = (r11) + (0x344u);
    r7 = (r7) | (0x8u);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    }
    r0 = (r4) + (0x68u);
    r3 = (r11) + (0x32cu);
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
    r0 = (r4) + (0x74u);
    r3 = (r11) + (0x338u);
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
    r1 = (r4) + (0x80u);
    r0 = 0x1u;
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
    _cfg_wr8(r9, r0);
    goto L_00280bd8;
L_00280990:;
    _cfg_logic_f((r7) & (0x10u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00280bd8; }
    r0 = _cfg_rd16s((r4 + 0x6u));
    r7 = (r7) | (0x10u);
    _cfg_wr32((r8 + 0x214u), r0);
    goto L_00280bd8;
L_002809e8:;
    _cfg_logic_f((r7) & (0x100u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00280bd8; }
    r0 = _cfg_rd16((r4 + 0xau));
    r7 = (r7) | (0x100u);
    _cfg_wr16((r10 + 0x24u), r0);
    goto L_00280bd8;
L_00280a40:;
    _cfg_logic_f((r7) & (0x200u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00280bd8; }
    r0 = _cfg_rd16((r4 + 0xau));
    r7 = (r7) | (0x200u);
    _cfg_wr8((r8 + 0x30u), r0);
    goto L_00280bd8;
L_00280aac:;
    _cfg_logic_f((r7) & (0x400u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00280bd8; }
    r0 = _cfg_rd16((r4 + 0xau));
    r7 = (r7) | (0x400u);
    _cfg_wr8((r8 + 0x32u), r0);
    goto L_00280bd8;
L_00280b04:;
    _cfg_logic_f((r7) & (0x800u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00280bd8; }
    r0 = _cfg_rd16s((r4 + 0x6u));
    r0 = __h18_call_002762e8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x6u));
    /* nop/hint */
    r0 = __h18_call_00287b64(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0xau));
    r7 = (r7) | (0x800u);
    _cfg_wr16((r10 + 0x44u), r0);
    goto L_00280bd8;
L_00280b70:;
    _cfg_logic_f((r7) & (0x2000u), N, Z);
    if (!Z) { goto L_00280bd8; }
    _cfg_vcmp_f(s[2], s[16], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (C) { goto L_00280bd8; }
    s[3] = s[16];
    s[2] = s[19];
    s[1] = s[18];
    s[0] = s[17];
    r2 = _cfg_rd8s((r4 + 0x5u));
    r1 = _cfg_rd8s((r4 + 0x4u));
    r3 = r4;
    r0 = sp;
    r0 = __h18_call_0026ee9c(r0, r1, r2, r3);
    s[0] = _cfg_rd32(sp);
    _cfg_vcmp_f(s[0], s[20], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (N != V) { goto L_00280bd8; }
    r0 = _cfg_rd16s((r4 + 0x6u));
    r0 = __h18_call_002762e8(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0x6u));
    /* nop/hint */
    r0 = __h18_call_00287b64(r0, r1, r2, r3);
    r0 = _cfg_rd16((r4 + 0xau));
    r7 = (r7) | (0x2000u);
    _cfg_wr16((r10 + 0x46u), r0);
L_00280bd8:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    r4 = (r4) + (0xa8u);
    if (N != V) { goto L_002807b8; }
L_00280be8:;
    sp = (sp) + (0x4u);
    r0 = r7;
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
}
;

// DECOMP_FUNC(0x00344390, 1184)
extern "C" u32 __h18_lift_00344390(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_00344390");
extern "C" u32 __h18_lift_00344390(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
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
    sp -= 24u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    sp = (sp) - (0x14u);
    r0 = __h18_call_00293c98(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32((r4 + 0x14u));
    r1 = _cfg_rd16s((r0 + 0x62u));
    r0 = r6;
    r0 = __h18_call_00282b94(r0, r1, r2, r3);
    r5 = r0; _cfg_logic_f(r5, N, Z);
    r10 = 0x0u;
    if (Z) { goto L_00344820; }
    r0 = _cfg_rd8s((r4 + 0x20u));
    r8 = 0x439ca8u;
    r9 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_003443e4; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_003447f0; }
    goto L_00344810;
L_003443e4:;
    r0 = _cfg_rd32(r5);
    r11 = 0x439a50u;
    _cfg_logic_f((r0) & (0x10u), N, Z);
    if (Z) { goto L_0034460c; }
    r0 = _cfg_rd32((r4 + 0x14u));
    r2 = 0x0u;
    r1 = _cfg_rd16s((r0 + 0x62u));
    r0 = r6;
    r0 = __h18_call_0023ce64(r0, r1, r2, r3);
    s[17] = s[0];
    s[18] = s[1];
    s[16] = s[2];
    r0 = _cfg_rd16s((r4 + 0x24u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_003444e0; }
    r0 = _cfg_rd32(r5);
    s[19] = 0x3c23d70au;
    s[20] = 0x0u;
    _cfg_logic_f((r0) & (0x100u), N, Z);
    if (Z) { goto L_00344480; }
    r1 = _cfg_rd16s((r11 + 0xau));
    r0 = _cfg_rd16s((r11 + 0x8u));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32((r4 + 0x14u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    _cfg_wr32((r0 + 0x30u), s[0]);
    r1 = _cfg_rd16s((r11 + 0xeu));
    r0 = _cfg_rd16s((r11 + 0xcu));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32((r4 + 0x14u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    _cfg_wr32((r0 + 0x34u), s[0]);
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r0 + 0x38u), s[20]);
    goto L_003444c8;
L_00344480:;
    r1 = _cfg_rd16s((r11 + 0x2u));
    r0 = _cfg_rd16s(r11);
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32((r4 + 0x14u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    _cfg_wr32((r0 + 0x30u), s[0]);
    r1 = _cfg_rd16s((r11 + 0x6u));
    r0 = _cfg_rd16s((r11 + 0x4u));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    s[0] = r0;
    r0 = _cfg_rd32((r4 + 0x14u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[19]));
    _cfg_wr32((r0 + 0x34u), s[0]);
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r0 + 0x38u), s[20]);
L_003444c8:;
    r0 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) + (0x30u);
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    s[17] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[0]));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[1]));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[2]));
L_003444e0:;
    r0 = 0x493560u;
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = _cfg_rd32((r4 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[17]) + _cfg_f32(s[0]));
    s[1] = _cfg_u32(_cfg_f32(s[18]) + _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[2]));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r2 = 0x0u; }
    s[17] = s[0];
    s[18] = s[1];
    s[16] = s[2];
    if (Z) { goto L_00344550; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r2 = 0x1u; }
    if (Z) { goto L_00344550; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r2 = 0x0u; }
    if (Z) { goto L_0034457c; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r2 = 0x1u; }
    if (Z) { goto L_0034457c; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r5 = 0x0u; }
    if (Z) { goto L_003445a8; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r5 = 0x1u; }
    if (Z) { goto L_003445a8; }
    goto L_00344820;
L_00344550:;
    r0 = _cfg_rd8((r4 + 0x44u));
    r3 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd32((r4 + 0x4cu));
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_0028a338(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x26u), r0);
    /* nop/hint */
    goto L_003447e8;
L_0034457c:;
    r0 = _cfg_rd8((r4 + 0x44u));
    r3 = 0x1u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd32((r4 + 0x4cu));
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_0028a338(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x26u), r0);
    /* nop/hint */
    goto L_003447e8;
L_003445a8:;
    r0 = _cfg_rd8((r4 + 0x44u));
    r3 = 0x0u;
    r2 = r5;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd32((r4 + 0x4cu));
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_0028a338(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x26u), r0);
    r0 = _cfg_rd8((r4 + 0x44u));
    s[2] = s[16];
    s[1] = s[18];
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    s[0] = s[17];
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r9);
    }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = _cfg_rd32(r8);
    r3 = 0x1u;
    r2 = r5;
    r0 = __h18_call_0028a338(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x26u), r0);
    /* nop/hint */
    goto L_003447e8;
L_0034460c:;
    _cfg_logic_f((r0) & (0x2au), N, Z);
    if (Z) { goto L_00344820; }
    r7 = _cfg_rd16s((r5 + 0x6eu));
    _cfg_logic_f((r0) & (0x20u), N, Z);
    r0 = _cfg_rd16s((r4 + 0x24u));
    if (!Z) { r7 = 0x4u; }
    r5 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = r5;
    if (Z || (N != V)) { goto L_0034467c; }
    (void)_cfg_sub_f(r7, 0x4u, N, Z, C, V);
    if (Z) { goto L_003446cc; }
    r1 = _cfg_rd16s((r11 + 0x12u));
    r0 = _cfg_rd16s((r11 + 0x10u));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r1 = _cfg_rd16s((r11 + 0x16u));
    r0 = _cfg_rd16s((r11 + 0x14u));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
L_0034465c:;
    s[0] = r5;
    s[1] = r6;
    r0 = _cfg_rd32((r4 + 0x14u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[1] = _cfg_u32(static_cast<float>(static_cast<s32>(s[1])));
    _cfg_wr32((r0 + 0x30u), s[0]);
    r0 = _cfg_rd32((r4 + 0x14u));
    _cfg_wr32((r0 + 0x34u), s[1]);
L_0034467c:;
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r3 = 0x0u; }
    if (Z) { goto L_00344708; }
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r3 = 0x1u; }
    if (Z) { goto L_00344708; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r3 = 0x0u; }
    if (Z) { goto L_0034473c; }
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r3 = 0x1u; }
    if (Z) { goto L_0034473c; }
    (void)_cfg_sub_f(r0, 0x4u, N, Z, C, V);
    if (Z) { r11 = 0x0u; }
    if (Z) { goto L_00344770; }
    (void)_cfg_sub_f(r0, 0x5u, N, Z, C, V);
    if (Z) { r11 = 0x1u; }
    if (Z) { goto L_00344770; }
    goto L_00344820;
L_003446cc:;
    r1 = _cfg_rd16s((r11 + 0x1au));
    r0 = _cfg_rd16s((r11 + 0x18u));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r5 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    r1 = _cfg_rd16s((r11 + 0x1eu));
    r0 = _cfg_rd16s((r11 + 0x1cu));
    r0 = __h18_call_00297004(r0, r1, r2, r3);
    r6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(r0)));
    /* nop/hint */
    goto L_0034465c;
L_00344708:;
    r0 = _cfg_rd8((r4 + 0x44u));
    r1 = (sp) + (0x4u);
    _cfg_wr32(sp, r10);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    }
    r1 = r7;
    r2 = _cfg_rd32((r4 + 0x4cu));
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_0023cd5c(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x26u), r0);
    /* nop/hint */
    goto L_003447d0;
L_0034473c:;
    r0 = _cfg_rd8((r4 + 0x44u));
    r1 = (sp) + (0x4u);
    _cfg_wr32(sp, r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    }
    r1 = r7;
    r2 = _cfg_rd32((r4 + 0x4cu));
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_0023cd5c(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x26u), r0);
    /* nop/hint */
    goto L_003447d0;
L_00344770:;
    r0 = _cfg_rd8((r4 + 0x44u));
    r1 = (sp) + (0x4u);
    _cfg_wr32(sp, r10);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    }
    r3 = r11;
    r2 = _cfg_rd32((r4 + 0x4cu));
    r0 = _cfg_rd32(r8);
    r1 = r7;
    r0 = __h18_call_0023cd5c(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x26u), r0);
    r0 = _cfg_rd8((r4 + 0x44u));
    r1 = (sp) + (0x4u);
    _cfg_wr32(sp, r9);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    _cfg_wr32(_b + 8u, r6);
    }
    r3 = r11;
    r2 = _cfg_rd32((r4 + 0x1cu));
    r0 = _cfg_rd32(r8);
    r1 = r7;
    r0 = __h18_call_0023cd5c(r0, r1, r2, r3);
    _cfg_wr16((r4 + 0x26u), r0);
L_003447d0:;
    r0 = _cfg_rd8((r4 + 0x22u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_003447e8; }
    r0 = _cfg_rd8((r4 + 0x5u));
    r0 = (r0) | (0x4u);
    _cfg_wr8((r4 + 0x5u), r0);
L_003447e8:;
    _cfg_wr8((r4 + 0x20u), r9);
    goto L_00344810;
L_003447f0:;
    r1 = _cfg_rd16s((r4 + 0x26u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (N != V) { goto L_00344820; }
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_003add54(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00344820; }
L_00344810:;
    _cfg_wr16((r4 + 0x2u), r9);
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
L_00344820:;
    _cfg_wr16((r4 + 0x2u), r10);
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x0032b72c, 1256)
extern "C" u32 __h18_lift_0032b72c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0032b72c");
extern "C" u32 __h18_lift_0032b72c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r5 = r1;
    r7 = r0;
    r0 = 0x1u;
    r6 = r2;
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    s[20] = s[2];
    s[16] = s[0]; s[17] = s[1];
    sp = (sp) - (0x7cu);
    s[18] = s[3];
    _cfg_wr32(sp, r0);
    r2 = 0x1eu;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[20])));
    r1 = 0xffu;
    r0 = 0x0u;
    r3 = s[0];
    r0 = __h18_call_0026e910(r0, r1, r2, r3);
    s[19] = 0x3f800000u;
    s[21] = 0x0u;
    _cfg_wr32((sp + 0x8u), s[19]);
    _cfg_wr32((sp + 0xcu), s[19]);
    s[2] = 0x3f52d2d3u;
    s[1] = 0x3edcdcddu;
    s[0] = 0x3e70f0f1u;
    _cfg_wr32((sp + 0x10u), s[19]);
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r4 = r0;
    _cfg_wr32((sp + 0x14u), s[19]);
    if (Z) { goto L_0032b7cc; }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (Z) { goto L_0032b820; }
    r0 = s[20];
    r0 = (r0) + (0xc0000000u);
    r0 = (r0) - (0x1700000u);
    (void)_cfg_sub_f(r0, 0x780000u, N, Z, C, V);
    if (!C) { goto L_0032b820; }
    r0 = s[20];
    r0 = (r0) - (0x3f800000u);
    (void)_cfg_sub_f(r0, 0x1f00000u, N, Z, C, V);
    if (C) { goto L_0032b7dc; }
L_0032b7cc:;
    s[3] = s[21];
    r0 = (sp) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
    goto L_0032b834;
L_0032b7dc:;
    _cfg_vcmp_f(s[21], s[20], N, Z, C, V);
    s[0] = 0x3edcdcdeu;
    /* vmrs apsr_nzcv, fpscr */
    if (C && !Z) { goto L_0032b80c; }
    r0 = s[20];
    (void)_cfg_sub_f(r0, 0x3f800000u, N, Z, C, V);
    if (N == V) { goto L_0032b80c; }
    _cfg_wr32((sp + 0x8u), s[0]);
    s[1] = 0x3f20a0a2u;
    r0 = (sp) + (0xcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    goto L_0032b834;
L_0032b80c:;
    s[1] = 0x3f20a0a1u;
    _cfg_wr32((sp + 0x8u), s[1]);
    _cfg_wr32((sp + 0xcu), s[0]);
    _cfg_wr32((sp + 0x10u), s[0]);
    goto L_0032b834;
L_0032b820:;
    s[3] = s[21];
    _cfg_wr32((sp + 0x8u), s[2]);
    _cfg_wr32((sp + 0xcu), s[1]);
    _cfg_wr32((sp + 0x10u), s[0]);
    _cfg_wr32((sp + 0x14u), s[3]);
L_0032b834:;
    s[0] = r4;
    s[23] = 0x3b808081u;
    r1 = 0x3u;
    r0 = 0x14u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[23]));
    _cfg_wr32((sp + 0x14u), s[0]);
    r0 = __h18_call_002c1de4(r0, r1, r2, r3);
    r6 = 0x44ea00u;
    r1 = r0;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r5 = (0x100u) - (r7);
    s[2] = r5;
    s[0] = 0x42800000u;
    s[22] = 0x3b800000u;
    s[20] = s[21];
    s[1] = _cfg_u32(_cfg_f32(s[17]) - _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[16]) - _cfg_f32(s[0]));
    s[2] = _cfg_u32(static_cast<float>(static_cast<s32>(s[2])));
    s[6] = 0x40000000u;
    r3 = (sp) + (0x8u);
    r2 = r3;
    s[7] = s[6];
    s[5] = s[20];
    r1 = r2;
    r0 = r1;
    s[4] = 0xbf800000u;
    s[8] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[22]));
    s[2] = 0x43000000u;
    s[3] = s[2];
    r0 = __h18_call_002c1ca0(r0, r1, r2, r3);
    s[0] = r4;
    _cfg_wr32((sp + 0x8u), s[19]);
    _cfg_wr32((sp + 0xcu), s[19]);
    _cfg_wr32((sp + 0x10u), s[19]);
    r1 = 0x2u;
    r0 = 0x14u;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[23]));
    _cfg_wr32((sp + 0x14u), s[0]);
    r0 = __h18_call_002c1de4(r0, r1, r2, r3);
    r1 = r0;
    r0 = _cfg_rd32(r6);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    s[0] = 0xc2280000u;
    s[1] = 0x41b00000u;
    _cfg_wr32((sp + 0x18u), s[0]);
    _cfg_wr32((sp + 0x1cu), s[0]);
    _cfg_wr32((sp + 0x20u), s[20]);
    _cfg_wr32((sp + 0x2cu), s[20]);
    r0 = (sp) + (0x24u);
    r1 = 0x47800000u;
    r12 = 0x0u;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = (sp) + (0x58u);
    _cfg_wr32((sp + 0x30u), s[1]);
    _cfg_wr32((sp + 0x34u), s[0]);
    s[0] = 0x43800000u;
    _cfg_wr32((sp + 0x38u), s[20]);
    _cfg_wr32((sp + 0x3cu), s[1]);
    s[0] = _cfg_u32(_cfg_f32(s[18]) * _cfg_f32(s[0]));
    _cfg_wr32((sp + 0x40u), s[1]);
    s[1] = 0x3b360b61u;
    _cfg_wr32((sp + 0x44u), s[20]);
    _cfg_wr32((sp + 0x48u), s[20]);
    _cfg_wr32((sp + 0x4cu), s[20]);
    _cfg_wr32((sp + 0x50u), s[20]);
    _cfg_wr32((sp + 0x54u), s[20]);
    r7 = (sp) + (0x18u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[19]);
    _cfg_wr32(_b + 4u, s[20]);
    }
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[1]));
    s[1] = s[21];
    s[0] = s[21];
    r0 = (sp) + (0x60u);
    r9 = (sp) + (0x48u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[19]);
    _cfg_wr32(_b + 4u, s[20]);
    }
    r0 = (sp) + (0x70u);
    _cfg_wr32((sp + 0x68u), s[20]);
    _cfg_wr32((sp + 0x6cu), s[19]);
    r4 = r12;
    _cfg_vcmp_f(s[2], s[1], N, Z, C, V);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[19]);
    _cfg_wr32(_b + 4u, s[20]);
    }
    r0 = 0x0u;
    /* vmrs apsr_nzcv, fpscr */
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[2])));
    if (!C) { r6 = 0x1u; }
    if (C) { r6 = 0x0u; }
    r2 = s[2];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { s[3] = 0x47800000u; }
    if (N != V) { goto L_0032b9b4; }
L_0032b9a4:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r2 = s[2];
    (void)_cfg_sub_f(r2, r1, N, Z, C, V);
    if (N == V) { goto L_0032b9a4; }
L_0032b9b4:;
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    r8 = 0x407fc0u;
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r12 = 0x0u;
    r1 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r3 = ((r1) & 0xFFFFu);
    r1 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r1 = ((r1) & 0xFFFFu);
    r2 = s[3];
    s[3] = r3;
    r3 = (r3) & (0xffu);
    r2 = ((r2) & 0xFFFFu);
    r3 = (r8) + ((r3 << 4u));
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r1;
    r1 = (r1) & (0xffu);
    s[9] = _cfg_rd32(r3);
    r1 = (r8) + ((r1 << 4u));
    s[11] = _cfg_rd32((r3 + 0x4u));
    s[6] = _cfg_rd32(r1);
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r2;
    r2 = (r2) & (0xffu);
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    r2 = (r8) + ((r2 << 4u));
    s[8] = _cfg_rd32((r1 + 0x8u));
    s[4] = _cfg_rd32((r2 + 0x4u));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[7] = _cfg_rd32((r3 + 0xcu));
    s[10] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    s[5] = _cfg_rd32(r2);
    r2 = (r2) + (0x8u);
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[0]) * _cfg_f32(s[7])));
    { u32 _b = r2;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[12] = _cfg_rd32((r1 + 0xcu));
    r1 = r7;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32((r3 + 0x8u));
    r2 = r1;
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[1]) * _cfg_f32(s[8])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[1]) * _cfg_f32(s[12])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[13])));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    if (!Z) { s[9] = _cfg_u32((-_cfg_f32(s[9]))); }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { s[6] = _cfg_u32((-_cfg_f32(s[6]))); }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    s[21] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[10]));
    r6 = 0x3f800000u;
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    s[2] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[4]));
    s[3] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[4]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[10]));
    s[18] = _cfg_u32((-_cfg_f32(s[6])));
    r4 = 0x4u;
    s[8] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[5]));
    s[7] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[10]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[10]));
    s[11] = s[19];
    s[1] = s[8];
    s[0] = s[7];
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[6])));
    s[0] = _cfg_u32((-_cfg_f32(s[0])) + (_cfg_f32(s[3]) * _cfg_f32(s[6])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[8]) * _cfg_f32(s[6])));
    s[3] = _cfg_u32((-_cfg_f32(s[3])) + (_cfg_f32(s[7]) * _cfg_f32(s[6])));
L_0032bacc:;
    r8 = (r2) + (0x4u);
    s[10] = r0;
    { u32 _b = r8;
    s[6] = _cfg_rd32(_b + 0u);
    s[7] = _cfg_rd32(_b + 4u);
    }
    s[12] = r0;
    s[8] = _cfg_rd32(r2);
    s[14] = r0;
    s[19] = r0;
    s[13] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[6]));
    s[10] = r6;
    s[20] = r0;
    s[12] = _cfg_u32(_cfg_f32(s[12]) + (_cfg_f32(s[4]) * _cfg_f32(s[8])));
    s[15] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[6]));
    s[19] = _cfg_u32(_cfg_f32(s[19]) + (_cfg_f32(s[5]) * _cfg_f32(s[8])));
    r12 = (r12) + (0x1u);
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[14]) * _cfg_f32(s[8])));
    s[20] = _cfg_u32(_cfg_f32(s[20]) + (_cfg_f32(s[18]) * _cfg_f32(s[8])));
    s[8] = r0;
    s[14] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[6]));
    s[6] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[6]));
    r3 = r1;
    (void)_cfg_sub_f(r12, r4, N, Z, C, V);
    s[15] = _cfg_u32(_cfg_f32(s[15]) + (_cfg_f32(s[3]) * _cfg_f32(s[7])));
    s[13] = _cfg_u32(_cfg_f32(s[13]) + (_cfg_f32(s[8]) * _cfg_f32(s[7])));
    r1 = (r1) + (0xcu);
    r2 = (r2) + (0xcu);
    s[14] = _cfg_u32(_cfg_f32(s[14]) + (_cfg_f32(s[1]) * _cfg_f32(s[7])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[21]) * _cfg_f32(s[7])));
    s[7] = _cfg_u32(_cfg_f32(s[13]) + _cfg_f32(s[10]));
    s[10] = _cfg_u32(_cfg_f32(s[15]) + _cfg_f32(s[19]));
    s[8] = _cfg_u32(_cfg_f32(s[14]) + _cfg_f32(s[12]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + _cfg_f32(s[20]));
    s[12] = _cfg_u32(_cfg_f32(s[11]) / _cfg_f32(s[7]));
    goto L_0032bba8;
L_0032bba8:;
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[12]));
    s[7] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[12]));
    s[8] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[12]));
    _cfg_wr32((r3 + 0x8u), s[6]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[7]);
    _cfg_wr32(_b + 4u, s[8]);
    }
    if (!C) { goto L_0032bacc; }
    r0 = __h18_call_002b03b0(r0, r1, r2, r3);
    r4 = 0x0u;
L_0032bbc8:;
    s[0] = r5;
    r0 = (r4) + ((r4 << 1u));
    r1 = (r7) + ((r0 << 2u));
    r0 = (r9) + ((r0 << 2u));
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    { u32 _b = r0;
    s[3] = _cfg_rd32(_b + 0u);
    s[4] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[22]));
    { u32 _b = r1;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[16]));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + _cfg_f32(s[17]));
    r0 = __h18_call_00241e74(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0032bbc8; }
    r0 = __h18_call_0025b988(r0, r1, r2, r3);
    sp = (sp) + (0x7cu);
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
    sp += 28u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x0035daec, 1284)
extern "C" __attribute__((naked)) void func_0035daec() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff3, 0xe92d, 0xd01c, 0xe24d\n"
        ".hword 0xa000, 0xe1a0, 0x9000, 0xe3a0\n"
        ".hword 0x0020, 0xe59d, 0x0000, 0xe590\n"
        ".hword 0x5014, 0xe280, 0x4018, 0xe590\n"
        ".hword 0x0003, 0xea00, 0x000c, 0xe5d4\n"
        ".hword 0x0003, 0xe350, 0x4004, 0x1594\n"
        ".hword 0x0004, 0x0a00, 0x0005, 0xe154\n"
        ".hword 0xfff9, 0x1aff, 0xd024, 0xe28d\n"
        ".hword 0x0001, 0xe3a0, 0x8ff0, 0xe8bd\n"
        ".hword 0x0010, 0xe59a, 0x000f, 0xe280\n"
        ".hword 0x0220, 0xe1a0, 0x000c, 0xe58d\n"
        ".hword 0x0000, 0xe59a, 0x100c, 0xe59d\n"
        ".hword 0x6c3c, 0xebfb, 0xb000, 0xe1b0\n"
        ".hword 0xf000, 0xe320, 0x0121, 0x0a00\n"
        ".hword 0x0010, 0xe59a, 0x0000, 0xe350\n"
        ".hword 0x0009, 0x0a00, 0x0001, 0xe310\n"
        ".hword 0x0001, 0xe24b, 0x9001, 0x15e0\n"
        ".hword 0x1010, 0xe59a, 0x10a1, 0xe1b0\n"
        ".hword 0x0003, 0x0a00, 0x9001, 0xe5c0\n"
        ".hword 0x1001, 0xe251, 0x9002, 0xe5e0\n"
        ".hword 0xfffb, 0x1aff, 0x0008, 0xe594\n"
        ".hword 0x1001, 0xe3a0, 0x600d, 0xe1a0\n"
        ".hword 0x7010, 0xe284, 0x0014, 0xe590\n"
        ".hword 0x100b, 0xe7c0, 0x1004, 0xe28d\n"
        ".hword 0x000d, 0xe1a0, 0xd000, 0xe58d\n"
        ".hword 0x0201, 0xe881, 0x0018, 0xe594\n"
        ".hword 0x0008, 0xe58d, 0x8014, 0xe594\n"
        ".hword 0x0007, 0xe158, 0x000e, 0x0a00\n"
        ".hword 0x0008, 0xe59d, 0x1001, 0xe3a0\n"
        ".hword 0x6c1a, 0xebfb, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x000b, 0x0a00\n"
        ".hword 0x2000, 0xe596, 0x0044, 0xe880\n"
        ".hword 0x0000, 0xe586, 0x1000, 0xe590\n"
        ".hword 0x0004, 0xe581, 0x1008, 0xe598\n"
        ".hword 0x1008, 0xe580, 0x8004, 0xe598\n"
        ".hword 0xffee, 0xeaff, 0x6004, 0xe595\n"
        ".hword 0x8001, 0xe3a0, 0x0054, 0xea00\n"
        ".hword 0x0008, 0xe59d, 0x500d, 0xe1a0\n"
        ".hword 0x0000, 0xe350, 0x00ef, 0x0a00\n"
        ".hword 0x4004, 0xe59d, 0x0005, 0xe154\n"
        ".hword 0x0007, 0x0a00, 0x1004, 0xe1a0\n"
        ".hword 0x4004, 0xe594, 0x0008, 0xe59d\n"
        ".hword 0x2001, 0xe3a0, 0x69b0, 0xebfb\n"
        ".hword 0x0005, 0xe154, 0xf000, 0xe320\n"
        ".hword 0xfff7, 0x1aff, 0x0004, 0xe28d\n"
        ".hword 0x5000, 0xe58d, 0x0220, 0xe880\n"
        ".hword 0x00e0, 0xea00, 0x0006, 0xe1a0\n"
        ".hword 0x0004, 0xe156, 0x6004, 0x0590\n"
        ".hword 0x003d, 0x0a00, 0x000c, 0xe5d6\n"
        ".hword 0x0003, 0xe350, 0x0039, 0x1a00\n"
        ".hword 0x100d, 0xe1a0, 0x0010, 0xe286\n"
        ".hword 0x0cd8, 0xeb02, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0033, 0x0a00\n"
        ".hword 0x1010, 0xe286, 0x000d, 0xe1a0\n"
        ".hword 0x0356, 0xeb00, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x001d, 0x0a00\n"
        ".hword 0x100d, 0xe1a0, 0x0010, 0xe286\n"
        ".hword 0x02bf, 0xeb00, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0017, 0x0a00\n"
        ".hword 0x0008, 0xe596, 0x1006, 0xe1a0\n"
        ".hword 0x2008, 0xe280, 0x0010, 0xe286\n"
        ".hword 0x200c, 0xe592, 0x800b, 0xe7c2\n"
        ".hword 0x2014, 0xe596, 0x0000, 0xe152\n"
        ".hword 0x001e, 0x1a00, 0x7006, 0xe1a0\n"
        ".hword 0x0041, 0xe891, 0x6004, 0xe580\n"
        ".hword 0x0000, 0xe591, 0x1004, 0xe597\n"
        ".hword 0x0000, 0xe581, 0x0008, 0xe287\n"
        ".hword 0x67ab, 0xebfb, 0x0008, 0xe595\n"
        ".hword 0x1007, 0xe1a0, 0x2002, 0xe3a0\n"
        ".hword 0x697b, 0xebfb, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0010, 0xea00\n"
        ".hword 0x0008, 0xe59d, 0x500d, 0xe1a0\n"
        ".hword 0x0000, 0xe350, 0x00ab, 0x0a00\n"
        ".hword 0x4004, 0xe59d, 0x0005, 0xe154\n"
        ".hword 0xffc3, 0x0aff, 0x1004, 0xe1a0\n"
        ".hword 0x4004, 0xe594, 0x0008, 0xe59d\n"
        ".hword 0x2001, 0xe3a0, 0x696c, 0xebfb\n"
        ".hword 0x0005, 0xe154, 0xf000, 0xe320\n"
        ".hword 0xfff7, 0x1aff, 0xffba, 0xeaff\n"
        ".hword 0x6004, 0xe596, 0x0005, 0xe156\n"
        ".hword 0xffbb, 0x1aff, 0x100d, 0xe1a0\n"
        ".hword 0x0010, 0xe284, 0x028e, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0066, 0x0a00, 0x100b, 0xe1a0\n"
        ".hword 0x000a, 0xe1a0, 0x6767, 0xebfb\n"
        ".hword 0x200b, 0xe1a0, 0x100a, 0xe1a0\n"
        ".hword 0x0010, 0xe28d, 0xff14, 0xebff\n"
        ".hword 0x0010, 0xe59d, 0x0000, 0xe350\n"
        ".hword 0x006c, 0x0a00, 0x0000, 0xe59a\n"
        ".hword 0x200c, 0xe59d, 0x100b, 0xe1a0\n"
        ".hword 0x6951, 0xebfb, 0x0020, 0xe59d\n"
        ".hword 0x1002, 0xe3a0, 0x0000, 0xe590\n"
        ".hword 0x7008, 0xe280, 0x0010, 0xe590\n"
        ".hword 0x6b9a, 0xebfb, 0x6000, 0xe1b0\n"
        ".hword 0xf000, 0xe320, 0x006f, 0x0a00\n"
        ".hword 0x0008, 0xe296, 0x6569, 0x1b02\n"
        ".hword 0x0000, 0xe597, 0x1014, 0xe28d\n"
        ".hword 0x0081, 0xe886, 0x6000, 0xe587\n"
        ".hword 0x0000, 0xe596, 0x6004, 0xe580\n"
        ".hword 0x0010, 0xe59d, 0x0014, 0xe58d\n"
        ".hword 0x2000, 0xe59a, 0x0008, 0xe286\n"
        ".hword 0x6552, 0xeb02, 0x6010, 0xe286\n"
        ".hword 0x800d, 0xe1a0, 0x0008, 0xe596\n"
        ".hword 0x0000, 0xe350, 0x000d, 0x0a00\n"
        ".hword 0x7004, 0xe596, 0x0006, 0xe157\n"
        ".hword 0x0007, 0x0a00, 0x1007, 0xe1a0\n"
        ".hword 0x7004, 0xe597, 0x0008, 0xe596\n"
        ".hword 0x2001, 0xe3a0, 0x692e, 0xebfb\n"
        ".hword 0x0006, 0xe157, 0xf000, 0xe320\n"
        ".hword 0xfff7, 0x1aff, 0x9008, 0xe586\n"
        ".hword 0x6000, 0xe586, 0x6004, 0xe586\n"
        ".hword 0x0004, 0xe59d, 0x1004, 0xe1a0\n"
        ".hword 0x0004, 0xe586, 0x0004, 0xe59d\n"
        ".hword 0x6000, 0xe580, 0x0000, 0xe59d\n"
        ".hword 0x0000, 0xe586, 0x0000, 0xe59d\n"
        ".hword 0x6004, 0xe580, 0x0008, 0xe59d\n"
        ".hword 0x8004, 0xe58d, 0x8000, 0xe58d\n"
        ".hword 0x0008, 0xe586, 0x2014, 0xe594\n"
        ".hword 0x0010, 0xe284, 0x0000, 0xe152\n"
        ".hword 0x000b, 0x1a00, 0x6004, 0xe1a0\n"
        ".hword 0x0011, 0xe891, 0x4004, 0xe580\n"
        ".hword 0x0000, 0xe591, 0x1004, 0xe596\n"
        ".hword 0x0000, 0xe581, 0x0008, 0xe286\n"
        ".hword 0x673b, 0xebfb, 0x0008, 0xe595\n"
        ".hword 0x1006, 0xe1a0, 0x2002, 0xe3a0\n"
        ".hword 0x690b, 0xebfb, 0x0008, 0xe59d\n"
        ".hword 0x700d, 0xe1a0, 0x0000, 0xe350\n"
        ".hword 0xff0d, 0x0aff, 0x6004, 0xe59d\n"
        ".hword 0x0007, 0xe156, 0x0007, 0x0a00\n"
        ".hword 0x1006, 0xe1a0, 0x6004, 0xe596\n"
        ".hword 0x0008, 0xe59d, 0x2001, 0xe3a0\n"
        ".hword 0x68ff, 0xebfb, 0x0007, 0xe156\n"
        ".hword 0xf000, 0xe320, 0xfff7, 0x1aff\n"
        ".hword 0x0004, 0xe28d, 0x7000, 0xe58d\n"
        ".hword 0x0280, 0xe880, 0xfefe, 0xeaff\n"
        ".hword 0x0008, 0xe59d, 0x500d, 0xe1a0\n"
        ".hword 0x0000, 0xe350, 0x002b, 0x0a00\n"
        ".hword 0x4004, 0xe59d, 0x0005, 0xe154\n"
        ".hword 0xff43, 0x0aff, 0x1004, 0xe1a0\n"
        ".hword 0x4004, 0xe594, 0x0008, 0xe59d\n"
        ".hword 0x2001, 0xe3a0, 0x68ec, 0xebfb\n"
        ".hword 0x0005, 0xe154, 0xf000, 0xe320\n"
        ".hword 0xfff7, 0x1aff, 0xff3a, 0xeaff\n"
        ".hword 0x0008, 0xe59d, 0x500d, 0xe1a0\n"
        ".hword 0x0000, 0xe350, 0x001b, 0x0a00\n"
        ".hword 0x4004, 0xe59d, 0x0005, 0xe154\n"
        ".hword 0xff33, 0x0aff, 0x1004, 0xe1a0\n"
        ".hword 0x4004, 0xe594, 0x0008, 0xe59d\n"
        ".hword 0x2001, 0xe3a0, 0x68dc, 0xebfb\n"
        ".hword 0x0005, 0xe154, 0xf000, 0xe320\n"
        ".hword 0xfff7, 0x1aff, 0xff2a, 0xeaff\n"
        ".hword 0x0008, 0xe59d, 0x500d, 0xe1a0\n"
        ".hword 0x0000, 0xe350, 0x000b, 0x0a00\n"
        ".hword 0x4004, 0xe59d, 0x0005, 0xe154\n"
        ".hword 0xff23, 0x0aff, 0x1004, 0xe1a0\n"
        ".hword 0x4004, 0xe594, 0x0008, 0xe59d\n"
        ".hword 0x2001, 0xe3a0, 0x68cc, 0xebfb\n"
        ".hword 0x0005, 0xe154, 0xf000, 0xe320\n"
        ".hword 0xfff7, 0x1aff, 0xff1a, 0xeaff\n"
        ".hword 0xd024, 0xe28d, 0x0000, 0xe3a0\n"
        ".hword 0x8ff0, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x0016e4bc, 1296)
extern "C" __attribute__((naked)) void func_0016e4bc() {
    asm volatile(
        ".arm\n"
        ".hword 0x5410, 0xe92d, 0xffed, 0xebff\n"
        ".hword 0x000f, 0xe92d, 0xeb01, 0xe24b\n"
        ".hword 0x000f, 0xe89e, 0xeb0f, 0xe28b\n"
        ".hword 0x4001, 0xe55e, 0xac23, 0xe1a0\n"
        ".hword 0x500a, 0xe084, 0x5001, 0xe285\n"
        ".hword 0x50c5, 0xe1a0, 0x5086, 0xe085\n"
        ".hword 0x6004, 0xe045, 0x6001, 0xe286\n"
        ".hword 0x4184, 0xe1a0, 0xd080, 0xe24d\n"
        ".hword 0xe00d, 0xe1a0, 0x40c6, 0xe084\n"
        ".hword 0x80ff, 0xe3a0, 0x7000, 0xe008\n"
        ".hword 0x8187, 0xe044, 0x8001, 0xe288\n"
        ".hword 0x7307, 0xe1a0, 0x40c6, 0xe084\n"
        ".hword 0xc0ff, 0xe3a0, 0x9420, 0xe00c\n"
        ".hword 0xc189, 0xe044, 0xc001, 0xe28c\n"
        ".hword 0x9309, 0xe1a0, 0x1380, 0xe8ae\n"
        ".hword 0x40c6, 0xe084, 0x80ff, 0xe3a0\n"
        ".hword 0x7820, 0xe008, 0x8187, 0xe044\n"
        ".hword 0x8001, 0xe288, 0x7307, 0xe1a0\n"
        ".hword 0x40c6, 0xe084, 0xc0ff, 0xe3a0\n"
        ".hword 0x9c20, 0xe00c, 0xc189, 0xe044\n"
        ".hword 0xc001, 0xe28c, 0x9309, 0xe1a0\n"
        ".hword 0x1380, 0xe8ae, 0x40c6, 0xe084\n"
        ".hword 0x80ff, 0xe3a0, 0x7001, 0xe008\n"
        ".hword 0x8187, 0xe044, 0x8001, 0xe288\n"
        ".hword 0x7307, 0xe1a0, 0x40c6, 0xe084\n"
        ".hword 0xc0ff, 0xe3a0, 0x9421, 0xe00c\n"
        ".hword 0xc189, 0xe044, 0xc001, 0xe28c\n"
        ".hword 0x9309, 0xe1a0, 0x1380, 0xe8ae\n"
        ".hword 0x40c6, 0xe084, 0x80ff, 0xe3a0\n"
        ".hword 0x7821, 0xe008, 0x8187, 0xe044\n"
        ".hword 0x8001, 0xe288, 0x7307, 0xe1a0\n"
        ".hword 0x40c6, 0xe084, 0xc0ff, 0xe3a0\n"
        ".hword 0x9c21, 0xe00c, 0xc189, 0xe044\n"
        ".hword 0xc001, 0xe28c, 0x9309, 0xe1a0\n"
        ".hword 0x1380, 0xe8ae, 0x40c6, 0xe084\n"
        ".hword 0x80ff, 0xe3a0, 0x7002, 0xe008\n"
        ".hword 0x8187, 0xe044, 0x8001, 0xe288\n"
        ".hword 0x7307, 0xe1a0, 0x40c6, 0xe084\n"
        ".hword 0xc0ff, 0xe3a0, 0x9422, 0xe00c\n"
        ".hword 0xc189, 0xe044, 0xc001, 0xe28c\n"
        ".hword 0x9309, 0xe1a0, 0x1380, 0xe8ae\n"
        ".hword 0x40c6, 0xe084, 0x80ff, 0xe3a0\n"
        ".hword 0x7822, 0xe008, 0x8187, 0xe044\n"
        ".hword 0x8001, 0xe288, 0x7307, 0xe1a0\n"
        ".hword 0x40c6, 0xe084, 0xc0ff, 0xe3a0\n"
        ".hword 0x9c22, 0xe00c, 0xc189, 0xe044\n"
        ".hword 0xc001, 0xe28c, 0x9309, 0xe1a0\n"
        ".hword 0x1380, 0xe8ae, 0x40c6, 0xe084\n"
        ".hword 0x80ff, 0xe3a0, 0x7003, 0xe008\n"
        ".hword 0x8187, 0xe044, 0x8001, 0xe288\n"
        ".hword 0x7307, 0xe1a0, 0x40c6, 0xe084\n"
        ".hword 0xc0ff, 0xe3a0, 0x9423, 0xe00c\n"
        ".hword 0xc189, 0xe044, 0xc001, 0xe28c\n"
        ".hword 0x9309, 0xe1a0, 0x1380, 0xe8ae\n"
        ".hword 0x40c6, 0xe084, 0x80ff, 0xe3a0\n"
        ".hword 0x7823, 0xe008, 0x8187, 0xe044\n"
        ".hword 0x8001, 0xe288, 0x7307, 0xe1a0\n"
        ".hword 0x40c6, 0xe084, 0xc0ff, 0xe3a0\n"
        ".hword 0x9c23, 0xe00c, 0xc189, 0xe044\n"
        ".hword 0xc001, 0xe28c, 0x9309, 0xe1a0\n"
        ".hword 0x1380, 0xe8ae, 0x900a, 0xe045\n"
        ".hword 0x9001, 0xe289, 0xa18a, 0xe1a0\n"
        ".hword 0xe010, 0xe3a0, 0xa0c9, 0xe08a\n"
        ".hword 0x8001, 0xe55b, 0x7188, 0xe04a\n"
        ".hword 0x7001, 0xe287, 0x8308, 0xe1a0\n"
        ".hword 0xc000, 0xe28d, 0x107f, 0xe89c\n"
        ".hword 0x00c1, 0xe080, 0x20c3, 0xe082\n"
        ".hword 0x40c5, 0xe084, 0x60cc, 0xe086\n"
        ".hword 0x0000, 0xe58d, 0x2008, 0xe58d\n"
        ".hword 0x4010, 0xe58d, 0x6018, 0xe58d\n"
        ".hword 0x80c7, 0xe088, 0x5008, 0xe080\n"
        ".hword 0x5040, 0xe285, 0x53c5, 0xe1a0\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe082\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x540c, 0xe185, 0x80c7, 0xe088\n"
        ".hword 0xc008, 0xe084, 0xc040, 0xe28c\n"
        ".hword 0xc3cc, 0xe1a0, 0x580c, 0xe185\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe086\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x5c0c, 0xe185, 0x5004, 0xe48b\n"
        ".hword 0xc020, 0xe28d, 0x107f, 0xe89c\n"
        ".hword 0x00c1, 0xe080, 0x20c3, 0xe082\n"
        ".hword 0x40c5, 0xe084, 0x60cc, 0xe086\n"
        ".hword 0x0020, 0xe58d, 0x2028, 0xe58d\n"
        ".hword 0x4030, 0xe58d, 0x6038, 0xe58d\n"
        ".hword 0x80c7, 0xe088, 0x5008, 0xe080\n"
        ".hword 0x5040, 0xe285, 0x53c5, 0xe1a0\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe082\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x540c, 0xe185, 0x80c7, 0xe088\n"
        ".hword 0xc008, 0xe084, 0xc040, 0xe28c\n"
        ".hword 0xc3cc, 0xe1a0, 0x580c, 0xe185\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe086\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x5c0c, 0xe185, 0x5004, 0xe48b\n"
        ".hword 0xc040, 0xe28d, 0x107f, 0xe89c\n"
        ".hword 0x00c1, 0xe080, 0x20c3, 0xe082\n"
        ".hword 0x40c5, 0xe084, 0x60cc, 0xe086\n"
        ".hword 0x0040, 0xe58d, 0x2048, 0xe58d\n"
        ".hword 0x4050, 0xe58d, 0x6058, 0xe58d\n"
        ".hword 0x80c7, 0xe088, 0x5008, 0xe080\n"
        ".hword 0x5040, 0xe285, 0x53c5, 0xe1a0\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe082\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x540c, 0xe185, 0x80c7, 0xe088\n"
        ".hword 0xc008, 0xe084, 0xc040, 0xe28c\n"
        ".hword 0xc3cc, 0xe1a0, 0x580c, 0xe185\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe086\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x5c0c, 0xe185, 0x5004, 0xe48b\n"
        ".hword 0xc060, 0xe28d, 0x107f, 0xe89c\n"
        ".hword 0x00c1, 0xe080, 0x20c3, 0xe082\n"
        ".hword 0x40c5, 0xe084, 0x60cc, 0xe086\n"
        ".hword 0x0060, 0xe58d, 0x2068, 0xe58d\n"
        ".hword 0x4070, 0xe58d, 0x6078, 0xe58d\n"
        ".hword 0x80c7, 0xe088, 0x5008, 0xe080\n"
        ".hword 0x5040, 0xe285, 0x53c5, 0xe1a0\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe082\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x540c, 0xe185, 0x80c7, 0xe088\n"
        ".hword 0xc008, 0xe084, 0xc040, 0xe28c\n"
        ".hword 0xc3cc, 0xe1a0, 0x580c, 0xe185\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe086\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x5c0c, 0xe185, 0x53f4, 0xe48b\n"
        ".hword 0xe001, 0xe25e, 0xff80, 0x1aff\n"
        ".hword 0xd080, 0xe28d, 0xb901, 0xe24b\n"
        ".hword 0x941f, 0xe8bd, 0x7b01, 0xe24b\n"
        ".hword 0x0030, 0xe897, 0x7b01, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7b01, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7b01, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7b01, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7b01, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7b01, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7b01, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7b01, 0xe287\n"
        ".hword 0x0030, 0xe887, 0xf00e, 0xe1a0\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbb01, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbb01, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbb01, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbb01, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbb01, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbb01, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbb01, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbb01, 0xe28b\n"
        ".hword 0xba02, 0xe24b, 0xf00e, 0xe1a0\n"
    );
};

// DECOMP_FUNC(0x00174abc, 1296)
extern "C" __attribute__((naked)) void func_00174abc() {
    asm volatile(
        ".arm\n"
        ".hword 0x5410, 0xe92d, 0xffed, 0xebff\n"
        ".hword 0x000f, 0xe92d, 0xec01, 0xe24b\n"
        ".hword 0x000f, 0xe89e, 0xec0f, 0xe28b\n"
        ".hword 0x4001, 0xe55e, 0xac23, 0xe1a0\n"
        ".hword 0x500a, 0xe084, 0x5001, 0xe285\n"
        ".hword 0x50c5, 0xe1a0, 0x5086, 0xe085\n"
        ".hword 0x6004, 0xe045, 0x6001, 0xe286\n"
        ".hword 0x4184, 0xe1a0, 0xd080, 0xe24d\n"
        ".hword 0xe00d, 0xe1a0, 0x40c6, 0xe084\n"
        ".hword 0x80ff, 0xe3a0, 0x7000, 0xe008\n"
        ".hword 0x8187, 0xe044, 0x8001, 0xe288\n"
        ".hword 0x7307, 0xe1a0, 0x40c6, 0xe084\n"
        ".hword 0xc0ff, 0xe3a0, 0x9420, 0xe00c\n"
        ".hword 0xc189, 0xe044, 0xc001, 0xe28c\n"
        ".hword 0x9309, 0xe1a0, 0x1380, 0xe8ae\n"
        ".hword 0x40c6, 0xe084, 0x80ff, 0xe3a0\n"
        ".hword 0x7820, 0xe008, 0x8187, 0xe044\n"
        ".hword 0x8001, 0xe288, 0x7307, 0xe1a0\n"
        ".hword 0x40c6, 0xe084, 0xc0ff, 0xe3a0\n"
        ".hword 0x9c20, 0xe00c, 0xc189, 0xe044\n"
        ".hword 0xc001, 0xe28c, 0x9309, 0xe1a0\n"
        ".hword 0x1380, 0xe8ae, 0x40c6, 0xe084\n"
        ".hword 0x80ff, 0xe3a0, 0x7001, 0xe008\n"
        ".hword 0x8187, 0xe044, 0x8001, 0xe288\n"
        ".hword 0x7307, 0xe1a0, 0x40c6, 0xe084\n"
        ".hword 0xc0ff, 0xe3a0, 0x9421, 0xe00c\n"
        ".hword 0xc189, 0xe044, 0xc001, 0xe28c\n"
        ".hword 0x9309, 0xe1a0, 0x1380, 0xe8ae\n"
        ".hword 0x40c6, 0xe084, 0x80ff, 0xe3a0\n"
        ".hword 0x7821, 0xe008, 0x8187, 0xe044\n"
        ".hword 0x8001, 0xe288, 0x7307, 0xe1a0\n"
        ".hword 0x40c6, 0xe084, 0xc0ff, 0xe3a0\n"
        ".hword 0x9c21, 0xe00c, 0xc189, 0xe044\n"
        ".hword 0xc001, 0xe28c, 0x9309, 0xe1a0\n"
        ".hword 0x1380, 0xe8ae, 0x40c6, 0xe084\n"
        ".hword 0x80ff, 0xe3a0, 0x7002, 0xe008\n"
        ".hword 0x8187, 0xe044, 0x8001, 0xe288\n"
        ".hword 0x7307, 0xe1a0, 0x40c6, 0xe084\n"
        ".hword 0xc0ff, 0xe3a0, 0x9422, 0xe00c\n"
        ".hword 0xc189, 0xe044, 0xc001, 0xe28c\n"
        ".hword 0x9309, 0xe1a0, 0x1380, 0xe8ae\n"
        ".hword 0x40c6, 0xe084, 0x80ff, 0xe3a0\n"
        ".hword 0x7822, 0xe008, 0x8187, 0xe044\n"
        ".hword 0x8001, 0xe288, 0x7307, 0xe1a0\n"
        ".hword 0x40c6, 0xe084, 0xc0ff, 0xe3a0\n"
        ".hword 0x9c22, 0xe00c, 0xc189, 0xe044\n"
        ".hword 0xc001, 0xe28c, 0x9309, 0xe1a0\n"
        ".hword 0x1380, 0xe8ae, 0x40c6, 0xe084\n"
        ".hword 0x80ff, 0xe3a0, 0x7003, 0xe008\n"
        ".hword 0x8187, 0xe044, 0x8001, 0xe288\n"
        ".hword 0x7307, 0xe1a0, 0x40c6, 0xe084\n"
        ".hword 0xc0ff, 0xe3a0, 0x9423, 0xe00c\n"
        ".hword 0xc189, 0xe044, 0xc001, 0xe28c\n"
        ".hword 0x9309, 0xe1a0, 0x1380, 0xe8ae\n"
        ".hword 0x40c6, 0xe084, 0x80ff, 0xe3a0\n"
        ".hword 0x7823, 0xe008, 0x8187, 0xe044\n"
        ".hword 0x8001, 0xe288, 0x7307, 0xe1a0\n"
        ".hword 0x40c6, 0xe084, 0xc0ff, 0xe3a0\n"
        ".hword 0x9c23, 0xe00c, 0xc189, 0xe044\n"
        ".hword 0xc001, 0xe28c, 0x9309, 0xe1a0\n"
        ".hword 0x1380, 0xe8ae, 0x900a, 0xe045\n"
        ".hword 0x9001, 0xe289, 0xa18a, 0xe1a0\n"
        ".hword 0xe010, 0xe3a0, 0xa0c9, 0xe08a\n"
        ".hword 0x8001, 0xe55b, 0x7188, 0xe04a\n"
        ".hword 0x7001, 0xe287, 0x8308, 0xe1a0\n"
        ".hword 0xc000, 0xe28d, 0x107f, 0xe89c\n"
        ".hword 0x00c1, 0xe080, 0x20c3, 0xe082\n"
        ".hword 0x40c5, 0xe084, 0x60cc, 0xe086\n"
        ".hword 0x0000, 0xe58d, 0x2008, 0xe58d\n"
        ".hword 0x4010, 0xe58d, 0x6018, 0xe58d\n"
        ".hword 0x80c7, 0xe088, 0x5008, 0xe080\n"
        ".hword 0x5040, 0xe285, 0x53c5, 0xe1a0\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe082\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x540c, 0xe185, 0x80c7, 0xe088\n"
        ".hword 0xc008, 0xe084, 0xc040, 0xe28c\n"
        ".hword 0xc3cc, 0xe1a0, 0x580c, 0xe185\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe086\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x5c0c, 0xe185, 0x5004, 0xe48b\n"
        ".hword 0xc020, 0xe28d, 0x107f, 0xe89c\n"
        ".hword 0x00c1, 0xe080, 0x20c3, 0xe082\n"
        ".hword 0x40c5, 0xe084, 0x60cc, 0xe086\n"
        ".hword 0x0020, 0xe58d, 0x2028, 0xe58d\n"
        ".hword 0x4030, 0xe58d, 0x6038, 0xe58d\n"
        ".hword 0x80c7, 0xe088, 0x5008, 0xe080\n"
        ".hword 0x5040, 0xe285, 0x53c5, 0xe1a0\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe082\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x540c, 0xe185, 0x80c7, 0xe088\n"
        ".hword 0xc008, 0xe084, 0xc040, 0xe28c\n"
        ".hword 0xc3cc, 0xe1a0, 0x580c, 0xe185\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe086\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x5c0c, 0xe185, 0x5004, 0xe48b\n"
        ".hword 0xc040, 0xe28d, 0x107f, 0xe89c\n"
        ".hword 0x00c1, 0xe080, 0x20c3, 0xe082\n"
        ".hword 0x40c5, 0xe084, 0x60cc, 0xe086\n"
        ".hword 0x0040, 0xe58d, 0x2048, 0xe58d\n"
        ".hword 0x4050, 0xe58d, 0x6058, 0xe58d\n"
        ".hword 0x80c7, 0xe088, 0x5008, 0xe080\n"
        ".hword 0x5040, 0xe285, 0x53c5, 0xe1a0\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe082\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x540c, 0xe185, 0x80c7, 0xe088\n"
        ".hword 0xc008, 0xe084, 0xc040, 0xe28c\n"
        ".hword 0xc3cc, 0xe1a0, 0x580c, 0xe185\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe086\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x5c0c, 0xe185, 0x5004, 0xe48b\n"
        ".hword 0xc060, 0xe28d, 0x107f, 0xe89c\n"
        ".hword 0x00c1, 0xe080, 0x20c3, 0xe082\n"
        ".hword 0x40c5, 0xe084, 0x60cc, 0xe086\n"
        ".hword 0x0060, 0xe58d, 0x2068, 0xe58d\n"
        ".hword 0x4070, 0xe58d, 0x6078, 0xe58d\n"
        ".hword 0x80c7, 0xe088, 0x5008, 0xe080\n"
        ".hword 0x5040, 0xe285, 0x53c5, 0xe1a0\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe082\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x540c, 0xe185, 0x80c7, 0xe088\n"
        ".hword 0xc008, 0xe084, 0xc040, 0xe28c\n"
        ".hword 0xc3cc, 0xe1a0, 0x580c, 0xe185\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe086\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x5c0c, 0xe185, 0x50f4, 0xe48b\n"
        ".hword 0xe001, 0xe25e, 0xff80, 0x1aff\n"
        ".hword 0xd080, 0xe28d, 0xba01, 0xe24b\n"
        ".hword 0x941f, 0xe8bd, 0x7c01, 0xe24b\n"
        ".hword 0x0030, 0xe897, 0x7c01, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7c01, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7c01, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7c01, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7c01, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7c01, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7c01, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7c01, 0xe287\n"
        ".hword 0x0030, 0xe887, 0xf00e, 0xe1a0\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbc01, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbc01, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbc01, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbc01, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbc01, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbc01, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbc01, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbc01, 0xe28b\n"
        ".hword 0xbb02, 0xe24b, 0xf00e, 0xe1a0\n"
    );
};

// DECOMP_FUNC(0x0017b0bc, 1296)
extern "C" __attribute__((naked)) void func_0017b0bc() {
    asm volatile(
        ".arm\n"
        ".hword 0x5410, 0xe92d, 0xffed, 0xebff\n"
        ".hword 0x000f, 0xe92d, 0xec02, 0xe24b\n"
        ".hword 0x000f, 0xe89e, 0xec1e, 0xe28b\n"
        ".hword 0x4001, 0xe55e, 0xac23, 0xe1a0\n"
        ".hword 0x500a, 0xe084, 0x5001, 0xe285\n"
        ".hword 0x50c5, 0xe1a0, 0x5086, 0xe085\n"
        ".hword 0x6004, 0xe045, 0x6001, 0xe286\n"
        ".hword 0x4184, 0xe1a0, 0xd080, 0xe24d\n"
        ".hword 0xe00d, 0xe1a0, 0x40c6, 0xe084\n"
        ".hword 0x80ff, 0xe3a0, 0x7000, 0xe008\n"
        ".hword 0x8187, 0xe044, 0x8001, 0xe288\n"
        ".hword 0x7307, 0xe1a0, 0x40c6, 0xe084\n"
        ".hword 0xc0ff, 0xe3a0, 0x9420, 0xe00c\n"
        ".hword 0xc189, 0xe044, 0xc001, 0xe28c\n"
        ".hword 0x9309, 0xe1a0, 0x1380, 0xe8ae\n"
        ".hword 0x40c6, 0xe084, 0x80ff, 0xe3a0\n"
        ".hword 0x7820, 0xe008, 0x8187, 0xe044\n"
        ".hword 0x8001, 0xe288, 0x7307, 0xe1a0\n"
        ".hword 0x40c6, 0xe084, 0xc0ff, 0xe3a0\n"
        ".hword 0x9c20, 0xe00c, 0xc189, 0xe044\n"
        ".hword 0xc001, 0xe28c, 0x9309, 0xe1a0\n"
        ".hword 0x1380, 0xe8ae, 0x40c6, 0xe084\n"
        ".hword 0x80ff, 0xe3a0, 0x7001, 0xe008\n"
        ".hword 0x8187, 0xe044, 0x8001, 0xe288\n"
        ".hword 0x7307, 0xe1a0, 0x40c6, 0xe084\n"
        ".hword 0xc0ff, 0xe3a0, 0x9421, 0xe00c\n"
        ".hword 0xc189, 0xe044, 0xc001, 0xe28c\n"
        ".hword 0x9309, 0xe1a0, 0x1380, 0xe8ae\n"
        ".hword 0x40c6, 0xe084, 0x80ff, 0xe3a0\n"
        ".hword 0x7821, 0xe008, 0x8187, 0xe044\n"
        ".hword 0x8001, 0xe288, 0x7307, 0xe1a0\n"
        ".hword 0x40c6, 0xe084, 0xc0ff, 0xe3a0\n"
        ".hword 0x9c21, 0xe00c, 0xc189, 0xe044\n"
        ".hword 0xc001, 0xe28c, 0x9309, 0xe1a0\n"
        ".hword 0x1380, 0xe8ae, 0x40c6, 0xe084\n"
        ".hword 0x80ff, 0xe3a0, 0x7002, 0xe008\n"
        ".hword 0x8187, 0xe044, 0x8001, 0xe288\n"
        ".hword 0x7307, 0xe1a0, 0x40c6, 0xe084\n"
        ".hword 0xc0ff, 0xe3a0, 0x9422, 0xe00c\n"
        ".hword 0xc189, 0xe044, 0xc001, 0xe28c\n"
        ".hword 0x9309, 0xe1a0, 0x1380, 0xe8ae\n"
        ".hword 0x40c6, 0xe084, 0x80ff, 0xe3a0\n"
        ".hword 0x7822, 0xe008, 0x8187, 0xe044\n"
        ".hword 0x8001, 0xe288, 0x7307, 0xe1a0\n"
        ".hword 0x40c6, 0xe084, 0xc0ff, 0xe3a0\n"
        ".hword 0x9c22, 0xe00c, 0xc189, 0xe044\n"
        ".hword 0xc001, 0xe28c, 0x9309, 0xe1a0\n"
        ".hword 0x1380, 0xe8ae, 0x40c6, 0xe084\n"
        ".hword 0x80ff, 0xe3a0, 0x7003, 0xe008\n"
        ".hword 0x8187, 0xe044, 0x8001, 0xe288\n"
        ".hword 0x7307, 0xe1a0, 0x40c6, 0xe084\n"
        ".hword 0xc0ff, 0xe3a0, 0x9423, 0xe00c\n"
        ".hword 0xc189, 0xe044, 0xc001, 0xe28c\n"
        ".hword 0x9309, 0xe1a0, 0x1380, 0xe8ae\n"
        ".hword 0x40c6, 0xe084, 0x80ff, 0xe3a0\n"
        ".hword 0x7823, 0xe008, 0x8187, 0xe044\n"
        ".hword 0x8001, 0xe288, 0x7307, 0xe1a0\n"
        ".hword 0x40c6, 0xe084, 0xc0ff, 0xe3a0\n"
        ".hword 0x9c23, 0xe00c, 0xc189, 0xe044\n"
        ".hword 0xc001, 0xe28c, 0x9309, 0xe1a0\n"
        ".hword 0x1380, 0xe8ae, 0x900a, 0xe045\n"
        ".hword 0x9001, 0xe289, 0xa18a, 0xe1a0\n"
        ".hword 0xe010, 0xe3a0, 0xa0c9, 0xe08a\n"
        ".hword 0x8001, 0xe55b, 0x7188, 0xe04a\n"
        ".hword 0x7001, 0xe287, 0x8308, 0xe1a0\n"
        ".hword 0xc000, 0xe28d, 0x107f, 0xe89c\n"
        ".hword 0x00c1, 0xe080, 0x20c3, 0xe082\n"
        ".hword 0x40c5, 0xe084, 0x60cc, 0xe086\n"
        ".hword 0x0000, 0xe58d, 0x2008, 0xe58d\n"
        ".hword 0x4010, 0xe58d, 0x6018, 0xe58d\n"
        ".hword 0x80c7, 0xe088, 0x5008, 0xe080\n"
        ".hword 0x5040, 0xe285, 0x53c5, 0xe1a0\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe082\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x540c, 0xe185, 0x80c7, 0xe088\n"
        ".hword 0xc008, 0xe084, 0xc040, 0xe28c\n"
        ".hword 0xc3cc, 0xe1a0, 0x580c, 0xe185\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe086\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x5c0c, 0xe185, 0x5004, 0xe48b\n"
        ".hword 0xc020, 0xe28d, 0x107f, 0xe89c\n"
        ".hword 0x00c1, 0xe080, 0x20c3, 0xe082\n"
        ".hword 0x40c5, 0xe084, 0x60cc, 0xe086\n"
        ".hword 0x0020, 0xe58d, 0x2028, 0xe58d\n"
        ".hword 0x4030, 0xe58d, 0x6038, 0xe58d\n"
        ".hword 0x80c7, 0xe088, 0x5008, 0xe080\n"
        ".hword 0x5040, 0xe285, 0x53c5, 0xe1a0\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe082\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x540c, 0xe185, 0x80c7, 0xe088\n"
        ".hword 0xc008, 0xe084, 0xc040, 0xe28c\n"
        ".hword 0xc3cc, 0xe1a0, 0x580c, 0xe185\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe086\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x5c0c, 0xe185, 0x5004, 0xe48b\n"
        ".hword 0xc040, 0xe28d, 0x107f, 0xe89c\n"
        ".hword 0x00c1, 0xe080, 0x20c3, 0xe082\n"
        ".hword 0x40c5, 0xe084, 0x60cc, 0xe086\n"
        ".hword 0x0040, 0xe58d, 0x2048, 0xe58d\n"
        ".hword 0x4050, 0xe58d, 0x6058, 0xe58d\n"
        ".hword 0x80c7, 0xe088, 0x5008, 0xe080\n"
        ".hword 0x5040, 0xe285, 0x53c5, 0xe1a0\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe082\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x540c, 0xe185, 0x80c7, 0xe088\n"
        ".hword 0xc008, 0xe084, 0xc040, 0xe28c\n"
        ".hword 0xc3cc, 0xe1a0, 0x580c, 0xe185\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe086\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x5c0c, 0xe185, 0x5004, 0xe48b\n"
        ".hword 0xc060, 0xe28d, 0x107f, 0xe89c\n"
        ".hword 0x00c1, 0xe080, 0x20c3, 0xe082\n"
        ".hword 0x40c5, 0xe084, 0x60cc, 0xe086\n"
        ".hword 0x0060, 0xe58d, 0x2068, 0xe58d\n"
        ".hword 0x4070, 0xe58d, 0x6078, 0xe58d\n"
        ".hword 0x80c7, 0xe088, 0x5008, 0xe080\n"
        ".hword 0x5040, 0xe285, 0x53c5, 0xe1a0\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe082\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x540c, 0xe185, 0x80c7, 0xe088\n"
        ".hword 0xc008, 0xe084, 0xc040, 0xe28c\n"
        ".hword 0xc3cc, 0xe1a0, 0x580c, 0xe185\n"
        ".hword 0x80c7, 0xe088, 0xc008, 0xe086\n"
        ".hword 0xc040, 0xe28c, 0xc3cc, 0xe1a0\n"
        ".hword 0x5c0c, 0xe185, 0x51f4, 0xe48b\n"
        ".hword 0xe001, 0xe25e, 0xff80, 0x1aff\n"
        ".hword 0xd080, 0xe28d, 0xba02, 0xe24b\n"
        ".hword 0x941f, 0xe8bd, 0x7c02, 0xe24b\n"
        ".hword 0x0030, 0xe897, 0x7c02, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7c02, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7c02, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7c02, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7c02, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7c02, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7c02, 0xe287\n"
        ".hword 0x0030, 0xe887, 0x7c02, 0xe287\n"
        ".hword 0x0030, 0xe887, 0xf00e, 0xe1a0\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbc02, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbc02, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbc02, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbc02, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbc02, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbc02, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbc02, 0xe28b\n"
        ".hword 0x6001, 0xe55b, 0x6406, 0xe186\n"
        ".hword 0x6806, 0xe186, 0x7006, 0xe1a0\n"
        ".hword 0x00c0, 0xe88b, 0xbc02, 0xe28b\n"
        ".hword 0xba01, 0xe24b, 0xf00e, 0xe1a0\n"
    );
};

// DECOMP_FUNC(0x00130800, 1304)
extern "C" __attribute__((naked)) void engine_func_00130800() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff0, 0xe92d, 0xd08c, 0xe24d\n"
        ".hword 0x6003, 0xe1a0, 0xa000, 0xe1a0\n"
        ".hword 0xb002, 0xe1a0, 0x004c, 0xe28d\n"
        ".hword 0x3e9a, 0xeb00, 0x004c, 0xe59d\n"
        ".hword 0x4000, 0xe3a0, 0x5000, 0xe590\n"
        ".hword 0x0000, 0xe355, 0x0015, 0x9a00\n"
        ".hword 0x2004, 0xe1a0, 0x1008, 0xe28d\n"
        ".hword 0x004c, 0xe28d, 0x431d, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0130, 0x0a00, 0x000c, 0xe59d\n"
        ".hword 0x0000, 0xe350, 0x0006, 0x0a00\n"
        ".hword 0x0000, 0xe59a, 0x7008, 0xe28d\n"
        ".hword 0x0006, 0xe897, 0x3008, 0xe590\n"
        ".hword 0x000a, 0xe1a0, 0xff33, 0xe12f\n"
        ".hword 0x0001, 0xea00, 0x0000, 0xe354\n"
        ".hword 0x001e, 0x0a00, 0x4001, 0xe284\n"
        ".hword 0x0005, 0xe154, 0xffe9, 0x3aff\n"
        ".hword 0x004c, 0xe28d, 0x42f5, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0x0048, 0xe58d\n"
        ".hword 0x0000, 0xe3a0, 0x900c, 0x828d\n"
        ".hword 0x8000, 0x83e0, 0x0044, 0xe58d\n"
        ".hword 0x0117, 0x9a00, 0x2000, 0xe1a0\n"
        ".hword 0x1058, 0xe28d, 0x004c, 0xe28d\n"
        ".hword 0x42ee, 0xeb00, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x010a, 0x0a00\n"
        ".hword 0x005c, 0xe59d, 0x0008, 0xe310\n"
        ".hword 0x0107, 0x0a00, 0x0058, 0xe59d\n"
        ".hword 0x0c20, 0xe1a0, 0x0001, 0xe350\n"
        ".hword 0x001d, 0x0a00, 0x0002, 0xe350\n"
        ".hword 0x007d, 0x0a00, 0x0003, 0xe350\n"
        ".hword 0x0058, 0x0a00, 0x00fe, 0xea00\n"
        ".hword 0x004c, 0xe28d, 0x42d9, 0xeb00\n"
        ".hword 0x5000, 0xe250, 0x4000, 0xe3a0\n"
        ".hword 0x00ff, 0x9a00, 0x2004, 0xe1a0\n"
        ".hword 0x1010, 0xe28d, 0x004c, 0xe28d\n"
        ".hword 0x42d6, 0xeb00, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0008, 0x0a00\n"
        ".hword 0x7010, 0xe28d, 0x6000, 0xe58d\n"
        ".hword 0x000a, 0xe897, 0x200b, 0xe1a0\n"
        ".hword 0x000a, 0xe1a0, 0xfb41, 0xeb05\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x00f0, 0x0a00, 0x4001, 0xe284\n"
        ".hword 0x0005, 0xe154, 0xffec, 0x3aff\n"
        ".hword 0x00eb, 0xea00, 0x1058, 0xe59d\n"
        ".hword 0x0004, 0xe59a, 0x43f5, 0xeb00\n"
        ".hword 0x0001, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x00df, 0x1a00, 0x0000, 0xe3a0\n"
        ".hword 0x0040, 0xe5cd, 0x1058, 0xe59d\n"
        ".hword 0x0028, 0xe58d, 0x0041, 0xe5cd\n"
        ".hword 0x003c, 0xe58d, 0x802c, 0xe58d\n"
        ".hword 0x8030, 0xe58d, 0x8034, 0xe58d\n"
        ".hword 0x8038, 0xe58d, 0x0004, 0xe59a\n"
        ".hword 0x500a, 0xe1a0, 0x2028, 0xe28d\n"
        ".hword 0x72a6, 0xeb00, 0x0000, 0xe350\n"
        ".hword 0x4000, 0x13a0, 0x7028, 0x128d\n"
        ".hword 0x00cd, 0x0a00, 0x0104, 0xe087\n"
        ".hword 0x600b, 0xe1a0, 0x1004, 0xe590\n"
        ".hword 0x0001, 0xe371, 0x001d, 0x0a00\n"
        ".hword 0x8020, 0xe58d, 0x0004, 0xe595\n"
        ".hword 0x2020, 0xe28d, 0x7240, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0016, 0x0a00, 0x0000, 0xe595\n"
        ".hword 0x1020, 0xe59d, 0x200c, 0xe590\n"
        ".hword 0x0005, 0xe1a0, 0xff32, 0xe12f\n"
        ".hword 0x0000, 0xe350, 0x000f, 0x0a00\n"
        ".hword 0x1000, 0xe1a0, 0x0060, 0xe28d\n"
        ".hword 0xef9a, 0xeb05, 0x0060, 0xe28d\n"
        ".hword 0xf000, 0xe320, 0xef90, 0xeb05\n"
        ".hword 0x0000, 0xe350, 0x1000, 0x1590\n"
        ".hword 0x0000, 0x1351, 0x0005, 0x9a00\n"
        ".hword 0x0004, 0xe290, 0x0003, 0x0a00\n"
        ".hword 0x1000, 0xe590, 0x2006, 0xe1a0\n"
        ".hword 0x0005, 0xe1a0, 0xef38, 0xeb05\n"
        ".hword 0x4001, 0xe284, 0x0004, 0xe354\n"
        ".hword 0xffd9, 0x3aff, 0x00a6, 0xea00\n"
        ".hword 0x1058, 0xe59d, 0x0001, 0xe371\n"
        ".hword 0x00a3, 0x0a00, 0x8018, 0xe58d\n"
        ".hword 0x0004, 0xe59a, 0x2018, 0xe28d\n"
        ".hword 0x721b, 0xeb00, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x009c, 0x0a00\n"
        ".hword 0x0000, 0xe59a, 0x1018, 0xe59d\n"
        ".hword 0x200c, 0xe590, 0x000a, 0xe1a0\n"
        ".hword 0xff32, 0xe12f, 0x1000, 0xe1b0\n"
        ".hword 0x0095, 0x0a00, 0x000c, 0xe28d\n"
        ".hword 0xef76, 0xeb05, 0x000c, 0xe28d\n"
        ".hword 0xf000, 0xe320, 0xef6c, 0xeb05\n"
        ".hword 0x0000, 0xe350, 0x1000, 0x1590\n"
        ".hword 0x0000, 0x1351, 0x008c, 0x9a00\n"
        ".hword 0x0004, 0xe290, 0x008a, 0x0a00\n"
        ".hword 0x1000, 0xe590, 0x200b, 0xe1a0\n"
        ".hword 0x000a, 0xe1a0, 0xef14, 0xeb05\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x0083, 0xea00, 0x4000, 0xe3a0\n"
        ".hword 0x4030, 0xe58d, 0x8028, 0xe58d\n"
        ".hword 0x802c, 0xe58d, 0x1058, 0xe59d\n"
        ".hword 0x0004, 0xe59a, 0x2028, 0xe28d\n"
        ".hword 0x723f, 0xeb00, 0x0000, 0xe350\n"
        ".hword 0x0028, 0x159d, 0x0001, 0x1370\n"
        ".hword 0x0077, 0x0a00, 0x1000, 0xe1a0\n"
        ".hword 0x0004, 0xe59a, 0x4387, 0xeb00\n"
        ".hword 0x0001, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0002, 0x0a00, 0x0003, 0xe350\n"
        ".hword 0x003f, 0x0a00, 0x006e, 0xea00\n"
        ".hword 0x002c, 0xe59d, 0x7028, 0xe59d\n"
        ".hword 0x0007, 0xe150, 0x006a, 0x3a00\n"
        ".hword 0x0000, 0xe3a0, 0x0024, 0xe5cd\n"
        ".hword 0x000c, 0xe58d, 0x0025, 0xe5cd\n"
        ".hword 0x0020, 0xe58d, 0x8010, 0xe58d\n"
        ".hword 0x8014, 0xe58d, 0x8018, 0xe58d\n"
        ".hword 0x801c, 0xe58d, 0x0004, 0xe59a\n"
        ".hword 0x500a, 0xe1a0, 0x1007, 0xe1a0\n"
        ".hword 0x600b, 0xe1a0, 0x200c, 0xe28d\n"
        ".hword 0x7230, 0xeb00, 0x0000, 0xe350\n"
        ".hword 0x4000, 0x13a0, 0x0023, 0x0a00\n"
        ".hword 0x0104, 0xe089, 0x1004, 0xe590\n"
        ".hword 0x0001, 0xe371, 0x001c, 0x0a00\n"
        ".hword 0x8064, 0xe58d, 0x0004, 0xe595\n"
        ".hword 0x2064, 0xe28d, 0x71cc, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0015, 0x0a00, 0x0000, 0xe595\n"
        ".hword 0x1064, 0xe59d, 0x200c, 0xe590\n"
        ".hword 0x0005, 0xe1a0, 0xff32, 0xe12f\n"
        ".hword 0x1000, 0xe1b0, 0x000e, 0x0a00\n"
        ".hword 0x0068, 0xe28d, 0xef27, 0xeb05\n"
        ".hword 0x0068, 0xe28d, 0xf000, 0xe320\n"
        ".hword 0xef1d, 0xeb05, 0x0000, 0xe350\n"
        ".hword 0x1000, 0x1590, 0x0000, 0x1351\n"
        ".hword 0x0005, 0x9a00, 0x0004, 0xe290\n"
        ".hword 0x0003, 0x0a00, 0x1000, 0xe590\n"
        ".hword 0x2006, 0xe1a0, 0x0005, 0xe1a0\n"
        ".hword 0xeec5, 0xeb05, 0x4001, 0xe284\n"
        ".hword 0x0004, 0xe354, 0xffdb, 0x3aff\n"
        ".hword 0x002c, 0xe59d, 0x7001, 0xe287\n"
        ".hword 0x0000, 0xe157, 0xffc5, 0x9aff\n"
        ".hword 0x002f, 0xea00, 0x5028, 0xe59d\n"
        ".hword 0x0001, 0xe375, 0x002c, 0x0a00\n"
        ".hword 0x0004, 0xe59a, 0x2060, 0xe28d\n"
        ".hword 0x1005, 0xe1a0, 0x71b0, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0025, 0x0a00, 0x403c, 0xe5cd\n"
        ".hword 0x4038, 0xe58d, 0x403d, 0xe5cd\n"
        ".hword 0x0004, 0xe59a, 0x2034, 0xe28d\n"
        ".hword 0x1005, 0xe1a0, 0x71c5, 0xeb00\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x001b, 0x0a00, 0x0000, 0xe59a\n"
        ".hword 0x1060, 0xe59d, 0x200c, 0xe590\n"
        ".hword 0x000a, 0xe1a0, 0xff32, 0xe12f\n"
        ".hword 0x0000, 0xe350, 0x0014, 0x0a00\n"
        ".hword 0x1000, 0xe1a0, 0x0078, 0xe28d\n"
        ".hword 0xee88, 0xeb05, 0xc000, 0xe3a0\n"
        ".hword 0xc010, 0xe5cd, 0xc011, 0xe5cd\n"
        ".hword 0xc012, 0xe5cd, 0x2034, 0xe59d\n"
        ".hword 0x300c, 0xe1a0, 0x1008, 0xe28d\n"
        ".hword 0x0078, 0xe28d, 0xc013, 0xe5cd\n"
        ".hword 0xc014, 0xe5cd, 0xee4e, 0xeb05\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0003, 0x0a00, 0x1008, 0xe59d\n"
        ".hword 0x200b, 0xe1a0, 0x000a, 0xe1a0\n"
        ".hword 0xee8d, 0xeb05, 0x0044, 0xe59d\n"
        ".hword 0x1048, 0xe59d, 0x0001, 0xe280\n"
        ".hword 0x0001, 0xe150, 0x0044, 0xe58d\n"
        ".hword 0xfee7, 0x3aff, 0x0001, 0xe3a0\n"
        ".hword 0xd08c, 0xe28d, 0x8ff0, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x0025cee4, 1304)
extern "C" u32 __h18_lift_0025cee4(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0025cee4");
extern "C" u32 __h18_lift_0025cee4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[304];
    _cfg_zero_sp(sp_buf, 304u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 304));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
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
    r4 = (r0) + (0x3000u);
    r9 = r0;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0xcu);
    r0 = _cfg_rd8((r4 + 0x84u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_0025d3ec; }
    r0 = _cfg_rd32((r4 + 0x5cu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0025d3ec; }
    r0 = (r9) + (0x1000u);
    r0 = (r0) + (0x2b8u);
    r5 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r7 = r0;
    r0 = _cfg_rd32((r4 + 0x5cu));
    r1 = (r0) + (0x5au);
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
    r11 = 0x0u;
    r1 = _cfg_rd32(r5);
    r2 = (r5) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_0025cf94; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r11);
L_0025cf94:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r5 = 0x29u;
    r2 = 0x56u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x57u;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x58u;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x59u;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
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
    if (Z) { goto L_0025d070; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r11);
L_0025d070:;
    s[16] = 0x3f800000u;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = (r9) + (0xacu);
    /* nop/hint */
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x18u));
    r8 = 0x2eu;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = 0x0u; }
    if (Z) { goto L_0025d248; }
L_0025d0a8:;
    r0 = (r9) + (r5);
    r0 = (r0) + (0x3400u);
    r0 = (r0) + (0x5cu);
    r0 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0025d238; }
    r1 = (r5) + (0x52u);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r8 = _cfg_rd32(r10);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r8 = (r8) + (0x1000u);
    r8 = (r8) + (0x2acu);
    r1 = _cfg_rd32(r8);
    r2 = (r8) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r8 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_0025d118; }
    r1 = _cfg_rd32((r8 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r8 + 0x18u), r11);
L_0025d118:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r8 = 0x2eu;
    r2 = 0x1cbu;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x15u;
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r9) + (0xacu);
    /* nop/hint */
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4bu;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4au;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4cu;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4du;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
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
    if (Z) { goto L_0025d238; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r11);
L_0025d238:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0025d0a8; }
    goto L_0025d3c8;
L_0025d248:;
    r0 = (r9) + (0x3000u);
    r0 = (r0) + (0x3a8u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r1 = (r0) + (0x52u);
    r0 = 0x15u;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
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
    if (Z) { goto L_0025d2ac; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r11);
L_0025d2ac:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x1cbu;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r9) + (0xacu);
    /* nop/hint */
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4bu;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4au;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4cu;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r2 = 0x4du;
    r1 = 0x15u;
    r0 = (r0) + (r7);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r8);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r3 = (r0) + (r6);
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
    if (Z) { goto L_0025d3c8; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r11);
L_0025d3c8:;
    sp = (sp) + (0xcu);
    s[0] = s[16];
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    sp = (sp) + (0x8u);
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
L_0025d3ec:;
    sp = (sp) + (0xcu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x001ddcd0, 1384)
extern "C" __attribute__((naked)) void camp_func_001ddcd0() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff7, 0xe92d, 0x9000, 0xe1a0\n"
        ".hword 0x8001, 0xe1a0, 0x8b02, 0xed2d\n"
        ".hword 0xd088, 0xe24d, 0x1356, 0xeb02\n"
        ".hword 0x0010, 0xe58d, 0x0cae, 0xeb03\n"
        ".hword 0x001c, 0xe280, 0x0020, 0xe58d\n"
        ".hword 0x0010, 0xe59d, 0x0000, 0xe350\n"
        ".hword 0x0148, 0x0a00, 0x4065, 0xe3a0\n"
        ".hword 0xb000, 0xe3a0, 0x8ab4, 0xeddf\n"
        ".hword 0x3009, 0xe1a0, 0x2001, 0xe3a0\n"
        ".hword 0x1024, 0xe3a0, 0x0002, 0xe3a0\n"
        ".hword 0x4004, 0xe58d, 0x8000, 0xe58d\n"
        ".hword 0xb034, 0xe58d, 0x8609, 0xeb03\n"
        ".hword 0x3009, 0xe1a0, 0x208a, 0xe3a0\n"
        ".hword 0x1024, 0xe3a0, 0x0002, 0xe3a0\n"
        ".hword 0x4004, 0xe58d, 0x8000, 0xe58d\n"
        ".hword 0x85c4, 0xeb03, 0x3009, 0xe1a0\n"
        ".hword 0x204a, 0xe3a0, 0x1024, 0xe3a0\n"
        ".hword 0x0002, 0xe3a0, 0x4004, 0xe58d\n"
        ".hword 0x8000, 0xe58d, 0x85bd, 0xeb03\n"
        ".hword 0x1049, 0xe3a0, 0x0024, 0xe3a0\n"
        ".hword 0x8656, 0xeb03, 0x5000, 0xe1a0\n"
        ".hword 0x1f9a, 0xe28f, 0x0048, 0xe28d\n"
        ".hword 0x829d, 0xfa03, 0x00fa, 0xe1d5\n"
        ".hword 0x10f8, 0xe1d5, 0x2a68, 0xeeb0\n"
        ".hword 0x0008, 0xe080, 0x1009, 0xe081\n"
        ".hword 0x0a90, 0xee00, 0x1a10, 0xee00\n"
        ".hword 0x2048, 0xe28d, 0x1000, 0xe3e0\n"
        ".hword 0x1a97, 0xeddf, 0x0002, 0xe3a0\n"
        ".hword 0x0ae0, 0xeef8, 0x0ac0, 0xeeb8\n"
        ".hword 0x1a94, 0xed9f, 0x826e, 0xeb03\n"
        ".hword 0x104c, 0xe3a0, 0x0024, 0xe3a0\n"
        ".hword 0x8640, 0xeb03, 0x5000, 0xe1a0\n"
        ".hword 0x00aa, 0xeb03, 0x2f8e, 0xe28f\n"
        ".hword 0x1002, 0xe3a0, 0x000c, 0xe58d\n"
        ".hword 0x2008, 0xe58d, 0x0012, 0xe88d\n"
        ".hword 0x10fa, 0xe1d5, 0x00f8, 0xe1d5\n"
        ".hword 0x3001, 0xe3a0, 0x2008, 0xe081\n"
        ".hword 0x1009, 0xe080, 0x0000, 0xe3a0\n"
        ".hword 0x80d9, 0xeb03, 0x0010, 0xe59d\n"
        ".hword 0x0b01, 0xe280, 0x00e8, 0xe280\n"
        ".hword 0x4000, 0xe1a0, 0x0038, 0xe58d\n"
        ".hword 0x0510, 0xeb03, 0x0040, 0xe58d\n"
        ".hword 0x0004, 0xe1a0, 0xfeae, 0xeb02\n"
        ".hword 0xa000, 0xe250, 0x8a68, 0xceb0\n"
        ".hword 0x7000, 0xe3a0, 0x00b2, 0xda00\n"
        ".hword 0x0038, 0xe59d, 0x0501, 0xeb03\n"
        ".hword 0x0007, 0xe150, 0xf000, 0xe320\n"
        ".hword 0x00aa, 0x0a00, 0x0a48, 0xeeb0\n"
        ".hword 0x862e, 0xeb03, 0x0040, 0xe59d\n"
        ".hword 0x0007, 0xe080, 0x5000, 0xe1a0\n"
        ".hword 0x12e7, 0xeb02, 0x6000, 0xe1a0\n"
        ".hword 0x10a9, 0xe287, 0x0024, 0xe3a0\n"
        ".hword 0x8616, 0xeb03, 0x4000, 0xe1a0\n"
        ".hword 0x0098, 0xe59d, 0x0000, 0xe350\n"
        ".hword 0x0004, 0x0a00, 0x0001, 0xe350\n"
        ".hword 0x0006, 0x0a00, 0x0002, 0xe350\n"
        ".hword 0x002f, 0x0a00, 0x0027, 0xea00\n"
        ".hword 0x00fa, 0xe1d4, 0xb0f8, 0xe1d4\n"
        ".hword 0x0034, 0xe58d, 0x0023, 0xea00\n"
        ".hword 0x0010, 0xe59d, 0x03fc, 0xe590\n"
        ".hword 0x0004, 0xe350, 0x0057, 0xca00\n"
        ".hword 0x0038, 0xe59d, 0x04e1, 0xeb03\n"
        ".hword 0x0007, 0xe150, 0xf000, 0xe320\n"
        ".hword 0x0052, 0xaa00, 0x0038, 0xe59d\n"
        ".hword 0x04dc, 0xeb03, 0x10a9, 0xe280\n"
        ".hword 0x0024, 0xe3a0, 0x85fb, 0xeb03\n"
        ".hword 0x30f8, 0xe1d0, 0xe000, 0xe1a0\n"
        ".hword 0x0010, 0xe59d, 0x20f8, 0xe1d4\n"
        ".hword 0x13fc, 0xe590, 0x0003, 0xe042\n"
        ".hword 0x2600, 0xe1a0, 0xcfc2, 0xe1a0\n"
        ".hword 0x0f2c, 0xe082, 0x0140, 0xe1a0\n"
        ".hword 0x0190, 0xe000, 0xb640, 0xe083\n"
        ".hword 0x00fa, 0xe1d4, 0x30fa, 0xe1de\n"
        ".hword 0x0003, 0xe040, 0x0600, 0xe1a0\n"
        ".hword 0x2fc0, 0xe1a0, 0x0f22, 0xe080\n"
        ".hword 0x0140, 0xe1a0, 0x0190, 0xe000\n"
        ".hword 0x0640, 0xe083, 0x0034, 0xe58d\n"
        ".hword 0x0000, 0xe356, 0x0038, 0x0a00\n"
        ".hword 0x0001, 0xe356, 0x0042, 0x0a00\n"
        ".hword 0x0002, 0xe356, 0x004c, 0x0a00\n"
        ".hword 0x0066, 0xea00, 0x0010, 0xe59d\n"
        ".hword 0x03fc, 0xe590, 0x0004, 0xe350\n"
        ".hword 0x002c, 0xca00, 0x0038, 0xe59d\n"
        ".hword 0x04b6, 0xeb03, 0x0007, 0xe150\n"
        ".hword 0xf000, 0xe320, 0x0027, 0xaa00\n"
        ".hword 0x0038, 0xe59d, 0x04b1, 0xeb03\n"
        ".hword 0x10a9, 0xe280, 0x0024, 0xe3a0\n"
        ".hword 0x85d0, 0xeb03, 0x20f8, 0xe1d0\n"
        ".hword 0xe000, 0xe1a0, 0x0010, 0xe59d\n"
        ".hword 0x30f8, 0xe1d4, 0x13fc, 0xe590\n"
        ".hword 0x0003, 0xe042, 0x2600, 0xe1a0\n"
        ".hword 0xcfc2, 0xe1a0, 0x0f2c, 0xe082\n"
        ".hword 0x0140, 0xe1a0, 0x0190, 0xe000\n"
        ".hword 0xb640, 0xe083, 0x00fa, 0xe1de\n"
        ".hword 0x30fa, 0xe1d4, 0x0003, 0xe040\n"
        ".hword 0x0600, 0xe1a0, 0x2fc0, 0xe1a0\n"
        ".hword 0x0f22, 0xe080, 0x0140, 0xe1a0\n"
        ".hword 0x0190, 0xe000, 0x0640, 0xe083\n"
        ".hword 0xffd3, 0xeaff, 0x0000, 0x3f80\n"
        ".hword 0x6582, 0x9582, 0x9382, 0x8982\n"
        ".hword 0x8f82, 0x8e82, 0x4081, 0x6f82\n"
        ".hword 0x8f82, 0x9382, 0x9382, 0x8982\n"
        ".hword 0x8282, 0x8c82, 0x8582, 0x4681\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x0000\n"
        ".hword 0xcccd, 0x3f0c, 0x6425, 0x0000\n"
        ".hword 0xb0f8, 0xe1d4, 0x00fa, 0xe1d4\n"
        ".hword 0xffc3, 0xeaff, 0x0000, 0xe3a0\n"
        ".hword 0x0000, 0xe58d, 0x0034, 0xe59d\n"
        ".hword 0x0a48, 0xeeb0, 0x200b, 0xe089\n"
        ".hword 0x3000, 0xe088, 0x0010, 0xe59d\n"
        ".hword 0x1005, 0xe1a0, 0x251d, 0xebff\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x0026, 0xea00, 0x0000, 0xe3a0\n"
        ".hword 0x0000, 0xe58d, 0x0034, 0xe59d\n"
        ".hword 0x0a48, 0xeeb0, 0x200b, 0xe089\n"
        ".hword 0x3000, 0xe088, 0x0010, 0xe59d\n"
        ".hword 0x1005, 0xe1a0, 0x453c, 0xebff\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x001a, 0xea00, 0x6000, 0xe3a0\n"
        ".hword 0x0000, 0xe355, 0x4006, 0xe1a0\n"
        ".hword 0x0006, 0xda00, 0x0004, 0xe1a0\n"
        ".hword 0x1259, 0xeb02, 0x0002, 0xe350\n"
        ".hword 0x6001, 0x0286, 0x4001, 0xe284\n"
        ".hword 0x0004, 0xe155, 0xfff8, 0xcaff\n"
        ".hword 0x0020, 0xe59d, 0x1000, 0xe3a0\n"
        ".hword 0x0a48, 0xeeb0, 0x4006, 0xe080\n"
        ".hword 0x200b, 0xe089, 0x01d0, 0xe1d4\n"
        ".hword 0x1000, 0xe58d, 0x1005, 0xe1a0\n"
        ".hword 0x0004, 0xe58d, 0x0034, 0xe59d\n"
        ".hword 0x3000, 0xe088, 0x0010, 0xe59d\n"
        ".hword 0x2586, 0xebff, 0x0010, 0xe5d4\n"
        ".hword 0x0000, 0xe350, 0x0004, 0x0a00\n"
        ".hword 0x0a48, 0xeeb0, 0x8585, 0xeb03\n"
        ".hword 0x7001, 0xe287, 0x000a, 0xe157\n"
        ".hword 0xff4c, 0xbaff, 0x0038, 0xe59d\n"
        ".hword 0x0454, 0xeb03, 0x4000, 0xe1a0\n"
        ".hword 0x0038, 0xe59d, 0x044b, 0xeb03\n"
        ".hword 0x5000, 0xe084, 0x0005, 0xe1a0\n"
        ".hword 0x1237, 0xeb02, 0x4000, 0xe1a0\n"
        ".hword 0x0038, 0xe59d, 0x0445, 0xeb03\n"
        ".hword 0x10a9, 0xe280, 0x0024, 0xe3a0\n"
        ".hword 0x8564, 0xeb03, 0x0000, 0xe354\n"
        ".hword 0x7000, 0xe1a0, 0xa001, 0xe3a0\n"
        ".hword 0x0004, 0x0a00, 0x0001, 0xe354\n"
        ".hword 0x000e, 0x0a00, 0x0002, 0xe354\n"
        ".hword 0x0018, 0x0a00, 0x002f, 0xea00\n"
        ".hword 0xa000, 0xe58d, 0x10fa, 0xe1d7\n"
        ".hword 0x00f8, 0xe1d0, 0x0a68, 0xeeb0\n"
        ".hword 0x3008, 0xe081, 0x2009, 0xe080\n"
        ".hword 0x0010, 0xe59d, 0x1005, 0xe1a0\n"
        ".hword 0x24ce, 0xebff, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0023, 0xea00\n"
        ".hword 0xa000, 0xe58d, 0x10fa, 0xe1d7\n"
        ".hword 0x00f8, 0xe1d0, 0x0a68, 0xeeb0\n"
        ".hword 0x3008, 0xe081, 0x2009, 0xe080\n"
        ".hword 0x0010, 0xe59d, 0x1005, 0xe1a0\n"
        ".hword 0x44ed, 0xebff, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0017, 0xea00\n"
        ".hword 0x6000, 0xe3a0, 0x0000, 0xe355\n"
        ".hword 0x4006, 0xe1a0, 0x0006, 0xda00\n"
        ".hword 0x0004, 0xe1a0, 0x120a, 0xeb02\n"
        ".hword 0x0002, 0xe350, 0x6001, 0x0286\n"
        ".hword 0x4001, 0xe284, 0x0005, 0xe154\n"
        ".hword 0xfff8, 0xbaff, 0x0020, 0xe59d\n"
        ".hword 0x0a68, 0xeeb0, 0x0006, 0xe080\n"
        ".hword 0x01d0, 0xe1d0, 0xa000, 0xe58d\n"
        ".hword 0x0004, 0xe58d, 0x10fa, 0xe1d7\n"
        ".hword 0x00f8, 0xe1d7, 0x3008, 0xe081\n"
        ".hword 0x2009, 0xe080, 0x0010, 0xe59d\n"
        ".hword 0x1005, 0xe1a0, 0x2537, 0xebff\n"
        ".hword 0x0a68, 0xeeb0, 0x8539, 0xeb03\n"
        ".hword 0xd088, 0xe28d, 0x8b02, 0xecbd\n"
        ".hword 0xd00c, 0xe28d, 0x8ff0, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x001977ac, 1408)
extern "C" u32 __h18_lift_001977ac(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_001977ac");
extern "C" u32 __h18_lift_001977ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[296];
    _cfg_zero_sp(sp_buf, 296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 296));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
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
    r0 = 0x0u;
    r1 = 0x43da90u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x24u);
    _cfg_wr32((sp + 0x18u), r0);
    r5 = _cfg_rd32(r1);
    _cfg_wr32((sp + 0x8u), r0);
    _cfg_wr32((sp + 0xcu), r0);
    r0 = __h18_call_0028f914(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_001977ec; }
    r0 = 0x418u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019784c; }
L_001977ec:;
    /* nop/hint */
    r0 = __h18_call_0028f914(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00197828; }
    r0 = 0x453u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_00197828; }
    r0 = 0x425u;
    r0 = __h18_call_002c0ba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019784c; }
L_00197828:;
    /* nop/hint */
    r0 = __h18_call_0028f914(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00197854; }
    r0 = __h18_call_00223fa0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00197854; }
L_0019784c:;
    r0 = 0x1u;
    _cfg_wr32((sp + 0x18u), r0);
L_00197854:;
    r0 = (r5) + (0x400u);
    r0 = (r0) + (0x248u);
    r4 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_sub_f(r6, 0x0u, N, Z, C, V);
    if (N != V) { r0 = (0x0u) - (r6); }
    (void)_cfg_sub_f(r0, 0x140u, N, Z, C, V);
    if (N == V) { goto L_00197d20; }
    r7 = 0xc9u;
    r3 = r6;
    r2 = 0x0u;
    r1 = 0x1du;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r3 = r6;
    r2 = 0x1u;
    r1 = 0x1du;
    r0 = 0x2u;
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r4);
    _cfg_wr32(_b + 4u, r7);
    }
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = (r5) + (0x34u);
    /* nop/hint */
    r0 = __h18_call_0029ebf8(r0, r1, r2, r3);
    s[16] = 0x3f800000u;
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r4 = 0x0u;
    if (Z || (N != V)) { goto L_00197a70; }
    r0 = (0x8u) - (r8);
    r1 = (0x7u) - (r8);
    r0 = (r0) + ((r0 >> 31u));
    r3 = 0x4u;
    r1 = (r1) + ((r1 >> 31u));
    r0 = (r3) + (_cfg_asr32(r0, 1u));
    r2 = 0x14u;
    _cfg_wr32((sp + 0x1cu), r0);
    s[17] = 0x3f000000u;
    r0 = (r2) + (_cfg_asr32(r1, 1u));
    _cfg_wr32((sp + 0x20u), r0);
L_00197900:;
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r6 = (r0) + (0x800u);
    r6 = (r6) + (0x104u);
    r0 = r6;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r10 = r0;
    r0 = r6;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r9 = r0;
    r0 = (r5) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (Z) { r0 = _cfg_rd8((r5 + 0xadu)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V); }
    if (Z) { r0 = _cfg_rd32((sp + 0x18u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00197978; }
    r0 = r6;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00197978; }
    r0 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00197978; }
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V); }
    if (!Z) { goto L_00197a64; }
L_00197978:;
    r0 = _cfg_rd8s((r5 + 0x98u));
    r1 = r4;
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    _cfg_logic_f((r8) & (0x1u), N, Z);
    r7 = r0;
    if (Z) { r0 = _cfg_rd32((sp + 0x1cu)); }
    if (!Z) { r0 = _cfg_rd32((sp + 0x20u)); }
    r1 = (r0) + (r4);
    r0 = 0x1du;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r1 = 0xceu;
    r2 = 0x22u;
    r0 = (r0) + (r9);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r6 + 0x8u));
    r1 = 0x1du;
    r3 = (r0) + (r10);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r6 + 0xau));
    r1 = _cfg_rd16s((r6 + 0x8u));
    r11 = r7;
    r6 = (r0) + (r9);
    r7 = 0xd3u;
    r10 = (r10) + (r1);
    r0 = r11;
    r0 = __h18_call_00292ae8(r0, r1, r2, r3);
    r9 = r0;
    r0 = 0x0u;
    r3 = r0;
    _cfg_wr32((sp + 0x10u), r0);
    _cfg_wr32((sp + 0x14u), r0);
    r2 = (sp) + (0x14u);
    r1 = (sp) + (0x10u);
    r0 = r11;
    r0 = __h18_call_002ccb78(r0, r1, r2, r3);
    r0 = r9;
    /* nop/hint */
    r0 = __h18_call_00198e7c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = s[17]; }
    if (!Z) { r0 = __h18_call_002bf710(r0, r1, r2, r3); }
    r2 = _cfg_rd32((sp + 0x10u));
    r3 = r10;
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    { u32 _a = sp; _cfg_wr32(_a, r6); _cfg_wr32(_a + 4u, r7); }
    r2 = _cfg_rd32((sp + 0x14u));
    r3 = r10;
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    s[0] = s[16];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00197a64:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, r8, N, Z, C, V);
    if (N != V) { goto L_00197900; }
L_00197a70:;
    r0 = (r5) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd8((r5 + 0xadu));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x18u)); }
    if (Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_00197d20; }
    r0 = ((r4 << 3u)) - (r4);
    r0 = (r0) + ((r0 << 2u));
    r0 = (r5) + ((r0 << 2u));
    r0 = (r0) + (0x800u);
    r0 = (r0) + (0x104u);
    r6 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_00197d20; }
    r0 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (Z) { goto L_00197d20; }
    (void)_cfg_sub_f(r0, 0x1eu, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1fu, N, Z, C, V); }
    if (Z) { goto L_00197d20; }
    r0 = r6;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r9 = r0;
    r0 = r6;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r10 = r0;
    r0 = (r5) + ((r4 << 1u));
    r0 = (r0) + (0xd00u);
    r0 = _cfg_rd16s((r0 + 0xf0u));
    r0 = __h18_call_0029d8fc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (Z) { r7 = 0x0u; }
    if (Z) { r6 = r7; }
    if (Z) { goto L_00197b28; }
    r0 = (r5) + (0xc00u);
    r0 = (r0) + (0x164u);
    r4 = r0;
    r0 = __h18_call_002bef7c(r0, r1, r2, r3);
    r7 = r0;
    r0 = r4;
    r0 = __h18_call_002bef70(r0, r1, r2, r3);
    r6 = r0;
L_00197b28:;
    r0 = (r5) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r2 = _cfg_rd8s((r5 + 0x98u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_002994b4(r0, r1, r2, r3);
    _cfg_logic_f((r8) & (0x1u), N, Z);
    r11 = r0;
    if (Z) { r0 = (0x8u) - (r8); }
    if (!Z) { r0 = (0x7u) - (r8); }
    if (Z) { r1 = 0xcu; }
    r0 = (r0) + ((r0 >> 31u));
    if (!Z) { r1 = 0x1bu; }
    r4 = (r1) + (_cfg_asr32(r0, 1u));
    r0 = (r5) + (0x34u);
    r0 = __h18_call_0029eba8(r0, r1, r2, r3);
    r1 = (r0) + (r4);
    r0 = 0x1du;
    r0 = __h18_call_002bf6d0(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd16s((r0 + 0xau));
    r6 = (r6) + (r10);
    r1 = 0xd8u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r7 = (r7) + (r9);
    r2 = 0x23u;
    r3 = (r0) + (r7);
    r1 = 0x1du;
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd32((r5 + 0x18u));
    (void)_cfg_sub_f(r0, 0x6u, N, Z, C, V);
    if (!Z) { goto L_00197cc0; }
    r0 = (r5) + (0xc00u);
    r0 = (r0) + (0x164u);
    s[0] = _cfg_rd32((r0 + 0x20u));
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r8 = 0x44ea00u;
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r5 = _cfg_rd32(r8);
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r1 = r0;
    r0 = _cfg_rd32(r5);
    r2 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r1);
    r2 = _cfg_rd8((r5 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_00197c24; }
    r2 = _cfg_rd32((r5 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_00197c24:;
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0xdbu;
    r2 = 0x23u;
    r0 = (r0) + (r6);
    { u32 _a = sp; _cfg_wr32(_a, r0); _cfg_wr32(_a + 4u, r1); }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r1 = 0x1du;
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    goto L_00197c78;
L_00197c78:;
    r5 = _cfg_rd32(r8);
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
    if (Z) { goto L_00197cb8; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r5 + 0x18u), r0);
L_00197cb8:;
    s[0] = s[16];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
L_00197cc0:;
    r3 = 0x1u;
    r2 = (sp) + (0xcu);
    r1 = (sp) + (0x8u);
    r0 = r11;
    r0 = __h18_call_002ccb78(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r5 = 0xddu;
    r1 = 0x1du;
    r0 = (r0) + (r6);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r2 = _cfg_rd32((sp + 0x8u));
    r3 = (r0) + (r7);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r4 + 0xau));
    r1 = 0x1du;
    r0 = (r0) + (r10);
    { u32 _b = sp;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r5);
    }
    r0 = _cfg_rd16s((r4 + 0x8u));
    r2 = _cfg_rd32((sp + 0xcu));
    r3 = (r0) + (r9);
    r0 = 0x2u;
    r0 = __h18_call_002bf460(r0, r1, r2, r3);
L_00197d20:;
    sp = (sp) + (0x24u);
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x001458a8, 1416)
extern "C" u32 __h18_lift_001458a8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("battle_func_001458a8");
extern "C" u32 __h18_lift_001458a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[400];
    _cfg_zero_sp(sp_buf, 400u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 400));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 20u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, lr);
    r4 = r0;
    r0 = (r0) + (0x18u);
    s[1] = 0x3f800000u;
    s[0] = 0x0u;
    s[4] = 0x4222f983u;
    r12 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x10cu);
    lr = r12;
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r0 = (r4) + (0x10u);
    _cfg_wr32((r4 + 0x20u), s[0]);
    s[1] = 0xbf800000u;
    _cfg_wr32((r4 + 0xcu), s[0]);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    s[1] = _cfg_rd32((r4 + 0x38u));
    r0 = 0x47800000u;
    s[1] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[4]));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[5] = s[0];
    s[2] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    if (!C) { r3 = 0x1u; }
    if (C) { r3 = 0x0u; }
    s[3] = 0x47800000u;
    s[1] = s[5];
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00145930; }
L_00145920:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00145920; }
L_00145930:;
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0014594c; }
L_0014593c:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r1 = s[0];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0014593c; }
L_0014594c:;
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_00145968; }
L_00145958:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_00145958; }
L_00145968:;
    s[6] = static_cast<u32>(_cfg_f32(s[2]));
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    r1 = s[6];
    s[6] = static_cast<u32>(_cfg_f32(s[0]));
    r1 = ((r1) & 0xFFFFu);
    r2 = s[6];
    s[6] = static_cast<u32>(_cfg_f32(s[1]));
    r2 = ((r2) & 0xFFFFu);
    r6 = (r2) & (0xffu);
    r5 = s[6];
    s[6] = r1;
    r1 = (r1) & (0xffu);
    r5 = ((r5) & 0xFFFFu);
    r7 = (r5) & (0xffu);
    s[7] = _cfg_u32(static_cast<float>(s[6]));
    s[6] = r2;
    r2 = 0x407fc0u;
    r6 = (r2) + ((r6 << 4u));
    s[8] = _cfg_u32(static_cast<float>(s[6]));
    s[6] = r5;
    r5 = (r2) + ((r1 << 4u));
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[7]));
    s[7] = _cfg_rd32(r5);
    s[10] = _cfg_rd32((r5 + 0x4u));
    r1 = (r2) + ((r7 << 4u));
    s[6] = _cfg_u32(static_cast<float>(s[6]));
    r5 = (r5) + (0x8u);
    s[9] = _cfg_rd32((r6 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[8]));
    { u32 _b = r5;
    s[12] = _cfg_rd32(_b + 0u);
    s[13] = _cfg_rd32(_b + 4u);
    }
    s[8] = _cfg_rd32(r1);
    s[11] = _cfg_rd32((r1 + 0x4u));
    r1 = (r1) + (0x8u);
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[2]) * _cfg_f32(s[12])));
    { u32 _b = r1;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[6]));
    s[6] = _cfg_rd32(r6);
    r6 = (r6) + (0x8u);
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[2]) * _cfg_f32(s[13])));
    { u32 _b = r6;
    s[14] = _cfg_rd32(_b + 0u);
    s[15] = _cfg_rd32(_b + 4u);
    }
    r1 = (sp) + (0xe4u);
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[0]) * _cfg_f32(s[14])));
    if (!Z) { s[7] = _cfg_u32((-_cfg_f32(s[7]))); }
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[1]) * _cfg_f32(s[16])));
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[1]) * _cfg_f32(s[17])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[0]) * _cfg_f32(s[15])));
    if (!Z) { s[6] = _cfg_u32((-_cfg_f32(s[6]))); }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { s[8] = _cfg_u32((-_cfg_f32(s[8]))); }
    s[0] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[11]));
    s[1] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[11]));
    s[14] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[9]));
    s[11] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[9]));
    s[2] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[8]));
    s[13] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[8]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[9]));
    s[9] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[9]));
    s[15] = _cfg_u32((-_cfg_f32(s[6])));
    s[7] = s[2];
    s[12] = s[13];
    _cfg_wr32((sp + 0xe0u), s[8]);
    _cfg_wr32((sp + 0xf4u), s[14]);
    _cfg_wr32((sp + 0xf8u), s[9]);
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[0]) * _cfg_f32(s[6])));
    s[12] = _cfg_u32((-_cfg_f32(s[12])) + (_cfg_f32(s[1]) * _cfg_f32(s[6])));
    s[1] = _cfg_u32((-_cfg_f32(s[1])) + (_cfg_f32(s[13]) * _cfg_f32(s[6])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[2]) * _cfg_f32(s[6])));
    _cfg_wr32((sp + 0xd8u), s[7]);
    _cfg_wr32((sp + 0xf0u), s[15]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    r1 = (sp) + (0xd0u);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[11]);
    _cfg_wr32(_b + 4u, s[12]);
    }
    r1 = 0x0u;
    _cfg_wr32((sp + 0xdcu), r1);
    _cfg_wr32((sp + 0xecu), r1);
    _cfg_wr32((sp + 0xfcu), r1);
    s[0] = _cfg_rd32((r4 + 0x3cu));
    r5 = r1;
    r7 = 0x0u;
    s[1] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[0] = s[5];
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    s[2] = s[5];
    if (!C) { r6 = 0x1u; }
    if (C) { r6 = 0x0u; }
    r3 = s[1];
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (N != V) { goto L_00145ae4; }
L_00145ad4:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r3 = s[1];
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (N == V) { goto L_00145ad4; }
L_00145ae4:;
    r3 = s[2];
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (N != V) { goto L_00145b00; }
L_00145af0:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r3 = s[2];
    (void)_cfg_sub_f(r3, r0, N, Z, C, V);
    if (N == V) { goto L_00145af0; }
L_00145b00:;
    s[6] = static_cast<u32>(_cfg_f32(s[0]));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r3 = s[6];
    s[6] = static_cast<u32>(_cfg_f32(s[1]));
    r3 = ((r3) & 0xFFFFu);
    r12 = s[6];
    s[6] = static_cast<u32>(_cfg_f32(s[2]));
    r12 = ((r12) & 0xFFFFu);
    lr = s[6];
    s[6] = r3;
    r3 = (r3) & (0xffu);
    lr = ((lr) & 0xFFFFu);
    s[7] = lr;
    r3 = (r2) + ((r3 << 4u));
    s[8] = _cfg_u32(static_cast<float>(s[6]));
    s[6] = r12;
    r12 = (r12) & (0xffu);
    lr = (lr) & (0xffu);
    s[7] = _cfg_u32(static_cast<float>(s[7]));
    r12 = (r2) + ((r12 << 4u));
    { u32 _b = r3;
    s[10] = _cfg_rd32(_b + 0u);
    r3 = _b + 4u;
    }
    s[6] = _cfg_u32(static_cast<float>(s[6]));
    lr = (r2) + ((lr << 4u));
    { u32 _b = r3;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    s[13] = _cfg_rd32(_b + 8u);
    }
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[8]));
    s[8] = _cfg_rd32((r12 + 0x4u));
    s[9] = _cfg_rd32((lr + 0x4u));
    r3 = (sp) + (0x5cu);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[7]));
    s[7] = _cfg_rd32(lr);
    lr = (lr) + (0x8u);
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[6]));
    s[6] = _cfg_rd32(r12);
    r12 = (r12) + (0x8u);
    { u32 _b = lr;
    s[16] = _cfg_rd32(_b + 0u);
    s[17] = _cfg_rd32(_b + 4u);
    }
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[0]) * _cfg_f32(s[12])));
    s[11] = _cfg_u32(_cfg_f32(s[11]) + (_cfg_f32(s[0]) * _cfg_f32(s[13])));
    { u32 _b = r12;
    s[14] = _cfg_rd32(_b + 0u);
    s[15] = _cfg_rd32(_b + 4u);
    }
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[2]) * _cfg_f32(s[16])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[2]) * _cfg_f32(s[17])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[1]) * _cfg_f32(s[14])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[1]) * _cfg_f32(s[15])));
    if (!Z) { s[10] = _cfg_u32((-_cfg_f32(s[10]))); }
    (void)_cfg_sub_f(r6, 0x0u, N, Z, C, V);
    s[2] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[9]));
    if (!Z) { s[6] = _cfg_u32((-_cfg_f32(s[6]))); }
    (void)_cfg_sub_f(r7, 0x0u, N, Z, C, V);
    if (!Z) { s[7] = _cfg_u32((-_cfg_f32(s[7]))); }
    s[12] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[9]));
    s[9] = _cfg_u32(_cfg_f32(s[9]) * _cfg_f32(s[8]));
    s[15] = _cfg_u32((-_cfg_f32(s[6])));
    s[13] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[7]));
    s[14] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[7]));
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[8]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[8]));
    s[8] = _cfg_u32(_cfg_f32(s[11]) * _cfg_f32(s[8]));
    _cfg_wr32((sp + 0x58u), s[9]);
    s[0] = s[13];
    s[1] = s[14];
    _cfg_wr32((sp + 0x68u), s[7]);
    _cfg_wr32((sp + 0x7cu), s[10]);
    _cfg_wr32((sp + 0x80u), s[8]);
    s[0] = _cfg_u32((-_cfg_f32(s[0])) + (_cfg_f32(s[12]) * _cfg_f32(s[6])));
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[2]) * _cfg_f32(s[6])));
    s[12] = _cfg_u32((-_cfg_f32(s[12])) + (_cfg_f32(s[13]) * _cfg_f32(s[6])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[14]) * _cfg_f32(s[6])));
    _cfg_wr32((sp + 0x70u), s[12]);
    _cfg_wr32((sp + 0x6cu), s[2]);
    _cfg_wr32((sp + 0x78u), s[15]);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    _cfg_wr32((sp + 0x64u), r1);
    _cfg_wr32((sp + 0x74u), r1);
    _cfg_wr32((sp + 0x84u), r1);
    s[0] = _cfg_rd32((r4 + 0x40u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[4]));
    s[2] = s[5];
    r12 = 0x0u;
    r3 = r12;
    _cfg_vcmp_f(s[0], s[5], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    s[0] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[0])));
    if (!C) { lr = 0x1u; }
    if (C) { lr = 0x0u; }
    r5 = s[0];
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (N != V) { goto L_00145c68; }
L_00145c58:;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[3]));
    r5 = s[0];
    (void)_cfg_sub_f(r5, r0, N, Z, C, V);
    if (N == V) { goto L_00145c58; }
L_00145c68:;
    s[1] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[5]));
    r0 = ((r0) & 0xFFFFu);
    r5 = s[1];
    s[1] = static_cast<u32>(_cfg_f32(s[0]));
    r5 = ((r5) & 0xFFFFu);
    r6 = s[1];
    s[1] = r0;
    r6 = ((r6) & 0xFFFFu);
    goto L_00145cb0;
L_00145cb0:;
    s[3] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = r5;
    r0 = (r0) & (0xffu);
    r5 = (r5) & (0xffu);
    r0 = (r2) + ((r0 << 4u));
    r5 = (r2) + ((r5 << 4u));
    s[7] = _cfg_rd32((r0 + 0x4u));
    s[4] = _cfg_u32(static_cast<float>(s[1]));
    s[1] = r6;
    r6 = (r6) & (0xffu);
    s[3] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r2 = (r2) + ((r6 << 4u));
    s[6] = _cfg_rd32((r5 + 0x4u));
    s[2] = _cfg_rd32(r2);
    s[1] = _cfg_u32(static_cast<float>(s[1]));
    s[8] = _cfg_rd32((r2 + 0x4u));
    r2 = (r2) + (0x8u);
    s[4] = _cfg_u32(_cfg_f32(s[5]) - _cfg_f32(s[4]));
    { u32 _b = r2;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    r2 = (sp) + (0xd0u);
    s[5] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[1]));
    s[1] = _cfg_rd32(r0);
    r0 = (r0) + (0x8u);
    s[0] = _cfg_rd32(r5);
    r5 = (r5) + (0x8u);
    { u32 _b = r0;
    s[9] = _cfg_rd32(_b + 0u);
    s[10] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x8u);
    { u32 _b = r5;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    s[1] = _cfg_u32(_cfg_f32(s[1]) + (_cfg_f32(s[3]) * _cfg_f32(s[9])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[5]) * _cfg_f32(s[13])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[3]) * _cfg_f32(s[10])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + (_cfg_f32(s[4]) * _cfg_f32(s[11])));
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[5]) * _cfg_f32(s[14])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[4]) * _cfg_f32(s[12])));
    if (!Z) { s[1] = _cfg_u32((-_cfg_f32(s[1]))); }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = _cfg_u32((-_cfg_f32(s[0]))); }
    (void)_cfg_sub_f(lr, 0x0u, N, Z, C, V);
    if (!Z) { s[2] = _cfg_u32((-_cfg_f32(s[2]))); }
    s[3] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[8]));
    s[9] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[8]));
    s[12] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[6]));
    s[8] = _cfg_u32(_cfg_f32(s[8]) * _cfg_f32(s[6]));
    s[13] = _cfg_u32((-_cfg_f32(s[0])));
    s[4] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[2]));
    s[10] = _cfg_u32(_cfg_f32(s[1]) * _cfg_f32(s[2]));
    s[11] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[6]));
    s[2] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[6]));
    _cfg_wr32((sp + 0x88u), s[8]);
    s[1] = s[4];
    s[5] = s[10];
    _cfg_wr32((sp + 0x98u), s[11]);
    _cfg_wr32((sp + 0xacu), s[12]);
    _cfg_wr32((sp + 0xb0u), s[2]);
    s[1] = _cfg_u32((-_cfg_f32(s[1])) + (_cfg_f32(s[3]) * _cfg_f32(s[0])));
    s[3] = _cfg_u32((-_cfg_f32(s[3])) + (_cfg_f32(s[4]) * _cfg_f32(s[0])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[9]) * _cfg_f32(s[0])));
    s[9] = _cfg_u32(_cfg_f32(s[9]) + (_cfg_f32(s[10]) * _cfg_f32(s[0])));
    _cfg_wr32((sp + 0x8cu), s[1]);
    _cfg_wr32((sp + 0xa0u), s[3]);
    _cfg_wr32((sp + 0x90u), s[5]);
    _cfg_wr32((sp + 0x9cu), s[9]);
    _cfg_wr32((sp + 0xa8u), s[13]);
    _cfg_wr32((sp + 0x94u), r1);
    _cfg_wr32((sp + 0xa4u), r1);
    _cfg_wr32((sp + 0xb4u), r1);
    r1 = (sp) + (0x58u);
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    r1 = (sp) + (0x8u);
    r2 = (sp) + (0x88u);
    r0 = r1;
    r0 = __h18_call_002a5078(r0, r1, r2, r3);
    r2 = (r4) + (0x18u);
    r1 = (sp) + (0x8u);
    r0 = r2;
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    r2 = (r4) + (0xcu);
    r1 = (sp) + (0x8u);
    r0 = r2;
    r0 = __h18_call_002ad6d8(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0xcu));
    s[1] = _cfg_rd32(r4);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0xcu), s[0]);
    s[0] = _cfg_rd32((r4 + 0x10u));
    s[1] = _cfg_rd32((r4 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x10u), s[0]);
    s[0] = _cfg_rd32((r4 + 0x14u));
    s[1] = _cfg_rd32((r4 + 0x8u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[1]));
    _cfg_wr32((r4 + 0x14u), s[0]);
    sp = (sp) + (0x10cu);
    s[16] = _cfg_rd32(sp + 0u); s[17] = _cfg_rd32(sp + 4u);
    sp += 8u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    sp += 20u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x001f6ac4, 1484)
extern "C" __attribute__((naked)) void ui_func_001f6ac4() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff0, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x54a0, 0xe59f, 0x8b06, 0xed2d\n"
        ".hword 0xdf71, 0xe24d, 0x0000, 0xe595\n"
        ".hword 0x2c20, 0xeb03, 0x1004, 0xe594\n"
        ".hword 0x0060, 0xe594, 0x1024, 0xe58d\n"
        ".hword 0x0001, 0xe150, 0x0024, 0xb58d\n"
        ".hword 0x0014, 0xe594, 0x0001, 0xe310\n"
        ".hword 0x0003, 0x0a00, 0x2028, 0xe28d\n"
        ".hword 0x1001, 0xe3a0, 0x0004, 0xe1a0\n"
        ".hword 0x82a5, 0xeb01, 0x0014, 0xe594\n"
        ".hword 0x0002, 0xe310, 0x0003, 0x0a00\n"
        ".hword 0x2f66, 0xe28d, 0x1002, 0xe3a0\n"
        ".hword 0x0004, 0xe1a0, 0x829e, 0xeb01\n"
        ".hword 0x0014, 0xe594, 0x0004, 0xe310\n"
        ".hword 0x0003, 0x0a00, 0x20d0, 0xe28d\n"
        ".hword 0x1004, 0xe3a0, 0x0004, 0xe1a0\n"
        ".hword 0x8297, 0xeb01, 0x0014, 0xe594\n"
        ".hword 0x0020, 0xe310, 0x0003, 0x0a00\n"
        ".hword 0x2e1a, 0xe28d, 0x1020, 0xe3a0\n"
        ".hword 0x0004, 0xe1a0, 0x8290, 0xeb01\n"
        ".hword 0x0014, 0xe594, 0x0080, 0xe310\n"
        ".hword 0x0003, 0x0a00, 0x20c8, 0xe28d\n"
        ".hword 0x1080, 0xe3a0, 0x0004, 0xe1a0\n"
        ".hword 0x8289, 0xeb01, 0x0014, 0xe594\n"
        ".hword 0x0008, 0xe310, 0x0006, 0x0a00\n"
        ".hword 0x20c8, 0xe28d, 0x1008, 0xe3a0\n"
        ".hword 0x0004, 0xe1a0, 0x8282, 0xeb01\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x0004, 0xea00, 0x0702, 0xe310\n"
        ".hword 0x0002, 0x0a00, 0x0040, 0xe284\n"
        ".hword 0x1000, 0xe3a0, 0x0cf8, 0xe1cd\n"
        ".hword 0x53b0, 0xe59f, 0x10b4, 0xe594\n"
        ".hword 0x0000, 0xe595, 0x2c5b, 0xeb03\n"
        ".hword 0x0067, 0xe5d4, 0x1066, 0xe5d4\n"
        ".hword 0x2065, 0xe5d4, 0x0a10, 0xee01\n"
        ".hword 0x3064, 0xe5d4, 0x1a90, 0xee00\n"
        ".hword 0x2a90, 0xee01, 0x0ae2, 0xed9f\n"
        ".hword 0x0000, 0xe595, 0x3a41, 0xeeb8\n"
        ".hword 0x3a10, 0xee01, 0x2a60, 0xeef8\n"
        ".hword 0x0a61, 0xeef8, 0x2a41, 0xeeb8\n"
        ".hword 0x1a00, 0xee63, 0x1a80, 0xee22\n"
        ".hword 0x0a80, 0xee60, 0x0a00, 0xee22\n"
        ".hword 0x338b, 0xeb05, 0x10a8, 0xe594\n"
        ".hword 0x0000, 0xe3a0, 0x01a8, 0xe58d\n"
        ".hword 0x0018, 0xe594, 0x0002, 0xe311\n"
        ".hword 0x1030, 0xe590, 0x11ac, 0xe58d\n"
        ".hword 0x1038, 0xe590, 0x1034, 0xe58d\n"
        ".hword 0x003c, 0xe590, 0x00c0, 0xe58d\n"
        ".hword 0x00ac, 0x1284, 0x01a8, 0x158d\n"
        ".hword 0x0070, 0xe28d, 0x57de, 0xeb02\n"
        ".hword 0x9ac8, 0xeddf, 0x9ac8, 0xed9f\n"
        ".hword 0x9a1f, 0xedcd, 0x9a23, 0xedcd\n"
        ".hword 0x9a27, 0xedcd, 0x9a28, 0xedcd\n"
        ".hword 0x9a29, 0xedcd, 0x9a2a, 0xedcd\n"
        ".hword 0x1070, 0xe28d, 0x9a2b, 0xed8d\n"
        ".hword 0x0001, 0xe1a0, 0x0388, 0xeb03\n"
        ".hword 0x0024, 0xe59d, 0x0000, 0xe350\n"
        ".hword 0x0000, 0xe3a0, 0x0030, 0xe58d\n"
        ".hword 0x00f4, 0xda00, 0xaab9, 0xed9f\n"
        ".hword 0x8ab9, 0xeddf, 0xaab9, 0xeddf\n"
        ".hword 0x0030, 0xe59d, 0xc0d0, 0xe59d\n"
        ".hword 0x3198, 0xe59d, 0x8a69, 0xeeb0\n"
        ".hword 0x1080, 0xe080, 0x01ac, 0xe59d\n"
        ".hword 0x21a8, 0xe59d, 0x7028, 0xe59d\n"
        ".hword 0x8201, 0xe080, 0x1030, 0xe59d\n"
        ".hword 0x0034, 0xe59d, 0x0a48, 0xeeb0\n"
        ".hword 0x0a48, 0xeef0, 0x9201, 0xe080\n"
        ".hword 0x00c0, 0xe59d, 0xa0c8, 0xe59d\n"
        ".hword 0x0000, 0xe352, 0x0281, 0xe080\n"
        ".hword 0x01b0, 0xe58d, 0x4000, 0xe593\n"
        ".hword 0x3003, 0xe5d3, 0x01a0, 0xe59d\n"
        ".hword 0x5070, 0xe28d, 0x1a02, 0xec9c\n"
        ".hword 0xcf34, 0xe6bf, 0xc0ff, 0xe3cc\n"
        ".hword 0x2a0a, 0xee21, 0x2a8a, 0xee61\n"
        ".hword 0x300c, 0xe183, 0x30b8, 0xe58d\n"
        ".hword 0x0002, 0x0a00, 0x1a02, 0xec92\n"
        ".hword 0x0a42, 0xee01, 0x0ae2, 0xee41\n"
        ".hword 0x3a48, 0xeeb0, 0x1058, 0xe28d\n"
        ".hword 0x1a42, 0xee70, 0x1aa2, 0xee30\n"
        ".hword 0x0ae2, 0xee70, 0x0a02, 0xee30\n"
        ".hword 0x1a10, 0xedcd, 0x1a11, 0xed8d\n"
        ".hword 0x3a12, 0xed8d, 0x1a13, 0xedcd\n"
        ".hword 0x1a48, 0xeef0, 0x0a14, 0xedcd\n"
        ".hword 0x3a15, 0xed8d, 0x1a18, 0xedcd\n"
        ".hword 0x0a02, 0xec81, 0x0a48, 0xeef0\n"
        ".hword 0x0a19, 0xed8d, 0x1a1a, 0xed8d\n"
        ".hword 0x1f6e, 0xe28d, 0x0a1b, 0xedcd\n"
        ".hword 0x0a00, 0xed90, 0x0f6d, 0xe28d\n"
        ".hword 0x0a2a, 0xee20, 0xda04, 0xeb02\n"
        ".hword 0x1a6e, 0xeddd, 0x2a6d, 0xed9d\n"
        ".hword 0x3f47, 0xe28d, 0x2a61, 0xee79\n"
        ".hword 0x0a61, 0xeef0, 0x2f46, 0xe28d\n"
        ".hword 0x1005, 0xe1a0, 0x0f56, 0xe28d\n"
        ".hword 0x0a88, 0xee22, 0x0a88, 0xee42\n"
        ".hword 0x1a89, 0xee42, 0x1a08, 0xee20\n"
        ".hword 0x0a28, 0xee20, 0x0a46, 0xedcd\n"
        ".hword 0x8a49, 0xed8d, 0x2a41, 0xeef0\n"
        ".hword 0x4a40, 0xeeb0, 0x3a40, 0xeef0\n"
        ".hword 0x1a28, 0xee02, 0x3a40, 0xeeb0\n"
        ".hword 0x0a08, 0xee02, 0x2a68, 0xee42\n"
        ".hword 0x4a48, 0xee02, 0x3a48, 0xee42\n"
        ".hword 0x3a08, 0xee02, 0x1a4a, 0xed8d\n"
        ".hword 0x0a4b, 0xedcd, 0x4a4c, 0xed8d\n"
        ".hword 0x8a4d, 0xed8d, 0x3a4e, 0xedcd\n"
        ".hword 0x0a4f, 0xed8d, 0x1a50, 0xedcd\n"
        ".hword 0x8a51, 0xed8d, 0x8a52, 0xed8d\n"
        ".hword 0x8a53, 0xed8d, 0x8a54, 0xed8d\n"
        ".hword 0x9a55, 0xed8d, 0x2a02, 0xecc3\n"
        ".hword 0x00f3, 0xeb03, 0x1f56, 0xe28d\n"
        ".hword 0x50d8, 0xe28d, 0x6040, 0xe28d\n"
        ".hword 0xb004, 0xe3a0, 0x4000, 0xe3a0\n"
        ".hword 0x1008, 0xe58d, 0x1008, 0xe59d\n"
        ".hword 0x2006, 0xe1a0, 0x0005, 0xe1a0\n"
        ".hword 0x81c0, 0xeb01, 0x4001, 0xe284\n"
        ".hword 0x000b, 0xe154, 0x5010, 0xe285\n"
        ".hword 0x600c, 0xe286, 0xfff6, 0x3aff\n"
        ".hword 0x81e8, 0xeb01, 0x0a00, 0xedd7\n"
        ".hword 0x0a36, 0xed9d, 0x0a20, 0xee30\n"
        ".hword 0x0a00, 0xed88, 0x0a01, 0xed97\n"
        ".hword 0x0a37, 0xeddd, 0x0a80, 0xee30\n"
        ".hword 0x0a01, 0xed88, 0x0a02, 0xedd7\n"
        ".hword 0x0a38, 0xed9d, 0x0a20, 0xee30\n"
        ".hword 0x0a02, 0xed88, 0x00b8, 0xe59d\n"
        ".hword 0x0000, 0xe589, 0x01b0, 0xe59d\n"
        ".hword 0x1a02, 0xedda, 0x1a00, 0xedc0\n"
        ".hword 0x01b0, 0xe59d, 0x2a01, 0xed9a\n"
        ".hword 0x2a01, 0xed80, 0x0000, 0xe599\n"
        ".hword 0x0a03, 0xec98, 0xe4cf, 0xeb02\n"
        ".hword 0x0a00, 0xedd7, 0x0a3a, 0xed9d\n"
        ".hword 0x21b0, 0xe59d, 0x100c, 0xe288\n"
        ".hword 0x0a20, 0xee30, 0x0a03, 0xed88\n"
        ".hword 0x0a01, 0xedd7, 0x0a3b, 0xed9d\n"
        ".hword 0x0a20, 0xee30, 0x0a04, 0xed88\n"
        ".hword 0x0a02, 0xedd7, 0x0a3c, 0xed9d\n"
        ".hword 0x0a20, 0xee30, 0x0a05, 0xed88\n"
        ".hword 0x30b8, 0xe59d, 0x3004, 0xe589\n"
        ".hword 0x1a02, 0xedda, 0x1a02, 0xedc2\n"
        ".hword 0x2a03, 0xed9a, 0x2a03, 0xed82\n"
        ".hword 0x0004, 0xe599, 0x0a03, 0xec91\n"
        ".hword 0xe4b8, 0xeb02, 0x0a00, 0xedd7\n"
        ".hword 0x0a3e, 0xed9d, 0x21b0, 0xe59d\n"
        ".hword 0x1018, 0xe288, 0x0a20, 0xee30\n"
        ".hword 0x0a06, 0xed88, 0x0a01, 0xedd7\n"
        ".hword 0x0a3f, 0xed9d, 0x0a20, 0xee30\n"
        ".hword 0x0a07, 0xed88, 0x0a02, 0xedd7\n"
        ".hword 0x0a40, 0xed9d, 0x0a20, 0xee30\n"
        ".hword 0x0a08, 0xed88, 0x30b8, 0xe59d\n"
        ".hword 0x3008, 0xe589, 0x1a00, 0xedda\n"
        ".hword 0x1a04, 0xedc2, 0x2a03, 0xed9a\n"
        ".hword 0x2a05, 0xed82, 0x0006, 0xea00\n"
        ".hword 0xea00, 0x0044, 0x8081, 0x3b80\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x3f80\n"
        ".hword 0x0000, 0x3f00, 0x0000, 0xbf80\n"
        ".hword 0xf983, 0x4222, 0x0a03, 0xec91\n"
        ".hword 0x0008, 0xe599, 0xe499, 0xeb02\n"
        ".hword 0x0a00, 0xedd7, 0x0a42, 0xed9d\n"
        ".hword 0x21b0, 0xe59d, 0x1024, 0xe288\n"
        ".hword 0x0a20, 0xee30, 0x0a09, 0xed88\n"
        ".hword 0x0a01, 0xedd7, 0x0a43, 0xed9d\n"
        ".hword 0x0a20, 0xee30, 0x0a0a, 0xed88\n"
        ".hword 0x0a02, 0xedd7, 0x0a44, 0xed9d\n"
        ".hword 0x0a20, 0xee30, 0x0a0b, 0xed88\n"
        ".hword 0x30b8, 0xe59d, 0x300c, 0xe589\n"
        ".hword 0x1a00, 0xedda, 0x1a06, 0xedc2\n"
        ".hword 0x2a01, 0xed9a, 0x2a07, 0xed82\n"
        ".hword 0x000c, 0xe599, 0x0a03, 0xec91\n"
        ".hword 0xe482, 0xeb02, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x9260, 0xeb01\n"
        ".hword 0x0030, 0xe59d, 0x102c, 0xe59d\n"
        ".hword 0x2028, 0xe59d, 0x0001, 0xe280\n"
        ".hword 0x0030, 0xe58d, 0x2001, 0xe082\n"
        ".hword 0x1000, 0xe1a0, 0x0024, 0xe59d\n"
        ".hword 0x2028, 0xe58d, 0x2f66, 0xe28d\n"
        ".hword 0x0000, 0xe151, 0x0003, 0xe892\n"
        ".hword 0x0001, 0xe080, 0x0198, 0xe58d\n"
        ".hword 0x00d4, 0xe59d, 0x10d0, 0xe59d\n"
        ".hword 0x0001, 0xe080, 0x00d0, 0xe58d\n"
        ".hword 0x01a4, 0xe59d, 0x11a0, 0xe59d\n"
        ".hword 0x0001, 0xe080, 0x01a0, 0xe58d\n"
        ".hword 0x0cd8, 0xe1cd, 0x0001, 0xe080\n"
        ".hword 0x00c8, 0xe58d, 0xff0d, 0xbaff\n"
        ".hword 0x4100, 0xe51f, 0x0000, 0xe594\n"
        ".hword 0x2a90, 0xeb03, 0x0000, 0xe594\n"
        ".hword 0xf000, 0xe320, 0x2ab7, 0xeb03\n"
        ".hword 0xdf71, 0xe28d, 0x8b06, 0xecbd\n"
        ".hword 0x8ff0, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x003053c4, 1500)
extern "C" __attribute__((naked)) void engine_func_003053c4() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff3, 0xe92d, 0xa001, 0xe1a0\n"
        ".hword 0x1404, 0xe59f, 0xb410, 0xe59f\n"
        ".hword 0x8b08, 0xed2d, 0xd004, 0xe24d\n"
        ".hword 0xc00b, 0xe1a0, 0xec01, 0xe28c\n"
        ".hword 0x0024, 0xe59d, 0xaafb, 0xed9f\n"
        ".hword 0x0010, 0xe590, 0x90fa, 0xe1d0\n"
        ".hword 0x2000, 0xe590, 0x80f8, 0xe1d0\n"
        ".hword 0x3991, 0xe081, 0x4038, 0xe592\n"
        ".hword 0x60a1, 0xe1a0, 0x1058, 0xe590\n"
        ".hword 0x6a10, 0xee00, 0x1020, 0xe381\n"
        ".hword 0x1058, 0xe580, 0x4000, 0xe58d\n"
        ".hword 0x0000, 0xe59a, 0x0a40, 0xeef8\n"
        ".hword 0x0aed, 0xed9f, 0x1400, 0xe1a0\n"
        ".hword 0x3800, 0xe1a0, 0x2c21, 0xe1a0\n"
        ".hword 0x1c20, 0xe1a0, 0x1a90, 0xee01\n"
        ".hword 0x2a10, 0xee02, 0x00ff, 0xe200\n"
        ".hword 0x3c23, 0xe1a0, 0x0a10, 0xee01\n"
        ".hword 0x3a90, 0xee02, 0x3a61, 0xeeb8\n"
        ".hword 0x2a42, 0xeeb8, 0xba20, 0xee8a\n"
        ".hword 0x0ae0, 0xeddf, 0x1a41, 0xeeb8\n"
        ".hword 0x1a62, 0xeef8, 0x0f42, 0xe28b\n"
        ".hword 0x7a20, 0xee63, 0xaa20, 0xee62\n"
        ".hword 0x6a20, 0xee21, 0x5aa0, 0xee61\n"
        ".hword 0x7a40, 0xedcb, 0xaa41, 0xedcb\n"
        ".hword 0x5a02, 0xecc0, 0x0004, 0xe59a\n"
        ".hword 0x1400, 0xe1a0, 0x3800, 0xe1a0\n"
        ".hword 0x2c21, 0xe1a0, 0x1c20, 0xe1a0\n"
        ".hword 0x1a10, 0xee01, 0x00ff, 0xe200\n"
        ".hword 0x2a90, 0xee01, 0x0a90, 0xee02\n"
        ".hword 0x3c23, 0xe1a0, 0x3a10, 0xee02\n"
        ".hword 0x3a41, 0xeef8, 0x0f41, 0xe28c\n"
        ".hword 0x3a61, 0xeeb8, 0x1a62, 0xeeb8\n"
        ".hword 0x1a42, 0xeef8, 0x8aa0, 0xee63\n"
        ".hword 0x2a20, 0xee23, 0x3a20, 0xee21\n"
        ".hword 0x2aa0, 0xee61, 0x8a40, 0xedcc\n"
        ".hword 0x2a03, 0xec80, 0x0008, 0xe59a\n"
        ".hword 0x1400, 0xe1a0, 0x3800, 0xe1a0\n"
        ".hword 0x2c21, 0xe1a0, 0x1c20, 0xe1a0\n"
        ".hword 0x1a10, 0xee01, 0x2a90, 0xee01\n"
        ".hword 0x00ff, 0xe200, 0x3c23, 0xe1a0\n"
        ".hword 0x0a10, 0xee04, 0x3a90, 0xee03\n"
        ".hword 0x5a41, 0xeeb8, 0x4a61, 0xeef8\n"
        ".hword 0x0008, 0xe28e, 0x0000, 0xe356\n"
        ".hword 0x1a44, 0xeeb8, 0x1a63, 0xeef8\n"
        ".hword 0x7000, 0xe3a0, 0x9a20, 0xee65\n"
        ".hword 0x9aa0, 0xee24, 0x7a20, 0xee21\n"
        ".hword 0x6aa0, 0xee61, 0x9a00, 0xedce\n"
        ".hword 0x9a01, 0xed8e, 0x6a02, 0xecc0\n"
        ".hword 0x000c, 0xe59a, 0x1400, 0xe1a0\n"
        ".hword 0x3800, 0xe1a0, 0x2c21, 0xe1a0\n"
        ".hword 0x1c20, 0xe1a0, 0x00ff, 0xe200\n"
        ".hword 0x1a10, 0xee04, 0x0a90, 0xee03\n"
        ".hword 0x3c23, 0xe1a0, 0x3a90, 0xee01\n"
        ".hword 0x2a10, 0xee01, 0x0004, 0xe28e\n"
        ".hword 0x4a44, 0xeeb8, 0x3a63, 0xeef8\n"
        ".hword 0x1a61, 0xeef8, 0x1a41, 0xeeb8\n"
        ".hword 0x8a20, 0xee24, 0x3aa0, 0xee63\n"
        ".hword 0x4a96, 0x8d9f, 0x1aa0, 0xee61\n"
        ".hword 0x1a20, 0xee21, 0x8a00, 0xed8e\n"
        ".hword 0x3a03, 0xedce, 0x1a02, 0xec80\n"
        ".hword 0x00b9, 0x9a00, 0x5a6a, 0xeeb0\n"
        ".hword 0x7a44, 0xedcb, 0x1f45, 0xe28b\n"
        ".hword 0x4a49, 0xeef0, 0x5a03, 0xec81\n"
        ".hword 0x5a69, 0xeeb0, 0x3f42, 0xe28b\n"
        ".hword 0x0a40, 0xee7a, 0x000b, 0xe1a0\n"
        ".hword 0x1c01, 0xe280, 0x5a40, 0xed8b\n"
        ".hword 0x4a41, 0xedcb, 0x4a00, 0xee65\n"
        ".hword 0x7001, 0xe287, 0x0007, 0xe156\n"
        ".hword 0x2004, 0xe1a0, 0x4a40, 0xedcb\n"
        ".hword 0x6a02, 0xecc3, 0x3e11, 0xe280\n"
        ".hword 0x4a41, 0xeddb, 0x4a80, 0xee64\n"
        ".hword 0x4a41, 0xedcb, 0x4a80, 0xee66\n"
        ".hword 0x4a42, 0xedcb, 0x4a00, 0xee67\n"
        ".hword 0x4a43, 0xedcb, 0x4a44, 0xedd0\n"
        ".hword 0x4aa0, 0xee64, 0x4a44, 0xedc0\n"
        ".hword 0x4a45, 0xedd0, 0x4aa0, 0xee64\n"
        ".hword 0x4a45, 0xedc0, 0x4a46, 0xedd0\n"
        ".hword 0x4aa0, 0xee64, 0x4a46, 0xedc0\n"
        ".hword 0x4a47, 0xedd0, 0x4aa0, 0xee64\n"
        ".hword 0x4a47, 0xedc0, 0x5a44, 0xed90\n"
        ".hword 0x4a40, 0xedd0, 0x4a85, 0xee74\n"
        ".hword 0x4a40, 0xedc0, 0x4a41, 0xedd0\n"
        ".hword 0x5a01, 0xed93, 0x4a85, 0xee74\n"
        ".hword 0x4a41, 0xedc0, 0x4a42, 0xedd0\n"
        ".hword 0x5a02, 0xed93, 0x4a85, 0xee74\n"
        ".hword 0x4a42, 0xedc0, 0x5a03, 0xed93\n"
        ".hword 0x4a43, 0xedd0, 0x3001, 0xe1a0\n"
        ".hword 0x4a85, 0xee74, 0x4a43, 0xedc0\n"
        ".hword 0x4a00, 0xedd1, 0x4a84, 0xee64\n"
        ".hword 0x4ae4, 0xeefc, 0x1a90, 0xee14\n"
        ".hword 0x4a01, 0xedd3, 0x4a84, 0xee64\n"
        ".hword 0x1c01, 0xe1a0, 0x4ae4, 0xeefc\n"
        ".hword 0xca90, 0xee14, 0x4a02, 0xedd3\n"
        ".hword 0xe0ff, 0xe20c, 0x4a84, 0xee64\n"
        ".hword 0x4ae4, 0xeefc, 0xca90, 0xee14\n"
        ".hword 0x4a03, 0xedd3, 0xc0ff, 0xe20c\n"
        ".hword 0x4a84, 0xee64, 0x4ae4, 0xeefc\n"
        ".hword 0x3a90, 0xee14, 0x30ff, 0xe203\n"
        ".hword 0x180e, 0xe181, 0x140c, 0xe181\n"
        ".hword 0x3001, 0xe183, 0x1f33, 0xe6bf\n"
        ".hword 0xc821, 0xe1a0, 0x1f33, 0xe6bf\n"
        ".hword 0xe421, 0xe1a0, 0x1f33, 0xe6bf\n"
        ".hword 0x3f33, 0xe6bf, 0x5c21, 0xe1a0\n"
        ".hword 0x5004, 0xe5c4, 0xc005, 0xe5c4\n"
        ".hword 0xe006, 0xe5c4, 0x3007, 0xe5c4\n"
        ".hword 0x8a44, 0xedc0, 0x1f45, 0xe280\n"
        ".hword 0x3f41, 0xe280, 0x2a03, 0xec81\n"
        ".hword 0xcc01, 0xe280, 0x8a40, 0xed80\n"
        ".hword 0x3a43, 0xedc0, 0x1e11, 0xe280\n"
        ".hword 0x1a02, 0xec83, 0xe001, 0xe1a0\n"
        ".hword 0x4a40, 0xedd0, 0x300c, 0xe1a0\n"
        ".hword 0x4a80, 0xee64, 0x4a40, 0xedc0\n"
        ".hword 0x4a41, 0xedd0, 0x4a80, 0xee64\n"
        ".hword 0x4a41, 0xedc0, 0x4a42, 0xedd0\n"
        ".hword 0x4a80, 0xee64, 0x4a42, 0xedc0\n"
        ".hword 0x4a03, 0xeddc, 0x0c01, 0xe28b\n"
        ".hword 0x4a80, 0xee64, 0x0a0b, 0xee30\n"
        ".hword 0x4a03, 0xedcc, 0x4a00, 0xedd1\n"
        ".hword 0x4aa0, 0xee64, 0x4a00, 0xedc1\n"
        ".hword 0x4a01, 0xedd1, 0x4aa0, 0xee64\n"
        ".hword 0x4a01, 0xedc1, 0x4a02, 0xedd1\n"
        ".hword 0x4aa0, 0xee64, 0x4a02, 0xedc1\n"
        ".hword 0x4a03, 0xedd1, 0x0aa0, 0xee64\n"
        ".hword 0x0a03, 0xedc1, 0x0a00, 0xedd3\n"
        ".hword 0x4a00, 0xedde, 0x0aa4, 0xee70\n"
        ".hword 0x0a00, 0xedc3, 0x0a01, 0xedd3\n"
        ".hword 0x4a01, 0xedde, 0x0aa4, 0xee70\n"
        ".hword 0x0a01, 0xedc3, 0x0a02, 0xedd3\n"
        ".hword 0x4a02, 0xedde, 0x0aa4, 0xee70\n"
        ".hword 0x0a02, 0xedc3, 0x4a03, 0xedde\n"
        ".hword 0x0005, 0xea00, 0xaaab, 0xaaaa\n"
        ".hword 0x0000, 0x3f80, 0x0000, 0x0000\n"
        ".hword 0x8081, 0x3b80, 0xa81c, 0x004e\n"
        ".hword 0x0000, 0x437f, 0x0a03, 0xedd3\n"
        ".hword 0x0aa4, 0xee70, 0x0a03, 0xedc3\n"
        ".hword 0x0a00, 0xedd0, 0xba03, 0xedd0\n"
        ".hword 0x0004, 0xe280, 0x0a84, 0xee60\n"
        ".hword 0x4a02, 0xecd0, 0xba84, 0xee6b\n"
        ".hword 0x4a84, 0xee64, 0x5a04, 0xee25\n"
        ".hword 0x0ae0, 0xeefc, 0x4ae4, 0xeefc\n"
        ".hword 0x0a90, 0xee10, 0x0ac5, 0xeefc\n"
        ".hword 0x0c00, 0xe1a0, 0x1a90, 0xee14\n"
        ".hword 0x10ff, 0xe201, 0x3a90, 0xee10\n"
        ".hword 0x0aeb, 0xeefc, 0x0801, 0xe180\n"
        ".hword 0x30ff, 0xe203, 0x0403, 0xe180\n"
        ".hword 0xca90, 0xee10, 0xc0ff, 0xe20c\n"
        ".hword 0x000c, 0xe180, 0xcf30, 0xe6bf\n"
        ".hword 0x1f30, 0xe6bf, 0x3f30, 0xe6bf\n"
        ".hword 0xcc2c, 0xe1a0, 0x1821, 0xe1a0\n"
        ".hword 0xc000, 0xe5c2, 0x0f30, 0xe6bf\n"
        ".hword 0x3423, 0xe1a0, 0x1001, 0xe5c2\n"
        ".hword 0x3002, 0xe5c2, 0x0003, 0xe5c2\n"
        ".hword 0x000c, 0xe494, 0x0008, 0xe582\n"
        ".hword 0xff45, 0x8aff, 0x0001, 0xe358\n"
        ".hword 0x5001, 0xe3a0, 0x6109, 0x81a0\n"
        ".hword 0x0007, 0x9a00, 0x1000, 0xe59d\n"
        ".hword 0x2006, 0xe1a0, 0x0004, 0xe1a0\n"
        ".hword 0x01d0, 0xebff, 0x5001, 0xe285\n"
        ".hword 0x0005, 0xe158, 0x4109, 0xe084\n"
        ".hword 0xfff7, 0x8aff, 0x0024, 0xe59d\n"
        ".hword 0x0014, 0xe590, 0x1000, 0xe590\n"
        ".hword 0x6038, 0xe591, 0x1058, 0xe590\n"
        ".hword 0x1020, 0xe381, 0x1058, 0xe580\n"
        ".hword 0x0000, 0xe59a, 0x2f30, 0xe6bf\n"
        ".hword 0x3f30, 0xe6bf, 0xcf30, 0xe6bf\n"
        ".hword 0x1f30, 0xe6bf, 0x0822, 0xe1a0\n"
        ".hword 0x3c23, 0xe1a0, 0x3000, 0xe5c6\n"
        ".hword 0x242c, 0xe1a0, 0x0001, 0xe5c6\n"
        ".hword 0x2002, 0xe5c6, 0x1003, 0xe5c6\n"
        ".hword 0x1004, 0xe59a, 0x0003, 0xe3a0\n"
        ".hword 0xcf31, 0xe6bf, 0x2f31, 0xe6bf\n"
        ".hword 0xef31, 0xe6bf, 0xcc2c, 0xe1a0\n"
        ".hword 0x3f31, 0xe6bf, 0x2822, 0xe1a0\n"
        ".hword 0xc004, 0xe5c6, 0x142e, 0xe1a0\n"
        ".hword 0x2005, 0xe5c6, 0x1006, 0xe5c6\n"
        ".hword 0x1004, 0xe286, 0x3007, 0xe5c6\n"
        ".hword 0x3004, 0xe596, 0x2001, 0xe1a0\n"
        ".hword 0x0001, 0xe250, 0x3004, 0xe582\n"
        ".hword 0x2004, 0xe596, 0x2008, 0xe5a1\n"
        ".hword 0xfff8, 0x1aff, 0x0001, 0xe358\n"
        ".hword 0x4001, 0xe3a0, 0x5020, 0xe286\n"
        ".hword 0x0007, 0x9a00, 0x2020, 0xe3a0\n"
        ".hword 0x1006, 0xe1a0, 0x0005, 0xe1a0\n"
        ".hword 0x019c, 0xebff, 0x4001, 0xe284\n"
        ".hword 0x0004, 0xe158, 0x5020, 0xe285\n"
        ".hword 0xfff7, 0x8aff, 0xd004, 0xe28d\n"
        ".hword 0x8b08, 0xecbd, 0xd008, 0xe28d\n"
        ".hword 0x8ff0, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x002d6cd8, 1516)
extern "C" u32 __h18_lift_002d6cd8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_002d6cd8");
extern "C" u32 __h18_lift_002d6cd8(u32 a0, u32 a1, u32 a2, u32 a3) {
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
    r0 = _cfg_rd32((r0 + 0x100u));
    r5 = 0x0u;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, 0xbu, N, Z, C, V);
    if (!C) { switch (r0) { case 0u: goto L_002d6d24; case 1u: goto L_002d6d4c; case 2u: goto L_002d6e80; case 3u: goto L_002d6fec; case 4u: goto L_002d72a8; case 5u: goto L_002d705c; case 6u: goto L_002d705c; case 7u: goto L_002d7030; case 8u: goto L_002d718c; case 9u: goto L_002d7220; case 10u: goto L_002d7030; default: break; } }
    goto L_002d72bc;
L_002d6d24:;
    r0 = _cfg_rd32((r4 + 0x104u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (Z) { goto L_002d72bc; }
    r0 = (r4) + ((r0 << 2u));
    r1 = _cfg_rd32((r0 + 0xd8u));
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x104u));
    /* nop/hint */
    goto L_002d7028;
L_002d6d4c:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002d6da0; }
    r0 = __h18_call_00291140(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x15cu));
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (Z) { goto L_002d72bc; }
    r0 = __h18_call_00291154(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002d72bc; }
    r0 = __h18_call_00291140(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r4 + 0x15cu), r0);
    if (Z) { goto L_002d6e6c; }
    r0 = __h18_call_0026f460(r0, r1, r2, r3);
    r1 = 0x15u;
L_002d6d98:;
    r0 = __h18_call_0026f3f8(r0, r1, r2, r3);
    goto L_002d72bc;
L_002d6da0:;
    /* nop/hint */
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V); }
    if (!Z) { goto L_002d6db8; }
    _cfg_wr8((r4 + 0x123u), r0);
L_002d6db8:;
    /* nop/hint */
    r0 = __h18_call_00259a38(r0, r1, r2, r3);
    r12 = _cfg_rd32((r4 + 0x8u));
    r3 = r0;
    r2 = _cfg_rd8((r4 + 0x123u));
    r0 = r12;
    r1 = _cfg_rd16s((r12 + 0x34u));
    r0 = __h18_call_002bd4a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = _cfg_rd16((r0 + 0x34u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002d6df4; }
    r0 = (r0) + (0x38u);
    r1 = 0x14u;
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
L_002d6df4:;
    r0 = _cfg_rd32((r4 + 0x11cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d6e14; }
    r4 = (r4) + (0x100u);
    r0 = (~(0x0u));
    r1 = 0x1u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    goto L_002d72bc;
L_002d6e14:;
    lr = 0x120u;
    r0 = 0x0u;
    _cfg_wr16((lr + r4), r0);
    r1 = 0x7u;
    _cfg_wr32((r4 + 0x48u), r0);
    r2 = (~(0x0u));
    _cfg_wr32((r4 + 0x104u), r1);
    r3 = 0x2u;
    _cfg_wr32((r4 + 0x100u), r2);
    r12 = 0x5u;
    _cfg_wr32((r4 + 0x114u), r3);
    _cfg_wr32((r4 + 0x110u), r12);
    _cfg_wr8((r4 + 0x4cu), r0);
    _cfg_wr32((r4 + 0x5cu), r0);
    _cfg_wr8((r4 + 0x60u), r0);
    _cfg_wr32((r4 + 0x70u), r0);
    _cfg_wr8((r4 + 0x74u), r0);
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr8((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x34u), r0);
    _cfg_wr8((r4 + 0x38u), r0);
    goto L_002d7200;
L_002d6e6c:;
    /* nop/hint */
    r0 = __h18_call_0026f460(r0, r1, r2, r3);
    r1 = 0x14u;
    /* nop/hint */
    goto L_002d6d98;
L_002d6e80:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002d72bc; }
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002d6eb0; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002d72bc; }
    goto L_002d6f4c;
L_002d6eb0:;
    r2 = (r4) + (0x110u);
    r1 = 0x3u;
    r0 = 0x5u;
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x48u), r0);
    _cfg_wr8((r4 + 0x4cu), r0);
    _cfg_wr32((r4 + 0x5cu), r0);
    _cfg_wr8((r4 + 0x60u), r0);
    _cfg_wr32((r4 + 0x70u), r0);
    _cfg_wr8((r4 + 0x74u), r0);
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr8((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x34u), r0);
    _cfg_wr8((r4 + 0x38u), r0);
    r0 = _cfg_rd32((r4 + 0x4u));
    r1 = 0x0u;
    r0 = __h18_call_0026fa70(r0, r1, r2, r3);
    r2 = (~(0x0u));
    r1 = 0x0u;
    r0 = 0x10u;
    r0 = __h18_call_0028ab8c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029ea14(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0028a5d0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0024abd0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_00257bf0(r0, r1, r2, r3);
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x100u), r0);
    r5 = 0x2u;
    _cfg_wr32((r4 + 0x104u), r0);
    goto L_002d72bc;
L_002d6f4c:;
    r5 = (r4) + (0x100u);
    r6 = 0x0u;
    _cfg_wr16((r5 + 0x20u), r6);
    r0 = __h18_call_00259a38(r0, r1, r2, r3);
    r12 = _cfg_rd32((r4 + 0x8u));
    r3 = r0;
    r1 = _cfg_rd16s((r5 + 0x20u));
    r0 = r12;
    r2 = _cfg_rd8((r12 + 0x37u));
    r0 = __h18_call_002bd4a4(r0, r1, r2, r3);
    r0 = _cfg_rd16((r5 + 0x20u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { goto L_002d6f90; }
    r0 = _cfg_rd32((r4 + 0x8u));
    r1 = 0x14u;
    r0 = (r0) + (0x38u);
    r0 = __h18_call_002c3b44(r0, r1, r2, r3);
L_002d6f90:;
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r4 + 0xacu));
    r0 = __h18_call_0026f474(r0, r1, r2, r3);
    r0 = 0x2u;
    _cfg_wr32((r4 + 0x114u), r0);
    r1 = 0x5u;
    _cfg_wr32((r4 + 0x110u), r1);
    _cfg_wr32((r4 + 0x48u), r6);
    _cfg_wr8((r4 + 0x4cu), r6);
    _cfg_wr32((r4 + 0x5cu), r6);
    _cfg_wr8((r4 + 0x60u), r6);
    _cfg_wr32((r4 + 0x70u), r6);
    _cfg_wr8((r4 + 0x74u), r6);
    _cfg_wr32((r4 + 0x20u), r6);
    _cfg_wr8((r4 + 0x24u), r6);
    _cfg_wr32((r4 + 0x34u), r6);
    r0 = 0xc8u;
    _cfg_wr8((r4 + 0x38u), r6);
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002d7290;
L_002d6fec:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002d72bc; }
    r0 = 0x1u;
    r0 = __h18_call_00257bf0(r0, r1, r2, r3);
    r0 = 0x3u;
    _cfg_wr32((r4 + 0x110u), r0);
    r0 = __h18_call_0024abd0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0031124c(r0, r1, r2, r3);
    r0 = (~(0x0u));
    r5 = 0x2u;
L_002d7028:;
    _cfg_wr32((r4 + 0x100u), r0);
    goto L_002d72bc;
L_002d7030:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002d72bc; }
L_002d7044:;
    r0 = (~(0x0u));
    r1 = 0x8u;
    _cfg_wr32((r4 + 0x100u), r0);
    _cfg_wr32((r4 + 0x110u), r1);
    _cfg_wr32((r4 + 0x104u), r0);
    goto L_002d7200;
L_002d705c:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002d72bc; }
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002d708c; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002d72bc; }
    goto L_002d7150;
L_002d708c:;
    /* nop/hint */
    r0 = __h18_call_0026d810(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00259a38(r0, r1, r2, r3);
    r12 = _cfg_rd32((r4 + 0x8u));
    r5 = (r4) + (0x100u);
    r3 = r0;
    r1 = _cfg_rd16s((r5 + 0x20u));
    r2 = _cfg_rd8((r12 + 0x37u));
    r0 = r12;
    r0 = __h18_call_002bd4a4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = _cfg_rd32((r4 + 0x8u));
    r2 = _cfg_rd32((r4 + 0xacu));
    r0 = __h18_call_0026f474(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0xcu));
    r1 = _cfg_rd32((r4 + 0x8u));
    r0 = __h18_call_0026f174(r0, r1, r2, r3);
    r0 = 0x7u;
    _cfg_wr32((r4 + 0x104u), r0);
    r3 = (~(0x0u));
    r0 = (r4) + (0x110u);
    r2 = 0x2u;
    r1 = 0x5u;
    _cfg_wr32((r4 + 0x100u), r3);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r1 = 0x1u;
    r0 = _cfg_rd32((r4 + 0x4u));
    r0 = __h18_call_0026fa70(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr32((r4 + 0x48u), r0);
    _cfg_wr8((r4 + 0x4cu), r0);
    _cfg_wr32((r4 + 0x5cu), r0);
    _cfg_wr8((r4 + 0x60u), r0);
    _cfg_wr32((r4 + 0x70u), r0);
    _cfg_wr8((r4 + 0x74u), r0);
    _cfg_wr32((r4 + 0x20u), r0);
    _cfg_wr8((r4 + 0x24u), r0);
    _cfg_wr32((r4 + 0x34u), r0);
    _cfg_wr8((r4 + 0x38u), r0);
    r0 = 0xc8u;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = _cfg_rd16s((r5 + 0x20u));
    r1 = 0x0u;
    r0 = __h18_call_002954cc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002d7200;
L_002d7150:;
    r0 = (~(0x0u));
    _cfg_wr32((r4 + 0x100u), r0);
    _cfg_wr32((r4 + 0x104u), r0);
    r0 = 0x1u;
    r0 = __h18_call_00257bf0(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0024abd0(r0, r1, r2, r3);
    r0 = 0x1u;
    /* nop/hint */
    r0 = __h18_call_0031124c(r0, r1, r2, r3);
    r0 = 0x3u;
    r5 = 0x2u;
    _cfg_wr32((r4 + 0x110u), r0);
    goto L_002d72bc;
L_002d718c:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    r0 = 0x120u;
    r0 = _cfg_rd16((r0 + r4));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_002d7208; }
    r0 = _cfg_rd8((r4 + 0x123u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r1 = 0x64u; }
    if (!Z) { r1 = 0x0u; }
    r0 = 0x10u;
    _cfg_wr32((r4 + 0x148u), r1);
    if (Z) { r5 = 0x11u; }
    if (!Z) { r5 = 0x10u; }
    _cfg_wr32((r4 + 0x138u), r0);
L_002d71c8:;
    /* nop/hint */
    r0 = __h18_call_0026f460(r0, r1, r2, r3);
    r1 = r5;
    /* nop/hint */
    r0 = __h18_call_0026f3f8(r0, r1, r2, r3);
    r3 = 0x1u;
    r0 = (~(0x0u));
    _cfg_wr8((r4 + 0x12au), r3);
    _cfg_wr32((r4 + 0x100u), r0);
    _cfg_wr32((r4 + 0x104u), r0);
    r4 = (r4 + 0x104u);
    r4 = (r4) + (0xcu);
    r2 = 0x2u;
    r1 = 0x6u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
L_002d7200:;
    r5 = 0x2u;
    goto L_002d72bc;
L_002d7208:;
    r0 = 0x4u;
    r1 = 0xc8u;
    _cfg_wr32((r4 + 0x138u), r0);
    r5 = 0x12u;
    _cfg_wr32((r4 + 0x148u), r1);
    goto L_002d71c8;
L_002d7220:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_002d72bc; }
    r0 = __h18_call_00297674(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002d7250; }
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_002d72bc; }
    goto L_002d7290;
L_002d7250:;
    r0 = 0x0u;
    r3 = (r4) + (0x110u);
    _cfg_wr8((r4 + 0x141u), r0);
    r2 = 0x8u;
    r1 = 0x7u;
    _cfg_wr32((r4 + 0x98u), r0);
    { u32 _b = r3;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    _cfg_wr8((r4 + 0x9cu), r0);
    r0 = 0xbdu;
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_002954b8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_002d7200;
L_002d7290:;
    r4 = (r4) + (0x100u);
    r0 = (~(0x0u));
    r1 = 0x7u;
    r5 = 0x2u;
    { u32 _b = r4;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    goto L_002d72bc;
L_002d72a8:;
    r0 = _cfg_rd32((r4 + 0xa0u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_002d7044; }
L_002d72bc:;
    r0 = r5;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    sp += 16u;
    return r0;
    return r0;
};

// DECOMP_FUNC(0x00151470, 1580)
extern "C" u32 __h18_lift_00151470(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("engine_func_00151470");
extern "C" u32 __h18_lift_00151470(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[288];
    _cfg_zero_sp(sp_buf, 288u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 288));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r4 = 0x3u;
    r9 = 0x0u;
    sp -= 8u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    sp = (sp) - (0x14u);
    r0 = _cfg_rd32((r0 + 0x2cu));
    r7 = _cfg_rd32((r0 + 0x228u));
    r0 = (r1) & ~(0xffu);
    r8 = (r0) | (r9);
    r0 = __h18_call_002c31bc(r0, r1, r2, r3);
    r6 = r0;
    r0 = _cfg_rd32(r0);
    r2 = 0x4u;
    r1 = 0x44u;
    r3 = _cfg_rd32((r0 + 0x8u));
    r0 = r6;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r2 = 0x1u;
    if (Z) { r4 = r9; }
    if (Z) { goto L_0015184c; }
    r1 = 0x2u;
    _cfg_wr32((r0 + 0xcu), r1);
    r1 = 0x420c4cu;
    r5 = r0;
    r8 = static_cast<u32>(static_cast<s32>(static_cast<s8>(r8)));
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r6);
    _cfg_wr32(_b + 8u, r9);
    }
    r6 = 0x0u;
    _cfg_wr32((r0 + 0x10u), r9);
    r0 = (r0 + 0x10u);
    _cfg_wr32((r0 + 0x4u), r9);
    _cfg_wr32((r0 + 0x8u), r9);
    r1 = _cfg_rd32((r0 + 0xcu));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r0 + 0xcu), r1);
    r0 = 0x420fd4u;
    _cfg_wr32(r5, r0);
    _cfg_wr32((r5 + 0x20u), r9);
    _cfg_wr32((r5 + 0x24u), r9);
    _cfg_wr32((r5 + 0x28u), r9);
    r1 = _cfg_rd32((r5 + 0x2cu));
    r0 = 0x4212a4u;
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r5 + 0x2cu), r1);
    _cfg_wr32((r5 + 0x30u), r9);
    _cfg_wr32((r5 + 0x34u), r9);
    _cfg_wr32((r5 + 0x38u), r9);
    r1 = _cfg_rd32((r5 + 0x3cu));
    r1 = (r1) & (0xc0000000u);
    r1 = (r1) & ~(0xc0000000u);
    _cfg_wr32((r5 + 0x3cu), r1);
    _cfg_wr8((r5 + 0x40u), r9);
    _cfg_wr8((r5 + 0x41u), r9);
    _cfg_wr8((r5 + 0x42u), r2);
    _cfg_wr32(r5, r0);
    r0 = _cfg_rd32((r5 + 0x4u));
    r1 = (r4 << 2u);
    r9 = r1;
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x4u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r6 = (r6) | (0x80000000u); }
    r1 = (r6) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_0015161c; }
    r12 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (r5) + (0x10u);
    r2 = sp;
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r4);
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    _cfg_wr32(sp, r12);
    _cfg_wr32((sp + 0xcu), r0);
    if (Z) { goto L_001515ec; }
    r2 = (sp) + (0x8u);
    r0 = _cfg_rd32((r1 + 0x4u));
    s[3] = _cfg_rd32((sp + 0x4u));
    s[2] = r12;
    { u32 _b = r2;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32(r1);
    _cfg_wr32(sp, r0);
    r0 = (r1) + (0x8u);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    }
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[2]);
    _cfg_wr32(_b + 4u, s[3]);
    }
L_001515ec:;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_0015161c; }
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_0015161c:;
    r0 = (r6) & (0x80000000u); _cfg_logic_f(r0, N, Z);
    if (N) { goto L_00151848; }
    r0 = _cfg_rd32((r5 + 0x4u));
    r2 = 0x4u;
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015172c; }
L_00151644:;
    r3 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (r5) + (0x20u);
    r2 = sp;
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r4);
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    _cfg_wr32(sp, r3);
    _cfg_wr32((sp + 0xcu), r0);
    if (Z) { goto L_001516ac; }
    s[4] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((sp + 0x4u));
    s[2] = _cfg_rd32((sp + 0x8u));
    _cfg_wr32((sp + 0x4u), s[4]);
    s[4] = _cfg_rd32((r1 + 0x8u));
    s[3] = r0;
    _cfg_wr32((sp + 0x8u), s[4]);
    s[4] = _cfg_rd32((r1 + 0xcu));
    s[0] = r3;
    _cfg_wr32((sp + 0xcu), s[4]);
    s[4] = _cfg_rd32(r1);
    _cfg_wr32(sp, s[4]);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
L_001516ac:;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001516dc; }
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_001516dc:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    s[17] = 0x3f800000u;
    s[16] = 0x0u;
    r0 = 0x0u;
    if (!Z && (N == V)) { r2 = (r5) + (0x20u); }
    if (Z || (N != V)) { goto L_0015173c; }
L_001516f4:;
    s[0] = s[17];
L_001516f8:;
    r1 = _cfg_rd32((r2 + 0x8u));
    r0 = (r0) + (0x1u);
    r3 = (r1) + (0x4u);
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    _cfg_wr32((r2 + 0x8u), r3);
    if (!Z) { _cfg_wr32(r1, s[0]); }
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (N == V) { goto L_0015173c; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = s[16]; }
    r2 = (r5) + (0x20u);
    if (!Z) { goto L_001516f8; }
    goto L_001516f4;
L_0015172c:;
    r6 = (r6) | (0x80000000u);
    r1 = (r6) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (!N) { goto L_00151644; }
    goto L_00151848;
L_0015173c:;
    r0 = _cfg_rd32((r5 + 0x4u));
    r2 = 0x4u;
    r1 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r1 + 0x8u));
    r1 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r6 = (r6) | (0x80000000u); }
    r1 = (r6) & (0x80000000u); _cfg_logic_f(r1, N, Z);
    if (N) { goto L_00151848; }
    r3 = _cfg_rd32((r5 + 0x4u));
    _cfg_wr32((sp + 0x4u), r0);
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((sp + 0xcu));
    r1 = (r5) + (0x30u);
    r2 = sp;
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r4);
    r0 = (r0) & ~(0xc0000000u);
    (void)_cfg_sub_f(r1, r2, N, Z, C, V);
    _cfg_wr32(sp, r3);
    _cfg_wr32((sp + 0xcu), r0);
    if (Z) { goto L_001517cc; }
    r0 = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_rd32((sp + 0x4u));
    s[2] = _cfg_rd32((sp + 0x8u));
    s[3] = _cfg_rd32((sp + 0xcu));
    _cfg_wr32((sp + 0x4u), r0);
    r0 = _cfg_rd32((r1 + 0x8u));
    s[0] = r3;
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32((r1 + 0xcu));
    _cfg_wr32((sp + 0xcu), r0);
    r0 = _cfg_rd32(r1);
    _cfg_wr32(sp, r0);
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, s[0]);
    _cfg_wr32(_b + 4u, s[1]);
    _cfg_wr32(_b + 8u, s[2]);
    _cfg_wr32(_b + 12u, s[3]);
    }
L_001517cc:;
    r0 = _cfg_rd32((sp + 0x4u));
    _cfg_wr32((sp + 0x8u), r0);
    r0 = _cfg_rd32(sp);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = _cfg_rd32((sp + 0x4u)); }
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (Z) { goto L_001517fc; }
    r0 = _cfg_rd32(sp);
    r1 = _cfg_rd32((sp + 0x4u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_001517fc:;
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    r1 = 0x0u;
    if (!Z && (N == V)) { r2 = (r5) + (0x30u); }
    if (Z || (N != V)) { goto L_00151844; }
L_0015180c:;
    s[0] = s[17];
L_00151810:;
    r0 = _cfg_rd32((r2 + 0x8u));
    r1 = (r1) + (0x1u);
    r3 = (r0) + (0x4u);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    _cfg_wr32((r2 + 0x8u), r3);
    if (!Z) { _cfg_wr32(r0, s[0]); }
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (N == V) { goto L_00151844; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { s[0] = s[16]; }
    r2 = (r5) + (0x30u);
    if (!Z) { goto L_00151810; }
    goto L_0015180c;
L_00151844:;
    _cfg_wr8((r5 + 0x40u), r8);
L_00151848:;
    r4 = r5;
L_0015184c:;
    r1 = r7;
    r2 = _cfg_rd32(r4);
    r0 = r4;
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x14u));
    { u32 _a = (r4 + 0x18u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r8 = 0x0u;
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_00151944; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r0 << 1u); }
    if (Z) { r5 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_00151944; }
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0015195c; }
    r0 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_0015195c; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r5 << 2u);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r4) + (0x14u);
    r7 = 0x0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r6; }
    if (Z) { goto L_0015190c; }
L_001518e0:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_001518e0; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) - (r1);
    r7 = _cfg_asr32(r0, 2u);
L_0015190c:;
    r1 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00151928; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00151928:;
    r0 = (r6) + ((r7 << 2u));
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0x14u), r6);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0x1cu), r0);
L_00151944:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r8); }
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x18u), r0);
L_0015195c:;
    r2 = _cfg_rd32((r4 + 0x14u));
    { u32 _a = (r4 + 0x18u); r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r8 = 0x0u;
    r2 = (r0) - (r2);
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, _cfg_asr32(r2, 2u), N, Z, C, V);
    if (!Z && (N == V)) { goto L_00151a40; }
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r5 = (r0 << 1u); }
    if (Z) { r5 = 0x1u; }
    r0 = (r1) & ~(0xc0000000u);
    (void)_cfg_sub_f(r0, r5, N, Z, C, V);
    if (N == V) { goto L_00151a40; }
    r0 = _cfg_rd32((r4 + 0x10u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_00151a58; }
    r0 = (r1) & (0xc0000000u);
    (void)_cfg_sub_f(r0, 0x40000000u, N, Z, C, V);
    if (!Z) { goto L_00151a58; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r1 = (r5 << 2u);
    r2 = _cfg_rd32(r0);
    r3 = _cfg_rd32((r2 + 0x8u));
    r2 = 0x20u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r3)(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r4) + (0x14u);
    r7 = 0x0u;
    { u32 _b = r0;
    r0 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    if (!Z) { r1 = r6; }
    if (Z) { goto L_00151a08; }
L_001519dc:;
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { r12 = _cfg_rd32(r0); }
    r0 = (r0) + (0x4u);
    if (!Z) { _cfg_wr32(r1, r12); }
    (void)_cfg_sub_f(r0, r2, N, Z, C, V);
    r1 = (r1) + (0x4u);
    if (!Z) { goto L_001519dc; }
    r0 = _cfg_rd32((r4 + 0x18u));
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = (r0) - (r1);
    r7 = _cfg_asr32(r0, 2u);
L_00151a08:;
    r1 = _cfg_rd32((r4 + 0x14u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_00151a24; }
    r0 = _cfg_rd32((r4 + 0x10u));
    r2 = _cfg_rd32(r0);
    r2 = _cfg_rd32((r2 + 0xcu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
L_00151a24:;
    r0 = (r6) + ((r7 << 2u));
    _cfg_wr32((r4 + 0x18u), r0);
    _cfg_wr32((r4 + 0x14u), r6);
    r0 = _cfg_rd32((r4 + 0x1cu));
    r0 = (r0) & (0xc0000000u);
    r0 = (r0) | (r5);
    _cfg_wr32((r4 + 0x1cu), r0);
L_00151a40:;
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { _cfg_wr32(r0, r8); }
    r0 = _cfg_rd32((r4 + 0x18u));
    r0 = (r0) + (0x4u);
    _cfg_wr32((r4 + 0x18u), r0);
L_00151a58:;
    sp = (sp) + (0x14u);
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x0033e394, 1636)
extern "C" u32 __h18_lift_0033e394(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) __asm__("ui_func_0033e394");
extern "C" u32 __h18_lift_0033e394(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[384];
    _cfg_zero_sp(sp_buf, 384u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 352));
    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); _cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    __asm__ volatile("vmov %0, s5" : "=r"(s[5]));
    __asm__ volatile("vmov %0, s6" : "=r"(s[6]));
    __asm__ volatile("vmov %0, s7" : "=r"(s[7]));
    __asm__ volatile("vmov %0, s8" : "=r"(s[8]));
    __asm__ volatile("vmov %0, s9" : "=r"(s[9]));
    __asm__ volatile("vmov %0, s10" : "=r"(s[10]));
    __asm__ volatile("vmov %0, s11" : "=r"(s[11]));
    __asm__ volatile("vmov %0, s12" : "=r"(s[12]));
    __asm__ volatile("vmov %0, s13" : "=r"(s[13]));
    __asm__ volatile("vmov %0, s14" : "=r"(s[14]));
    __asm__ volatile("vmov %0, s15" : "=r"(s[15]));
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
    sp -= 32u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    sp = (sp) - (0xdcu);
    r4 = (sp) + (0x120u);
    r12 = _cfg_rd32((r7 + 0x10u));
    { u32 _b = r4;
    r0 = _cfg_rd32(_b + 0u);
    r5 = _cfg_rd32(_b + 4u);
    }
    (void)_cfg_sub_f(r12, 0x0u, N, Z, C, V);
    if (Z) { goto L_0033e9ec; }
    r4 = _cfg_rd32((r3 + 0x4u));
    r12 = _cfg_rd32(r3);
    r3 = _cfg_rd32((r3 + 0x8u));
    s[2] = r4;
    _cfg_wr32((sp + 0x94u), r4);
    _cfg_wr32((sp + 0x98u), r3);
    r3 = 0x433d98u;
    _cfg_wr32((sp + 0x90u), r12);
    r12 = 0x2u;
    r12 = (r12) + ((r1 << 2u));
    s[3] = _cfg_rd32(r3);
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[3]));
    _cfg_wr32((sp + 0x94u), s[2]);
    r3 = _cfg_rd32((r7 + 0x24u));
    r1 = (r3) + ((r1 << 2u));
    r12 = _cfg_rd16((r3 + r12));
    r1 = _cfg_rd16(r1);
    r4 = (r1) - (0x1u);
    r4 = (r4) + (r12);
    (void)_cfg_sub_f(r1, r4, N, Z, C, V);
    if (Z || (N != V)) { r12 = _cfg_rd32((r7 + 0x30u)); }
    r3 = r1;
    if (!Z && (N == V)) { goto L_0033e448; }
L_0033e414:;
    r8 = (r1) + ((r1 << 1u));
    r8 = _cfg_rd32((r12 + (r8 << 2u)));
    (void)_cfg_sub_f(r8, r2, N, Z, C, V);
    if (N != V) { goto L_0033e43c; }
    r4 = (r1) + ((r1 << 1u));
    r12 = _cfg_rd32((r12 + (r4 << 2u)));
    (void)_cfg_sub_f(r12, r2, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r3, r1, N, Z, C, V); }
    if (!Z) { r1 = (r1) - (0x1u); }
    goto L_0033e448;
L_0033e43c:;
    r1 = (r1) + (0x1u);
    (void)_cfg_sub_f(r4, r1, N, Z, C, V);
    if (N == V) { goto L_0033e414; }
L_0033e448:;
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r3 = 0x4u;
    r12 = 0x6u;
    r4 = 0x8u;
    if (Z) { goto L_0033e474; }
    (void)_cfg_sub_f(r5, 0x1u, N, Z, C, V);
    if (Z) { goto L_0033e4a4; }
    (void)_cfg_sub_f(r5, 0x2u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V); }
    if (!Z) { goto L_0033e4f4; }
    goto L_0033e4d4;
L_0033e474:;
    r1 = (r1) + ((r1 << 1u));
    r2 = _cfg_rd32((r7 + 0x30u));
    r5 = (r3) + ((r1 << 2u));
    r3 = (r12) + ((r1 << 2u));
    r1 = (r4) + ((r1 << 2u));
    r6 = _cfg_rd16((r2 + r5));
    r3 = _cfg_rd16((r2 + r3));
    r1 = _cfg_rd16((r2 + r1));
    r2 = (r6) - (0x1u);
    r1 = (r1) + (r3);
    r9 = (r1) + (r2);
    goto L_0033e4f4;
L_0033e4a4:;
    r1 = (r1) + ((r1 << 1u));
    r2 = _cfg_rd32((r7 + 0x30u));
    r5 = (r12) + ((r1 << 2u));
    r3 = (r3) + ((r1 << 2u));
    r12 = (r4) + ((r1 << 2u));
    r4 = _cfg_rd16((r2 + r5));
    r1 = _cfg_rd16((r2 + r3));
    r2 = _cfg_rd16((r2 + r12));
    r6 = (r4) + (r1);
    r1 = (r6) - (0x1u);
    r9 = (r2) + (r1);
    goto L_0033e4f4;
L_0033e4d4:;
    r2 = _cfg_rd32((r7 + 0x30u));
    r1 = (r1) + ((r1 << 1u));
    r3 = (r3) + ((r1 << 2u));
    r1 = (r12) + ((r1 << 2u));
    r6 = _cfg_rd16((r2 + r3));
    r1 = _cfg_rd16((r2 + r1));
    r2 = (r6) - (0x1u);
    r9 = (r1) + (r2);
L_0033e4f4:;
    r1 = (r0) & (0xff0000u);
    r2 = (r0) & (0xff00u);
    r3 = (r0 >> 24u);
    s[5] = r3;
    r1 = (r1 >> 16u);
    r2 = (r2 >> 8u);
    r0 = (r0) & (0xffu);
    s[6] = r1;
    s[4] = r2;
    s[3] = r0;
    s[7] = _cfg_u32(static_cast<float>(s[5]));
    s[2] = 0x3b808081u;
    _cfg_wr32((sp + 0x9cu), s[0]);
    s[5] = _cfg_u32(static_cast<float>(s[6]));
    s[4] = _cfg_u32(static_cast<float>(s[4]));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    _cfg_wr32((sp + 0xa0u), s[0]);
    _cfg_wr32((sp + 0xa4u), s[0]);
    s[0] = 0x0u;
    r0 = 0x47800000u;
    s[20] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[2]));
    _cfg_vcmp_f(s[1], s[0], N, Z, C, V);
    r3 = 0x0u;
    s[21] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[2]));
    s[22] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[2]));
    s[23] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[2]));
    r5 = 0x0u;
    r10 = r3;
    /* vmrs apsr_nzcv, fpscr */
    s[16] = s[0];
    s[1] = _cfg_u32(__builtin_fabsf(_cfg_f32(s[1])));
    if (!C) { r4 = 0x1u; }
    if (C) { r4 = 0x0u; }
    s[3] = 0x47800000u;
    s[2] = s[16];
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0033e59c; }
L_0033e58c:;
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[3]));
    r1 = s[1];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0033e58c; }
L_0033e59c:;
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N != V) { goto L_0033e5b8; }
L_0033e5a8:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    r1 = s[2];
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (N == V) { goto L_0033e5a8; }
L_0033e5b8:;
    s[3] = static_cast<u32>(_cfg_f32(s[0]));
    (void)_cfg_sub_f(r5, 0x0u, N, Z, C, V);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[1]));
    r1 = ((r0) & 0xFFFFu);
    r0 = s[3];
    s[3] = static_cast<u32>(_cfg_f32(s[2]));
    r0 = ((r0) & 0xFFFFu);
    r2 = s[3];
    s[3] = r1;
    r1 = (r1) & (0xffu);
    r2 = ((r2) & 0xFFFFu);
    r12 = (r2) & (0xffu);
    s[4] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r0;
    r0 = (r0) & (0xffu);
    s[5] = _cfg_u32(static_cast<float>(s[3]));
    s[3] = r2;
    r2 = 0x407fc0u;
    s[0] = _cfg_u32(_cfg_f32(s[0]) - _cfg_f32(s[4]));
    r1 = (r2) + ((r1 << 4u));
    r0 = (r2) + ((r0 << 4u));
    s[3] = _cfg_u32(static_cast<float>(s[3]));
    s[4] = _cfg_rd32(r1);
    s[6] = _cfg_rd32((r1 + 0x4u));
    s[1] = _cfg_u32(_cfg_f32(s[1]) - _cfg_f32(s[5]));
    r2 = (r2) + ((r12 << 4u));
    r1 = (r1) + (0x8u);
    s[7] = _cfg_rd32((r0 + 0x4u));
    s[5] = _cfg_rd32(r2);
    s[10] = _cfg_rd32((r2 + 0x4u));
    r2 = (r2) + (0x8u);
    s[2] = _cfg_u32(_cfg_f32(s[2]) - _cfg_f32(s[3]));
    s[3] = _cfg_rd32(r0);
    r0 = (r0) + (0x8u);
    { u32 _b = r1;
    s[8] = _cfg_rd32(_b + 0u);
    s[9] = _cfg_rd32(_b + 4u);
    }
    { u32 _b = r0;
    s[11] = _cfg_rd32(_b + 0u);
    s[12] = _cfg_rd32(_b + 4u);
    }
    r0 = 0x3f800000u;
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[0]) * _cfg_f32(s[8])));
    { u32 _b = r2;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[1]) * _cfg_f32(s[11])));
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[0]) * _cfg_f32(s[9])));
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[1]) * _cfg_f32(s[12])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[2]) * _cfg_f32(s[13])));
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[2]) * _cfg_f32(s[14])));
    if (!Z) { s[4] = _cfg_u32((-_cfg_f32(s[4]))); }
    (void)_cfg_sub_f(r4, 0x0u, N, Z, C, V);
    if (!Z) { s[3] = _cfg_u32((-_cfg_f32(s[3]))); }
    (void)_cfg_sub_f(r3, 0x0u, N, Z, C, V);
    if (!Z) { s[5] = _cfg_u32((-_cfg_f32(s[5]))); }
    s[2] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[10]));
    s[9] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[10]));
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[7]));
    s[11] = _cfg_u32((-_cfg_f32(s[3])));
    s[1] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[5]));
    s[0] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[5]));
    s[5] = _cfg_u32(_cfg_f32(s[5]) * _cfg_f32(s[7]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[7]));
    s[6] = _cfg_u32(_cfg_f32(s[6]) * _cfg_f32(s[7]));
    _cfg_wr32((sp + 0x40u), s[10]);
    s[8] = s[1];
    _cfg_wr32((sp + 0x50u), s[5]);
    _cfg_wr32((sp + 0x64u), s[4]);
    _cfg_wr32((sp + 0x68u), s[6]);
    s[8] = _cfg_u32(_cfg_f32(s[8]) + (_cfg_f32(s[2]) * _cfg_f32(s[3])));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[1]) * _cfg_f32(s[3])));
    s[1] = s[0];
    s[1] = _cfg_u32((-_cfg_f32(s[1])) + (_cfg_f32(s[9]) * _cfg_f32(s[3])));
    s[9] = _cfg_u32((-_cfg_f32(s[9])) + (_cfg_f32(s[0]) * _cfg_f32(s[3])));
    _cfg_wr32((sp + 0x44u), s[1]);
    _cfg_wr32((sp + 0x58u), s[9]);
    _cfg_wr32((sp + 0x48u), s[8]);
    _cfg_wr32((sp + 0x54u), s[2]);
    _cfg_wr32((sp + 0x60u), s[11]);
    _cfg_wr32((sp + 0x4cu), r10);
    _cfg_wr32((sp + 0x7cu), r0);
    r0 = 0x476638u;
    _cfg_wr32((sp + 0x5cu), r10);
    _cfg_wr32((sp + 0x6cu), r10);
    _cfg_wr32((sp + 0x70u), r10);
    _cfg_wr32((sp + 0x74u), r10);
    _cfg_wr32((sp + 0x78u), r10);
    r0 = _cfg_rd32(r0);
    s[18] = 0x3f800000u;
    _cfg_logic_f((r0) & (0x1u), N, Z);
    if (!Z) { goto L_0033e770; }
    r0 = 0x476638u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c00d5u)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0033e770; }
    r0 = 0x4efd9cu;
    _cfg_wr32(r0, s[18]);
    _cfg_wr32((r0 + 0x4u), s[16]);
    _cfg_wr32((r0 + 0x8u), s[16]);
    _cfg_wr32((r0 + 0xcu), s[16]);
    _cfg_wr32((r0 + 0x10u), s[16]);
    _cfg_wr32((r0 + 0x14u), s[18]);
    _cfg_wr32((r0 + 0x18u), s[16]);
    _cfg_wr32((r0 + 0x1cu), s[16]);
    _cfg_wr32((r0 + 0x20u), s[16]);
    _cfg_wr32((r0 + 0x24u), s[16]);
    _cfg_wr32((r0 + 0x28u), s[18]);
    _cfg_wr32((r0 + 0x2cu), s[16]);
    _cfg_wr32((r0 + 0x30u), s[16]);
    _cfg_wr32((r0 + 0x34u), s[16]);
    _cfg_wr32((r0 + 0x38u), s[16]);
    _cfg_wr32((r0 + 0x3cu), s[18]);
    r0 = 0x476638u;
    r0 = r0;
L_0033e770:;
    r1 = 0x4efd9cu;
    r0 = sp;
    r0 = __h18_call_002c0000(r0, r1, r2, r3);
    r1 = sp;
    r2 = (sp) + (0x90u);
    r0 = r1;
    r0 = __h18_call_002a37a4(r0, r1, r2, r3);
    r1 = sp;
    r2 = (sp) + (0x9cu);
    r0 = r1;
    r0 = __h18_call_0023e55c(r0, r1, r2, r3);
    r1 = sp;
    r2 = (sp) + (0x40u);
    r0 = r1;
    r0 = __h18_call_002b71f8(r0, r1, r2, r3);
    r0 = _cfg_rd32((r7 + 0x14u));
    r4 = 0x44ea00u;
    r1 = _cfg_rd32((r0 + 0x18u));
    r0 = _cfg_rd32(r4);
    r0 = __h18_call_002c1d3c(r0, r1, r2, r3);
    r1 = (r6) + ((r6 << 1u));
    r1 = (r1) + ((r6 << 3u));
    r11 = 0x54u;
    r5 = (r11) + ((r1 << 3u));
    r1 = _cfg_rd32(r4);
    r0 = _cfg_rd32((r7 + 0x2cu));
    r4 = (r1) + (0x1000u);
    r4 = (r4) + (0x2acu);
    r0 = _cfg_rd32((r0 + r5));
    r1 = _cfg_rd32(r4);
    r2 = (r4) + ((r1 << 2u));
    r1 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32((r2 + 0x8u), r0);
    r2 = _cfg_rd8((r4 + 0x18u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r1, r0, N, Z, C, V); }
    if (Z) { goto L_0033e810; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r10);
L_0033e810:;
    r0 = _cfg_rd32((r7 + 0x2cu));
    (void)_cfg_sub_f(r6, r9, N, Z, C, V);
    if (Z || (N != V)) { r10 = (sp) + (0xa8u); }
    r8 = _cfg_rd32((r0 + r5));
    if (!Z && (N == V)) { goto L_0033e9ec; }
L_0033e824:;
    r1 = (r6) + ((r6 << 1u));
    r0 = _cfg_rd32((r7 + 0x2cu));
    r4 = (r1) + ((r6 << 3u));
    r5 = (r11) + ((r4 << 3u));
    r0 = _cfg_rd32((r0 + r5));
    (void)_cfg_sub_f(r0, r8, N, Z, C, V);
    if (Z) { goto L_0033e888; }
    r1 = 0x44ea00u;
    r8 = _cfg_rd32(r1);
    r8 = (r8) + (0x1000u);
    r8 = (r8) + (0x2acu);
    r1 = _cfg_rd32(r8);
    r1 = (r8) + ((r1 << 2u));
    r2 = _cfg_rd32((r1 + 0x8u));
    _cfg_wr32((r1 + 0x8u), r0);
    r1 = _cfg_rd8((r8 + 0x18u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r2, r0, N, Z, C, V); }
    if (Z) { goto L_0033e880; }
    r1 = _cfg_rd32((r8 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    r0 = 0x0u;
    _cfg_wr8((r8 + 0x18u), r0);
L_0033e880:;
    r0 = _cfg_rd32((r7 + 0x2cu));
    r8 = _cfg_rd32((r0 + r5));
L_0033e888:;
    r0 = _cfg_rd32((r7 + 0x2cu));
    _cfg_wr32((sp + 0x8cu), s[18]);
    r2 = (sp) + (0x80u);
    r0 = (r0) + ((r4 << 3u));
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, s[20]);
    _cfg_wr32(_b + 4u, s[21]);
    _cfg_wr32(_b + 8u, s[22]);
    }
    r1 = (sp) + (0xa8u);
    s[0] = _cfg_rd32((r0 + 0x50u));
    r12 = 0x4u;
    r3 = 0x0u;
    s[0] = _cfg_u32(_cfg_f32(s[23]) * _cfg_f32(s[0]));
    r5 = r0;
    _cfg_wr32((sp + 0x8cu), s[0]);
L_0033e8b8:;
    s[2] = _cfg_rd32((r0 + 0x4u));
    s[16] = _cfg_rd32((sp + 0x34u));
    s[0] = _cfg_rd32((r0 + 0x8u));
    s[1] = _cfg_rd32(r0);
    s[17] = _cfg_rd32((sp + 0x38u));
    s[6] = _cfg_rd32((sp + 0x3cu));
    s[19] = _cfg_rd32((sp + 0x30u));
    s[3] = _cfg_rd32((sp + 0xcu));
    s[9] = _cfg_rd32(sp);
    s[4] = _cfg_rd32((sp + 0x1cu));
    s[12] = _cfg_rd32((sp + 0x10u));
    s[5] = _cfg_rd32((sp + 0x2cu));
    s[15] = _cfg_rd32((sp + 0x20u));
    goto L_0033e918;
L_0033e918:;
    r4 = (sp) + (0x4u);
    s[16] = _cfg_u32(_cfg_f32(s[16]) * _cfg_f32(s[2]));
    { u32 _b = r4;
    s[7] = _cfg_rd32(_b + 0u);
    s[8] = _cfg_rd32(_b + 4u);
    }
    r4 = (sp) + (0x14u);
    s[6] = _cfg_u32(_cfg_f32(s[6]) + (_cfg_f32(s[19]) * _cfg_f32(s[1])));
    { u32 _b = r4;
    s[10] = _cfg_rd32(_b + 0u);
    s[11] = _cfg_rd32(_b + 4u);
    }
    r4 = (sp) + (0x24u);
    s[7] = _cfg_u32(_cfg_f32(s[7]) * _cfg_f32(s[2]));
    { u32 _b = r4;
    s[13] = _cfg_rd32(_b + 0u);
    s[14] = _cfg_rd32(_b + 4u);
    }
    s[10] = _cfg_u32(_cfg_f32(s[10]) * _cfg_f32(s[2]));
    s[3] = _cfg_u32(_cfg_f32(s[3]) + (_cfg_f32(s[9]) * _cfg_f32(s[1])));
    s[16] = _cfg_u32(_cfg_f32(s[16]) + (_cfg_f32(s[17]) * _cfg_f32(s[0])));
    s[2] = _cfg_u32(_cfg_f32(s[13]) * _cfg_f32(s[2]));
    s[4] = _cfg_u32(_cfg_f32(s[4]) + (_cfg_f32(s[12]) * _cfg_f32(s[1])));
    s[5] = _cfg_u32(_cfg_f32(s[5]) + (_cfg_f32(s[15]) * _cfg_f32(s[1])));
    r2 = r1;
    r3 = (r3) + (0x1u);
    s[7] = _cfg_u32(_cfg_f32(s[7]) + (_cfg_f32(s[8]) * _cfg_f32(s[0])));
    (void)_cfg_sub_f(r3, r12, N, Z, C, V);
    s[10] = _cfg_u32(_cfg_f32(s[10]) + (_cfg_f32(s[11]) * _cfg_f32(s[0])));
    r1 = (r1) + (0xcu);
    s[1] = _cfg_u32(_cfg_f32(s[16]) + _cfg_f32(s[6]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[14]) * _cfg_f32(s[0])));
    r0 = (r0) + (0xcu);
    s[3] = _cfg_u32(_cfg_f32(s[7]) + _cfg_f32(s[3]));
    s[4] = _cfg_u32(_cfg_f32(s[10]) + _cfg_f32(s[4]));
    s[0] = _cfg_u32(_cfg_f32(s[18]) / _cfg_f32(s[1]));
    s[2] = _cfg_u32(_cfg_f32(s[2]) + _cfg_f32(s[5]));
    s[1] = _cfg_u32(_cfg_f32(s[3]) * _cfg_f32(s[0]));
    s[3] = _cfg_u32(_cfg_f32(s[4]) * _cfg_f32(s[0]));
    s[0] = _cfg_u32(_cfg_f32(s[2]) * _cfg_f32(s[0]));
    _cfg_wr32(r2, s[1]);
    _cfg_wr32((r2 + 0x4u), s[3]);
    _cfg_wr32((r2 + 0x8u), s[0]);
    if (!C) { goto L_0033e8b8; }
    r0 = __h18_call_002b03b0(r0, r1, r2, r3);
    r4 = 0x0u;
L_0033e9ac:;
    r0 = (r4) + ((r4 << 1u));
    r1 = (r5) + ((r4 << 2u));
    r0 = (r10) + ((r0 << 2u));
    s[4] = _cfg_rd32((r1 + 0x40u));
    s[2] = _cfg_rd32((r0 + 0x8u));
    s[3] = _cfg_rd32((r1 + 0x30u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x80u);
    r0 = __h18_call_00241e74(r0, r1, r2, r3);
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    if (N != V) { goto L_0033e9ac; }
    r0 = __h18_call_0025b988(r0, r1, r2, r3);
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r9, N, Z, C, V);
    if (Z || (N != V)) { goto L_0033e824; }
L_0033e9ec:;
    sp = (sp) + (0xdcu);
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
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x003b6150, 1652)
extern "C" __attribute__((naked)) void ui_func_003b6150() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff7, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x8b04, 0xed2d, 0xd038, 0xe24d\n"
        ".hword 0xca28, 0xebfb, 0x2a09, 0xe280\n"
        ".hword 0x1018, 0xe28d, 0x4018, 0xe3a0\n"
        ".hword 0x20f0, 0xe282, 0x3c91, 0xe280\n"
        ".hword 0x0030, 0xe58d, 0x00d1, 0xe0d2\n"
        ".hword 0xc000, 0xe3a0, 0x0000, 0xe350\n"
        ".hword 0x000f, 0xba00, 0x60d8, 0xe1d3\n"
        ".hword 0x0000, 0xe356, 0x0001, 0xba00\n"
        ".hword 0x0000, 0xe156, 0x000a, 0x0a00\n"
        ".hword 0x60d9, 0xe1d3, 0x0000, 0xe356\n"
        ".hword 0x0001, 0xba00, 0x0000, 0xe156\n"
        ".hword 0x0005, 0x0a00, 0x60da, 0xe1d3\n"
        ".hword 0x0000, 0xe356, 0x0001, 0xba00\n"
        ".hword 0x0000, 0xe156, 0x0000, 0x0a00\n"
        ".hword 0xc001, 0xe3a0, 0x4001, 0xe254\n"
        ".hword 0xc001, 0xe4c1, 0xffe8, 0x1aff\n"
        ".hword 0x0000, 0xe3a0, 0x8ae6, 0xed9f\n"
        ".hword 0x0034, 0xe58d, 0x64dc, 0xe1cd\n"
        ".hword 0x0000, 0xe350, 0x8000, 0xe3a0\n"
        ".hword 0x0008, 0x0a00, 0x0007, 0xe350\n"
        ".hword 0x001b, 0x0a00, 0x0002, 0xe350\n"
        ".hword 0x002a, 0x0a00, 0x0004, 0xe350\n"
        ".hword 0x0030, 0x0a00, 0x0006, 0xe350\n"
        ".hword 0x0035, 0x0a00, 0x003a, 0xea00\n"
        ".hword 0x0360, 0xe59f, 0x2000, 0xe3a0\n"
        ".hword 0x1001, 0xe3a0, 0x4000, 0xe590\n"
        ".hword 0x0006, 0xe3a0, 0x3f5c, 0xebfc\n"
        ".hword 0x4a01, 0xe284, 0x4fab, 0xe284\n"
        ".hword 0x1000, 0xe594, 0x2101, 0xe084\n"
        ".hword 0x1008, 0xe592, 0x0008, 0xe582\n"
        ".hword 0x2018, 0xe5d4, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x002a, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0x0000, 0xe3a0, 0x0018, 0xe5c4\n"
        ".hword 0x0025, 0xea00, 0x030c, 0xe59f\n"
        ".hword 0x2000, 0xe3a0, 0x1001, 0xe3a0\n"
        ".hword 0x4000, 0xe590, 0x0006, 0xe3a0\n"
        ".hword 0x3f47, 0xebfc, 0x4a01, 0xe284\n"
        ".hword 0x4fab, 0xe284, 0x1000, 0xe594\n"
        ".hword 0x2101, 0xe084, 0x1008, 0xe592\n"
        ".hword 0x0008, 0xe582, 0x2018, 0xe5d4\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0015, 0x0a00, 0xffe9, 0xeaff\n"
        ".hword 0x1064, 0xe3a0, 0x0028, 0xe3a0\n"
        ".hword 0x2504, 0xebfc, 0x1000, 0xe1a0\n"
        ".hword 0x02bc, 0xe59f, 0x2000, 0xe3a0\n"
        ".hword 0x0006, 0xe880, 0x000c, 0xea00\n"
        ".hword 0x1066, 0xe3a0, 0x0028, 0xe3a0\n"
        ".hword 0x24fc, 0xebfc, 0x12a0, 0xe59f\n"
        ".hword 0x2000, 0xe3a0, 0x0005, 0xe881\n"
        ".hword 0x0005, 0xea00, 0x105f, 0xe3a0\n"
        ".hword 0x0028, 0xe3a0, 0x24f5, 0xebfc\n"
        ".hword 0x1000, 0xe1a0, 0x0280, 0xe59f\n"
        ".hword 0x1000, 0xe580, 0x4000, 0xe3a0\n"
        ".hword 0x0018, 0xe28d, 0x0004, 0xe7d0\n"
        ".hword 0x0000, 0xe350, 0x0023, 0x0a00\n"
        ".hword 0x0030, 0xe59d, 0x0004, 0xe080\n"
        ".hword 0xaa09, 0xe280, 0x0fd0, 0xe1da\n"
        ".hword 0x9001, 0xe280, 0x0fc8, 0xe1a0\n"
        ".hword 0x0f20, 0xe088, 0x0140, 0xe1a0\n"
        ".hword 0x0180, 0xe060, 0x0100, 0xe080\n"
        ".hword 0xb100, 0xe085, 0x00ac, 0xe28b\n"
        ".hword 0x230b, 0xebfc, 0x6000, 0xe086\n"
        ".hword 0x00ac, 0xe28b, 0x2305, 0xebfc\n"
        ".hword 0x7000, 0xe087, 0x0089, 0xe085\n"
        ".hword 0x1009, 0xe085, 0x2b35, 0xe280\n"
        ".hword 0x0cd5, 0xe281, 0x3b35, 0xe281\n"
        ".hword 0x19fa, 0xe1d2, 0x03d0, 0xe1d0\n"
        ".hword 0x3fde, 0xe1d3, 0xc6f8, 0xe1d2\n"
        ".hword 0x0014, 0xe58d, 0x1010, 0xe58d\n"
        ".hword 0x300c, 0xe58d, 0x10c0, 0xe88d\n"
        ".hword 0x3008, 0xe1a0, 0x2fd0, 0xe1da\n"
        ".hword 0x1034, 0xe59d, 0x0005, 0xe1a0\n"
        ".hword 0x0107, 0xeb00, 0x8001, 0xe288\n"
        ".hword 0x4001, 0xe284, 0x0018, 0xe354\n"
        ".hword 0xffd4, 0xbaff, 0x0034, 0xe59d\n"
        ".hword 0x0000, 0xe350, 0x0005, 0x0a00\n"
        ".hword 0x0002, 0xe350, 0x0004, 0x1350\n"
        ".hword 0x0017, 0x0a00, 0x0007, 0xe350\n"
        ".hword 0x001a, 0x0a00, 0x002f, 0xea00\n"
        ".hword 0x01a0, 0xe59f, 0x2000, 0xe3a0\n"
        ".hword 0x1007, 0xe3a0, 0x4000, 0xe590\n"
        ".hword 0x0006, 0xe3a0, 0x3eec, 0xebfc\n"
        ".hword 0x4a01, 0xe284, 0x4fab, 0xe284\n"
        ".hword 0x1000, 0xe594, 0x2101, 0xe084\n"
        ".hword 0x1008, 0xe592, 0x0008, 0xe582\n"
        ".hword 0x2018, 0xe5d4, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x001f, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0x0000, 0xe3a0, 0x0018, 0xe5c4\n"
        ".hword 0x001a, 0xea00, 0xf000, 0xe320\n"
        ".hword 0x22b7, 0xebfc, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0015, 0xea00\n"
        ".hword 0x0138, 0xe59f, 0x2000, 0xe3a0\n"
        ".hword 0x1007, 0xe3a0, 0x4000, 0xe590\n"
        ".hword 0x0006, 0xe3a0, 0x3ed2, 0xebfc\n"
        ".hword 0x4a01, 0xe284, 0x4fab, 0xe284\n"
        ".hword 0x1000, 0xe594, 0x2101, 0xe084\n"
        ".hword 0x1008, 0xe592, 0x0008, 0xe582\n"
        ".hword 0x2018, 0xe5d4, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0003, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0x0000, 0xe3a0, 0x0018, 0xe5c4\n"
        ".hword 0x0a48, 0xeeb0, 0x249d, 0xebfc\n"
        ".hword 0x0034, 0xe59d, 0x0001, 0xe280\n"
        ".hword 0x0007, 0xe350, 0x0034, 0xe58d\n"
        ".hword 0xff4d, 0xdaff, 0x7050, 0xe59d\n"
        ".hword 0x804c, 0xe59d, 0x6000, 0xe3a0\n"
        ".hword 0x9a32, 0xed9f, 0x8a32, 0xeddf\n"
        ".hword 0x4006, 0xe1a0, 0x0018, 0xe28d\n"
        ".hword 0x0004, 0xe7d0, 0x0000, 0xe350\n"
        ".hword 0x00b4, 0x0a00, 0x0030, 0xe59d\n"
        ".hword 0x0004, 0xe080, 0x0a09, 0xe280\n"
        ".hword 0x0fd0, 0xe1d0, 0x9001, 0xe280\n"
        ".hword 0xc93d, 0xebfb, 0xb000, 0xe1a0\n"
        ".hword 0x0fc6, 0xe1a0, 0x0f20, 0xe086\n"
        ".hword 0x0140, 0xe1a0, 0x0180, 0xe060\n"
        ".hword 0x0100, 0xe080, 0xa100, 0xe085\n"
        ".hword 0x00ac, 0xe28a, 0x229a, 0xebfc\n"
        ".hword 0x8000, 0xe088, 0x00ac, 0xe28a\n"
        ".hword 0x2294, 0xebfc, 0x106c, 0xe59f\n"
        ".hword 0x7000, 0xe087, 0x0009, 0xe085\n"
        ".hword 0x1000, 0xe7d1, 0x0000, 0xe351\n"
        ".hword 0x0084, 0x0a00, 0x1068, 0xe286\n"
        ".hword 0x0028, 0xe3a0, 0x2463, 0xebfc\n"
        ".hword 0x1038, 0xe59f, 0xb000, 0xe1a0\n"
        ".hword 0x0003, 0xe3a0, 0xa000, 0xe591\n"
        ".hword 0xaa01, 0xe28a, 0xafc3, 0xe28a\n"
        ".hword 0x1000, 0xe59a, 0x1101, 0xe08a\n"
        ".hword 0x2008, 0xe591, 0x0008, 0xe581\n"
        ".hword 0x1018, 0xe5da, 0x0000, 0xe351\n"
        ".hword 0x0003, 0x0352, 0x000a, 0x0a00\n"
        ".hword 0x0005, 0xea00, 0x0000, 0x3f80\n"
        ".hword 0xea00, 0x0044, 0xdc38, 0x0044\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x3e00\n"
        ".hword 0xd4fe, 0x0000, 0x101c, 0xe59a\n"
        ".hword 0xff31, 0xe12f, 0x0000, 0xe3a0\n"
        ".hword 0x0018, 0xe5ca, 0x0001, 0xe3a0\n"
        ".hword 0x0000, 0xe58d, 0x000c, 0xe59b\n"
        ".hword 0x10fa, 0xe1db, 0xc0f8, 0xe1db\n"
        ".hword 0x30f2, 0xe1d0, 0x20f0, 0xe1d0\n"
        ".hword 0x1007, 0xe081, 0x0008, 0xe08c\n"
        ".hword 0x8f92, 0xebfb, 0x0054, 0xe51f\n"
        ".hword 0x2000, 0xe3a0, 0x1001, 0xe3a0\n"
        ".hword 0xa000, 0xe590, 0x0006, 0xe3a0\n"
        ".hword 0x3e6f, 0xebfc, 0xaa01, 0xe28a\n"
        ".hword 0xafab, 0xe28a, 0x1000, 0xe59a\n"
        ".hword 0x2101, 0xe08a, 0x1008, 0xe592\n"
        ".hword 0x0008, 0xe582, 0x2018, 0xe5da\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0003, 0x0a00, 0x101c, 0xe59a\n"
        ".hword 0xff31, 0xe12f, 0x0000, 0xe3a0\n"
        ".hword 0x0018, 0xe5ca, 0x0189, 0xe069\n"
        ".hword 0x0a49, 0xeeb0, 0x0100, 0xe080\n"
        ".hword 0x0100, 0xe085, 0x0b07, 0xe280\n"
        ".hword 0x0ff6, 0xe280, 0x0c33, 0xebfc\n"
        ".hword 0x00c0, 0xe51f, 0x2000, 0xe3a0\n"
        ".hword 0x1007, 0xe3a0, 0xa000, 0xe590\n"
        ".hword 0x0006, 0xe3a0, 0x3e54, 0xebfc\n"
        ".hword 0xaa01, 0xe28a, 0xafab, 0xe28a\n"
        ".hword 0x1000, 0xe59a, 0x2101, 0xe08a\n"
        ".hword 0x1008, 0xe592, 0x0008, 0xe582\n"
        ".hword 0x2018, 0xe5da, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0003, 0x0a00\n"
        ".hword 0x101c, 0xe59a, 0xff31, 0xe12f\n"
        ".hword 0x0000, 0xe3a0, 0x0018, 0xe5ca\n"
        ".hword 0x0110, 0xe51f, 0xa000, 0xe590\n"
        ".hword 0x0000, 0xe3a0, 0xaa01, 0xe28a\n"
        ".hword 0xafc3, 0xe28a, 0x1000, 0xe59a\n"
        ".hword 0x1101, 0xe08a, 0x2008, 0xe591\n"
        ".hword 0x0008, 0xe581, 0x1018, 0xe5da\n"
        ".hword 0x0000, 0xe351, 0x0000, 0x0352\n"
        ".hword 0x0003, 0x0a00, 0x101c, 0xe59a\n"
        ".hword 0xff31, 0xe12f, 0x0000, 0xe3a0\n"
        ".hword 0x0018, 0xe5ca, 0x0089, 0xe085\n"
        ".hword 0x0b35, 0xe280, 0x100c, 0xe3a0\n"
        ".hword 0x0cfc, 0xe1d0, 0x2000, 0xe260\n"
        ".hword 0x9082, 0xe081, 0x0000, 0xe359\n"
        ".hword 0x9000, 0xb3a0, 0x0008, 0xe350\n"
        ".hword 0x0003, 0xaa00, 0x0a10, 0xee00\n"
        ".hword 0x0ac0, 0xeeb8, 0x0a28, 0xee20\n"
        ".hword 0x2402, 0xebfc, 0x20fa, 0xe1db\n"
        ".hword 0x0009, 0xe087, 0x10ce, 0xe3a0\n"
        ".hword 0x0002, 0xe080, 0x00f0, 0xe1cd\n"
        ".hword 0x00f8, 0xe1db, 0x2063, 0xe3a0\n"
        ".hword 0x1028, 0xe3a0, 0x3008, 0xe080\n"
        ".hword 0x0002, 0xe3a0, 0x234b, 0xebfc\n"
        ".hword 0x0a48, 0xeeb0, 0xf000, 0xe320\n"
        ".hword 0x23f4, 0xebfc, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0x0016, 0xea00\n"
        ".hword 0x1089, 0xe085, 0x1b35, 0xe281\n"
        ".hword 0x19fa, 0xe1d1, 0x0000, 0xe351\n"
        ".hword 0x0004, 0xca00, 0x0cd5, 0xe280\n"
        ".hword 0x1048, 0xe5db, 0x03d0, 0xe1d0\n"
        ".hword 0x0001, 0xe150, 0x000c, 0xaa00\n"
        ".hword 0x1068, 0xe286, 0x0028, 0xe3a0\n"
        ".hword 0x23d4, 0xebfc, 0x10fa, 0xe1d0\n"
        ".hword 0x20ce, 0xe3a0, 0x1007, 0xe081\n"
        ".hword 0x0006, 0xe88d, 0x00f8, 0xe1d0\n"
        ".hword 0x2063, 0xe3a0, 0x1028, 0xe3a0\n"
        ".hword 0x3008, 0xe080, 0x0002, 0xe3a0\n"
        ".hword 0x232e, 0xebfc, 0x6001, 0xe286\n"
        ".hword 0x4001, 0xe284, 0x0018, 0xe354\n"
        ".hword 0xff43, 0xbaff, 0xd038, 0xe28d\n"
        ".hword 0x8b04, 0xecbd, 0xd00c, 0xe28d\n"
        ".hword 0x8ff0, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x00340ec8, 1712)
extern "C" __attribute__((naked)) void ui_func_00340ec8() {
    asm volatile(
        ".arm\n"
        ".hword 0x41f0, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x8b04, 0xed2d, 0xd068, 0xe24d\n"
        ".hword 0x0060, 0xe28d, 0x9ae5, 0xed9f\n"
        ".hword 0x9ae5, 0xeddf, 0x9a16, 0xed8d\n"
        ".hword 0x9a17, 0xed8d, 0x1058, 0xe28d\n"
        ".hword 0x9a02, 0xec80, 0x0008, 0xe594\n"
        ".hword 0xd0d0, 0xebfe, 0x0008, 0xe594\n"
        ".hword 0x2ae3, 0xed9f, 0x1374, 0xe59f\n"
        ".hword 0x3ae2, 0xeddf, 0x000c, 0xe590\n"
        ".hword 0x7384, 0xe59f, 0x3000, 0xe3a0\n"
        ".hword 0x2003, 0xe1a0, 0x0a06, 0xed90\n"
        ".hword 0x0a05, 0xedd0, 0x9a03, 0xed8d\n"
        ".hword 0x1ac0, 0xeeb8, 0x8ae0, 0xeeb8\n"
        ".hword 0x0ae0, 0xeef8, 0x8ac0, 0xeef8\n"
        ".hword 0x9a04, 0xed8d, 0x9a06, 0xed8d\n"
        ".hword 0x9a08, 0xed8d, 0x9a0a, 0xed8d\n"
        ".hword 0x9a0b, 0xed8d, 0x9a0e, 0xed8d\n"
        ".hword 0x2a41, 0xeef1, 0x0a10, 0xee18\n"
        ".hword 0x1aa0, 0xeec9, 0x9a0f, 0xed8d\n"
        ".hword 0x0001, 0xe150, 0x131c, 0xe59f\n"
        ".hword 0x0a90, 0xee18, 0x8ac4, 0xcd9f\n"
        ".hword 0x0ae1, 0xee60, 0x0ac5, 0xed9f\n"
        ".hword 0x0001, 0xe150, 0x0040, 0xe28d\n"
        ".hword 0x8ac1, 0xcddf, 0x1008, 0xe28d\n"
        ".hword 0x3aa2, 0xee89, 0x2a82, 0xee61\n"
        ".hword 0x2a02, 0xee23, 0x1a43, 0xee21\n"
        ".hword 0x2a02, 0xedcd, 0x0a05, 0xedcd\n"
        ".hword 0x2a07, 0xed8d, 0x1a09, 0xed8d\n"
        ".hword 0x0a0c, 0xed8d, 0x3a0d, 0xedcd\n"
        ".hword 0x9a02, 0xec80, 0x0000, 0xe597\n"
        ".hword 0x0967, 0xeb00, 0x5000, 0xe597\n"
        ".hword 0x2000, 0xe3a0, 0x1007, 0xe3a0\n"
        ".hword 0x0006, 0xe3a0, 0x13f4, 0xebfe\n"
        ".hword 0x5a01, 0xe285, 0x5fab, 0xe285\n"
        ".hword 0x6000, 0xe3a0, 0x1000, 0xe595\n"
        ".hword 0x2001, 0xe281, 0x3101, 0xe085\n"
        ".hword 0x1008, 0xe593, 0x3102, 0xe085\n"
        ".hword 0x2000, 0xe585, 0x0008, 0xe583\n"
        ".hword 0x2018, 0xe5d5, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe595, 0xff31, 0xe12f\n"
        ".hword 0x6018, 0xe5c5, 0x0a49, 0xeeb0\n"
        ".hword 0x5000, 0xe597, 0x0006, 0xe3a0\n"
        ".hword 0x1603, 0xebfd, 0x5a01, 0xe285\n"
        ".hword 0x5f9b, 0xe285, 0x1000, 0xe595\n"
        ".hword 0x2001, 0xe281, 0x3101, 0xe085\n"
        ".hword 0x1008, 0xe593, 0x3102, 0xe085\n"
        ".hword 0x2000, 0xe585, 0x0008, 0xe583\n"
        ".hword 0x2018, 0xe5d5, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe595, 0xff31, 0xe12f\n"
        ".hword 0x6018, 0xe5c5, 0x0004, 0xe594\n"
        ".hword 0x0a8c, 0xed9f, 0x0a8c, 0xeddf\n"
        ".hword 0x0010, 0xe590, 0x9a13, 0xed8d\n"
        ".hword 0x0a14, 0xed8d, 0x12f0, 0xe1d0\n"
        ".hword 0x1000, 0xe261, 0x1a10, 0xee00\n"
        ".hword 0x0ac0, 0xeeb8, 0x1a00, 0xee39\n"
        ".hword 0x1a12, 0xed8d, 0x12f2, 0xe1d0\n"
        ".hword 0x1000, 0xe261, 0x1a10, 0xee00\n"
        ".hword 0x0ac0, 0xeeb8, 0x1a00, 0xee79\n"
        ".hword 0x1a13, 0xedcd, 0x3008, 0xe594\n"
        ".hword 0x12b4, 0xe1d0, 0x22b6, 0xe1d0\n"
        ".hword 0xc01c, 0xe5d4, 0x000c, 0xe593\n"
        ".hword 0x0000, 0xe35c, 0x0014, 0xe280\n"
        ".hword 0x0028, 0xe890, 0x0001, 0xe043\n"
        ".hword 0x1002, 0xe045, 0x0a10, 0xee00\n"
        ".hword 0x1a10, 0xee02, 0x0ac0, 0xeeb8\n"
        ".hword 0x2ac2, 0xeeb8, 0x0a20, 0xee20\n"
        ".hword 0x0a20, 0xee62, 0x0007, 0x0a00\n"
        ".hword 0x01f8, 0xe1d4, 0x11fa, 0xe1d4\n"
        ".hword 0x0a10, 0xee02, 0x1a90, 0xee02\n"
        ".hword 0x3ac2, 0xeeb8, 0x2ae2, 0xeeb8\n"
        ".hword 0x0a43, 0xee30, 0x0ac2, 0xee70\n"
        ".hword 0x1000, 0xe3a0, 0x2ac0, 0xeebd\n"
        ".hword 0x0ae0, 0xeebd, 0x0ac2, 0xeef8\n"
        ".hword 0x0ac0, 0xeeb8, 0x0a20, 0xee71\n"
        ".hword 0x0a80, 0xee31, 0x0a12, 0xedcd\n"
        ".hword 0x0a13, 0xed8d, 0x0004, 0xe594\n"
        ".hword 0x76e7, 0xeb02, 0x8000, 0xe1a0\n"
        ".hword 0x5000, 0xe597, 0x1001, 0xe3a0\n"
        ".hword 0x0005, 0xe3a0, 0x138a, 0xebfe\n"
        ".hword 0x5a01, 0xe285, 0x5f93, 0xe285\n"
        ".hword 0x1000, 0xe595, 0x2001, 0xe281\n"
        ".hword 0x3101, 0xe085, 0x1008, 0xe593\n"
        ".hword 0x3102, 0xe085, 0x2000, 0xe585\n"
        ".hword 0x0008, 0xe583, 0x2018, 0xe5d5\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0002, 0x0a00, 0x101c, 0xe595\n"
        ".hword 0xff31, 0xe12f, 0x6018, 0xe5c5\n"
        ".hword 0x3001, 0xe3a0, 0x5000, 0xe597\n"
        ".hword 0x2003, 0xe1a0, 0x1003, 0xe1a0\n"
        ".hword 0x0003, 0xe1a0, 0xf100, 0xebfb\n"
        ".hword 0x5a01, 0xe285, 0x5fa3, 0xe285\n"
        ".hword 0x1000, 0xe595, 0x2001, 0xe281\n"
        ".hword 0x3101, 0xe085, 0x1008, 0xe593\n"
        ".hword 0x3102, 0xe085, 0x2000, 0xe585\n"
        ".hword 0x0008, 0xe583, 0x2018, 0xe5d5\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0002, 0x0a00, 0x101c, 0xe595\n"
        ".hword 0xff31, 0xe12f, 0x6018, 0xe5c5\n"
        ".hword 0x5000, 0xe597, 0x3001, 0xe3a0\n"
        ".hword 0x2003, 0xe1a0, 0x1003, 0xe3a0\n"
        ".hword 0x0006, 0xe3a0, 0x6000, 0xe58d\n"
        ".hword 0x6004, 0xe58d, 0x3cea, 0xebff\n"
        ".hword 0x5a01, 0xe285, 0x5fab, 0xe285\n"
        ".hword 0x1000, 0xe595, 0x2001, 0xe281\n"
        ".hword 0x3101, 0xe085, 0x1008, 0xe593\n"
        ".hword 0x3102, 0xe085, 0x2000, 0xe585\n"
        ".hword 0x0008, 0xe583, 0x2018, 0xe5d5\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0002, 0x0a00, 0x101c, 0xe595\n"
        ".hword 0xff31, 0xe12f, 0x6018, 0xe5c5\n"
        ".hword 0x0001, 0xe3a0, 0x0a69, 0xeeb0\n"
        ".hword 0x0000, 0xe58d, 0x0004, 0xe594\n"
        ".hword 0x3000, 0xe3e0, 0x2048, 0xe28d\n"
        ".hword 0x1008, 0xe1a0, 0xf3c5, 0xebfb\n"
        ".hword 0x0000, 0xe597, 0x4a01, 0xe280\n"
        ".hword 0x4fab, 0xe284, 0x000b, 0xea00\n"
        ".hword 0x0000, 0x0000, 0x0000, 0x3f80\n"
        ".hword 0xc000, 0x447f, 0xc000, 0x447f\n"
        ".hword 0x0000, 0x447e, 0x0000, 0x447e\n"
        ".hword 0x0000, 0xbf80, 0x0000, 0x4000\n"
        ".hword 0x0000, 0x8000, 0xea00, 0x0044\n"
        ".hword 0xd70a, 0xbc23, 0x0000, 0x3f00\n"
        ".hword 0x0000, 0xe594, 0x1100, 0xe084\n"
        ".hword 0x0001, 0xe240, 0x1008, 0xe591\n"
        ".hword 0x0000, 0xe584, 0x0100, 0xe084\n"
        ".hword 0x2018, 0xe5d4, 0x0008, 0xe590\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0002, 0x0a00, 0x101c, 0xe594\n"
        ".hword 0xff31, 0xe12f, 0x6018, 0xe5c4\n"
        ".hword 0x0000, 0xe597, 0x4a01, 0xe280\n"
        ".hword 0x4fa3, 0xe284, 0x0000, 0xe594\n"
        ".hword 0x1100, 0xe084, 0x0001, 0xe240\n"
        ".hword 0x1008, 0xe591, 0x0000, 0xe584\n"
        ".hword 0x0100, 0xe084, 0x2018, 0xe5d4\n"
        ".hword 0x0008, 0xe590, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0x6018, 0xe5c4, 0x2000, 0xe3a0\n"
        ".hword 0x4000, 0xe597, 0x3001, 0xe3a0\n"
        ".hword 0x1002, 0xe1a0, 0x0002, 0xe1a0\n"
        ".hword 0xf09b, 0xebfb, 0x4a01, 0xe284\n"
        ".hword 0x4fa3, 0xe284, 0x1000, 0xe594\n"
        ".hword 0x2001, 0xe281, 0x3101, 0xe084\n"
        ".hword 0x1008, 0xe593, 0x3102, 0xe084\n"
        ".hword 0x2000, 0xe584, 0x0008, 0xe583\n"
        ".hword 0x2018, 0xe5d4, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0x6018, 0xe5c4, 0x4000, 0xe597\n"
        ".hword 0x0003, 0xe3a0, 0x1000, 0xe1a0\n"
        ".hword 0x0004, 0xe58d, 0x3001, 0xe3a0\n"
        ".hword 0x2000, 0xe3a0, 0x0006, 0xe3a0\n"
        ".hword 0x6000, 0xe58d, 0x3c84, 0xebff\n"
        ".hword 0x4a01, 0xe284, 0x4fab, 0xe284\n"
        ".hword 0x1000, 0xe594, 0x2001, 0xe281\n"
        ".hword 0x3101, 0xe084, 0x1008, 0xe593\n"
        ".hword 0x3102, 0xe084, 0x2000, 0xe584\n"
        ".hword 0x0008, 0xe583, 0x2018, 0xe5d4\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0002, 0x0a00, 0x101c, 0xe594\n"
        ".hword 0xff31, 0xe12f, 0x6018, 0xe5c4\n"
        ".hword 0x0000, 0xe597, 0x1000, 0xe3a0\n"
        ".hword 0x0253, 0xebfe, 0x0a49, 0xeeb0\n"
        ".hword 0x2a69, 0xeeb0, 0x1a68, 0xeef0\n"
        ".hword 0x1a48, 0xeeb0, 0x0a40, 0xeef0\n"
        ".hword 0xfcf9, 0xebf9, 0x0000, 0xe597\n"
        ".hword 0x4a01, 0xe280, 0x4fa3, 0xe284\n"
        ".hword 0x0000, 0xe594, 0x1100, 0xe084\n"
        ".hword 0x0001, 0xe240, 0x1008, 0xe591\n"
        ".hword 0x0000, 0xe584, 0x0100, 0xe084\n"
        ".hword 0x2018, 0xe5d4, 0x0008, 0xe590\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0002, 0x0a00, 0x101c, 0xe594\n"
        ".hword 0xff31, 0xe12f, 0x6018, 0xe5c4\n"
        ".hword 0x0000, 0xe597, 0x4a01, 0xe280\n"
        ".hword 0x4fab, 0xe284, 0x0000, 0xe594\n"
        ".hword 0x1100, 0xe084, 0x0001, 0xe240\n"
        ".hword 0x1008, 0xe591, 0x0000, 0xe584\n"
        ".hword 0x0100, 0xe084, 0x2018, 0xe5d4\n"
        ".hword 0x0008, 0xe590, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0x6018, 0xe5c4, 0x0000, 0xe597\n"
        ".hword 0x4a01, 0xe280, 0x4f93, 0xe284\n"
        ".hword 0x0000, 0xe594, 0x1100, 0xe084\n"
        ".hword 0x0001, 0xe240, 0x1008, 0xe591\n"
        ".hword 0x0000, 0xe584, 0x0100, 0xe084\n"
        ".hword 0x2018, 0xe5d4, 0x0008, 0xe590\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0002, 0x0a00, 0x101c, 0xe594\n"
        ".hword 0xff31, 0xe12f, 0x6018, 0xe5c4\n"
        ".hword 0x0000, 0xe597, 0x4a01, 0xe280\n"
        ".hword 0x4f9b, 0xe284, 0x0000, 0xe594\n"
        ".hword 0x1100, 0xe084, 0x0001, 0xe240\n"
        ".hword 0x1008, 0xe591, 0x0000, 0xe584\n"
        ".hword 0x0100, 0xe084, 0x2018, 0xe5d4\n"
        ".hword 0x0008, 0xe590, 0x0000, 0xe352\n"
        ".hword 0x0000, 0x0151, 0x0002, 0x0a00\n"
        ".hword 0x101c, 0xe594, 0xff31, 0xe12f\n"
        ".hword 0x6018, 0xe5c4, 0x0000, 0xe597\n"
        ".hword 0x4a01, 0xe280, 0x4fab, 0xe284\n"
        ".hword 0x0000, 0xe594, 0x1100, 0xe084\n"
        ".hword 0x0001, 0xe240, 0x1008, 0xe591\n"
        ".hword 0x0000, 0xe584, 0x0100, 0xe084\n"
        ".hword 0x2018, 0xe5d4, 0x0008, 0xe590\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0002, 0x0a00, 0x101c, 0xe594\n"
        ".hword 0xff31, 0xe12f, 0x6018, 0xe5c4\n"
        ".hword 0x0000, 0xe597, 0x0180, 0xebfe\n"
        ".hword 0x0000, 0xe597, 0xf000, 0xe320\n"
        ".hword 0x0153, 0xebfe, 0xd068, 0xe28d\n"
        ".hword 0x8b04, 0xecbd, 0x81f0, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x0038d7b0, 1712)
extern "C" u32 __h18_lift_0038d7b0(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0038d7b0");
extern "C" u32 __h18_lift_0038d7b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[7296];
    _cfg_zero_sp(sp_buf, 7296u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 7296));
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
    sp = (sp) - (0x1c00u);
    r0 = 0x432fc8u;
    r10 = _cfg_rd32(r0);
    r0 = _cfg_rd32((r10 + 0x68cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038d9c4; }
    r0 = _cfg_rd32((r10 + 0x688u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r1 = 0x394430u; }
    if (!Z) { r0 = __h18_call_002b4d64(r0, r1, r2, r3); }
    r1 = 0x139u;
    r4 = _cfg_rd32((r10 + 0x68cu));
    r0 = 0x8u;
    r1 = (r4) * (r1);
    r0 = (r0) + ((r1 << 3u));
    r1 = r5;
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0038d81c; }
    r2 = 0x9c8u;
    r0 = (r0) + (0x8u);
    r1 = (r0) - (0x8u);
    r3 = r4;
    { u32 _b = r1;
    _cfg_wr32(_b + 0u, r2);
    _cfg_wr32(_b + 4u, r4);
    }
    r1 = 0x39437cu;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c5f59u)(r0, r1, r2, r3);
L_0038d81c:;
    _cfg_wr32((r10 + 0x688u), r0);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x15cu), r0);
    r0 = _cfg_rd32((r10 + 0x68cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    _cfg_wr32((sp + 0x158u), r0);
    if (!C || Z) { goto L_0038de30; }
    r0 = (r10) + (0x400u);
    r0 = (r0) + (0xa8u);
    _cfg_wr32((sp + 0x1e4u), r0);
L_0038d848:;
    r4 = (sp) + (0x1f4u);
    r1 = _cfg_rd32((r10 + 0x5b0u));
    r2 = _cfg_rd32((sp + 0x158u));
    r0 = r4;
    r0 = __h18_call_003df544(r0, r1, r2, r3);
    r2 = 0x139u;
    r3 = _cfg_rd32((sp + 0x15cu));
    r1 = _cfg_rd32((r10 + 0x688u));
    r0 = _cfg_rd32((sp + 0x158u));
    _cfg_wr32((sp + 0x14u), r4);
    r2 = (r3) * (r2);
    r3 = (r3) + (0x1u);
    r11 = (r1) + ((r2 << 3u));
    r1 = (r11) + (0x900u);
    _cfg_wr32((sp + 0x1e8u), r1);
    _cfg_wr32((sp + 0x15cu), r3);
    _cfg_wr16((r1 + 0xaau), r0);
    r1 = _cfg_rd32((sp + 0x1e4u));
    r0 = r4;
    r0 = __h18_call_00234304(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0038d8bc; }
    r2 = 0xau;
    r1 = 0x0u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c607du)(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (Z) { r0 = 0x1u; }
    if (Z) { _cfg_wr8((r11 + 0x9b0u), r0); }
L_0038d8bc:;
    r0 = (r10) + (0x28u);
    r0 = __h18_call_002345fc(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r10) + (0x28u);
    r0 = __h18_call_002345f0(r0, r1, r2, r3);
    r2 = r0;
    r3 = r4;
    r1 = 0x0u;
    r0 = (sp) + (0x98u);
    r0 = __h18_call_002344c4(r0, r1, r2, r3);
    r7 = (sp) + (0x98u);
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r7 = (sp) + (0x18u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r4);
    _cfg_wr32(_b + 20u, r5);
    _cfg_wr32(_b + 24u, r6);
    _cfg_wr32(_b + 28u, r12);
    }
    r7 = (sp) + (0xb8u);
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r7 = (sp) + (0x38u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r4);
    _cfg_wr32(_b + 20u, r5);
    _cfg_wr32(_b + 24u, r6);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = (sp) + (0x18u);
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_00234304(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (0x38d91cu) + (0x360u); }
    r3 = r0;
    r2 = 0x40u;
    r1 = r11;
    r0 = r10;
    r0 = __h18_call_0023466c(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_0038d9b4; }
    r0 = (r10) + (0x28u);
    r0 = __h18_call_002345fc(r0, r1, r2, r3);
    r4 = r0;
    r0 = (r10) + (0x28u);
    r0 = __h18_call_002345f0(r0, r1, r2, r3);
    r2 = r0;
    r3 = r4;
    r1 = 0x2u;
    r0 = (sp) + (0x160u);
    r0 = __h18_call_002344c4(r0, r1, r2, r3);
    r7 = (sp) + (0x160u);
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r7 = (sp) + (0xd8u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r4);
    _cfg_wr32(_b + 20u, r5);
    _cfg_wr32(_b + 24u, r6);
    _cfg_wr32(_b + 28u, r12);
    }
    r7 = (sp) + (0x180u);
    { u32 _b = r7;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r4 = _cfg_rd32(_b + 16u);
    r5 = _cfg_rd32(_b + 20u);
    r6 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r7 = (sp) + (0xf8u);
    { u32 _b = r7;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r4);
    _cfg_wr32(_b + 20u, r5);
    _cfg_wr32(_b + 24u, r6);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = (sp) + (0xd8u);
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_00234304(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (0x38d998u) + (0x2e4u); }
    r3 = r0;
    r2 = 0x80u;
    r1 = (r11) + (0x80u);
    r0 = r10;
    r0 = __h18_call_0023466c(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (Z) { goto L_0038d9d0; }
L_0038d9b4:;
    r4 = r0;
    r0 = (sp) + (0x1f4u);
    r0 = r0;
    r0 = r4;
L_0038d9c4:;
    sp = (sp) + (0x1c00u);
    sp = (sp) + (0x4u);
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
L_0038d9d0:;
    r4 = (sp) + (0x1000u);
    r4 = (r4) + (0x3f8u);
    r1 = 0x800u;
    r0 = r4;
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
    r0 = (r10) + (0x28u);
    /* nop/hint */
    r0 = __h18_call_002345fc(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r10) + (0x28u);
    r0 = __h18_call_002345f0(r0, r1, r2, r3);
    r2 = r0;
    r3 = r5;
    r1 = 0x3u;
    r0 = (sp) + (0x1a0u);
    r0 = __h18_call_002344c4(r0, r1, r2, r3);
    r8 = (sp) + (0x1a0u);
    { u32 _b = r8;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r5 = _cfg_rd32(_b + 16u);
    r6 = _cfg_rd32(_b + 20u);
    r7 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r8 = (sp) + (0x118u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r5);
    _cfg_wr32(_b + 20u, r6);
    _cfg_wr32(_b + 24u, r7);
    _cfg_wr32(_b + 28u, r12);
    }
    r8 = (sp) + (0x1c0u);
    { u32 _b = r8;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r5 = _cfg_rd32(_b + 16u);
    r6 = _cfg_rd32(_b + 20u);
    r7 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r8 = (sp) + (0x138u);
    { u32 _b = r8;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r5);
    _cfg_wr32(_b + 20u, r6);
    _cfg_wr32(_b + 24u, r7);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = (sp) + (0x118u);
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_00234304(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = (0x38da48u) + (0x234u); }
    r3 = r0;
    r2 = 0x400u;
    r1 = r4;
    r0 = r10;
    r0 = __h18_call_0023466c(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_0038dce4; }
    r0 = 0x3ff1f8u;
    r9 = (sp) + (0x20u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    r3 = _cfg_rd32(_b + 8u);
    r5 = _cfg_rd32(_b + 12u);
    r6 = _cfg_rd32(_b + 16u);
    r7 = _cfg_rd32(_b + 20u);
    r8 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    _cfg_wr32(_b + 12u, r5);
    _cfg_wr32(_b + 16u, r6);
    _cfg_wr32(_b + 20u, r7);
    _cfg_wr32(_b + 24u, r8);
    _cfg_wr32(_b + 28u, r12);
    }
    r5 = (sp) + (0x40u);
    r1 = _cfg_rd32((r0 + 0x20u));
    r2 = _cfg_rd32((r0 + 0x24u));
    r3 = _cfg_rd32((r0 + 0x28u));
    r0 = _cfg_rd32((r0 + 0x2cu));
    _cfg_wr32((sp + 0x4cu), r0);
    r0 = r4;
    { u32 _b = r5;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    _cfg_wr32(_b + 8u, r3);
    }
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b5c2du)(r0, r1, r2, r3);
    r1 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r0 = 0x0u;
    if (!Z && (N == V)) { r12 = (sp) + (0x20u); }
    if (Z || (N != V)) { goto L_0038daec; }
L_0038daa8:;
    r3 = (r4) + ((r0 << 1u));
    r2 = 0x0u;
    r5 = _cfg_rd16(r3);
L_0038dab4:;
    r6 = (r12) + ((r2 << 3u));
    r6 = _cfg_rd16(r6);
    (void)_cfg_sub_f(r5, r6, N, Z, C, V);
    if (!Z) { goto L_0038dad4; }
    r2 = (r12) + ((r2 << 3u));
    r2 = _cfg_rd16((r2 + 0x2u));
    _cfg_wr16(r3, r2);
    goto L_0038dae0;
L_0038dad4:;
    r2 = (r2) + (0x1u);
    (void)_cfg_sub_f(r2, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0038dab4; }
L_0038dae0:;
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (N != V) { goto L_0038daa8; }
L_0038daec:;
    r2 = 0x800u;
    r1 = r4;
    r0 = (r11) + (0x180u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x00262a55u)(r0, r1, r2, r3);
    r9 = (r11) + (0x180u);
    r0 = r9;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002b5c2du)(r0, r1, r2, r3);
    r8 = _cfg_sub_f(r0, 0x0u, N, Z, C, V);
    r6 = 0x0u;
    if (!Z && (N == V)) { r7 = (sp) + (0x20u); }
    if (Z || (N != V)) { goto L_0038db80; }
L_0038db18:;
    r4 = 0x0u;
    r5 = (r9) + ((r6 << 1u));
L_0038db20:;
    r0 = (r7) + ((r4 << 3u));
    r0 = _cfg_rd16((r0 + 0x4u));
    r0 = _cfg_rev16(r0);
    r1 = _cfg_rd16(r5);
    (void)_cfg_sub_f(r0, r1, N, Z, C, V);
    if (!Z) { goto L_0038db68; }
    r0 = (r7) + ((r4 << 3u));
    r0 = _cfg_rd16((r0 + 0x6u));
    r0 = _cfg_rev16(r0);
    (void)_cfg_sub_f(r4, 0x4u, N, Z, C, V);
    _cfg_wr16(r5, r0);
    if (!Z) { goto L_0038db74; }
    r0 = _cfg_rd16((r5 + 0x2u));
    r0 = _cfg_rev16(r0);
    r0 = (r0) - (0x30u);
    r0 = (r0) & (0xffu);
    _cfg_wr16((r5 + 0x2u), r0);
    goto L_0038db74;
L_0038db68:;
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r4, 0x6u, N, Z, C, V);
    if (N != V) { goto L_0038db20; }
L_0038db74:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, r8, N, Z, C, V);
    if (N != V) { goto L_0038db18; }
L_0038db80:;
    r1 = (r11) + ((r8 << 1u));
    r0 = (~(0x0u));
    _cfg_wr8((r1 + 0x181u), r0);
    r4 = 0x0u;
    _cfg_wr8((r1 + 0x182u), r0);
    _cfg_wr8((r1 + 0x183u), r4);
    _cfg_wr8((r1 + 0x180u), r0);
    r0 = (r10) + (0x28u);
    r0 = __h18_call_002345fc(r0, r1, r2, r3);
    r5 = r0;
    r0 = (r10) + (0x28u);
    r0 = __h18_call_002345f0(r0, r1, r2, r3);
    r2 = r0;
    r3 = r5;
    r1 = 0x5u;
    r0 = (sp) + (0x58u);
    r0 = __h18_call_002344c4(r0, r1, r2, r3);
    r9 = (sp) + (0x58u);
    { u32 _b = r9;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r5 = _cfg_rd32(_b + 16u);
    r6 = _cfg_rd32(_b + 20u);
    r7 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r9 = (sp) + (0x18u);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r5);
    _cfg_wr32(_b + 20u, r6);
    _cfg_wr32(_b + 24u, r7);
    _cfg_wr32(_b + 28u, r12);
    }
    r9 = (sp) + (0x78u);
    { u32 _b = r9;
    r0 = _cfg_rd32(_b + 0u);
    r1 = _cfg_rd32(_b + 4u);
    r2 = _cfg_rd32(_b + 8u);
    r3 = _cfg_rd32(_b + 12u);
    r5 = _cfg_rd32(_b + 16u);
    r6 = _cfg_rd32(_b + 20u);
    r7 = _cfg_rd32(_b + 24u);
    r12 = _cfg_rd32(_b + 28u);
    }
    r9 = (sp) + (0x38u);
    { u32 _b = r9;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    _cfg_wr32(_b + 8u, r2);
    _cfg_wr32(_b + 12u, r3);
    _cfg_wr32(_b + 16u, r5);
    _cfg_wr32(_b + 20u, r6);
    _cfg_wr32(_b + 24u, r7);
    _cfg_wr32(_b + 28u, r12);
    }
    r1 = (sp) + (0x18u);
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_00234304(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { r0 = _cfg_rd32((sp + 0x1e8u)); }
    if (Z) { _cfg_wr16((r0 + 0xa8u), r4); }
    if (Z) { goto L_0038dc84; }
    r2 = 0xau;
    r1 = 0x0u;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002c607du)(r0, r1, r2, r3);
    r3 = ((r0) & 0xFFFFu);
    r0 = _cfg_rd32((sp + 0x1e8u));
    _cfg_wr16((r0 + 0xa8u), r3);
    r0 = (r3) - (0xff00u);
    r0 = _cfg_sub_f(r0, 0xffu, N, Z, C, V);
    if (Z) { goto L_0038dc84; }
    r2 = (sp) + (0x1f8u);
    r1 = (r10) + (0x28u);
    r0 = sp;
    r0 = __h18_call_00352974(r0, r1, r2, r3);
    r0 = (sp) + (0x1000u);
    { u32 _b = sp;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = _cfg_rd32((r0 + 0xc00u));
    r0 = (r0) + (0xcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (sp) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0xc00u));
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (!Z) { goto L_0038dce4; }
    goto L_0038dc90;
L_0038dc84:;
    r1 = 0x1200u;
    r0 = (sp) + (0x1f8u);
    r0 = __h18_call_002c4b30(r0, r1, r2, r3);
L_0038dc90:;
    r0 = (r11) + (0x800u);
    r1 = (sp) + (0x1f8u);
    r0 = (r0) + (0x1bcu);
    r0 = __h18_call_0038c0fc(r0, r1, r2, r3);
    r1 = _cfg_rd32((sp + 0x14u));
    r2 = (sp) + (0x1e0u);
    r0 = (sp) + (0x1e8u);
    r0 = __h18_call_003dfa7c(r0, r1, r2, r3);
    r0 = (sp) + (0x1e8u);
    { u32 _b = r0;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0xc00u));
    r0 = (r0) + (0xcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (sp) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0xc00u));
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);
    /* nop/hint */
    if (Z) { goto L_0038dd00; }
L_0038dce4:;
    r5 = r0;
    r0 = (sp) + (0x1f4u);
    r0 = r0;
    sp = (sp) + (0x1c00u);
    sp = (sp) + (0x4u);
    r0 = r5;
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
L_0038dd00:;
    r0 = _cfg_rd32((sp + 0x1e0u));
    _cfg_wr32((r11 + 0x9b8u), r0);
    r1 = _cfg_rd32((sp + 0x14u));
    r0 = sp;
    r0 = __h18_call_003df874(r0, r1, r2, r3);
    { u32 _a = sp; r0 = _cfg_rd32(_a); r1 = _cfg_rd32(_a + 4u); }
    r2 = (r11) + (0x9a0u);
    { u32 _b = r2;
    _cfg_wr32(_b + 0u, r0);
    _cfg_wr32(_b + 4u, r1);
    }
    r0 = _cfg_rd32((sp + 0x14u));
    r0 = __h18_call_003df868(r0, r1, r2, r3);
    r8 = r0;
    r1 = r10;
    r0 = (r0) + ((r8 << 1u));
    r0 = (r0 << 3u);
    r0 = __h18_call_00262ac0(r0, r1, r2, r3);
    r7 = r0;
    r5 = 0x1u;
    r3 = r0;
    _cfg_wr32(sp, r8);
    r1 = _cfg_rd32((sp + 0x14u));
    r6 = r5;
    r2 = (sp) + (0x10u);
    r0 = (sp) + (0x28u);
    _cfg_wr32((sp + 0x4u), r4);
    r0 = __h18_call_003dfa00(r0, r1, r2, r3);
    r0 = (sp) + (0x1000u);
    r3 = (sp) + (0x28u);
    r0 = _cfg_rd32((r0 + 0xc00u));
    { u32 _b = r3;
    r1 = _cfg_rd32(_b + 0u);
    r2 = _cfg_rd32(_b + 4u);
    }
    r0 = (r0) + (0xcu);
    { u32 _b = r0;
    _cfg_wr32(_b + 0u, r1);
    _cfg_wr32(_b + 4u, r2);
    }
    r0 = (sp) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0xc00u));
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    r0 = (r0 >> 31u); _cfg_logic_f(r0, N, Z);
    /* nop/hint */
    if (Z) { goto L_0038ddbc; }
    r0 = r7;
    r0 = __h18_call_002c6c00(r0, r1, r2, r3);
    r0 = (sp) + (0x1000u);
    r0 = _cfg_rd32((r0 + 0xc00u));
    r0 = (r0) + (0xcu);
    r0 = __h18_call_002a1578(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0038d9b4;
L_0038ddbc:;
    r0 = _cfg_rd32((sp + 0x10u));
    r4 = 0x0u;
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z || (N != V)) { goto L_0038ddfc; }
L_0038ddcc:;
    r0 = (r4) + ((r4 << 1u));
    r8 = (r7) + ((r0 << 3u));
    r0 = r8;
    r0 = __h18_call_002a3098(r0, r1, r2, r3);
    r5 = (r5) & (r0);
    r0 = r8;
    r0 = __h18_call_002a308c(r0, r1, r2, r3);
    r6 = (r6) & (r0);
    r0 = _cfg_rd32((sp + 0x10u));
    r4 = (r4) + (0x1u);
    (void)_cfg_sub_f(r0, r4, N, Z, C, V);
    if (!Z && (N == V)) { goto L_0038ddcc; }
L_0038ddfc:;
    _cfg_wr8((r11 + 0x9acu), r5);
    r0 = r7;
    _cfg_wr8((r11 + 0x9adu), r6);
    r0 = __h18_call_002c6c00(r0, r1, r2, r3);
    r0 = (sp) + (0x1f4u);
    /* nop/hint */
    r0 = r0;
    r0 = _cfg_rd32((sp + 0x158u));
    r1 = _cfg_rd32((r10 + 0x68cu));
    r0 = (r0) + (0x1u);
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    _cfg_wr32((sp + 0x158u), r0);
    if (C && !Z) { goto L_0038d848; }
L_0038de30:;
    r1 = _cfg_rd32((r10 + 0x68cu));
    r0 = _cfg_rd32((sp + 0x15cu));
    (void)_cfg_sub_f(r1, r0, N, Z, C, V);
    if (Z) { goto L_0038de50; }
    r0 = 0x0u;
    r0 = __h18_call_002c583c(r0, r1, r2, r3);
    r0 = _cfg_rd32((sp + 0x15cu));
    _cfg_wr32((r10 + 0x68cu), r0);
L_0038de50:;
    sp = (sp) + (0x1c00u);
    sp = (sp) + (0x4u);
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
    return r0;
};

// DECOMP_FUNC(0x001a001c, 1720)
extern "C" __attribute__((naked)) void ui_func_001a001c() {
    asm volatile(
        ".arm\n"
        ".hword 0x4ff0, 0xe92d, 0x0544, 0xe59f\n"
        ".hword 0x453c, 0xe59f, 0x8b04, 0xed2d\n"
        ".hword 0xd00c, 0xe24d, 0x6000, 0xe590\n"
        ".hword 0x0000, 0xe594, 0x8eda, 0xeb04\n"
        ".hword 0x4000, 0xe594, 0x1000, 0xe3a0\n"
        ".hword 0x0001, 0xe3a0, 0x97cb, 0xeb04\n"
        ".hword 0x4a01, 0xe284, 0x4f93, 0xe284\n"
        ".hword 0x1000, 0xe594, 0x2101, 0xe084\n"
        ".hword 0x1001, 0xe281, 0x2008, 0xe592\n"
        ".hword 0x3101, 0xe084, 0x1000, 0xe584\n"
        ".hword 0x0008, 0xe583, 0x1018, 0xe5d4\n"
        ".hword 0x0000, 0xe351, 0x0000, 0x0152\n"
        ".hword 0x0003, 0x0a00, 0x101c, 0xe594\n"
        ".hword 0xff31, 0xe12f, 0x0000, 0xe3a0\n"
        ".hword 0x0018, 0xe5c4, 0x0018, 0xe596\n"
        ".hword 0x0035, 0xe350, 0x0024, 0x0596\n"
        ".hword 0x0035, 0xe350, 0xf100, 0x379f\n"
        ".hword 0x016e, 0xea00, 0x0664, 0x001a\n"
        ".hword 0x017c, 0x001a, 0x017c, 0x001a\n"
        ".hword 0x017c, 0x001a, 0x05ac, 0x001a\n"
        ".hword 0x05ac, 0x001a, 0x017c, 0x001a\n"
        ".hword 0x017c, 0x001a, 0x0664, 0x001a\n"
        ".hword 0x017c, 0x001a, 0x05d0, 0x001a\n"
        ".hword 0x0664, 0x001a, 0x05d0, 0x001a\n"
        ".hword 0x05d0, 0x001a, 0x05d0, 0x001a\n"
        ".hword 0x0664, 0x001a, 0x05d0, 0x001a\n"
        ".hword 0x0664, 0x001a, 0x0664, 0x001a\n"
        ".hword 0x0664, 0x001a, 0x0664, 0x001a\n"
        ".hword 0x0664, 0x001a, 0x0664, 0x001a\n"
        ".hword 0x0664, 0x001a, 0x0664, 0x001a\n"
        ".hword 0x0664, 0x001a, 0x05d0, 0x001a\n"
        ".hword 0x017c, 0x001a, 0x017c, 0x001a\n"
        ".hword 0x0538, 0x001a, 0x0538, 0x001a\n"
        ".hword 0x0538, 0x001a, 0x05f4, 0x001a\n"
        ".hword 0x0664, 0x001a, 0x0664, 0x001a\n"
        ".hword 0x0664, 0x001a, 0x0664, 0x001a\n"
        ".hword 0x0664, 0x001a, 0x0664, 0x001a\n"
        ".hword 0x0664, 0x001a, 0x05ac, 0x001a\n"
        ".hword 0x05ac, 0x001a, 0x017c, 0x001a\n"
        ".hword 0x05d0, 0x001a, 0x05d0, 0x001a\n"
        ".hword 0x0664, 0x001a, 0x0664, 0x001a\n"
        ".hword 0x0664, 0x001a, 0x017c, 0x001a\n"
        ".hword 0x0664, 0x001a, 0x0664, 0x001a\n"
        ".hword 0x0664, 0x001a, 0x017c, 0x001a\n"
        ".hword 0x0034, 0xe286, 0xfa88, 0xeb03\n"
        ".hword 0x29d8, 0xe1d6, 0x1000, 0xe1a0\n"
        ".hword 0x0002, 0xe1a0, 0xe4c7, 0xeb03\n"
        ".hword 0x0011, 0xe350, 0x0012, 0x1350\n"
        ".hword 0x0006, 0x0a00, 0x0013, 0xe350\n"
        ".hword 0x0014, 0x1350, 0x0003, 0x0a00\n"
        ".hword 0x0015, 0xe350, 0x0016, 0x1350\n"
        ".hword 0x0017, 0x1350, 0x00c6, 0x1a00\n"
        ".hword 0x03a8, 0xe59f, 0x4000, 0xe590\n"
        ".hword 0x5948, 0xeb04, 0x0008, 0xe58d\n"
        ".hword 0x0b02, 0xe284, 0x0f41, 0xe280\n"
        ".hword 0xa000, 0xe3a0, 0x4000, 0xe1a0\n"
        ".hword 0x7b66, 0xeb04, 0x9000, 0xe1a0\n"
        ".hword 0x0004, 0xe1a0, 0x7b60, 0xeb04\n"
        ".hword 0x50bf, 0xe3a0, 0x7000, 0xe1a0\n"
        ".hword 0x0021, 0xe88d, 0x2370, 0xe59f\n"
        ".hword 0x3009, 0xe1a0, 0x101a, 0xe3a0\n"
        ".hword 0x0002, 0xe3a0, 0x7c94, 0xeb04\n"
        ".hword 0x3009, 0xe1a0, 0x2e47, 0xe285\n"
        ".hword 0x101a, 0xe3a0, 0x0002, 0xe3a0\n"
        ".hword 0x5004, 0xe58d, 0x7000, 0xe58d\n"
        ".hword 0x7c8d, 0xeb04, 0x2344, 0xe59f\n"
        ".hword 0x3009, 0xe1a0, 0x101a, 0xe3a0\n"
        ".hword 0x0002, 0xe3a0, 0x5004, 0xe58d\n"
        ".hword 0x7000, 0xe58d, 0x7c86, 0xeb04\n"
        ".hword 0x3009, 0xe1a0, 0x2e53, 0xe3a0\n"
        ".hword 0x101a, 0xe3a0, 0x0002, 0xe3a0\n"
        ".hword 0x5004, 0xe58d, 0x7000, 0xe58d\n"
        ".hword 0x7c7f, 0xeb04, 0x2310, 0xe59f\n"
        ".hword 0x3009, 0xe1a0, 0x101a, 0xe3a0\n"
        ".hword 0x0002, 0xe3a0, 0x5004, 0xe58d\n"
        ".hword 0x7000, 0xe58d, 0x7c78, 0xeb04\n"
        ".hword 0x22f8, 0xe59f, 0x3009, 0xe1a0\n"
        ".hword 0x101a, 0xe3a0, 0x0002, 0xe3a0\n"
        ".hword 0x5004, 0xe58d, 0x7000, 0xe58d\n"
        ".hword 0x7c71, 0xeb04, 0x8ab8, 0xed9f\n"
        ".hword 0x8ab8, 0xeddf, 0x9ab8, 0xed9f\n"
        ".hword 0x4000, 0xe3a0, 0x0000, 0xe354\n"
        ".hword 0x8000, 0xe3a0, 0x000c, 0x0a00\n"
        ".hword 0x0001, 0xe354, 0x000e, 0x0a00\n"
        ".hword 0x0002, 0xe354, 0x0015, 0x0a00\n"
        ".hword 0x0003, 0xe354, 0x001c, 0x0a00\n"
        ".hword 0x0004, 0xe354, 0x001e, 0x0a00\n"
        ".hword 0x0005, 0xe354, 0x0020, 0x0a00\n"
        ".hword 0x0006, 0xe354, 0x0022, 0x0a00\n"
        ".hword 0x0024, 0xea00, 0x0008, 0xe59d\n"
        ".hword 0xa03d, 0xe3a0, 0x80b0, 0xe1d0\n"
        ".hword 0x0020, 0xea00, 0x0008, 0xe59d\n"
        ".hword 0xa0b5, 0xe3a0, 0x80b2, 0xe1d0\n"
        ".hword 0x0e41, 0xe3a0, 0x8226, 0xeb04\n"
        ".hword 0x0000, 0xe350, 0x4002, 0x03a0\n"
        ".hword 0xffe3, 0x0aff, 0x0017, 0xea00\n"
        ".hword 0x0008, 0xe59d, 0xa264, 0xe59f\n"
        ".hword 0x80b4, 0xe1d0, 0x0e41, 0xe3a0\n"
        ".hword 0x821d, 0xeb04, 0x0000, 0xe350\n"
        ".hword 0x4003, 0x03a0, 0xffda, 0x0aff\n"
        ".hword 0x000e, 0xea00, 0x0008, 0xe59d\n"
        ".hword 0xa244, 0xe59f, 0x80b6, 0xe1d0\n"
        ".hword 0x000a, 0xea00, 0x0008, 0xe59d\n"
        ".hword 0xa238, 0xe59f, 0x80b8, 0xe1d0\n"
        ".hword 0x0006, 0xea00, 0x0008, 0xe59d\n"
        ".hword 0xa22c, 0xe59f, 0x80ba, 0xe1d0\n"
        ".hword 0x0002, 0xea00, 0x0008, 0xe59d\n"
        ".hword 0xa220, 0xe59f, 0x80bc, 0xe1d0\n"
        ".hword 0x1c05, 0xe284, 0x1033, 0xe281\n"
        ".hword 0x001a, 0xe3a0, 0x7cd0, 0xeb04\n"
        ".hword 0x5000, 0xe1a0, 0x00fa, 0xe1d0\n"
        ".hword 0x10bf, 0xe3a0, 0x200d, 0xe3a0\n"
        ".hword 0x0007, 0xe080, 0x00f0, 0xe1cd\n"
        ".hword 0x00f8, 0xe1d5, 0x101a, 0xe3a0\n"
        ".hword 0x3009, 0xe080, 0x0002, 0xe3a0\n"
        ".hword 0x7c67, 0xeb04, 0x10a0, 0xe3a0\n"
        ".hword 0x001a, 0xe3a0, 0x7cc2, 0xeb04\n"
        ".hword 0x1000, 0xe1a0, 0x0000, 0xe3a0\n"
        ".hword 0x0000, 0xe58d, 0x20fa, 0xe1d5\n"
        ".hword 0x30fa, 0xe1d1, 0x00f8, 0xe1d1\n"
        ".hword 0xc0f8, 0xe1d5, 0x1003, 0xe082\n"
        ".hword 0x2007, 0xe081, 0x000c, 0xe080\n"
        ".hword 0x1009, 0xe080, 0x007a, 0xe6bf\n"
        ".hword 0x30c4, 0xe3a0, 0x7852, 0xeb04\n"
        ".hword 0x10a1, 0xe3a0, 0x001a, 0xe3a0\n"
        ".hword 0x7cb1, 0xeb04, 0x0000, 0xe358\n"
        ".hword 0xb000, 0xe1a0, 0x001a, 0xda00\n"
        ".hword 0x1000, 0xe3a0, 0x0008, 0xe1a0\n"
        ".hword 0x7901, 0xeb04, 0x2000, 0xe1b0\n"
        ".hword 0xf000, 0xe320, 0x0027, 0x0a00\n"
        ".hword 0x30fa, 0xe1d5, 0xc0f8, 0xe1d5\n"
        ".hword 0x00fa, 0xe1db, 0x10f8, 0xe1db\n"
        ".hword 0x2a48, 0xeeb0, 0x0003, 0xe080\n"
        ".hword 0x100c, 0xe081, 0x0007, 0xe080\n"
        ".hword 0x1009, 0xe081, 0x0a90, 0xee00\n"
        ".hword 0x1a10, 0xee00, 0x1a68, 0xeef0\n"
        ".hword 0x1a49, 0xeeb0, 0x10ff, 0xe3a0\n"
        ".hword 0x0002, 0xe3a0, 0x0ae0, 0xeef8\n"
        ".hword 0x0ac0, 0xeeb8, 0x78c1, 0xeb04\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x0012, 0xea00, 0x30fa, 0xe1d5\n"
        ".hword 0x00f8, 0xe1d5, 0x10fa, 0xe1db\n"
        ".hword 0x20f8, 0xe1db, 0x2a48, 0xeeb0\n"
        ".hword 0x1003, 0xe081, 0x2000, 0xe082\n"
        ".hword 0x0007, 0xe081, 0x1009, 0xe082\n"
        ".hword 0x0a90, 0xee00, 0x1a10, 0xee00\n"
        ".hword 0x1a68, 0xeef0, 0x1a49, 0xeeb0\n"
        ".hword 0x20e4, 0xe28f, 0x10ff, 0xe3a0\n"
        ".hword 0x0ae0, 0xeef8, 0x0ac0, 0xeeb8\n"
        ".hword 0x0002, 0xe3a0, 0x78ab, 0xeb04\n"
        ".hword 0x4001, 0xe284, 0x0007, 0xe354\n"
        ".hword 0xff73, 0xbaff, 0x00ab, 0xe5d6\n"
        ".hword 0x0000, 0xe350, 0x000f, 0x0a00\n"
        ".hword 0x0b02, 0xe286, 0x0078, 0xe280\n"
        ".hword 0x5000, 0xe1a0, 0x7aa1, 0xeb04\n"
        ".hword 0x4000, 0xe1a0, 0x0005, 0xe1a0\n"
        ".hword 0x7a9b, 0xeb04, 0x2add, 0xe1d6\n"
        ".hword 0x309c, 0xe59f, 0x1082, 0xe086\n"
        ".hword 0x30f3, 0xe191, 0x1000, 0xe1a0\n"
        ".hword 0x0004, 0xe1a0, 0x3000, 0xe58d\n"
        ".hword 0x3adc, 0xe1d6, 0x46a8, 0xeb01\n"
        ".hword 0xf000, 0xe320, 0xdc9f, 0xebff\n"
        ".hword 0xf000, 0xe320, 0xf000, 0xe320\n"
        ".hword 0x004a, 0xea00, 0xf000, 0xe320\n"
        ".hword 0x4a7f, 0xeb01, 0x0002, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x0032, 0x0a00\n"
        ".hword 0x0b01, 0xe286, 0x0f92, 0xe280\n"
        ".hword 0x08da, 0xe1d0, 0x0000, 0xe350\n"
        ".hword 0xf000, 0xe320, 0x002c, 0x0a00\n"
        ".hword 0x003e, 0xea00, 0xea00, 0x0044\n"
        ".hword 0xda90, 0x0043, 0x052d, 0x0000\n"
        ".hword 0x052e, 0x0000, 0x0532, 0x0000\n"
        ".hword 0x0531, 0x0000, 0x0000, 0x3f80\n"
        ".hword 0x0000, 0x0000, 0xc28f, 0x3e75\n"
        ".hword 0x030d, 0x0000, 0x012d, 0x0000\n"
        ".hword 0x01a5, 0x0000, 0x021d, 0x0000\n"
        ".hword 0x0295, 0x0000, 0x7c81, 0x7c81\n"
        ".hword 0x7c81, 0x0000, 0x0e22, 0x0000\n"
        ".hword 0x0034, 0xe286, 0xf97c, 0xeb03\n"
        ".hword 0x29d8, 0xe1d6, 0x1000, 0xe1a0\n"
        ".hword 0x0002, 0xe1a0, 0xe3bb, 0xeb03\n"
        ".hword 0x1000, 0xe3a0, 0xf000, 0xe320\n"
        ".hword 0x0006, 0xea00, 0x0034, 0xe286\n"
        ".hword 0xf973, 0xeb03, 0x29d8, 0xe1d6\n"
        ".hword 0x1000, 0xe1a0, 0x0002, 0xe1a0\n"
        ".hword 0xe3b2, 0xeb03, 0x1001, 0xe3a0\n"
        ".hword 0xda98, 0xebff, 0x001b, 0xea00\n"
        ".hword 0x00ab, 0xe5d6, 0x0000, 0xe350\n"
        ".hword 0x0018, 0x0a00, 0x0b01, 0xe286\n"
        ".hword 0x0f92, 0xe280, 0x08da, 0xe1d0\n"
        ".hword 0x0000, 0xe350, 0xf000, 0xe320\n"
        ".hword 0x0012, 0x1a00, 0x0b02, 0xe286\n"
        ".hword 0x0078, 0xe280, 0x5000, 0xe1a0\n"
        ".hword 0x7a54, 0xeb04, 0x4000, 0xe1a0\n"
        ".hword 0x0005, 0xe1a0, 0x7a4e, 0xeb04\n"
        ".hword 0x2add, 0xe1d6, 0x3098, 0xe51f\n"
        ".hword 0x1082, 0xe086, 0x30f3, 0xe191\n"
        ".hword 0x1000, 0xe1a0, 0x0004, 0xe1a0\n"
        ".hword 0x3000, 0xe58d, 0x3adc, 0xe1d6\n"
        ".hword 0x465b, 0xeb01, 0xf000, 0xe320\n"
        ".hword 0xf000, 0xe320, 0xdc51, 0xebff\n"
        ".hword 0x5104, 0xe51f, 0x0000, 0xe595\n"
        ".hword 0x4a01, 0xe280, 0x4f93, 0xe284\n"
        ".hword 0x0000, 0xe594, 0x1100, 0xe084\n"
        ".hword 0x0001, 0xe240, 0x1008, 0xe591\n"
        ".hword 0x0000, 0xe584, 0x0100, 0xe084\n"
        ".hword 0x2018, 0xe5d4, 0x0008, 0xe590\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x0151\n"
        ".hword 0x0003, 0x0a00, 0x101c, 0xe594\n"
        ".hword 0xff31, 0xe12f, 0x0000, 0xe3a0\n"
        ".hword 0x0018, 0xe5c4, 0x0000, 0xe595\n"
        ".hword 0x852a, 0xeb04, 0x0000, 0xe595\n"
        ".hword 0xf000, 0xe320, 0x84fd, 0xeb04\n"
        ".hword 0xd00c, 0xe28d, 0x0000, 0xe3a0\n"
        ".hword 0x8b04, 0xecbd, 0x8ff0, 0xe8bd\n"
    );
};

// DECOMP_FUNC(0x0019f2d8, 1732)
extern "C" u32 __h18_lift_0019f2d8(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("script_vm_func_0019f2d8");
extern "C" u32 __h18_lift_0019f2d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[400];
    _cfg_zero_sp(sp_buf, 400u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 400));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
    __asm__ volatile("vmov %0, s4" : "=r"(s[4]));
    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;
    sp -= 28u;
    _cfg_wr32(sp + 0u, r4);
    _cfg_wr32(sp + 4u, r5);
    _cfg_wr32(sp + 8u, r6);
    _cfg_wr32(sp + 12u, r7);
    _cfg_wr32(sp + 16u, r8);
    _cfg_wr32(sp + 20u, r9);
    _cfg_wr32(sp + 24u, lr);
    r6 = 0x432fc8u;
    r7 = 0x43e0d0u;
    sp = (sp) - (0x10cu);
    r0 = _cfg_rd32(r6);
    r4 = _cfg_rd32(r7);
    r1 = _cfg_rd32((r0 + 0x754u));
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { _cfg_logic_f((r1) & (0x8u), N, Z); }
    if (!Z) { goto L_0019f970; }
    r1 = _cfg_rd32((r4 + 0x8u));
    r9 = 0x0u;
    (void)_cfg_sub_f(r1, 0x5fu, N, Z, C, V);
    if (Z) { goto L_0019f718; }
    if (N == V) { goto L_0019f338; }
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f364; }
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0019f520; }
    (void)_cfg_sub_f(r1, 0xau, N, Z, C, V);
    if (Z) { goto L_0019f970; }
    (void)_cfg_sub_f(r1, 0xbu, N, Z, C, V);
    if (Z) { goto L_0019f700; }
    goto L_0019f970;
L_0019f338:;
    (void)_cfg_sub_f(r1, 0x60u, N, Z, C, V);
    if (Z) { goto L_0019f760; }
    r5 = 0x49f91cu;
    (void)_cfg_sub_f(r1, 0x61u, N, Z, C, V);
    r8 = 0x64u;
    if (Z) { goto L_0019f7cc; }
    (void)_cfg_sub_f(r1, 0x62u, N, Z, C, V);
    if (Z) { goto L_0019f884; }
    (void)_cfg_sub_f(r1, 0x63u, N, Z, C, V);
    if (!Z) { goto L_0019f970; }
    goto L_0019f92c;
L_0019f364:;
    /* nop/hint */
    r0 = r0;
    r6 = 0x4937c4u;
    _cfg_wr8((r4 + 0x22u), r9);
    r1 = (0x19f37cu) + (0x350u);
    r2 = _cfg_rd32(r6);
    _cfg_wr32((r4 + 0x14u), r2);
    r0 = _cfg_rd32((r6 + 0x4u));
    r3 = r2;
    _cfg_wr32((r4 + 0x18u), r0);
    r0 = (sp) + (0x8u);
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x14u));
    r1 = (0x19f3a0u) + (0x344u);
    r0 = (sp) + (0x88u);
    r3 = r2;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x002be7fdu)(r0, r1, r2, r3);
    r5 = 0x433158u;
    r1 = _cfg_rd32((r4 + 0x14u));
    r2 = 0x0u;
    r0 = _cfg_rd32(r5);
    r0 = __h18_call_0028a0bc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f468; }
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = _cfg_rd32(r5);
    r2 = 0x0u;
    r0 = __h18_call_0028a04c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r0);
    r1 = _cfg_rd32((r4 + 0x14u));
    r0 = _cfg_rd32(r5);
    r2 = 0x0u;
    r0 = __h18_call_00289fdc(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x34u), r0);
    r1 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V); }
    if (!Z) { goto L_0019f480; }
    r0 = 0x5fu;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019f428; }
    r1 = 0x5u;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
L_0019f428:;
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019f448; }
    r1 = 0x5u;
    r0 = 0x1u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
L_0019f448:;
    /* nop/hint */
    r0 = __h18_call_00289fc0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (!Z) { r0 = __h18_call_00289f00(r0, r1, r2, r3); }
    /* nop/hint */
    /* nop/hint */
    goto L_0019f970;
L_0019f468:;
    r0 = (sp) + (0x8u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r0);
    r0 = (sp) + (0x88u);
    r0 = __h18_call_002c5e2c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x34u), r0);
L_0019f480:;
    /* nop/hint */
    r0 = __h18_call_00289b4c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0028d974(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00289ae8(r0, r1, r2, r3);
    r0 = 0x90u;
    /* nop/hint */
    r0 = __h18_call_002b8b78(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = _cfg_rd32((r4 + 0x34u));
    r0 = __h18_call_002972f8(r0, r1, r2, r3);
    r1 = 0x2u;
    _cfg_wr32((r4 + 0x30u), r0);
    _cfg_wr32((r0 + 0x108u), r1);
    r0 = _cfg_rd32((r4 + 0x18u));
    (void)_cfg_add_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0019f4e0; }
    r0 = _cfg_rd32((r4 + 0x2cu));
    r1 = (r6) + (0x8u);
    r0 = __h18_call_00291018(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x18u), r0);
L_0019f4e0:;
    r1 = r0;
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_002971e4(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x1cu), r9);
    r0 = _cfg_rd32((r4 + 0x30u));
    r1 = _cfg_rd32((r4 + 0x18u));
    r0 = __h18_call_00289ac0(r0, r1, r2, r3);
    r2 = _cfg_rd32((r4 + 0x14u));
    r1 = r0;
    r0 = r2;
    r0 = __h18_call_00289a58(r0, r1, r2, r3);
    r1 = _cfg_rd32((r4 + 0x8u));
    r1 = (r1) + (0x1u);
    _cfg_wr32((r4 + 0x8u), r1);
    r4 = (r4 + 0x8u);
    _cfg_wr32((r4 + 0x14u), r0);
    goto L_0019f970;
L_0019f520:;
    r0 = 0x0u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (!Z) { goto L_0019f548; }
    r0 = 0x1u;
    r0 = __h18_call_002c2bd0(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f55c; }
L_0019f548:;
    /* nop/hint */
    r0 = __h18_call_00289a48(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x0u; }
    if (!Z) { r0 = __h18_call_00289a38(r0, r1, r2, r3); }
L_0019f55c:;
    /* nop/hint */
    r0 = __h18_call_00289a28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f584; }
    r0 = 0x0u;
    r0 = __h18_call_00289a18(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00289a38(r0, r1, r2, r3);
L_0019f584:;
    /* nop/hint */
    r0 = __h18_call_00289a48(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f5a8; }
    r0 = __h18_call_002c1f28(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f5c0; }
L_0019f5a8:;
    r0 = _cfg_rd32((r4 + 0x30u));
    r0 = __h18_call_0019dfbc(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f5f0; }
    goto L_0019f970;
L_0019f5c0:;
    r1 = 0x5u;
    r0 = 0x0u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r1 = 0x5u;
    r0 = 0x1u;
    r0 = __h18_call_002a0678(r0, r1, r2, r3);
    r0 = 0x0u;
    /* nop/hint */
    r0 = __h18_call_00289a38(r0, r1, r2, r3);
    r0 = 0xbu;
L_0019f5e8:;
    _cfg_wr32((r4 + 0x8u), r0);
    goto L_0019f970;
L_0019f5f0:;
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f608; }
    r2 = 0x1u;
    r1 = r2;
    r0 = __h18_call_002899c4(r0, r1, r2, r3);
L_0019f608:;
    /* nop/hint */
    r0 = __h18_call_00291be8(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00291a5c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002c0128(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_00289984(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002f5988(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_002e1fb4(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0031bfcc(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0031ecb0(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x30u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f678; }
    r0 = __h18_call_002a755c(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x30u), r9);
L_0019f678:;
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f68c; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r9);
L_0019f68c:;
    r0 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f6a0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x34u), r9);
L_0019f6a0:;
    r0 = 0x63u;
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = 0x0u;
    r0 = __h18_call_0028df0c(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019f970;
L_0019f700:;
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x1u; }
    if (Z) { goto L_0019f970; }
    goto L_0019f5e8;
L_0019f718:;
    /* nop/hint */
    r0 = __h18_call_00289924(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f970; }
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r0 + 0x754u));
    _cfg_logic_f((r1) & (0x4u), N, Z);
    if (Z) { _cfg_logic_f((r1) & (0x8u), N, Z); }
    if (!Z) { goto L_0019f970; }
    r1 = (r1) & ~(0x70u);
    _cfg_wr32((r0 + 0x754u), r1);
    r1 = 0x0u;
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00289870(r0, r1, r2, r3);
    r0 = 0x60u;
    _cfg_wr32((r4 + 0x8u), r0);
    goto L_0019f970;
L_0019f760:;
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_0027375c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    /* nop/hint */
    if (Z) { goto L_0019f970; }
    r0 = _cfg_rd32(r6);
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00289810(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    r0 = __h18_call_0029066c(r0, r1, r2, r3);
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (!Z) { r0 = 0x61u; }
    if (Z) { r0 = 0x62u; }
    _cfg_wr32((r4 + 0x8u), r0);
    r0 = _cfg_rd32((r4 + 0x2cu));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f7b0; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x2cu), r9);
L_0019f7b0:;
    r0 = _cfg_rd32((r4 + 0x34u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f970; }
    r0 = __h18_call_002c4360(r0, r1, r2, r3);
    _cfg_wr32((r4 + 0x34u), r9);
    /* nop/hint */
    goto L_0019f970;
L_0019f7cc:;
    /* nop/hint */
    r0 = __h18_call_002897fc(r0, r1, r2, r3);
    r1 = _cfg_rd8(r0);
    (void)_cfg_sub_f(r1, 0x1u, N, Z, C, V);
    if (Z) { goto L_0019f7f4; }
    (void)_cfg_sub_f(r1, 0x2u, N, Z, C, V);
    if (Z) { goto L_0019f81c; }
    (void)_cfg_sub_f(r1, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0019f86c; }
    goto L_0019f854;
L_0019f7f4:;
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
    r0 = __h18_call_002897dc(r0, r1, r2, r3);
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x6u;
    goto L_0019f84c;
L_0019f81c:;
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
    r0 = __h18_call_002897dc(r0, r1, r2, r3);
    r0 = (~(0x0u));
    r2 = 0x0u;
    _cfg_wr32((r5 + 0x8u), r0);
    r1 = r2;
    r0 = 0x8u;
L_0019f84c:;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
    goto L_0019f86c;
L_0019f854:;
    r0 = _cfg_rd8((r0 + 0x1u));
    r2 = 0x4u;
    r1 = sp;
    _cfg_wr32(sp, r0);
    r0 = 0xeu;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
L_0019f86c:;
    _cfg_wr8((r5 + 0x2f8u), r9);
    _cfg_wr32((r5 + 0x54u), r9);
    r0 = __h18_call_00289770(r0, r1, r2, r3);
    /* nop/hint */
    /* nop/hint */
    goto L_0019f8fc;
L_0019f884:;
    r0 = 0x49f91cu;
    r0 = _cfg_rd8((r0 + 0x2f8u));
    (void)_cfg_sub_f(r0, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f8fc; }
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { goto L_0019f8b0; }
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x6u;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
L_0019f8b0:;
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V);
    if (!Z) { goto L_0019f8cc; }
    r2 = 0x0u;
    r1 = r2;
    r0 = 0x8u;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
L_0019f8cc:;
    r0 = _cfg_rd32((r5 + 0x14u));
    (void)_cfg_sub_f(r0, 0x3u, N, Z, C, V);
    if (!Z) { goto L_0019f8fc; }
    r0 = _cfg_rd32((r5 + 0x2fcu));
    r2 = 0x4u;
    r1 = sp;
    r0 = (r0) - (0xc8u);
    _cfg_wr16(sp, r0);
    r0 = _cfg_rd32((r5 + 0x300u));
    _cfg_wr16((sp + 0x2u), r0);
    r0 = 0xeu;
    r0 = __h18_call_002c59b8(r0, r1, r2, r3);
L_0019f8fc:;
    /* nop/hint */
    r0 = r0;
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r0 + 0x754u));
    r1 = (r1) & ~(0x70u);
    _cfg_wr32((r0 + 0x754u), r1);
    _cfg_wr32((r4 + 0x8u), r8);
    goto L_0019f970;
L_0019f92c:;
    /* nop/hint */
    r0 = r0;
    r0 = _cfg_rd32(r7);
    r1 = 0x0u;
    r0 = _cfg_rd32(r0);
    r0 = __h18_call_002c45b8(r0, r1, r2, r3);
    r0 = _cfg_rd32(r6);
    r1 = _cfg_rd32((r0 + 0x754u));
    r1 = (r1) & ~(0x70u);
    _cfg_wr32((r0 + 0x754u), r1);
    r1 = _cfg_rd8((r0 + 0xc0u));
    (void)_cfg_sub_f(r1, 0x0u, N, Z, C, V);
    if (Z) { goto L_0019f970; }
    _cfg_wr8((r0 + 0xc0u), r9);
    r1 = 0x1u;
    r0 = (r0) + (0xa8u);
    r0 = __h18_call_00289654(r0, r1, r2, r3);
L_0019f970:;
    sp = (sp) + (0x10cu);
    r0 = 0x0u;
    r4 = _cfg_rd32(sp + 0u);
    r5 = _cfg_rd32(sp + 4u);
    r6 = _cfg_rd32(sp + 8u);
    r7 = _cfg_rd32(sp + 12u);
    r8 = _cfg_rd32(sp + 16u);
    r9 = _cfg_rd32(sp + 20u);
    sp += 28u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// DECOMP_FUNC(0x0022404c, 1764)
extern "C" u32 __h18_lift_0022404c(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("ui_func_0022404c");
extern "C" u32 __h18_lift_0022404c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;
    alignas(8) u8 sp_buf[344];
    _cfg_zero_sp(sp_buf, 344u);
    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + 344));
    bool N = false, Z = false, C = false, V = false;
    u32 s[32] = {};
    __asm__ volatile("vmov %0, s0" : "=r"(s[0]));
    __asm__ volatile("vmov %0, s1" : "=r"(s[1]));
    __asm__ volatile("vmov %0, s2" : "=r"(s[2]));
    __asm__ volatile("vmov %0, s3" : "=r"(s[3]));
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
    sp -= 56u;
    _cfg_wr32(sp + 0u, s[16]); _cfg_wr32(sp + 4u, s[17]);
    _cfg_wr32(sp + 8u, s[18]); _cfg_wr32(sp + 12u, s[19]);
    _cfg_wr32(sp + 16u, s[20]); _cfg_wr32(sp + 20u, s[21]);
    _cfg_wr32(sp + 24u, s[22]); _cfg_wr32(sp + 28u, s[23]);
    _cfg_wr32(sp + 32u, s[24]); _cfg_wr32(sp + 36u, s[25]);
    _cfg_wr32(sp + 40u, s[26]); _cfg_wr32(sp + 44u, s[27]);
    _cfg_wr32(sp + 48u, s[28]); _cfg_wr32(sp + 52u, s[29]);
    sp = (sp) - (0xd8u);
    r0 = __h18_call_002c0ac8(r0, r1, r2, r3);
    r4 = r0;
    r0 = _cfg_rd32((r0 + 0x4u));
    (void)_cfg_sub_f(r0, 0x1u, N, Z, C, V);
    if (!Z) { (void)_cfg_sub_f(r0, 0x2u, N, Z, C, V); }
    if (!Z) { r0 = 0x0u; }
    if (!Z) { goto L_00224724; }
    r8 = 0x44ea00u;
    s[0] = 0x3e947ae1u;
    r0 = _cfg_rd32(r8);
    r0 = __h18_call_002ba46c(r0, r1, r2, r3);
    s[16] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[28] = 0x3f800000u;
    s[0] = s[28];
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[19] = 0x0u;
    r5 = _cfg_rd32(r8);
    r0 = 0x6u;
    s[0] = s[19];
    r0 = __h18_call_00286834(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x26cu);
    r7 = 0x0u;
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
    if (Z) { goto L_002240f0; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_002240f0:;
    r5 = _cfg_rd32(r8);
    r1 = 0x0u;
    r0 = 0x1u;
    r0 = __h18_call_002c5f7c(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x24cu);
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
    if (Z) { goto L_00224140; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_00224140:;
    r5 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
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
    if (Z) { goto L_00224194; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_00224194:;
    s[20] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    s[21] = _cfg_rd32((r4 + 0x10u));
    s[24] = 0x3e800000u;
    s[17] = 0x3fc66666u;
    _cfg_vcmp_f(s[21], s[19], N, Z, C, V);
    s[22] = 0x3fe00000u;
    s[23] = 0x3b5a740eu;
    s[27] = 0x3e4ccccdu;
    s[18] = 0x3fd9999au;
    s[26] = 0x3ff33333u;
    s[25] = 0x3d4ccccdu;
    r5 = 0x81u;
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00224270; }
    r0 = _cfg_rd32((r4 + 0x28u));
    (void)_cfg_sub_f(r0, 0x7d0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x18u));
    if (Z) { goto L_002242bc; }
    (void)_cfg_sub_f(r0, 0x12cu, N, Z, C, V);
    if (N == V) { s[2] = s[26]; }
    if (N == V) { goto L_002241fc; }
    s[0] = r0;
    s[2] = s[18];
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[27]));
L_002241f8:;
    s[2] = _cfg_u32(_cfg_f32(s[2]) + (_cfg_f32(s[0]) * _cfg_f32(s[23])));
L_002241fc:;
    r0 = (r4) + (0x2cu);
    s[3] = _cfg_rd32((r4 + 0x20u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x10u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[20]));
    r0 = __h18_call_0024d7d0(r0, r1, r2, r3);
    r0 = (sp) + (0x10u);
    /* nop/hint */
    r0 = __h18_call_0026e9c4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x1cu));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (N != V) { s[0] = r0; }
    if (N != V) { s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0]))); }
    if (N != V) { s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[25])); }
    if (N == V) { s[0] = s[28]; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x30u));
    r1 = 0x37u;
    r0 = 0x2u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r5);
    s[0] = _cfg_rd32((r4 + 0x2cu));
    r2 = _cfg_rd32((r4 + 0x28u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[20]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    r0 = __h18_call_002aec80(r0, r1, r2, r3);
L_00224270:;
    s[20] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    s[21] = _cfg_rd32((r4 + 0x10u));
    r5 = 0x82u;
    _cfg_vcmp_f(s[21], s[19], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_00224370; }
    r0 = _cfg_rd32((r4 + 0x48u));
    (void)_cfg_sub_f(r0, 0x7d0u, N, Z, C, V);
    r0 = _cfg_rd32((r4 + 0x38u));
    if (Z) { goto L_002242dc; }
    (void)_cfg_sub_f(r0, 0x12cu, N, Z, C, V);
    if (N == V) { s[22] = s[26]; }
    if (N == V) { goto L_002242f8; }
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[27]));
    s[18] = _cfg_u32(_cfg_f32(s[18]) + (_cfg_f32(s[0]) * _cfg_f32(s[23])));
    s[22] = s[18];
    goto L_002242f8;
L_002242bc:;
    (void)_cfg_sub_f(r0, 0x12cu, N, Z, C, V);
    if (N == V) { s[2] = s[22]; }
    if (N == V) { goto L_002241fc; }
    s[0] = r0;
    s[2] = s[17];
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[24]));
    goto L_002241f8;
L_002242dc:;
    (void)_cfg_sub_f(r0, 0x12cu, N, Z, C, V);
    if (N == V) { goto L_002242f8; }
    s[0] = r0;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0])));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[24]));
    s[17] = _cfg_u32(_cfg_f32(s[17]) + (_cfg_f32(s[0]) * _cfg_f32(s[23])));
    s[22] = s[17];
L_002242f8:;
    r0 = (r4) + (0x4cu);
    s[3] = _cfg_rd32((r4 + 0x40u));
    { u32 _b = r0;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    }
    r0 = (sp) + (0x10u);
    s[2] = s[22];
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[20]));
    r0 = __h18_call_0024d7d0(r0, r1, r2, r3);
    r0 = (sp) + (0x10u);
    /* nop/hint */
    r0 = __h18_call_0026e9c4(r0, r1, r2, r3);
    r0 = _cfg_rd32((r4 + 0x3cu));
    (void)_cfg_sub_f(r0, 0x14u, N, Z, C, V);
    if (N != V) { s[0] = r0; }
    if (N != V) { s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[0]))); }
    if (N != V) { s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[25])); }
    if (N == V) { s[0] = s[28]; }
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[21]));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r4 + 0x50u));
    r1 = 0x37u;
    r0 = 0x2u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r5);
    s[0] = _cfg_rd32((r4 + 0x4cu));
    r2 = _cfg_rd32((r4 + 0x48u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[20]));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    r0 = __h18_call_002aec80(r0, r1, r2, r3);
L_00224370:;
    r0 = _cfg_rd32(r8);
    r5 = (r0) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r0 = _cfg_rd32(r5);
    r1 = (r0) - (0x1u);
    r2 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r5, r1);
    r1 = (r5) + ((r1 << 2u));
    r2 = _cfg_rd8((r5 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_002243b8; }
    r2 = _cfg_rd32((r5 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_002243b8:;
    r5 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x7u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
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
    if (Z) { goto L_0022440c; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_0022440c:;
    s[20] = 0x43480000u;
    s[21] = 0x43000000u;
    r5 = 0x0u;
    r9 = 0x83u;
    r10 = 0x80u;
L_00224420:;
    s[0] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    s[17] = _cfg_rd32((r4 + 0x10u));
    r0 = (r4) + ((r5 << 5u));
    r6 = (r0) + (0x54u);
    _cfg_vcmp_f(s[17], s[19], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (Z) { goto L_002244cc; }
    s[18] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[20]));
    s[1] = s[21];
    s[3] = _cfg_rd32((r6 + 0x8u));
    s[2] = _cfg_rd32(r6);
    goto L_00224488;
L_00224488:;
    s[0] = s[18];
    r0 = (sp) + (0x50u);
    r0 = __h18_call_0024d7d0(r0, r1, r2, r3);
    r0 = (sp) + (0x50u);
    /* nop/hint */
    r0 = __h18_call_0026e9c4(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r6 + 0x4u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[18])));
    _cfg_wr32((sp + 0x4u), r9);
    _cfg_wr32(sp, r10);
    r2 = _cfg_rd32((r6 + 0x1cu));
    r1 = 0x37u;
    r0 = 0x2u;
    r3 = s[0];
    r0 = __h18_call_002aec80(r0, r1, r2, r3);
L_002244cc:;
    r5 = (r5) + (0x1u);
    (void)_cfg_sub_f(r5, 0x3u, N, Z, C, V);
    if (!C) { goto L_00224420; }
    r0 = _cfg_rd32(r8);
    r5 = (r0) + (0x1000u);
    r5 = (r5) + (0x2acu);
    r0 = _cfg_rd32(r5);
    r1 = (r0) - (0x1u);
    r2 = (r5) + ((r0 << 2u));
    r0 = _cfg_rd32((r2 + 0x8u));
    _cfg_wr32(r5, r1);
    r1 = (r5) + ((r1 << 2u));
    r2 = _cfg_rd8((r5 + 0x18u));
    r1 = _cfg_rd32((r1 + 0x8u));
    (void)_cfg_sub_f(r2, 0x0u, N, Z, C, V);
    if (Z) { (void)_cfg_sub_f(r0, r1, N, Z, C, V); }
    if (Z) { goto L_00224520; }
    r2 = _cfg_rd32((r5 + 0x1cu));
    r0 = r1;
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r2)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_00224520:;
    r5 = _cfg_rd32(r8);
    r2 = 0x0u;
    r1 = 0x1u;
    r0 = 0x6u;
    r0 = __h18_call_002c5fa4(r0, r1, r2, r3);
    r5 = (r5) + (0x1000u);
    r5 = (r5) + (0x2acu);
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
    if (Z) { goto L_00224574; }
    r1 = _cfg_rd32((r5 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r5 + 0x18u), r7);
L_00224574:;
    r6 = 0x0u;
    r9 = 0x84u;
L_0022457c:;
    r0 = (r6) + ((r6 << 2u));
    r0 = (r0) + ((r6 << 3u));
    s[17] = _cfg_rd32((r4 + 0x10u));
    s[3] = s[19];
    r0 = (r4) + ((r0 << 2u));
    s[18] = _cfg_u32(static_cast<float>(static_cast<s32>(s[16])));
    _cfg_wr32((r0 + 0xe4u), s[17]);
    s[0] = _cfg_rd32((r0 + 0xc0u));
    r5 = (r0) + (0xb4u);
    _cfg_vcmp_f(s[0], s[3], N, Z, C, V);
    /* vmrs apsr_nzcv, fpscr */
    if (!Z) { s[0] = s[17]; }
    if (!Z) { _cfg_vcmp_f(s[0], s[3], N, Z, C, V); }
    if (!Z) { /* vmrs apsr_nzcv, fpscr */ }
    if (Z) { goto L_0022461c; }
    { u32 _b = r5;
    s[0] = _cfg_rd32(_b + 0u);
    s[1] = _cfg_rd32(_b + 4u);
    s[2] = _cfg_rd32(_b + 8u);
    }
    r0 = (sp) + (0x90u);
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    r0 = __h18_call_0024d7d0(r0, r1, r2, r3);
    r0 = (sp) + (0x90u);
    /* nop/hint */
    r0 = __h18_call_0026e9c4(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r5 + 0xcu));
    s[0] = _cfg_u32(_cfg_f32(s[0]) * _cfg_f32(s[17]));
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    s[0] = _cfg_rd32((r5 + 0x4u));
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    _cfg_wr32(sp, s[0]);
    _cfg_wr32((sp + 0x4u), r9);
    s[0] = _cfg_rd32(r5);
    r1 = _cfg_rd32((r5 + 0x28u));
    r0 = _cfg_rd32((r5 + 0x20u));
    s[0] = _cfg_u32(_cfg_f32(s[0]) + _cfg_f32(s[18]));
    r0 = (r0) + ((r1 << 1u));
    r1 = 0x37u;
    r2 = _cfg_rd16(r0);
    r0 = 0x2u;
    s[0] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[0])));
    r3 = s[0];
    r0 = __h18_call_002aec80(r0, r1, r2, r3);
L_0022461c:;
    r6 = (r6) + (0x1u);
    (void)_cfg_sub_f(r6, 0x5u, N, Z, C, V);
    if (!C) { goto L_0022457c; }
    r0 = _cfg_rd32(r8);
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
    if (Z) { goto L_0022466c; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_0022466c:;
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
    if (Z) { goto L_002246b0; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_002246b0:;
    r0 = _cfg_rd32(r8);
    r4 = (r0) + (0x1000u);
    r4 = (r4) + (0x26cu);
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
    if (Z) { goto L_002246f4; }
    r1 = _cfg_rd32((r4 + 0x1cu));
    r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r1)(r0, r1, r2, r3);
    _cfg_wr8((r4 + 0x18u), r7);
L_002246f4:;
    /* nop/hint */
    r0 = __h18_call_002bef14(r0, r1, r2, r3);
    s[0] = s[28];
    /* nop/hint */
    r0 = __h18_call_002bf710(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    /* nop/hint */
    r0 = __h18_call_002c1b64(r0, r1, r2, r3);
    r0 = _cfg_rd32(r8);
    /* nop/hint */
    r0 = __h18_call_002c1abc(r0, r1, r2, r3);
    r0 = 0x0u;
L_00224724:;
    sp = (sp) + (0xd8u);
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
    sp += 32u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));
    return r0;
};

// End of Batch 40 A.
